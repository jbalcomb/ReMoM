/*
    Cities Screen

    WIZARDS.EXE
        ovr065
    
    MoO2:
        Module: ¿ Planets/Colonies Screen ?
*/

#ifndef CITYLIST_H
#define CITYLIST_H

#include "../../MoX/src/MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



/*
    WIZARDS.EXE  ovr065
*/

// WZD o065p01
void Colony_Summary_Screen(void);

// WZD o065p02
void Draw_City_List_Reduced_Map(void);

// WZD o065p03
void Load_City_Sum_Anims(void);

// WZD o065p04
void Draw_City_Summary_Screen(void);

// WZD o065p05
// ~ MoO2 Build_Global_Colony_List_()
void Build_Global_Colony_List(void);

// WZD o065p06
void Update_Col_List(void);

// WZD o065p07
void Add_Fields__COLSUM(void);

// WZD o065p08
void Set_City_List_Count(void);


#ifdef __cplusplus
}
#endif

#endif  /* CITYLIST_H */
