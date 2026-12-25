/*
    Mirror Screen

    WIZARDS.EXE
        ovr074
*/

#ifndef WIZVIEW_H
#define WIZVIEW_H

#include "../../MoX/src/MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



/*
    WIZARDS.EXE  ovr074
*/

// WZD o074p01
void Mirror_Screen(int16_t player_idx, int16_t OL, int16_t OT, int16_t OR, int16_t OB);

// WZD o074p02
void Draw_Mirror_Screen(void);

// WZD o074p03
void Load_Mirror_Screen(void);


#ifdef __cplusplus
}
#endif


#endif  /* WIZVIEW_H */
