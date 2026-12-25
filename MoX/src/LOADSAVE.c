/*
    WIZARDS.EXE
    seg050
    
    MoO2: Module: LOADSAVE
*/

#include "../../STU/src/STU_DBG.h"
#include "../../STU/src/STU_TST.h"

#include "../../STU/src/STU_LOG.h"
#include "../../STU/src/STU_GRAF.h"  /* STU_GRAF_Open_User / _User_LOF -- writable saves + MAGIC.SET */

#include "../../ext/stu_compat.h"

#include "DOS.h"
#include "EMS/EMS.h"  /* Map_EMM_Data() */
#include "MOM_DAT.h"
#include "MOX_DAT.h"  /* _players[]; _screen_seg; */
#include "MOX_SET.h"  /* magic_set */
#include "Util.h"

#include "../../MoM/src/MovePath.h"  /* struct s_MOVE_MODE_COST_MAPS */

#include "../../platform/include/Platform.h"

#include <assert.h>     /* assert() */
#include <math.h>       /* sqrt() */
#include <stddef.h>     /* NULL */
#include <stdio.h>      /* FILE; fclose(), fread(), fseek(); */
#include <stdlib.h>
#include <string.h>     /* memset(), stu_strcat(), stu_strcpy(); */
#include "LOADSAVE.h"

char str_SAVETEST_GAM__LOADSAVE[] = "SAVETEST.GAM";
char str_rb__LOADSAVE[] = "rb";
char str_wb__LOADSAVE[] = "wb";

// WZD dseg:2904
char str_SAVE__ovr050[] = "SAVE";
// WZD dseg:2909
char str_GAM__ovr050[] = ".GAM";
// WZD dseg:290E
char str_wb__ovr050[] = "wb";
// WZD dseg:2911
char str_MAGIC_SET__ovr050[] = "MAGIC.SET";
// WZD dseg:291B
char str_rb__ovr050[] = "rb";



uint8_t _save_gam[LEN_SAVE_GAM_FILE];

/* CLAUDE */  /* test-support -- when non-NULL, Load_Game() opens this file instead of deriving the name from the slot index. One-shot: cleared on use so normal slot loads are unaffected afterwards. Set by DeMoM's --combat mode to load named fixture saves (e.g. SAVECMBT.GAM). */
const char * g_load_save_gam_name_override = NULL;



// MGC o048p01
// WZD o050p01
void Save_Game(int16_t save_gam_idx)
{
    char file_name[LEN_FILE_NAME] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    char temp_string[LEN_TEMP_STRING] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    FILE * file_pointer = NULL;

    TRACE_ENTER();

    /* HACK */  /* ST_UNDEFINED is ReMoM's test save, SAVETEST.GAM; the asm only builds SAVE<n>.GAM */
    if(save_gam_idx == ST_UNDEFINED)
    {
        stu_strcpy(file_name, str_SAVETEST_GAM__LOADSAVE);
    }
    else
    {
        stu_itoa((save_gam_idx + 1), temp_string, 10);
        stu_strcpy(file_name, str_SAVE__ovr050);
        stu_strcat(file_name, temp_string);
        stu_strcat(file_name, str_GAM__ovr050);
    }

    file_pointer = STU_GRAF_Open_User(file_name, str_wb__ovr050);

    if(file_pointer == NULL)
    {
        LOG_ERROR(LOG_CAT_LOADSAVE, "Save_Game() failed to open \"%s\" for writing; the game was not saved", file_name);
        return;
    }

    stu_fwrite(_HEROES2[0], sizeof(struct s_HERO), NUM_HERO_TYPES, file_pointer);
    stu_fwrite(_HEROES2[1], sizeof(struct s_HERO), NUM_HERO_TYPES, file_pointer);
    stu_fwrite(_HEROES2[2], sizeof(struct s_HERO), NUM_HERO_TYPES, file_pointer);
    stu_fwrite(_HEROES2[3], sizeof(struct s_HERO), NUM_HERO_TYPES, file_pointer);
    stu_fwrite(_HEROES2[4], sizeof(struct s_HERO), NUM_HERO_TYPES, file_pointer);
    stu_fwrite(_HEROES2[5], sizeof(struct s_HERO), NUM_HERO_TYPES, file_pointer);
    stu_fwrite(&_num_players, 2, 1, file_pointer);
    stu_fwrite(&_landsize, 2, 1, file_pointer);
    stu_fwrite(&_magic, 2, 1, file_pointer);
    stu_fwrite(&_difficulty, 2, 1, file_pointer);
    stu_fwrite(&_cities, 2, 1, file_pointer);
    stu_fwrite(&_units, 2, 1, file_pointer);
    stu_fwrite(&_turn, 2, 1, file_pointer);
    stu_fwrite(&_unit, 2, 1, file_pointer);
    stu_fwrite(_players, 1224, NUM_PLAYERS, file_pointer);
    stu_fwrite(_world_maps, 4800, NUM_PLANES, file_pointer);
    stu_fwrite(connectivity_grid_land, 96, NUM_PLANES, file_pointer);
    stu_fwrite(connectivity_grid_sea, 96, NUM_PLANES, file_pointer);
    stu_fwrite(_landmasses, 2400, NUM_PLANES, file_pointer);
    stu_fwrite(_NODES, 48, NUM_NODES, file_pointer);
    stu_fwrite(_FORTRESSES, 4, NUM_FORTRESSES, file_pointer);
    stu_fwrite(_TOWERS, 4, NUM_TOWERS, file_pointer);
    stu_fwrite(_LAIRS, 24, NUM_LAIRS, file_pointer);
    stu_fwrite(_ITEMS, 50, NUM_ITEMS, file_pointer);
    stu_fwrite(_CITIES, 114, NUM_CITIES, file_pointer);
    stu_fwrite(_UNITS, 32, NUM_UNITS, file_pointer);
    stu_fwrite(_map_square_terrain_specials, 2400, NUM_PLANES, file_pointer);
    stu_fwrite(_square_explored, 2400, NUM_PLANES, file_pointer);
    Map_EMM_Data();
    stu_fwrite(movement_mode_cost_maps, sizeof(struct s_MOVE_MODE_COST_MAPS), NUM_PLANES, file_pointer);
    stu_fwrite(events_table, 100, 1, file_pointer);
    stu_fwrite(_map_square_flags, 2400, NUM_PLANES, file_pointer);
    stu_fwrite(&grand_vizier, 2, 1, file_pointer);
    stu_fwrite(_prefab_item_table, 1, 250, file_pointer);
    stu_fwrite(hero_names_table, sizeof(struct s_INACTV_HERO), NUM_HERO_TYPES, file_pointer);

    fclose(file_pointer);

    if(save_gam_idx != ST_UNDEFINED)  /* HACK */  /* ReMoM's test save would set Have_Save[-1] */
    {
        /* only the 8 save slots are marked in MAGIC.SET; the continue save (save_gam_idx 8) is not */
        if(save_gam_idx < NUM_SAVES)
        {
            magic_set.Have_Save[save_gam_idx] = ST_TRUE;
            file_pointer = STU_GRAF_Open_User(str_MAGIC_SET__ovr050, str_wb__ovr050);
            if(file_pointer == NULL)
            {
                LOG_ERROR(LOG_CAT_LOADSAVE, "Save_Game() failed to open \"MAGIC.SET\" for writing; the settings were not saved");
            }
            else
            {
                stu_fwrite(&magic_set, sizeof(struct s_MAGIC_SET), 1, file_pointer);
                fclose(file_pointer);
            }
        }
    }

    TRACE_EXIT();

}


// MGC o048p02
// WZD o050p02
void Load_Game(int16_t save_gam_idx)
{
    char file_name[LEN_FILE_NAME] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    char temp_string[LEN_TEMP_STRING] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    FILE * file_pointer = NULL;
    int32_t file_size = 0;
    int16_t file_size_flag = 0;
    const char * load_file_name = file_name;  /* the name actually opened: file_name, or the named-save override, which can be longer than LEN_FILE_NAME */

    TRACE_ENTER();

    /* _unit before the load, to compare with an OG-MoM trace, where the saved value lands through DOS (INT 21h) */
    LOG_INFO(LOG_CAT_LOADSAVE, "Load_Game _unit BEFORE = %d", _unit);

    /* CLAUDE */  /* --load trace point 3 of 3 -- right before g_load_save_gam_name_override is USED.
       save_gam_idx is logged alongside it because the override replaces only the FILENAME: the index
       keeps whatever the caller passed (scr_Continue passes 8, DeMoM's named-save path passes
       ST_UNDEFINED), and anything downstream keying off the index still sees the caller's value. */
    LOG_INFO(LOG_CAT_LOADSAVE, "[--load] USE Load_Game: save_gam_idx=%d  g_load_save_gam_name_override=%p \"%s\"", save_gam_idx, (void *)g_load_save_gam_name_override, (g_load_save_gam_name_override != NULL) ? g_load_save_gam_name_override : "(null)");

    if(g_load_save_gam_name_override != NULL)
    {
        load_file_name = g_load_save_gam_name_override;
        g_load_save_gam_name_override = NULL;
    }
    else
    if(save_gam_idx == ST_UNDEFINED)
    {
        stu_strcpy(file_name, str_SAVETEST_GAM__LOADSAVE);
    }
    else
    {
        stu_itoa((save_gam_idx + 1), temp_string, 10);
        stu_strcpy(file_name, str_SAVE__ovr050);
        stu_strcat(file_name, temp_string);
        stu_strcat(file_name, str_GAM__ovr050);
    }

    file_size_flag = ST_FALSE;

    LOG_INFO(LOG_CAT_LOADSAVE, "[--load] RESOLVED Load_Game: file_name=\"%s\"  save_gam_idx=%d  (override now %s)", load_file_name, save_gam_idx, (g_load_save_gam_name_override == NULL) ? "consumed/NULL" : "STILL SET");

    file_size = STU_GRAF_User_LOF(load_file_name);
    
    if(file_size != LEN_SAVE_GAM_FILE) { file_size_flag = ST_TRUE; }

    file_pointer = STU_GRAF_Open_User(load_file_name, str_rb__ovr050);
    if(file_pointer == NULL)
    {
        LOG_FATAL(LOG_CAT_LOADSAVE, "FATAL: Load_Game() failed to open file \"%s\"", load_file_name);
        stu_debugbreak();
    }

    stu_fread(_HEROES2[0], sizeof(struct s_HERO), NUM_HERO_TYPES, file_pointer);
    stu_fread(_HEROES2[1], sizeof(struct s_HERO), NUM_HERO_TYPES, file_pointer);
    stu_fread(_HEROES2[2], sizeof(struct s_HERO), NUM_HERO_TYPES, file_pointer);
    stu_fread(_HEROES2[3], sizeof(struct s_HERO), NUM_HERO_TYPES, file_pointer);
    stu_fread(_HEROES2[4], sizeof(struct s_HERO), NUM_HERO_TYPES, file_pointer);
    stu_fread(_HEROES2[5], sizeof(struct s_HERO), NUM_HERO_TYPES, file_pointer);
    stu_fread(&_num_players, 2, 1, file_pointer);
    stu_fread(&_landsize, 2, 1, file_pointer);
    stu_fread(&_magic, 2, 1, file_pointer);
    stu_fread(&_difficulty, 2, 1, file_pointer);
    stu_fread(&_cities, 2, 1, file_pointer);
    stu_fread(&_units, 2, 1, file_pointer);
    stu_fread(&_turn, 2, 1, file_pointer);
    stu_fread(&_unit, 2, 1, file_pointer);
    stu_fread(_players, 1224, NUM_PLAYERS, file_pointer);
    stu_fread(_world_maps, 4800, NUM_PLANES, file_pointer);
    stu_fread(connectivity_grid_land, 96, NUM_PLANES, file_pointer);
    stu_fread(connectivity_grid_sea, 96, NUM_PLANES, file_pointer);
    /* CLAUDE 2026-06-24: lifecycle trace; companion logs at ALLOC.c (allocate)
       and MAPGEN.c (after Build_Connectivity_Graphs).  See ALLOC.c for the why. */
    {
        char row[96 * 5];
        int plane, i, q;
        const unsigned char * tbls[2] = { (const unsigned char *)connectivity_grid_land, (const unsigned char *)connectivity_grid_sea };
        const char *         names[2] = { "connectivity_grid_land", "connectivity_grid_sea" };
        int t;
        LOG_INFO(LOG_CAT_LOADSAVE, "[connectivity_grids] event=load  (after stu_fread for both tables)");
        for (t = 0; t < 2; t++)
        {
            for (plane = 0; plane < NUM_PLANES; plane++)
            {
                q = 0;
                for (i = 0; i < 96; i++)
                {
                    q += snprintf(row + q, sizeof(row) - q, i ? ",%d" : "%d", (int)tbls[t][(plane * 96) + i]);
                }
                LOG_TRACE(LOG_CAT_LOADSAVE, "[connectivity_grids] event=load table=%s plane=%d bytes=%s", names[t], plane, row);
            }
        }
    }
    stu_fread(_landmasses, 2400, NUM_PLANES, file_pointer);
    stu_fread(_NODES, 48, NUM_NODES, file_pointer);
    stu_fread(_FORTRESSES, 4, NUM_FORTRESSES, file_pointer);
    stu_fread(_TOWERS, 4, NUM_TOWERS, file_pointer);
    stu_fread(_LAIRS, 24, NUM_LAIRS, file_pointer);
    stu_fread(_ITEMS, 50, NUM_ITEMS, file_pointer);
    stu_fread(_CITIES, 114, NUM_CITIES, file_pointer);
    stu_fread(_UNITS, 32, NUM_UNITS, file_pointer);
    stu_fread(_map_square_terrain_specials, 2400, NUM_PLANES, file_pointer);
    stu_fread(_square_explored, 2400, NUM_PLANES, file_pointer);
    Map_EMM_Data();
    stu_fread(movement_mode_cost_maps, sizeof(struct s_MOVE_MODE_COST_MAPS), NUM_PLANES, file_pointer);
    stu_fread(events_table, 100, 1, file_pointer);
    stu_fread(_map_square_flags, 2400, NUM_PLANES, file_pointer);
    stu_fread(&grand_vizier, 2, 1, file_pointer);
    stu_fread(_prefab_item_table, 1, 250, file_pointer);
    if(file_size_flag == ST_FALSE)
    {
        stu_fread(hero_names_table, sizeof(struct s_INACTV_HERO), NUM_HERO_TYPES, file_pointer);
    }
    else
    {
        /* OGBUG  a short (old-format) save clears the hero-names block with 545 (0x221) bytes, but it is 560 (35 x 16): the last 15 bytes keep the previous game's data */
        Clear_Memory((int8_t *)hero_names_table, 545);
    }

    stu_fclose(file_pointer);

    TRACE_EXIT();

}


void Read_SAVE_GAM(void)
{
    FILE * file_pointer = NULL;
    file_pointer = stu_fopen_ci(str_SAVETEST_GAM__LOADSAVE, str_rb__LOADSAVE);
    stu_fread(&_save_gam, LEN_SAVE_GAM_FILE, 1, file_pointer);
    stu_fclose(file_pointer);
}


void Write_SAVE_GAM(void)
{
    FILE * file_pointer = NULL;
    file_pointer = stu_fopen_ci(str_SAVETEST_GAM__LOADSAVE, str_wb__LOADSAVE);
    stu_fwrite(&_save_gam, LEN_SAVE_GAM_FILE, 1, file_pointer);
    stu_fclose(file_pointer);
}
