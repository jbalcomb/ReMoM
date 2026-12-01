/*
    WIZARDS.EXE
        seg038  "SOUND"

MoO2
    Module: sound

*/

#include "../../STU/src/STU_DBG.h"
#include "../../STU/src/STU_LOG.h"  /* CLAUDE */
#include "../../STU/src/STU_GRAF.h"  /* CLAUDE: STU_GRAF_Open_Asset -- the timbre file is found on the data-folder search path */

#include "../../ext/stu_compat.h"

#include "AIL.h"
#include "Allocate.h"
#include "EXIT.h"
#include "GFILE.h"
#include "LBX_Load.h"
#include "MOX_DEF.h"
#include "MOX_T4.h"
#include "MOX_TYPE.h"

#include <stdio.h>      /* FILE; fclose(); */
#include <stdlib.h>
#include <string.h>     /* memset(), stu_strcat(), stu_strcpy(); */

#include "SOUND.h"

#include "../../platform/include/Platform.h"

/* CLAUDE: GFILE.c's handle, which gfread / gfseek / gfclose use (set by gfopen) */
extern FILE * _gf_fhandle;



// // C:\STU\devel\Audio Interface Library (AIL)\AIL2\A214_D3\AIL.H
// // typedef struct
// // {
// //    unsigned min_API_version;
// //    unsigned drvr_type;
// //    char data_suffix[4];
// //    void far *dev_name_table;
// //    int default_IO;
// //    int default_IRQ;
// //    int default_DMA;
// //    int default_DRQ;
// //    int service_rate;
// //    unsigned display_size;
// // }  
// // drvr_desc;
// typedef struct
// {
//     /* 00 */  uint16_t min_API_version;
//     /* 02 */  uint16_t drvr_type;
//     /* 04 */  int16_t data_suffix;
//     /* 08 */  void * dev_name_table;
//     /* 0C */  int16_t default_IO;
//     /* 0E */  int16_t default_IRQ;
//     /* 10 */  int16_t default_DMA;
//     /* 12 */  int16_t default_DRQ;
//     /* 14 */  int16_t svc_rate;
//     /* 16 */  uint16_t display_size;
//     /* 18 */
// }  AIL_drvr_desc;



// WZD dseg:82A8                                                 BEGIN:  seg038 - Initialized Data  (SOUND)

// WZD dseg:82A8
int16_t AIL_mdi_driver = 0;

// WZD dseg:82AA
int16_t AIL_dig_driver = 0;

// WZD dseg:82AC
// MoO2  Module: sound  signed integer (4 bytes) soundOn  Address: 02:0017C380
// MoO2  Module: sound  signed integer (4 bytes) audioInitialized  Address: 02:0017C39C
int16_t audio_initialized = ST_FALSE;

// WZD dseg:82AE
int16_t midi_driver_handle = ST_UNDEFINED;

// WZD dseg:82B0
int16_t digi_driver_handle = ST_UNDEFINED;

// WZD dseg:82B2
int16_t sequence_handle = -2;

// WZD dseg:82B4 FE FF                                           dw 0FFFEh

// WZD dseg:82B6
char * state_table_pointer = ST_NULL;

// WZD dseg:82BA 00                                              db 0
// WZD dseg:82BB 00                                              db 0
// WZD dseg:82BC 00                                              db 0
// WZD dseg:82BD 00                                              db 0

// WZD dseg:82BE
int16_t SND_Driver_Count = 0;

// WZD dseg:82C0
char BLASTER__tokens[] = "AIDT";

// WZD dseg:82C5 00                                              align 2

// WZD dseg:82C6
int16_t BLASTER__base[] = { 16, 10, 10, 10 };
// WZD dseg:82C6                                                                                         ; BLASTER.C static variable
// WZD dseg:82CE BE E8 C0 E8 C2 E8 CA E8                         cnst_TARGETS dw offset static_t.default_IO, offset static_t.default_IRQ, offset static_t.default_DMA, offset static_type
// WZD dseg:82CE                                                                                         ; DATA XREF: _AIL_board_ID+F8^r
// WZD dseg:82CE                                                                                         ; BLASTER.C static variable

// WZD dseg:82D6
char snddrv_lbx_file__seg038[] = "SNDDRV.LBX";

// WZD dseg:82E0
/*
BCPP string optimizer - null terminator for snddrv_lbx_file__seg038[]
*/
char str_empty_string__seg038[] = "";

// WZD dseg:82E1
char str_prefix_GTL_filename[] = "FAT.";
// WZD dseg:82E6 72 62 00                                        cnst_RB8 db 'rb',0                      ; DATA XREF: Play_Sound:loc_31D5F^o
// WZD dseg:82E6                                                                                         ; should use dseg:28b8
// WZD dseg:82E9 42 4C 41 53 54 45 52 00                         cnst_BLASTER_envvar db 'BLASTER',0      ; DATA XREF: _AIL_board_ID+9^o
// WZD dseg:82E9                                                                                         ; BLASTER.C character constant
// WZD dseg:82F1 30 31 32 33 34 35 36 37 38 39 41 42 43 44 45 46+cnst_BLASTER_numbers db '0123456789ABCDEF',0
// WZD dseg:82F1 00                                                                                      ; DATA XREF: _AIL_board_ID+BC^r
// WZD dseg:82F1                                                                                         ; BLASTER.C character constant

// WZD dseg:8302
// drake178: cnst_SND_Error01 ... cnst_SND_Error10
// // char * str_allocation_errors[] =
// // ISO C++11 does not allow conversion from string literal to 'char *'clang(-Wwritable-strings)
// char const * str_allocation_errors[] =
static char * audio_error_messages[] =
{
    "You selected an invalid sound driver, ",
    "reconfigure hardware options",
    "You selected an invalid digi driver, ",
    "Sound driver is not a valid XMIDI driver, ",
    "Digi driver is not a valid DSP driver, ",
    "Music ",
    "I/O parameters are incorrect, ",
    "Music I/O parameters are incorrect, ",
    "Digi Driver ",
    // "Not a valid",
    /* CLAUDE */ /* REBUG */ "Not a valid sound file",  /* asm: dseg:8417 -- one string; dseg:8422 (" sound file", the next entry) is its tail, which BCPP's string merging shares */
    " sound file",
    // "Couldn',27h,'t load XMIDI file",
    /* CLAUDE */ /* REBUG */ "Couldn't load XMIDI file",  /* asm: dseg:842E 'Couldn',27h,'t load XMIDI file' -- 27h is the apostrophe in IDA's db syntax */
    "Sequence did not register",
    "Timbre not found",
    "Could not load",
    "Not a valid",
    "Could not load sound file"
};

// WZD dseg:84A7 00                                              align 2

// WZD dseg:84A7                                                 END:  seg038 - Initialized Data  (SOUND)



// WZD dseg:E8B0                                                 BEGIN:  seg038 - Uninitialized Data  (SOUND)

// WZD dseg:E8B0 00 00                                           STATIC__len dw 0

// WZD dseg:E8B2 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00+static_t AIL_drvr_desc <0>              ; DATA XREF: dseg:BLASTER__targets^o ...
// WZD dseg:E8B2 00 00 00 00 00 00 00 00                                                                 ; BLASTER.C static variable

// WZD dseg:E8CA
int16_t BLASTER__type;
// WZD dseg:E8CA                                                                                         ; BLASTER.C static variable

// WZD dseg:E8CC 00 00 00 00 00 00                               STATIC__GTL_hdr GTL_Header_Record <0>

// WZD dseg:E8D2
char SND_tbank_suffix[22];

// WZD dseg:E8E8
uint16_t * timb_ptr;

// WZD dseg:E8EC 00 00 00 00                                     SND_Timbre_Data@ dd 0
char * timb;

// WZD dseg:E8F0
SAMB_ptr SND_AIL_Digi_Driver;
// WZD dseg:E8F4
SAMB_ptr SND_AIL_MIDI_Driver;
// WZD dseg:E8F8
drvr_desc * SND_Digi_drvr_desc;
// WZD dseg:E8FC
drvr_desc * SND_MIDI_drvr_desc;
// WZD dseg:E900
SAMB_ptr digi_sound_buffer;
// WZD dseg:E904
SAMB_ptr midi_sound_buffer;

// WZD dseg:E908
char GTL_filename[16];

// WZD dseg:E918
// drake178: SND_TBank_Handle
/*
Global Timbre Library file
*/
FILE * GTL;

// WZD dseg:E918                                                 END:  seg038 - Uninitialized Data  (SOUND)



/*
    WIZARDS.EXE  seg038
*/

// WZD s38p01
// drake178: _AIL_load_timbre()
/*
NOT an AIL library function

loads a timbre into a global buffer so it can be
installed to an XMIDI device (non-stdio static memory
modification of a function from the AIL examples)
returns a pointer to the timbre data or NULL
source: miles214\examples\xplay.c
C:\STU\devel\Audio Interface Library (AIL)\AIL2\A214_D3\MIXDEMO.C
*/
// C:\STU\devel\Audio Interface Library (AIL)\AIL2\A214_D3\MIXDEMO.C
// C:\STU\devel\Audio Interface Library (AIL)\AIL2\A214_D3\XPLAY.C
/***************************************************************/

//
// Standard C routine for Global Timbre Library access
//

// static void far *load_global_timbre(FILE *GTL, unsigned bank, unsigned patch)
/* CLAUDE */ static void * load_global_timbre(FILE * GTL, uint16_t bank, uint16_t patch)  /* asm: bank, patch are words (cmp ax,[bp+bank] after cbw) */
{
    // unsigned far * timb_ptr = 0;
    /* CLAUDE */ /* REBUG */ /* asm: no local -- the timbre goes to the static buffer dword_45388 (timb_ptr, Allocate_Space(20) in Audio_Init) */
    // static unsigned len = 0;
    /* CLAUDE */ static uint16_t len = 0;  /* asm: STATIC__len dw 0 -- one word; gfread(&len, 2, 1) fills it */

    static struct                   // GTL file header entry structure
    {
        char patch;
        char bank;
        unsigned long offset;
    }
    GTL_hdr;
    /* CLAUDE */ /* REBUG */ static uint8_t GTL_hdr_bytes[6];  /* asm: gfread(STATIC__GTL_hdr, 6, 1) -- the record is 6 bytes packed; the struct above is 8 (padding), 16 where long is 8 */

    if(GTL == NULL)                 // if no GTL, return failure
    {
        return NULL;
    }

    // rewind(GTL);                    // else rewind to GTL header
    gfseek(GTL, 0L, SEEK_SET);

    do                              // search file for requested timbre
    {
        // gfread(&GTL_hdr,sizeof(GTL_hdr),1,GTL);
        /* BEGIN:   CLAUDE */
        /* REBUG */  /* asm: push 1 / push 6 / push dseg:E8CC / call gfread; then byte_4536D (+1) is the bank, byte_4536C (+0) the patch, both cbw'd */
        gfread(GTL_hdr_bytes, 6, 1, GTL);
        GTL_hdr.patch = (char)GTL_hdr_bytes[0];
        GTL_hdr.bank = (char)GTL_hdr_bytes[1];
        GTL_hdr.offset = (unsigned long)GTL_hdr_bytes[2] | ((unsigned long)GTL_hdr_bytes[3] << 8) | ((unsigned long)GTL_hdr_bytes[4] << 16) | ((unsigned long)GTL_hdr_bytes[5] << 24);
        /* END:     CLAUDE */
        if(GTL_hdr.bank == -1)
        {
            return NULL;            // timbre not found, return NULL
        }
    }
    while(
        (GTL_hdr.bank != bank) ||
        (GTL_hdr.patch != patch)
    );

    gfseek(GTL, GTL_hdr.offset, SEEK_SET);
    gfread(&len, 2, 1, GTL);        // timbre found, read its length

    // timb_ptr = farmalloc(len);      // allocate memory for timbre ..
    // C6011 Dereferencing NULL pointer 'timb_ptr'.
    // timb_ptr = malloc(len);
    // if(timb_ptr == NULL)
    // {
    //     STU_DEBUG_BREAK();
    //     return timb_ptr;
    // }
    /* CLAUDE */ /* REBUG */  /* asm: les bx,[dword_45388] / mov [es:bx],len -- no allocation: the global timb_ptr */

    *timb_ptr = len;
                                    // and load it
    gfread((timb_ptr + 1), (len - 2), 1, GTL);

    // if(ferror(GTL))                 // return NULL if any errors
    //     return NULL;                // occurred
    // else
    //     return timb_ptr;            // else return pointer to timbre
    return timb_ptr;
}

/***************************************************************/


// WZD s38p02
// drake178: Audio_Init()
/*
; initializes the sound system, loads drivers,
; and sets up the Audio Interface Library resources
; returns 1
*/
int16_t Audio_Init(int16_t midi_driver, int16_t sound_channels, int16_t midi_io, int16_t midi_irq, int16_t midi_dma, int16_t digi_driver, int16_t digi_io, int16_t digi_irq, int16_t digi_dma)
{
    int16_t use_digi_dma = 0;
    int16_t use_digi_irq = 0;
    int16_t use_digi_io = 0;
    int16_t prev_digi_irq = 0;
    int16_t prev_digi_dma = 0;
    int16_t prev_digi_io = 0;
    int16_t prev_midi_dma = 0;
    int16_t prev_midi_irq = 0;
    int16_t prev_midi_io = 0;
    int16_t use_midi_dma = 0;
    int16_t use_midi_irq = 0;
    int16_t use_midi_io = 0;
    uint32_t state_table_size = 0;  // AIL  unsigned long state_size;
    char * timbre_cache_pointer = 0;
    int16_t digi_set = 0;
    SAMB_ptr timb_seg = 0;
    char * state_table = 0;  // AIL  char far *state[8];
    char * timbre_cache = 0;
    int16_t midi_set = 0;
// GMIDI_Timbre_Init= word ptr -6
    SAMB_ptr gmidi_timbre_init = 0;                 /* CLAUDE: the asm's own slot (var_6), which the reconstruction had folded into roland_timbre_init */
    SAMB_ptr roland_timbre_init = 0;
    int16_t sound_blaster_type = 0;
    uint16_t timbre_cache_size = 0;  // _DI_  AIL  unsigned tc_size;

    midi_set = ST_FALSE;
    digi_set = ST_FALSE;

    AIL_mdi_driver = midi_driver;
    AIL_dig_driver = digi_driver;

    if(audio_initialized != ST_FALSE)
    {
        return ST_TRUE;
    }

    if(
        (midi_io != ST_UNDEFINED)
        ||
        (midi_irq != ST_UNDEFINED)
        ||
        (midi_dma != ST_UNDEFINED)
    )
    {
        midi_set = ST_TRUE;
        use_midi_io = midi_io;
        use_midi_irq = midi_irq;
        use_midi_dma = midi_dma;
    }


    if(
        (digi_io != ST_UNDEFINED)
        ||
        (digi_irq != ST_UNDEFINED)
        ||
        (digi_dma != ST_UNDEFINED)
    )
    {
        digi_set = ST_TRUE;
        use_digi_io = digi_io;
        use_digi_irq = digi_irq;
        use_digi_dma = digi_dma;
    }

    // if(
    //     (midi_driver == SND_NONE)
    //     &&
    //     (digi_driver == SND_NONE)
    // )
    // {
    //     SND_Driver_Count = 0;
    //     return ST_TRUE;
    // }
    //
    //
    // if(
    //     (sound_channels == 1)
    //     &&
    //     (digi_driver == SND_NONE)
    // )
    // {
    //     SND_Driver_Count = 0;
    //     return ST_TRUE;
    // }
    //
    // if(midi_driver == SND_Speaker)
    // {
    //     SND_Driver_Count = 1;
    // }
    // else
    // {
    //     SND_Driver_Count = 1;
    //
    //     if(
    //         (sound_channels == 2)
    //         &&
    //         (AIL_mdi_driver > SND_Speaker)
    //     )
    //     {
    //         SND_Driver_Count = 2;
    //     }
    //     else if(digi_driver != SND_NONE)
    //     {
    //         SND_Driver_Count = 1;
    //     }
    //     else
    //     {
    //         SND_Driver_Count = 0;
    //         return ST_TRUE;
    //     }
    // }
    /* BEGIN:   REBUG */
    /* BEGIN:   CLAUDE */
    /* asm: the speaker test (cmp si,1) comes before the "sound_channels == 1 and no digital driver" return, not after it:
         or si,si / jnz; cmp arg_A,0 / jnz  -> count 0, return 1
         cmp si,1 / jnz                     -> count 1
         cmp arg_2,1 / jnz; cmp arg_A,0     -> count 0, return 1
         count 1; cmp arg_2,2 / cmp AIL_mdi_driver,1 / jle -> count 2
         cmp arg_A,0 / jnz                  -> count 0, return 1; else count 1 */
    if(
        (midi_driver == SND_NONE)
        &&
        (digi_driver == SND_NONE)
    )
    {
        SND_Driver_Count = 0;
        return ST_TRUE;
    }
    if(midi_driver == SND_Speaker)
    {
        SND_Driver_Count = 1;
    }
    else
    {
        if(
            (sound_channels == 1)
            &&
            (digi_driver == SND_NONE)
        )
        {
            SND_Driver_Count = 0;
            return ST_TRUE;
        }
        SND_Driver_Count = 1;
        if(
            (sound_channels == 2)
            &&
            (AIL_mdi_driver > SND_Speaker)
        )
        {
            SND_Driver_Count = 2;
        }
        else
        {
            if(digi_driver == SND_NONE)
            {
                SND_Driver_Count = 0;
                return ST_TRUE;
            }
            SND_Driver_Count = 1;
        }
    }
    /* END:     CLAUDE */
    /* END:     REBUG */

    if(
        (AIL_mdi_driver == SND_SBPro)
        ||
        (AIL_mdi_driver == SND_SBPro2)
    )
    {
        // TODO  sound_blaster_type = BLASTER__board_ID();
        /* CLAUDE: the TODO is answered by the HACK below: BLASTER__board_ID reads the BLASTER environment variable, which ReMoM has no
           Sound Blaster to set, so the card the configuration chose is reported instead */
        // sound_blaster_type = 3;
        /* HACK */ sound_blaster_type = (AIL_mdi_driver == SND_SBPro2) ? 4 : 2;  /* BLASTER__board_ID reads the BLASTER environment variable's T: report the card the configuration chose (T4 SB Pro OPL3, T2 SB Pro YM3812) */

        if(sound_blaster_type == ST_NULL)
        {
            Audio_Error(SND_bad_driver);
        }

/*
   static char *FM_driver_names[] =
      {
         "SBFM.ADV",
         "SBP1FM.ADV",
         "SBFM.ADV",
         "SBP2FM.ADV",
      };
   static char *DSP_driver_names[] =
      {
         "SBDIG.ADV",
         "SBPDIG.ADV",
         "SBDIG.ADV",
         "SBPDIG.ADV",
      };
   static char *board_names[] =
      {
         "Sound Blaster V1.5 or earlier",
         "Sound Blaster Pro (Yamaha YM3812 version)",
         "Sound Blaster V2.0",
         "Sound Blaster Pro (Yamaha YMF262/OPL3 version)",
      };
*/
        // switch(sound_blaster_type)
        /* CLAUDE */ /* REBUG */ switch(sound_blaster_type - 1)  /* asm: mov bx,[bp+var_2] / dec bx / cmp bx,3 / ja / jmp [cs:off_31C73+bx] -- BLASTER's T is 1-based */
        {
            case 0:  /* "Sound Blaster V1.5 or earlier" */
            {
                AIL_mdi_driver = SND_SB;
                midi_driver = SND_SB;
            } break;
            case 1:  /* "Sound Blaster Pro (Yamaha YM3812 version)" */
            {
                AIL_mdi_driver = SND_SBPro;
                midi_driver = SND_SBPro;
            } break;
            case 2:  /* "Sound Blaster V2.0" -- CLAUDE: board_names[2]; it gets the V1.5 driver, SND_SB (asm: jmp short loc_316E2) */
            {
                AIL_mdi_driver = SND_SB;
                midi_driver = SND_SB;
            } break;
            case 3:  /* "Sound Blaster Pro (Yamaha YMF262/OPL3 version)" */
            {
                AIL_mdi_driver = SND_SBPro2;
                midi_driver = SND_SBPro2;
            } break;

        }

    }

    if(AIL_mdi_driver > SND_Speaker)
    {
        // SND_AIL_MIDI_Driver = SA_MK_FP0(LBX_Load(snddrv_lbx_file__seg038, 1, midi_driver));
        SND_AIL_MIDI_Driver = LBX_Load(snddrv_lbx_file__seg038, ((midi_driver - 1) * 2));
    }

    if(AIL_dig_driver > SND_NONE)
    {
        // SND_AIL_Digi_Driver = SA_MK_FP0(LBX_Load(snddrv_lbx_file__seg038, 1, AIL_dig_driver));
        SND_AIL_Digi_Driver = LBX_Load(snddrv_lbx_file__seg038, (((AIL_dig_driver - 1) * 2) + 1));
    }

    AIL_startup();

    if(AIL_mdi_driver > SND_Speaker)
    {
        midi_driver_handle = AIL_register_driver(SND_AIL_MIDI_Driver);
    }

    if(AIL_dig_driver > SND_NONE)
    {
        digi_driver_handle = AIL_register_driver(SND_AIL_Digi_Driver);
    }

    if(
        (midi_driver_handle == -1)
        &&
        (AIL_mdi_driver > SND_Speaker)
    )
    {
        AIL_shutdown(0);
        SND_Driver_Count = 0;
        Audio_Error(SND_driver_error);
    }

    if(
        (digi_driver_handle == -1)
        &&
        (AIL_dig_driver > SND_NONE)
    )
    {
        AIL_shutdown(0);
        SND_Driver_Count = 0;
        Audio_Error(SND_invalid_Digi_driver);
    }

    if(AIL_mdi_driver > SND_Speaker)
    {
        SND_MIDI_drvr_desc = AIL_describe_driver(midi_driver_handle);
    }

    if(AIL_dig_driver > SND_NONE)
    {
        SND_Digi_drvr_desc = AIL_describe_driver(digi_driver_handle);
    }

    // if(
    //     (SND_MIDI_drvr_desc->drvr_type != XMIDI_DRVR)
    //     &&
    //     (AIL_mdi_driver > SND_Speaker)
    // )
    /* BEGIN:   CLAUDE */
    /* the asm tests the descriptor first (les bx,[dword_4539C] / cmp [es:bx+2],3), which reads 0:2 when no music driver was described;
       testing the driver first gives the same result without dereferencing NULL */
    if(
        (AIL_mdi_driver > SND_Speaker)
        &&
        (SND_MIDI_drvr_desc->drvr_type != XMIDI_DRVR)
    )
    /* END:     CLAUDE */
    {
        AIL_shutdown(0);
        SND_Driver_Count = 0;
        Audio_Error(SND_Invalid_XMIDI_driver);
    }

    // if(
    //     (SND_MIDI_drvr_desc->drvr_type != DSP_DRVR)
    //     &&
    //     (AIL_dig_driver > SND_NONE)
    // )
    /* BEGIN:   REBUG */
    /* BEGIN:   CLAUDE */
    /* asm: les bx,[dword_45398] / cmp [es:bx+2],2 -- the DIGITAL driver's descriptor; driver tested first as above */
    if(
        (AIL_dig_driver > SND_NONE)
        &&
        (SND_Digi_drvr_desc->drvr_type != DSP_DRVR)
    )
    /* END:     CLAUDE */
    /* END:     REBUG */
    {
        AIL_shutdown(0);
        SND_Driver_Count = 0;
        Audio_Error(SND_not_DSP_driver);
    }

    if(midi_set != ST_FALSE)
    {
        if(midi_dma != ST_UNDEFINED)
        {
            prev_midi_dma = SND_MIDI_drvr_desc->default_DMA;
            SND_MIDI_drvr_desc->default_DMA = use_midi_dma;
        }

        if(midi_io != ST_UNDEFINED)
        {
            prev_midi_io = SND_MIDI_drvr_desc->default_IO;
            SND_MIDI_drvr_desc->default_IO = use_midi_io;
        }
        if(midi_irq != ST_UNDEFINED)
        {
            prev_midi_irq = SND_MIDI_drvr_desc->default_IRQ;
            SND_MIDI_drvr_desc->default_IRQ = use_midi_irq;
        }
    }
    if(digi_set != ST_FALSE)
    {
        if(digi_dma != ST_UNDEFINED)
        {
            prev_digi_dma = SND_Digi_drvr_desc->default_DMA;
            SND_Digi_drvr_desc->default_DMA = use_digi_dma;
        }
        if(digi_io != ST_UNDEFINED)
        {
            prev_digi_io = SND_Digi_drvr_desc->default_IO;
            SND_Digi_drvr_desc->default_IO = use_digi_io;
        }
        if(digi_irq != ST_UNDEFINED)
        {
            prev_digi_irq = SND_Digi_drvr_desc->default_IRQ;
            SND_Digi_drvr_desc->default_IRQ = use_digi_irq;
        }
    }

    /*
        BEGIN:  Detect Device
    */
    if(AIL_mdi_driver > SND_Speaker)
    {
        if(!AIL_detect_device(midi_driver_handle, SND_MIDI_drvr_desc->default_IO, SND_MIDI_drvr_desc->default_IRQ, SND_MIDI_drvr_desc->default_DMA, SND_MIDI_drvr_desc->default_DRQ))
        {
            if(midi_set != ST_FALSE)
            {
                SND_MIDI_drvr_desc->default_DMA = prev_midi_dma;
                SND_MIDI_drvr_desc->default_IO = prev_midi_io;
                SND_MIDI_drvr_desc->default_IRQ = prev_midi_irq;
                if(!AIL_detect_device(midi_driver_handle, SND_MIDI_drvr_desc->default_IO, SND_MIDI_drvr_desc->default_IRQ, SND_MIDI_drvr_desc->default_DMA, SND_MIDI_drvr_desc->default_DRQ))
                {
                    AIL_shutdown(NULL);
                    SND_Driver_Count = 0;
                    Audio_Error(SND_Invalid_Music_IO);
                }
            }
            else
            {
                AIL_shutdown(NULL);
                SND_Driver_Count = 0;
                Audio_Error(SND_Bad_Music_IO);
            }
        }
    }

    if(AIL_dig_driver > SND_NONE)
    {
        if(!AIL_detect_device(digi_driver_handle, SND_Digi_drvr_desc->default_IO, SND_Digi_drvr_desc->default_IRQ, SND_Digi_drvr_desc->default_DMA, SND_Digi_drvr_desc->default_DRQ))
        {
            if(digi_set != ST_FALSE)
            {
                SND_Digi_drvr_desc->default_DMA = prev_digi_dma;
                SND_Digi_drvr_desc->default_IO = prev_digi_io;
                SND_Digi_drvr_desc->default_IRQ = prev_digi_irq;
                if(!AIL_detect_device(digi_driver_handle, SND_Digi_drvr_desc->default_IO, SND_Digi_drvr_desc->default_IRQ, SND_Digi_drvr_desc->default_DMA, SND_Digi_drvr_desc->default_DRQ))
                {
                    AIL_shutdown(NULL);
                    SND_Driver_Count = 0;
                    // Audio_Error(SND_Bad_Digi_IO);
                    /* CLAUDE */ /* REBUG */ Audio_Error(SND_Invalid_Digi_IO);  /* asm: mov ax,7 / call Audio_Error */
                }
            }
            else
            {
                AIL_shutdown(NULL);
                SND_Driver_Count = 0;
                // Audio_Error(SND_Invalid_Digi_IO);
                /* CLAUDE */ /* REBUG */ Audio_Error(SND_Bad_Digi_IO);  /* asm: mov ax,8 / call Audio_Error */
            }
        }
    }

    /*
        END:  Detect Device
    */


    /*
        BEGIN:  Init Driver
    */
    if(AIL_dig_driver > SND_NONE)
    {
        AIL_init_driver(digi_driver_handle, SND_Digi_drvr_desc->default_IO, SND_Digi_drvr_desc->default_IRQ, SND_Digi_drvr_desc->default_DMA, SND_Digi_drvr_desc->default_DRQ);
    }

    if(AIL_mdi_driver > SND_Speaker)
    {
        AIL_init_driver(midi_driver_handle, SND_MIDI_drvr_desc->default_IO, SND_MIDI_drvr_desc->default_IRQ, SND_MIDI_drvr_desc->default_DMA, SND_MIDI_drvr_desc->default_DRQ);
    }
    /*
        END:  Init Driver
    */


    
    state_table_size = AIL_state_table_size(midi_driver_handle);

    state_table = (char *)Allocate_Space(((state_table_size / 16) + 1));

    // state_table_pointer = SA_MK_FP0(state);
    state_table_pointer = state_table;


    // Get name of Global Timbre Library file by appending suffix 
    // supplied by XMIDI driver to GTL filename prefix

    stu_strcpy(GTL_filename, str_prefix_GTL_filename);

    // String_Copy_Far(SND_tbank_suffix, SND_MIDI_drvr_desc->data_suffix);
    /* CLAUDE */ if(SND_MIDI_drvr_desc != NULL) { String_Copy_Far(SND_tbank_suffix, SND_MIDI_drvr_desc->data_suffix); }  /* the asm copies from dword_4539C + 4 unconditionally (0:4 when no music driver was described) */

    stu_strcat(GTL_filename, SND_tbank_suffix);

    // Set up local timbre cache; open Global Timbre Library file

    timbre_cache_size = AIL_default_timbre_cache_size(midi_driver_handle);

    if(timbre_cache_size > 2000)
    {
        timbre_cache_size = 2000;
    }

    // timbre_cache = (char *)Allocate_Space(((state_table_size / 16) + 1));
    //
    // // timbre_cache_pointer = SA_MK_FP0(timbre_cache);
    // timbre_cache_pointer = timbre_cache;
    //
    // // AIL  AIL_define_timbre_cache(hdriver,tc_addr,tc_size);
    // AIL_define_timbre_cache(midi_driver_handle, timbre_cache_pointer, timbre_cache_size);
    /* BEGIN:   REBUG */
    /* BEGIN:   CLAUDE */
    /* asm: or di,di / jz loc_31BEB -- no cache when the driver wants none; the cache is ((cache size >> 4) + 1) paragraphs, not the state table's */
    if(timbre_cache_size != 0)
    {
        timbre_cache = (char *)Allocate_Space(((timbre_cache_size / 16) + 1));
        timbre_cache_pointer = timbre_cache;
        AIL_define_timbre_cache(midi_driver_handle, timbre_cache_pointer, timbre_cache_size);
    }
    /* END:     CLAUDE */
    /* END:     REBUG */



    audio_initialized = ST_TRUE;



    timb_seg = Allocate_Space(20);  // 20 PR  320 B

    // timb_ptr = SA_MK_FP0(timb_seg);
    timb_ptr = (uint16_t *)timb_seg;

    // if(AIL_mdi_driver == SND_Roland)
    // {
    //     roland_timbre_init = LBX_Load(snddrv_lbx_file__seg038, 20);
    //     Play_Sound__MSDOS(roland_timbre_init);
    // }
    //
    // while(Midi_Sequence_Status() != SEQ_DONE) { }
    /* BEGIN:   REBUG */
    /* BEGIN:   CLAUDE */
    /* asm: each wait is inside its block (loc_31C32 / loc_31C60), and SND_GMIDI (0Ah) plays SNDDRV.LBX entry 21 (15h) the same way */
    if(AIL_mdi_driver == SND_Roland)
    {
        roland_timbre_init = LBX_Load(snddrv_lbx_file__seg038, 20);
        Play_Sound__MSDOS(roland_timbre_init);
        while(Midi_Sequence_Status() != SEQ_DONE) { }
    }
    if(AIL_mdi_driver == SND_GMIDI)
    {
        gmidi_timbre_init = LBX_Load(snddrv_lbx_file__seg038, 21);  /* the asm's var_6 (GMIDI_Timbre_Init) */
        Play_Sound__MSDOS(gmidi_timbre_init);
        while(Midi_Sequence_Status() != SEQ_DONE) { }
    }
    /* END:     CLAUDE */
    /* END:     REBUG */

    return ST_TRUE;
}


// WZD s38p03
// drake178: SND_PlayFile()
// MoO2  Module: sound  function (0 bytes) Play_Sound_Buffer  Address: 01:001122C0
// MoO2  Module: sound  function (0 bytes) Play_Sound  Address: 01:00112399
// MoO2  Module: sound  function (0 bytes) Play_Sound_File  Address: 01:00113475
/*
; initiates sound playback: either MIDI or digital,
; depending on the supplied file
; returns 1 if nothing is actually played
; quits on real errors
*/
/*

*/
int16_t Play_Sound(void* sound_buffer, uint32_t sound_buffer_size)
{
// #ifndef NO_SOUND_LIBRARY
//     Platform_Audio_Play_Sound(sound_buffer, sound_buffer_size);
//     /* HACK */  return -1;
// #else
//     /* HACK */  return -1;
// #endif
    /* BEGIN:   CLAUDE */
    /* PLAN-AIL-Port.md: music (XMIDI) and effects (VOC) take the faithful path (Play_Sound__MSDOS = the asm's Play_Sound) into the AIL 2.14
       port -- the XMIDI driver (Phase 3) and the DMASOUND digital driver (Phase 4).  sound_buffer_size is no longer needed (the platform's
       own VOC player, which wanted it, is not called). */
    (void)sound_buffer_size;
    if(sound_buffer == NULL)
    {
        return 1;                                   /* the asm would read 0:0, find no DEAFh and stop the game with "Not a valid sound file" */
    }
    /* The asm stops the game with "Timbre not found" when the timbre file (FAT.OPL, ...) is missing.  A ReMoM data folder may hold only
       the .LBX files, so a missing timbre file means no music instead (logged once). */
    if(
        (GET_2B_OFS(sound_buffer, 0) == SNDMAGSIG)
        &&
        (GET_2B_OFS(sound_buffer, 2) == 1)
        &&
        (audio_initialized != ST_FALSE)
        &&
        (SND_Driver_Count == 2)
        &&
        (AIL_mdi_driver > SND_Speaker)
        &&
        (AIL_mdi_driver != SND_GMIDI)
    )
    {
        static int16_t warned_no_timbre_file = ST_FALSE;
        FILE * timbre_file = STU_GRAF_Open_Asset(GTL_filename, "rb");  /* the data folder's search path, like the LBX files */

        if(timbre_file == NULL)
        {
            if(warned_no_timbre_file == ST_FALSE)
            {
                LOG_WARN(LOG_CAT_STU_SND, "Play_Sound: no timbre file %s in the game data -- no music (copy the FAT.* files with the .LBX files)", GTL_filename);
                warned_no_timbre_file = ST_TRUE;
            }
            return 1;
        }
        fclose(timbre_file);
    }
    return Play_Sound__MSDOS((SAMB_ptr)sound_buffer);
    /* END:     CLAUDE */
}
int16_t Play_Sound__MSDOS(SAMB_ptr sound_buffer)
{
    int16_t timbre_required = 0;
    int16_t sound_type = 0;  // _DI_
    uint16_t bank = 0;  // DNE in Dasm
    uint16_t patch = 0;  // DNE in Dasm

    if(
        (audio_initialized == ST_FALSE)
        ||
        (SND_Driver_Count == 0)
    )
    {
        return 1;
    }

    if(SND_Driver_Count == 2)
    {

        // if(farpeekw(sound_buffer, 0) != SNDMAGSIG)
        if(GET_2B_OFS(sound_buffer, 0) != SNDMAGSIG)
        {
            AIL_shutdown(NULL);
            Audio_Error(SND_Not_SFX_File);
        }

        sound_type = GET_2B_OFS(sound_buffer, 2);

        sound_buffer = (sound_buffer + SZ_PARAGRAPH_B);

        switch(sound_type)
        {
            case 1:
            {

                if(AIL_mdi_driver < SND_AdLib)
                {
                    return 1;
                }

                Stop_Music();
    
                // sound_buffer_ptr = SA_MK_FP0(sound_buffer);
                midi_sound_buffer = sound_buffer;
    
                if(midi_sound_buffer == ST_NULL)
                {
                    AIL_shutdown(0);
                    Audio_Error(SND_Not_XMIDI_File);
                }
    
                // if((hseq[i] = AIL_register_sequence(hdriver,buffer,i,state[i],NULL)) == -1)
                // if((hseq = AIL_register_sequence(hdriver,buffer,seqnum,state,NULL)) == -1)
                if((sequence_handle = AIL_register_sequence(midi_driver_handle, midi_sound_buffer, 0, state_table_pointer, NULL)) == -1)
                {
                    Audio_Error(SND_Sequence_Failure);
                }
    
                if(AIL_mdi_driver != SND_GMIDI)
                {
                    // GTL = gfopen(GTL_filename, "rb");
                    /* BEGIN:   CLAUDE */
                    /* gfopen opens relative to the working directory; the timbre file is game data, found the way the LBX files are (REMOM_DATA_DIR,
                       ReMoM.ini game_data, next to the program, GOG/Steam installs).  gfread / gfseek / gfclose work on GFILE's _gf_fhandle, which
                       gfopen would have set. */
                    GTL = STU_GRAF_Open_Asset(GTL_filename, "rb");
                    _gf_fhandle = GTL;
                    /* END:     CLAUDE */
                    while((timbre_required = AIL_timbre_request(midi_driver_handle,sequence_handle)) != -1)
                    {
                        bank = timbre_required / 256;
                        patch = timbre_required % 256;
                        timb = (char *)load_global_timbre(GTL, bank, patch);
                        if(timb != NULL)
                        {
                            AIL_install_timbre(midi_driver_handle, bank, patch, timb);
                        }
                        else
                        {
                            AIL_shutdown(NULL);
                            Audio_Error(SND_Timbre_Missing);
                        }
                    }
                    if(GTL != NULL)
                    {
                        gfclose(GTL);
                    }
                    // AIL_start_sequence(midi_driver_handle, sequence_handle);
                }
                /* CLAUDE */ /* REBUG */ AIL_start_sequence(midi_driver_handle, sequence_handle);  /* asm: loc_31E01 -- reached from the SND_GMIDI test (jmp loc_31E01) too: only the timbre loading is skipped for General MIDI */
            } break;
            case 2:
            {
                if(AIL_dig_driver == SND_NONE)
                {
                    return 1;
                }

                // digi_sound_buffer = SA_MK_FP0(sound_buffer);
                digi_sound_buffer = sound_buffer;
    
                if(digi_sound_buffer == ST_NULL)
                {
                    AIL_shutdown(0);
                    Audio_Error(SND_Couldnt_Load_File);
                }

                // if(farpeekw((sound_buffer - 1), 4) == SNDVOCMAGSIG)
                if(GET_2B_OFS((sound_buffer - SZ_PARAGRAPH_B), 4) != SNDVOCMAGSIG)
                {
                    if(
                        (digi_driver_handle != -1)
                        &&
                        (AIL_dig_driver > SND_NONE)
                    )
                    {
                        AIL_stop_digital_playback(digi_driver_handle);
                    }

                    // farpokew((sound_buffer - 1), 4, SNDVOCMAGSIG)
                    SET_2B_OFS((sound_buffer - SZ_PARAGRAPH_B), 4, SNDVOCMAGSIG);

                    AIL_format_VOC_file(digi_driver_handle, digi_sound_buffer, -1);

                }

                AIL_play_VOC_file(digi_driver_handle, digi_sound_buffer, -1);

                AIL_start_digital_playback(digi_driver_handle);
            } break;
            default:
            {
                Audio_Error(SND_Invalid_File);
            } break;
        }



    }

    if(SND_Driver_Count == 1)
    {
        if(AIL_dig_driver == SND_NONE)
        {
            return 1;
        }
        // if(farpeekw(sound_buffer, 0) != SNDMAGSIG)
        if(GET_2B_OFS(sound_buffer, 0) != SNDMAGSIG)
        {
            AIL_shutdown(NULL);
            Audio_Error(SND_Not_Sound_File);
        }
        sound_type = GET_2B_OFS(sound_buffer, 2);
        sound_buffer = (sound_buffer + SZ_PARAGRAPH_B);
        if(sound_type == 2)
        {
            // digi_sound_buffer = SA_MK_FP0(sound_buffer);
            digi_sound_buffer = sound_buffer;
            if(digi_sound_buffer == ST_NULL)
            {
                AIL_shutdown(0);
                Audio_Error(SND_Couldnt_Load_SND_File);
            }
            // if(farpeekw((sound_buffer - 1), 4) == SNDVOCMAGSIG)
            if(GET_2B_OFS((sound_buffer - SZ_PARAGRAPH_B), 4) != SNDVOCMAGSIG)
            {
                if((digi_driver_handle != -1) && (AIL_dig_driver > SND_NONE))
                {
                    AIL_stop_digital_playback(digi_driver_handle);
                }
                AIL_format_VOC_file(digi_driver_handle, digi_sound_buffer, -1);
                // farpokew((sound_buffer - 1), 4, SNDVOCMAGSIG)
                // SET_2B_OFS(sound_buffer, 4, SNDVOCMAGSIG);
                /* CLAUDE */ /* REBUG */ SET_2B_OFS((sound_buffer - SZ_PARAGRAPH_B), 4, SNDVOCMAGSIG);  /* asm: mov ax,si / dec ax / push ax / call farpokew -- the sound header, one paragraph back */
            }
            AIL_play_VOC_file(digi_driver_handle, digi_sound_buffer, -1);
            AIL_start_digital_playback(digi_driver_handle);
        }
    }

    /* OGBUG: no return value -- @@Done returns whatever ax holds from the last call; no caller reads it */
    /* HACK */ return -1;

}


// WZD s38p04
// drake178: UU_SND_SetMIDIVol()
// MoO2  Module: sound  function (0 bytes) Set_Music_Volume  Address: 01:0011302C
/*
; Unused in MoM
;
; if there is active MIDI playback, adjusts the volume
; to the desired scaling factor
*/
/* OGBUG: dead code -- no caller in MoM 1.31 */
void Set_Music_Volume(int16_t volume)
{
    /* BEGIN:   REBUG */
    /* BEGIN:   CLAUDE */
    /* asm: the body was empty; cmp audio_initialized,0 / cmp sequence_handle,0FFFEh / clamp si to 0..64h / push 0, volume, sequence_handle,
       midi_driver_handle / call _AIL_set_rel_volume */
    int16_t percent = 0;

    if(audio_initialized == ST_FALSE)
    {
        return;
    }
    if(sequence_handle == -2)
    {
        return;
    }
    if(volume < 0)
    {
        volume = 0;
    }
    if(volume > 100)
    {
        volume = 100;
    }
    percent = volume;
    AIL_set_relative_volume(midi_driver_handle, sequence_handle, percent, 0);
    /* END:     CLAUDE */
    /* END:     REBUG */
}


// WZD s38p05
// drake178: UU_SND_GetMIDIVol()
// MoO2  Module: sound  function (0 bytes) Get_Music_Volume
/*
; Unused in MoM
;
; if there is active MIDI playback, returns the current
; volume scaling factor
*/
/* OGBUG: dead code -- no caller in MoM 1.31 */
int16_t Get_Music_Volume(void)
{
    int16_t volume = 0;



    // volume = 100;
    /* BEGIN:   REBUG */
    /* BEGIN:   CLAUDE */
    /* asm: xor ax,ax / jmp @@Done unless the audio is up and a sequence is registered; then var_2 = _AIL_relative_volume(midi_driver_handle, sequence_handle) */
    if(audio_initialized == ST_FALSE)
    {
        return 0;
    }
    if(sequence_handle == -2)
    {
        return 0;
    }
    volume = (int16_t)AIL_relative_volume(midi_driver_handle, sequence_handle);
    /* END:     CLAUDE */
    /* END:     REBUG */



    return volume;
}


// WZD s38p06
// drake178: SND_Silence()
// MoO2  Module: sound  function (0 bytes) Stop_All_Sounds  Address: 01:00112816
void Stop_All_Sounds(void)
{
    int16_t percent = 0;

    if(audio_initialized == ST_FALSE)
    {
        return;
    }

    if(sequence_handle != -2)
    {
        percent = 0;

        // // ; returns the status of the specified sequence
        // // ; source: miles214\disk3\ail.asm
        // if(_AIL_sequence_status(midi_driver_handle, sequence_handle) == SEQ_PLAYING)
        // {
        //     // ; sets the XMIDI volume scaling factor, ramping up/down
        //     // ; source: miles214\disk3\ail.asm
        //     _AIL_set_rel_volume(midi_driver_handle, sequence_handle, Percent, 1000);
        // }
        /* BEGIN:   REBUG */
        /* BEGIN:   CLAUDE */
        /* asm: call _AIL_sequence_status / cmp ax,1 / jnz; push 3E8h, var_2, sequence_handle, midi_driver_handle / call _AIL_set_rel_volume */
        if(AIL_sequence_status(midi_driver_handle, sequence_handle) == SEQ_PLAYING)
        {
            AIL_set_relative_volume(midi_driver_handle, sequence_handle, percent, 1000);
        }
        /* END:     CLAUDE */
        /* END:     REBUG */
    }

    if(
        (digi_driver_handle != -1)
        &&
        (AIL_dig_driver > SND_NONE)
    )
    {
        // // ; silences output and resets any sound buffers
        // // ; source: miles214\disk3\ail.asm
        // _AIL_stop_digi_play(digi_driver_handle);
        /* CLAUDE */ /* REBUG */ AIL_stop_digital_playback(digi_driver_handle);  /* asm: push [digi_driver_handle] / call _AIL_stop_digital_playback */
    }

}

// WZD s38p07
// drake178: SND_Get_Seq_Status()
int16_t Midi_Sequence_Status(void)
{
    int16_t sequence_status = 0;

    if(
        (audio_initialized == ST_FALSE)
        ||
        (SND_Driver_Count < 2)
    )
    {
        return SEQ_DONE;
    }

    sequence_status = AIL_sequence_status(midi_driver_handle, sequence_handle);
    
    return sequence_status;

}


// WZD s38p08
// drake178: SND_Stop_Music()
/*
; stops any MIDI playback in progress and unregisters
; the sequence from the AIL so it can be discarded
*/
/*

*/
void Stop_Music(void)
{

    if(
        (audio_initialized == ST_FALSE)
        ||
        (AIL_mdi_driver == SND_NONE)
        ||
        (SND_Driver_Count == 0)
    )
    {
        return;
    }

    if(AIL_mdi_driver == SND_Speaker)
    {
        /* OGBUG: dead code -- cmp digi_driver_handle,-1 / jz; cmp AIL_dig_driver,0 / jle short $+2: both tests jump to the next instruction
           either way, so nothing is done (the remains of a statement compiled to nothing) */
        // if(digi_driver_handle == ST_UNDEFINED)
        // {
        //     if(AIL_dig_driver > SND_NONE)
        //     {
        //         // jle     short $+2
        //     }
        // }
        /* BEGIN:   REBUG */
        /* BEGIN:   CLAUDE */
        /* asm: cmp digi_driver_handle,-1 / jz @@JmpDone -- the AIL_dig_driver test is reached when the handle is NOT -1 */
        if(
            (digi_driver_handle != ST_UNDEFINED)
            &&
            (AIL_dig_driver > SND_NONE)
        )
        {
            // jle     short $+2
        }
        /* END:     CLAUDE */
        /* END:     REBUG */
        return;
    }

    if(sequence_handle != -2)
    {
        // TODO  // ; returns the status of the specified sequence
        // TODO  // ; source: miles214\disk3\ail.asm
        // TODO  if(_AIL_sequence_status(midi_driver_handle, sequence_handle) == SEQ_PLAYING)
        // TODO  {
        // TODO      // ; stops playback of a registered XMIDI sequence
        // TODO      // ; source: miles214\disk3\ail.asm
        // TODO      _AIL_stop_sequence(midi_driver_handle, sequence_handle);
        // TODO  }
        // TODO  // ; releases a registered sequence handle for re-use
        // TODO  // ; source: miles214\disk3\ail.asm
        // TODO  _AIL_release_seq_hnd(midi_driver_handle, sequence_handle);
        /* CLAUDE: the TODO lines above are done: the REBUG block below */
        /* BEGIN:   REBUG */
        /* BEGIN:   CLAUDE */
        /* asm: _AIL_sequence_status == 1 -> _AIL_stop_sequence; then _AIL_release_seq_hnd, always */
        if(AIL_sequence_status(midi_driver_handle, sequence_handle) == SEQ_PLAYING)
        {
            AIL_stop_sequence(midi_driver_handle, sequence_handle);
        }
        AIL_release_sequence_handle(midi_driver_handle, sequence_handle);
        /* END:     CLAUDE */
        /* END:     REBUG */
        sequence_handle = -2;
    }

    /* OGBUG: dead code -- cmp digi_driver_handle,-1 / jz short $+2: the test jumps to the next instruction either way */
    if(digi_driver_handle != ST_UNDEFINED)
    {
        // jz      short $+2
    }

}


// WZD s38p09
// drake178: SND_Shutdown()
// MoO2  Module: sound  function (0 bytes) Audio_Uninit  Address: 01:0011215B
/*
; stops the Audio Interface Library and zeroes out the related main global variables
*/
void Audio_Uninit(void)
{

    // if(
    //     (AIL_mdi_driver != ST_FALSE)
    //     &&
    //     (AIL_dig_driver != ST_FALSE)
    //     &&
    //     (audio_initialized != ST_FALSE)
    // )
    /* BEGIN:   REBUG */
    /* BEGIN:   CLAUDE */
    /* asm: cmp AIL_mdi_driver,0 / jnz loc_3217D; cmp AIL_dig_driver,0 / jz loc_32190 -- either driver, not both */
    if(
        (
            (AIL_mdi_driver != ST_FALSE)
            ||
            (AIL_dig_driver != ST_FALSE)
        )
        &&
        (audio_initialized != ST_FALSE)
    )
    /* END:     CLAUDE */
    /* END:     REBUG */
    {
        // ; quick shutdown of all AIL resources
        // ; source: miles214\disk3\ail.asm
        // TODO  _AIL_shutdown(str_empty_string__seg038);
        /* CLAUDE: the TODO is done: the line below */
        /* CLAUDE */ /* REBUG */ AIL_shutdown(str_empty_string__seg038);  /* asm: push ds / mov ax,82E0h / push ax / call _AIL_shutdown */
    }

    midi_driver_handle = ST_UNDEFINED;
    digi_driver_handle = ST_UNDEFINED;
    audio_initialized = ST_FALSE;

}


// WZD s38p10
// drake178: UU_SND_LegacyFn()
/*
CLAUDE: reconstructed from the asm (NX_UU_SND_LegacyFn); it was a comment
sets how many of the sound drivers play, as Audio_Init's sound_channels does: 0 none, 1 the digital driver, 2 music and digital
*/
/* OGBUG: dead code -- no caller in MoM 1.31 */
void Set_Sound_Channels(int16_t sound_channels)
{

    switch(sound_channels)
    {
        case 0:
        {
            if(AIL_mdi_driver != SND_NONE)
            {
                Stop_Music();
                SND_Driver_Count = 0;
            }
        } break;
        case 1:
        {
            if(
                (AIL_mdi_driver != SND_NONE)
                &&
                (AIL_dig_driver > SND_NONE)
            )
            {
                Stop_Music();
                SND_Driver_Count = 1;
            }
            else
            {
                Stop_Music();
                SND_Driver_Count = 0;
            }
        } break;
        case 2:
        {
            if(AIL_mdi_driver > SND_Speaker)
            {
                SND_Driver_Count = 2;
            }
            else if(AIL_mdi_driver == SND_Speaker)
            {
                SND_Driver_Count = 1;
            }
            else
            {
                SND_Driver_Count = 0;
            }
        } break;
    }

}

// WZD s38p11
// drake178: _AIL_board_ID()
/*
*/
/*
C:\STU\devel\Audio Interface Library (AIL)\AIL2\A214_D3\READ.ME
C:\STU\devel\Audio Interface Library (AIL)\AIL2\A214_D3\BLASTER.C

*/
// // int16_t BLASTER__board_ID(void)
// int16_t BLASTER__board_ID(drvr_desc *desc, char *FM_driver_name, char *DSP_driver_name, char *board_name)
// {
//    int16_t i,j,k,m,d,num,p;
//    char *env;
//    char string[128];
//    static drvr_desc t;
//    static int16_t type;
//    static char tokens[] =
//       {
//       "AIDT"
//       };
//    static int16_t base[] =
//       {
//       16,10,10,10
//       };
//    static int16_t * targets[] =
//       {
//          &t.default_IO,&t.default_IRQ,&t.default_DMA,&type
//       };
//    static char *FM_driver_names[] =
//       {
//          "SBFM.ADV",
//          "SBP1FM.ADV",
//          "SBFM.ADV",
//          "SBP2FM.ADV",
//       };
//    static char *DSP_driver_names[] =
//       {
//          "SBDIG.ADV",
//          "SBPDIG.ADV",
//          "SBDIG.ADV",
//          "SBPDIG.ADV",
//       };
//    static char *board_names[] =
//       {
//          "Sound Blaster V1.5 or earlier",
//          "Sound Blaster Pro (Yamaha YM3812 version)",
//          "Sound Blaster V2.0",
//          "Sound Blaster Pro (Yamaha YMF262/OPL3 version)",
//       };
// 
//     env = getenv("BLASTER");
//     if(env==NULL) return 0;
// 
//     strncpy(string,env,127);
//     if(!strlen(string)) return 0;
// 
//     strupr(string);
// 
//     t = *desc;
// 
//     for (m=0;m<strlen(string);m++)
//         {
//         if((m != 0) && (string[m] != ' ')) continue;
// 
//         m += (string[m] == ' '); k = string[m];
// 
//         for (i=0;i<4;i++)
//             if(k==tokens[i])
//             {
//             p = m + 1;
//             num = 0;
// 
//             do
//                 {
//                 d = string[p++];
// 
//                 for (j=0;j<base[i];j++)
//                     if(toupper(d) == "0123456789ABCDEF"[j])
//                         num = (num * base[i]) + j;
//                 }
//             while(isalnum(d));
// 
//             *targets[i] = num;
//             break;
//             }
//         }
//                      
//     *desc = t;
// 
//     if(!type) return 0;
// 
//     if(type > 4) type=4;
// 
//     if(FM_driver_name != NULL)
//         stu_strcpy(FM_driver_name,FM_driver_names[type-1]);
// 
//     if(DSP_driver_name != NULL)
//         stu_strcpy(DSP_driver_name,DSP_driver_names[type-1]);
// 
//     if(board_name != NULL)
//         stu_strcpy(board_name,board_names[type-1]);
// 
//     return type;
// }


// WZD s38p12
// drake178: SND_Error()
/*
; generates an audio error message and quits the game
*/
void Audio_Error(int16_t error)
{
//     char string[120];
//
//     // YOU SHOULD NOT BE HERE
//     STU_DEBUG_BREAK();
//
//     switch(error)
//     {
//         case SND_bad_driver:
//         {
//             stu_strcpy(string, audio_error_messages[0]);  //  cnst_SND_Error01
//             stu_strcpy(string, audio_error_messages[1]);  //  cnst_SND_Error02
//         } break;
//         case SND_driver_error:
//         {
//
//         } break;
//         case SND_invalid_Digi_driver:
//         {
//
//         } break;
//         case SND_Invalid_XMIDI_driver:
//         {
//
//         } break;
//         case SND_not_DSP_driver:
//         {
//
//         } break;
//         case SND_Invalid_Music_IO:
//         {
//
//         } break;
//         case SND_Bad_Music_IO:
//         {
//
//         } break;
//         case SND_Invalid_Digi_IO:
//         {
//
//         } break;
//         case SND_Bad_Digi_IO:
//         {
//
//         } break;
//         case SND_Not_SFX_File:
//         {
//
//         } break;
//         case SND_Not_XMIDI_File:
//         {
//
//         } break;
//         case SND_Sequence_Failure:
//         {
//
//         } break;
//         case SND_Timbre_Missing:
//         {
//
//         } break;
//         case SND_Couldnt_Load_File:
//         {
//             // stu_strcpy(string, cnst_SND_ErrorD);   // "Could not load"
//             // stu_strcat(string, cnst_SND_Error92);  // " sound file"
//         } break;
//         case SND_Invalid_File:
//         {
//             // stu_strcpy(string, cnst_SND_ErrorF);   // "Not a valid"
//             // stu_strcat(string, cnst_SND_Error92);  // " sound file"
//         } break;
//         case SND_Not_Sound_File:
//         {
//             // stu_strcpy(string, cnst_SND_ErrorF);   // "Not a valid"
//             // stu_strcat(string, cnst_SND_Error92);  // " sound file"
//         } break;
//         case SND_Couldnt_Load_SND_File:
//         {
//             stu_strcpy(string, audio_error_messages[16]);  //  "Could not load sound file"
//         } break;
//     }
//
//     Exit_With_Message(string);
//
    /* BEGIN:   REBUG */
    /* BEGIN:   CLAUDE */
    /* asm: the cases were empty and a debug break stopped the game before it got here; this is the asm's switch (jmp [cs:off_32413+bx]).
       The strings are audio_error_messages[] by their dseg offset (8302h, 8329h, ...).  The calls at 3237Dh and 3238Ch are both
       9A 37 3C 00 10, strcpy (1000:3C37), not strcat (1000:3BFE, the call at 323F8h), so for errors 0-8 every string after the first
       replaces it and the message is the last one alone. */
    char string[120] = "";

    switch(error)
    {
        case SND_bad_driver:                        /* loc_32375 */
        case SND_driver_error:                      /* loc_32395: jmp loc_32375 */
        {
            stu_strcpy(string, audio_error_messages[0]);    /* "You selected an invalid sound driver, " -- OGBUG: dead store -- overwritten by the next strcpy */
            stu_strcpy(string, audio_error_messages[1]);    /* "reconfigure hardware options" */
        } break;
        case SND_invalid_Digi_driver:               /* loc_32397 */
        {
            stu_strcpy(string, audio_error_messages[2]);    /* OGBUG: dead store -- overwritten by the next strcpy */
            stu_strcpy(string, audio_error_messages[1]);
        } break;
        case SND_Invalid_XMIDI_driver:              /* loc_3239C */
        {
            stu_strcpy(string, audio_error_messages[3]);    /* OGBUG: dead store -- overwritten by the next strcpy */
            stu_strcpy(string, audio_error_messages[1]);
        } break;
        case SND_not_DSP_driver:                    /* loc_323A1 */
        {
            stu_strcpy(string, audio_error_messages[4]);    /* OGBUG: dead store -- overwritten by the next strcpy */
            stu_strcpy(string, audio_error_messages[1]);
        } break;
        case SND_Invalid_Music_IO:                  /* loc_323A6 */
        {
            stu_strcpy(string, audio_error_messages[5]);    /* "Music " -- OGBUG: dead store -- overwritten by the next strcpy */
            stu_strcpy(string, audio_error_messages[6]);    /* "I/O parameters are incorrect, " -- OGBUG: dead store -- overwritten by the next strcpy */
            stu_strcpy(string, audio_error_messages[1]);
        } break;
        case SND_Bad_Music_IO:                      /* loc_323AB */
        {
            stu_strcpy(string, audio_error_messages[7]);    /* OGBUG: dead store -- overwritten by the next strcpy */
            stu_strcpy(string, audio_error_messages[1]);
        } break;
        case SND_Invalid_Digi_IO:                   /* loc_323B0: jmp short $+2 */
        case SND_Bad_Digi_IO:                       /* loc_323B2 */
        {
            stu_strcpy(string, audio_error_messages[8]);    /* "Digi Driver " -- OGBUG: dead store -- overwritten by the next strcpy */
            stu_strcpy(string, audio_error_messages[6]);    /* OGBUG: dead store -- overwritten by the next strcpy */
            stu_strcpy(string, audio_error_messages[1]);
        } break;
        case SND_Not_SFX_File:                      /* loc_323C6 */
        {
            stu_strcpy(string, audio_error_messages[9]);    /* "Not a valid sound file" */
        } break;
        case SND_Not_XMIDI_File:                    /* loc_323CB */
        {
            stu_strcpy(string, audio_error_messages[11]);   /* "Couldn't load XMIDI file" */
        } break;
        case SND_Sequence_Failure:                  /* loc_323D0 */
        {
            stu_strcpy(string, audio_error_messages[12]);   /* "Sequence did not register" */
        } break;
        case SND_Timbre_Missing:                    /* loc_323D5 */
        {
            stu_strcpy(string, audio_error_messages[13]);   /* "Timbre not found" */
        } break;
        case SND_Couldnt_Load_File:                 /* AudErr_13 */
        {
            stu_strcpy(string, audio_error_messages[14]);   /* "Could not load" */
            stu_strcat(string, audio_error_messages[10]);   /* " sound file" */
        } break;
        case SND_Invalid_File:                      /* AudErr_14: jmp short $+2 */
        case SND_Not_Sound_File:                    /* AudErr_15 */
        {
            stu_strcpy(string, audio_error_messages[15]);   /* "Not a valid" */
            stu_strcat(string, audio_error_messages[10]);   /* " sound file" */
        } break;
        case SND_Couldnt_Load_SND_File:             /* loc_323FF */
        {
            stu_strcpy(string, audio_error_messages[16]);   /* "Could not load sound file" */
        } break;
        default:
        {
            /* OGBUG: cmp bx,16 / ja @@Done -- an error above 16 quits with the stack buffer as it was, never written (here: empty) */
        } break;
    }

    Exit_With_Message(string);
    /* END:     CLAUDE */
    /* END:     REBUG */
}
