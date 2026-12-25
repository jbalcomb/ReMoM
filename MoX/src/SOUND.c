/*
    WIZARDS.EXE
        seg038  "SOUND"

MoO2
    Module: sound

*/

#include "../../STU/src/STU_DBG.h"
#include "../../STU/src/STU_LOG.h"
#include "../../STU/src/STU_GRAF.h"

#include "../../ext/stu_compat.h"

#include "AIL.h"
#include "Allocate.h"
#include "EXIT.h"
#include "GFILE.h"
#include "LBX_Load.h"
#include "MOX_DEF.h"
#include "MOX_T4.h"
#include "MOX_TYPE.h"

#include <ctype.h>      /* isalnum(), toupper(); */
#include <stdio.h>      /* FILE; fclose(); */
#include <stdlib.h>
#include <string.h>     /* memset(), stu_strcat(), stu_strcpy(); */

#include "SOUND.h"

#include "../../platform/include/Platform.h"

extern FILE * _gf_fhandle;



// WZD dseg:82A8                                                 BEGIN:  seg038 - Initialized Data  (SOUND)

// WZD dseg:82A8
int16_t AIL_mdi_driver = 0;

// WZD dseg:82AA
int16_t AIL_dig_driver = 0;

// WZD dseg:82AC
int16_t audio_initialized = ST_FALSE;

// WZD dseg:82AE
int16_t midi_driver_handle = ST_UNDEFINED;

// WZD dseg:82B0
int16_t digi_driver_handle = ST_UNDEFINED;

// WZD dseg:82B2
int16_t sequence_handle = -2;

// WZD dseg:82B4 FE FF                                           dw 0FFFEh
/* OGBUG: unused -- a second -2 word after sequence_handle; nothing in WIZARDS.EXE references it */

// WZD dseg:82B6
char * state_table_pointer = ST_NULL;

// WZD dseg:82BA 00                                              db 0
// WZD dseg:82BB 00                                              db 0
// WZD dseg:82BC 00                                              db 0
// WZD dseg:82BD 00                                              db 0
/* OGBUG: unused -- four zero bytes (a dword) after state_table_pointer; nothing in WIZARDS.EXE references them */

// WZD dseg:82BE
int16_t sound_driver_count = 0;

// WZD dseg:82C0                                                 tokens db 'AIDT',0
// AIL_board_ID()'s `static char tokens[]` (declared in the function; AIL BLASTER.C AIL_board_ID())

// WZD dseg:82C5 00                                              align 2

// WZD dseg:82C6                                                 base dw 16,10,10,10
// AIL_board_ID()'s `static int base[]` (declared in the function)

// WZD dseg:82CE                                                 targets dw offset t.default_IO, offset t.default_IRQ, offset t.default_DMA, offset type
// AIL_board_ID()'s `static int * targets[]` (declared in the function)

// WZD dseg:82D6
/* the loader upper-cases the name and cuts it at the '.' in place (Strip_File_Extension()), so the name has to be writable: a literal at the call sites is read-only in a Release build and crashes there */
char snddrv_lbx_file__seg038[] = "SNDDRV.LBX";

// WZD dseg:82E0
char str_empty_string__seg038[] = "";

// WZD dseg:82E1
char str_prefix_GTL_filename[] = "FAT.";

// WZD dseg:82E6
char str_rb__seg038[] = "rb";

// WZD dseg:82E9
// char BLASTER__env_name[] = "BLASTER";

// WZD dseg:82F1
//  BLASTER.C character constant
// char BLASTER__env_string[] = "0123456789ABCDEF";

// WZD dseg:8302
char str_You_selected_an_invalid_sound_driver_[] = "You selected an invalid sound driver, ";
// WZD dseg:8329
char str_reconfigure_hardware_options[] = "reconfigure hardware options";
// WZD dseg:8346
char str_You_selected_an_invalid_digi_driver_[] = "You selected an invalid digi driver, ";
// WZD dseg:836C
char str_Sound_driver_is_not_a_valid_XMIDI_driver_[] = "Sound driver is not a valid XMIDI driver, ";
// WZD dseg:8397
char str_Digi_driver_is_not_a_valid_DSP_driver_[] = "Digi driver is not a valid DSP driver, ";
// WZD dseg:83BF
char str_Music_[] = "Music ";
// WZD dseg:83C6
char str_IO_parameters_are_incorrect_[] = "I/O parameters are incorrect, ";
// WZD dseg:83E5
char str_Music_IO_parameters_are_incorrect_[] = "Music I/O parameters are incorrect, ";
// WZD dseg:840A
char str_Digi_Driver_[] = "Digi Driver ";
// WZD dseg:8417
char str_Not_a_valid_sound_file[] = "Not a valid sound file";
// WZD dseg:8422
/* dseg:8422 " sound file" is the tail of the string at dseg:8417: Audio_Error() passes (str_Not_a_valid_sound_file + 11) */
// WZD dseg:842E
char str_Couldnt_load_XMIDI_file[] = "Couldn't load XMIDI file";
// WZD dseg:8447
char str_Sequence_did_not_register[] = "Sequence did not register";
// WZD dseg:8461
char str_Timbre_not_found[] = "Timbre not found";
// WZD dseg:8472
char str_Could_not_load[] = "Could not load";
// WZD dseg:8481
char str_Not_a_valid[] = "Not a valid";
// WZD dseg:848D
char str_Could_not_load_sound_file[] = "Could not load sound file";

// WZD dseg:84A7 00                                              align 2

// WZD dseg:84A7                                                 END:  seg038 - Initialized Data  (SOUND)



// WZD dseg:E8B0                                                 BEGIN:  seg038 - Uninitialized Data  (SOUND)

// WZD dseg:E8B0 00 00                                           STATIC__len dw 0
// load_global_timbre()'s `static len` (declared in the function)

// WZD dseg:E8B2                                                 t AIL_drvr_desc <0>
// AIL_board_ID()'s `static drvr_desc t` (declared in the function)

// WZD dseg:E8CA                                                 type dw 0
// AIL_board_ID()'s `static int type` (declared in the function)

// WZD dseg:E8CC 00 00 00 00 00 00                               STATIC__GTL_hdr GTL_Header_Record <0>
// load_global_timbre()'s `static GTL_hdr`, 6 bytes (declared in the function)

// WZD dseg:E8D2
char timbre_file_suffix[22];

// WZD dseg:E8E8
uint16_t * timb_ptr;

// WZD dseg:E8EC 00 00 00 00                                     timb dd 0
char * timb;

// WZD dseg:E8F0
SAMB_ptr digi_driver_file;
// WZD dseg:E8F4
SAMB_ptr midi_driver_file;
// WZD dseg:E8F8
drvr_desc * digi_driver_desc;
// WZD dseg:E8FC
drvr_desc * midi_driver_desc;
// WZD dseg:E900
SAMB_ptr digi_sound_buffer;
// WZD dseg:E904
SAMB_ptr midi_sound_buffer;

// WZD dseg:E908
char GTL_filename[16];

// WZD dseg:E918
/*
Global Timbre Library file
*/
FILE * GTL;

// WZD dseg:E918                                                 END:  seg038 - Uninitialized Data  (SOUND)



/*
    WIZARDS.EXE  seg038
*/

// WZD s038p01
/*
NOT an AIL library function
loads a timbre into a global buffer so it can be installed to an XMIDI device (non-stdio static memory modification of a function from the AIL examples)
returns a pointer to the timbre data or NULL
source: miles214\examples\xplay.c
C:\STU\devel\Audio Interface Library (AIL)\AIL2\A214_D3\MIXDEMO.C
C:\STU\devel\Audio Interface Library (AIL)\AIL2\A214_D3\XPLAY.C
Standard C routine for Global Timbre Library access
static void far *load_global_timbre(FILE *GTL, unsigned bank, unsigned patch)
*/
static void * load_global_timbre(FILE * GTL, uint16_t bank, uint16_t patch)
{
    static uint16_t len = 0;
    static struct
    {
        char patch;
        char bank;
        unsigned long offset;
    } GTL_hdr;
    static uint8_t GTL_hdr_bytes[6];
    if(GTL == NULL) { return NULL; }
    fseek_global_file(GTL, 0L, SEEK_SET);
    do
    {
        fread_global_file(GTL_hdr_bytes, 6, 1, GTL);
        GTL_hdr.patch = GTL_hdr_bytes[0];
        GTL_hdr.bank = GTL_hdr_bytes[1];
        GTL_hdr.offset = (unsigned long)GTL_hdr_bytes[2] | ((unsigned long)GTL_hdr_bytes[3] << 8) | ((unsigned long)GTL_hdr_bytes[4] << 16) | ((unsigned long)GTL_hdr_bytes[5] << 24);
        if(GTL_hdr.bank == -1) { return NULL; }
    }
    while((GTL_hdr.bank != bank) || (GTL_hdr.patch != patch));
    fseek_global_file(GTL, GTL_hdr.offset, SEEK_SET);
    fread_global_file(&len, 2, 1, GTL);
    *timb_ptr = len;
    fread_global_file((timb_ptr + 1), (len - 2), 1, GTL);
    return timb_ptr;
}


/*
    ReMoM: the asm stops the game with "Timbre not found" when the timbre file (FAT.OPL, FAT.MT, ...) is missing.  A ReMoM data folder may
    hold only the .LBX files, so Play_Sound() plays no music instead (logged once).  Audio_Init() keeps the asm's stop for the Roland
    timbre-init sequence, whose SEQ_DONE wait would otherwise never end.
    True when sound_buffer is an XMIDI sound that needs the timbre file and the file can't be opened from the data folder's search path.
*/
static int16_t Timbre_File_Missing(SAMB_ptr sound_buffer)
{
    FILE * timbre_file = NULL;
    if(
        (GET_2B_OFS(sound_buffer, 0) != SNDMAGSIG) ||
        (GET_2B_OFS(sound_buffer, 2) != 1) ||
        (audio_initialized == ST_FALSE) ||
        (sound_driver_count != 2) ||
        (AIL_mdi_driver <= SND_Speaker) ||
        (AIL_mdi_driver == SND_GMIDI)
    )
    {
        return ST_FALSE;
    }
    timbre_file = STU_GRAF_Open_Asset(GTL_filename, "rb");
    if(timbre_file == NULL) { return ST_TRUE; }
    fclose(timbre_file);
    return ST_FALSE;
}


// WZD s038p02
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
    uint32_t state_table_size = 0;
    char * timbre_cache_pointer = 0;
    int16_t digi_set = 0;
    SAMB_ptr timb_seg = 0;
    char * state_table = 0;
    char * timbre_cache = 0;
    int16_t midi_set = 0;
    SAMB_ptr gmidi_timbre_init = 0;
    SAMB_ptr roland_timbre_init = 0;
    int16_t sound_blaster_type = 0;
    uint16_t timbre_cache_size = 0;
    midi_set = ST_FALSE;
    digi_set = ST_FALSE;
    AIL_mdi_driver = midi_driver;
    AIL_dig_driver = digi_driver;
    if(audio_initialized != ST_FALSE) { return ST_TRUE; }
    if((midi_io != ST_UNDEFINED) || (midi_irq != ST_UNDEFINED) || (midi_dma != ST_UNDEFINED))
    {
        midi_set = ST_TRUE;
        use_midi_io = midi_io;
        use_midi_irq = midi_irq;
        use_midi_dma = midi_dma;
    }
    if((digi_io != ST_UNDEFINED) || (digi_irq != ST_UNDEFINED) || (digi_dma != ST_UNDEFINED))
    {
        digi_set = ST_TRUE;
        use_digi_io = digi_io;
        use_digi_irq = digi_irq;
        use_digi_dma = digi_dma;
    }
    if((midi_driver == SND_NONE) && (digi_driver == SND_NONE))
    {
        sound_driver_count = 0;
        return ST_TRUE;
    }
    if(midi_driver == SND_Speaker)
    {
        sound_driver_count = 1;
    }
    else
    {
        if((sound_channels == 1) && (digi_driver == SND_NONE))
        {
            sound_driver_count = 0;
            return ST_TRUE;
        }
        sound_driver_count = 1;
        if((sound_channels == 2) && (AIL_mdi_driver > SND_Speaker))
        {
            sound_driver_count = 2;
        }
        else
        {
            if(digi_driver == SND_NONE)
            {
                sound_driver_count = 0;
                return ST_TRUE;
            }
            sound_driver_count = 1;
        }
    }
    if((AIL_mdi_driver == SND_SBPro) || (AIL_mdi_driver == SND_SBPro2))
    {
        sound_blaster_type = AIL_board_ID();
        if(sound_blaster_type == 0) { Audio_Error(SND_bad_driver); }
        switch(sound_blaster_type - 1)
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
            case 2:  /* "Sound Blaster V2.0"  */  /* NOTE: uses the V1.5 driver */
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
/* BEGIN:   CLAUDE */
    // if(AIL_mdi_driver > SND_Speaker) { midi_driver_file = Farload("SNDDRV.LBX", ((midi_driver - 1) * 2)); }
    // if(AIL_dig_driver > SND_NONE) { digi_driver_file = Farload("SNDDRV.LBX", (((AIL_dig_driver - 1) * 2) + 1)); }
    if(AIL_mdi_driver > SND_Speaker) { midi_driver_file = Farload(snddrv_lbx_file__seg038, ((midi_driver - 1) * 2)); }
    if(AIL_dig_driver > SND_NONE) { digi_driver_file = Farload(snddrv_lbx_file__seg038, (((AIL_dig_driver - 1) * 2) + 1)); }
/* END:     CLAUDE */
    AIL_startup();
    if(AIL_mdi_driver > SND_Speaker) { midi_driver_handle = AIL_register_driver(midi_driver_file); }
    if(AIL_dig_driver > SND_NONE) { digi_driver_handle = AIL_register_driver(digi_driver_file); }
    if((midi_driver_handle == ST_UNDEFINED) && (AIL_mdi_driver > SND_Speaker))
    {
        AIL_shutdown(NULL);
        sound_driver_count = 0;
        Audio_Error(SND_driver_error);
    }
    if((digi_driver_handle == ST_UNDEFINED) && (AIL_dig_driver > SND_NONE))
    {
        AIL_shutdown(NULL);
        sound_driver_count = 0;
        Audio_Error(SND_invalid_Digi_driver);
    }
    if(AIL_mdi_driver > SND_Speaker) { midi_driver_desc = AIL_describe_driver(midi_driver_handle); }
    if(AIL_dig_driver > SND_NONE) { digi_driver_desc = AIL_describe_driver(digi_driver_handle); }
    if((AIL_mdi_driver > SND_Speaker) && (midi_driver_desc->drvr_type != XMIDI_DRVR))
    {
        AIL_shutdown(NULL);
        sound_driver_count = 0;
        Audio_Error(SND_Invalid_XMIDI_driver);
    }
    if((AIL_dig_driver > SND_NONE) && (digi_driver_desc->drvr_type != DSP_DRVR))
    {
        AIL_shutdown(NULL);
        sound_driver_count = 0;
        Audio_Error(SND_not_DSP_driver);
    }
    if(midi_set != ST_FALSE)
    {
        if(midi_dma != ST_UNDEFINED)
        {
            prev_midi_dma = midi_driver_desc->default_DMA;
            midi_driver_desc->default_DMA = use_midi_dma;
        }
        if(midi_io != ST_UNDEFINED)
        {
            prev_midi_io = midi_driver_desc->default_IO;
            midi_driver_desc->default_IO = use_midi_io;
        }
        if(midi_irq != ST_UNDEFINED)
        {
            prev_midi_irq = midi_driver_desc->default_IRQ;
            midi_driver_desc->default_IRQ = use_midi_irq;
        }
    }
    if(digi_set != ST_FALSE)
    {
        if(digi_dma != ST_UNDEFINED)
        {
            prev_digi_dma = digi_driver_desc->default_DMA;
            digi_driver_desc->default_DMA = use_digi_dma;
        }
        if(digi_io != ST_UNDEFINED)
        {
            prev_digi_io = digi_driver_desc->default_IO;
            digi_driver_desc->default_IO = use_digi_io;
        }
        if(digi_irq != ST_UNDEFINED)
        {
            prev_digi_irq = digi_driver_desc->default_IRQ;
            digi_driver_desc->default_IRQ = use_digi_irq;
        }
    }
    /*
        BEGIN:  Detect Device
    */
    if(AIL_mdi_driver > SND_Speaker)
    {
        if(!AIL_detect_device(midi_driver_handle, midi_driver_desc->default_IO, midi_driver_desc->default_IRQ, midi_driver_desc->default_DMA, midi_driver_desc->default_DRQ))
        {
            if(midi_set != ST_FALSE)
            {
                midi_driver_desc->default_DMA = prev_midi_dma;
                midi_driver_desc->default_IO = prev_midi_io;
                midi_driver_desc->default_IRQ = prev_midi_irq;
                if(!AIL_detect_device(midi_driver_handle, midi_driver_desc->default_IO, midi_driver_desc->default_IRQ, midi_driver_desc->default_DMA, midi_driver_desc->default_DRQ))
                {
                    AIL_shutdown(NULL);
                    sound_driver_count = 0;
                    Audio_Error(SND_Invalid_Music_IO);
                }
            }
            else
            {
                AIL_shutdown(NULL);
                sound_driver_count = 0;
                Audio_Error(SND_Bad_Music_IO);
            }
        }
    }
    if(AIL_dig_driver > SND_NONE)
    {
        if(!AIL_detect_device(digi_driver_handle, digi_driver_desc->default_IO, digi_driver_desc->default_IRQ, digi_driver_desc->default_DMA, digi_driver_desc->default_DRQ))
        {
            if(digi_set != ST_FALSE)
            {
                digi_driver_desc->default_DMA = prev_digi_dma;
                digi_driver_desc->default_IO = prev_digi_io;
                digi_driver_desc->default_IRQ = prev_digi_irq;
                if(!AIL_detect_device(digi_driver_handle, digi_driver_desc->default_IO, digi_driver_desc->default_IRQ, digi_driver_desc->default_DMA, digi_driver_desc->default_DRQ))
                {
                    AIL_shutdown(NULL);
                    sound_driver_count = 0;
                    Audio_Error(SND_Invalid_Digi_IO);
                }
            }
            else
            {
                AIL_shutdown(NULL);
                sound_driver_count = 0;
                Audio_Error(SND_Bad_Digi_IO);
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
        AIL_init_driver(digi_driver_handle, digi_driver_desc->default_IO, digi_driver_desc->default_IRQ, digi_driver_desc->default_DMA, digi_driver_desc->default_DRQ);
    }
    if(AIL_mdi_driver > SND_Speaker)
    {
        AIL_init_driver(midi_driver_handle, midi_driver_desc->default_IO, midi_driver_desc->default_IRQ, midi_driver_desc->default_DMA, midi_driver_desc->default_DRQ);
    }
    /*
        END:  Init Driver
    */
    state_table_size = AIL_state_table_size(midi_driver_handle);
    state_table = (char *)Allocate_Space(((state_table_size / SZ_PARAGRAPH_B) + 1));
    state_table_pointer = state_table;
    // stu_strcpy(GTL_filename, "FAT.");
    stu_strcpy(GTL_filename, str_prefix_GTL_filename);
    if(midi_driver_desc != NULL) { far_strcpy(timbre_file_suffix, midi_driver_desc->data_suffix); }
    stu_strcat(GTL_filename, timbre_file_suffix);
    timbre_cache_size = AIL_default_timbre_cache_size(midi_driver_handle);
    if(timbre_cache_size > 2000) { timbre_cache_size = 2000; }
    if(timbre_cache_size != 0)
    {
        timbre_cache = (char *)Allocate_Space(((timbre_cache_size / SZ_PARAGRAPH_B) + 1));
        timbre_cache_pointer = timbre_cache;
        AIL_define_timbre_cache(midi_driver_handle, timbre_cache_pointer, timbre_cache_size);
    }
    audio_initialized = ST_TRUE;
    timb_seg = Allocate_Space(20);
    timb_ptr = (uint16_t *)timb_seg;
    if(AIL_mdi_driver == SND_Roland)
    {
        roland_timbre_init = Farload(snddrv_lbx_file__seg038, 20);
        if(Timbre_File_Missing(roland_timbre_init) == ST_TRUE)
        {
            AIL_shutdown(NULL);
            Audio_Error(SND_Timbre_Missing);
        }
        Play_Sound(roland_timbre_init);
        while(Is_Music_Playing() != SEQ_DONE) { }
    }
    if(AIL_mdi_driver == SND_GMIDI)
    {
        gmidi_timbre_init = Farload(snddrv_lbx_file__seg038, 21);
        Play_Sound(gmidi_timbre_init);
        while(Is_Music_Playing() != SEQ_DONE) { }
    }
    return ST_TRUE;
}


// WZD s038p03
int16_t Play_Sound(SAMB_ptr sound_buffer)
{
    int16_t timbre_required = 0;
    int16_t sound_type = 0;
    uint16_t bank = 0;
    uint16_t patch = 0;
    static int16_t warned_no_timbre_file = ST_FALSE;
    if(sound_buffer == NULL) { return 1; }
    if(Timbre_File_Missing(sound_buffer) == ST_TRUE)
    {
        if(warned_no_timbre_file == ST_FALSE)
        {
            LOG_WARN(LOG_CAT_STU_SND, "Play_Sound: no timbre file %s in the game data -- no music (copy the FAT.* files with the .LBX files)", GTL_filename);
            warned_no_timbre_file = ST_TRUE;
        }
        return 1;
    }
    if((audio_initialized == ST_FALSE) || (sound_driver_count == 0)) { return 1; }
    if(sound_driver_count == 2)
    {
        if(Far_Peek_Word(sound_buffer, 0) != SNDMAGSIG)
        {
            AIL_shutdown(NULL);
            Audio_Error(SND_Not_SFX_File);
        }
        sound_type = Far_Peek_Word(sound_buffer, 2);
        sound_buffer = (sound_buffer + SZ_PARAGRAPH_B);
        switch(sound_type)
        {
            case 1:
            {
                if(AIL_mdi_driver < SND_AdLib) { return 1; }
                Stop_Music();
                midi_sound_buffer = sound_buffer;
                if(midi_sound_buffer == ST_NULL)
                {
                    AIL_shutdown(NULL);
                    Audio_Error(SND_Not_XMIDI_File);
                }
                if((sequence_handle = AIL_register_sequence(midi_driver_handle, midi_sound_buffer, 0, state_table_pointer, NULL)) == -1)
                {
                    Audio_Error(SND_Sequence_Failure);
                }
                if(AIL_mdi_driver != SND_GMIDI)
                {
                    GTL = STU_GRAF_Open_Asset(GTL_filename, str_rb__seg038);
                    _gf_fhandle = GTL;
                    while((timbre_required = AIL_timbre_request(midi_driver_handle, sequence_handle)) != -1)
                    {
                        bank = timbre_required / 256;
                        patch = timbre_required % 256;
                        timb = load_global_timbre(GTL, bank, patch);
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
                    if(GTL != NULL) { fclose_global_file(GTL); }
                }
                AIL_start_sequence(midi_driver_handle, sequence_handle);
            } break;
            case 2:
            {
                if(AIL_dig_driver == SND_NONE) { return 1; }
                digi_sound_buffer = sound_buffer;
                if(digi_sound_buffer == ST_NULL)
                {
                    AIL_shutdown(NULL);
                    Audio_Error(SND_Couldnt_Load_File);
                }
                if(Far_Peek_Word((sound_buffer - SZ_PARAGRAPH_B), 4) != SNDVOCMAGSIG)
                {
                    if((digi_driver_handle != ST_UNDEFINED) && (AIL_dig_driver > SND_NONE)) { AIL_stop_digital_playback(digi_driver_handle); }
                    Far_Poke_Word((sound_buffer - SZ_PARAGRAPH_B), 4, SNDVOCMAGSIG);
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
    if(sound_driver_count == 1)
    {
        if(AIL_dig_driver == SND_NONE) { return 1; }
        if(Far_Peek_Word(sound_buffer, 0) != SNDMAGSIG)
        {
            AIL_shutdown(NULL);
            Audio_Error(SND_Not_Sound_File);
        }
        sound_type = Far_Peek_Word(sound_buffer, 2);
        sound_buffer = (sound_buffer + SZ_PARAGRAPH_B);
        if(sound_type == 2)
        {
            digi_sound_buffer = sound_buffer;
            if(digi_sound_buffer == ST_NULL)
            {
                AIL_shutdown(NULL);
                Audio_Error(SND_Couldnt_Load_SND_File);
            }
            if(Far_Peek_Word((sound_buffer - SZ_PARAGRAPH_B), 4) != SNDVOCMAGSIG)
            {
                if((digi_driver_handle != ST_UNDEFINED) && (AIL_dig_driver > SND_NONE)) { AIL_stop_digital_playback(digi_driver_handle); }
                AIL_format_VOC_file(digi_driver_handle, digi_sound_buffer, -1);
                Far_Poke_Word((sound_buffer - SZ_PARAGRAPH_B), 4, SNDVOCMAGSIG);
            }
            AIL_play_VOC_file(digi_driver_handle, digi_sound_buffer, -1);
            AIL_start_digital_playback(digi_driver_handle);
        }
    }
    /* OGBUG: no return value -- @@Done returns whatever ax holds from the last call; no caller reads it */
    /* HACK */ return -1;
}


// WZD s038p04
/* OGBUG: dead code -- no caller in MoM 1.31 */
void Set_Music_Volume(int16_t volume)
{
    int16_t percent = 0;
    if(audio_initialized == ST_FALSE) { return; }
    if(sequence_handle == -2) { return; }
    if(volume < 0) { volume = 0; }
    if(volume > 100) { volume = 100; }
    percent = volume;
    AIL_set_relative_volume(midi_driver_handle, sequence_handle, percent, 0);
}


// WZD s038p05
/* OGBUG: dead code -- no caller in MoM 1.31 */
int16_t Get_Music_Volume(void)
{
    int16_t volume = 0;
    if(audio_initialized == ST_FALSE) { return 0; }
    if(sequence_handle == -2) { return 0; }
    volume = (int16_t)AIL_relative_volume(midi_driver_handle, sequence_handle);
    return volume;
}


// WZD s038p06
void Stop_All_Sounds(void)
{
    int16_t percent = 0;
    if(audio_initialized == ST_FALSE) { return; }
    if(sequence_handle != -2)
    {
        percent = 0;
        if(AIL_sequence_status(midi_driver_handle, sequence_handle) == SEQ_PLAYING)
        {
            AIL_set_relative_volume(midi_driver_handle, sequence_handle, percent, 1000);
        }
    }
    if((digi_driver_handle != ST_UNDEFINED) && (AIL_dig_driver > SND_NONE)) { AIL_stop_digital_playback(digi_driver_handle); }
}


// WZD s038p07
int16_t Is_Music_Playing(void)
{
    int16_t sequence_status = 0;
    if((audio_initialized == ST_FALSE) || (sound_driver_count < 2)) { return SEQ_DONE; }
    sequence_status = AIL_sequence_status(midi_driver_handle, sequence_handle);
    return sequence_status;
}


// WZD s038p08
void Stop_Music(void)
{
    if((audio_initialized == ST_FALSE) || (AIL_mdi_driver == SND_NONE) || (sound_driver_count == 0)) { return; }
    if(AIL_mdi_driver == SND_Speaker)
    {
        /* OGBUG: dead code -- cmp digi_driver_handle,-1 / jz; cmp AIL_dig_driver,0 / jle short $+2: both tests jump to the next instruction either way, so nothing is done (the remains of a statement compiled to nothing) */
        if((digi_driver_handle != ST_UNDEFINED) && (AIL_dig_driver > SND_NONE))
        {
            // jle     short $+2
        }
        return;
    }
    if(sequence_handle != -2)
    {
        if(AIL_sequence_status(midi_driver_handle, sequence_handle) == SEQ_PLAYING) { AIL_stop_sequence(midi_driver_handle, sequence_handle); }
        AIL_release_sequence_handle(midi_driver_handle, sequence_handle);
        sequence_handle = -2;
    }
    /* OGBUG: dead code -- cmp digi_driver_handle,-1 / jz short $+2: the test jumps to the next instruction either way */
    if(digi_driver_handle != ST_UNDEFINED)
    {
        // jz      short $+2
    }
}


// WZD s038p09
void Audio_Uninit(void)
{
    if(((AIL_mdi_driver != SND_NONE) || (AIL_dig_driver != SND_NONE)) && (audio_initialized != ST_FALSE)) { AIL_shutdown(str_empty_string__seg038); }
    midi_driver_handle = ST_UNDEFINED;
    digi_driver_handle = ST_UNDEFINED;
    audio_initialized = ST_FALSE;
}


// WZD s038p10
/* OGBUG: dead code -- no caller in MoM 1.31 */
void Set_Sound_Mode(int16_t sound_channels)
{
    switch(sound_channels)
    {
        case 0:
        {
            if(AIL_mdi_driver != SND_NONE)
            {
                Stop_Music();
                sound_driver_count = 0;
            }
        } break;
        case 1:
        {
            if((AIL_mdi_driver != SND_NONE) && (AIL_dig_driver > SND_NONE))
            {
                Stop_Music();
                sound_driver_count = 1;
            }
            else
            {
                Stop_Music();
                sound_driver_count = 0;
            }
        } break;
        case 2:
        {
            if(AIL_mdi_driver > SND_Speaker) { sound_driver_count = 2; }
            else if(AIL_mdi_driver == SND_Speaker) { sound_driver_count = 1; }
            else { sound_driver_count = 0; }
        } break;
    }
}

// WZD s038p11
/*
C:\STU\devel\Audio Interface Library (AIL)\AIL2\A214_D3\READ.ME
C:\STU\devel\Audio Interface Library (AIL)\AIL2\A214_D3\BLASTER.C
*/
int16_t AIL_board_ID(void)
{
    char string[128] = "";
    char * env = 0;
    int16_t p = 0;
    int16_t num = 0;
    int16_t d = 0;
    int16_t k = 0;
    int16_t j = 0;
    int16_t m = 0;
    int16_t i = 0;
    /* OGBUG: dead store -- the A, I and D values are parsed into t, which nothing reads: SimTex dropped AIL's drvr_desc parameter and its
       `t = *desc;` / `*desc = t;`, so only type leaves the function (as the return value) */
    static drvr_desc t;
    static int type;
    static char tokens[] = "AIDT";
    static int base[] = { 16, 10, 10, 10 };
    static int * targets[] = { &t.default_IO, &t.default_IRQ, &t.default_DMA, &type };
    // env = getenv("BLASTER");
    /* BEGIN:   HACK */
    /* the BLASTER environment variable is set by the Sound Blaster's own setup, which a ReMoM host doesn't have: build the string the card
       the configuration chose would have set (A220 I7 D1, the Sound Blaster Pro defaults; T4 SB Pro OPL3, T2 SB Pro YM3812) */
    if(AIL_mdi_driver == SND_SBPro2) { env = "A220 I7 D1 T4"; }
    else { env = "A220 I7 D1 T2"; }
    /* END:     HACK */
    if(env == ST_NULL) { return 0; }
    stu_strncpy(string, env, 127);
    if(stu_strlen(string) == 0) { return 0; }
    stu_strupr(string);
    for(m = 0; m < (int16_t)stu_strlen(string); m++)
    {
        if((m != 0) && (string[m] != ' ')) { continue; }
        m += (string[m] == ' ');
        k = string[m];
        for(i = 0; i < 4; i++)
        {
            if(k == tokens[i])
            {
                p = m + 1;
                num = 0;
                do
                {
                    d = string[p++];
                    for(j = 0; j < base[i]; j++)
                    {
                        if (toupper(d) == "0123456789ABCDEF"[j])
                            num = (num * base[i]) + j;
                    }
                }
                while(isalnum(d));
                *targets[i] = num;
                break;
            }
        }
    }
    if(type == 0) { return 0; }
    if(type > 4) { type = 4; }
    return type;
}


// WZD s038p12
void Audio_Error(int16_t error)
{
    char string[120] = "";
    switch(error)
    {
        case SND_bad_driver:
        case SND_driver_error:
        {
            stu_strcpy(string, str_You_selected_an_invalid_sound_driver_);    /* OGBUG: dead store -- overwritten by the next strcpy */
            stu_strcpy(string, str_reconfigure_hardware_options);
        } break;
        case SND_invalid_Digi_driver:
        {
            stu_strcpy(string, str_You_selected_an_invalid_digi_driver_);    /* OGBUG: dead store -- overwritten by the next strcpy */
            stu_strcpy(string, str_reconfigure_hardware_options);
        } break;
        case SND_Invalid_XMIDI_driver:
        {
            stu_strcpy(string, str_Sound_driver_is_not_a_valid_XMIDI_driver_);    /* OGBUG: dead store -- overwritten by the next strcpy */
            stu_strcpy(string, str_reconfigure_hardware_options);
        } break;
        case SND_not_DSP_driver:
        {
            stu_strcpy(string, str_Digi_driver_is_not_a_valid_DSP_driver_);    /* OGBUG: dead store -- overwritten by the next strcpy */
            stu_strcpy(string, str_reconfigure_hardware_options);
        } break;
        case SND_Invalid_Music_IO:
        {
            stu_strcpy(string, str_Music_);    /* OGBUG: dead store -- overwritten by the next strcpy */
            stu_strcpy(string, str_IO_parameters_are_incorrect_);    /* OGBUG: dead store -- overwritten by the next strcpy */
            stu_strcpy(string, str_reconfigure_hardware_options);
        } break;
        case SND_Bad_Music_IO:
        {
            stu_strcpy(string, str_Music_IO_parameters_are_incorrect_);    /* OGBUG: dead store -- overwritten by the next strcpy */
            stu_strcpy(string, str_reconfigure_hardware_options);
        } break;
        case SND_Invalid_Digi_IO:
        case SND_Bad_Digi_IO:
        {
            stu_strcpy(string, str_Digi_Driver_);    /* OGBUG: dead store -- overwritten by the next strcpy */
            stu_strcpy(string, str_IO_parameters_are_incorrect_);    /* OGBUG: dead store -- overwritten by the next strcpy */
            stu_strcpy(string, str_reconfigure_hardware_options);
        } break;
        case SND_Not_SFX_File:
        {
            stu_strcpy(string, str_Not_a_valid_sound_file);
        } break;
        case SND_Not_XMIDI_File:
        {
            stu_strcpy(string, str_Couldnt_load_XMIDI_file);
        } break;
        case SND_Sequence_Failure:
        {
            stu_strcpy(string, str_Sequence_did_not_register);
        } break;
        case SND_Timbre_Missing:
        {
            stu_strcpy(string, str_Timbre_not_found);
        } break;
        case SND_Couldnt_Load_File:
        {
            stu_strcpy(string, str_Could_not_load);
            stu_strcat(string, (str_Not_a_valid_sound_file + 11));  /* asm: 8422h, inside "Not a valid sound file" */
        } break;
        case SND_Invalid_File:
        case SND_Not_Sound_File:
        {
            stu_strcpy(string, str_Not_a_valid);
            stu_strcat(string, (str_Not_a_valid_sound_file + 11));  /* asm: 8422h, inside "Not a valid sound file" */
        } break;
        case SND_Couldnt_Load_SND_File:
        {
            stu_strcpy(string, str_Could_not_load_sound_file);
        } break;
        /* OGBUG: cmp bx,16 / ja @@Done -- an error above 16 quits with the stack buffer as it was, never written (here: empty) */
        /* BEGIN:   HACK */
        default:
        {
            stu_strcpy(string, str_empty_string__seg038);
        } break;
        /* END:     HACK */
    }
    Exit_With_Message(string);
}
