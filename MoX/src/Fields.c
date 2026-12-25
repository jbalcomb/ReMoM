
#ifdef STU_DEBUG
#include "../../STU/src/STU_DBG.h"
#endif

#include "../../ext/stu_compat.h"

#include "MOX_BASE.h"
#include "MOX_DEF.h"
#include "MOX_TYPE.h"
#include "Fonts.h"
#include "Graphics.h"
#include "Input.h"
#include "Mouse.h"
#include "Timer.h"
#include "random.h"  /* g_random_call_count for CALL_TRACE */

#include "../../STU/src/STU_LOG.h"  /* CALL_TRACE */
#include "../../STU/src/STU_CLOG.h"  /* input-field catalog: Add_* call-site origins */
#include "Video.h"
#include "Util.h"
#include "FLIC_Draw.h"

#include "../../MoX/src/MOM_DEF.h"
#include "../../platform/include/Platform.h"  /* CLAUDE: Hw_Textinput_Stop() */

#include <assert.h>
#include <stdlib.h>     /* malloc() */
#include <string.h>     /* stu_strcat(), stu_strcpy() */

#define FIELDS_C_IMPL  /* suppress Add_*Field macro wrappers inside Fields.c itself */
#include "Fields.h"



/*
    WIZARDS.EXE
    Data Segment (DSEG)
    Initialized Data
    Uninitialized Data
    seg035
    seg036
    Begin: dseg:E872
    End:   dseg:E8B0
    Last:  dseg:E8AC

    WZD dseg:E872                           BEGIN: Fields - Uninitialized Data
    WZD dseg:E8AC                           END: Fields - Uninitialized Data
    WZD dseg:78B8                           BEGIN: Fields - Initialized Data
    WZD dseg:82A6                           END: Fields - Initialized Data
*/

/*
dseg:E872                                                 ? BEGIN: fields, intput, ... ?
dseg:E872
dseg:E872                                                 ¿ BEGIN: Help - Uninitialized Data ?
dseg:E872 00 00                                           help_struct_pointer dw 0                ; DATA XREF: Set_Help_List+6^w ...
dseg:E872                                                 ¿ END: Help - Uninitialized Data ?
dseg:E874 00 00                                           GUI_Processed_Btns dw 0                 ; DATA XREF: Interpret_Mouse_Input+9E9^w ...
dseg:E874                                                                                         ; can possibly be repurposed
dseg:E876 00 00                                           GUI_Processed_LastY dw 0                ; DATA XREF: Interpret_Mouse_Input+9E3^w ...
dseg:E876                                                                                         ; can possibly be repurposed
dseg:E878 00 00                                           GUI_Processed_LastX dw 0                ; DATA XREF: Interpret_Mouse_Input+9DD^w ...
dseg:E878                                                                                         ; can possibly be repurposed
dseg:E87A 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00+GUI_EditString db 30 dup(0)             ; DATA XREF: Interpret_Mouse_Input+2E0^o ...
dseg:E898 00 00                                           input_delay dw 0                        ; DATA XREF: Init_Mouse_Keyboard+B1^w ...
dseg:E89A 00 00                                           emulated_pointer_Y dw 0                        ; DATA XREF: RP_GUI_KeyInputOnly+E^r ...
dseg:E89C 00 00                                           emulated_pointer_X dw 0                        ; DATA XREF: RP_GUI_KeyInputOnly+8^r ...
dseg:E89E 00 00                                           pointer_offset dw 0                      ; DATA XREF: Interpret_Mouse_Input+33^w ...
dseg:E8A0 00 00                                           temp_field_count dw 0               ; DATA XREF: G_GUI_PressAnyKey+13^w ...
dseg:E8A2 00 00                                           fields_count dw 0                       ; DATA XREF: Interpret_Mouse_Input:loc_26C37^r ...
dseg:E8A4 00 00 00 00                                     GUI_Prev_Redraw_Fn dd 0                 ; DATA XREF: GUI_SaveRedrawFn+D^w ...
dseg:E8A8 00 00 00 00                                     GUI_Redraw_Function dd 0                ; DATA XREF: Set_Redraw_Function+F^w ...
dseg:E8AC 00 00 00 00                                     p_fields dd 0                           ; DATA XREF: Interpret_Mouse_Input+11D^r ...
dseg:E8AC                                                                                         ; 165h LBX_Alloc_Space paragraphs (can hold 150)
dseg:E8AC                                                 ? END: fields, input, ... ?
*/
/*
dseg:78B8                                                 BEGIN: Fields, Input, Mouse, Keyboard - Initialized Data
dseg:78B8
dseg:78B8
dseg:78B8                                                 BEGIN: Mouse - Initialized Data
dseg:78B8
dseg:78B8 00 00                                           current_pointer_image_number dw 0       ; DATA XREF: Set_Mouse_List:loc_2583A^w ...
dseg:78BA 00 00                                           previous_pointer_image_number dw 0      ; DATA XREF: Check_Mouse_Shape+F^w ...
dseg:78BC 00 00                                           mouse_enabled dw 0                      ; DATA XREF: Init_Mouse_Driver+78^w ...
dseg:78BE 00 00                                           mouse_driver_installed dw 0             ; DATA XREF: Mouse_Button+7^r ...
dseg:78C0 00 00                                           MOUSE_Usable dw 0                       ; DATA XREF: RP_MOUSE_SetUsable+6^w ...
dseg:78C2 9E 00                                           mouse_x dw 158                          ; DATA XREF: Init_Mouse_Driver+40^w ...
dseg:78C4 64 00                                           mouse_y dw 100                          ; DATA XREF: Init_Mouse_Driver+44^w ...
dseg:78C6 01 00                                           current_mouse_list_count dw 1           ; DATA XREF: Set_Mouse_List+C^w ...
dseg:78C8 00 00                                           current_pointer_offset dw 0             ; DATA XREF: Set_Mouse_List+39^w ...
dseg:78CA 00 00                                           mouse_buffer_flag dw 0                    ; DATA XREF: Init_Mouse_Driver+7E^w ...
dseg:78CC 00 00                                           mouse_buffer_x dw 0                       ; DATA XREF: Mouse_Buffer_X+6^r ...
dseg:78CE 00 00                                           mouse_buffer_y dw 0                       ; DATA XREF: Mouse_Buffer_Y+6^r ...
dseg:78D0 00 00                                           mouse_buffer_button dw 0                    ; DATA XREF: Mouse_Buffer_Button+6^r ...
dseg:78D2 00 00                                           mouse_buffer_flag2 dw 0                    ; DATA XREF: Init_Mouse_Driver+84^w ...
dseg:78D4 00 00                                           MOUSE_INT_Process dw 0                  ; DATA XREF: Init_Mouse_Driver+32^w ...
dseg:78D6 00 00                                           mouse_save_flag dw 0                    ; DATA XREF: Save_Mouse_On_Page+16^r ...
dseg:78D8 9E 00                                           MOUSE_InitX dw 158                      ; DATA XREF: Init_Mouse_Driver+3C^r ...
dseg:78DA 64 00                                           MOUSE_InitY dw 100                      ; DATA XREF: Init_Mouse_Driver+38^r ...
dseg:78DC 00 00                                           mouse_state dw 0                        ; DATA XREF: Save_Mouse_State+B^w ...
dseg:78DE 00 00                                           current_mouse_list_0 dw 0               ; DATA XREF: Set_Mouse_List+15^w ...
dseg:78E0 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00+mouse_background_buffer dw 600 dup(    0)
dseg:78E0 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00+                                        ; DATA XREF: Save_Mouse_On_Page+60^w ...
dseg:7D90 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00+mouse_off_page_buffer dw 600 dup(    0) ; DATA XREF: Save_Mouse_Off_Page+6B^w ...
dseg:8240                                                 ? BEGIN: Mouse Buffer - Initialized Data ?
dseg:8240 00 00                                           UU_GUI_ClickBufferX dw 0                ; DATA XREF: UU_GUI_ClearClickBuffer+17^w ...
dseg:8240                                                                                         ; can be reused
dseg:8242 00 00                                           UU_GUI_ClickBuffNext dw 0               ; DATA XREF: UU_GUI_ClearClickBuffer+1A^w ...
dseg:8242                                                                                         ; can be reused
dseg:8244 00 00                                           UU_GUI_ClickBuffVar1 dw 0               ; DATA XREF: UU_GUI_SetClickBuffVar1^w ...
dseg:8244                                                                                         ; can be reused
dseg:8246 00 00                                           UU_GUI_ClickBuffer@ dw 0                ; DATA XREF: UU_GUI_ClearClickBuffer^r ...
dseg:8246                                                                                         ; can be reused
dseg:8248 00 00                                           UU_GUI_ClickBufCount dw 0               ; DATA XREF: UU_GUI_ClearClickBuffer+B^r ...
dseg:8248                                                                                         ; can be reused
dseg:824A 00 00                                           GUI_RedrawFn_Present dw 0               ; DATA XREF: Set_Redraw_Function+13^w ...
dseg:824C 00 00                                           KD_prev_field_idx dw 0                  ; DATA XREF: Interpret_Keyboard_Input+13^r ...
dseg:824E 00 00                                           mouse_installed dw 0                    ; DATA XREF: UU_GUI_MouseEMUMoveTo+B^r ...
dseg:8250 FF FF                                           down_mouse_button dw 0FFFFh             ; DATA XREF: Interpret_Mouse_Input+D^w ...
dseg:8252 01 00                                           down_x dw 1                             ; DATA XREF: Set_Button_Down_Offsets+6^w ...
dseg:8252                                                                                         ; offset added to 'down' button field text
dseg:8254 FF FF                                           down_y dw -1                            ; DATA XREF: Set_Button_Down_Offsets+C^w ...
dseg:8254                                                 ? END: Mouse - Initialized Data ?       ; offset added to 'down' button field text
dseg:8256 FF FF                                           GUI_EmptyTitleHelp dw 0FFFFh            ; DATA XREF: UU_GUI_ScrollableTxtDlg+1BE^r ...
dseg:8258 00 00                                           GUI_DialogDirections dw 0               ; DATA XREF: Interpret_Mouse_Input:loc_26BD8^r ...
dseg:825A 02 00                                           GUI_Redraw_Timer dw 2                   ; DATA XREF: Display_Input_Field+3D7^r ...
dseg:825C                                                 ; #314 mouse_list_none_init
dseg:825C 00 00 00 00 00 00 3F 01 C7 00 00 00             mouse_list_none_init s_MOUSE_LIST <0, 0, 0, 319, 199, 0>
dseg:825C                                                                                         ; DATA XREF: Init_Mouse_Keyboard:loc_2D1C5^o
dseg:8268 00 00                                           GUI_MouseFocusCtrl dw 0                 ; DATA XREF: Interpret_Mouse_Input+18^w ...
dseg:826A 01 00                                           GUI_MouseHighlight dw 1                 ; DATA XREF: UU_GUI_ScrollableTxtDlg:loc_2C67F^r ...
dseg:826C 00 00                                           GUI_NoDialogWrap dw 0                   ; DATA XREF: UU_GUI_ScrollableTxtDlg+11^w ...
dseg:826E 00 00                                           GUI_NoTxtSelectColor dw 0               ; DATA XREF: UU_GUI_NoSelectColor+F^w ...
dseg:8270 00 00                                           GUI_OnLastDialogLine dw 0               ; DATA XREF: UU_GUI_ScrollableTxtDlg+17^w ...
dseg:8272 00 00                                           _global_esc dw 0                        ; DATA XREF: Interpret_Mouse_Input+C3^r ...
dseg:8274 00 00                                           GUI_ClickActivate dw 0                  ; DATA XREF: Interpret_Mouse_Input+2FC^r ...
dseg:8276 4E 4F 54 20 49 4E 20 55 53 45 00                aNotInUse db 'NOT IN USE',0
dseg:8281 00                                              db    0
dseg:8282 00 00                                           GUI_Edit_Position dw 0                  ; DATA XREF: Input_String:loc_29A23^w ...
dseg:8284 00 00                                           GUI_EditAnimStage dw 0                  ; DATA XREF: Interpret_Mouse_Input+35A^w ...
dseg:8286 00 00                                           GUI_EditCursorOn dw 0                   ; DATA XREF: Interpret_Mouse_Input+360^w ...
dseg:8288 00 00                                           input_field_active dw 0                 ; DATA XREF: Interpret_Mouse_Input:loc_26941^r ...
dseg:828A 00 00                                           field_box_mode dw 0               ; DATA XREF: Interpret_Mouse_Input+DC^r ...
dseg:828C 00 00                                           help_box_mode dw 0                  ; DATA XREF: Interpret_Mouse_Input+100^r ...
dseg:828E FF FF                                           active_input_field_number dw 0FFFFh     ; DATA XREF: Interpret_Mouse_Input+2DC^r ...
dseg:8290 00 00                                           GUI_EditTimeOutType dw 0                ; DATA XREF: UU_GUI_SetTimeOutP+14^w ...
dseg:8292 00 00                                           UU_GUI_UUClickBufVar dw 0               ; DATA XREF: UU_GUI_SetClickBuffer+27^w
dseg:8294 00 00                                           UU_GUI_ClickBuffer dw 0                 ; DATA XREF: UU_GUI_SetTimeOutP+3^r ...
dseg:8296                                                 ¿ BEGIN: Help - Initialized Data ?
dseg:8296 00 00                                           help_list_active dw 0                   ; DATA XREF: Interpret_Mouse_Input+752^r ...
dseg:8298 00 00                                           help_list_count dw 0                    ; DATA XREF: Set_Help_List+12^w ...
dseg:8298                                                 ¿ END: Help - Initialized Data ?
dseg:829A                                                 ? BEGIN: Mouse Buffer ?
dseg:829A 00 00                                           multi_hotkey_active_field dw 0                ; DATA XREF: Interpret_Keyboard_Input:loc_27F9B^r ...
dseg:829C 72 62                                           UU_cnst_RB7 db 'rb'                     ; DATA XREF: UU_GUI_LoadClickFile+E^o
dseg:829E 00                                              str_empty_string__seg036 db 0                 ; DATA XREF: Get_Input_String+3B^o ...
dseg:829F 77 62 00                                        UU_cnst_WB8 db 'wb',0                   ; DATA XREF: UU_GUI_SaveClickFile+B^o
dseg:829F                                                 ? END: Mouse Buffer ?
dseg:82A2 05 00                                           UU_GUI_Up_Hotkey db 5, 0                ; DATA XREF: UU_GUI_ScrollableTxtDlg+21D^o ...
dseg:82A4 06 00                                           UU_GUI_Down_Hotkey db 6, 0              ; DATA XREF: UU_GUI_ScrollableTxtDlg+240^o ...
dseg:82A6 5F 00                                           GUI_EditCursor db '_',0                 ; DATA XREF: Draw_Visible_Fields+117D^o
dseg:82A6
dseg:82A6                                                 END: seg036 - Uninitialized Data (Fields, Input, Mouse, Keyboard)
*/

// WZD dseg:8282
int16_t GUI_Edit_Position = 0;
// WZD dseg:8284 00 00                                           GUI_EditAnimStage dw 0                  ; DATA XREF: Interpret_Mouse_Input+35A^w ...
// WZD dseg:8286 00 00                                           GUI_EditCursorOn dw 0                   ; DATA XREF: Interpret_Mouse_Input+360^w ...

// WZD dseg:8290
int16_t GUI_EditTimeOutType = 0;

// WZD dseg:829E
char str_empty_string__seg036[] = "";



/*
    WZD dseg:78B8                           BEGIN: Fields - Initialized Data
*/

// WZD dseg:78B8 current_pointer_image_number dw 0       
// WZD dseg:78BA previous_pointer_image_number dw 0      
// WZD dseg:78BC mouse_enabled dw 0                      
// WZD dseg:78BE mouse_driver_installed dw 0             
// WZD dseg:78C0 MOUSE_Usable dw 0                       
// WZD dseg:78C2 mouse_x dw 158                          
// WZD dseg:78C4 mouse_y dw 100                          
// WZD dseg:78C6 current_mouse_list_count dw 1           
// WZD dseg:78C8 current_pointer_offset dw 0             
// WZD dseg:78CA mouse_buffer_flag dw 0                    
// WZD dseg:78CC mouse_buffer_x dw 0                       
// WZD dseg:78CE mouse_buffer_y dw 0                       
// WZD dseg:78D0 mouse_buffer_button dw 0                    
// WZD dseg:78D2 mouse_buffer_flag2 dw 0                    
// WZD dseg:78D4 MOUSE_INT_Process dw 0                  
// WZD dseg:78D6 mouse_save_flag dw 0                    
// WZD dseg:78D8 MOUSE_InitX dw 158                      
// WZD dseg:78DA MOUSE_InitY dw 100                      
// WZD dseg:78DC mouse_state dw 0                        
// WZD dseg:78DE current_mouse_list_0 dw 0               
// WZD dseg:78E0 mouse_background_buffer dw 600 dup(0)
// WZD dseg:7D90 mouse_off_page_buffer dw 600 dup(0) 
// WZD dseg:8240
/* byte offset of the next x to record (s35p45, s35p47) */
int16_t click_record_offset = 0;
// WZD dseg:8242
/* byte offset of the next x to play back (s35p48) */
int16_t click_playback_offset = 0;
// WZD dseg:8244
int16_t click_buffer_active = ST_FALSE;
// WZD dseg:8246
SAMB_ptr click_buffer_seg = 0;
// WZD dseg:8248
/* how many clicks the buffer holds */
int16_t click_buffer_count = 0;

// WZD dseg:824A
uint16_t auto_active_flag = ST_FALSE;

// WZD dseg:824C KD_prev_field_idx dw 0                  

// WZD dseg:824E
int16_t mouse_installed = ST_FALSE;                     

// WZD dseg:8250
int16_t down_mouse_button = ST_UNDEFINED;

// WZD dseg:8252
int16_t down_x = 1;

// WZD dseg:8254
int16_t down_y = -1;

// WZD dseg:8256
int16_t default_help_entry = ST_UNDEFINED;


// WZD dseg:8258
/*

*/
int16_t list_field_on = 0;

// WZD dseg:825A
uint16_t auto_function_delay = 2;


// WZD dseg:825C
// ¿ int16_t mouse_list_init_count = 1; ?
// WZD dseg:825C
// DEDUCE: only XREF in Init_Mouse_Keyboard() ?
struct s_mouse_list mouse_list_init[1] = {
    {0, 0, 0, 0, 319, 199}
};

// WZD dseg:8268
int16_t auto_input_variable = 0;

// WZD dseg:826A
int16_t list_field_scan_flag = ST_TRUE;

// WZD dseg:826C GUI_NoDialogWrap dw 0                   

// WZD dseg:826E
/*
used as color2 for call to Set_Font_Style()
*/
// WZD dseg:826C
int16_t GUI_NoDialogWrap = 0;
int16_t GUI_NoTxtSelectColor = 0;
// WZD dseg:8270
int16_t GUI_OnLastDialogLine = 0;
// WZD dseg:82A2
char str_hotkey_up__seg036[] = "\x05";  /* UU_GUI_Up_Hotkey */
// WZD dseg:82A4
char str_hotkey_down__seg036[] = "\x06";  /* UU_GUI_Down_Hotkey */

// WZD dseg:8270 GUI_OnLastDialogLine dw 0               

// WZD dseg:8272
int16_t _global_esc = ST_FALSE;  // ERROR: mistook for mouse_cancel_disabled, for many moons
int16_t mouse_cancel_disabled = ST_FALSE;

// WZD dseg:8274
int16_t mouse_auto_exit = ST_FALSE;

// WZD dseg:8276
/*
    NIU in MGC, WZD, and MoO2
*/
char default_string[12] = "NOT IN USE";

// WZD dseg:8281 db    0  // align 2

// WZD dseg:8282 GUI_Edit_Position dw 0                  

// WZD dseg:8284
int16_t GUI_EditAnimStage;
// WZD dseg:8286
int16_t GUI_EditCursorOn;

// WZD dseg:8288
int16_t input_field_active = ST_FALSE;

// WZD dseg:828A
// DBG_ControlHighlight
int16_t field_box_mode = ST_FALSE;
// WZD dseg:828C
// DBG_HelpHighlight
int16_t help_box_mode = ST_FALSE;

// WZD dseg:828E
/*
    field_idx of ft_ContinuousStringInput
*/
int16_t active_input_field_number = ST_UNDEFINED;

// WZD dseg:8290 GUI_EditTimeOutType dw 0                

// WZD dseg:8292
/* OGBUG: dead store -- Allocate_Click_Buffer() writes its second argument here; nothing reads it */
int16_t click_buffer_setting = 0;

// WZD dseg:8294
/* set once Allocate_Click_Buffer() has run; the record / play / file functions do nothing until then */
int16_t click_buffer_allocated = ST_FALSE;

// WZD dseg:8296
// HELP  int16_t help_list_active = ST_FALSE;

// WZD dseg:8298
// HELP  int16_t help_list_count = 0;

// WZD dseg:829A multi_hotkey_active_field dw 0                
// WZD dseg:829C UU_cnst_RB7 db 'rb'                     
// WZD dseg:829E cnst_ZeroString_12 db 0                 
// WZD dseg:829F UU_cnst_WB8 db 'wb',0                   
// WZD dseg:82A2 UU_GUI_Up_Hotkey db 5, 0                
// WZD dseg:82A4 UU_GUI_Down_Hotkey db 6, 0              

// WZD dseg:82A6
char GUI_EditCursor[] = "_";

/*
    WZD dseg:82A6                           END: Fields - Initialized Data
*/


/*
    WZD dseg:E872                           BEGIN: seg036 (Fields) - Uninitialized Data
*/

// WZD dseg:E872
// HELP  help_struct_pointer

// WZD dseg:E874
int16_t last_button_number;
// WZD dseg:E876
int16_t last_button_y;
// WZD dseg:E878
int16_t last_button_x;

// WZD dseg:E87A
char continuous_string[30];

// WZD dseg:E898
int16_t input_delay;

// WZD dseg:E89A
int16_t emulated_pointer_y;
// WZD dseg:E89C
int16_t emulated_pointer_x;

// WZD dseg:E89E
int16_t pointer_offset;

// WZD dseg:E8A0
int16_t temp_field_count;

// WZD dseg:E8A2
int16_t fields_count;

// WZD dseg:E8A4 
void (*function2)(void);

// WZD dseg:E8A8
void (*function)(void);

// WZD dseg:E8AC
/*
Init_Mouse_Keyboard()
    p_fields = (struct s_Field *)Allocate_Space(357);  // 357 PR, 5712 B  (¿ 150 * 38 = 5700 ¿ + 12 ?)
*/
struct s_Field * p_fields;  // "p_fields dd 0" ? Far Pointer?

/*
    WZD dseg:E8AC                           END: seg036 (Fields) - Uninitialized Data
*/




/*
    BEGIN:  Forward Declarations
*/
/*
    WIZARDS.EXE  seg036
*/
// WZD s036p01
// INPUT  int16_t Interpret_Mouse_Input(void);
// WZD s036p08
void Enable_Cancel(void);
// WZD s036p09
void Disable_Cancel(void);
// WZD s036p10
// Disable_Mouse_Wait()
// WZD s036p11
// Enable_Mouse_Wait()
// WZD s036p12
// HELP  void Set_Help_List(struct s_Help_Entry * help_pointer, int16_t count);
// WZD s036p13
// HELP  void Deactivate_Help_List(void);
// WZD s036p14
// HELP  void Check_Help_List(void);
// WZD o159p01
// HELP Draw_Help_Entry_()
// WZD s036p20
int16_t Auto_Input(void);
// WZD s036p22
// KD int16_t Interpret_Keyboard_Input(char  * character);
// WZD s036p25
// INPUT  int16_t Scan_Input(void);
// WZD s036p26
// INPUT  int16_t Scan_Field(void);
// WZD s036p27
// INPUT  UU_GUI_KeyWaitLoop()
// WZD s036p28
// INPUT  G_GUI_ClearInput()
// WZD s036p29
// INPUT  G_GUI_PressAnyKey()
// WZD s036p30
// WZD s036p31
// WZD s036p32
// WZD s036p33
// WZD s036p34
int16_t Add_Input_Field(int16_t xmin, int16_t ymin, int16_t width, char * string, int16_t max_characters, int16_t fill_color, int16_t justification, int16_t cursor_type, uint8_t color_array[], char * select_char, int16_t help);
#if STU_CLOG
static void Clog_Field_Added(int16_t idx, const char * origin);
#endif
// WZD s036p35
int16_t Add_Continuous_String_Input_Field(int16_t xmin, int16_t ymin, int16_t width, char * string, int16_t max_characters, int16_t fill_color, SAMB_ptr marker_picture, int16_t help, int16_t shadow);
// WZD s036p36
void Shrink_Field_Bottom(int16_t field_idx);
// WZD s036p37
static int16_t Add_String_List_Field(int16_t x1, int16_t y1, int16_t width, char * string, int16_t active_flag, int16_t * variable, int16_t set_value, int16_t fill_type, int16_t fill_param1, int16_t fill_param2, int16_t fill_param3, int16_t fill_param4, char * hotkey, int16_t help_entry);
// WZD s036p38
int16_t Add_Multi_Hot_Key_Field(char * string);
// WZD s036p39
int16_t Add_Picture_Field(int16_t xmin, int16_t ymin, SAMB_ptr pict_seg, char * hotkey, int16_t help);
// WZD s036p40
int16_t Add_Clipped_Picture_Field(int16_t xmin, int16_t ymin, SAMB_ptr pict_seg, char * hotkey, int16_t help);
// WZD s036p41
void Set_Button_Down_Offsets(int16_t x_offset, int16_t y_offset);
// WZD s036p42
void Add_Button_Info(int16_t xmin, int16_t ymin, char * string, SAMB_ptr pict_seg, char * hotkey, int16_t help);
// WZD s036p43
int16_t Add_Button_Field(int16_t xmin, int16_t ymin, char * string, SAMB_ptr pict_seg, char * hotkey, int16_t help);
// WZD s036p44
int16_t Add_Radio_Button_Field(int16_t xmin, int16_t ymin, char * string, SAMB_ptr pict_seg, int16_t * state, char * hotkey, int16_t help);
// WZD s036p45
int16_t Add_Locked_Button_Field(int16_t xmin, int16_t ymin, char * string, SAMB_ptr pict_seg, int16_t * state, char * hotkey, int16_t help);
// WZD s036p46
int16_t Add_Multi_Button_Field(int16_t xmin, int16_t ymin, char * string, SAMB_ptr pict_seg, int16_t * state, int16_t state_count, char * hotkey, int16_t help);
// WZD s036p47
int16_t Add_Hidden_Field(int16_t xmin, int16_t ymin, int16_t xmax, int16_t ymax, char * hotkey, int16_t help);
// WZD s036p48
int16_t Add_Clipped_Hidden_Field(int16_t xmin, int16_t ymin, int16_t xmax, int16_t ymax, char * hotkey, int16_t help);
// WZD s036p49
int16_t Add_Hot_Key(char * select_char);
// WZD s036p50
int16_t Add_Hidden_Value_Field(int16_t parent_field_idx, int16_t * variable, int16_t link_number, int16_t x1, int16_t y1, int16_t x2, int16_t y2, char * hotkey, int16_t help);
// WZD s036p51
int16_t Add_Grid_Field(int16_t xmin, int16_t ymin, int16_t box_width, int16_t box_height, int16_t horizontal_count, int16_t vertical_count, int64_t *xpos, int64_t *ypos, int16_t help);
// WZD s036p52
int16_t Add_Scroll_Field(int16_t xmin, int16_t ymin, int16_t min_value, int16_t max_value, int16_t min_valid, int16_t max_valid, int16_t width, int16_t height, int16_t * variable, char * hotkey, int16_t help);
// WZD s036p53
int16_t Add_Far_Scroll_Field(int16_t xmin, int16_t ymin, int16_t min_value, int16_t max_value, int16_t min_valid, int16_t max_valid, int16_t width, int16_t height, int16_t * variable, char * hotkey, int16_t help);
// WZD s036p54
int16_t Find_Bar_Position(int16_t field_num);
// WZD s036p55
void Increment_Scroll_Bar(int16_t field_num);
// WZD s036p56
void Decrement_Scroll_Bar(int16_t field_num);
// WZD s036p57
void Clear_Fields(void);
// WZD s036p58
void Set_List_Highlight_Color(int16_t color_set);
// WZD s036p59
int16_t Get_Scrolling_List_Field(int16_t x1, int16_t y1, int16_t width, char * title_string, char * list_strings, int16_t string_size, int16_t * variable, int16_t * selectable, int16_t page_lines, int16_t up_x, int16_t up_y, SAMB_ptr up_pict, int16_t down_x, int16_t down_y, SAMB_ptr down_pict, int16_t select_fill_type, int16_t sfill1, int16_t sfill2, int16_t sfill3, int16_t sfill4, int16_t help);
// WZD s036p60
int16_t Get_List_Field(int16_t title_x1, int16_t title_y1, int16_t fill_width, char * title_string, char * text_string[], int16_t string_width, int16_t * variable, int16_t * active_flag, int16_t select_fill_type, int16_t sfill1, int16_t sfill2, int16_t sfill3, int16_t sfill4, int16_t help_entry);
// WZD s036p61
void Disable_List_Field_Scan(void);
// WZD s036p62
int16_t Move_List_Field_Selection(int16_t y_direction);
// WZD s036p63
void Clear_Fields_Above(int16_t field_num);
// WZD s036p64
// GUI_GetControlCount();
// WZD s036p65
// INPUT  void Init_Mouse_Keyboard(int16_t input_type);
// WZD s036p66
// INPUT  int16_t Get_Input(void);
// WZD s036p67
// INPUT  void Set_Input_Delay(int16_t input_delay);
// WZD s036p68
// UU_Get_Input_Delay();
// WZD s036p69
// INPUT  void Disable_String_List_Field(int16_t field_num);
// WZD s036p70
// INPUT  void Enable_String_List_Field(int16_t field_num);
// WZD s036p71
void Draw_Visible_Fields(void);
// WZD s036p72
void Draw_Field(int16_t field_num, int16_t up_down_flag);
// WZD s036p73
void Push_Field_Down(int16_t field_num, int16_t mouse_x, int16_t mouse_y);
// WZD s036p74
// Set_Default_Help_Entry()
// WZD s036p75
// Clear_Default_Help_Entry()
// WZD s036p76
void Assign_Auto_Function(void (*auto_function)(void), uint16_t delay);
// WZD s036p77
void Save_Auto_Function(void);
// WZD s036p78
void Restore_Auto_Function(void);
// WZD s036p79
void Deactivate_Auto_Function(void);
// WZD s036p80
void Activate_Auto_Function(void);
// WZD s036p81
void Invoke_Auto_Function(void);
// WZD s036p82
void Quick_Call_Auto_Function(void);
// WZD s036p83
void Call_Auto_Function(void);
// WZD s036p84
void Reset_Fields(void);
// WZD s036p85
// INPUT  void Toggle_Pages(void);
/*
    END:  Forward Declarations
*/



/*
    MAGIC.EXE       seg034
    WIZARDS.EXE     seg036
*/

// WZD s036p08
void Enable_Cancel(void)
{
    TRACE_ENTER();
    mouse_cancel_disabled = ST_TRUE;
    TRACE_EXIT();
}


// WZD s036p09
void Disable_Cancel(void)
{
    mouse_cancel_disabled = ST_FALSE;
}


// WZD s036p10
void Disable_Mouse_Wait(void)
{
    mouse_auto_exit = ST_TRUE;
}


// WZD s036p11
void Enable_Mouse_Wait(void)
{
    mouse_auto_exit = ST_FALSE;
}


// WZD s036p20
/*

What does this do on New Game Screen 1?

*/
int16_t Auto_Input(void)
{
    return auto_input_variable;
}



// WZD s036p30
// WZD s036p31
// WZD s036p32
// WZD s036p33

// WZD s036p34
/*
    function (0 bytes) Add_Input_Field
    Address: 01:00115E3B
        Num params: 4
        Return type: signed integer (2 bytes) 
        signed integer (2 bytes) 
        signed integer (2 bytes) 
        signed integer (2 bytes) 
        pointer (4 bytes) 
        signed integer (2 bytes) 
        signed integer (2 bytes) 
        signed integer (2 bytes) 
        signed integer (2 bytes) 
        pointer (4 bytes) 
        pointer (4 bytes) 
        signed integer (2 bytes) 
        Locals:
            signed integer (2 bytes) xmin
            signed integer (2 bytes) ymin
            signed integer (2 bytes) width
            pointer (4 bytes) string
            signed integer (2 bytes) max_characters
            signed integer (2 bytes) fill_color
            signed integer (2 bytes) justification
            signed integer (2 bytes) cursor_type
            pointer (4 bytes) color_array
            pointer (4 bytes) select_char
            signed integer (2 bytes) button_sound
*/
/*

*/
int16_t Add_Input_Field(int16_t xmin, int16_t ymin, int16_t width, char * string, int16_t max_characters, int16_t fill_color, int16_t justification, int16_t cursor_type, uint8_t color_array[], char * select_char, int16_t help)
{
    p_fields[fields_count].x1 = xmin;
    p_fields[fields_count].y1 = ymin;
    p_fields[fields_count].font_style_num = Get_Current_Font_Style();
    p_fields[fields_count].font_normal_color = Get_Current_Font_Color();
    p_fields[fields_count].font_highlight_color = Get_Current_Highlight_Color();
    p_fields[fields_count].x2 = (xmin + width);
    p_fields[fields_count].y2 = (ymin + Get_Font_Height());
    p_fields[fields_count].max_characters = max_characters;
    p_fields[fields_count].hotkey = select_char[0];
    UPPERCASE(p_fields[fields_count].hotkey);
    p_fields[fields_count].help = help;
    p_fields[fields_count].string = string;
    p_fields[fields_count].fill_color = fill_color;
    p_fields[fields_count].justification = justification;
    p_fields[fields_count].cursor_type = cursor_type;
    p_fields[fields_count].color_array = color_array;
    p_fields[fields_count].type = ft_Input;
    fields_count += 1;
#if STU_CLOG
    Clog_Field_Added(fields_count - 1, "Add_Input_Field");
#endif
    return (fields_count - 1);
}


// WZD s036p35
/*
; creates a custom edit box with the passed attributes,
; returns the index of the created control:
;   Text@  - pointer to the edit string
;   MaxL   - maximum acceptable string length
;   BGCol  - background color for the control box
;   S_Img@ - segment pointer to the selection indicator
;   Style  - text outline style
; different than the basic edit box in that it does not
; have its own focus event handler, but is handled with
; the rest of the controls, albeit that results in
; reduced functionality (e.g. no positioning)
*/
/*

save_slot_fields[itr_save_slot_fields] = Add_Continuous_String_Input_Field(x_start, (47 + (itr_save_slot_fields * 15)), 260, magic_set.Save_Names[itr_save_slot_fields], (LEN_SAVE_DESCRIPTION - 1), ST_TRANSPARENT, selection_marker, ST_UNDEFINED);

*/
int16_t Add_Continuous_String_Input_Field(int16_t xmin, int16_t ymin, int16_t width, char * string, int16_t max_characters, int16_t fill_color, SAMB_ptr marker_picture, int16_t help, int16_t shadow)
{
    p_fields[fields_count].x1 = xmin;
    p_fields[fields_count].y1 = ymin;
    p_fields[fields_count].font_style_num = Get_Current_Font_Style();
    p_fields[fields_count].font_normal_color = Get_Current_Font_Color();
    p_fields[fields_count].font_highlight_color = Get_Current_Highlight_Color();
    p_fields[fields_count].x2 = (xmin + width);
    p_fields[fields_count].y2 = (ymin + Get_Font_Height());
    p_fields[fields_count].max_characters = max_characters;
    p_fields[fields_count].hotkey = ST_NULL;
    p_fields[fields_count].help = help;
    p_fields[fields_count].string = string;
    p_fields[fields_count].marker_picture = marker_picture;
    p_fields[fields_count].fill_color = fill_color;
    p_fields[fields_count].shadow = shadow;
    p_fields[fields_count].type = ft_ContinuousStringInput;
    fields_count += 1;
#if STU_CLOG
    Clog_Field_Added(fields_count - 1, "Add_Continuous_String_Input_Field");
#endif
    return (fields_count - 1);
}

// WZD s036p36
/*
OGBUG: dead code -- no caller
moves the bottom edge of field field_idx up one pixel
*/
void Shrink_Field_Bottom(int16_t field_idx)
{

    p_fields[field_idx].y2 = (p_fields[field_idx].y2 - 1);

}


// WZD s036p37
/*
; creates a dialog line with the passed attributes,
; returns the index of the created control:
;   Text@  - pointer to the response string
;   Sel    - selectability
;   State@ - pointer indicating the highlighted option
;   Index  - the index of this line
;   SelFX  - VGA_RectangleFX index for highlighting
;   CBlk   - color block index for FX 0Fh
;   U1-3   - VGA_RectangleFX params (unused with 0Fh)
; dialog lines are individual controls that can be
; highlighted or selected with both keys and mouse
*/
/*
*/
static int16_t Add_String_List_Field(int16_t x1, int16_t y1, int16_t width, char * string, int16_t active_flag, int16_t * variable, int16_t set_value, int16_t fill_type, int16_t fill_param1, int16_t fill_param2, int16_t fill_param3, int16_t fill_param4, char * hotkey, int16_t help_entry)
{

    p_fields[fields_count].x1 = x1;
    p_fields[fields_count].y1 = (y1 - 1);

    p_fields[fields_count].font_style_num = Get_Current_Font_Style();

    p_fields[fields_count].font_normal_color = Get_Current_Font_Color();

    p_fields[fields_count].font_highlight_color = Get_Current_Highlight_Color();

    p_fields[fields_count].x2 = (x1 + width);

    p_fields[fields_count].y2 = (y1 + Get_Font_Height() + 1);

    p_fields[fields_count].set_value = set_value;

    p_fields[fields_count].hotkey = hotkey[0];

    p_fields[fields_count].active_flag = active_flag;

    UPPERCASE(p_fields[fields_count].hotkey);

    p_fields[fields_count].help = help_entry;

    p_fields[fields_count].string = string;

    p_fields[fields_count].variable1 = variable;

    p_fields[fields_count].fill_type = fill_type;

    p_fields[fields_count].fill_param1 = fill_param1;

    p_fields[fields_count].fill_param2 = fill_param2;

    p_fields[fields_count].fill_param3 = fill_param3;

    p_fields[fields_count].fill_param4 = fill_param4;

    p_fields[fields_count].type = ft_StringList;

    fields_count += 1;

#if STU_CLOG
    Clog_Field_Added(fields_count - 1, "Add_String_List_Field");
#endif
    return (fields_count - 1);

}

// WZD s036p38
int16_t Add_Multi_Hot_Key_Field(char * string)
{
    char hotkey_string[LEN_STRING];
    int16_t itr_string_length = 0;
    stu_strcpy(hotkey_string, string);
    while(hotkey_string[itr_string_length] != '\0' && itr_string_length < LEN_STRING) itr_string_length++;
    p_fields[fields_count].x1 = OFF_SCREEN;
    p_fields[fields_count].y1 = OFF_SCREEN;
    p_fields[fields_count].x2 = OFF_SCREEN;
    p_fields[fields_count].y2 = OFF_SCREEN;
    p_fields[fields_count].type = ft_MultiHotKey;
    p_fields[fields_count].help = ST_UNDEFINED;
    p_fields[fields_count].string = string;
    p_fields[fields_count].string_pos = 0;
    p_fields[fields_count].string_len = itr_string_length;
    p_fields[fields_count].hotkey = hotkey_string[0];
    UPPERCASE(p_fields[fields_count].hotkey);
    fields_count += 1;
#if STU_CLOG
    Clog_Field_Added(fields_count - 1, "Add_Multi_Hot_Key_Field");
#endif
    return (fields_count - 1);
}


// WZD s036p39
int16_t Add_Picture_Field(int16_t xmin, int16_t ymin, SAMB_ptr pict_seg, char * hotkey, int16_t help)
{
    p_fields[fields_count].x1 = xmin;
    p_fields[fields_count].y1 = ymin;
    p_fields[fields_count].x2 = p_fields[fields_count].x1 + Get_Picture_Width(pict_seg);
    p_fields[fields_count].y2 = p_fields[fields_count].y1 + Get_Picture_Height(pict_seg);
    p_fields[fields_count].help = help;
    p_fields[fields_count].pict_seg = pict_seg;
    p_fields[fields_count].type = ft_Picture;
    p_fields[fields_count].hotkey = hotkey[0];
    UPPERCASE(p_fields[fields_count].hotkey);
    fields_count += 1;
#if STU_CLOG
    Clog_Field_Added(fields_count - 1, "Add_Picture_Field");
#endif
    return (fields_count - 1);
}


// WZD s036p40
/*
OGBUG: dead code -- no caller
Add_Picture_Field() clipped to the current window: -10000 if the picture is entirely outside it
*/
int16_t Add_Clipped_Picture_Field(int16_t xmin, int16_t ymin, SAMB_ptr pict_seg, char * hotkey, int16_t help)
{
    int16_t ymax = 0;
    int16_t xmax = 0;

    xmax = (xmin + Get_Picture_Width(pict_seg));

    ymax = (ymin + Get_Picture_Height(pict_seg));

    if((xmax < screen_window_x1) || (xmin > screen_window_x2))
    {

        return -10000;

    }

    if((ymax < screen_window_y1) || (ymin > screen_window_y2))
    {

        return -10000;

    }

    if(xmin >= screen_window_x1)
    {

        p_fields[fields_count].x1 = xmin;

    }
    else
    {

        p_fields[fields_count].x1 = screen_window_x1;

    }

    p_fields[fields_count].x2 = ((xmax <= screen_window_x2) ? xmax : screen_window_x2);  /* asm: one store of the chosen value */

    p_fields[fields_count].y1 = ((ymin >= screen_window_y1) ? ymin : screen_window_y1);  /* asm: one store of the chosen value */

    p_fields[fields_count].y2 = ((ymax <= screen_window_y2) ? ymax : screen_window_y2);  /* asm: one store of the chosen value */

    p_fields[fields_count].help = help;

    p_fields[fields_count].pict_seg = pict_seg;

    p_fields[fields_count].type = ft_Picture;

    p_fields[fields_count].hotkey = hotkey[0];  /* asm: mov si, [bp+hotkey] / mov al, [si] */

    UPPERCASE(p_fields[fields_count].hotkey);

    fields_count += 1;

    return (fields_count - 1);

}


// WZD s036p41
void Set_Button_Down_Offsets(int16_t x, int16_t y)
{
    down_x = x;
    down_y = y;
}

/*
    BEGIN: Fields - Runtime Catalog Instrumentation  (STU_CLOG -- see STU/src/STU_CLOG.h)
    Clog_Field_Added(): called at the end of each Add_* after fields_count++; records the field's call-site origin, and writes a FIELDADD row when
                        g_clog_fields_trace is set
    Dump_Fields_CSV():  write a FIELDSNAPSHOT block for the currently-registered fields
    Rows go to remom_clog_fields.tsv (STU_CLOG_Fields_Row), tab-separated, in the format tools/fields_merge.py reads.
    The origin table, its accessors and the trace knobs live in STU_CLOG; these two stay here because they read p_fields.
*/
#if STU_CLOG
static void Clog_Field_Added(int16_t idx, const char * origin)
{
    if(idx < 0) { return; }
    /* Always record the origin (independent of the trace flag) -- the record/replay field-hit log needs it whenever recording, not only when tracing is on. */
    STU_CLOG_Field_Origin_Set(idx);
    if(g_clog_fields_trace == 0) { return; }
    STU_CLOG_Fields_Row("FIELDADD\t%s\t%d\t%s\t%s:%d\ttype=%d\tx1=%d\ty1=%d\tx2=%d\ty2=%d\thotkey=%d\thelp=%d", g_clog_fields_screen_tag, (int)idx, origin, STU_CLOG_Basename(g_clog_field_call_file), (int)g_clog_field_call_line, (int)p_fields[idx].type, (int)p_fields[idx].x1, (int)p_fields[idx].y1, (int)p_fields[idx].x2, (int)p_fields[idx].y2, (int)p_fields[idx].hotkey, (int)p_fields[idx].help);
}

void Dump_Fields_CSV(const char * screen_tag)
{
    int16_t itr;
    if(g_clog_fields_trace == 0) { return; }
    STU_CLOG_Fields_Row("FIELDSNAPSHOT_BEGIN\t%s\tcount=%d", screen_tag, (int)fields_count);
    STU_CLOG_Fields_Row("FIELDSNAPSHOT_HDR\tscreen\tidx\ttype\tx1\ty1\tx2\ty2\thotkey\thelp\tparam1\tparam2");
    for(itr = 0; itr < fields_count; itr++)
    {
        STU_CLOG_Fields_Row("FIELDSNAPSHOT\t%s\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%lld\t%lld", screen_tag, (int)itr, (int)p_fields[itr].type, (int)p_fields[itr].x1, (int)p_fields[itr].y1, (int)p_fields[itr].x2, (int)p_fields[itr].y2, (int)p_fields[itr].hotkey, (int)p_fields[itr].help, (long long)p_fields[itr].Param1, (long long)p_fields[itr].Param2);
    }
    STU_CLOG_Fields_Row("FIELDSNAPSHOT_END\t%s", screen_tag);
}
#endif
/*
    END: Fields - Runtime Catalog Instrumentation
*/


// WZD s036p42
void Add_Button_Info(int16_t xmin, int16_t ymin, char * string, SAMB_ptr pict_seg, char * hotkey, int16_t help)
{
    p_fields[fields_count].x1 = xmin;
    p_fields[fields_count].y1 = ymin;
    p_fields[fields_count].string = string;
    p_fields[fields_count].x2 = p_fields[fields_count].x1 + Get_Picture_Width(pict_seg) - 1;
    p_fields[fields_count].y2 = p_fields[fields_count].y1 + Get_Picture_Height(pict_seg) - 1;
    p_fields[fields_count].font_style_num = Get_Current_Font_Style();
    p_fields[fields_count].font_normal_color = Get_Current_Font_Color();
    p_fields[fields_count].help = help;
    p_fields[fields_count].pict_seg = pict_seg;
    p_fields[fields_count].Param3 = Get_Full_Store_Flag(pict_seg);
    p_fields[fields_count].hotkey = hotkey[0];
    if((p_fields[fields_count].hotkey > 96) && (p_fields[fields_count].hotkey < 123) ) { p_fields[fields_count].hotkey -= 32; }
}


// WZD s036p43
int16_t Add_Button_Field(int16_t xmin, int16_t ymin, char * string, SAMB_ptr pict_seg, char * hotkey, int16_t help)
{
    Add_Button_Info(xmin, ymin, string, pict_seg, hotkey, help);
    p_fields[fields_count].type = ft_Button;
    fields_count += 1;
#if STU_CLOG
    Clog_Field_Added(fields_count - 1, "Add_Button_Field");
#endif
    return (fields_count - 1);
}

// WZD s036p44
/*
OGBUG: dead code -- no caller
a button field (Add_Button_Info()) that toggles *state on each click
*/
int16_t Add_Radio_Button_Field(int16_t xmin, int16_t ymin, char * string, SAMB_ptr pict_seg, int16_t * state, char * hotkey, int16_t help)
{

    Add_Button_Info(xmin, ymin, string, pict_seg, hotkey, help);

    p_fields[fields_count].type = ft_RadioButton;

    p_fields[fields_count].state = state;

    fields_count += 1;

    return (fields_count - 1);

}


// WZD s036p45
/*
OGBUG: dead code -- only Get_Scrolling_List_Field() calls it, and nothing calls that
a button field (Add_Button_Info()) that sets *state to 1 on a click and then stays locked
*/
int16_t Add_Locked_Button_Field(int16_t xmin, int16_t ymin, char * string, SAMB_ptr pict_seg, int16_t * state, char * hotkey, int16_t help)
{

    Add_Button_Info(xmin, ymin, string, pict_seg, hotkey, help);

    p_fields[fields_count].type = ft_LockedButton;

    p_fields[fields_count].state = state;

    fields_count += 1;

    return (fields_count - 1);

}


// WZD s036p46
/*
OGBUG: dead code -- no caller
a button field (Add_Button_Info()) with state_count states, *state the current one
*/
int16_t Add_Multi_Button_Field(int16_t xmin, int16_t ymin, char * string, SAMB_ptr pict_seg, int16_t * state, int16_t state_count, char * hotkey, int16_t help)
{

    Add_Button_Info(xmin, ymin, string, pict_seg, hotkey, help);

    p_fields[fields_count].type = ft_MultiButton;

    p_fields[fields_count].state = state;

    p_fields[fields_count].Param1 = state_count;

    fields_count += 1;

    return (fields_count - 1);

}


// WZD s036p47
int16_t Add_Hidden_Field(int16_t xmin, int16_t ymin, int16_t xmax, int16_t ymax, char * hotkey, int16_t help)
{
    p_fields[fields_count].x1 = xmin;
    p_fields[fields_count].y1 = ymin;
    p_fields[fields_count].x2 = xmax;
    p_fields[fields_count].y2 = ymax;
    p_fields[fields_count].type = ft_HotKey;
    p_fields[fields_count].help = help;
    p_fields[fields_count].hotkey = hotkey[0];
    UPPERCASE(p_fields[fields_count].hotkey);
    fields_count += 1;
#if STU_CLOG
    Clog_Field_Added(fields_count - 1, "Add_Hidden_Field");
#endif
    return (fields_count - 1);
}


// WZD s036p48
/*
OGBUG: dead code -- no caller
Add_Hidden_Field() clipped to the current window: -10000 if the rectangle is entirely outside it
*/
int16_t Add_Clipped_Hidden_Field(int16_t xmin, int16_t ymin, int16_t xmax, int16_t ymax, char * hotkey, int16_t help)
{

    if((xmax < screen_window_x1) || (xmin > screen_window_x2))
    {

        return -10000;

    }

    if((ymax < screen_window_y1) || (ymin > screen_window_y2))
    {

        return -10000;

    }

    if(xmin >= screen_window_x1)
    {

        p_fields[fields_count].x1 = xmin;

    }
    else
    {

        p_fields[fields_count].x1 = screen_window_x1;

    }

    p_fields[fields_count].x2 = ((xmax <= screen_window_x2) ? xmax : screen_window_x2);  /* asm: one store of the chosen value */

    if(ymin >= screen_window_y1)
    {

        p_fields[fields_count].y1 = ymin;

    }
    else
    {

        p_fields[fields_count].y1 = screen_window_y1;

    }

    p_fields[fields_count].y2 = ((ymax <= screen_window_y2) ? ymax : screen_window_y2);  /* asm: one store of the chosen value */

    p_fields[fields_count].type = ft_HotKey;

    p_fields[fields_count].help = help;

    p_fields[fields_count].hotkey = hotkey[0];  /* asm: mov si, [bp+Key@] / mov al, [si] */

    UPPERCASE(p_fields[fields_count].hotkey);

    fields_count += 1;

    return (fields_count - 1);

}


// WZD s036p49
int16_t Add_Hot_Key(char * select_char)
{
    p_fields[fields_count].x1 = OFF_SCREEN;
    p_fields[fields_count].y1 = OFF_SCREEN;
    p_fields[fields_count].x2 = OFF_SCREEN;
    p_fields[fields_count].y2 = OFF_SCREEN;
    p_fields[fields_count].type = ft_HotKey;
    p_fields[fields_count].help = ST_UNDEFINED;
    p_fields[fields_count].hotkey = select_char[0];
    UPPERCASE(p_fields[fields_count].hotkey);
    fields_count += 1;
#if STU_CLOG
    Clog_Field_Added(fields_count - 1, "Add_Hot_Key");
#endif
    return (fields_count - 1);
}


// WZD s036p50
/*
OGBUG: dead code -- only Add_Paragraph_Fields() calls it, and nothing calls that
adds an ft_ClickLink field over (x1, y1, x2, y2): link link_number of the paragraph whose fields start at parent_field_idx; clicking it is meant to set *variable to link_number
    the field handlers for ft_ClickLink are not reconstructed (// DONT in Interpret_Mouse_Input())
returns the new field's index
*/
int16_t Add_Hidden_Value_Field(int16_t parent_field_idx, int16_t * variable, int16_t link_number, int16_t x1, int16_t y1, int16_t x2, int16_t y2, char * hotkey, int16_t help)
{

    p_fields[fields_count].x1 = x1;

    p_fields[fields_count].y1 = y1;

    p_fields[fields_count].x2 = x2;

    p_fields[fields_count].y2 = y2;

    p_fields[fields_count].help = help;

    p_fields[fields_count].type = ft_ClickLink;

    p_fields[fields_count].Param1 = link_number;

    p_fields[fields_count].parent = parent_field_idx;

    p_fields[fields_count].variable1 = variable;  /* asm: mov ax, [bp+State@] / mov [es:bx+s_Field.Param2], ax - the near pointer */

    p_fields[fields_count].hotkey = hotkey[0];  /* asm: mov al, [di] - hotkey is a string */

    UPPERCASE(p_fields[fields_count].hotkey);  /* asm: cmp 96 / jle / cmp 123 / jge / add al, 224 */

    fields_count += 1;

    return (fields_count - 1);

}


// WZD s036p51
// DEDUCE: What happens with the xpos,ypos here? How does it get used? How does that work?
// int16_t Add_Grid_Field(int16_t xmin, int16_t ymin, int16_t box_width, int16_t box_height, int16_t horizontal_count, int16_t vertical_count, int16_t *xpos, int16_t *ypos, int16_t help)
int16_t Add_Grid_Field(int16_t xmin, int16_t ymin, int16_t box_width, int16_t box_height, int16_t horizontal_count, int16_t vertical_count, int64_t *xpos, int64_t *ypos, int16_t help)
{
    p_fields[fields_count].x1 = xmin;
    p_fields[fields_count].y1 = ymin;
    p_fields[fields_count].x2 = (box_width * horizontal_count) + xmin - 1;
    p_fields[fields_count].y2 = (box_height * vertical_count) + ymin - 1;
    p_fields[fields_count].help = help;
    p_fields[fields_count].type = ft_Grid;
    p_fields[fields_count].Param1 = box_width;
    p_fields[fields_count].Param2 = box_height;
    p_fields[fields_count].hotkey = ST_NULL;
    // p_fields[fields_count].Param3 = *xpos;
    // p_fields[fields_count].Param4 = *ypos;
    // NOTE: We are storing the addresses of the pointers, to later be recast and dereferenced.
    // p_fields[fields_count].Param3 = (uint16_t)xpos;
    // p_fields[fields_count].Param4 = (uint16_t)ypos;
    p_fields[fields_count].Param3 = (int64_t)xpos;  // NOTE: assigning address, not value
    p_fields[fields_count].Param4 = (int64_t)ypos;  // NOTE: assigning address, not value
    UPPERCASE(p_fields[fields_count].hotkey);
    fields_count += 1;
#if STU_CLOG
    Clog_Field_Added(fields_count - 1, "Add_Grid_Field");
#endif
    return (fields_count - 1);
}


// WZD s036p52
int16_t Add_Scroll_Field(int16_t xmin, int16_t ymin, int16_t min_value, int16_t max_value, int16_t min_valid, int16_t max_valid, int16_t width, int16_t height, int16_t * variable, char * hotkey, int16_t help)
{
    return Add_Far_Scroll_Field(xmin, ymin, min_value, max_value, min_valid, max_valid, width, height, variable, hotkey, help);
}


// WZD s036p53
// STARMAP.EXE: uiobj_add_slider_noseg(); uiobj_add_slider();
/*
MoO2  Module: fields  Add_Scroll_Field()
    Add_Scroll_Field()
        Address: 01:00115478
            Return type: signed integer (2 bytes) 
        signed integer (2 bytes) xmin
        signed integer (2 bytes) ymin
        signed integer (2 bytes) min_value
        signed integer (2 bytes) max_value
        signed integer (2 bytes) min_valid
        signed integer (2 bytes) max_valid
        signed integer (2 bytes) width
        signed integer (2 bytes) height
        pointer (4 bytes) variable
        pointer (4 bytes) hotkey
        signed integer (2 bytes) button_sound
*/
/*
; a wrapper for GUI_CreateSlideBar to create a slide bar control with a near state pointer returns the index of the created control
; creates a slider bar with the passed attributes, returns the index of the created control:
; the orientation (horizontal/vertical) is defined by the larger of Width/Height, slider bars need to be drawn using a graphic redraw function, the GUI only controls their input state
;   Min_S  - minimum slider position
;   Max_S  - maximum slider position
;   Min_V  - minimum represented value
;   Max_V  - maximum represented value
;   Pos@   - near pointer to the position state
*/
int16_t Add_Far_Scroll_Field(int16_t xmin, int16_t ymin, int16_t min_value, int16_t max_value, int16_t min_valid, int16_t max_valid, int16_t width, int16_t height, int16_t * variable, char * hotkey, int16_t help)
{
    p_fields[fields_count].x1 = xmin;
    p_fields[fields_count].y1 = ymin;
    p_fields[fields_count].x2 = (p_fields[fields_count].x1 + width);
    p_fields[fields_count].y2 = (p_fields[fields_count].y1 + height);
    p_fields[fields_count].min_valid = min_valid;
    p_fields[fields_count].max_valid = max_valid;
    p_fields[fields_count].min_value = min_value;
    p_fields[fields_count].max_value = max_value;
    p_fields[fields_count].help = help;
    p_fields[fields_count].orientation = (width > height) ? 0 : 1;  // Orientation: {Horizontal, Vertical}
    p_fields[fields_count].type = ft_Scroll;
    p_fields[fields_count].variable = variable;
    p_fields[fields_count].hotkey = hotkey[0];
    UPPERCASE(p_fields[fields_count].hotkey);
    fields_count += 1;
#if STU_CLOG
    Clog_Field_Added(fields_count - 1, "Add_Scroll_Field");
#endif
    return (fields_count - 1);
}


// WZD s036p54
int16_t Find_Bar_Position(int16_t field_num)
{
    int16_t pos;
    int16_t width;
    int16_t bar_value;
    int32_t value;

    if(p_fields[field_num].orientation == fo_Horizontal)  /* horizontal L->R */
    {
        width = (p_fields[field_num].x2 - p_fields[field_num].x1);
        pos = Pointer_X() + pointer_offset;
        value = (((pos - p_fields[field_num].x1) * (p_fields[field_num].max_value - p_fields[field_num].min_value)) / width);
        if(p_fields[field_num].x2 <= pos) { bar_value = p_fields[field_num].max_value; }
        else if(p_fields[field_num].x1 >= pos) { bar_value = p_fields[field_num].min_value; }
        else { bar_value = p_fields[field_num].min_value + value; }
    }
    else  /* vertical B->T */
    {
        width = (p_fields[field_num].y2 - p_fields[field_num].y1);
        pos = Pointer_Y() + pointer_offset;
        value = (((p_fields[field_num].y2 - pos) * (p_fields[field_num].max_value - p_fields[field_num].min_value)) / width);
        if(p_fields[field_num].y2 <= pos)
        {
            bar_value = p_fields[field_num].min_value;
        }
        else if(p_fields[field_num].y1 >= pos)
        {
            bar_value = p_fields[field_num].max_value;
        }
        else
        {
            /* OGBUG  the vertical branch leaves out '+ min_value' (the horizontal one has it): harmless only while every vertical scroll field has min_value 0 */
            bar_value = value;
        }

    }

    SETMIN(bar_value, p_fields[field_num].Param0);
    SETMAX(bar_value, p_fields[field_num].Param1);

    *p_fields[field_num].variable = bar_value;

    return bar_value;
}

// WZD s036p55
void Increment_Scroll_Bar(int16_t field_num)
{
    int32_t bar_value;
    int16_t value;
    int16_t width;
    int16_t percent;
    
    value = *p_fields[field_num].variable;

    width = (p_fields[field_num].max_value - p_fields[field_num].min_value);

    percent = ((((value - p_fields[field_num].min_value) * 100) / width) + 5);

    if(percent > 100)
    {
        value = p_fields[field_num].max_valid;
    }
    else
    {
        bar_value = ((percent * width) / 100);
        value = (p_fields[field_num].min_value + bar_value);
    }

    if(p_fields[field_num].max_valid < value) { value = p_fields[field_num].max_valid; }

    *p_fields[field_num].variable = value;

}

// WZD s036p56
void Decrement_Scroll_Bar(int16_t field_num)
{
    int32_t bar_value = 0;
    int16_t value = 0;
    int16_t width = 0;
    int16_t percent = 0;
    
    value = *p_fields[field_num].variable;

    width = (p_fields[field_num].max_value - p_fields[field_num].min_value);

    percent = ((((value - p_fields[field_num].min_value) * 100) / width) - 5);

    if(percent < 0)
    {
        value = p_fields[field_num].min_valid;
    }
    else
    {
        bar_value = ((percent * width) / 100);
        value = (p_fields[field_num].min_value + bar_value);
    }

    if(p_fields[field_num].min_valid > value) { value = p_fields[field_num].min_valid; }

    *p_fields[field_num].variable = value;

}


// WZD s036p57
/*
MoO1
    fields_count = 1;
    down_mouse_button = ST_UNDEFINED;
    uiobj_clicked_oi = 0;

MoO2
    fields_count = 1;
    input_delay = 0;
    down_mouse_button = ST_UNDEFINED;
    auto_input_variable = 0;
    input_field_active = ST_FALSE;
    active_input_field_number = ST_UNDEFINED;
    multi_hotkey_active_field = ST_FALSE;
    Mouse_Buffer();
    Mouse_Buffer2();
*/
/*

*/
void Clear_Fields(void)
{
    int16_t itr = 0;
    for(itr = 0; itr < fields_count; itr++)
    {
    /* 00 */  p_fields[itr].x1 = 0;
    /* 02 */  p_fields[itr].y1 = 0;
    /* 04 */  p_fields[itr].x2 = 0;
    /* 06 */  p_fields[itr].y2 = 0;
    /* 08 */  p_fields[itr].type = 0;
    /* 0A */  p_fields[itr].help = 0;
    /* 0C */  p_fields[itr].font_style_num = 0;
    /* 0E */  p_fields[itr].font_normal_color = 0;
    /* 10 */  p_fields[itr].fill_type = 0;
    /* 12 */  p_fields[itr].active_flag = 0;
    /* 14 */  p_fields[itr].font_highlight_color = 0;
    /* 16 */  p_fields[itr].Param0 = 0;
    /* 18 */  p_fields[itr].Param1 = 0;
    /* 1A */  p_fields[itr].Param2 = 0;
    /* 1C */  p_fields[itr].Param3 = 0;
    /* 1E */  p_fields[itr].Param4 = 0;
    /* 20 */  p_fields[itr].Param5 = 0;
    /* 22 */  p_fields[itr].Param6 = 0;
    /* 24 */  p_fields[itr].hotkey = 0;
    }
#if STU_CLOG
    STU_CLOG_Field_Origins_Clear(fields_count);
#endif
    fields_count = 1;
    down_mouse_button = ST_UNDEFINED;
    auto_input_variable = 0;
    input_field_active = ST_FALSE;
    active_input_field_number = ST_UNDEFINED;
    /* CLAUDE */ Hw_Textinput_Stop();
}

// WZD s036p58
/*
OGBUG: dead code -- no caller
sets GUI_NoTxtSelectColor, the color set that list fields pass to Set_Font_Style() for their text; 0 unless color_set is 1 .. 14
*/
void Set_List_Highlight_Color(int16_t color_set)
{
    if((color_set > 0) && (color_set < 15))
    {
        GUI_NoTxtSelectColor = color_set;
    }
    else
    {
        GUI_NoTxtSelectColor = 0;
    }
}


// WZD s036p59
/*
OGBUG: dead code -- no caller
a list field of page_lines lines from list_strings (string_size bytes apart, ends at an empty string) under a title line, with up / down arrow buttons that page it
    selectable[] (NULL = every line) marks the lines that can be picked; *variable is the picked line
returns the picked line (input field - 1 + first line), or -1 (and *variable put back) when cancelled
(the never-ending GUI_OnLastDialogLine loops are in the asm: OGBUG)
*/
int16_t Get_Scrolling_List_Field(int16_t x1, int16_t y1, int16_t width, char * title_string, char * list_strings, int16_t string_size, int16_t * variable, int16_t * selectable, int16_t page_lines, int16_t up_x, int16_t up_y, SAMB_ptr up_pict, int16_t down_x, int16_t down_y, SAMB_ptr down_pict, int16_t select_fill_type, int16_t sfill1, int16_t sfill2, int16_t sfill3, int16_t sfill4, int16_t help)
{
    uint8_t local_buffer[6] = { 0, 0, 0, 0, 0, 0 };
    int16_t scroll_down = 0;
    int16_t scroll_up = 0;
    int16_t line_count = 0;
    int16_t initial_state = 0;
    int16_t highlight_color = 0;
    int16_t line_selectable = 0;
    int16_t special_color = 0;
    int16_t down_arrow_field = 0;
    int16_t up_arrow_field = 0;
    int16_t lines_created = 0;
    int16_t unused_x2 = 0;
    int16_t title_state = 0;
    int16_t mouse_highlight = 0;
    int16_t first_draw_done = 0;
    int16_t selection_idx = 0;
    char * line_text = 0;
    int16_t title_field = 0;
    int16_t first_line = 0;
    int16_t line_y = 0;
    int16_t font_height = 0;
    int16_t line_height = 0;
    int16_t total_lines = 0;
    int16_t leave_list = 0;
    int16_t itr_lines = 0;

    list_field_on = ST_TRUE;

    GUI_NoDialogWrap = ST_TRUE;

    GUI_OnLastDialogLine = 0;

    special_color = Get_Current_Special_Color();

    highlight_color = Get_Current_Highlight_Color();

    Set_Input_Delay(1);

    Clear_Fields();

    /* OGBUG  dead store - unused_x2 is never read */
    unused_x2 = (x1 + width);

    font_height = Get_Font_Height();

    line_height = (font_height + Get_Font_Vertical_Spacing());

    leave_list = ST_FALSE;

    itr_lines = 0;

    total_lines = 0;  /* used as a 'found the first selectable line' flag until the count is stored below */

    line_text = list_strings;

    line_y = (y1 + line_height);

    selection_idx = 0;

    lines_created = 0;

    while(leave_list == ST_FALSE)
    {

        Copy_Structure(&local_buffer[0], (uint8_t *)line_text, 2);

        if(local_buffer[0] != 0)
        {

            if(total_lines == 0)
            {

                /* OGBUG  reads selectable[itr_lines] before the NULL test (asm: cmp [word ptr bx], 0 / jnz, then cmp [bp+Sel@], 0) - here and in every selectable test below */
                if((selectable[itr_lines] != 0) || (selectable == NULL))
                {

                    selection_idx = itr_lines;

                    total_lines = 1;

                }

            }

            itr_lines++;

        }
        else
        {

            leave_list = ST_TRUE;

        }

        line_text += string_size;

    }

    total_lines = itr_lines;

    itr_lines = 0;

    if((*variable >= 0) && (*variable < total_lines))
    {

        itr_lines = *variable;

    }

    if((itr_lines + page_lines) > total_lines)
    {

        itr_lines = (total_lines - page_lines);

        if(itr_lines < 0)
        {

            itr_lines = 0;

        }

    }

    first_line = itr_lines;

    line_text = (list_strings + (itr_lines * string_size));

    lines_created = 0;

    while(
        (itr_lines < total_lines)
        &&
        (lines_created < page_lines)
    )
    {

        if(selectable == NULL)
        {

            line_selectable = ST_TRUE;

        }
        else
        {

            line_selectable = selectable[itr_lines];

        }

        Add_String_List_Field(x1, line_y, width, line_text, line_selectable, variable, itr_lines, select_fill_type, sfill1, sfill2, sfill3, sfill4, str_empty_string__seg036, help);

        line_y += line_height;

        line_text += string_size;

        itr_lines++;

        lines_created++;

    }

    /* OGBUG  dead store - line_count is read only in the GUI_OnLastDialogLine == 1 branch, which sets it first */
    line_count = lines_created;

    if((*variable < 0) || (*variable >= total_lines))
    {

        /* OGBUG  selection_idx is the first selectable line, but *variable is set to first_line; and a first selectable line of 0 fails the > 0 test */
        if((selection_idx > 0) && (selection_idx < total_lines))
        {

            *variable = first_line;

        }
        else
        {

            *variable = ST_UNDEFINED;

        }

    }

    Set_Font_Style(Get_Current_Font_Style(), Get_Current_Font_Color(), special_color, ST_NULL);  /* asm: pushes three words; ReMoM's fourth (color set 3) is ST_NULL */

    title_state = 0;

    title_field = Add_String_List_Field(x1, y1, width, title_string, ST_FALSE, &title_state, 1, 0, 0, 0, 0, 0, str_empty_string__seg036, default_help_entry);

    if(first_line == 0)
    {

        scroll_up = ST_TRUE;

    }
    else
    {

        scroll_up = ST_FALSE;

    }

    if(itr_lines >= total_lines)
    {

        scroll_down = ST_TRUE;

    }
    else
    {

        scroll_down = ST_FALSE;

    }

    up_arrow_field = Add_Locked_Button_Field(up_x, up_y, str_empty_string__seg036, up_pict, &scroll_up, str_hotkey_up__seg036, ST_UNDEFINED);

    down_arrow_field = Add_Locked_Button_Field(down_x, down_y, str_empty_string__seg036, down_pict, &scroll_down, str_hotkey_down__seg036, ST_UNDEFINED);

    leave_list = ST_FALSE;

    first_draw_done = ST_FALSE;

    selection_idx = 0;

    initial_state = *variable;

    while(leave_list == ST_FALSE)
    {

        Mark_Time();

        selection_idx = Get_Input();

        if((selection_idx < 0) || ((selection_idx > 0) && (selection_idx < up_arrow_field)))
        {

            leave_list = ST_TRUE;

        }

        if(
            (
                (selection_idx > 0)
                &&
                (selection_idx < up_arrow_field)
                &&
                (p_fields[selection_idx].active_flag == ST_FALSE)
            )
            ||
            (selection_idx == title_field)
        )
        {

            leave_list = ST_FALSE;

        }

        if(selection_idx == up_arrow_field)
        {

            Clear_Fields();

            Set_Font_Style(Get_Current_Font_Style(), Get_Current_Font_Color(), highlight_color, ST_NULL);

            itr_lines = (first_line - page_lines);

            if(itr_lines < 0)
            {

                itr_lines = 0;

            }

            first_line = itr_lines;

            *variable = ST_UNDEFINED;

            if((selectable[itr_lines] != 0) || (selectable == NULL))
            {

                *variable = first_line;

            }
            else
            {

                while((first_line + page_lines) > itr_lines)
                {

                    if((selectable[itr_lines] != 0) || (selectable == NULL))
                    {

                        *variable = itr_lines;

                        break;

                    }

                    itr_lines++;

                }

            }

            itr_lines = first_line;

            line_text = (list_strings + (itr_lines * string_size));

            lines_created = 0;

            line_y = (y1 + line_height);

            while(
                (itr_lines < total_lines)
                &&
                (lines_created < page_lines)
            )
            {

                if(selectable == NULL)
                {

                    line_selectable = ST_TRUE;

                }
                else
                {

                    line_selectable = selectable[itr_lines];

                }

                Add_String_List_Field(x1, line_y, width, line_text, line_selectable, variable, itr_lines, select_fill_type, sfill1, sfill2, sfill3, sfill4, str_empty_string__seg036, help);

                line_y += line_height;

                line_text += string_size;

                itr_lines++;

                lines_created++;

            }

            line_count = lines_created;

            Set_Font_Style(Get_Current_Font_Style(), Get_Current_Font_Color(), special_color, ST_NULL);

            title_state = 0;

            Add_String_List_Field(x1, y1, width, title_string, ST_FALSE, &title_state, 1, 0, 0, 0, 0, 0, str_empty_string__seg036, default_help_entry);

            if(first_line == 0)
            {

                scroll_up = ST_TRUE;

            }
            else
            {

                scroll_up = ST_FALSE;

            }

            if(itr_lines >= total_lines)
            {

                scroll_down = ST_TRUE;

            }
            else
            {

                scroll_down = ST_FALSE;

            }

            up_arrow_field = Add_Locked_Button_Field(up_x, up_y, str_empty_string__seg036, up_pict, &scroll_up, str_hotkey_up__seg036, ST_UNDEFINED);

            down_arrow_field = Add_Locked_Button_Field(down_x, down_y, str_empty_string__seg036, down_pict, &scroll_down, str_hotkey_down__seg036, ST_UNDEFINED);

        }
        else if(selection_idx == down_arrow_field)
        {

            Clear_Fields();

            Set_Font_Style(Get_Current_Font_Style(), Get_Current_Font_Color(), highlight_color, ST_NULL);

            itr_lines = (first_line + page_lines);

            if((itr_lines + page_lines) > total_lines)
            {

                itr_lines = (total_lines - page_lines);

                if(itr_lines < 0)
                {

                    itr_lines = 0;

                }

            }

            if(itr_lines >= total_lines)
            {

                itr_lines = first_line;

            }

            first_line = itr_lines;

            *variable = ST_UNDEFINED;

            if((selectable[first_line] != 0) || (selectable == NULL))
            {

                *variable = first_line;

            }
            else
            {

                while((first_line + page_lines) > itr_lines)
                {

                    if((selectable[itr_lines] != 0) || (selectable == NULL))
                    {

                        *variable = itr_lines;

                        break;

                    }

                    itr_lines++;

                }

            }

            lines_created = 0;

            itr_lines = first_line;

            line_text = (list_strings + (itr_lines * string_size));

            line_y = (y1 + line_height);

            while(
                (itr_lines < total_lines)
                &&
                (lines_created < page_lines)
            )
            {

                if(selectable == NULL)
                {

                    line_selectable = ST_TRUE;

                }
                else
                {

                    line_selectable = selectable[itr_lines];

                }

                Add_String_List_Field(x1, line_y, width, line_text, line_selectable, variable, itr_lines, select_fill_type, sfill1, sfill2, sfill3, sfill4, str_empty_string__seg036, help);

                line_y += line_height;

                line_text += string_size;

                itr_lines++;

                lines_created++;

            }

            line_count = lines_created;

            Set_Font_Style(Get_Current_Font_Style(), Get_Current_Font_Color(), special_color, ST_NULL);

            title_state = 0;

            Add_String_List_Field(x1, y1, width, title_string, ST_FALSE, &title_state, 1, 0, 0, 0, 0, 0, str_empty_string__seg036, default_help_entry);

            if(first_line == 0)
            {

                scroll_up = ST_TRUE;

            }
            else
            {

                scroll_up = ST_FALSE;

            }

            if(itr_lines >= total_lines)
            {

                scroll_down = ST_TRUE;

            }
            else
            {

                scroll_down = ST_FALSE;

            }

            up_arrow_field = Add_Locked_Button_Field(up_x, up_y, str_empty_string__seg036, up_pict, &scroll_up, str_hotkey_up__seg036, ST_UNDEFINED);

            down_arrow_field = Add_Locked_Button_Field(down_x, down_y, str_empty_string__seg036, down_pict, &scroll_down, str_hotkey_down__seg036, ST_UNDEFINED);

        }

        if(list_field_scan_flag != ST_FALSE)
        {

            mouse_highlight = Scan_Input();

            if(mouse_highlight > 0)
            {

                *variable = p_fields[mouse_highlight].Param1;

            }

        }

        if(GUI_OnLastDialogLine == 1)
        {

            Clear_Fields();

            Set_Font_Style(Get_Current_Font_Style(), Get_Current_Font_Color(), highlight_color, ST_NULL);

            itr_lines = (first_line + 1);

            line_count = (first_line + page_lines);

            /* OGBUG  never ends when selectable is NULL (asm: cmp [bp+Sel@], 0 / jz back to the increment) */
            while(
                (
                    (selectable[line_count] == 0)
                    &&
                    (line_count < total_lines)
                )
                ||
                (selectable == NULL)
            )
            {

                itr_lines++;

                line_count++;

            }

            if(line_count >= total_lines)
            {

                itr_lines = first_line;

            }

            if((itr_lines + page_lines) > total_lines)
            {

                itr_lines = (total_lines - page_lines);

                if(itr_lines < 0)
                {

                    itr_lines = 0;

                }

            }

            first_line = itr_lines;

            line_text = (list_strings + (itr_lines * string_size));

            lines_created = 0;

            line_y = (y1 + line_height);

            while(
                (itr_lines < total_lines)
                &&
                (lines_created < page_lines)
            )
            {

                if(selectable == NULL)
                {

                    line_selectable = ST_TRUE;

                }
                else
                {

                    line_selectable = selectable[itr_lines];

                }

                Add_String_List_Field(x1, line_y, width, line_text, line_selectable, variable, itr_lines, select_fill_type, sfill1, sfill2, sfill3, sfill4, str_empty_string__seg036, help);

                line_y += line_height;

                line_text += string_size;

                itr_lines++;

                lines_created++;

            }

            line_count = lines_created;

            if((selectable[(itr_lines - 1)] != 0) || (selectable == NULL))
            {

                *p_fields[line_count].variable1 = p_fields[line_count].Param1;  /* asm: the last line's field (field line_count) */

            }

            Set_Font_Style(Get_Current_Font_Style(), Get_Current_Font_Color(), special_color, ST_NULL);

            title_state = 0;

            Add_String_List_Field(x1, y1, width, title_string, ST_FALSE, &title_state, 1, 0, 0, 0, 0, 0, str_empty_string__seg036, default_help_entry);  /* asm: mov ax, 829Eh - the same string, by its address */

            if(first_line == 0)
            {

                scroll_up = ST_TRUE;

            }
            else
            {

                scroll_up = ST_FALSE;

            }

            if(itr_lines >= total_lines)
            {

                scroll_down = ST_TRUE;

            }
            else
            {

                scroll_down = ST_FALSE;

            }

            up_arrow_field = Add_Locked_Button_Field(up_x, up_y, str_empty_string__seg036, up_pict, &scroll_up, str_hotkey_up__seg036, ST_UNDEFINED);

            down_arrow_field = Add_Locked_Button_Field(down_x, down_y, str_empty_string__seg036, down_pict, &scroll_down, str_hotkey_down__seg036, ST_UNDEFINED);

        }

        if(GUI_OnLastDialogLine == -1)
        {

            Clear_Fields();

            Set_Font_Style(Get_Current_Font_Style(), Get_Current_Font_Color(), highlight_color, ST_NULL);

            itr_lines = (first_line - 1);

            if(itr_lines < 0)
            {

                itr_lines = 0;

            }

            /* OGBUG  never ends when selectable is NULL (asm: cmp [bp+Sel@], 0 / jz back to the decrement) */
            while(
                (
                    (selectable[itr_lines] == 0)
                    &&
                    (itr_lines > 0)
                )
                ||
                (selectable == NULL)
            )
            {

                itr_lines--;

            }

            first_line = itr_lines;

            line_text = (list_strings + (itr_lines * string_size));

            lines_created = 0;

            line_y = (y1 + line_height);

            while(
                (itr_lines < total_lines)
                &&
                (lines_created < page_lines)
            )
            {

                if(selectable == NULL)
                {

                    line_selectable = ST_TRUE;

                }
                else
                {

                    line_selectable = selectable[itr_lines];

                }

                Add_String_List_Field(x1, line_y, width, line_text, line_selectable, variable, itr_lines, select_fill_type, sfill1, sfill2, sfill3, sfill4, str_empty_string__seg036, help);

                line_y += line_height;

                line_text += string_size;

                itr_lines++;

                lines_created++;

            }

            line_count = lines_created;

            *variable = p_fields[1].Param1;  /* asm: mov ax, es:[bx+s_Field.Param1+26h] - field 1, the first line */

            Set_Font_Style(Get_Current_Font_Style(), Get_Current_Font_Color(), special_color, ST_NULL);

            title_state = 0;

            Add_String_List_Field(x1, y1, width, title_string, ST_FALSE, &title_state, 1, 0, 0, 0, 0, 0, str_empty_string__seg036, default_help_entry);

            if(first_line == 0)
            {

                scroll_up = ST_TRUE;

            }
            else
            {

                scroll_up = ST_FALSE;

            }

            if(itr_lines >= total_lines)
            {

                scroll_down = ST_TRUE;

            }
            else
            {

                scroll_down = ST_FALSE;

            }

            up_arrow_field = Add_Locked_Button_Field(up_x, up_y, str_empty_string__seg036, up_pict, &scroll_up, str_hotkey_up__seg036, ST_UNDEFINED);

            down_arrow_field = Add_Locked_Button_Field(down_x, down_y, str_empty_string__seg036, down_pict, &scroll_down, str_hotkey_down__seg036, ST_UNDEFINED);

        }

        GUI_OnLastDialogLine = 0;

        Invoke_Auto_Function();

        Refresh_Palette();

        Toggle_Pages();

        if(first_draw_done == ST_FALSE)
        {

            Copy_On_To_Off();

            first_draw_done = ST_TRUE;

        }

        Release_Time(auto_function_delay);

    }

    Clear_Fields();

    list_field_on = ST_FALSE;

    list_field_scan_flag = ST_TRUE;

    GUI_NoDialogWrap = ST_FALSE;

    Mouse_Buffer();

    Mouse_Buffer2();

    if(selection_idx < 0)
    {

        *variable = initial_state;

        return ST_UNDEFINED;

    }
    else
    {

        return ((selection_idx + first_line) - 1);

    }

}



// WZD s036p60
/*
; creates a multi-selection text response dialog based
; on the passed parameters, then loops event handling,
; exclusive to this control (but using the defined
; redraw function, if any), until an option is selected
; returns the index of the selection, or -1 on failure
*/
/*

*/
int16_t Get_List_Field(int16_t title_x1, int16_t title_y1, int16_t fill_width, char * title_string, char * text_string[], int16_t string_width, int16_t * variable, int16_t * active_flag, int16_t select_fill_type, int16_t sfill1, int16_t sfill2, int16_t sfill3, int16_t sfill4, int16_t help_entry)
{
    char buffer[6] = { 0, 0, 0, 0, 0, 0 };
    int16_t active = 0;
    int16_t title_var = 0;
    int16_t item_track = 0;
    int16_t copy_flag = 0;
    // char * string_address = 0;
    int64_t string_address = 0;
    int16_t title_field = 0;
    int16_t title_x2 = 0;
    int16_t ymin = 0;
    int16_t font_height = 0;
    int16_t vertical_space = 0;
    int16_t total_items = 0;
    int16_t itr = 0;
    int16_t esc = 0;
    int16_t choice = 0;
    int64_t * DBG_buffer_ptr = 0;
    char * DBG_string_ptr = 0;

    list_field_on = ST_TRUE;

    Set_Input_Delay(1);

    Clear_Fields();

    title_x2 = (title_x1 + fill_width);

    font_height = Get_Font_Height();

    vertical_space = (font_height + Get_Font_Vertical_Spacing());

    esc = ST_FALSE;

    itr = 0;

    total_items = 0;

    string_address = (int64_t)text_string[0];

    ymin = title_y1;

    choice = ST_UNDEFINED;

    while(esc == ST_FALSE)
    {

        // copy two characters of the string, to test if the first one is not null
        Copy_Structure((uint8_t *)&buffer[0], (uint8_t *)string_address, 2);

        if(buffer[0] == '\0')
        {

            esc = ST_TRUE;

        }
        else
        {
            
            /* NOTE:  active_flags can be NULL, so these conditions can't be as seen in the Dasm */
            /* OGBUG  the OG reads active_flag[itr] BEFORE testing active_flag for NULL ('cmp [word ptr bx], e_ST_FALSE / jnz' then 'cmp [bp+active_flag], e_ST_NULL'): with a NULL list it reads DS:itr*2 and the result is ignored */
            /* HACK */  /* the NULL test is moved first so ReMoM never dereferences NULL; the outcome is the OG's */
            if((total_items == 0) && ((active_flag == ST_NULL) || (active_flag[itr] != ST_FALSE)))
            {

                choice = itr;

                total_items = 1;

            }

            ymin += vertical_space;
            
            if(active_flag == ST_NULL)
            {

                active = ST_TRUE;

            }
            else
            {

                active = active_flag[itr];

            }

            Add_String_List_Field(
                title_x1,
                ymin,
                fill_width,
                (char *)string_address,
                active,
                variable,
                itr,
                select_fill_type,
                sfill1,
                sfill2,
                sfill3,
                sfill4,
                str_empty_string__seg036,
                help_entry
            );

            itr += 1;

        }

        string_address += string_width;

    }

    total_items = itr;

    Set_Font_Style(Get_Current_Font_Style(), Get_Current_Font_Color(), Get_Current_Special_Color(), ST_NULL);

    title_var = 0;

    title_field = Add_String_List_Field(
        title_x1,
        title_y1,
        fill_width,
        title_string,
        0,
        &title_var,
        1,
        0,
        0,
        0,
        0,
        0,
        str_empty_string__seg036,
        default_help_entry
    );

    if((*variable < 0) || (*variable >= total_items) || (*variable < choice))
    {

        if((choice < 0) || (choice >= total_items))
        {

            *variable = ST_UNDEFINED;

        }
        else
        {

            *variable = p_fields[(choice + 1)].set_value;

        }

    }

    esc = ST_FALSE;

    copy_flag = ST_FALSE;

    choice = 0;

    while(esc == ST_FALSE)
    {

        Mark_Time();

        choice = Get_Input();

        if(choice != 0)
        {

            esc = ST_TRUE;

        }

        if(choice > 0)
        {

            /* NOTE:  active_flags can be NULL, so these conditions can't be as seen in the Dasm */
            /* OGBUG  as above: the OG reads active_flag[choice - 1] before the NULL test; with a NULL list the result is ignored */
            /* HACK */  /* NULL test first so ReMoM never dereferences NULL; the outcome is the OG's */
            if(((active_flag != ST_NULL) && (active_flag[(choice - 1)] == ST_FALSE)) || (choice == title_field))
            {

                esc = ST_FALSE;

            }

        }

        if(esc == ST_FALSE)
        {

            Invoke_Auto_Function();

            if(list_field_scan_flag  != ST_FALSE)
            {

                item_track = Scan_Input();

                if(item_track > 0)
                {

                    *variable = p_fields[item_track].set_value;

                }

            }

            Refresh_Palette();

            Toggle_Pages();

            if(copy_flag == ST_FALSE)
            {

                Copy_On_To_Off();

                copy_flag = ST_TRUE;

            }

            Release_Time(auto_function_delay);

        }

    }

    Clear_Fields();

    list_field_on = ST_FALSE;

    list_field_scan_flag = ST_TRUE;

    Mouse_Buffer();

    Mouse_Buffer2();

    return(choice < 0 ? ST_UNDEFINED : (choice - 1));

}


// WZD s036p61
/*
    turns off the list fields' mouse tracking: with list_field_scan_flag ST_FALSE, Get_Scrolling_List_Field() and Get_List_Field() do not
    Scan_Input() for the item under the pointer (Get_List_Field() sets it back to ST_TRUE); no caller in WIZARDS or MAGIC
*/
void Disable_List_Field_Scan(void)
{
    list_field_scan_flag = ST_FALSE;
}


// WZD s036p62
/*
; moves the currently selected dialog option up or down
; if possible, along with the mouse pointer, and sets
; the control state variable accordingly
*/
/*
    y_direction 1 is down, anything else is up. With a field under the pointer the highlight steps to the next / previous selectable ft_StringList
    field, wrapping round the list unless GUI_NoDialogWrap is set, when it stays and GUI_OnLastDialogLine is set to 1 (past the end) or -1 (past the
    start) for the scrollable text dialog; with no field under the pointer it starts from the list's current line (*p_fields[1].variable1 + 1), or the
    first selectable field. It then centres the pointer on the new field and stores the field's set_value in *variable1 (Param1 / Param2). Returns the new field index, 0 for none.
    CLAUDE: BCC 3.1 -mm -a -d compiles this body to the asm's instruction stream (377 instructions; the two field_idx++ of each down-step merge into its single inc si)
*/
int16_t Move_List_Field_Selection(int16_t y_direction)
{
    int16_t scanned_field = 0;
    int16_t field_idx = 0;
    int16_t itr_fields = 0;

    scanned_field = Scan_Input();

    field_idx = scanned_field;

    if(scanned_field != 0)
    {
        if(y_direction == 1)
        {
            field_idx++;
            while(((fields_count - 1) > field_idx) && (p_fields[field_idx].type == ft_StringList))
            {
                if(p_fields[field_idx].active_flag != ST_FALSE) { break; }
                field_idx++;
            }
            if(((fields_count - 1) <= field_idx) || (p_fields[field_idx].type != ft_StringList))
            {
                if(GUI_NoDialogWrap == ST_FALSE)
                {
                    field_idx = 1;
                    while((p_fields[field_idx].active_flag == ST_FALSE) && ((fields_count - 1) > field_idx))
                    {
                        field_idx++;
                    }
                    if((fields_count - 1) <= field_idx) { field_idx = scanned_field; }
                }
                else
                {
                    field_idx = scanned_field;
                    GUI_OnLastDialogLine = 1;
                }
            }
        }
        else
        {
            if((GUI_NoDialogWrap != ST_FALSE) && (field_idx == 1))
            {
                GUI_OnLastDialogLine = -1;
                field_idx = 1;
            }
            else
            {
                if(field_idx > 1) { field_idx--; }
                else { field_idx = (fields_count - 2); }
                while((p_fields[field_idx].type != ft_StringList) && (field_idx > 0))
                {
                    field_idx--;
                }
                while(field_idx > 0)
                {
                    if(p_fields[field_idx].active_flag != ST_FALSE) { break; }
                    field_idx--;
                }
                if(field_idx <= 0)
                {
                    if(GUI_NoDialogWrap != ST_FALSE)
                    {
                        GUI_OnLastDialogLine = -1;
                        field_idx = 1;
                    }
                    else
                    {
                        field_idx = (fields_count - 2);
                        while((p_fields[field_idx].type != ft_StringList) && (field_idx > 0))
                        {
                            field_idx--;
                        }
                        while((p_fields[field_idx].active_flag == ST_FALSE) && (field_idx > 0))
                        {
                            field_idx--;
                        }
                        if(field_idx == 0) { field_idx = scanned_field; }
                    }
                }
            }
        }
    }
    else
    {
        if(*p_fields[1].variable1 >= 0)
        {
            scanned_field = (*p_fields[1].variable1 + 1);
            if((scanned_field < 0) || ((fields_count - 1) < scanned_field)) { scanned_field = 0; }
            field_idx = scanned_field;
            if(y_direction == 1)
            {
                field_idx++;
                while(((fields_count - 1) > field_idx) && (p_fields[field_idx].type == ft_StringList))
                {
                    if(p_fields[field_idx].active_flag != ST_FALSE) { break; }
                    field_idx++;
                }
                /* OGBUG  unlike the pointer-on-a-field branch above, a step that ends on a field that is not a list line (field_idx < fields_count - 1) only wraps when
                          GUI_NoDialogWrap is set; otherwise the highlight and the pointer land on that non-list field */
                if(((field_idx >= fields_count) || (p_fields[field_idx].type != ft_StringList)) && (GUI_NoDialogWrap != ST_FALSE))
                {
                    GUI_OnLastDialogLine = 1;
                }
                else if((fields_count - 1) <= field_idx)
                {
                    field_idx = 1;
                    while((p_fields[field_idx].active_flag == ST_FALSE) && ((fields_count - 1) > field_idx))
                    {
                        field_idx++;
                    }
                    if((fields_count - 1) <= field_idx) { field_idx = scanned_field; }
                }
            }
            else
            {
                if((field_idx == 1) && (GUI_NoDialogWrap != ST_FALSE))
                {
                    GUI_OnLastDialogLine = -1;
                }
                else
                {
                    if(field_idx > 1) { field_idx--; }
                    else { field_idx = (fields_count - 2); }
                    /* OGBUG  no ft_StringList test on the up-step here (the pointer-on-a-field branch above has one): the highlight can stop on any selectable field */
                    while(field_idx > 0)
                    {
                        if(p_fields[field_idx].active_flag != ST_FALSE) { break; }
                        field_idx--;
                    }
                    if(field_idx == 0)
                    {
                        field_idx = (fields_count - 2);
                        while((p_fields[field_idx].active_flag == ST_FALSE) && (field_idx > 0))
                        {
                            field_idx--;
                        }
                        if(field_idx == 0) { field_idx = scanned_field; }
                    }
                }
            }
        }
        else
        {
            for(itr_fields = 1; itr_fields < fields_count; itr_fields++)
            {
                if(p_fields[itr_fields].active_flag != ST_FALSE)
                {
                    field_idx = itr_fields;
                    break;
                }
            }
            if(itr_fields >= fields_count) { field_idx = 0; }
        }
    }

    if((field_idx < 0) || ((fields_count - 1) < field_idx)) { field_idx = 0; }

    if(field_idx > 0)
    {
        emulated_pointer_x = (p_fields[field_idx].x1 + ((p_fields[field_idx].x2 - p_fields[field_idx].x1) / 2));
        emulated_pointer_y = (p_fields[field_idx].y1 + ((p_fields[field_idx].y2 - p_fields[field_idx].y1) / 2));
        if((Pointer_X() != emulated_pointer_x) || (Pointer_Y() != emulated_pointer_y))
        {
            Save_Mouse_State();
            Check_Mouse_Shape(emulated_pointer_x, emulated_pointer_y);
            pointer_offset = Get_Pointer_Offset();
            emulated_pointer_x = (emulated_pointer_x - pointer_offset);
            emulated_pointer_y = (emulated_pointer_y - pointer_offset);
            Restore_Mouse_On_Page();
            Save_Mouse_On_Page(emulated_pointer_x, emulated_pointer_y);
            Draw_Mouse_On_Page(emulated_pointer_x, emulated_pointer_y);
            Set_Pointer_Position(emulated_pointer_x, emulated_pointer_y);
            *p_fields[field_idx].variable1 = p_fields[field_idx].set_value;
            Restore_Mouse_State();
        }
    }

    return field_idx;
}


// WZD s036p63
void Clear_Fields_Above(int16_t field_num)
{
    fields_count = field_num + 1;
    down_mouse_button = ST_UNDEFINED;
}


// WZD s036p64
int16_t Get_Field_Counter(void)
{
    return fields_count;
}


// WZD s036p65
// INPUT  void Init_Mouse_Keyboard(int16_t input_type);


// WZD s036p71
/*
Moo2
function (0 bytes) Draw_Visible_Fields
Address: 01:0011E718
Num params: 0
Return type: void (1 bytes) 
Locals:
signed integer (2 bytes) i
signed integer (2 bytes) j
signed integer (2 bytes) height
signed integer (2 bytes) space
signed integer (2 bytes) temp_value
signed integer (2 bytes) var_segment
signed integer (2 bytes) var_offset
signed integer (2 bytes) cursor_change
signed integer (2 bytes) old_window_x1
signed integer (2 bytes) old_window_x2
signed integer (2 bytes) old_window_y1
signed integer (2 bytes) old_window_y2
*/
void Draw_Visible_Fields()
{
    int16_t old_window_x1 = 0;
    int16_t old_window_x2 = 0;
    int16_t old_window_y1 = 0;
    int16_t old_window_y2 = 0;
    int16_t text_change = 0;
    int16_t var_offset = 0;  /* asm: State_Pointer1 = ft_Scroll Param6, the offset of the far `variable` pointer; ReMoM's `variable` is one flat pointer, so this goes unused */
    int16_t var_segment = 0;  /* asm: State_Pointer2 = ft_Scroll Param2, the segment of the far `variable` pointer; ReMoM's `variable` is one flat pointer, so this goes unused */
    int16_t bar_position = 0;
    int16_t half_vertical_spacing = 0;
    int16_t half_font_height = 0;
    int16_t itr_fields_count = 0;
    int16_t itr_continuous_string = 0;
    int16_t shadow_type = 0;

    old_window_x1 = screen_window_x1;
    old_window_x2 = screen_window_x2;
    old_window_y1 = screen_window_y1;
    old_window_y2 = screen_window_y2;

    Reset_Window();

    Set_Page_Off();

    for(itr_fields_count = 1; itr_fields_count < fields_count; itr_fields_count++)
    {
        if((down_mouse_button == itr_fields_count) && (p_fields[itr_fields_count].type != ft_Input) && (p_fields[itr_fields_count].type != ft_Grid))
        {
            Draw_Field(itr_fields_count, 1);
        }
        else
        {

            switch(p_fields[itr_fields_count].type)
            {
                case ft_Button:                 /*  0  0x00 */
                {
                    Reset_Animation_Frame((SAMB_ptr)p_fields[itr_fields_count].pict_seg);
                    Draw(p_fields[itr_fields_count].x1, p_fields[itr_fields_count].y1, (SAMB_ptr)p_fields[itr_fields_count].pict_seg);
                    Set_Font_Style(p_fields[itr_fields_count].font_style_num, p_fields[itr_fields_count].font_normal_color, ST_NULL, ST_NULL);
                    half_font_height = ((Get_Font_Height() - 1) / 2);
                    Print_Centered((((p_fields[itr_fields_count].x2 - p_fields[itr_fields_count].x1) / 2) + p_fields[itr_fields_count].x1), (((p_fields[itr_fields_count].y2 - p_fields[itr_fields_count].y1) / 2) + p_fields[itr_fields_count].y1 - half_font_height), (char *)p_fields[itr_fields_count].string);

                } break;
                case ft_RadioButton:            /*  1  0x01 */
                {
                    if(*p_fields[itr_fields_count].state == 0)
                    {
                        Reset_Animation_Frame((SAMB_ptr)p_fields[itr_fields_count].pict_seg);
                        Draw(p_fields[itr_fields_count].x1, p_fields[itr_fields_count].y1, (SAMB_ptr)p_fields[itr_fields_count].pict_seg);
                        Set_Font_Style(p_fields[itr_fields_count].font_style_num, p_fields[itr_fields_count].font_normal_color, ST_NULL, ST_NULL);
                        half_font_height = ((Get_Font_Height() - 1) / 2);
                        Print_Centered((((p_fields[itr_fields_count].x2 - p_fields[itr_fields_count].x1) / 2) + p_fields[itr_fields_count].x1), (((p_fields[itr_fields_count].y2 - p_fields[itr_fields_count].y1) / 2) + p_fields[itr_fields_count].y1 - half_font_height), (char *)p_fields[itr_fields_count].string);
                    }
                    else
                    {
                        if(p_fields[itr_fields_count].Param3 == 0)
                        {
                            Reset_Animation_Frame((SAMB_ptr)p_fields[itr_fields_count].pict_seg);
                            Draw(p_fields[itr_fields_count].x1, p_fields[itr_fields_count].y1, (SAMB_ptr)p_fields[itr_fields_count].pict_seg);  /* OGBUG: redundant -- the picture is drawn again just below */
                        }
                        else
                        {
                            Set_Animation_Frame((SAMB_ptr)p_fields[itr_fields_count].pict_seg, 1);
                        }
                        Draw(p_fields[itr_fields_count].x1, p_fields[itr_fields_count].y1, (SAMB_ptr)p_fields[itr_fields_count].pict_seg);
                        Set_Font_Style(p_fields[itr_fields_count].font_style_num, p_fields[itr_fields_count].font_normal_color, ST_NULL, ST_NULL);
                        half_font_height = ((Get_Font_Height() - 1) / 2);
                        Print_Centered((((p_fields[itr_fields_count].x2 - p_fields[itr_fields_count].x1) / 2) + p_fields[itr_fields_count].x1 + down_x), (((p_fields[itr_fields_count].y2 - p_fields[itr_fields_count].y1) / 2) + p_fields[itr_fields_count].y1 + down_y - half_font_height), (char *)p_fields[itr_fields_count].string);
                    }
                } break;
                case ft_LockedButton:           /*  2  0x02 */
                {
                    if(*p_fields[itr_fields_count].state == 0)
                    {
                        Reset_Animation_Frame((SAMB_ptr)p_fields[itr_fields_count].pict_seg);
                        Draw(p_fields[itr_fields_count].x1, p_fields[itr_fields_count].y1, (SAMB_ptr)p_fields[itr_fields_count].pict_seg);
                        Set_Font_Style(p_fields[itr_fields_count].font_style_num, p_fields[itr_fields_count].font_normal_color, ST_NULL, ST_NULL);
                        half_font_height = ((Get_Font_Height() - 1) / 2);
                        Print_Centered((((p_fields[itr_fields_count].x2 - p_fields[itr_fields_count].x1) / 2) + p_fields[itr_fields_count].x1), (((p_fields[itr_fields_count].y2 - p_fields[itr_fields_count].y1) / 2) + p_fields[itr_fields_count].y1 - half_font_height), (char *)p_fields[itr_fields_count].string);
                    }
                    else
                    {
                        if(p_fields[itr_fields_count].Param3 == 0)
                        {
                            Reset_Animation_Frame((SAMB_ptr)p_fields[itr_fields_count].pict_seg);
                            Draw(p_fields[itr_fields_count].x1, p_fields[itr_fields_count].y1, (SAMB_ptr)p_fields[itr_fields_count].pict_seg);  /* OGBUG: redundant -- the picture is drawn again just below */
                        }
                        else
                        {
                            Set_Animation_Frame((SAMB_ptr)p_fields[itr_fields_count].pict_seg, 1);
                        }
                        Draw(p_fields[itr_fields_count].x1, p_fields[itr_fields_count].y1, (SAMB_ptr)p_fields[itr_fields_count].pict_seg);
                        Set_Font_Style(p_fields[itr_fields_count].font_style_num, p_fields[itr_fields_count].font_normal_color, ST_NULL, ST_NULL);
                        half_font_height = ((Get_Font_Height() - 1) / 2);
                        Print_Centered((((p_fields[itr_fields_count].x2 - p_fields[itr_fields_count].x1) / 2) + p_fields[itr_fields_count].x1 + down_x), (((p_fields[itr_fields_count].y2 - p_fields[itr_fields_count].y1) / 2) + p_fields[itr_fields_count].y1 + down_y - half_font_height), (char *)p_fields[itr_fields_count].string);
                    }
                } break;
                case ft_MultiButton:            /*  3  0x03 */
                {
                    if(*p_fields[itr_fields_count].state != p_fields[itr_fields_count].Param1)
                    {
                        Reset_Animation_Frame((SAMB_ptr)p_fields[itr_fields_count].pict_seg);
                        Draw(p_fields[itr_fields_count].x1, p_fields[itr_fields_count].y1, (SAMB_ptr)p_fields[itr_fields_count].pict_seg);
                        Set_Font_Style(p_fields[itr_fields_count].font_style_num, p_fields[itr_fields_count].font_normal_color, ST_NULL, ST_NULL);
                        half_font_height = ((Get_Font_Height() - 1) / 2);
                        Print_Centered((((p_fields[itr_fields_count].x2 - p_fields[itr_fields_count].x1) / 2) + p_fields[itr_fields_count].x1), (((p_fields[itr_fields_count].y2 - p_fields[itr_fields_count].y1) / 2) + p_fields[itr_fields_count].y1 - half_font_height), (char *)p_fields[itr_fields_count].string);
                    }
                    else
                    {
                        if(p_fields[itr_fields_count].Param3 == 0)
                        {
                            Reset_Animation_Frame((SAMB_ptr)p_fields[itr_fields_count].pict_seg);
                            Draw(p_fields[itr_fields_count].x1, p_fields[itr_fields_count].y1, (SAMB_ptr)p_fields[itr_fields_count].pict_seg);  /* OGBUG: redundant -- the picture is drawn again just below */
                        }
                        else
                        {
                            Set_Animation_Frame((SAMB_ptr)p_fields[itr_fields_count].pict_seg, 1);
                        }
                        Draw(p_fields[itr_fields_count].x1, p_fields[itr_fields_count].y1, (SAMB_ptr)p_fields[itr_fields_count].pict_seg);
                        Set_Font_Style(p_fields[itr_fields_count].font_style_num, p_fields[itr_fields_count].font_normal_color, ST_NULL, ST_NULL);
                        half_font_height = ((Get_Font_Height() - 1) / 2);
                        Print_Centered((((p_fields[itr_fields_count].x2 - p_fields[itr_fields_count].x1) / 2) + p_fields[itr_fields_count].x1 + down_x), (((p_fields[itr_fields_count].y2 - p_fields[itr_fields_count].y1) / 2) + p_fields[itr_fields_count].y1 + down_y - half_font_height), (char *)p_fields[itr_fields_count].string);
                    }
                } break;

                case ft_Input:                  /*  4  0x04 */
                {

                    if(down_mouse_button != itr_fields_count)
                    {

                        Set_Font_Style(p_fields[itr_fields_count].font_style_num, p_fields[itr_fields_count].font_normal_color, p_fields[itr_fields_count].font_highlight_color, ST_NULL);

                        if(p_fields[itr_fields_count].fill_color != 0)
                        {

                            Fill((p_fields[itr_fields_count].x1 - 1), p_fields[itr_fields_count].y1, p_fields[itr_fields_count].x2, p_fields[itr_fields_count].y2, (uint8_t)p_fields[itr_fields_count].fill_color);

                        }

                        if(p_fields[itr_fields_count].justification == 0)
                        {

                            Print(p_fields[itr_fields_count].x1, p_fields[itr_fields_count].y1, p_fields[itr_fields_count].string);

                        }
                        else
                        {

                            Print_Right(p_fields[itr_fields_count].x2, p_fields[itr_fields_count].y1, p_fields[itr_fields_count].string);

                        }

                    }

                } break;

                case ft_Picture:                /*  5  0x05 */
                {

                } break;
                case ft_Scroll:                 /*  6  0x06 */
                {
                    // ~== MoO2  Module: fields  Find_Bar_Position()
                    bar_position = *p_fields[itr_fields_count].variable;
                    if(p_fields[itr_fields_count].min_valid > bar_position) { bar_position = p_fields[itr_fields_count].min_valid; }
                    if(p_fields[itr_fields_count].max_valid < bar_position) { bar_position = p_fields[itr_fields_count].max_valid; }
                    *p_fields[itr_fields_count].variable = bar_position;
                } break;
                case ft_HotKey:                 /*  7  0x07 */
                {

                } break;
                case ft_MultiHotKey:            /*  8  0x08 */
                {

                } break;
                case ft_ClickLink:              /*  9  0x09 */
                {
                    /* asm: field_type_05_07_08_09 - shares the empty branch of ft_Picture / ft_HotKey / ft_MultiHotKey */
                } break;
                case ft_StringList:             /* 10  0x0A */
                {

                    Set_Font_Style(p_fields[itr_fields_count].font_style_num, p_fields[itr_fields_count].font_normal_color, GUI_NoTxtSelectColor, ST_NULL);

                    half_vertical_spacing = (Get_Font_Vertical_Spacing() / 2);

                    if(half_vertical_spacing == 0) { half_vertical_spacing = 1; }

                    half_font_height = Get_Font_Height();  /* asm: the full font height, in the same stack slot */

                    if(*p_fields[itr_fields_count].variable1 == p_fields[itr_fields_count].set_value)
                    {

                        Gradient_Fill((p_fields[itr_fields_count].x1 - 1), (p_fields[itr_fields_count].y1 - half_vertical_spacing + 1), p_fields[itr_fields_count].x2, (p_fields[itr_fields_count].y1 + half_font_height + 1), p_fields[itr_fields_count].fill_type, p_fields[itr_fields_count].fill_param1, p_fields[itr_fields_count].fill_param2, p_fields[itr_fields_count].fill_param3, p_fields[itr_fields_count].fill_param4);

                        Print(p_fields[itr_fields_count].x1, (p_fields[itr_fields_count].y1 + 1), p_fields[itr_fields_count].string);

                    }
                    else
                    {

                        if(p_fields[itr_fields_count].active_flag == ST_FALSE)
                        {

                            Set_Font_Style(p_fields[itr_fields_count].font_style_num, p_fields[itr_fields_count].font_highlight_color, GUI_NoTxtSelectColor, ST_NULL);

                        }

                        Print(p_fields[itr_fields_count].x1, (p_fields[itr_fields_count].y1 + 1), p_fields[itr_fields_count].string);

                    }

                } break;
                case ft_ContinuousStringInput:  /* 11  0x0B */
                {
                    if(active_input_field_number == itr_fields_count)
                    {

                        shadow_type = p_fields[itr_fields_count].shadow;
                        switch(shadow_type)
                        {
                            case ST_UNDEFINED: { Set_Font_Style_Shadow_Down(p_fields[itr_fields_count].font_style_num, p_fields[itr_fields_count].font_normal_color, p_fields[itr_fields_count].font_highlight_color, ST_NULL); } break;
                            case 0:
                            default: { Set_Font_Style(p_fields[itr_fields_count].font_style_num, p_fields[itr_fields_count].font_normal_color, p_fields[itr_fields_count].font_highlight_color, ST_NULL); } break;
                            case 1: { Set_Font_Style_Shadow_Up(p_fields[itr_fields_count].font_style_num, p_fields[itr_fields_count].font_normal_color, p_fields[itr_fields_count].font_highlight_color, ST_NULL); } break;
                        }

                        Set_Highlight_Colors_On();

                        if(p_fields[itr_fields_count].fill_color != 0)
                        {
                            Fill((p_fields[itr_fields_count].x1 - 1), p_fields[itr_fields_count].y1, p_fields[itr_fields_count].x2, p_fields[itr_fields_count].y2, (uint8_t)p_fields[itr_fields_count].fill_color);
                        }

                        text_change = ST_FALSE;
                        if((GUI_EditAnimStage / 2) != GUI_EditCursorOn) { text_change = ST_TRUE; }
                        GUI_EditCursorOn = (GUI_EditAnimStage / 2);
                        GUI_EditAnimStage++;
                        if(GUI_EditAnimStage > 3) { GUI_EditAnimStage = 0; }

                        if(text_change != ST_FALSE)
                        {
                            if(GUI_EditCursorOn != 0)
                            {
                                itr_continuous_string = 0;

                                while((continuous_string[itr_continuous_string] != '\0') && ((p_fields[itr_fields_count].max_characters - 1) > itr_continuous_string))
                                {
                                    itr_continuous_string++;
                                }
                                if((p_fields[itr_fields_count].max_characters - 1) > itr_continuous_string)
                                {
                                    stu_strcat(continuous_string, GUI_EditCursor);  // "_"
                                }
                            }
                            else
                            {
                                itr_continuous_string = 0;
                                while(
                                    (continuous_string[itr_continuous_string] != '_')
                                    &&
                                    (itr_continuous_string < p_fields[itr_fields_count].max_characters)
                                )
                                {
                                    itr_continuous_string++;
                                }
                                continuous_string[itr_continuous_string] = '\0';
                            }
                        }

                        if(p_fields[itr_fields_count].marker_picture != ST_NULL)
                        {
                            Draw(p_fields[itr_fields_count].x1, p_fields[itr_fields_count].y1, p_fields[itr_fields_count].marker_picture);
                        }

                        Print((p_fields[itr_fields_count].x1 + 10), p_fields[itr_fields_count].y1, continuous_string);

                        Set_Normal_Colors_On();

                    }
                    else
                    {
                        shadow_type = p_fields[itr_fields_count].shadow;
                        switch(shadow_type)
                        {
                            case ST_UNDEFINED: { Set_Font_Style_Shadow_Down(p_fields[itr_fields_count].font_style_num, p_fields[itr_fields_count].font_normal_color, p_fields[itr_fields_count].font_highlight_color, ST_NULL); } break;
                            case 0:
                            default: { Set_Font_Style(p_fields[itr_fields_count].font_style_num, p_fields[itr_fields_count].font_normal_color, p_fields[itr_fields_count].font_highlight_color, ST_NULL); } break;
                            case 1: { Set_Font_Style_Shadow_Up(p_fields[itr_fields_count].font_style_num, p_fields[itr_fields_count].font_normal_color, p_fields[itr_fields_count].font_highlight_color, ST_NULL); } break;
                        }

                        if(p_fields[itr_fields_count].fill_color != 0)
                        {
                            Fill((p_fields[itr_fields_count].x1 - 1), p_fields[itr_fields_count].y1, p_fields[itr_fields_count].x2, p_fields[itr_fields_count].y2, (uint8_t)p_fields[itr_fields_count].fill_color);
                        }

                        Print((p_fields[itr_fields_count].x1 + 10), p_fields[itr_fields_count].y1, p_fields[itr_fields_count].string);


                    }
                } break;

            }

            if((field_box_mode != ST_FALSE) && (p_fields[itr_fields_count].type != ft_MultiHotKey))
            {

                Clipped_Line(p_fields[itr_fields_count].x1, p_fields[itr_fields_count].y1, p_fields[itr_fields_count].x2, p_fields[itr_fields_count].y1, 14);
                Clipped_Line(p_fields[itr_fields_count].x1, p_fields[itr_fields_count].y1, p_fields[itr_fields_count].x1, p_fields[itr_fields_count].y2, 14);
                Clipped_Line(p_fields[itr_fields_count].x1, p_fields[itr_fields_count].y2, p_fields[itr_fields_count].x2, p_fields[itr_fields_count].y2, 14);
                Clipped_Line(p_fields[itr_fields_count].x2, p_fields[itr_fields_count].y1, p_fields[itr_fields_count].x2, p_fields[itr_fields_count].y2, 14);

            }

        }

    }

    if((help_box_mode != 0) && (help_list_count != 0))
    {
        for(itr_fields_count = 0; itr_fields_count < help_list_count; itr_fields_count++)
        {
            itr_continuous_string = (itr_fields_count * 5);
            if(help_struct_pointer[itr_continuous_string] != ST_UNDEFINED)
            {
                Clipped_Line(help_struct_pointer[(itr_continuous_string + 1)], help_struct_pointer[(itr_continuous_string + 2)], help_struct_pointer[(itr_continuous_string + 3)], help_struct_pointer[(itr_continuous_string + 2)], 180);
                Clipped_Line(help_struct_pointer[(itr_continuous_string + 1)], help_struct_pointer[(itr_continuous_string + 2)], help_struct_pointer[(itr_continuous_string + 1)], help_struct_pointer[(itr_continuous_string + 4)], 180);
                Clipped_Line(help_struct_pointer[(itr_continuous_string + 1)], help_struct_pointer[(itr_continuous_string + 4)], help_struct_pointer[(itr_continuous_string + 3)], help_struct_pointer[(itr_continuous_string + 4)], 180);
                Clipped_Line(help_struct_pointer[(itr_continuous_string + 3)], help_struct_pointer[(itr_continuous_string + 2)], help_struct_pointer[(itr_continuous_string + 3)], help_struct_pointer[(itr_continuous_string + 4)], 180);
            }
        }
    }

    Set_Window(old_window_x1, old_window_y1, old_window_x2, old_window_y2);

}


// WZD s036p72
// ¿ Is the code here for `case ft_Grid` the same as in Scan_Input() ?
/*
up_down_flag    {0: Up, 1: Down}  ~== Down: {F,T}
*/
void Draw_Field(int16_t field_num, int16_t up_down_flag)
{
    int16_t half_vertical_spacing = 0;
    int16_t half_font_height = 0;
    int16_t screen_x = 0;
    int16_t screen_y = 0;
    int16_t field_x = 0;
    int16_t field_y = 0;
    int16_t grid_x = 0;
    int16_t grid_y = 0;

    switch(p_fields[field_num].type)
    {
        case ft_Button:                 /*  0  0x00 */
        {
            if(up_down_flag == 0)  /* up */
            {
                Reset_Animation_Frame((SAMB_ptr)p_fields[field_num].pict_seg);
                Draw(p_fields[field_num].x1, p_fields[field_num].y1, (SAMB_ptr)p_fields[field_num].pict_seg);
                Set_Font_Style(p_fields[field_num].font_style_num, p_fields[field_num].font_normal_color, ST_NULL, ST_NULL);
                half_font_height = ((Get_Font_Height() - 1) / 2);
                Print_Centered(
                    (((p_fields[field_num].x2 - p_fields[field_num].x1) / 2) + p_fields[field_num].x1),
                    (((p_fields[field_num].y2 - p_fields[field_num].y1) / 2) + p_fields[field_num].y1 - half_font_height),
                    (char *)p_fields[field_num].string
                );
            }
            else
            {
                if(p_fields[field_num].Param3 == 0)  /* FullFrames */
                {
                    Reset_Animation_Frame((SAMB_ptr)p_fields[field_num].pict_seg);
                    Draw(p_fields[field_num].x1, p_fields[field_num].y1, (SAMB_ptr)p_fields[field_num].pict_seg);
                }
                else
                {
                    Set_Animation_Frame((SAMB_ptr)p_fields[field_num].pict_seg, 1);
                }
                Draw(p_fields[field_num].x1, p_fields[field_num].y1, (SAMB_ptr)p_fields[field_num].pict_seg);
                Set_Font_Style(p_fields[field_num].font_style_num, p_fields[field_num].font_normal_color, ST_NULL, ST_NULL);
                half_font_height = ((Get_Font_Height() - 1) / 2);
                Print_Centered(
                    ((((p_fields[field_num].x2 - p_fields[field_num].x1) / 2) + p_fields[field_num].x1) + down_x),
                    ((((p_fields[field_num].y2 - p_fields[field_num].y1) / 2) + p_fields[field_num].y1 - half_font_height) + down_y),
                    (char *)p_fields[field_num].string
                );
            }
        } break;
        case ft_RadioButton:            /*  1  0x01 */
        {
            if((up_down_flag == 0) || (*p_fields[field_num].state == 1))
            {
                Reset_Animation_Frame((SAMB_ptr)p_fields[field_num].pict_seg);
                Draw(p_fields[field_num].x1, p_fields[field_num].y1, (SAMB_ptr)p_fields[field_num].pict_seg);
                Set_Font_Style(p_fields[field_num].font_style_num, p_fields[field_num].font_normal_color, ST_NULL, ST_NULL);
                half_font_height = ((Get_Font_Height() - 1) / 2);
                Print_Centered((((p_fields[field_num].x2 - p_fields[field_num].x1) / 2) + p_fields[field_num].x1), (((p_fields[field_num].y2 - p_fields[field_num].y1) / 2) + p_fields[field_num].y1 - half_font_height), (char *)p_fields[field_num].string);
            }
            else
            {
                if(p_fields[field_num].Param3 == 0)
                {
                    Reset_Animation_Frame((SAMB_ptr)p_fields[field_num].pict_seg);
                    Draw(p_fields[field_num].x1, p_fields[field_num].y1, (SAMB_ptr)p_fields[field_num].pict_seg);  /* OGBUG: redundant -- the picture is drawn again just below */
                }
                else
                {
                    Set_Animation_Frame((SAMB_ptr)p_fields[field_num].pict_seg, 1);
                }
                Draw(p_fields[field_num].x1, p_fields[field_num].y1, (SAMB_ptr)p_fields[field_num].pict_seg);
                Set_Font_Style(p_fields[field_num].font_style_num, p_fields[field_num].font_normal_color, ST_NULL, ST_NULL);
                half_font_height = ((Get_Font_Height() - 1) / 2);
                Print_Centered((((p_fields[field_num].x2 - p_fields[field_num].x1) / 2) + p_fields[field_num].x1 + down_x), (((p_fields[field_num].y2 - p_fields[field_num].y1) / 2) + p_fields[field_num].y1 + down_y - half_font_height), (char *)p_fields[field_num].string);
            }
        } break;
        case ft_LockedButton:           /*  2  0x02 */
        {
            if((*p_fields[field_num].state == 0) && (up_down_flag != 1))
            {
                Reset_Animation_Frame((SAMB_ptr)p_fields[field_num].pict_seg);
                Draw(p_fields[field_num].x1, p_fields[field_num].y1, (SAMB_ptr)p_fields[field_num].pict_seg);
                Set_Font_Style(p_fields[field_num].font_style_num, p_fields[field_num].font_normal_color, ST_NULL, ST_NULL);
                half_font_height = ((Get_Font_Height() - 1) / 2);
                Print_Centered((((p_fields[field_num].x2 - p_fields[field_num].x1) / 2) + p_fields[field_num].x1), (((p_fields[field_num].y2 - p_fields[field_num].y1) / 2) + p_fields[field_num].y1 - half_font_height), (char *)p_fields[field_num].string);
            }
            else
            {
                if(p_fields[field_num].Param3 == 0)
                {
                    Reset_Animation_Frame((SAMB_ptr)p_fields[field_num].pict_seg);
                    Draw(p_fields[field_num].x1, p_fields[field_num].y1, (SAMB_ptr)p_fields[field_num].pict_seg);  /* OGBUG: redundant -- the picture is drawn again just below */
                }
                else
                {
                    Set_Animation_Frame((SAMB_ptr)p_fields[field_num].pict_seg, 1);
                }
                Draw(p_fields[field_num].x1, p_fields[field_num].y1, (SAMB_ptr)p_fields[field_num].pict_seg);
                Set_Font_Style(p_fields[field_num].font_style_num, p_fields[field_num].font_normal_color, ST_NULL, ST_NULL);
                half_font_height = ((Get_Font_Height() - 1) / 2);
                Print_Centered((((p_fields[field_num].x2 - p_fields[field_num].x1) / 2) + p_fields[field_num].x1 + down_x), (((p_fields[field_num].y2 - p_fields[field_num].y1) / 2) + p_fields[field_num].y1 + down_y - half_font_height), (char *)p_fields[field_num].string);
            }
        } break;
        case ft_MultiButton:            /*  3  0x03 */
        {
            if(up_down_flag == 0) { *p_fields[field_num].state = -1000; }
            else { *p_fields[field_num].state = p_fields[field_num].Param1; }
            if(*p_fields[field_num].state != p_fields[field_num].Param1)
            {
                Reset_Animation_Frame((SAMB_ptr)p_fields[field_num].pict_seg);
                Draw(p_fields[field_num].x1, p_fields[field_num].y1, (SAMB_ptr)p_fields[field_num].pict_seg);
                Set_Font_Style(p_fields[field_num].font_style_num, p_fields[field_num].font_normal_color, ST_NULL, ST_NULL);
                half_font_height = ((Get_Font_Height() - 1) / 2);
                Print_Centered((((p_fields[field_num].x2 - p_fields[field_num].x1) / 2) + p_fields[field_num].x1), (((p_fields[field_num].y2 - p_fields[field_num].y1) / 2) + p_fields[field_num].y1 - half_font_height), (char *)p_fields[field_num].string);
            }
            else
            {
                if(p_fields[field_num].Param3 == 0)
                {
                    Reset_Animation_Frame((SAMB_ptr)p_fields[field_num].pict_seg);
                    Draw(p_fields[field_num].x1, p_fields[field_num].y1, (SAMB_ptr)p_fields[field_num].pict_seg);  /* OGBUG: redundant -- the picture is drawn again just below */
                }
                else
                {
                    Set_Animation_Frame((SAMB_ptr)p_fields[field_num].pict_seg, 1);
                }
                Draw(p_fields[field_num].x1, p_fields[field_num].y1, (SAMB_ptr)p_fields[field_num].pict_seg);
                Set_Font_Style(p_fields[field_num].font_style_num, p_fields[field_num].font_normal_color, ST_NULL, ST_NULL);
                half_font_height = ((Get_Font_Height() - 1) / 2);
                Print_Centered((((p_fields[field_num].x2 - p_fields[field_num].x1) / 2) + p_fields[field_num].x1 + down_x), (((p_fields[field_num].y2 - p_fields[field_num].y1) / 2) + p_fields[field_num].y1 + down_y - half_font_height), (char *)p_fields[field_num].string);
            }
        } break;

        case ft_Input:                  /*  4  0x04 */
        {

            Input_String(field_num);

        } break;

        case ft_Picture:                /*  5  0x05 */
        {
            // default
        } break;
        case ft_Scroll:                 /*  6  0x06 */
        {
            if(up_down_flag == 1) { Find_Bar_Position(field_num); }
        } break;
        case ft_HotKey:                 /*  7  0x07 */
        {
            // default
        } break;
        case ft_MultiHotKey:            /*  8  0x08 */
        {
            // default
        } break;
        case ft_ClickLink:              /*  9  0x09 */
        {

            if(up_down_flag == 1)
            {

                *p_fields[field_num].variable1 = p_fields[field_num].Param1;

            }

        } break;
        case ft_StringList:             /* 10  0x0A */
        {

            if(up_down_flag == 0)
            {

                *p_fields[field_num].variable1 = 0;

            }
            else
            {

                if(p_fields[field_num].active_flag != ST_FALSE)
                {

                    *p_fields[field_num].variable1 = p_fields[field_num].set_value;

                }

            }

            Set_Font_Style(p_fields[field_num].font_style_num, p_fields[field_num].font_normal_color, GUI_NoTxtSelectColor, ST_NULL);

            half_vertical_spacing = (Get_Font_Vertical_Spacing() / 2);

            if(half_vertical_spacing == 0) { half_vertical_spacing = 1; }

            half_font_height = Get_Font_Height();  /* asm: the full font height, in the same stack slot */

            if(*p_fields[field_num].variable1 == p_fields[field_num].set_value)
            {

                Gradient_Fill((p_fields[field_num].x1 - 1), (p_fields[field_num].y1 - half_vertical_spacing + 1), p_fields[field_num].x2, (p_fields[field_num].y1 + half_font_height + 1), p_fields[field_num].fill_type, p_fields[field_num].fill_param1, p_fields[field_num].fill_param2, p_fields[field_num].fill_param3, p_fields[field_num].fill_param4);
                Print(p_fields[field_num].x1, (p_fields[field_num].y1 + 1), p_fields[field_num].string);

            }
            else
            {

                if(p_fields[field_num].active_flag != ST_FALSE)
                {

                    Print(p_fields[field_num].x1, (p_fields[field_num].y1 + 1), p_fields[field_num].string);

                }
                else
                {

                    Set_Font_Style(p_fields[field_num].font_style_num, p_fields[field_num].font_highlight_color, GUI_NoTxtSelectColor, ST_NULL);
                    Print(p_fields[field_num].x1, (p_fields[field_num].y1 + 1), p_fields[field_num].string);
                    Set_Normal_Colors_On();
                    
                }

            }

        } break;
        case ft_ContinuousStringInput:  /* 11  0x0B */
        {
            // default
        } break;
        case ft_Grid:                   /* 12  0x0C */
        {
            if(up_down_flag == 1)  /* ¿ field up/down state: down ? */
            {
                screen_x = Pointer_X();
                screen_y = Pointer_Y();
                // ~ translate screen coordinates to field coordinates
                field_x = screen_x - p_fields[field_num].x1;  // always  0
                field_y = screen_y - p_fields[field_num].y1;  // always 20
                // ~ translate field coordinates to grid coordinates  (from pixels to squares)
                grid_x = field_x / p_fields[field_num].Param1;  // always 12  box_width
                grid_y = field_y / p_fields[field_num].Param2;  // always 10  box_height
                // ¿ same code as in Add_Grid_Field() ?
                // NO!! Here, assigning value, there assigning memory address
                // ~ access Param3/4 as an unsigned 2-byte value, treat that value as a pointer to a signed 2-byte value, dereference that pointer to assign a signed 2-byte value
                // *( (int16_t *) ( (uint16_t) p_fields[field_num].Param3 ) ) = grid_x;
                // *( (int16_t *) ( (uint16_t) p_fields[field_num].Param4 ) ) = grid_y;
                *((int64_t *)p_fields[field_num].Param3) = grid_x;
                *((int64_t *)p_fields[field_num].Param4) = grid_y;
                if(((p_fields[field_num].x2 - p_fields[field_num].x1) / p_fields[field_num].Param1) < *((int64_t *)p_fields[field_num].Param3)) { *((int64_t *)p_fields[field_num].Param3) = ((p_fields[field_num].x2 - p_fields[field_num].x1) / p_fields[field_num].Param1); }
                if(((p_fields[field_num].y2 - p_fields[field_num].y1) / p_fields[field_num].Param2) < *((int64_t *)p_fields[field_num].Param4)) { *((int64_t *)p_fields[field_num].Param4) = ((p_fields[field_num].y2 - p_fields[field_num].y1) / p_fields[field_num].Param2); }
                if(*((int64_t *)p_fields[field_num].Param3) < 0) { *((int64_t *)p_fields[field_num].Param3) = 0; }
                if(*((int64_t *)p_fields[field_num].Param4) < 0) { *((int64_t *)p_fields[field_num].Param4) = 0; }
            }
        } break;

    }

}

// WZD s036p73
void Push_Field_Down(int16_t field_num, int16_t l_mx, int16_t l_my)
{

    if( (l_mx < 0) || (l_mx >= SCREEN_WIDTH) || (l_my < 0) || (l_my >= SCREEN_HEIGHT) ) { return; }

    if(mouse_installed)
    {
        Save_Mouse_State();
        if(field_num != down_mouse_button)
        {
            if(down_mouse_button != ST_UNDEFINED)
            {
                /*
                    Redraw Previous & Draw Current
                */
                if(down_mouse_button != field_num)
                {
                    Restore_Mouse_On_Page();
                    if((p_fields[down_mouse_button].type != ft_MultiButton) || (p_fields[field_num].type == ft_MultiButton))
                    {
                        if(
                            (p_fields[down_mouse_button].type != ft_StringList)
                            ||
                            ( (p_fields[down_mouse_button].type == ft_StringList) && (p_fields[field_num].active_flag != ST_FALSE) )
                        )
                        {
                            Draw_Field(down_mouse_button, 0);
                        }
                    }
                    // @@DrawControl:
                    down_mouse_button = field_num;
                    Draw_Field(field_num, 1);
                    if(p_fields[field_num].type == ft_Input)
                    {
                        l_mx = Pointer_X();
                        l_my = Pointer_Y();
                    }
                    Save_Mouse_On_Page(l_mx, l_my);
                    Draw_Mouse_On_Page(l_mx, l_my);
                    Set_Pointer_Position(l_mx, l_my);
                }
            }
            else  /* if(down_mouse_button != ST_UNDEFINED) */
            {
                Restore_Mouse_On_Page();
                down_mouse_button = field_num;
                Draw_Field(field_num, 1);
                if(p_fields[field_num].type == ft_Input)
                {
                    l_mx = Pointer_X();
                    l_my = Pointer_Y();
                }
                Save_Mouse_On_Page(l_mx, l_my);
                Draw_Mouse_On_Page(l_mx, l_my);
                Set_Pointer_Position(l_mx, l_my);
            }
        }
        Restore_Mouse_State();
    }
    else  /* if(mouse_installed) */
    {
        Restore_Mouse_On_Page();
        Set_Page_On();
        down_mouse_button = field_num;
        Draw_Field(field_num, 1);
        down_mouse_button = ST_UNDEFINED;
        Set_Page_Off();
        Save_Mouse_On_Page(l_mx, l_my);
        Draw_Mouse_On_Page(l_mx, l_my);
        Set_Pointer_Position(l_mx, l_my);
    }

}



// WZD s036p74
/* Sets default_help_entry, the help entry Add_String_List_Field() gives a dialog's title field. */
/* OGBUG: dead code -- no caller */
void Set_Default_Help_Entry(int16_t help_entry)
{
    default_help_entry = help_entry;
}


// WZD s036p75
/* Clears default_help_entry (ST_UNDEFINED). */
/* OGBUG: dead code -- no caller */
void Clear_Default_Help_Entry(void)
{
    default_help_entry = ST_UNDEFINED;
}



// WZD s036p76
void Assign_Auto_Function(void (*auto_function)(void), uint16_t delay)
{
    function = auto_function;  // in MoG, this works, as `void (*fxnptr)(void);` ... `fxnptr = &fxn;`
    auto_active_flag = ST_TRUE;
    if( (delay <= 0) || (delay >= 10) ) { auto_function_delay = 2; }
    else { auto_function_delay = delay; }
}


// WZD s036p77
void Save_Auto_Function(void)
{
    function2 = function;
}


// WZD s036p78
void Restore_Auto_Function(void)
{
    function = function2;
    auto_active_flag = ST_TRUE;
}


// WZD s036p79
void Deactivate_Auto_Function(void)
{
    auto_active_flag = ST_FALSE;
}


// WZD s036p80
void Activate_Auto_Function(void)
{
    auto_active_flag = ST_TRUE;
}


// WZD s036p81
void Invoke_Auto_Function(void)
{
    if(auto_active_flag == ST_TRUE) { function(); }
}


// WZD s036p82
void Quick_Call_Auto_Function(void)
{
    if(auto_active_flag == ST_TRUE)
    {
        Mark_Time();
        Set_Page_Off();
        Invoke_Auto_Function();
        Refresh_Palette();
        Toggle_Pages();
        Release_Time(1);
    }
    else
    {
        Refresh_Palette();
        Toggle_Pages();
    }
}


// WZD s036p83
void Call_Auto_Function(void)
{

    if(auto_active_flag == ST_TRUE)
    {
        Mark_Time();
        Set_Page_Off();
        Invoke_Auto_Function();
        Refresh_Palette();
        Toggle_Pages();
        Release_Time(auto_function_delay);
    }
    else
    {
        Refresh_Palette();
        Toggle_Pages();
    }

}



// WZD s036p84
/* OGBUG: dead code -- no caller */
void Reset_Fields(void)
{
    Clear_Fields();
    Set_Input_Delay(1);
}


// WZD s036p85
// INPUT  void Toggle_Pages(void);
