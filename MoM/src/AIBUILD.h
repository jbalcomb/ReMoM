/*
    AI - Build / "Grand Vizier"

    WIZARDS.EXE
        ovr157
*/

#ifndef AIBUILD_H
#define AIBUILD_H

#include "../../MoX/src/MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



/*
    WIZARDS.EXE  ovr157
*/

// WZD o157p01
void Player_All_City_Autobuild(int16_t player_idx);

// WZD o157p02
void AI_City_Autobuild(int16_t player_idx, int16_t city_idx);

// WZD o157p03
void Neutral_City_Autobuild(int16_t city_idx);

// WZD o157p04
void AI_City_Buy_Product(int16_t player_idx, int16_t city_idx);

// WZD o157p05
void Player_City_Autobuild(int16_t city_idx);



#ifdef __cplusplus
}
#endif

#endif  /* AIBUILD_H */
