/*
    WIZARDS.EXE
        ovr160
    MAGIC.EXE
        ovr050

WZD
    Load_Screen
    Draw_Load_Screen
    Set_Load_Screen_Help_List
    Update_Loaded_Game
MGC
    Load_Screen
    Draw_Load_Screen

MoO2  Module: LOADSAVE

*/

#ifndef LOADSCR_H
#define LOADSCR_H

#ifdef __cplusplus
extern "C" {
#endif




/*
    WIZARDS.EXE  ovr051
*/

// WZD o051p01
void Init_Overland(void);

// WZD o051p02
void Pre_Init_Overland(void);



/*
    WIZARDS.EXE ovr101
*/

// WZD o101p01  [1 of 1]
void Select_Human_Player_Next_Stack(void);



/*
    WIZARDS.EXE ovr160
*/

// WZD o160p01
void Load_Screen(void);

// WZD o160p02
void Draw_Load_Screen(void);

// WZD o160p03
void Set_Load_Screen_Help_List(void);

// WZD s001p06
void Update_Loaded_Game2(void);

// WZD o160p04
void Update_Loaded_Game(void);




#ifdef __cplusplus
}
#endif

#endif  /* LOADSCR_H */
