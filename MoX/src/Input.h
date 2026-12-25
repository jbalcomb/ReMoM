/*
    WIZARDS.EXE
        seg036
*/
#ifndef INPUT_H
#define INPUT_H

#include "MOX_KEYS.h"
#include "MOX_TYPE.h"



#define FIELD_COUNT_MAX 128



// records from HLPENTRY.LBX
// max 50 * (5 * 2) loaded into _help_entries
// sizeof 0Ah 10d
/*
TODO rename to s_HELP_ENTRY  (not sure how I got to "help field", the "help field" is just a field which happens to be be for drawing a help entry)
*/  /* CLAUDE */  /* done: renamed s_HELP_ENTRY, the asm's name (Check_Help_List: [bx+s_HELP_ENTRY.help_idx]) */  /*
MoO1, MoM, and MoO2 all look to not use a 'struct', but just access it as an array, where they just happen to know the size and offsets.

help_idx ~== help_struct_pointer[j + 0]
x1 ~== help_struct_pointer[j + 1]
y1 ~== help_struct_pointer[j + 3]
x2 ~== help_struct_pointer[j + 2]
y2 ~== help_struct_pointer[j + 4]
*/
struct s_HELP_ENTRY
{
    int16_t help_idx;  // enum HELP_TXT
    int16_t x1;
    int16_t y1;
    int16_t x2;
    int16_t y2;
};

// sizeof:  500d  (50 * sizeof(struct s_HELP_ENTRY))
struct s_HELP_LIST
{
    struct s_HELP_ENTRY help_00;
    struct s_HELP_ENTRY help_01;
    struct s_HELP_ENTRY help_02;
    struct s_HELP_ENTRY help_03;
    struct s_HELP_ENTRY help_04;
    struct s_HELP_ENTRY help_05;
    struct s_HELP_ENTRY help_06;
    struct s_HELP_ENTRY help_07;
    struct s_HELP_ENTRY help_08;
    struct s_HELP_ENTRY help_09;
    struct s_HELP_ENTRY help_10;
    struct s_HELP_ENTRY help_11;
    struct s_HELP_ENTRY help_12;
    struct s_HELP_ENTRY help_13;
    struct s_HELP_ENTRY help_14;
    struct s_HELP_ENTRY help_15;
    struct s_HELP_ENTRY help_16;
    struct s_HELP_ENTRY help_17;
    struct s_HELP_ENTRY help_18;
    struct s_HELP_ENTRY help_19;
    struct s_HELP_ENTRY help_20;
    struct s_HELP_ENTRY help_21;
    struct s_HELP_ENTRY help_22;
    struct s_HELP_ENTRY help_23;
    struct s_HELP_ENTRY help_24;
    struct s_HELP_ENTRY help_25;
    struct s_HELP_ENTRY help_26;
    struct s_HELP_ENTRY help_27;
    struct s_HELP_ENTRY help_28;
    struct s_HELP_ENTRY help_29;
    struct s_HELP_ENTRY help_30;
    struct s_HELP_ENTRY help_31;
    struct s_HELP_ENTRY help_32;
    struct s_HELP_ENTRY help_33;
    struct s_HELP_ENTRY help_34;
    struct s_HELP_ENTRY help_35;
    struct s_HELP_ENTRY help_36;
    struct s_HELP_ENTRY help_37;
    struct s_HELP_ENTRY help_38;
    struct s_HELP_ENTRY help_39;
    struct s_HELP_ENTRY help_40;
    struct s_HELP_ENTRY help_41;
    struct s_HELP_ENTRY help_42;
    struct s_HELP_ENTRY help_43;
    struct s_HELP_ENTRY help_44;
    struct s_HELP_ENTRY help_45;
    struct s_HELP_ENTRY help_46;
    struct s_HELP_ENTRY help_47;
    struct s_HELP_ENTRY help_48;
    struct s_HELP_ENTRY help_49;
};

// sizeof 0418h 1048d
struct s_HELP_DATA
{
    char title[30];
    char lbx_name[14];
    int16_t lbx_entry;
    int16_t Include_Entry;
    char help_text[1000];
};





// WZD dseg:8296                                                 ¿ BEGIN: Help - Initialized Data ?
// WZD dseg:8296                                                 BEGIN: seg036 (fields) - Initialized Data

// WZD dseg:8296
extern int16_t help_list_active;

// WZD dseg:8298
extern int16_t help_list_count;

// WZD dseg:8298                                                 ¿ END: Help - Initialized Data ?
// WZD dseg:8298                                                 END: seg036 (fields) - Initialized Data



// WZD dseg:82A6                                                 END: Fields, Input, Mouse, Keyboard
// WZD dseg:82A6



// WZD dseg:E872                                                 ¿ BEGIN: fields, intput, ... ?
// WZD dseg:E872                                                 ¿ BEGIN: Help - Uninitialized Data ?

// WZD dseg:E872
// // // extern struct s_HELP_ENTRY * help_struct_pointer;
// // extern struct s_HELP_ENTRY ** help_struct_pointer;
// extern struct s_HELP_ENTRY * help_struct_pointer;
extern struct s_HELP_ENTRY * help_struct;
extern int16_t * help_struct_pointer;


// WZD dseg:E872                                                 ¿ END: Help - Uninitialized Data ?
// ...
// ...
// ...
// WZD dseg:82A6                                                 END: Fields, Input, Mouse, Keyboard





#ifdef __cplusplus
extern "C" {
#endif
    /* C and Asm Function Prototypes */



// Interpret_Mouse_Input                          seg036     0000000C 00000F5F R F . . B T .
// UU_GUI_SetTimeOutP                             seg036     00000F90 0000001C R F . . B T .
// UU_GUI_SetTimeOutN                             seg036     00000FAC 0000001C R F . . B T .
// UU_GUI_EditStart                               seg036     00000FC8 00000010 R F . . B T .
// UU_GUI_SetClickBuffer                          seg036     00000FD8 00000031 R F . . B T .
// UU_GUI_LoadClickFile                           seg036     00001009 00000054 R F . . B T .
// UU_GUI_SaveClickFile                           seg036     0000105D 00000047 R F . . B T .
// 
// G_GUI_ClearInput                               seg036     00002EE2 0000003C R F . . B T .
// G_GUI_PressAnyKey                              seg036     00002F1E 0000018B R F . . B T .
// GUI_ProcessDirKey                              seg036     000030A9 000002C8 R F . . B T .
// Input_String                             seg036     0000339F 0000042B R F . . B T .
// Get_Input_String                             seg036     000037E1 000003C9 R F . . B T .
// Display_Input_Field                              seg036     00003BC1 000003E7 R F . . B T .
// GUI_CreateEditBox                              seg036     00003FA8 000001CF R F . . B T .
// 
// GUI_CreateImageLabel                           seg036     00004667 00000147 R F . . B T .
// UU_GUI_CreateWndImgLbl                         seg036     000047AE 000001D0 R F . . B T .
// Set_Button_Down_Offsets                        seg036     0000497E 00000011 R F . . B T .



/*
    WIZARDS.EXE seg036
    MAGIC.EXE seg034
*/

// WZD s036p01
int16_t Interpret_Mouse_Input(void);

// WZD s036p02
void Start_Click_Recording(void);

// WZD s036p03
void Start_Click_Playback(void);

// WZD s036p04
void Stop_Click_Buffer(void);

// WZD s036p05
void Allocate_Click_Buffer(int16_t count, int16_t setting);

// WZD s036p06
void Load_Click_File(char * file_name);

// WZD s036p07
void Save_Click_File(char * file_name);



// WZD s036p12
void Set_Help_List(void * help_pointer, int16_t count);

// WZD s036p13
void Deactivate_Help_List(void);

// WZD s036p14
int16_t Check_Help_List(void);

// UU_GUI_GetControlWidth                         seg036     000011C1 0000004D R F . . B T .
// UU_GUI_GetControlHeight                        seg036     0000120E 0000004E R F . . B T .
// UU_GUI_GetLastClickX                           seg036     0000125C 0000000A R F . . B T .
// UU_GUI_GetLastClickY                           seg036     00001266 0000000A R F . . B T .
// UU_GUI_GetLastClickBtns                        seg036     00001270 0000000A R F . . B T .
// Get_Mouse_Field                                seg036     0000127A 0000000A R F . . B T .

// WZD s036p15
int16_t Get_Field_Width(int16_t field_idx);

// WZD s036p16
int16_t Get_Field_Height(int16_t field_idx);

// WZD s036p17
int16_t Pressed_Mouse_X(void);

// WZD s036p18
int16_t Pressed_Mouse_Y(void);

// WZD s036p19
int16_t Pressed_Mouse_Buttons(void);

// Keyboard.c  s36p21  RP_GUI_KeyInputOnly                            seg036     00001284 00000675 R F . . B T .
// Keyboard.c  s36p22  Interpret_Keyboard_Input                       seg036     000018F9 000004AB R F . . B T .

// WZD s036p23
int16_t Find_Field_In_Direction(int16_t x_direction, int16_t y_direction, int16_t current_field_idx, int16_t pointer_x, int16_t pointer_y);

// WZD s036p24
void Move_Pointer_To_Field(int16_t field_idx);

// WZD s036p25
int16_t Scan_Field(void);

// WZD s036p26
int16_t Scan_Input(void);

// WZD s036p27
uint8_t Read_Character(void);

// WZD s036p28
void Reset_Wait_For_Input(void);

// WZD s036p29
int16_t Wait_For_Input(void);

// WZD s036p30
int16_t Move_Field_Cursor(int16_t dir_key);

// WZD s036p31
void Input_String(int16_t field_num);

// WZD s036p32
int16_t Get_Input_String(int16_t x_start, int16_t y_start, int16_t width, char * string, int16_t max_characters, int16_t fill_color, int16_t justification, int16_t cursor_type, uint8_t colors[], int16_t help);

// WZD s036p33
void Display_Input_Field(int16_t Editbox_Index, char * Local_String);

// WZD s036p34
// Input.c  Add_Input_Field()

// WZD s036p35
//...
// ...
// ...
// WZD s036p64

// WZD s036p65
void Init_Mouse_Keyboard(int16_t input_type);



// PLATFORM
// WZD s036p66
/*
    returns field_idx/num
*/
int16_t Get_Input(void);



// WZD s036p67
void Set_Input_Delay(int16_t delay);

// WZD s036p68
int16_t Get_Input_Delay(void);


// WZD s036p85
void Toggle_Pages(void);



#ifdef __cplusplus
}
#endif

#endif  /* INPUT_H */
