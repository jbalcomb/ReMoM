/*
    ¿ ~== City (Screen) Util / Misc ?

    WIZARDS.EXE
        ovr055

*/

#ifndef CITYOVR55_H
#define CITYOVR55_H

#include "../../MoX/src/MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



/*
    WIZARDS.EXE  ovr055
*/



// WZD o055p01
void Enemy_City_Screen(void);

// WZD o055p02
void Draw_Enemy_City_Screen(void);

// WZD o055p03
void Load_Enemy_City_Screen(void);

// WZD o055p04
void Draw_Cityscape_Building_Name(int16_t scanned_field, int16_t x_start, int16_t owner_idx);

// WZD o055p05
int16_t Make_New_City(void);

// WZD o055p06
void Change_City_Ownership(int16_t city_idx, int16_t player_idx);

// WZD o055p07
void Apply_Damage_To_City(int16_t city_idx, int16_t population_lost, int16_t bldg_chance, int16_t bldg_list[]);

// WZD o055p08
void Destroy_City(int16_t city_idx);

// WZD o055p09
void Print_City_Enchantment_List(int16_t start_x, int16_t start_y, int16_t * city_enchantment_list, int16_t * city_enchantment_owner_list, int16_t city_enchantment_list_count);

// WZD o055p10
void Turn_Off_City_Enchantment(int16_t city_idx, int16_t ench_idx);

// WZD o055p11
int16_t City_Nth_Built_Building(int16_t city_idx, int16_t nth);

// WZD o055p12
int16_t Remove_Building(int16_t bldg_idx, int16_t city_idx);

// WZD o055p13
int16_t Sell_City_Building(int16_t bldg_idx, int16_t city_idx, int16_t gold_amount);

// WZD o055p14
int16_t City_Building_Can_Be_Sold(int16_t bldg_idx, int16_t city_idx, int16_t * reqd_bldg_idx);

// WZD o055p15
int16_t City_Building_Not_Needed_For_Product(int16_t city_idx, int16_t bldg_idx);

// WZD o055p16
void Check_City_Production(int16_t city_idx);

// WZD o055p17
void Cancel_City_Production(int16_t city_idx);

// WZD o055p18
int16_t Building_Worth(int16_t bldg_idx, int16_t city_idx);

// WZD o055p19
int16_t Player_Can_Afford_Production(int16_t player_idx, int16_t city_idx);

// WZD o055p20
void City_Buy_Outright(int16_t player_idx, int16_t city_idx);

// WZD o055p21
int16_t City_Cost_To_Buy_Product(int16_t city_idx);

// WZD o055p22
void Add_City_Resource_Window_Fields(int16_t city_idx, int16_t xstart, int16_t ystart);

// WZD o055p23
void Draw_City_Resource_Icons(int16_t city_idx, int16_t xstart, int16_t ystart);

// WZD o055p24
void Draw_Resource_Icons(int16_t * xstart, int16_t ystart, int16_t total_amount, int16_t group_amount, SAMB_ptr big_icon_pict, SAMB_ptr lil_icon_pict);

// WZD o055p25
void Draw_City_Production_Coins(int16_t city_idx);

// WZD o055p26
void Build_City_Enchantment_List(int16_t city_idx, int16_t city_enchantment_list[], int16_t city_enchantment_owner_list[], int16_t * city_enchantment_list_count);

// WZD o055p27
void Do_Build_City_Enchantment_List(void);

// WZD o055p28
void Draw_City_Enchantments(int16_t xstart, int16_t ystart);

// WZD o055p29
void Add_City_Enchantment_Fields(int16_t xstart, int16_t ystart);

// WZD o055p30
void Draw_City_Population_Row(int16_t city_idx, int16_t xstart, int16_t ystart);

// WZD o055p31
void Add_Job_Fields(int16_t city_idx, int16_t xstart, int16_t ystart);

// WZD o055p32
void Get_City_Garrison_Picture_Coords(int16_t stack_idx, int16_t * x1, int16_t * y1, int16_t * x2, int16_t * y2);

// WZD o055p33
void Clear_Removed_Buildings(void);

// WZD o055p34
void Add_Player_Gold(int16_t player_idx, int16_t gold_amount);

// WZD o055p35
void Add_Player_Mana(int16_t player_idx, int16_t mana);

// WZD o055p36
int16_t Get_City_Enchantment_Help(int16_t city_enchantment_idx);

// WZD o055p37
void Make_Possessive(char * string);

/* the Resource Window shows at most this many lines; Building Maintenance pages by this many (hotkey M, More) */
#define RESOURCE_WINDOW_MAX_LINES  17

// WZD o055p38
void Resource_Breakdown_Popup(int16_t resource_id);

// WZD o055p39
void Draw_Resource_Breakdown_Popup(void);

// WZD o055p40
int16_t Draw_Tens_And_Ones_Icons(int16_t x, int16_t y, int16_t value, SAMB_ptr ones_icon_seg, SAMB_ptr tens_icon_seg);



#ifdef __cplusplus
}
#endif



#endif /* CITYOVR55_H */
