/*
    WIZARDS.EXE
        ovr094

*/
#ifndef SURVEYOR_H
#define SURVEYOR_H

#include "../../MoX/src/MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



/*
    WIZARDS.EXE  ovr094
*/

// WZD o094p01
void Surveyor_Screen(void);

// WZD o094p02
void Add_Surveyor_Screen_Fields(void);

// WZD o094p03
void Draw_Surveyor_Screen(void);

// WZD o094p04
void Draw_Surveyor_Window(void);

// WZD o094p05
void Print_Surveyor_Terrain(int16_t IDK_type, int16_t IDK_IDK);

// WZD o094p06
int16_t Get_Surveyor_Lair(int16_t wx, int16_t wy, int16_t wp);

// WZD o094p07
int16_t Get_Surveyor_Node(int16_t wx, int16_t wy, int16_t wp);

// WZD o094p08
int16_t Get_Surveyor_City(int16_t wx, int16_t wy, int16_t wp);

// WZD o094p09
void Set_Surveyor_Heading_Font(void);

// WZD o094p10
void Set_Surveyor_Body_Font(void);

// WZD o094p11
int16_t Square_Has_Adjacent_Ocean(int16_t wx, int16_t wy, int16_t wp);



#ifdef __cplusplus
}
#endif

#endif  /* SURVEYOR_H */
