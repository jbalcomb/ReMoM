/*
    City Calculations

    WIZARDS.EXE
        ovr120
        ovr142
*/

#ifndef CITYCALC_H
#define CITYCALC_H

#include "../../MoX/src/MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



enum e_KILL_TYPE
{
    kt_Normal       = 0,    // normal
    kt_Dismissed    = 1,    // dismiss  ...can be resurected or reincarnated
    kt_Disappeared  = 2     // disappear - killed by damage[2] (doom/chaos damage); banish, cracks call, disintegrate, dispel evil, holy word, petrify, unsummon
};

/* the Resource Breakdown buffer: 15 2-byte lines (City_ovr55.c Resource_Breakdown_Popup() allocates and clears this many; every CTY_*_Breakdown() zeroes this many) */
#define RESOURCE_BREAKDOWN_LINES  15

//  ; (sizeof=0x10, standard type)
struct s_FOOD_BREAKDOWN
{
    /* 0x00 */  int16_t Farmers;
    /* 0x02 */  int16_t Animists_Guild;
    /* 0x04 */  int16_t Granary;
    /* 0x06 */  int16_t Farmers_Market;
    /* 0x08 */  int16_t Foresters_Guild;
    /* 0x0A */  int16_t Wild_Game;
    /* 0x0C */  int16_t Gaias_Blessing;
    /* 0x0E */  int16_t Famine;  /* the reduction, stored as a positive amount */
    /* 0x10 */
};

//  ; (sizeof=0x16, standard type)
struct s_GOLD_BREAKDOWN
{
    /* 0x00 */  int16_t Taxes;
    /* 0x02 */  int16_t Trade_Goods;
    /* 0x04 */  int16_t Silver_Ores;
    /* 0x06 */  int16_t Gold_Ores;
    /* 0x08 */  int16_t Gems;
    /* 0x0A */  int16_t Miners_Guild;
    /* 0x0C */  int16_t Road_River_Ocean;
    /* 0x0E */  int16_t Marketplace;
    /* 0x10 */  int16_t Bank;
    /* 0x12 */  int16_t Merchants_Guild;
    /* 0x14 */  int16_t Prosperity;
    /* 0x16 */
};

//  ; (sizeof=0x14, standard type)
struct s_PRODUCTION_BREAKDOWN
{
    /* 0x00 */  int16_t Workers;
    /* 0x02 */  int16_t Farmers;
    /* 0x04 */  int16_t Terrain;
    /* 0x06 */  int16_t Sawmill;
    /* 0x08 */  int16_t Foresters_Guild;
    /* 0x0A */  int16_t Miners_Guild;
    /* 0x0C */  int16_t Mechanicians_Guild;
    /* 0x0E */  int16_t Gaias_Blessing;
    /* 0x10 */  int16_t Inspirations;
    /* 0x12 */  int16_t Cursed_Lands;  /* the reduction, stored as a positive amount */
    /* 0x14 */
};

//  ; (sizeof=0x1E, standard type)
struct s_POWER_BREAKDOWN
{
    /* 0x00 */  int16_t Fortress;
    /* 0x02 */  int16_t Townsfolk;
    /* 0x04 */  int16_t Shrine;
    /* 0x06 */  int16_t Temple;
    /* 0x08 */  int16_t Parthenon;
    /* 0x0A */  int16_t Cathedral;
    /* 0x0C */  int16_t Alchemists_Guild;
    /* 0x0E */  int16_t Wizards_Guild;
    /* 0x10 */  int16_t Mithril;
    /* 0x12 */  int16_t Adamantium;
    /* 0x14 */  int16_t Quork;
    /* 0x16 */  int16_t Crysx;
    /* 0x18 */  int16_t Miners_Guild;
    /* 0x1A */  int16_t Dark_Rituals;
    /* 0x1C */  int16_t Evil_Presence;  /* the reduction, stored as a positive amount */
    /* 0x1E */
};



/*
    WIZARDS.EXE  ovr120
*/

// WZD o120p01
void City_Calculation(int16_t city_idx);

// WZD o120p02
void Update_Players_Magic_Power(void);

// WZD o120p03
int16_t Unit_Gold_Upkeep(int16_t unit_idx);

// WZD o120p04
int16_t Player_Armies_Gold_Upkeep(int16_t player_idx);

// WZD o120p05
int16_t Player_Armies_Food_Upkeep(int16_t player_idx);

// WZD o120p06
void N_Player_Normal_Units(int16_t normal_units[]);

// WZD o120p07
void Player_Resource_Income_Total(int16_t player_idx, int16_t * gold_total, int16_t * food_total, int16_t * mana_total);

// WZD o120p08
int16_t Player_Mana_Upkeep(int16_t player_idx);

// WZD o120p09
int16_t Unit_Mana_Upkeep(int16_t unit_idx);

// WZD o120p10
int16_t Player_City_Enchantments_Upkeep(int16_t city_idx, int16_t player_idx);

// WZD o120p11
int16_t Player_Overland_Enchantments_Upkeep(int16_t player_idx);

// WZD o120p12
int16_t Units_In_Same_Place(int16_t unit_idx_1, int16_t unit_idx_2);

// WZD o120p13
void Kill_Unit(int16_t unit_idx, int16_t kill_type);

// WZD o120p14
void Sort_Bytes_Descending(int8_t * byte_array, int16_t array_length);

// WZD o120p15
void Army_At_Square(int16_t wx, int16_t wy, int16_t wp, int16_t * troop_count, int16_t troops[]);

// WZD o120p16
int16_t Player_Religion_Value(int16_t player_idx);

// WZD o120p17
void Player_Magic_Power_Distribution(int16_t * Base_Research_Income, int16_t * Base_Skill_Income, int16_t * Base_Mana_Income, int16_t player_idx);

// WZD o120p18
void Player_Magic_Power_Income_Total(int16_t * Mana, int16_t * City_Food_Surplus, int16_t * City_Gold_Balance, int16_t player_idx);

// WZD o120p19
int16_t Player_Spell_Research_Bonus(int16_t player_idx, int16_t spell_idx);

// WZD o120p20
int16_t Player_Fame(int16_t player_idx);

// WZD o120p21
int16_t Hero_Slot_Open(int16_t player_idx);

// WZD o120p22
int16_t City_Gold_Maintenance(int16_t city_idx);

// WZD o120p23
int16_t Calc_Unit_Level(int16_t unit_idx);

// WZD o120p24
int16_t Unit_Base_Level(int16_t unit_idx);

// WZD o120p25
void Evict_Unit_With_Message(int16_t unit_idx);

// WZD o120p26
void Evict_Weakest_Unit(int16_t unit_idx);



/*
    WIZARDS.EXE  ovr142
*/

// WZD o142p01
void Make_Road(int16_t wx, int16_t wy, int16_t wp);

// WZD o142p02
void Make_Road_Enchanted(int16_t wx, int16_t wy, int16_t wp);

// WZD o142p03
void o142p03_empty_function(int16_t wx, int16_t wy, int16_t wp);

// WZD o142p04
void Update_Human_City_Areas(void);

// WZD o142p05
int16_t City_N_Houses(int16_t city_idx);

// WZD o142p06
int16_t City_Terrain_Food(int16_t city_idx);

// WZD o142p07
int16_t City_Wild_Game_Food(int16_t city_idx);

// WZD o142p08
int16_t Get_Useable_City_Area(int16_t city_wx, int16_t city_wy, int16_t city_wp, int16_t *wx_array, int16_t *wy_array);

// WZD o142p09
int16_t City_Food_Production(int16_t city_idx);

// WZD o142p10
int16_t City_Max_Population(int16_t city_idx);

// WZD o142p11
int16_t City_Production_Production(int16_t city_idx);

// WZD o142p12
int16_t City_Gold_Production(int16_t city_idx);

// WZD o142p13
int16_t City_Research_Production(int16_t city_idx);

// WZD o142p14
int16_t City_Mana_Production(int16_t city_idx);

// WZD o142p15
int16_t City_Growth_Rate(int16_t city_idx);

// WZD o142p16
int16_t City_Current_Product_Cost(int16_t city_idx);

// WZD o142p17
int16_t AI_Fortress_Defense_Square(int16_t player_idx, int16_t unit_type, int16_t * wx, int16_t * wy, int16_t * wp);

// WZD o142p18
void Generate_Mercenaries(int16_t player_idx, int16_t * wx, int16_t * wy, int16_t * wp, int16_t * amount, int16_t * type, int16_t * cost, int16_t * level);

// WZD o142p19
void o142p19_dead_function(void);

// WZD o142p20
int16_t City_Min_Farmers(int16_t city_idx);

// WZD o142p21
void Apply_All_Outpost_Growth(void);

// WZD o142p22
void Record_History(void);

// WZD o142p23
int16_t Astrologer_Power(int16_t player_idx);

// WZD o142p24
int16_t Astrologer_Strength(int16_t player_idx);

// WZD o142p25
int16_t Astrologer_Research(int16_t player_idx);

// WZD o142p26
int16_t City_N_Pops_Of_Empire(int16_t player_idx);

// WZD o142p27
int16_t City_N_Rebels(int16_t city_idx);

// WZD o142p28
void Compute_Base_Square_Values(int16_t wx, int16_t wy, int16_t wp, int16_t *MaxPop, int16_t *production_bonus, int16_t *gold_bonus, int16_t *unit_cost_reduction, int16_t *gold_units, int16_t *magic_units, int16_t *have_nightshade, int16_t *have_mithril, int16_t *have_adamantium, int16_t *have_shore, int16_t *is_unexplored);

// WZD o142p29
void Reset_City_Area_Bitfields(void);

// WZD o142p30
int16_t City_Area_Square_Is_Shared(int16_t city_area_square_wx, int16_t city_area_square_wy, int16_t city_wp);

// WZD o142p31
void Remove_City_Road(int16_t wx, int16_t wy, int16_t wp);

// WZD o142p32
int16_t City_Food_Breakdown(int16_t city_idx, struct s_FOOD_BREAKDOWN * breakdown);

// WZD o142p33
int16_t City_Gold_Breakdown(int16_t city_idx, struct s_GOLD_BREAKDOWN * breakdown);

// WZD o142p34
int16_t City_Production_Breakdown(int16_t city_idx, struct s_PRODUCTION_BREAKDOWN * breakdown);

// WZD o142p35
int16_t City_Research_Breakdown(int16_t city_idx, int16_t * breakdown);

// WZD o142p36
int16_t City_Power_Breakdown(int16_t city_idx, struct s_POWER_BREAKDOWN * breakdown);



#ifdef __cplusplus
}
#endif

#endif  /* CITYCALC_H */
