/**
 * Automation_Driver.c — Automation Driver for simulations.
 *
 * Reads a scenario file and injects simulated input one per frame
 * through the platform input layer (same functions the replay system uses).
 *
 * Actions with a wait count idle for that many frames before the next action.
 * Actions without an explicit wait execute on the next frame.
 *
 * The Automation Driver sits at the same level as the replay system:
 * it writes into the engine's input globals, and the engine's Get_Input() /
 * Interpret_Mouse_Input() processes them normally through the Fields system.
 */

#include "Automation_Driver.h"

#include "../platform/include/Platform.h"
#include "../platform/include/Platform_Keys.h"
#include "../MoX/src/Mouse.h"  /* Set_Pointer_Position — warps the SDL cursor so HMS clicks survive the next SDL_GetMouseState poll */
#include "../MoX/src/MOX_BASE.h"  /* SCREEN_WIDTH / SCREEN_HEIGHT -- the snapshot's size */
#include "../MoX/src/MOX_T4.h"  /* current_screen — so we can log WHICH screen each injected input lands on */
#include "../MoX/src/Fields.h"  /* p_fields / fields_count — which field a click hits */
#include "../MoM/src/MOM_SCR.h" /* scr_* screen enum */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#include "../ext/stu_compat.h"

#ifdef STU_DEBUG
#include "../STU/src/STU_DBG.h"
#endif
#include "../STU/src/STU_LOG.h"



/* ========================================================================= */
/*  Action Types                                                             */
/* ========================================================================= */

enum e_DeMoM_Action_Type
{
    act_NONE = 0,
    act_WAIT,           /* wait wait_ms milliseconds (wall clock via Platform_Get_Millies) */
    act_KEY,            /* press a key (character) */
    act_ESCAPE,         /* press Escape */
    act_ENTER,          /* press Enter */
    act_BACKSPACE,      /* press Backspace */
    act_CLICK,          /* left-click at (x, y) */
    act_RCLICK,         /* right-click at (x, y) */
    act_MOVE,           /* warp the cursor to (x, y) — no button dispatch */
    act_WAIT_SCREEN,    /* block until current_screen == x (else timeout wait_ms) */
    act_WAIT_TURN,      /* block until _turn >= x (else timeout wait_ms) */
    act_WAIT_FIELD,     /* block until a field covers (x, y) (else timeout wait_ms) */
    act_SNAPSHOT_AT_STAGE, /* block until m_conquest_anim_stage >= x, then write the screen to snapshot_name.bmp (else timeout wait_ms) */
    act_WAIT_STAGE_BELOW,  /* block until m_conquest_anim_stage < x: the next ovr093 animation has reset the counter (else timeout wait_ms) */
    act_SNAPSHOT,       /* write the screen to snapshot_name.bmp now */
    act_QUIT,           /* press Escape to quit */
    act_END             /* stop the Automation Driver */
};

struct s_DeMoM_Action
{
    int type;
    uint64_t wait_ms;   /* for act_WAIT — wall-clock milliseconds to wait */
    int16_t x;          /* for click/rclick */
    int16_t y;
    char character;     /* for act_KEY */
    uint32_t packed_key;/* pre-packed key value for keyboard buffer */
    char snapshot_name[48]; /* for act_SNAPSHOT_AT_STAGE and act_SNAPSHOT — the .bmp file's stem */
};

#define DRIVER_MAX_ACTIONS 4096



/* ========================================================================= */
/*  State                                                                    */
/* ========================================================================= */

static struct s_DeMoM_Action driver_actions[DRIVER_MAX_ACTIONS];
static int      driver_action_count = 0;
static int      driver_action_index = 0;
static uint64_t driver_wait_until_ms = 0;  /* Platform_Get_Millies() target for the active wait */
static int      driver_wait_active = 0;    /* nonzero while a wait is in progress */
static int      driver_active = 0;
static int      driver_quit_phase = 0;     /* for act_QUIT: 0=first ESC, 1=wait, 2=second ESC */
static int      driver_poll_active = 0;    /* nonzero while a state-aware wait is polling */
static uint64_t driver_poll_deadline_ms = 0; /* Platform_Get_Millies() deadline for the polling wait */

/* Game-state globals polled by state-aware waits. */
extern int16_t _turn;  /* MoX/src/MOM_DAT.h — current strategic turn */
extern int16_t m_conquest_anim_stage;  /* MoM/src/CONQUEST.c — frame counter of the conquest, win, lose and return animations */
extern uint8_t * current_palette;      /* MoX/src/Fonts.c — the VGA palette, 256 x 3 bytes of 6-bit values */

/* Cap for a state-aware wait with no explicit timeout — so a never-satisfied
   condition advances (logged) instead of hanging a CI run. */
#define DRIVER_STATE_WAIT_DEFAULT_MS 30000



/* ========================================================================= */
/*  Key Packing Helpers                                                      */
/* ========================================================================= */

static uint32_t Pack_Key_Char(char ch)
{
    int mox_key;
    uint32_t mox_mod = 0;
    char mox_character = ch;

    if(ch >= 'a' && ch <= 'z')
    {
        mox_key = MOX_KEY_a + (ch - 'a');
    }
    else if(ch >= 'A' && ch <= 'Z')
    {
        mox_key = MOX_KEY_a + (ch - 'A');
        mox_mod = MOX_MOD_SHIFT;
        mox_character = ch;
    }
    else if(ch == ' ')
    {
        mox_key = MOX_KEY_SPACE;
    }
    else if(ch >= '0' && ch <= '9')
    {
        mox_key = MOX_KEY_SPACE;  /* digits use mox_character, not mox_key */
    }
    else if(ch == '+')
    {
        mox_key = MOX_KEY_NUMPLUS;
    }
    else if(ch == '-')
    {
        mox_key = MOX_KEY_NUMMINUS;
    }
    else if(ch == '\t')
    {
        mox_key = MOX_KEY_TAB;
    }
    else
    {
        mox_key = MOX_KEY_SPACE;  /* fallback */
    }

    return ((uint32_t)mox_key) | mox_mod | (((uint32_t)(unsigned char)mox_character) << 8);
}

static uint32_t Pack_Key_Escape(void)
{
    /* Escape: character byte left as 0 so Read_Key() returns the key code (ST_KEY_ESCAPE = 0x1B). */
    return (uint32_t)MOX_KEY_ESCAPE;
}

static uint32_t Pack_Key_Enter(void)
{
    /* Enter: character byte left as 0 so Read_Key() returns the key code (ST_KEY_ENTER = 0x0C),
       NOT the ASCII '\r' (0x0D). The popup input loop checks against the MoX key code. */
    return (uint32_t)MOX_KEY_ENTER;
}

static uint32_t Pack_Key_Backspace(void)
{
    /* Backspace: character byte left as 0 so Read_Key() returns the key code (ST_KEY_BACKSPACE = 0x0B),
       NOT the ASCII '\b' (0x08). */
    return (uint32_t)MOX_KEY_BACKSPACE;
}

static uint32_t Pack_Key_Direction(int dir_code)
{
    /* Direction / numpad keys (MOX_KEY_LEFT..MOX_KEY_LEFTDOWN, codes 1..8).
       Used to move unit stacks one square at a time on the world map.
       Character byte left as 0 so Read_Key() returns the key code. */
    return (uint32_t)dir_code;
}



/* ========================================================================= */
/*  Scenario Parser                                                          */
/* ========================================================================= */

static char *Trim(char *str)
{
    char *end;
    while(*str && isspace((unsigned char)*str)) { str++; }
    if(*str == '\0') { return str; }
    end = str + strlen(str) - 1;
    while(end > str && isspace((unsigned char)*end)) { *end-- = '\0'; }
    return str;
}



/* ========================================================================= */
/*  Built-in Variables                                                       */
/*                                                                           */
/*  Populated once at scenario-load time and substituted into action strings */
/*  (currently only `type`).  Syntax: `$VARNAME` in the scenario source.     */
/* ========================================================================= */

#define DRIVER_MAX_VARNAME   32
#define DRIVER_MAX_VARVALUE  64

struct s_DeMoM_Var
{
    char name[DRIVER_MAX_VARNAME];
    char value[DRIVER_MAX_VARVALUE];
};

#define DRIVER_MAX_VARS 4

static struct s_DeMoM_Var driver_vars[DRIVER_MAX_VARS];
static int driver_var_count = 0;

static void Set_Var(const char *name, const char *value)
{
    int itr;
    for (itr = 0; itr < driver_var_count; itr++)
    {
        if(strcmp(driver_vars[itr].name, name) == 0)
        {
            /* CLAUDE 2026-06-24: snprintf in lieu of strncpy + manual NUL.
               Always NUL-terminates; sidesteps GCC's -Wstringop-truncation
               which (correctly) flags strncpy's truncated-without-NUL case. */
            snprintf(driver_vars[itr].value, DRIVER_MAX_VARVALUE, "%s", value);
            return;
        }
    }
    if(driver_var_count < DRIVER_MAX_VARS)
    {
        snprintf(driver_vars[driver_var_count].name,  DRIVER_MAX_VARNAME,  "%s", name);
        snprintf(driver_vars[driver_var_count].value, DRIVER_MAX_VARVALUE, "%s", value);
        driver_var_count++;
    }
}

static const char *Get_Var(const char *name)
{
    int itr;
    for (itr = 0; itr < driver_var_count; itr++)
    {
        if(strcmp(driver_vars[itr].name, name) == 0)
        {
            return driver_vars[itr].value;
        }
    }
    return NULL;
}

/**
 * Expand $VARNAME references in `src` into `dst`.
 * Only substitutes registered variables; leaves unknown $FOO references
 * as-is (and logs a warning).
 */
static void Expand_Vars(const char *src, char *dst, size_t dst_size)
{
    size_t di = 0;
    const char *sp = src;

    while(*sp != '\0' && di + 1 < dst_size)
    {
        if(*sp == '$')
        {
            char name[DRIVER_MAX_VARNAME];
            size_t ni = 0;
            const char *vp;
            const char *vv;

            /* Read variable name: $[A-Za-z_][A-Za-z0-9_]* */
            vp = sp + 1;
            while(ni + 1 < sizeof(name) && ((*vp >= 'A' && *vp <= 'Z') || (*vp >= 'a' && *vp <= 'z') || (*vp >= '0' && *vp <= '9') || *vp == '_'))
            {
                name[ni++] = *vp++;
            }
            name[ni] = '\0';

            if(ni > 0)
            {
                vv = Get_Var(name);
                if(vv != NULL)
                {
                    size_t vv_len = strlen(vv);
                    size_t copyable = (vv_len < dst_size - di - 1) ? vv_len : (dst_size - di - 1);
                    memcpy(dst + di, vv, copyable);
                    di += copyable;
                    sp = vp;
                    continue;
                }
                else
                {
                    LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] unknown variable: $%s", name);
                    /* Fall through — emit the literal `$` and keep going. */
                }
            }
        }
        dst[di++] = *sp++;
    }
    dst[di] = '\0';
}

static void Populate_Builtin_Vars(void)
{
    time_t now = time(NULL);
    struct tm *lt = localtime(&now);
    char save_name[DRIVER_MAX_VARVALUE];
    if(lt != NULL)
    {
        /* AD-YYYYMMDDHHMM — 15 chars, fits in LEN_SAVE_DESCRIPTION (20) */
        snprintf(save_name, sizeof(save_name), "AD-%04d%02d%02d%02d%02d", lt->tm_year + 1900, lt->tm_mon + 1, lt->tm_mday, lt->tm_hour, lt->tm_min);
    }
    else
    {
        stu_strcpy(save_name, "AD-00000000");
    }
    Set_Var("SAVE_NAME", save_name);
    LOG_DEBUG(LOG_CAT_GENERAL, "[Automation Driver] $SAVE_NAME = %s", save_name);
    LOG_TRACE(LOG_CAT_GENERAL, "[Automation Driver] $SAVE_NAME = %s", save_name);
}



/* ========================================================================= */
/*  Scenario Parser                                                          */
/* ========================================================================= */

/* Forward decl for recursive include support. */
static int Parse_Scenario_File(const char *filepath, int depth);

#define DRIVER_MAX_INCLUDE_DEPTH 8

/**
 * Parse a wait duration with a unit suffix (no bare numbers allowed).
 * Recognized: NNNf (frames), NNNms (milliseconds), NNNs (seconds), NNNm (minutes).
 * Returns the duration in milliseconds, or 0 on parse error.
 *
 * 1 frame = PLATFORM_MILLISECONDS_PER_FRAME ms (55ms — the BIOS tick interval).
 */
static uint64_t Parse_Wait_Duration_Ms(const char *raw)
{
    char *endp = NULL;
    long long n;

    if(raw == NULL || *raw == '\0') { return 0; }

    n = strtoll(raw, &endp, 10);
    if(endp == raw || n < 0) { return 0; }

    while(*endp == ' ' || *endp == '\t') { endp++; }
    if(*endp == '\0') { return 0; }  /* bare number — not allowed */

    if(stu_stricmp(endp, "f") == 0)  { return (uint64_t)n * PLATFORM_MILLISECONDS_PER_FRAME; }
    if(stu_stricmp(endp, "ms") == 0) { return (uint64_t)n; }
    if(stu_stricmp(endp, "s") == 0)  { return (uint64_t)n * 1000; }
    if(stu_stricmp(endp, "m") == 0)  { return (uint64_t)n * 60 * 1000; }

    return 0;
}

/* ========================================================================= */
/*  Named Action Points (Screen.Alias -> click point)                        */
/*                                                                           */
/*  Baked by `python -m tools.field_catalog.resolver export` into            */
/*  tools/fields/alias_points.fwv (fixed-width: name, cx, cy). Lets a         */
/*  scenario say `click Main_Screen.Next_Turn_Button` instead of raw coords. */
/*  Only statically-resolvable fields appear; runtime-geometry fields (sprite */
/*  buttons) are absent until runtime geometry is merged.                     */
/* ========================================================================= */

#define DRIVER_MAX_ALIAS_POINTS 512
#define DRIVER_ALIAS_NAME_MAX   128

struct s_DeMoM_Alias_Point
{
    char    name[DRIVER_ALIAS_NAME_MAX];
    int16_t cx;
    int16_t cy;
};

static struct s_DeMoM_Alias_Point driver_alias_points[DRIVER_MAX_ALIAS_POINTS];
static int  driver_alias_point_count = 0;
static int  driver_alias_points_loaded = 0;
static char driver_alias_points_path[512] = "tools/fields/alias_points.fwv";

void Automation_Driver_Set_Alias_Points_Path(const char *filepath)
{
    if(filepath == NULL) { return; }
    snprintf(driver_alias_points_path, sizeof(driver_alias_points_path), "%s", filepath);
    driver_alias_points_loaded = 0;  /* force a reload with the new path */
}

/* Load the name->click-point table. Silent no-op if the file is absent (names won't resolve). */
static void Load_Alias_Points(void)
{
    FILE *fp;
    char  line[256];

    driver_alias_point_count = 0;
    driver_alias_points_loaded = 1;

    fp = stu_fopen_ci(driver_alias_points_path, "r");
    if(fp == NULL)
    {
        LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] No alias points table at %s (named clicks won't resolve)", driver_alias_points_path);
        return;
    }
    while(fgets(line, sizeof(line), fp) != NULL && driver_alias_point_count < DRIVER_MAX_ALIAS_POINTS)
    {
        char name[DRIVER_ALIAS_NAME_MAX];
        int16_t cx, cy;
        if(sscanf(line, "%127s %hd %hd", name, &cx, &cy) != 3) { continue; }
        if(strchr(name, '.') == NULL) { continue; }  /* skip the "name cx cy" header row */
        snprintf(driver_alias_points[driver_alias_point_count].name, DRIVER_ALIAS_NAME_MAX, "%s", name);
        driver_alias_points[driver_alias_point_count].cx = cx;
        driver_alias_points[driver_alias_point_count].cy = cy;
        driver_alias_point_count++;
    }
    fclose(fp);
    LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] Loaded %d alias points from %s", driver_alias_point_count, driver_alias_points_path);
}

static int Lookup_Alias_Point(const char *name, int16_t *x, int16_t *y)
{
    int itr;
    for(itr = 0; itr < driver_alias_point_count; itr++)
    {
        if(strcmp(driver_alias_points[itr].name, name) == 0)
        {
            *x = driver_alias_points[itr].cx;
            *y = driver_alias_points[itr].cy;
            return 1;
        }
    }
    return 0;
}

/**
 * Parse a click target: either `X Y` (numeric, 320x200) or a `Screen.Alias`
 * name resolved via the alias points table. Returns 1 on success, 0 on failure.
 */
static int Parse_Click_Target(const char *arg, int16_t *x, int16_t *y)
{
    char name[DRIVER_ALIAS_NAME_MAX];
    int  ni = 0;

    if(sscanf(arg, "%hd %hd", x, y) == 2) { return 1; }

    /* Named target: take the first whitespace-delimited token and resolve it. */
    while(*arg == ' ' || *arg == '\t') { arg++; }
    while(arg[ni] != '\0' && arg[ni] != ' ' && arg[ni] != '\t' && arg[ni] != '\r' && arg[ni] != '\n' && ni < DRIVER_ALIAS_NAME_MAX - 1)
    {
        name[ni] = arg[ni];
        ni++;
    }
    name[ni] = '\0';
    if(ni == 0) { return 0; }
    return Lookup_Alias_Point(name, x, y);
}

/* ========================================================================= */
/*  State-aware waits (wait_screen / wait_turn / wait_field)                  */
/* ========================================================================= */

/* Screen name -> scr_* id, mirroring e_SCREENS in MoM/src/MOM_SCR.h. Names match
   the `screen` column of tools/fields/aliases.fwv. */
static const struct { const char *name; int16_t id; } driver_screen_table[] =
{
    { "Main_Menu_Screen",    scr_Main_Menu_Screen },
    { "Continue",            scr_Continue },
    { "Load_Screen",         scr_Load_Screen },
    { "New_Game_Screen",     scr_New_Game_Screen },
    { "Quit_To_DOS",         scr_Quit_To_DOS },
    { "Hall_Of_Fame_Screen", scr_Hall_Of_Fame_Screen },
    { "Settings_Screen",     scr_Settings_Screen },
    { "City_Screen",         scr_City_Screen },
    { "Armies_Screen",       scr_Armies_Screen },
    { "Cities_Screen",       scr_Cities_Screen },
    { "Quit",                scr_Quit },
    { "Main_Screen",         scr_Main_Screen },
    { "Magic_Screen",        scr_Magic_Screen },
    { "Road_Build",          scr_Road_Build },
    { "Production_Screen",   scr_Production_Screen },
    { "Item_Screen",         scr_Item_Screen },
    { "NextTurn",            scr_NextTurn },
    { "Spellbook_Screen",    scr_Spellbook_Screen },
    { "Advisor_Screen",      scr_Advisor_Screen },
    { "Diplomacy_Screen",    scr_Diplomacy_Screen },
    { "Test_Screen",         scr_Test_Screen },
    { "PoC_Screen",          scr_PoC_Screen },
};

static int Lookup_Screen_Id(const char *name, int16_t *out_id)
{
    size_t itr;
    for(itr = 0; itr < sizeof(driver_screen_table) / sizeof(driver_screen_table[0]); itr++)
    {
        if(stu_stricmp(name, driver_screen_table[itr].name) == 0)
        {
            *out_id = driver_screen_table[itr].id;
            return 1;
        }
    }
    return 0;
}

/* Parse the optional trailing timeout token (wait grammar: NNN{f|ms|s|m});
   default DRIVER_STATE_WAIT_DEFAULT_MS when absent or unparseable. */
static uint64_t Parse_State_Wait_Timeout(const char *rest)
{
    uint64_t ms;
    while(*rest == ' ' || *rest == '\t') { rest++; }
    if(*rest == '\0') { return DRIVER_STATE_WAIT_DEFAULT_MS; }
    ms = Parse_Wait_Duration_Ms(rest);
    return (ms == 0) ? DRIVER_STATE_WAIT_DEFAULT_MS : ms;
}

/* Copy the first whitespace-delimited token of `src` into `dst`; return its length. */
static int First_Token(const char *src, char *dst, int dst_size)
{
    int ni = 0;
    while(src[ni] != '\0' && src[ni] != ' ' && src[ni] != '\t' && src[ni] != '\r' && src[ni] != '\n' && ni < dst_size - 1)
    {
        dst[ni] = src[ni];
        ni++;
    }
    dst[ni] = '\0';
    return ni;
}

/*
    Writes the page on screen (video_page_buffer[draw_page_num]) and the current palette to NAME.bmp in the working directory: an 8-bit indexed,
    bottom-up Windows bitmap, 320 x 200, with the 6-bit VGA palette widened to 8 bits.  Byte-for-byte the same for the same picture, so a test can
    compare it with a checked-in golden file.  Returns 0 on success.
*/
static int Write_Screen_Snapshot(const char * name)
{
    char path[64];
    FILE * fp = NULL;
    uint8_t header[54];
    uint8_t palette_entry[4];
    const uint8_t * page = NULL;
    uint32_t pixel_bytes = (uint32_t)(SCREEN_WIDTH * SCREEN_HEIGHT);
    uint32_t data_offset = (54 + (256 * 4));
    uint32_t file_size = (data_offset + pixel_bytes);
    int itr = 0;
    int row = 0;

    snprintf(path, sizeof(path), "%s.bmp", name);
    page = video_page_buffer[draw_page_num];
    if((page == NULL) || (current_palette == NULL))
    {
        LOG_ERROR(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] snapshot '%s': no screen page (%p) or palette (%p) to write", path, (const void *)page, (const void *)current_palette);
        return 1;
    }
    fp = fopen(path, "wb");
    if(fp == NULL)
    {
        LOG_ERROR(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] snapshot: cannot open '%s' for writing", path);
        return 1;
    }

    memset(header, 0, sizeof(header));
    header[0] = 'B';
    header[1] = 'M';
    header[2] = (uint8_t)(file_size & 0xFF);
    header[3] = (uint8_t)((file_size >> 8) & 0xFF);
    header[4] = (uint8_t)((file_size >> 16) & 0xFF);
    header[5] = (uint8_t)((file_size >> 24) & 0xFF);
    header[10] = (uint8_t)(data_offset & 0xFF);
    header[11] = (uint8_t)((data_offset >> 8) & 0xFF);
    header[14] = 40;                                   /* BITMAPINFOHEADER */
    header[18] = (uint8_t)(SCREEN_WIDTH & 0xFF);
    header[19] = (uint8_t)((SCREEN_WIDTH >> 8) & 0xFF);
    header[22] = (uint8_t)(SCREEN_HEIGHT & 0xFF);
    header[23] = (uint8_t)((SCREEN_HEIGHT >> 8) & 0xFF);
    header[26] = 1;                                    /* planes */
    header[28] = 8;                                    /* bits per pixel */
    header[34] = (uint8_t)(pixel_bytes & 0xFF);
    header[35] = (uint8_t)((pixel_bytes >> 8) & 0xFF);
    header[36] = (uint8_t)((pixel_bytes >> 16) & 0xFF);
    header[47] = 1;                                    /* 256 palette entries (0x100) */
    fwrite(header, 1, sizeof(header), fp);

    for(itr = 0; itr < 256; itr++)
    {
        uint8_t red = current_palette[(itr * 3) + 0];
        uint8_t green = current_palette[(itr * 3) + 1];
        uint8_t blue = current_palette[(itr * 3) + 2];
        palette_entry[0] = (uint8_t)((blue << 2) | (blue >> 4));
        palette_entry[1] = (uint8_t)((green << 2) | (green >> 4));
        palette_entry[2] = (uint8_t)((red << 2) | (red >> 4));
        palette_entry[3] = 0;
        fwrite(palette_entry, 1, sizeof(palette_entry), fp);
    }

    /* 320 is a multiple of 4, so the rows need no padding; a BMP stores the bottom row first */
    for(row = (SCREEN_HEIGHT - 1); row >= 0; row--)
    {
        fwrite(&page[row * SCREEN_WIDTH], 1, SCREEN_WIDTH, fp);
    }

    if(fclose(fp) != 0)
    {
        LOG_ERROR(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] snapshot: error closing '%s'", path);
        return 1;
    }
    return 0;
}

static int Point_In_Any_Field(int16_t px, int16_t py)
{
    int16_t fi;
    for(fi = 0; fi < fields_count; fi++)
    {
        if(px >= p_fields[fi].x1 && px <= p_fields[fi].x2 && py >= p_fields[fi].y1 && py <= p_fields[fi].y2)
        {
            return 1;
        }
    }
    return 0;
}

int Automation_Driver_Load_Scenario(const char *filepath)
{
    int rc;

    if(!driver_alias_points_loaded) { Load_Alias_Points(); }

    driver_action_count = 0;
    driver_action_index = 0;
    driver_wait_until_ms = 0;
    driver_wait_active = 0;
    driver_poll_active = 0;
    driver_poll_deadline_ms = 0;
    driver_active = 0;
    driver_quit_phase = 0;
    driver_var_count = 0;

    Populate_Builtin_Vars();

    LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] Loading scenario: %s", filepath);
    LOG_DEBUG(LOG_CAT_GENERAL, "[Automation Driver] Loading scenario: %s", filepath);
    LOG_TRACE(LOG_CAT_GENERAL, "[Automation Driver] Loading scenario: %s", filepath);

    rc = Parse_Scenario_File(filepath, 0);
    if(rc != 0) { return rc; }

    if(driver_action_count == 0)
    {
        LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] Scenario is empty");
        return 1;
    }

    driver_active = 1;
    LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] Loaded %d actions", driver_action_count);
    LOG_DEBUG(LOG_CAT_GENERAL, "[Automation Driver] Loaded %d actions", driver_action_count);
    LOG_TRACE(LOG_CAT_GENERAL, "[Automation Driver] Loaded %d actions", driver_action_count);
    return 0;
}

/**
 * Resolve a path relative to the current scenario file's directory.
 * If `name` is already absolute, it's used as-is.
 */
static void Resolve_Include_Path(const char *parent_file, const char *name, char *out, size_t out_size)
{
    const char *slash_fwd;
    const char *slash_bwd;
    const char *last_slash;
    size_t dir_len;

    /* Treat as absolute if it starts with / or \ or has a drive letter. */
    if(name[0] == '/' || name[0] == '\\' || (name[0] != '\0' && name[1] == ':'))
    {
        strncpy(out, name, out_size - 1);
        out[out_size - 1] = '\0';
        return;
    }

    slash_fwd = strrchr(parent_file, '/');
    slash_bwd = strrchr(parent_file, '\\');
    last_slash = (slash_fwd > slash_bwd) ? slash_fwd : slash_bwd;

    if(last_slash == NULL)
    {
        strncpy(out, name, out_size - 1);
        out[out_size - 1] = '\0';
        return;
    }

    dir_len = (size_t)(last_slash - parent_file) + 1;
    if(dir_len + strlen(name) + 1 > out_size)
    {
        strncpy(out, name, out_size - 1);
        out[out_size - 1] = '\0';
        return;
    }

    memcpy(out, parent_file, dir_len);
    stu_strcpy(out + dir_len, name);
}

static int Parse_Scenario_File(const char *filepath, int depth)
{
    FILE *fp;
    char  line[512];
    char *p;
    int   line_num = 0;
    struct s_DeMoM_Action *act;

    if(depth >= DRIVER_MAX_INCLUDE_DEPTH)
    {
        LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] include depth exceeded (limit %d) at %s", DRIVER_MAX_INCLUDE_DEPTH, filepath);
        return 1;
    }

    fp = stu_fopen_ci(filepath, "r");
    if(fp == NULL)
    {
        LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] Could not open scenario: %s", filepath);
        return 1;
    }

    LOG_DEBUG(LOG_CAT_GENERAL, "[Automation Driver] Parsing: %s (depth=%d)", filepath, depth);
    LOG_TRACE(LOG_CAT_GENERAL, "[Automation Driver] Parsing: %s (depth=%d)", filepath, depth);

    while(fgets(line, sizeof(line), fp) != NULL && driver_action_count < DRIVER_MAX_ACTIONS)
    {
        char *comment;
        line_num++;
        p = Trim(line);

        if(*p == '\0' || *p == '#') { continue; }

        /* Strip inline `#` comments and re-trim trailing whitespace. */
        comment = strchr(p, '#');
        if(comment != NULL)
        {
            *comment = '\0';
            while(comment > p && isspace((unsigned char)*(comment - 1)))
            {
                comment--;
                *comment = '\0';
            }
            if(*p == '\0') { continue; }
        }

        /* Include directive — inlines another scenario file. */
        if(stu_strnicmp(p, "include ", 8) == 0)
        {
            char *raw = Trim(p + 8);
            char  resolved[512];
            int   sub_rc;
            Resolve_Include_Path(filepath, raw, resolved, sizeof(resolved));
            LOG_DEBUG(LOG_CAT_GENERAL, "[Automation Driver] %s:%d: include %s -> %s", filepath, line_num, raw, resolved);
            LOG_TRACE(LOG_CAT_GENERAL, "[Automation Driver] %s:%d: include %s -> %s", filepath, line_num, raw, resolved);
            sub_rc = Parse_Scenario_File(resolved, depth + 1);
            if(sub_rc != 0)
            {
                fclose(fp);
                return sub_rc;
            }
            continue;
        }

        act = &driver_actions[driver_action_count];
        memset(act, 0, sizeof(*act));

        if(stu_strnicmp(p, "wait ", 5) == 0)
        {
            char *raw = Trim(p + 5);
            uint64_t duration_ms = Parse_Wait_Duration_Ms(raw);
            if(duration_ms == 0)
            {
                LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] %s:%d: bad wait duration (need NNNf|NNNms|NNNs|NNNm): %s", filepath, line_num, raw);
                continue;
            }
            act->type = act_WAIT;
            act->wait_ms = duration_ms;
            driver_action_count++;
        }
        else if(stu_strnicmp(p, "key ", 4) == 0)
        {
            char *val = Trim(p + 4);
            act->type = act_KEY;
            act->character = val[0];
            act->packed_key = Pack_Key_Char(val[0]);
            driver_action_count++;
        }
        else if(stu_stricmp(p, "escape") == 0)
        {
            act->type = act_ESCAPE;
            act->packed_key = Pack_Key_Escape();
            driver_action_count++;
        }
        else if(stu_stricmp(p, "enter") == 0)
        {
            act->type = act_ENTER;
            act->packed_key = Pack_Key_Enter();
            driver_action_count++;
        }
        else if(stu_stricmp(p, "backspace") == 0)
        {
            act->type = act_BACKSPACE;
            act->packed_key = Pack_Key_Backspace();
            driver_action_count++;
        }
        /* Direction / numpad keys — move unit stack one square. */
        else if(stu_stricmp(p, "left") == 0)
        {
            act->type = act_KEY; act->packed_key = Pack_Key_Direction(MOX_KEY_LEFT);      driver_action_count++;
        }
        else if(stu_stricmp(p, "right") == 0)
        {
            act->type = act_KEY; act->packed_key = Pack_Key_Direction(MOX_KEY_RIGHT);     driver_action_count++;
        }
        else if(stu_stricmp(p, "up") == 0)
        {
            act->type = act_KEY; act->packed_key = Pack_Key_Direction(MOX_KEY_UP);        driver_action_count++;
        }
        else if(stu_stricmp(p, "down") == 0)
        {
            act->type = act_KEY; act->packed_key = Pack_Key_Direction(MOX_KEY_DOWN);      driver_action_count++;
        }
        else if(stu_stricmp(p, "upright") == 0)
        {
            act->type = act_KEY; act->packed_key = Pack_Key_Direction(MOX_KEY_RIGHTUP);   driver_action_count++;
        }
        else if(stu_stricmp(p, "downright") == 0)
        {
            act->type = act_KEY; act->packed_key = Pack_Key_Direction(MOX_KEY_RIGHTDOWN); driver_action_count++;
        }
        else if(stu_stricmp(p, "upleft") == 0)
        {
            act->type = act_KEY; act->packed_key = Pack_Key_Direction(MOX_KEY_LEFTUP);    driver_action_count++;
        }
        else if(stu_stricmp(p, "downleft") == 0)
        {
            act->type = act_KEY; act->packed_key = Pack_Key_Direction(MOX_KEY_LEFTDOWN);  driver_action_count++;
        }
        else if(stu_strnicmp(p, "click ", 6) == 0)
        {
            act->type = act_CLICK;
            if(!Parse_Click_Target(p + 6, &act->x, &act->y))
            {
                LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] %s:%d: bad click target (need X Y or Screen.Alias): %s", filepath, line_num, p);
                continue;
            }
            driver_action_count++;
        }
        else if(stu_strnicmp(p, "rclick ", 7) == 0)
        {
            act->type = act_RCLICK;
            if(!Parse_Click_Target(p + 7, &act->x, &act->y))
            {
                LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] %s:%d: bad rclick target (need X Y or Screen.Alias): %s", filepath, line_num, p);
                continue;
            }
            driver_action_count++;
        }
        else if(stu_strnicmp(p, "move ", 5) == 0)
        {
            act->type = act_MOVE;
            if(!Parse_Click_Target(p + 5, &act->x, &act->y))
            {
                LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] %s:%d: bad move target (need X Y or Screen.Alias): %s", filepath, line_num, p);
                continue;
            }
            driver_action_count++;
        }
        else if(stu_strnicmp(p, "wait_screen ", 12) == 0)
        {
            char *rest = Trim(p + 12);
            char  target[64];
            int   tlen = First_Token(rest, target, sizeof(target));
            int16_t sid;
            if(!Lookup_Screen_Id(target, &sid))
            {
                LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] %s:%d: wait_screen unknown screen: %s", filepath, line_num, target);
                continue;
            }
            act->type = act_WAIT_SCREEN;
            act->x = sid;
            act->wait_ms = Parse_State_Wait_Timeout(rest + tlen);
            driver_action_count++;
        }
        else if(stu_strnicmp(p, "wait_turn ", 10) == 0)
        {
            char *rest = Trim(p + 10);
            char *endp = NULL;
            long  target_turn = strtol(rest, &endp, 10);
            if(endp == rest || target_turn < 0)
            {
                LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] %s:%d: wait_turn bad number: %s", filepath, line_num, rest);
                continue;
            }
            act->type = act_WAIT_TURN;
            act->x = (int16_t)target_turn;
            act->wait_ms = Parse_State_Wait_Timeout(endp);
            driver_action_count++;
        }
        else if(stu_strnicmp(p, "wait_field ", 11) == 0)
        {
            char *rest = Trim(p + 11);
            char  target[DRIVER_ALIAS_NAME_MAX];
            int   tlen = First_Token(rest, target, sizeof(target));
            int16_t px, py;
            if(!Lookup_Alias_Point(target, &px, &py))
            {
                LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] %s:%d: wait_field unresolved name (need Screen.Alias in alias_points): %s", filepath, line_num, target);
                continue;
            }
            act->type = act_WAIT_FIELD;
            act->x = px;
            act->y = py;
            act->wait_ms = Parse_State_Wait_Timeout(rest + tlen);
            driver_action_count++;
        }
        else if(stu_strnicmp(p, "snapshot_at_stage ", 18) == 0)
        {
            char *rest = Trim(p + 18);
            char *endp = NULL;
            long  target_stage = strtol(rest, &endp, 10);
            char  name[48];
            int   nlen = 0;
            if((endp == rest) || (target_stage < 0))
            {
                LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] %s:%d: snapshot_at_stage bad number: %s", filepath, line_num, rest);
                continue;
            }
            endp = Trim(endp);
            nlen = First_Token(endp, name, sizeof(name));
            if(nlen == 0)
            {
                LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] %s:%d: snapshot_at_stage needs a NAME: %s", filepath, line_num, rest);
                continue;
            }
            act->type = act_SNAPSHOT_AT_STAGE;
            act->x = (int16_t)target_stage;
            stu_strcpy(act->snapshot_name, name);
            act->wait_ms = Parse_State_Wait_Timeout(endp + nlen);
            driver_action_count++;
        }
        else if(stu_strnicmp(p, "snapshot ", 9) == 0)
        {
            char *rest = Trim(p + 9);
            char  name[48];
            if(First_Token(rest, name, sizeof(name)) == 0)
            {
                LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] %s:%d: snapshot needs a NAME: %s", filepath, line_num, rest);
                continue;
            }
            act->type = act_SNAPSHOT;
            stu_strcpy(act->snapshot_name, name);
            driver_action_count++;
        }
        else if(stu_strnicmp(p, "wait_stage_below ", 17) == 0)
        {
            char *rest = Trim(p + 17);
            char *endp = NULL;
            long  target_stage = strtol(rest, &endp, 10);
            if((endp == rest) || (target_stage < 1))
            {
                LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] %s:%d: wait_stage_below bad number: %s", filepath, line_num, rest);
                continue;
            }
            act->type = act_WAIT_STAGE_BELOW;
            act->x = (int16_t)target_stage;
            act->wait_ms = Parse_State_Wait_Timeout(endp);
            driver_action_count++;
        }
        else if(stu_stricmp(p, "next_turn") == 0)
        {
            act->type = act_KEY;
            act->character = 'n';
            act->packed_key = Pack_Key_Char('n');
            driver_action_count++;
        }
        else if(stu_stricmp(p, "quit") == 0)
        {
            act->type = act_QUIT;
            act->packed_key = Pack_Key_Escape();
            driver_action_count++;
        }
        else if(stu_stricmp(p, "end") == 0)
        {
            act->type = act_END;
            driver_action_count++;
        }
        else if(stu_strnicmp(p, "type ", 5) == 0)
        {
            /* `type <string>` expands each character into an act_KEY.
               $VARNAME references are substituted at parse time. */
            char *raw = Trim(p + 5);
            char  expanded[DRIVER_MAX_VARVALUE * 2];
            const char *c;

            Expand_Vars(raw, expanded, sizeof(expanded));

            LOG_DEBUG(LOG_CAT_GENERAL, "[Automation Driver] %s:%d: type \"%s\" -> \"%s\"", filepath, line_num, raw, expanded);
            LOG_TRACE(LOG_CAT_GENERAL, "[Automation Driver] %s:%d: type \"%s\" -> \"%s\"", filepath, line_num, raw, expanded);

            for (c = expanded; *c != '\0'; c++)
            {
                if(driver_action_count >= DRIVER_MAX_ACTIONS) { break; }
                act = &driver_actions[driver_action_count];
                memset(act, 0, sizeof(*act));
                act->type = act_KEY;
                act->character = *c;
                act->packed_key = Pack_Key_Char(*c);
                driver_action_count++;
            }
            /* Skip the default driver_action_count++ below — we already did it. */
            continue;
        }
        else
        {
            LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] %s:%d: unknown action: %s", filepath, line_num, p);
            continue;
        }
    }

    fclose(fp);
    return 0;
}



/* ========================================================================= */
/*  Per-Frame Execution                                                      */
/* ========================================================================= */

/* CLAUDE: name for the current_screen enum, so an injected input's log line says WHICH screen it
   landed on (overland vs a self-terminating animation vs the Hall of Fame, etc.) instead of leaving
   us decoding frames to find out.  Values are the scr_* enum in MOM_SCR.h. */
static const char * Driver_Screen_Name(int16_t scr)
{
    switch(scr)
    {
        case scr_Continue:            return "Continue";
        case scr_Load_Screen:         return "Load";
        case scr_New_Game_Screen:     return "NewGame";
        case scr_Quit_To_DOS:         return "QuitToDOS";
        case scr_Hall_Of_Fame_Screen: return "HallOfFame";
        case scr_Settings_Screen:     return "Settings";
        case scr_City_Screen:         return "City";
        case scr_Armies_Screen:       return "Armies";
        case scr_Cities_Screen:       return "Cities";
        case scr_Quit:                return "Quit";
        case scr_Main_Screen:         return "MainScreen";
        case scr_Magic_Screen:        return "Magic";
        case scr_Road_Build:          return "RoadBuild";
        case scr_Production_Screen:   return "Production";
        case scr_Item_Screen:         return "Item";
        case scr_NextTurn:            return "NextTurn";
        case scr_Spellbook_Screen:    return "Spellbook";
        case scr_Advisor_Screen:      return "Advisor";
        case scr_Diplomacy_Screen:    return "Diplomacy";
        case scr_Test_Screen:         return "Test";
        case scr_PoC_Screen:          return "PoC";
        default:                      return "?";
    }
}

/* CLAUDE: log which field (if any) a game-coordinate point falls inside, at input time.  The field
   list belongs to whatever screen is up, so this reports what a click is about to hit.  Mirrors the
   replay field hit-test in ReMoM.c. */
static void Driver_Log_Field_Hit(unsigned long long t_now, int16_t px, int16_t py)
{
    int16_t fi;

    for(fi = 0; fi < fields_count; fi++)
    {
        if((px >= p_fields[fi].x1) && (px <= p_fields[fi].x2) && (py >= p_fields[fi].y1) && (py <= p_fields[fi].y2))
        {
            LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] t=%llu ms   -> hits field[%d] rect=(%d,%d)-(%d,%d) type=%d selectable=%d", t_now, fi, p_fields[fi].x1, p_fields[fi].y1, p_fields[fi].x2, p_fields[fi].y2, p_fields[fi].type, p_fields[fi].active_flag);
            return;
        }
    }
    LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] t=%llu ms   -> hits NO field (of %d)", t_now, fields_count);
}

void Automation_Driver_Frame(void)
{
    struct s_DeMoM_Action *act;
    int mox_key;
    char mox_character;
    uint32_t mox_mod;
    int16_t wx, wy;
    int window_x = 0;  /* Platform_Game_To_Window() outputs */
    int window_y = 0;

    if(!driver_active) { return; }
    if(driver_action_index >= driver_action_count)
    {
        driver_active = 0;
        LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] Scenario complete (%d actions)", driver_action_count);
        LOG_DEBUG(LOG_CAT_GENERAL, "[Automation Driver] Scenario complete (%d actions)", driver_action_count);
        LOG_TRACE(LOG_CAT_GENERAL, "[Automation Driver] Scenario complete (%d actions)", driver_action_count);
        quit_game_flag = ST_TRUE;
        return;
    }

    /* Wall-clock wait: idle until Platform_Get_Millies() reaches the target. */
    if(driver_wait_active)
    {
        if(Platform_Get_Millies() < driver_wait_until_ms)
        {
            return;
        }
        driver_wait_active = 0;
    }

    act = &driver_actions[driver_action_index];

    {
        unsigned long long t_now = (unsigned long long)Platform_Get_Millies();

        /* CLAUDE: context for every injected input -- WHICH screen it lands on.  This is the line that
           answers "did that escape hit the Hall of Fame or the animation?" without decoding frames. */
        LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] t=%llu ms [screen=%d %s, fields=%d]", t_now, current_screen, Driver_Screen_Name(current_screen), fields_count);

        switch(act->type)
        {
            case act_WAIT:
            {
                driver_wait_until_ms = Platform_Get_Millies() + act->wait_ms;
                driver_wait_active = 1;
                driver_action_index++;
                LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] t=%llu ms wait %llu ms", t_now, (unsigned long long)act->wait_ms);
                LOG_DEBUG(LOG_CAT_GENERAL, "[Automation Driver] t=%llu ms wait %llu ms", t_now, (unsigned long long)act->wait_ms);
                LOG_TRACE(LOG_CAT_GENERAL, "[Automation Driver] t=%llu ms wait %llu ms", t_now, (unsigned long long)act->wait_ms);
            } break;

            case act_WAIT_SCREEN:
            case act_WAIT_TURN:
            case act_WAIT_FIELD:
            {
                /* Poll the condition each frame; stay on this action until it holds
                   or the deadline passes. On the first frame, arm the deadline. */
                int satisfied = 0;
                if(!driver_poll_active)
                {
                    driver_poll_active = 1;
                    driver_poll_deadline_ms = Platform_Get_Millies() + act->wait_ms;
                }
                if(act->type == act_WAIT_SCREEN)    { satisfied = (current_screen == act->x); }
                else if(act->type == act_WAIT_TURN) { satisfied = (_turn >= act->x); }
                else                                { satisfied = Point_In_Any_Field(act->x, act->y); }

                if(satisfied)
                {
                    driver_poll_active = 0;
                    driver_action_index++;
                    LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] t=%llu ms wait satisfied (type=%d target=%d/%d)", t_now, act->type, act->x, act->y);
                }
                else if(Platform_Get_Millies() >= driver_poll_deadline_ms)
                {
                    driver_poll_active = 0;
                    driver_action_index++;
                    LOG_WARN(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] t=%llu ms TIMEOUT on state-aware wait (type=%d target=%d/%d) — advancing; current_screen=%d %s turn=%d", t_now, act->type, act->x, act->y, current_screen, Driver_Screen_Name(current_screen), _turn);
                }
                /* else: not yet — remain on this action and poll again next frame. */
            } break;

            case act_SNAPSHOT_AT_STAGE:
            {
                /* The wait and the write happen on the same tick: the first tick that sees the stage reached comes after that stage's
                   Draw and page flip and before the next Draw, so the picture is the same on every run however often the platform ticks. */
                if(!driver_poll_active)
                {
                    driver_poll_active = 1;
                    driver_poll_deadline_ms = Platform_Get_Millies() + act->wait_ms;
                }
                if(m_conquest_anim_stage >= act->x)
                {
                    driver_poll_active = 0;
                    driver_action_index++;
                    if(Write_Screen_Snapshot(act->snapshot_name) == 0)
                    {
                        LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] t=%llu ms snapshot '%s.bmp' at stage %d (target %d)", t_now, act->snapshot_name, m_conquest_anim_stage, act->x);
                    }
                }
                else if(Platform_Get_Millies() >= driver_poll_deadline_ms)
                {
                    driver_poll_active = 0;
                    driver_action_index++;
                    LOG_WARN(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] t=%llu ms TIMEOUT on snapshot_at_stage %d '%s' (stage=%d) — no snapshot written; current_screen=%d %s", t_now, act->x, act->snapshot_name, m_conquest_anim_stage, current_screen, Driver_Screen_Name(current_screen));
                }
            } break;

            case act_SNAPSHOT:
            {
                driver_action_index++;
                if(Write_Screen_Snapshot(act->snapshot_name) == 0)
                {
                    LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] t=%llu ms snapshot '%s.bmp' (current_screen=%d %s)", t_now, act->snapshot_name, current_screen, Driver_Screen_Name(current_screen));
                }
            } break;

            case act_WAIT_STAGE_BELOW:
            {
                if(!driver_poll_active)
                {
                    driver_poll_active = 1;
                    driver_poll_deadline_ms = Platform_Get_Millies() + act->wait_ms;
                }
                if(m_conquest_anim_stage < act->x)
                {
                    driver_poll_active = 0;
                    driver_action_index++;
                    LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] t=%llu ms stage %d is below %d", t_now, m_conquest_anim_stage, act->x);
                }
                else if(Platform_Get_Millies() >= driver_poll_deadline_ms)
                {
                    driver_poll_active = 0;
                    driver_action_index++;
                    LOG_WARN(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] t=%llu ms TIMEOUT on wait_stage_below %d (stage=%d); current_screen=%d %s", t_now, act->x, m_conquest_anim_stage, current_screen, Driver_Screen_Name(current_screen));
                }
            } break;

            case act_KEY:
            {
                mox_key = (int)(act->packed_key & 0xFF);
                mox_character = (char)((act->packed_key >> 8) & 0xFF);
                mox_mod = act->packed_key & 0xFFFF0000u;
                Platform_Keyboard_Buffer_Add_Key_Press(mox_key, mox_mod, mox_character);
                driver_action_index++;
                LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] t=%llu ms key '%c' (packed=0x%08X)", t_now, act->character, act->packed_key);
                LOG_DEBUG(LOG_CAT_GENERAL, "[Automation Driver] t=%llu ms key '%c' (packed=0x%08X)", t_now, act->character, act->packed_key);
                LOG_TRACE(LOG_CAT_GENERAL, "[Automation Driver] t=%llu ms key '%c' (packed=0x%08X)", t_now, act->character, act->packed_key);
            } break;

            case act_ESCAPE:
            {
                mox_key = (int)(act->packed_key & 0xFF);
                mox_character = (char)((act->packed_key >> 8) & 0xFF);
                mox_mod = act->packed_key & 0xFFFF0000u;
                Platform_Keyboard_Buffer_Add_Key_Press(mox_key, mox_mod, mox_character);
                driver_action_index++;
                LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] t=%llu ms escape", t_now);
                LOG_DEBUG(LOG_CAT_GENERAL, "[Automation Driver] t=%llu ms escape", t_now);
                LOG_TRACE(LOG_CAT_GENERAL, "[Automation Driver] t=%llu ms escape", t_now);
            } break;

            case act_ENTER:
            {
                mox_key = (int)(act->packed_key & 0xFF);
                mox_character = (char)((act->packed_key >> 8) & 0xFF);
                mox_mod = act->packed_key & 0xFFFF0000u;
                Platform_Keyboard_Buffer_Add_Key_Press(mox_key, mox_mod, mox_character);
                driver_action_index++;
                LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] t=%llu ms enter", t_now);
                LOG_DEBUG(LOG_CAT_GENERAL, "[Automation Driver] t=%llu ms enter", t_now);
                LOG_TRACE(LOG_CAT_GENERAL, "[Automation Driver] t=%llu ms enter", t_now);
            } break;

            case act_BACKSPACE:
            {
                mox_key = (int)(act->packed_key & 0xFF);
                mox_character = (char)((act->packed_key >> 8) & 0xFF);
                mox_mod = act->packed_key & 0xFFFF0000u;
                Platform_Keyboard_Buffer_Add_Key_Press(mox_key, mox_mod, mox_character);
                driver_action_index++;
                LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] t=%llu ms backspace", t_now);
                LOG_DEBUG(LOG_CAT_GENERAL, "[Automation Driver] t=%llu ms backspace", t_now);
                LOG_TRACE(LOG_CAT_GENERAL, "[Automation Driver] t=%llu ms backspace", t_now);
            } break;

            case act_CLICK:
            case act_RCLICK:
            {
                /* Game -> window through the platform's viewport (letterbox, DPI); User_Mouse_Handler() maps it back. */
                Platform_Game_To_Window(act->x, act->y, &window_x, &window_y);
                wx = (int16_t)window_x;
                wy = (int16_t)window_y;
                /* Warp the OS cursor — Platform_Event_Handler polls SDL_GetMouseState
                   every Get_Input cycle and overwrites pointer_x/y with the OS cursor
                   position.  Without warping, the second click in a row gets reverted
                   to wherever the user's real mouse is, breaking Scroll Field reads
                   (Find_Bar_Position uses Pointer_X at call time, not click coords). */
                Set_Pointer_Position(act->x, act->y);
                if(act->type == act_CLICK)
                {
                    platform_frame_mouse_buttons |= ST_LEFT_BUTTON;
                    /* CLAUDE: drive a synthetic button so polling input paths (Interpret_Mouse_Input
                       -> Mouse_Button -> Platform_Get_Mouse_Button_State) see the injected click, not
                       just the direct User_Mouse_Handler dispatch. platform_frame_mouse_buttons alone
                       is recording-only and is reset each pump before the polling read. */
                    Platform_Set_Synthetic_Mouse_Button(ST_LEFT_BUTTON);
                    LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] t=%llu ms click (%d, %d)", t_now, act->x, act->y);
                    Driver_Log_Field_Hit(t_now, act->x, act->y);  /* CLAUDE: log the field BEFORE the handler consumes/clears it */
                    User_Mouse_Handler(ST_LEFT_BUTTON, wx, wy);
                    LOG_DEBUG(LOG_CAT_GENERAL, "[Automation Driver] t=%llu ms click (%d, %d)", t_now, act->x, act->y);
                    LOG_TRACE(LOG_CAT_GENERAL, "[Automation Driver] t=%llu ms click (%d, %d)", t_now, act->x, act->y);
                }
                else
                {
                    platform_frame_mouse_buttons |= ST_RIGHT_BUTTON;
                    Platform_Set_Synthetic_Mouse_Button(ST_RIGHT_BUTTON);  /* CLAUDE: see click branch */
                    LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] t=%llu ms rclick (%d, %d)", t_now, act->x, act->y);
                    Driver_Log_Field_Hit(t_now, act->x, act->y);  /* CLAUDE: log the field BEFORE the handler consumes/clears it */
                    User_Mouse_Handler(ST_RIGHT_BUTTON, wx, wy);
                    LOG_DEBUG(LOG_CAT_GENERAL, "[Automation Driver] t=%llu ms rclick (%d, %d)", t_now, act->x, act->y);
                    LOG_TRACE(LOG_CAT_GENERAL, "[Automation Driver] t=%llu ms rclick (%d, %d)", t_now, act->x, act->y);
                }
                driver_action_index++;
            } break;

            case act_MOVE:
            {
                /* Warp the cursor only — no button, no User_Mouse_Handler. Useful for
                   hover UI and for cursor motion that reads better on the demo reel. */
                Set_Pointer_Position(act->x, act->y);
                driver_action_index++;
                LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] t=%llu ms move (%d, %d)", t_now, act->x, act->y);
                LOG_DEBUG(LOG_CAT_GENERAL, "[Automation Driver] t=%llu ms move (%d, %d)", t_now, act->x, act->y);
                LOG_TRACE(LOG_CAT_GENERAL, "[Automation Driver] t=%llu ms move (%d, %d)", t_now, act->x, act->y);
            } break;

            case act_QUIT:
            {
                quit_game_flag = ST_TRUE;
                driver_action_index++;
                LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] t=%llu ms quit", t_now);
                LOG_DEBUG(LOG_CAT_GENERAL, "[Automation Driver] t=%llu ms quit", t_now);
                LOG_TRACE(LOG_CAT_GENERAL, "[Automation Driver] t=%llu ms quit", t_now);
            } break;

            case act_END:
            {
                driver_active = 0;
                LOG_INFO(LOG_CAT_AUTOMATION_DRIVER, "[Automation Driver] t=%llu ms end — Automation Driver stopped", t_now);
                LOG_DEBUG(LOG_CAT_GENERAL, "[Automation Driver] t=%llu ms end — Automation Driver stopped", t_now);
                LOG_TRACE(LOG_CAT_GENERAL, "[Automation Driver] t=%llu ms end — Automation Driver stopped", t_now);
            } break;
        }
    }
}

int Automation_Driver_Active(void)
{
    return driver_active;
}

void Automation_Driver_Shutdown(void)
{
    driver_active = 0;
    driver_action_count = 0;
    driver_action_index = 0;
    driver_wait_until_ms = 0;
    driver_wait_active = 0;
    driver_poll_active = 0;
    driver_poll_deadline_ms = 0;
}
