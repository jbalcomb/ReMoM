/*
    Unit List Window

    WIZARDS.EXE
        ovr079
*/

#ifndef UNITLIST_H
#define UNITLIST_H

#include "../../MoX/src/MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



/*
    WIZARDS.EXE  ovr079
*/

// WZD o079p01
int16_t Unit_List_Window(int16_t unit_idx, int16_t flag, int16_t x, int16_t y);

// WZD o079p02
void Draw_Unit_List_Window(void);

// WZD o079p03
void Add_Unit_List_Window_Fields(int16_t flag);



#ifdef __cplusplus
}
#endif


#endif  /* UNITLIST_H */
