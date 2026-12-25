/*
    WIZARDS.EXE
        ...
        seg001
        ...
        seg009
        ...


What did I mean by "T4"?
...something ~4X genre?
// ~ MOX & MOX2 //MoO2

*/

#ifndef MOX_UNORG_H
#define MOX_UNORG_H

#include "MOX_TYPE.h"

#include <stdio.h>  /* FILE */

#ifdef __cplusplus
extern "C" {
#endif



/*
MOX_T4.C
// WZD s001p03
void Toggle_Pages_Effect(void)

; executes a VGA page flip using a special effect for
; screen transition set through VGA_PageFlipEffect,
; which is zeroed out afterward:
;   0 - simple flip, no extra effect
;   1 - left to right cut (not used in the game)
;   2 - black cut with the new image fading in
;   3 - mosaic effect
;   4 - grow out from a square (not used in the game)
;   5 - writes out the DAC, but DOES NOT do a page flip

    Default: Refresh_Palette(); Toggle_Pages();
    Main Screen sets it to 4 before calling Outpost_Screen()
    NameStartingCity_Dialog_Popup sets it to 3 before returning to Main Screen
    Load Screen sets it to 2 when preparing to loop back to Main Screen
    Production Screen sets it to 3 before returning to City Screen / CityList Screen

*/
enum e_PAGE_FLIP_EFFECT_TYPE
{
    pfe_Default = 0,  // ~== default, as in not matched in the switch{}
    pfe_WipeRight = 1,
    pfe_TogglePagesFadeIn = 2,  /* ¿ MoO2  Module: MISC  Fade_To_Palette_() ?  ¿ MoM: only used for 'Cartographer Screen' ? */
    pfe_Dissolve = 3,
    pfe_GrowOut = 4,
    pfe_Palette = 5
};



extern int16_t current_screen;
extern int16_t previous_screen;



// WZD dseg:9992
extern int16_t _page_flip_grow_out_frames;
// WZD dseg:9994
extern int16_t _page_flip_grow_out_y;
// WZD dseg:9996
extern int16_t _page_flip_grow_out_x;



extern int16_t _page_flip_effect;



// MGC dseg:27FF                                                 BEGIN: seg001 - Initialized Data  (main)

// MGC dseg:27FF 43 4F 4E 46 49 47 2E 4D 4F 4D 00                CONFIG_MOM db 'CONFIG.MOM',0            ; DATA XREF: _main+12^o ...
// MGC dseg:280A 52 75 6E 20 49 4E 53 54 41 4C 4C 20 74 6F 20 63+cnst_ConfigErr db 'Run INSTALL to configure MASTER OF MAGIC.',0Ah
// MGC dseg:280A 4F 46 20 4D 41 47 49 43 2E 0A 0A 00             db 0Ah,0
// MGC dseg:2836 72 62 00                                        cnst_ReadBinary db 'rb',0               ; DATA XREF: _main:@@Found_ConfigMom^o ...
// MGC dseg:2836                                                                                         ; "read binary" open mode constant

// MGC dseg:2839 49 6E 69 74 69 61 6C 69 7A 69 6E 67 20 52 6F 6C+cnst_MIDI_Init db 'Initializing Roland Drivers...$',0
// MOX_Data  extern char str_Initializing_Roland_Drivers[];

// MGC dseg:2859 53 41 56 45 00                                  cnst_SAVE db 'SAVE',0                   ; DATA XREF: _main+1D9^o ...
// MGC dseg:285E 2E 47 41 4D 00                                  cnst_SAVE_ext db '.GAM',0               ; DATA XREF: _main+1F7^o ...
// MGC dseg:2863 4D 41 47 49 43 2E 53 45 54 00                   cnst_Set_File db 'MAGIC.SET',0          ; DATA XREF: _main+241^o
// MGC dseg:286D 77 62 00                                        cnst_WB db 'wb',0                       ; DATA XREF: _main+23D^o
// MGC dseg:2870 46 4F 4E 54 53 2E 4C 42 58 00                   fonts_lbx_file__main db 'FONTS.LBX',0   ; DATA XREF: _main+2AF^o
// MGC dseg:287A
extern char music_lbx__main[];
// MGC dseg:2880 54 68 61 6E 6B 20 79 6F 75 20 66 6F 72 20 70 6C+str_quit_message__main db 'Thank you for playing Master of Magic!',0
// MGC dseg:2880 61 79 69 6E 67 20 4D 61 73 74 65 72 20 6F 66 20+                                        ; DATA XREF: Menu_Screen_Control+D1^o

// MGC dseg:2880                                                 END: seg001 - Initialized Data  (main)



/*
    WIZARDS.EXE seg001
*/

// WZD s001p03
void Toggle_Pages_Effect(void);

// WZD s001p04
void Fade_Out(void);

// WZD s001p05
void Fade_In(void);

// WZD s001p06
// LoadScr.c  Update_Loaded_Game2()

// WZD s001p07
// random.c  Get_Weighted_Choice()
// WZD s001p08
// random.c  Get_Weighted_Choice_Long()
// WZD s001p09
// random.c  Get_Weighted_Best_Choice()
// WZD s001p10
// random.c  Get_Weighted_Choice_Best_Long()

// WZD s001p11
void s001p11_empty_function(void);

// WZD s001p12
void s001p12_empty_function(void);

// WZD s001p13
void Play_Left_Click(void);

/* HACK */  extern int16_t g_magic_exe_context;

// MGC s001p02
void Play_Standard_Click_MGC(void);

// WZD s001p14
void Play_Standard_Click(void);

// WZD s001p15
void Play_Left_Click2(void);

// WZD s001p16
void s001p16_empty_function(void);



/*
    WIZARDS.EXE  seg009
*/

// WZD s009p01
FILE * lbx_open(char * lbx_name);

// WZD s009p02
void lbx_close(FILE * lbx_handle);

// WZD s009p03
int16_t lbx_seek(int32_t offset, FILE * file_handle);

// WZD s009p04
int32_t lbx_lof(FILE * lbx_handle);

// WZD s009p05
int16_t lbx_read_sgmt(SAMB_ptr dst, uint16_t nbytes, FILE * file_handle);

// WZD s009p06
int16_t lbx_read_ofst(byte_ptr ofst, uint16_t nbytes, FILE * lbx_handle);

// WZD s009p07
void far_strcpy(char * dst, char * src);



#ifdef __cplusplus
}
#endif

#endif  /* MOX_UNORG_H */
