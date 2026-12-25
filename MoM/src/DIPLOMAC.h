/*
    Diplomacy

    WIZARDS.EXE
        ovr084  DIP-SCRN
        ovr085  ¿ ?
        ovr086  ¿ ?
        ovr087  ¿ ?
        ovr088  ¿ ?

MoO2
    Module: DIPLODEF
    Module: DIP-SCRN
    Module: DIPLOMAC
*/

#ifndef DIPLOMAC_H
#define DIPLOMAC_H

#include "../../MoX/src/MOX_TYPE.h"






// WZD dseg:C308                                                 BEGIN:  ovr084 - Uninitialized Data

// WZD dseg:C3FE
extern int16_t m_diplomac_player_idx;

// WZD dseg:C404                                                 END:  ovr086 - Uninitialized Data



#ifdef __cplusplus
extern "C" {
#endif



/*
    WIZARDS.EXE  ovr084
*/

// WZD o084p01
int16_t Diplomacy_Screen(void);

// WZD o084p02
// static void Draw_Diplomacy_Statement(void);

// WZD o084p01
// int16_t Add_Statement_Incentive(int16_t spell_idx, int16_t gold);

// WZD o084p02
// sub_6ED5D()

// WZD o084p03
// static void IDK_Diplo_Scrn(void);

// WZD o084p04
// static void Diplomacy_Propose_Treaty(void);

// WZD o084p05
// static int16_t Diplomacy_Choose_Other_Wizard(int16_t break_alliance);

// WZD o084p06
// static void IDK_Diplo_Response(int16_t diplomatic_order, int16_t IDK2);

// WZD o084p07
// static int16_t Diplomacy_Need_Better_Offer(int16_t diplomacy_test_result);

// WZD o084p08
// static void _sub_6F90E_Draw(void);

// WZD o084p09
// static void Diplomacy_Break_Treaty(void);

// WZD o084p10
// static void Start_Diplomacy_Music(int16_t IDK);

// WZD o084p11
// static void IDK_DiplAnim_s6FDA1(void);

// WZD o084p12
// static void Load_Diplomacy_Screen(void);

// WZD o084p13
// static void Load_Diplomacy_Pictures(void);

// WZD o084p14
// static void IDK_DiplEyes_s7028D(void);

// WZD o084p15
// static void IDK_Dipl_Draw_s702E6(void);

// WZD o084p16
// sub_7038D()

// WZD o084p17
// static int16_t DIPL_GetInvasionStr(int16_t player1, int16_t player2, int32_t * value1, int32_t * value2);



/*
    WIZARDS.EXE  ovr085
*/

// WZD o085p01
static void Get_Diplomacy_Greeting(void);

// WZD o085p02
void Diplomacy_Growth(void);

// WZD o085p03
// static int16_t Check_Alliance_Conflict(void);

// WZD o085p04
// static int16_t Diplomacy_Test(int16_t type_modifier, int16_t type);

// WZD o085p05
// static int16_t DIPL_LowestInterest(void);

// WZD o085p06
// static void Limit_Treaty_Modifiers(void);

// WZD o085p07
// static void WIZ_DIPL_TeachSpell(int16_t player_idx, int16_t spell_idx);

// WZD o085p08
void Eliminate_NPC_Treaty_Conflicts(void);

// WZD o085p09
// static void Start_Treaty(int16_t player1, int16_t player2, int16_t type);;

// WZD o085p10
// static void Declare_Peace(int16_t player1, int16_t player2);

// WZD o085p11
// static void Adjust_Diplomat_Modifiers(int16_t player1, int16_t player2);

// WZD o085p12
void Change_Relations(int16_t value, int16_t attacker_idx, int16_t defender_idx, int16_t type, int16_t city_idx, int16_t spell_idx);

// WZD o085p13
void Declare_War(int16_t attacker_idx, int16_t defender_idx);

// WZD o085p14
void Break_Treaties(int16_t attacker_idx, int16_t defender_idx);

// WZD o085p15
// static int16_t Get_Exchange_Spell_List(int16_t player1, int16_t player2, int16_t min_value);

// WZD o085p16
// static void Diplomacy_Offer_Gift(void)

// WZD o085p17
// static void Diplomacy_Exchange_Technology(void);

// WZD o085p18
// static int16_t Diplomacy_Choose_Other_Wizard(int16_t break_alliance);



/*
    WIZARDS.EXE  ovr086
*/

// WZD o086p01
// static void Npc_Diplomacy_Screen(void);

// WZD o086p02
int16_t NPC_To_NPC_Treaty_Negotiations(void);

// WZD o086p03
// static int16_t Get_Human_Treaty_Choice(void);

// WZD o086p04
// DIPL_sub_72DB6_Draw()

// WZD o086p05
// static void IDK_DIPLOMSG_s732D9(int16_t IDK, int16_t player_idx);



/*
    WIZARDS.EXE  ovr087
*/

// WZD o087p01
void Determine_First_Contacts(void);

// WZD o087p02
void Determine_Diplomacy_Messages(void);

// WZD o087p03
void NPC_Declarations_Of_War(int16_t Player_1, int16_t Player_2);

// WZD o087p04
void Break_Treaty_Or_Declare_War(int16_t Player_1, int16_t Player_2);

// WZD o087p05
void Required_Alliances(int16_t target_player_idx);

// WZD o087p06
void Resolve_Delayed_Diplomacy_Orders(void);

// WZD o087p07
void NPC_Border_Warnings(int16_t player1, int16_t player2);

// WZD o087p08
void Decrease_Peace_Duration(void);

// WZD o087p09
void End_Of_Turn_Diplomacy_Adjustments(void);




/*
    WIZARDS.EXE  ovr088
*/

// WZD o088p01
void Determine_Good_Message(int16_t player1_idx, int16_t player2_idx);

// WZD o088p02
void Determine_Bad_Message(int16_t player_idx);

// WZD o088p03
void Modifier_Diplomacy_Adjustments(void);

// WZD o088p04
int16_t o088p04_empty_function(int16_t player);

// /* CLAUDE */  WZD o088p05  (not an id tag: defined and declared file-local in DIPLOMAC.c, no caller)
// sub_74E38()  Fleet_Comparison()

// /* CLAUDE */  WZD o088p06  (not an id tag: defined and declared file-local in DIPLOMAC.c, no caller)
// sub_74F4A()  Population_Comparison()



#ifdef __cplusplus
}
#endif


#endif  /* DIPLOMAC_H */
