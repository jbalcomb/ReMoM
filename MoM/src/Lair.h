/*
    Lair

    WIZARDS.EXE
        ovr083

BACKGRND.LBX
    LCONFIRM    lair confirm borde
    LCONFIRM    lair bottom w/butt
    LCONFIRM    lair bottom wo/but

NOTE: IDGI, but the FanDom MoM Wiki uses the term "Encounter Zone"
*/

#ifndef LAIR_H
#define LAIR_H

#include "../../MoX/src/MOX_TYPE.h"



// WZD dseg:4AB4
extern char * TBL_EZ_Names[];



#ifdef __cplusplus
extern "C" {
#endif



// WZD o083p01
int16_t Square_Has_Lair(int16_t world_x, int16_t world_y, int16_t map_plane);

// WZD o083p02
void Clear_Lair(int16_t lair_idx);

// WZD o083p03
int16_t Lair_Combat_At_Square(int16_t player_idx, int16_t wx, int16_t wy, int16_t wp);

// WZD o083p04
int16_t Lair_Combat(int16_t lair_idx, int16_t player_idx);

// WZD o083p05
int16_t Do_Lair_Confirm(int16_t lair_idx);

// WZD o083p06
/*
; composes and displays the treasure notification dialog from the passed parameters
a gold or mana reward of exactly 1 is not listed: the gold and mana tests are `> 1` (the OGBUGs in the body, Lair.c)

XREF:  Lair_Combat()
*/
void Lair_Treasure_Popup(int16_t lair_idx, int16_t window_y, int16_t item_list[], int16_t spell, int16_t hero_slot, int16_t total_rewards, int16_t reward_special_count, int16_t reward_specials[]);

// WZD o083p07
void Give_Lair_Gold_And_Mana(int16_t lair_idx, int16_t player_idx);

// WZD o083p08
void Add_Comma_Or_And(int16_t * size, int16_t count, char * list);

// WZD o083p09
char * An(char * word);

// WZD o083p10
void Generate_Lair_Treasure(int16_t player_idx, int16_t lair_idx, int16_t items[], int16_t * spell, int16_t * hero, int16_t * hero_slot, int16_t * total_rewards, int16_t * reward_special_count, int16_t reward_specials[]);

// WZD o083p11
int16_t Lair_Confirm_Popup(int16_t lair_confirm_start_x, int16_t lair_confirm_start_y, char * lair_message_box_text, SAMB_ptr lair_confirm_pict, int16_t lair_confirm_pict_x, int16_t lair_confirm_pict_y, int16_t lair_has_guardians, int16_t lair_is_node);

// WZD o083p12
void Draw_Lair_Confirm_Popup(void);

// WZD o083p13
void Give_Special_Treasure(int16_t player_idx, int16_t lair_idx, int16_t points, int16_t * reward_special_count, int16_t reward_specials[]);

// WZD o083p14
int16_t Get_Lair_Magic_Realm(int16_t lair_idx);



#ifdef __cplusplus
}
#endif

#endif  /* LAIR_H */
