/**
 * ReMoM_Init.c — Shared engine initialization for ReMoM and DeMoM.
 *
 * Extracted from MOM_main() in ReMoM.c. This is the core init sequence
 * that both the full game and the windowless tool need:
 *   CONFIG.MOM -> sound config -> Init_Drivers -> Allocate_Data_Space -> resources
 */

#include "../MoX/src/AIL.h"  /* CLAUDE: AIL_MT32_ROMs_Available() */
#include "../MoX/src/CFG.h"
#include "../MoX/src/DOS.h"
#include "../MoX/src/EMS/EMS.h"
#include "../MoX/src/EXIT.h"
#include "../MoX/src/Graphics.h"
#include "../MoX/src/LBX_Load.h"
#include "../MoX/src/MOX_BASE.h"
#include "../MoX/src/MOM_DAT.h"
#include "../MoX/src/MOX_DEF.h"
#include "../MoX/src/MOX_SET.h"
#include "../MoX/src/MOX_TYPE.h"
#include "../MoX/src/SOUND.h"
#include "../MoX/src/Timer.h"

#include "../MoX/src/capture.h"
#include "../MoX/src/Fields.h"
#include "../MoX/src/Fonts.h"

#include "../MoM/src/ALLOC.h"
#include "../MoM/src/Init.h"
#include "../MoM/src/LOADER.h"
#include "../MoM/src/Settings.h"
#include "../STU/src/STU_DBG_MoM.h"  /* DBG_Print_MAGIC_SET() */

#include <stdio.h>

#include "../ext/stu_compat.h"

#include "../STU/src/STU_LOG.h"
#include "../STU/src/STU_GRAF.h"
#include "../platform/include/Platform.h"

#include "ReMoM_Init.h"

#ifdef STU_DEBUG
#include "../STU/src/STU_DBG.h"
#endif


extern char MOM_FONT_FILE[];



int ReMoM_Preflight_Game_Data(void)
{
    /* Small, high-signal set: if these can't be resolved, the player has not
       supplied the game data.  Kept minimal so a legitimately-present install
       never false-fails.  (Aligned with the installer PRD's presence check.) */
    static const char * const required[] =
    {
        "FONTS.LBX", "MAINSCRN.LBX", "WIZARDS.LBX", "SPELLDAT.LBX"
    };
    const int required_count = (int)(sizeof(required) / sizeof(required[0]));
    char missing_list[256];
    char message[768];
    int n_missing = 0;
    int i;

    missing_list[0] = '\0';
    for(i = 0; i < required_count; i++)
    {
        FILE * fp = STU_GRAF_Open_Asset(required[i], "rb");
        if(fp != NULL)
        {
            fclose(fp);
        }
        else
        {
            if(n_missing > 0)
            {
                stu_strcat(missing_list, ", ");
            }
            stu_strcat(missing_list, required[i]);
            n_missing++;
        }
    }

    if(n_missing == 0)
    {
        /* CLAUDE: FAT.OPL holds the instruments the music is played with (the Sound Blaster Pro 2 driver's timbres, ReMoM.ini [Audio]
           sound_card = sbpro2, the default).  Without it the game still runs, with sound effects but no music, so this warns and goes on. */
        FILE * timbre_fp = STU_GRAF_Open_Asset("FAT.OPL", "rb");
        if(timbre_fp != NULL)
        {
            fclose(timbre_fp);
        }
        else
        {
            LOG_WARN(LOG_CAT_GENERAL, "Preflight: missing FAT.OPL -- no music");
            Platform_Show_Error("ReMoM - No Music",
                                "ReMoM could not find FAT.OPL, the instruments the music is played with.\n\n"
                                "The game will run with sound effects but no music.\n\n"
                                "Copy the FAT.* files from your original\n"
                                "Master of Magic v1.31 installation into the folder\n"
                                "with your .LBX files.\n\n"
                                "See PLAYING.md for details.");
        }
        return 0;
    }

    snprintf(message, sizeof(message),
             "ReMoM could not find your Master of Magic game data.\n\n"
             "Missing: %s\n\n"
             "Copy every .LBX file and the FAT.* files from your original\n"
             "Master of Magic v1.31 installation into the same folder as\n"
             "the ReMoM executable (or set the REMOM_DATA_DIR environment\n"
             "variable to point at them).\n\n"
             "See PLAYING.md for details.",
             missing_list);

    LOG_ERROR(LOG_CAT_GENERAL, "Preflight: missing game data: %s", missing_list);
    Platform_Show_Error("ReMoM - Missing Game Data", message);
    return 1;
}



/* The writable per-user files ReMoM manages: CONFIG.MOM, MAGIC.SET, and the nine
   save slots.  Index 0/1 are the config files; 2..10 are SAVE1..SAVE9.GAM. */
#define REMOM_USER_SAVE_SLOTS 9
#define REMOM_USER_FILE_COUNT (2 + REMOM_USER_SAVE_SLOTS)

static void ReMoM_User_File_Name(int idx, char * out, size_t cap)
{
    if(idx == 0)
    {
        snprintf(out, cap, "%s", str_CONFIG_MOM);
    }
    else if(idx == 1)
    {
        snprintf(out, cap, "%s", str_MAGIC_SET);
    }
    else
    {
        snprintf(out, cap, "SAVE%d.GAM", idx - 1);
    }
}

void ReMoM_Seed_User_Files(void)
{
    int i;
    char name[32];

    /* Copy-if-absent from the discovered game data into the user data dir; the
       originals are never modified and this is a no-op under WINDOWLESS.  Covers
       CONFIG.MOM, MAGIC.SET, and any existing SAVE1-9.GAM that live alongside the
       game data (so saved games aren't orphaned on the move to per-user dirs). */
    for(i = 0; i < REMOM_USER_FILE_COUNT; i++)
    {
        ReMoM_User_File_Name(i, name, sizeof(name));
        STU_GRAF_Seed_User_File(name);
    }
}

void ReMoM_Reseed_User_Files(void)
{
    char backup_subdir[64];
    char name[32];
    time_t t;
    struct tm tmv;
    int i;
    int recopied = 0;

    /* Timestamped backup dir so successive --orig-files runs don't clobber. */
    t = time(NULL);
    if(stu_localtime(&t, &tmv) != NULL)
    {
        strftime(backup_subdir, sizeof(backup_subdir), "backup-%Y%m%d-%H%M%S", &tmv);
    }
    else
    {
        stu_strcpy(backup_subdir, "backup");
    }

    for(i = 0; i < REMOM_USER_FILE_COUNT; i++)
    {
        ReMoM_User_File_Name(i, name, sizeof(name));
        if(STU_GRAF_Backup_And_Reseed_User_File(name, backup_subdir))
        {
            recopied++;
        }
    }

    LOG_INFO(LOG_CAT_GENERAL,
             "--orig-files: re-copied %d file(s) from originals (prior copies backed up to %s/)",
             recopied, backup_subdir);
    fprintf(stderr,
            "ReMoM: --orig-files re-copied %d file(s) from your original Master of Magic\n"
            "       data; any existing copies were backed up to '%s/' in your ReMoM\n"
            "       data folder.\n",
            recopied, backup_subdir);
}

void ReMoM_Check_Data_Compat(void)
{
    STU_GRAF_Compat_Report report;
    char message[1024];

    STU_GRAF_Check_Data_Compat(&report);

    /* Empty embedded manifest, or every installed file matched a supported
       v1.31 distribution -> nothing to say. */
    if(!report.manifest_found || report.problem_count == 0)
    {
        return;
    }

    snprintf(message, sizeof(message),
             "ReMoM is built for Master of Magic v1.31, but some of your game\n"
             "data files don't match a recognized v1.31 distribution:\n\n"
             "%s\n\n"
             "The game will still start, but may behave unexpectedly.\n"
             "See PLAYING.md for the supported versions.",
             report.summary);

    LOG_WARN(LOG_CAT_GENERAL, "Data compatibility: %d file(s) flagged: %s",
             report.problem_count, report.summary);
    Platform_Show_Error("ReMoM - Data Compatibility", message);
}


/* CLAUDE: ReMoM.ini [Audio] sound_card (src/ReMoM.c), REMOM_SOUND_CARD_*; sbpro2 is the default */
static int remom_sound_card = REMOM_SOUND_CARD_SBPRO2;

const char * const remom_sound_card_names[REMOM_SOUND_CARD_COUNT] = { "config_mom", "sbpro2", "mt32", "sbpro", "adlib", "speaker", "gm" };

/* what INSTALL writes to CONFIG.MOM for each card: music I/O, card, IRQ; digital I/O, card, IRQ, DMA (the I/O, IRQ and DMA of a card that
   has none are 0, as INSTALL leaves them) */
static const struct
{
    uint16_t midi_io;
    uint16_t midi_id;
    uint16_t midi_irq;
    uint16_t digi_io;
    uint16_t digi_id;
    uint16_t digi_irq;
    uint16_t digi_dma;
    const char * description;
} remom_sound_cards[REMOM_SOUND_CARD_COUNT] =
{
    { 0,     0,  0, 0,     0,  0, 0, "" },
    { 0x220, 32, 7, 0x220, 32, 7, 1, "Sound Blaster Pro 2 (220h, IRQ 7, DMA 1): OPL3 music and sound effects" },
    { 0x330, 49, 2, 0x220, 32, 7, 1, "Roland MT-32 music (MPU-401 330h), Sound Blaster Pro 2 sound effects (220h, IRQ 7, DMA 1)" },
    { 0x220, 24, 7, 0x220, 24, 7, 1, "Sound Blaster Pro (220h, IRQ 7, DMA 1): stereo OPL2 music and sound effects" },
    { 0,     16, 0, 0,     0,  0, 0, "Ad Lib: mono OPL2 music, no sound effects" },
    { 0,     1,  0, 0,     1,  0, 0, "PC speaker: sound effects only (1.31 plays no music on the speaker)" },
    { 0x330, 48, 2, 0x220, 32, 7, 1, "General MIDI music (MPU-401 330h) on the system's MIDI synth, Sound Blaster Pro 2 sound effects (220h, IRQ 7, DMA 1)" }
};

void ReMoM_Set_Sound_Card(int sound_card)
{
    remom_sound_card = (sound_card >= 0 && sound_card < REMOM_SOUND_CARD_COUNT) ? sound_card : REMOM_SOUND_CARD_SBPRO2;
}


void ReMoM_Init_Engine(void)
{
    char found_file[LEN_STRING] = { 0 };
    char file_name[LEN_MAIN_SAVE_FILE_NAME] = { 0 };
    int16_t DIGI_ID = 0;
    int16_t MIDI_ID = 0;
    int16_t DIGI_DMA = 0;
    int16_t DIGI_IRQ = 0;
    int16_t DIGI_IO = 0;
    int16_t DIGI_DRV = 0;
    int16_t MIDI_IRQ = 0;
    int16_t MIDI_IO = 0;
    int16_t itr_savegams = 0;
    FILE *  file_handle = 0;
    int16_t MIDI_DMA = 0;
    int16_t MIDI_DRV = 0;

    EMM_Pages_Reserved = 158;

    // TODO(JimBalcomb,20260502)  MoO2  main_() |-> Check_Command_Line_Parameters_() ... if(strstr_(_cmd_line_saveset, aSeed) != 0) { _cmd_line_seed = Get_Value_From_String_(aSeed, _cmd_line_saveset); }

    /* CONFIG.MOM is optional (like MAGIC.SET): default to an empty/zeroed sound
       config, then overlay it from the file only if present.  A missing file no
       longer crashes -- the old `DIR(...) == 0` guard was dead (DIR never returns
       0), so the read ran unconditionally and stu_fread(NULL) was UB.  CLAUDE */
    memset(&config_mom, 0, sizeof(config_mom));
    file_handle = STU_GRAF_Open_User(str_CONFIG_MOM, str_RB);  /* CLAUDE: -> user-data */
    if(file_handle != NULL)
    {
        stu_fread(&config_mom, sizeof(struct s_CONFIG_MOM_18), 1, file_handle);
        stu_fclose(file_handle);
    }
    /* BEGIN:   CLAUDE */
    /* ReMoM default, not OG behaviour: CONFIG.MOM is taken as INSTALL's Sound Blaster Pro 2 choice (card code 32 for music and digital,
       220h, IRQ 7, DMA 1), so music plays with no setup: the YMF262 build of the AIL 2.14 driver with FAT.OPL, the path tests/ail_oracle/
       matches against OG 1.31 (PLAN-AIL-Port.md Phase 3).  It is the best the port plays: every other music card ends up on the same OPL3
       or on the mono OPL2 build (AIL.c AIL_register_driver), and Roland / General MIDI also wait at startup for a timbre upload to finish
       playing (SOUND.c), which never finishes where there is no audio stream.
       With ReMoM.ini [Audio] sound_card = config_mom, a CONFIG.MOM with a card chosen is used as it is, and only a missing or all-zero one
       ("no sound card" -- the shipped asset is 20 zero bytes) gets the Sound Blaster Pro 2.
       The other sound_card values are INSTALL's other choices (remom_sound_cards above): mt32 (Roland MT-32 music with the Sound Blaster
       Pro 2's effects; AIL.c plays it with Munt), sbpro (two OPL2s in stereo), adlib, speaker and gm (General MIDI on the system's synth). */
    {
        int card = remom_sound_card;

        if(card == REMOM_SOUND_CARD_CONFIG_MOM && config_mom.MIDI_ID == 0 && config_mom.DIGI_ID == 0)
        {
            card = REMOM_SOUND_CARD_SBPRO2;         /* CONFIG.MOM missing or no sound card */
        }
        if(card != REMOM_SOUND_CARD_CONFIG_MOM)
        {
            LOG_INFO(LOG_CAT_STU_SND, "Sound card: %s ([Audio] sound_card = %s%s; CONFIG.MOM has music card %u, digital card %u)", remom_sound_cards[card].description, remom_sound_card_names[remom_sound_card], (card != remom_sound_card) ? ", CONFIG.MOM missing or no sound card" : "", (unsigned)config_mom.MIDI_ID, (unsigned)config_mom.DIGI_ID);
            config_mom.MIDI_IO = remom_sound_cards[card].midi_io;
            config_mom.MIDI_ID = remom_sound_cards[card].midi_id;
            config_mom.MIDI_IRQ = remom_sound_cards[card].midi_irq;
            config_mom.DIGI_IO = remom_sound_cards[card].digi_io;
            config_mom.DIGI_ID = remom_sound_cards[card].digi_id;
            config_mom.DIGI_IRQ = remom_sound_cards[card].digi_irq;
            config_mom.DIGI_DMA = remom_sound_cards[card].digi_dma;
        }
    }
    /* The Roland MT-32 (card code 49) is played by Munt and needs its ROMs.  Without them the music is the Sound Blaster Pro 2's: the Roland
       driver's start-up sequence (SOUND.c, SNDDRV.LBX entry 20) asks for timbres FAT.OPL does not have, and the game stops on
       SND_Timbre_Missing.  The sound effects stay as chosen. */
    if(config_mom.MIDI_ID == 49 && AIL_MT32_ROMs_Available() == 0)
    {
        LOG_WARN(LOG_CAT_STU_SND, "Sound card: Roland MT-32 music chosen, but its ROMs are missing -- the music is the Sound Blaster Pro 2's (220h)");
        config_mom.MIDI_IO = 0x220;
        config_mom.MIDI_ID = 32;
        config_mom.MIDI_IRQ = 7;
    }
    /* General MIDI (card codes 48 and 56) is the MT-32 driver's MIDI on the system's MIDI synth (AIL.c).  Where there is none, the music is
       the Sound Blaster Pro 2's: like the Roland's, its start-up sequence would ask for timbres FAT.OPL does not have. */
    AIL_Set_General_MIDI((config_mom.MIDI_ID == 48 || config_mom.MIDI_ID == 56) ? 1 : 0);
    if((config_mom.MIDI_ID == 48 || config_mom.MIDI_ID == 56) && AIL_General_MIDI_Available() == 0)
    {
        LOG_WARN(LOG_CAT_STU_SND, "Sound card: General MIDI music chosen, but this system has no MIDI synth ReMoM can use -- the music is the Sound Blaster Pro 2's (220h)");
        AIL_Set_General_MIDI(0);
        config_mom.MIDI_IO = 0x220;
        config_mom.MIDI_ID = 32;
        config_mom.MIDI_IRQ = 7;
    }
    /* END:     CLAUDE */

    Load_MAGIC_SET();

#ifdef STU_DEBUG
    DBG_Print_MAGIC_SET("ReMoM_Init_Engine after Load_MAGIC_SET");
#endif

    MIDI_IO = config_mom.MIDI_IO;
    MIDI_IRQ = config_mom.MIDI_IRQ;
    MIDI_DMA = ST_UNDEFINED;
    MIDI_ID = config_mom.MIDI_ID;
    switch(MIDI_ID)
    {
        case 0:
        {
            MIDI_DRV = SND_NONE;
            MIDI_IO = ST_UNDEFINED;
            MIDI_IRQ = ST_UNDEFINED;
            MIDI_DMA = ST_UNDEFINED;
        } break;
        case 1:
        {
            MIDI_DRV = SND_Speaker;
            MIDI_IO = ST_UNDEFINED;
            MIDI_IRQ = ST_UNDEFINED;
            MIDI_DMA = ST_UNDEFINED;
        } break;
        case 16:
        {
            MIDI_DRV = SND_AdLib;
            MIDI_IO = ST_UNDEFINED;
            MIDI_IRQ = ST_UNDEFINED;
            MIDI_DMA = ST_UNDEFINED;
        } break;
        case 18:
        {
            MIDI_DRV = SND_SB;
            MIDI_IRQ = ST_UNDEFINED;
            MIDI_DMA = ST_UNDEFINED;
        } break;
        case 24:
        {
            MIDI_DRV = SND_SBPro;
            MIDI_IRQ = ST_UNDEFINED;
            MIDI_DMA = ST_UNDEFINED;
        } break;
        case 25:
        {
            MIDI_DRV = SND_PAS;
            MIDI_IO = ST_UNDEFINED;
            MIDI_IRQ = ST_UNDEFINED;
            MIDI_DMA = ST_UNDEFINED;
        } break;
        case 32:
        {
            MIDI_DRV = SND_SBPro2;
            MIDI_IRQ = ST_UNDEFINED;
            MIDI_DMA = ST_UNDEFINED;
        } break;
        case 33:
        {
            MIDI_DRV = SND_PAS16;
            MIDI_IO = ST_UNDEFINED;
            MIDI_IRQ = ST_UNDEFINED;
            MIDI_DMA = ST_UNDEFINED;
        } break;
        case 34:
        {
            MIDI_DRV = SND_ALG;
            MIDI_IO = ST_UNDEFINED;
            MIDI_IRQ = ST_UNDEFINED;
            MIDI_DMA = ST_UNDEFINED;
        } break;
        case 48:
        {
            MIDI_DRV = SND_GMIDI;
            MIDI_DMA = ST_UNDEFINED;
        } break;
        case 49:
        {
            MIDI_DRV = SND_Roland;
            MIDI_DMA = ST_UNDEFINED;
        } break;
        case 56:
        {
            MIDI_DRV = SND_GMIDI;
            MIDI_DMA = ST_UNDEFINED;
        } break;
    }
    if(MIDI_DRV == SND_Roland)
    {
        DOS_PrintString(str_Initializing_Roland_Drivers);
        Mark_Time();
        Release_Time(2);
    }
    DIGI_IO = config_mom.DIGI_IO;
    DIGI_IRQ = config_mom.DIGI_IRQ;
    DIGI_DMA = config_mom.DIGI_DMA;
    DIGI_ID = config_mom.DIGI_ID;
    switch(DIGI_ID)
    {
        case 0:
        {
            DIGI_DRV = SND_NONE;
            DIGI_IO = ST_UNDEFINED;
            DIGI_IRQ = ST_UNDEFINED;
            DIGI_DMA = ST_UNDEFINED;
        } break;
        case 1:
        {
            DIGI_DRV = SND_Speaker;
            DIGI_IO = ST_UNDEFINED;
            DIGI_IRQ = ST_UNDEFINED;
            DIGI_DMA = ST_UNDEFINED;
        } break;
        case 16:
        {
            DIGI_DRV = SND_NONE;
            DIGI_IO = ST_UNDEFINED;
            DIGI_IRQ = ST_UNDEFINED;
            DIGI_DMA = ST_UNDEFINED;
        } break;
        case 18:
        {
            DIGI_DRV = SND_SB;
        } break;
        case 24:
        {
            DIGI_DRV = SND_SBPro;
        } break;
        case 25:
        {
            DIGI_DRV = SND_PAS;
            DIGI_IO = ST_UNDEFINED;
        } break;
        case 32:
        {
            DIGI_DRV = SND_SBPro2;
            MIDI_IRQ = DIGI_IRQ;
            MIDI_DMA = DIGI_DMA;
        } break;
        case 33:
        {
            DIGI_DRV = SND_PAS16;
            DIGI_IO = ST_UNDEFINED;
        } break;
        case 34:
        {
            DIGI_DRV = SND_ALG;
        } break;
        case 48:
        case 49:
        {
            DIGI_DRV = SND_Roland;
            DIGI_IO = ST_UNDEFINED;
            DIGI_IRQ = ST_UNDEFINED;
            DIGI_DMA = ST_UNDEFINED;
        } break;
        case 56:
        {
            DIGI_DRV = SND_GMIDI;
            DIGI_IO = ST_UNDEFINED;
            DIGI_IRQ = ST_UNDEFINED;
            DIGI_DMA = ST_UNDEFINED;
        } break;
    }
    if(MIDI_DRV == SND_AdLib)
    {
        DIGI_DRV = SND_AdLib;
    }
    if((magic_set.sound_channels > 2) || (magic_set.sound_channels < 0))
    {
        magic_set.sound_channels = 0;
    }

    magic_set.input_type = 1;  /* OG-MoM v1.31 is hard-coded to 'keyboard and mouse' */

    for(itr_savegams = 1; itr_savegams < 9; itr_savegams++)
    {
        if(magic_set.Have_Save[(itr_savegams - 1)] != ST_FALSE)
        {
            stu_itoa(itr_savegams, found_file, 10);
            stu_strcpy(file_name, str_SAVE_NAME);
            stu_strcat(file_name, found_file);
            stu_strcat(file_name, str_SAVE_EXT);
            STU_GRAF_User_DIR(file_name, found_file);  /* CLAUDE: save-scan -> user-data */
            if(found_file[0] == '\0')
            {
                magic_set.Have_Save[(itr_savegams - 1)] = ST_FALSE;
                stu_strcpy(magic_set.Save_Names[(itr_savegams - 1)], empty_string__MAIN);
                file_handle = STU_GRAF_Open_User(str_MAGIC_SET, str_WB);  /* CLAUDE: -> user-data */
                fwrite(&magic_set, sizeof(struct s_MAGIC_SET), 1, file_handle);
                fclose(file_handle);
            }
        }
    }

    EMM_Set_Minimum(2700);
    RAM_Set_Minimum(583);
    magic_set.input_type = 1;
    magic_set.sound_channels = 2;
    Init_Drivers(magic_set.input_type, magic_set.sound_channels, MOM_FONT_FILE, MIDI_DRV, MIDI_IO, MIDI_IRQ, MIDI_DMA, DIGI_DRV, DIGI_IO, DIGI_IRQ, DIGI_DMA);

    Release_Version();

    Allocate_Data_Space(6100);

    // Disable_Cancel();
    /* CLAUDE */ /* REBUG */ Enable_Cancel();  /* asm: MAGIC _main  call j_Allocate_Data_Space / call Enable_Cancel / call Load_Palette -- MAGIC.EXE never calls Disable_Cancel; with it, ESC returned -1 from Get_Input and could not skip the logos or the intro */

    Load_Palette(0, ST_UNDEFINED, 0);
    Apply_Palette();

    Load_MGC_Resources();

    Load_TERRSTAT();
    Load_SPELLDAT();

    /*
        Load_WZD_Resources() relocated -- this is the line that turned the MGC path into the merged path.
        It belongs in a WIZARDS.EXE-path function that --load/--continue will
        dispatch to. Until that Run_WIZARDS() split lands, --load/--continue
        are broken: no WZD resources loaded.
        Readded in the section case scr_Continue in MOM_SCR.c
    */
}
