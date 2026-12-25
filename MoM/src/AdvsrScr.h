/*
    Advisor Screen

    WIZARDS.EXE
        ovr076
    
*/

#ifndef ADVSRSCR_H
#define ADVSRSCR_H

#include "../../MoX/src/MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



/*
    WIZARDS.EXE  ovr076
*/

// WZD o076p01
void Advisor_Screen(int16_t advisor_idx);

// WZD o076p02
void Tax_Rate_Popup(void);

// WZD o076p03
void Historian_Screen(void);

// WZD o076p04
void Draw_Historian_Screen(void);

// WZD o076p05
void Draw_Wizard_Power_History(int16_t player_idx, int16_t last_turn, int16_t first_turn);

// WZD o076p06
void Astrologer_Screen(void);

// WZD o076p07
void Draw_Astrologer_Screen(void);

// WZD o076p08
void Cartographer_Screen(void);

// WZD o076p09
void Draw_Cartographer_Screen(void);

// WZD o076p10
void Draw_Cartographer_Map(int16_t flag);

// WZD o076p11
void Grand_Vizier_Popup(void);



#ifdef __cplusplus
}
#endif


#endif  /* ADVSRSCR_H */
