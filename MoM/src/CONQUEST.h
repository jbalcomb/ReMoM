/*
    WIZARDS.EXE
        ovr093
*/

#ifndef WZD_O093_H
#define WZD_O093_H

#include "../../MoX/src/MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



/*
    WIZARDS.EXE  ovr093
*/

// WZD o093p01
void Resolve_Wizard_Conquest(int16_t city_owner_idx, int16_t player_idx, int16_t city_idx);

// WZD o093p02
void Play_Conquest_Flic(int16_t city_owner_idx, int16_t player_idx);

// WZD o093p03
void Draw_Conquest_Flic(void);

// WZD o093p04
void Draw_Conquest_Approach(void);

// WZD o093p05
void Load_Conquest_Zap_Anims(void);

// WZD o093p06
void Draw_Zapped_Wizard(int16_t zap_growing);

// WZD o093p07
void Draw_Zap_Strike(void);

// WZD o093p08
void Draw_Conquest_End_Pose(void);

// WZD o093p09
int16_t No_AI_Players_Alive(void);

// WZD o093p10
void Play_Win_Flic(int16_t player_idx);

// WZD o093p11
void Draw_Win_Flic(void);

// WZD o093p12
void Play_Loose_Flic(int16_t player_idx);

// WZD o093p13
void Draw_Loose_Flic(void);

// WZD o093p14
int16_t Banish_Wizard(int16_t loser_idx, int16_t winner_idx);

// WZD o093p15
void Play_Return_Flic(int16_t player_idx);

// WZD o093p16
void Draw_Return_Flic(void);



#ifdef __cplusplus
}
#endif



#endif /* WZD_O093_H */
