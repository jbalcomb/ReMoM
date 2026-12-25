/*
    MAGIC.EXE
        seg004
    WIZARDS.EXE
        seg004

MoO2  Module: dos
*/
/*
    ¿ ?

    WIZARDS.EXE
        seg003
        seg004
        seg005
        seg006

*/

#ifndef DOS_H
#define DOS_H

#include "MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif
    /* C and Asm Function Prototypes */



/*
    WIZARDS.EXE  seg003
*/

// WZD dseg:71E6
extern uint32_t int24_vector;

// WZD s003p01
uint8_t Ignore_Critical_Error(void);

// WZD s003p02
int16_t Drive_Ready(int16_t drive_num);

// WZD s003p03
int16_t Current_Drive(void);

// WZD s003p04
int16_t Delete_File(char * file_name);

// WZD s003p05
int32_t LOF(char * file_name);

// WZD s003p06
uint32_t Time_Stamp(char * file_name);

// WZD s003p07
int16_t Drive_Test(int16_t drive_num);

// WZD s003p08
int16_t Current_Dir(char * dest);



/*
    WZD  seg004
*/

// WZD s004p01
int16_t DIR(char * match_string, char * found_file);

// WZD s004p02
int32_t Disk_Free(void);



/*
    WIZARDS.EXE  seg005
*/



/*
    WIZARDS.EXE  seg006
*/

// WZD s006p01
// VGA_SetTextMode()

// WZD s006p02
// DOS_QuitWithMsg()

// WZD s006p03
// UU_DOS_PrintString2()

// WZD s006p04
// RAM_GetFreeBlockSize()

// /* CLAUDE */  WZD s006p05  (not an id tag: Open_Error_Log() is defined in EXIT.c, declared in EXIT.h)
// void Open_Error_Log(void);  /* CLAUDE: no definition; see EXIT.h Open_Error_Log */

// /* CLAUDE */  WZD s006p06  (not an id tag: Close_Error_Log() is defined in EXIT.c, declared in EXIT.h)
// void Close_Error_Log(void);  /* CLAUDE: no definition; see EXIT.h Close_Error_Log */



#ifdef __cplusplus
}
#endif

#endif /* DOS_H */
