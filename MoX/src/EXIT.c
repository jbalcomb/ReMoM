/*
    WIZARDS.EXE
        seg005
        seg006
    MoO2:
        Module: exit
*/

#include "../../STU/src/STU_LOG.h"
#include "../../ext/stu_compat.h"

#include "EXIT.h"

#include "DOS.h"  /* LOF() */  /* CLAUDE */
#include "EMS/EMS.h"
#include "Mouse.h"
#include "SOUND.h"
#include "Input.h"  /* Toggle_Pages() */  /* CLAUDE */
#include "Video.h"  /* Get_Draw_Page_Num(), Copy_On_To_Off() */  /* CLAUDE */

#include <stdlib.h>
#include <stdio.h>

#ifdef _WIN32
#define _CRT_NONSTDC_NO_DEPRECATE
#include <conio.h>
#include <io.h>      /* CLAUDE */  /* _isatty */
/* BEGIN:   CLAUDE */
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>  /* GetStdHandle(), GetConsoleMode() */
/* END:     CLAUDE */
#endif



// MoO1 ORION dseg:5DDA                         BEGIN:  seg016 - Initialized Data
// MoO1 ORION dseg:5DDA
// MoO1 ORION dseg:5DDA 00 00                   fh_ERROR_LOG    dw 0                    ; DATA XREF: Open_Error_Log+13^w
// MoO1 ORION dseg:5DDA                                                                 ; Open_Error_Log+22^r ...
// MoO1 ORION dseg:5DDC 00 00                   fh2_ERROR_LOG   dw 0                    ; DATA XREF: Open_Error_Log+1D^w
// MoO1 ORION dseg:5DDC                                                                 ; Close_Error_Log+1C^r ...
// MoO1 ORION dseg:5DDE 45 52 52 4F 52 2E 4C 4F+str_ERROR_LOG      db 'ERROR.LOG',0        ; DATA XREF: Open_Error_Log+E^o
// MoO1 ORION dseg:5DDE 47 00
// MoO1 ORION dseg:5DDE                         END:  seg016 - Initialized Data
/* CLAUDE */ char str_Data__seg005[] = "Data";
/* CLAUDE */ char str_Free__seg005[] = " Free: ";
/* CLAUDE */ char str_bytes_Memory__seg005[] = " bytes   Memory";
/* CLAUDE */ char str_k_Worst__seg005[] = "k   Worst";
/* CLAUDE */ char str_k_EMM__seg005[] = "k   EMM: ";
/* CLAUDE */ char str_blocks__seg005[] = " blocks";
/* CLAUDE */ char str_Error_game_file__seg005[] = "Error- game file ";
/* CLAUDE */ char str_could_not_be_found__seg005[] = " could not be found";
/* CLAUDE */ char str_rb__seg005[] = "rb";
/* CLAUDE */ char str_exit_newlines__seg005[] = "\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n";



// MGC dseg:3CC2
// WZD dseg:71EA
uint16_t MemFreeWorst_KB = 64000;  // (conventional memory is at most 640 KB)

// MGC dseg:3CC4  WZD dseg:71EC  cnst_Quit_Report1 = "Data";              
// MGC dseg:3CC9  WZD dseg:71F1  cnst_Quit_Report2 = " Free: ";           
// MGC dseg:3CD1  WZD dseg:71F9  cnst_Quit_Report3 = " bytes   Memory";   
// MGC dseg:3CE1  WZD dseg:7209  cnst_Quit_Report4 = "k   Worst";         
// MGC dseg:3CEB  WZD dseg:7213  cnst_Quit_Report5 = "k   EMM: ";         
// MGC dseg:3CF5  WZD dseg:721D  cnst_Quit_Report6 = " blocks";           

/* EOG_HACK */  // DONT  // WZD dseg:3CFD
// MGC dseg:3CFD  WZD dseg:7225  "Error- game file "  (Execute_Program() uses it as a call-site literal)
/* EOG_HACK */  // DONT  char cnst_ProgSwap_Error1[] = "Error- game file ";
/* EOG_HACK */  // DONT  // WZD dseg:3D0F
// MGC dseg:3D0F  WZD dseg:7237  " could not be found"
/* EOG_HACK */  // DONT  char cnst_ProgSwap_Error2[] = " could not be found";

/* HACK  stands in for the 80 x 25 text-mode screen at B800:0000 (a character byte, then an attribute byte); Print_Text_Mode() writes here */
#define TEXT_MODE_VIDEO_MEMORY_SIZE  (80 * 25 * 2)
static uint8_t text_mode_video_memory[TEXT_MODE_VIDEO_MEMORY_SIZE];




/*
    WIZARDS.EXE  seg005
*/

// WZD s005p01
/*
    Debug exit (F11_Key(), non-release builds only): exits with a memory report.
    "Data Free: <near heap> bytes   Memory Free: <largest DOS block>k   Worst Free: <smallest seen>k   EMM: <reserved pages> blocks"
    MAGIC.EXE has the same function (MGC s005p01).
*/
void Exit_With_Size(void)
{
    char number_string[20] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    char message[120] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    uint16_t near_heap_free_bytes = 0;
    uint16_t worst_free_kb = 0;
    uint16_t current_free_kb = 0;
    // current_free_kb = dos_memfree_kb();
    // /* HACK */ current_free_kb = 0;  /* asm: call Dos_Free -- INT 21h AH=48h BX=FFFFh, the largest free DOS block in paragraphs >> 6 = KB; there is no DOS memory to ask */
    /* CLAUDE */ current_free_kb = Dos_Free();
    worst_free_kb = MemFreeWorst_KB;
    // near_heap_free_bytes = coreleft();
    /* HACK */ near_heap_free_bytes = 0;  /* asm: call coreleft -- Borland RTL, the free bytes in the near heap; there is no near heap */
    /* BEGIN:   CLAUDE */
    // stu_strcpy(message, "Data");
    // stu_strcat(message, " Free: ");
    // stu_ltoa(near_heap_free_bytes, number_string, 10);
    // stu_strcat(message, number_string);
    // stu_strcat(message, " bytes   Memory");
    // stu_strcat(message, " Free: ");
    // stu_itoa(current_free_kb, number_string, 10);
    // stu_strcat(message, number_string);
    // stu_strcat(message, "k   Worst");
    // stu_strcat(message, " Free: ");
    // stu_itoa(worst_free_kb, number_string, 10);
    // stu_strcat(message, number_string);
    // stu_strcat(message, "k   EMM: ");
    // stu_itoa(EMM_Pages_Reserved, number_string, 10);
    // stu_strcat(message, number_string);
    // stu_strcat(message, " blocks");
    stu_strcpy(message, str_Data__seg005);
    stu_strcat(message, str_Free__seg005);
    stu_ltoa(near_heap_free_bytes, number_string, 10);
    stu_strcat(message, number_string);
    stu_strcat(message, str_bytes_Memory__seg005);
    stu_strcat(message, str_Free__seg005);
    stu_itoa(current_free_kb, number_string, 10);
    stu_strcat(message, number_string);
    stu_strcat(message, str_k_Worst__seg005);
    stu_strcat(message, str_Free__seg005);
    stu_itoa(worst_free_kb, number_string, 10);
    stu_strcat(message, number_string);
    stu_strcat(message, str_k_EMM__seg005);
    stu_itoa(EMM_Pages_Reserved, number_string, 10);
    stu_strcat(message, number_string);
    stu_strcat(message, str_blocks__seg005);
    /* END:     CLAUDE */
    Exit_With_Message(message);
}


// WZD s005p02
/* CLAUDE */  /* not needed: ReMoM has one Exit_With_Message() and nothing swaps it, so a function pointer adds nothing */
// TODO  void (*Exit_With_Message)(char* string);
void Exit_With_Message(char * string)
{
    Stop_Music();
    Reset_System_Mouse();
    Audio_Uninit();
    Release_All_EMM_Handles();
    Close_Error_Log();
    Reset_Video();
    Dos_Exit_With_Message(string);
}



// WZD s005p03
/*
shuts down, then exits to DOS with the value as its message
OGBUG: dead code -- no caller
*/
void Exit_With_Value(int16_t value)
{
    char string[10] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    stu_itoa(value, string, 10);
    Stop_Music();
    Reset_System_Mouse();
    Audio_Uninit();
    Release_All_EMM_Handles();
    Close_Error_Log();
    Reset_Video();
    Dos_Exit_With_Message(string);
}


// WZD s005p04
/* EOG_HACK */  // DONT  void Execute_Program(char * exe_name, char * argv0, char * argv1, char * argv2)
/* EOG_HACK */  // DONT  {
/* EOG_HACK */  // DONT      char exit_message[82];
/* EOG_HACK */  // DONT      int handle_index;
/* EOG_HACK */  // DONT      Stop_Music();
/* EOG_HACK */  // DONT      if(!Get_Draw_Page_Num())
/* EOG_HACK */  // DONT      {
/* EOG_HACK */  // DONT          Copy_On_To_Off();
/* EOG_HACK */  // DONT          Toggle_Pages();
/* EOG_HACK */  // DONT      }
/* EOG_HACK */  // DONT      Reset_System_Mouse();
/* EOG_HACK */  // DONT      Audio_Uninit();
/* EOG_HACK */  // DONT      fcloseall();
/* EOG_HACK */  // DONT      for(handle_index = 5; handle_index < 30; handle_index++)
/* EOG_HACK */  // DONT      {
/* EOG_HACK */  // DONT          /* INT 21h AH=3Eh: Close file handle */
/* EOG_HACK */  // DONT          union REGS regs;
/* EOG_HACK */  // DONT          regs.h.ah = 0x3E;
/* EOG_HACK */  // DONT          regs.x.bx = (unsigned int)handle_index;
/* EOG_HACK */  // DONT          int86(0x21, &regs, &regs);
/* EOG_HACK */  // DONT      }
/* EOG_HACK */  // DONT      Release_Reserved_EMM();
/* EOG_HACK */  // DONT      execl(exe_name, exe_name, argv0, argv1, argv2, (char *)0);
/* EOG_HACK */  // DONT      stu_strcpy(exit_message, cnst_ProgSwap_Error1);
/* EOG_HACK */  // DONT      stu_strcat(exit_message, exe_name);
/* EOG_HACK */  // DONT      stu_strcat(exit_message, cnst_ProgSwap_Error2);
/* EOG_HACK */  // DONT      Exit_With_Message(exit_message);
/* EOG_HACK */  // DONT  }
/*
    Closes everything down and runs the other game EXE (MAGIC.EXE <-> WIZARDS.EXE) in place of this one; ReMoM is one program, so nothing calls this.
    Only comes back if the exec fails, and then quits with "Error- game file <exe_name> could not be found".
*/
void Execute_Program(char * exe_name, char * argv0, char * argv1, char * argv2)
{
    char exit_message[82] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t handle_idx = 0;

    Stop_Music();

    if(Get_Draw_Page_Num() == 0)
    {
        Copy_On_To_Off();
        Toggle_Pages();
    }

    Reset_System_Mouse();

    Audio_Uninit();

    /* HACK */  /* fcloseall(); -- not portable (MSVC has _fcloseall()), and ReMoM's other open files are not the game's to close */

    for(handle_idx = 5; handle_idx < 30; handle_idx++)
    {
        /* DOMSDOS  INT 21h AH=3Eh  Close File Handle  BX = handle_idx */
    }

    Release_Reserved_EMM();

    /* HACK */  /* execl(exe_name, exe_name, argv0, argv1, argv2, NULL); -- there is no other EXE to run; falls through to the failure message, as a failed exec does */

    // stu_strcpy(exit_message, "Error- game file ");
    /* CLAUDE */ stu_strcpy(exit_message, str_Error_game_file__seg005);
    stu_strcat(exit_message, exe_name);
    // stu_strcat(exit_message, " could not be found");
    /* CLAUDE */ stu_strcat(exit_message, str_could_not_be_found__seg005);

    Exit_With_Message(exit_message);
}


// WZD s005p05
/*
    Keeps the smallest free DOS memory seen, in KB, for Exit_With_Size()'s "Worst Free". Called after every allocation and LBX load.
*/
void Update_Worst_Free(void)
{
    uint16_t current_free_kb = 0;
    // /* HACK */ current_free_kb = 0;  /* asm: call Dos_Free -- the largest free DOS block in KB; there is no DOS memory to ask, as in Exit_With_Size() */
    /* CLAUDE */ current_free_kb = Dos_Free();
    if(current_free_kb < MemFreeWorst_KB) { MemFreeWorst_KB = current_free_kb; }
}


// WZD s005p06
/*
shuts down, then shows a text file on the DOS text-mode screen and quits
the file is records of 82 bytes: a 2-byte column, then 80 bytes of text
a text byte below 16 sets the foreground and background colors (the first two bytes) and does not move to the next row, 16 starts again at the top row, 17 is a blank row
OGBUG: dead code -- no caller
*/
void Exit_With_Text_Screen(char * file_name)
{
    char text[100] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    FILE * file_pointer = 0;
    int16_t background_color = 0;
    int16_t foreground_color = 0;
    int16_t column = 0;
    int16_t line_count = 0;
    int32_t file_length = 0;
    int16_t row = 0;
    int16_t itr = 0;

    Stop_Music();
    Reset_System_Mouse();
    Audio_Uninit();
    Release_All_EMM_Handles();
    Close_Error_Log();
    Reset_Video();

    file_length = LOF(file_name);

    line_count = (int16_t)(file_length / 82);

    // file_pointer = stu_fopen_ci(file_name, "rb");
    /* CLAUDE */ file_pointer = stu_fopen_ci(file_name, str_rb__seg005);

    row = 0;

    foreground_color = 15;

    background_color = 0;

    for(itr = 0; itr < line_count; itr++)
    {
        fread(&column, 2, 1, file_pointer);

        fread(text, 80, 1, file_pointer);

        if(text[0] < 16)
        {
            foreground_color = text[0];
            background_color = text[1];
            row--;
        }
        else if(text[0] == 16)
        {
            row = -1;
        }
        else if(text[0] == 17)
        {

        }
        else
        {
            Print_Text_Mode(column, row, foreground_color, background_color, text);
        }

        row++;
    }

    fclose(file_pointer);

    // Dos_Exit_With_Message("\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n");
    /* CLAUDE */ Dos_Exit_With_Message(str_exit_newlines__seg005);

}


// WZD s005p07
/*
writes the string into text-mode video memory at column, row: each character, then its attribute, (background << 4) + foreground
*/
void Print_Text_Mode(int16_t column, int16_t row, int16_t foreground_color, int16_t background_color, char * text)
{
    int16_t attributes = 0;
    int32_t video_offset = 0;
    char character = 0;

    /* HACK */  /* asm: cmp [bp+text_sgmt], 0 / jnz / mov ax, ds / mov [bp+text_sgmt], ax -- a far pointer with segment 0 means the data segment; ReMoM's pointers are flat */

    attributes = ((background_color << 4) + foreground_color);

    /* HACK */ video_offset = (((row * 10) * 16) + (column * 2));  /* asm: es = B800h + (row * 10), di = column * 2 -- text_mode_video_memory[] stands in for the text-mode screen at B800:0000 */

    while(1)
    {
        character = *text++;
        if(character == 0) { break; }
        /* HACK */ if((video_offset >= 0) && (video_offset < TEXT_MODE_VIDEO_MEMORY_SIZE)) { text_mode_video_memory[video_offset] = (uint8_t)character; }  /* asm: stosb */
        video_offset++;
        /* HACK */ if((video_offset >= 0) && (video_offset < TEXT_MODE_VIDEO_MEMORY_SIZE)) { text_mode_video_memory[video_offset] = (uint8_t)attributes; }  /* asm: mov al, bl / stosb */
        video_offset++;
    }

}



/*
    WIZARDS.EXE  seg006
*/

/*
    WIZARDS.EXE  seg006
    MoO1  STARMAP.EXE  seg016
*/

// WZD s006p01
// VGA_SetTextMode()

// WZD s006p02
// DOS_QuitWithMsg()

// WZD s006p01
/*
switches the graphics to text mode 03 and clears
the screen
*/
/*
sets the VGA video mode to text mode 03h
(this is the normal/default text mode)
*/
void Reset_Video(void)
{
// mov     ax, 3
// int     10h                             ; - VIDEO - SET VIDEO MODE
//                                         ; AL = mode
}

// WZD s006p02
/*
exits to DOS with the provided message
same as UU_DOS_PrintString,
  except DOS QUIT WITH EXIT CODE
*/
/*
Hrmm... Asm, BC/BCpp, or MS C code?
This has the customary C function pre & postamble.
Is it meaningful that is does not push and pop SI?
...
didn't see anything is MSC that looks like this was a library function
...
probably should be named something MS-DOS specific
maybe also something specifc to getting the two blank lines following - 
*/
void Dos_Exit_With_Message(char * string)
{
// mov     si, [bp+string]
// FindNull:
// lodsb
// cmp     al, 0
// jnz     short FindNull
// dec     si
// mov     [byte ptr si], 0Dh
// inc     si
// mov     [byte ptr si], 0Ah
// inc     si
// mov     [byte ptr si], 0Dh
// inc     si
// mov     [byte ptr si], 0Ah
// inc     si
// mov     [byte ptr si], '$'
// inc     si
// mov     dx, [bp+string]
// mov     ah, 9
// int     21h                               ; DOS - PRINT STRING
//                                           ; DS:DX -> string terminated by "$"
// mov     ah, 4Ch
// int     21h                               ; DOS - 2+ - QUIT WITH EXIT CODE (EXIT)
//                                           ; AL = exit code
    // char * ptr;
    // ptr = string;
    // while(*ptr++ != '\0') {  }
    // ptr--;
    // *ptr++ = '0x0D';
    // *ptr++ = '0x0A';
    // *ptr++ = '0x0D';
    // *ptr++ = '0x0A';
    // *ptr++ = '$';

    // ~== //MoO2
    // ORION2.LE  dseg02:00172670 25 73 0A 00                                     printf_fmt_string_newline db '%s',0Ah,0
    LOG_INFO(LOG_CAT_EXIT, "%s", string);

#ifdef _WIN32
    // getch();  not without _CRT_INTERNAL_NONSTDC_NAMES
    // _getch();  // 6031 Return value ignored
    // char ch = _getch();
    /* CLAUDE */  /* only pause for a keypress at an interactive console.  Under a
       windowless / redirected-stdin run (DeMoM, CTest, CI) _getch() blocks
       forever waiting for a key that never arrives, turning every fatal
       error into a hang instead of a clean exit-with-message. */
    // if(_isatty(_fileno(stdin)))
    /* CLAUDE */  /* _isatty() is also true for NUL, a character device, and ctest runs tests with NUL as stdin; GetConsoleMode() succeeds only on a real console */
    DWORD console_mode = 0;
    if(GetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), &console_mode) != 0)
    {
        #pragma warning(suppress : 6031)  // 6031 Return value ignored
        _getch();
    }

#endif

    exit(EXIT_FAILURE);
    // Exception thrown at 0x00007FF9012D698B (ntdll.dll) in 010_ReMoM.exe: 
    // 0xC0000005: Access violation reading location 0xFFFFFFFFFFFFFFF8.
    
    // PostQuitMessage();
    // ...crashes SDL2

    // return;
    // exit(EXIT_SUCCESS);

}


// WZD s006p03
/*
appends CR LF CR LF '$' to the string in place, then prints it
Dos_Exit_With_Message() without the exit
OGBUG: writes 4 bytes past the string's terminator, into whatever follows it
OGBUG: dead code -- no caller
*/
void Dos_Print_Message(char * string)
{
    char * ptr = 0;
    ptr = string;
    while(*ptr++ != '\0') {  }
    ptr--;
    *ptr = '\r';
    ptr++;
    *ptr = '\n';
    ptr++;
    *ptr = '\r';
    ptr++;
    *ptr = '\n';
    ptr++;
    *ptr = '$';
    ptr++;
    /* HACK */ fwrite(string, 1, (size_t)((ptr - 1) - string), stdout);  /* asm: mov dx, [bp+string] / mov ah, 9 / int 21h -- write the '$'-terminated string to standard output */
}


// WZD s006p04
/*
returns the largest free block of DOS memory, in KB
*/
uint16_t Dos_Free(void)
{
    uint16_t largest_block_paragraphs = 0;
    /* HACK */ largest_block_paragraphs = 0;  /* asm: mov ah, 48h / mov bx, 0FFFFh / int 21h -- ask DOS for 1 MB, which fails and leaves BX = the largest free block in paragraphs; there is no DOS memory to ask */
    return (largest_block_paragraphs >> 6);
}


// WZD s006p05
/*
MoO1
    ORION   seg006
    STARMAP seg016
MoM
    MAGIC   seg006
    WIZARDS seg006

XREF:
    Init_Drivers()
    Init_Drivers_No_Video()
*/
void Open_Error_Log(void)
{

/*
MoM

push    es
push    ds
push    si
push    di
pop     di
pop     si
pop     ds
pop     es
retf
*/

/*
MoO1

push    es
push    ds
push    si
push    di
pop     di
pop     si
pop     ds
pop     es
retf
; ---------------------------------------------------------------------------
mov     ah, 3Ch
mov     cx, 0
mov     dx, offset aError_log ; "ERROR.LOG"
int     21h             ; DOS - 2+ - CREATE A FILE WITH HANDLE (CREAT)  ; CX = attributes for file  ; DS:DX -> ASCIZ filename (may include drive and path)
mov     fh_ERROR_LOG, ax
mov     ah, 45h
mov     bx, 2
int     21h             ; DOS - 2+ - CREATE DUPLICATE HANDLE (DUP)  ; BX = file handle to duplicate
mov     fh2_ERROR_LOG, ax
mov     ah, 46h
mov     bx, fh_ERROR_LOG
mov     cx, 2
int     21h             ; DOS - 2+ - FORCE DUPLICATE HANDLE (FORCDUP,DUP2)  ; BX = existing file handle, CX = new file handle
pop     di
pop     si
pop     ds
pop     es
retf
*/
}


// WZD s006p06
/*
XRE:
    Exit_With_Message()
    UU_Exit_With_Value()
    UU_VGA_B800Dump()

*/

// WZD s006p06
// MoO1 ORION seg006 STARMAP seg016
void Close_Error_Log(void)
{
    
/*
MoM

push    es
push    ds
push    si
push    di
pop     di
pop     si
pop     ds
pop     es
retf

*/

/*
MoO1

push    es
push    ds
push    si
push    di
pop     di
pop     si
pop     ds
pop     es
retf
; ---------------------------------------------------------------------------
mov     bx, fh_ERROR_LOG
cmp     bx, 0
jz      short loc_171ED
mov     ah, 3Eh
mov     bx, fh_ERROR_LOG
int     21h             ; DOS - 2+ - CLOSE A FILE WITH HANDLE  ; BX = file handle
mov     ah, 46h
mov     bx, fh2_ERROR_LOG
mov     cx, 2
int     21h             ; DOS - 2+ - FORCE DUPLICATE HANDLE (FORCDUP,DUP2)  ; BX = existing file handle, CX = new file handle
mov     ah, 3Eh
mov     bx, fh2_ERROR_LOG
int     21h             ; DOS - 2+ - CLOSE A FILE WITH HANDLE  ; BX = file handle
loc_171ED:
pop     di
pop     si
pop     ds
pop     es
retf
*/
}
// seg006:007A Open_Error_Log proc far             ; CODE XREF: init_fonts_sound_mouse_etc+7vP
// seg006:007A                                         ; seg014:00AFvP
// seg006:007A                 push    es
// seg006:007B                 push    ds
// seg006:007C                 push    si
// seg006:007D                 push    di
// seg006:007E                 pop     di
// seg006:007F                 pop     si
// seg006:0080                 pop     ds
// seg006:0081                 pop     es
// seg006:0082                 retf
// seg006:0083 ; ---------------------------------------------------------------------------
// seg006:0083                 mov     ah, 3Ch
// seg006:0085                 mov     cx, 0
// seg006:0088                 mov     dx, offset str_ERROR_LOG ; "ERROR.LOG"
// seg006:008B                 int     21h             ; DOS - 2+ - CREATE A FILE WITH HANDLE (CREAT)
// seg006:008B                                         ; CX = attributes for file
// seg006:008B                                         ; DS:DX -> ASCIZ filename (may include drive and path)
// seg006:008D                 mov     fh_ERROR_LOG, ax
// seg006:0090                 mov     ah, 45h
// seg006:0092                 mov     bx, 2
// seg006:0095                 int     21h             ; DOS - 2+ - CREATE DUPLICATE HANDLE (DUP)
// seg006:0095                                         ; BX = file handle to duplicate
// seg006:0097                 mov     fh2_ERROR_LOG, ax
// seg006:009A                 mov     ah, 46h
// seg006:009C                 mov     bx, fh_ERROR_LOG
// seg006:00A0                 mov     cx, 2
// seg006:00A3                 int     21h             ; DOS - 2+ - FORCE DUPLICATE HANDLE (FORCDUP,DUP2)
// seg006:00A3                                         ; BX = existing file handle, CX = new file handle
// seg006:00A5                 pop     di
// seg006:00A6                 pop     si
// seg006:00A7                 pop     ds
// seg006:00A8                 pop     es
// seg006:00A9                 retf
// seg006:00A9 Open_Error_Log endp
// seg006:00A9
// seg006:00AA
// seg006:00AA ; =============== S U B R O U T I N E =======================================
// seg006:00AA
// seg006:00AA
// seg006:00AA Close_Error_Log proc far            ; CODE XREF: Exit_With_Message+17^P
// seg006:00AA                 push    es
// seg006:00AB                 push    ds
// seg006:00AC                 push    si
// seg006:00AD                 push    di
// seg006:00AE                 pop     di
// seg006:00AF                 pop     si
// seg006:00B0                 pop     ds
// seg006:00B1                 pop     es
// seg006:00B2                 retf
// seg006:00B3 ; ---------------------------------------------------------------------------
// seg006:00B3                 mov     bx, fh_ERROR_LOG
// seg006:00B7                 cmp     bx, 0
// seg006:00BA                 jz      short loc_4687
// seg006:00BC                 mov     ah, 3Eh
// seg006:00BE                 mov     bx, fh_ERROR_LOG
// seg006:00C2                 int     21h             ; DOS - 2+ - CLOSE A FILE WITH HANDLE
// seg006:00C2                                         ; BX = file handle
// seg006:00C4                 mov     ah, 46h
// seg006:00C6                 mov     bx, fh2_ERROR_LOG
// seg006:00CA                 mov     cx, 2
// seg006:00CD                 int     21h             ; DOS - 2+ - FORCE DUPLICATE HANDLE (FORCDUP,DUP2)
// seg006:00CD                                         ; BX = existing file handle, CX = new file handle
// seg006:00CF                 mov     ah, 3Eh
// seg006:00D1                 mov     bx, fh2_ERROR_LOG
// seg006:00D5                 int     21h             ; DOS - 2+ - CLOSE A FILE WITH HANDLE
// seg006:00D5                                         ; BX = file handle
// seg006:00D7
// seg006:00D7 loc_4687:                               ; CODE XREF: Close_Error_Log+10^j
// seg006:00D7                 pop     di
// seg006:00D8                 pop     si
// seg006:00D9                 pop     ds
// seg006:00DA                 pop     es
// seg006:00DB                 retf
// seg006:00DB Close_Error_Log endp
// seg006:00DB
// seg006:00DB seg006          ends
