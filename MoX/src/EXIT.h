/*
    WIZARDS.EXE
        seg005
        seg006
    MoO2:
        Module: exit
*/

#ifndef EXIT_H
#define EXIT_H

#include "MOX_TYPE.h"

#ifdef __cplusplus
extern "C" {
#endif



/*
    WIZARDS.EXE  seg005
*/

// WZD s005p01
void Exit_With_Size(void);

// WZD s005p02
void Exit_With_Message(char * string);

// WZD s005p03
void Exit_With_Value(int16_t value);

// WZD s005p04
/* EOG_HACK */  // DONT  void Execute_Program(char * exe, char * arg0, char * arg1, char * arg2);
void Execute_Program(char * exe_name, char * argv0, char * argv1, char * argv2);

// WZD s005p05
void Update_Worst_Free(void);

// WZD s005p06
void Exit_With_Text_Screen(char * file_name);

// WZD s005p07
void Print_Text_Mode(int16_t column, int16_t row, int16_t foreground_color, int16_t background_color, char * text);



/*
    WIZARDS.EXE  seg006
*/

// WZD s006p01
void Reset_Video(void);

// WZD s006p02
void Dos_Exit_With_Message(char * string);

// WZD s006p03
void Dos_Print_Message(char * string);

// WZD s006p04
uint16_t Dos_Free(void);

// WZD s006p05
void Open_Error_Log(void);

// WZD s006p06
void Close_Error_Log(void);
/*

; In MoO1
; this is closing ERRROR.LOG

*/
// ; int __far Close_Error_Log(void)
// proc Close_Error_Log far
// push    es
// push    ds
// push    si
// push    di
// pop     di
// pop     si
// pop     ds
// pop     es
// retf
// endp Close_Error_Log


#ifdef __cplusplus
}
#endif

#endif  /* EXIT_H */
