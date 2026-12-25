/*
    Production Screen

    WIZARDS.EXE
        ovr056

*/

#ifndef PRODSCR_H
#define PRODSCR_H

#include "../../MoX/src/MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



/*
    WIZARDS.EXE  ovr056
*/



// WZD o056p01
void Production_Screen(void);

// WZD o056p02
void Load_Production_Screen(void);

// WZD o056p03
void Allocate_Production_Screen_Block(void);

// WZD o056p04
void Add_Production_Screen_Fields(void);

// WZD o056p05
void Draw_Production_Screen(void);

// WZD o056p06
void Draw_Production_Screen2(void);

// WZD o056p07
void Build_Allowed_Buildings_List(int16_t bldg_idx, int16_t * allows_list_count, int16_t allows_list[]);

// WZD o056p08
void Calculate_Building_Array(int16_t city_idx, int16_t * total_count, int16_t * depr_count, int16_t * unit_count, int16_t product_array[]);

// WZD o056p09
int16_t City_Has_Terrain_Requisite(int16_t city_idx, int16_t btp_idx);

// WZD o056p10
int16_t City_Production_Cost(int16_t production_idx, int16_t city_idx);

// WZD o056p11
int16_t City_N_Turns_To_Produce(int16_t production_cost, int16_t city_idx);

// WZD o056p12
int16_t City_Race_Can_Unlock_Building(int16_t uu_allowed_by_bldg_idx, int16_t building);



#ifdef __cplusplus
}
#endif



#endif /* PRODSCR_H */
