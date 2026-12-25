/*
    WIZARDS.EXE
        ...
        seg001
        ...
        seg009
        ...
        ovr063
        ...
        ovr067
        ...
*/

/*
    Meh.
    ...was part of MoM_Init.C
    __not sure what to do with ovr052__
    ...or ovr51
    or how they relate to Init, Loader, Update_Loaded_Game, etc.

    What did I mean by "T4"?

*/

#include "../../ext/stu_compat.h"  /* stu_fopen_ci() */  /* CLAUDE */
#include "../../STU/src/STU_GRAF.h"  /* STU_GRAF_Open_Asset() */  /* CLAUDE */

#include "Fonts.h"
#include "Input.h"
#include "MOM_DAT.h"
#include "MOX_BASE.h"  /* ST_SUCCESS, ST_FAILURE */  /* CLAUDE */
#include "MOX_DAT.h"  /* _screen_seg */
#include "MOX_SET.h"  /* magic_set */
#include "MOX_SND.h"
#include "MOX_TYPE.h"
#include "SOUND.h"
#include "Timer.h"
#include "Util.h"
#include "Video.h"

#include "MOX_T4.h"

#include <stdio.h>  /* FILE, SEEK_SET */



// WZD s001p03
// Toggle_Pages_Effect()

// WZD o060p07
// TILE_VisibilityUpdt()



/*
    ~== {MGC main(), WZD main()}
    *.* |-> Screen_Control()

    MAGIC.EXE
    seg001
    s01p01
    WIZARDS.EXE
    seg001
    s01p01

    MoO2
        Module: INITGAME
        Module: init
*/

/*
Init_STGE()
Init_MoX()
Init_MoM()
Init_MGC()
Init_WZD()
*/

/*
    MGC
        s01p04  Load_Magic_Pictures
        s01p07  Load_Terrain_Stats
        s01p08  Load_Spell_Data
    WZD
        o52p01  Load_Pictures

OON XREF:

*/

/*
    MAGIC.EXE
    seg001
        _main                
        Play_Standard_Click_MGC         
        Menu_Screen_Control  
        Load_Magic_Pictures   
        Main_Menu_Screen     
        Draw_Main_Menu_Screen
        Load_Terrain_Stats        
        Load_Spell_Data        
        Set_Main_Menu_Screen_Help_List 

    WIZARDS.EXE
    seg001
        _main                 
        Screen_Control        
        Toggle_Pages_Effect           
        VGA_Fade_Out          
        Fade_In               
        Update_Loaded_Game2
        Get_Weighted_Choice    
        RNG_WeightedPick32    
        UU_RNG_HighestPick16  
        UU_RNG_HighestPick32  
        s001p11_empty_function
        s001p12_empty_function
        Play_Left_Click
        Play_Standard_Click
        Play_Left_Click2
        s001p16_empty_function

*/





int16_t current_screen;
int16_t previous_screen;



/*
only used twice, from 'Main Screen'

Toggle_Pages_Effect()
    PageFlipEffect == 4
    RP_VGA_GrowOutFlip(_page_flip_grow_out_x, _page_flip_grow_out_y, _page_flip_grow_out_frames, (_screen_seg + 400));
*/
// WZD dseg:9992
int16_t _page_flip_grow_out_frames;
// WZD dseg:9994
int16_t _page_flip_grow_out_y;
// WZD dseg:9996
int16_t _page_flip_grow_out_x;



// WZD dseg:9C8E
// ...unitialized data...after MSG's, before TBL's...
int16_t _page_flip_effect;



// MGC dseg:27FF                                                 BEGIN: seg001 - Initialized Data  (main)

// MGC dseg:27FF 43 4F 4E 46 49 47 2E 4D 4F 4D 00                CONFIG_MOM db 'CONFIG.MOM',0            ; DATA XREF: _main+12^o ...
// MGC dseg:280A 52 75 6E 20 49 4E 53 54 41 4C 4C 20 74 6F 20 63+cnst_ConfigErr db 'Run INSTALL to configure MASTER OF MAGIC.',0Ah
// MGC dseg:280A 4F 46 20 4D 41 47 49 43 2E 0A 0A 00             db 0Ah,0
// MGC dseg:2836 72 62 00                                        cnst_ReadBinary db 'rb',0               ; DATA XREF: _main:@@Found_ConfigMom^o ...
// MGC dseg:2836                                                                                         ; "read binary" open mode constant

// MGC dseg:2839
// MOM_Data  char str_Initializing_Roland_Drivers[] = "Initializing Roland Drivers...$";

// MGC dseg:2859 53 41 56 45 00                                  cnst_SAVE db 'SAVE',0                   ; DATA XREF: _main+1D9^o ...
// MGC dseg:285E 2E 47 41 4D 00                                  cnst_SAVE_ext db '.GAM',0               ; DATA XREF: _main+1F7^o ...
// MGC dseg:2863 4D 41 47 49 43 2E 53 45 54 00                   cnst_Set_File db 'MAGIC.SET',0          ; DATA XREF: _main+241^o
// MGC dseg:286D 77 62 00                                        cnst_WB db 'wb',0                       ; DATA XREF: _main+23D^o
// MGC dseg:2870 46 4F 4E 54 53 2E 4C 42 58 00                   fonts_lbx_file__main db 'FONTS.LBX',0   ; DATA XREF: _main+2AF^o
// MGC dseg:287A
char music_lbx__main[] = "music";
// MGC dseg:2880 54 68 61 6E 6B 20 79 6F 75 20 66 6F 72 20 70 6C+str_quit_message__main db 'Thank you for playing Master of Magic!',0
// MGC dseg:2880 61 79 69 6E 67 20 4D 61 73 74 65 72 20 6F 66 20+                                        ; DATA XREF: Menu_Screen_Control+D1^o

// MGC dseg:2880                                                 END: seg001 - Initialized Data  (main)



/*
    WIZARDS.EXE seg001
*/

// WZD s001p03
// ; executes a VGA page flip using a special effect for
// ; screen transition set through VGA_PageFlipEffect,
// ; which is zeroed out afterward:
// ;   0 - simple flip, no extra effect
// ;   1 - left to right cut (not used in the game)
// ;   2 - black cut with the new image fading in
// ;   3 - mosaic effect
// ;   4 - grow out from a square (not used in the game)
// ;   5 - writes out the DAC, but DOES NOT do a page flip
// 
/*
    Default: Refresh_Palette(); Toggle_Pages();
    Main Screen sets it to 4 before calling Outpost_Screen()
    NameStartingCity_Dialog_Popup sets it to 3 before returning to Main Screen
    Load Screen sets it to 2 when preparing to loop back to Main Screen
    Production Screen sets it to 3 before returning to City Screen / CityList Screen
*/
/*
switches on (_page_flip_effect - 1)
...means there was no case 0:?
    ...means 0 was also default

*/
void Toggle_Pages_Effect(void)
{
    switch(_page_flip_effect)
    {
        case pfe_WipeRight:
        {
            Wipe_Right_Fade();
        } break;
        case pfe_TogglePagesFadeIn:
        {
            Toggle_Pages();  // |-> Page_Flip()
            Fade_In();
        } break;
        case pfe_Dissolve:
        {
            Refresh_Palette();
            Dissolve_Fade();  // s026p01;  |-> End_Fade() |-> Page_Flip()
        } break;
        case pfe_Palette:
        {
            Refresh_Palette();
        } break;
        case pfe_GrowOut:
        {
            Zoom_Fade(_page_flip_grow_out_x, _page_flip_grow_out_y, _page_flip_grow_out_frames, (_screen_seg + (20 * SCREEN_WIDTH)));
        } break;
        default:  /* pfe_Default */
        {
            Refresh_Palette();
            Toggle_Pages();  // |-> Page_Flip()
        } break;
    }

    _page_flip_effect = pfe_Default;

}


// MGC o050p26
// WZD s001p04
void Fade_Out(void)
{
    int16_t fade_percent;

    for(fade_percent = 25; fade_percent < 101; fade_percent += 25)
    {
        Mark_Time();
        Set_Palette_Changes(0, 255);
        Darken_Palette(fade_percent);
        Release_Time(1);
    }

}


// MGC o050p27
// WZD s001p05
void Fade_In(void)
{
    int16_t fade_percent;
    
    for(fade_percent = 75; fade_percent >= 0; fade_percent -= 25)
    {
        Mark_Time();
        Set_Palette_Changes(0, 255);
        Darken_Palette(fade_percent);
        Release_Time(1);
    }

}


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
/*
duped in MGC as o050p37_empty_function()
*/
void s001p11_empty_function(void)
{
// push    bp
// mov     bp, sp
// pop     bp
// retf
}


// WZD s001p12
/*
duped in MGC as o050p36_empty_function()
*/
void s001p12_empty_function(void)
{
// push    bp
// mov     bp, sp
// pop     bp
// retf
}


// WZD s001p13
/*
Load_Button_Sounds()
SOUNDFX.LBX, 000    SLX19 VO    Standard Button click
SOUNDFX.LBX, 002    OKBUTTN     left button click
*/
void Play_Left_Click(void)
{
    if(magic_set.sound_effects == ST_TRUE) { Play_Sound(snd_left_button_click); }
}


/*
HACK  ReMoM runs MAGIC.EXE (Main Menu, New Game, ...) and WIZARDS.EXE (the game) as one program, and shares code the
two executables each had their own copy of.  ST_TRUE while the OG would be running MAGIC.EXE: at startup and from
scr_Main_Menu_Screen on; ST_FALSE from scr_Main_Screen on (every game passes through it).  Set in Screen_Control().
Lets a shared call site do what the executable it is running for did, e.g. Do_Warning_Box(): MAGIC's Warning_Message calls
Play_Standard_Click_MGC() where WIZARDS' calls Play_Standard_Click().
*/
int16_t g_magic_exe_context = ST_TRUE;

// MGC s001p02
void Play_Standard_Click_MGC(void)
{
/*
proc Play_Standard_Click_MGC far
push    bp
mov     bp, sp
pop     bp
retf
endp Play_Standard_Click_MGC
*/
}
// WZD s001p14
void Play_Standard_Click(void)
{
    if(magic_set.sound_effects == ST_TRUE) { Play_Sound(snd_standard_button_click); }
}


// WZD s001p15
void Play_Left_Click2(void)
{
    if(magic_set.sound_effects == ST_TRUE) { Play_Sound(snd_left_button_click); }
}


// WZD s001p16
void s001p16_empty_function(void)
{
// push    bp
// mov     bp, sp
// pop     bp
// retf
}



/*
    WIZARDS.EXE  seg009
*/

/*
seg009 is a set of thin wrappers around DOS system calls.
lbx_seek is mov ax, 4200h / int 21h (DOS "move file pointer"), and lbx_read_sgmt is mov ah, 3Fh / int 21h (DOS "read from file" into a memory segment).
They exist only because Borland C on DOS needed help to read into far segments.

These functions appear to have originated in the official Microsoft QuickAsm / MASM 5.1/6.0 Help Files (ALANG.HLP).
The exact signature template PROC, Handle:WORD using 4202h was a boilerplate standard distributed in Microsoft’s programmer reference guides during the late 1980s and early 1990s.
The SimTex variation introduced a unique artifact: USES si di es ds.
• The F-Prototype / C-Binding Era: In early F-Prototypes, custom game modding toolkits, and early FidoNet / Usenet (comp.lang.asm.x86) distributions, programmers routinely added generic USES clauses to the top of functions if they planned to wrap the assembly inside a Turbo Pascal or Borland C/C++ wrapper.
*/

// WZD s009p01
/*
opens the file read-only; returns its handle, or 0 when it cannot be opened
*/
FILE * lbx_open(char * lbx_name)
{
    FILE * lbx_handle = 0;
    /* HACK */ lbx_handle = STU_GRAF_Open_Asset(lbx_name, "rb");  /* asm: mov ax, 3D00h / mov dx, [bp+lbx_name] / int 21h -- open the file read-only; CF set on failure, else AX = the handle. ReMoM looks the name up on the data-directory search path; a name that is already a path opens as is */
    if(lbx_handle == NULL)
    {
        return 0;
    }
    return lbx_handle;
}

// WZD s009p02
void lbx_close(FILE * lbx_handle)
{
    /* HACK */ fclose(lbx_handle);  /* asm: mov ah, 3Eh / mov bx, [bp+lbx_handle] / int 21h -- close the file handle */
}

// WZD s009p03
/* moves the file pointer to offset; returns ST_SUCCESS, or ST_FAILURE on a DOS error */
int16_t lbx_seek(int32_t offset, FILE * file_handle)
{
    if(fseek(file_handle, offset, SEEK_SET) != 0) { return ST_FAILURE; }
    return ST_SUCCESS;  /* asm: mov ax, 0FFFFh */
}

// WZD s009p04
/*
moves the file pointer to the end of the file; returns the file's length, or 0 on an error
OGBUG: dead code -- no caller
*/
int32_t lbx_lof(FILE * lbx_handle)
{
    int32_t file_length = 0;
    /* HACK */ if(fseek(lbx_handle, 0, SEEK_END) != 0) { return 0; }
    /* HACK */ file_length = (int32_t)ftell(lbx_handle);
    return file_length;
}

// WZD s009p05
/* reads nbytes from the file into the segment dst; returns ST_SUCCESS, or ST_FAILURE on a DOS error (a short read at the end of the file is not one) */
int16_t lbx_read_sgmt(SAMB_ptr dst, uint16_t nbytes, FILE * file_handle)
{
    /* HACK */ fread(dst, 1, nbytes, file_handle);
    if(ferror(file_handle) != 0) { return ST_FAILURE; }
    return ST_SUCCESS;
}

// WZD s009p06
/*
reads nbytes from the file into the near buffer at ofst; returns ST_SUCCESS, or ST_FAILURE on a DOS error (a short read at the end of the file is not one)
*/
int16_t lbx_read_ofst(byte_ptr ofst, uint16_t nbytes, FILE * lbx_handle)
{
    /* HACK */ fread(ofst, 1, nbytes, lbx_handle);
    /* HACK */ if(ferror(lbx_handle) != 0) { return ST_FAILURE; }
    return ST_SUCCESS;
}

// WZD s009p07
/*
    MSC/BCPP Compiler Generated?  ..."#pragma inline"?
    ~== BCPP _fstrcpy()
*/ 
// void far_strcpy(uint16_t dst_ofst, char * dst_sgmt, uint16_t src_ofst, char * src_sgmt)
/*
Two things to note. IDA typed the parameters dword ptr, and the pointers load in one instruction each. lds/les is what those instructions exist for, and Borland reaches for them: 34 sites across the seg* listings load a parameter that way.
far_strcpy does neither
dst_ofst= word ptr  6
dst_sgmt= word ptr  8
src_ofst= word ptr  0Ah
src_sgmt= word ptr  0Ch
...
mov     ax, [bp+dst_sgmt]
mov     es, ax
mov     si, [bp+src_ofst]
mov     di, [bp+dst_ofst]
mov     ax, [bp+src_sgmt]
mov     ds, ax
Four word ptr slots, four separate loads, segments bounced through AX. Same task, same register targets, same DS save/restore — and completely different codegen from the control. There's no reason for the compiler to decline lds/les if it held far pointers; it uses them 34 times elsewhere.
That's the real evidence, and it's usage-based rather than layout-based, which is why it survives where the frame comparison didn't. (IDA's dword ptr vs word ptr split is downstream of the same usage, so it's corroboration, not a second witness.)
The write-back is suggestive, not conclusive
far_strcpy asm:15-16 and asm:20-21 write only the segment word:
mov     ax, ds
mov     [bp+dst_sgmt], ax
...
IMHO, SimTex's far_strcpy() took known near and far pointers, and it took four parameters, and its calls used FP_SEG() and FP_OFF().
...
NOTE(ClaudeOpus55,202611120751):
far_strcpy is not Borland's either. Three checks:
Different code. Borland's __fstrcpy from CM.LIB (module FSTRCPY) does repne scasb to find the length, then rep movsb, and returns the destination in DX:AX. The WIZARDS routine (WIZARDS.asm:15675) pushes ES and DS, swaps in DS wherever a segment argument is 0, copies with a lodsb/stosb loop, and returns nothing.
Borland's bytes aren't in the EXE. A byte search of /c/STU/DBWD/MoM131/WIZARDS.EXE finds no copy of Borland's __fstrcpy. The WIZARDS routine sits in seg009, right before Farload in seg010, among SimTex's code rather than the Borland RTL.
The callers use SimTex's convention. Call sites (WIZARDS.asm:26572-26577) push offset near_buffer with a segment of 0, meaning "use DS". Borland's _fstrcpy would treat that as the address 0000:near_buffer and write into the interrupt vector table. So this is a hand-written SimTex asm routine taking (dst offset, dst segment, src offset, src segment), and far_strcpy is a label someone assigned. MoO2's symbols have only strcpy_ (DebugExtract.md:4951), which makes sense: MoO2 is 32-bit flat and has no far copy.
*/
// void far_strcpy(dst_sgmt, dst_ofst, src_sgmt, src_ofst)
void far_strcpy(char * dst, char * src)
{
    char character;
    // if(FP_SEG(dst) == 0) dst = MK_FP(_DS, FP_OFF(dst)); expresses exactly the same thing with far-pointer parameters.
    while(1)
    {
        character = *src++;
        *dst++ = character;
        if(character == '\0') { break; }
    }

}
