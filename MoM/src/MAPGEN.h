/*
    MAGIC.EXE
    ovr051
*/

#ifndef MAPGEN_H
#define MAPGEN_H

#include "../../MoX/src/MOX_TYPE.h"

#ifdef __cplusplus
extern "C" {
#endif



/*
    MAGIC.EXE
    ovr051
*/

// MGC o051p01
void Init_New_Game(void);

// MGC o051p02
void Set_Upper_Lair_Guardian_Count(void);

// MGC o051p03
void Extend_Islands(int16_t wp);

// MGC o051p04
void Generate_Towers(void);

// MGC o051p05
void Generate_Home_Cities(void);

// MGC o051p06
void Init_Landmasses(int16_t wp);

// MGC o051p07
void Rebalance_Node_Types(int16_t wp);

// MGC o051p08
void Generate_Climate_Terrain_Types(int16_t wp);

// MGC o051p09
void Translate_Heightmap_To_Base_Terrain_Types(int16_t wp);
void Add_Tundra(int16_t wp);

// MGC o051p10
void Generate_Landmasses(int16_t wp);

// MGC o051p11
void Generate_Nodes(void);

// MGC o051p12
void Make_Aura(int16_t power, int8_t * wx_array, int8_t * wy_array, int16_t wx, int16_t wy);

// MGC o051p13
int16_t Aura_Overlap(int16_t node_idx);

// MGC o051p14
void Set_Node_Type(int16_t power, int8_t * wx_array, int8_t * wy_array, int16_t wp, int8_t * type);

// MGC o051p15
void Build_Landmass(int16_t wp, int16_t wx, int16_t wy);

// MGC o051p16
void Generate_Lairs(void);

// MGC o051p17
void Create_Lair(int16_t lair_idx, int16_t wp, int16_t wx, int16_t wy, int16_t niu_create_lair_parameter, int16_t lair_type, int16_t budget);

// MGC o051p18
int16_t Random_Racial_Unit_Type(int16_t race_type, int16_t max_upkeep);

// MGC o051p19
void Set_Desert_Terrain_Types(void);

// MGC o051p20
void Set_Edge_Terrain_Types(void);

// MGC o051p21
void Randomize_Terrain_Types(void);

// MGC o051p22
int16_t Generate_River(int16_t wp);

// MGC o051p23
void Set_River_Terrain_Types(int16_t wp);

// MGC o051p24
void Generate_Neutral_Cities(int16_t wp);

// MGC o051p25
void Random_City_Name_By_Race_MGC(int16_t race_type, char * name);

// MGC o051p26
void Generate_Roads(int16_t wp);

// MGC o051p27
void Build_Connectivity_Graphs(int16_t wp);

// MGC o051p28
void Generate_Terrain_Specials(int16_t wp);

// MGC o051p29
int16_t Generate_Desert_Special(int16_t wp);

// MGC o051p30
int16_t Generate_Hills_Special(int16_t wp);

// MGC o051p31
int16_t Generate_Mountain_Special(int16_t wp);

// MGC o051p32
void Init_Square_Explored(void);

// MGC o051p33
void Set_Square_Explored_Bits(int16_t wp, int16_t wx, int16_t wy, int16_t bits);

// MGC o051p34
void Build_Movement_Cost_Maps(int16_t wp);

// MGC o051p35
int16_t Square_Is_Bad_River_Mouth(int16_t wx, int16_t wy, int16_t wp);

// MGC o051p36
void Draw_Advancing_Fill_Message(int16_t percent);

// MGC o051p37
void Create_Unit_MGC(int16_t unit_type, int16_t player_idx, int16_t wx, int16_t wy, int16_t wp, int16_t city_idx);

// MGC o051p38
void Animate_Oceans(void);

// MGC o051p39
int16_t Square_Is_Sailable2_MGC(int16_t wx, int16_t wy, int16_t wp);

// MGC o051p40
int16_t Square_Has_Node(int16_t wx, int16_t wy, int16_t wp);

// MGC o051p41
int16_t Square_Has_Tower(int16_t wx, int16_t wy);

// MGC o051p42
int16_t Square_Is_Forest_MGC(int16_t wx, int16_t wy, int16_t wp);

// MGC o051p43
int16_t Square_Is_River_MGC(int16_t wx, int16_t wy, int16_t wp);

// MGC o051p44
// int16_t Square_Is_River_Mouth(int16_t wx, int16_t wy, int16_t wp);
/* CLAUDE */  int16_t Square_Is_River_Mouth(int16_t wx, int16_t wy, int16_t wp);

// MGC o051p45
int16_t Square_Is_Shore(int16_t wx, int16_t wy, int16_t wp);

// MGC o051p46
int16_t Square_Is_Mountain_MGC(int16_t wx, int16_t wy, int16_t wp);

// MGC o051p47
int16_t Square_Is_Hills_MGC(int16_t wx, int16_t wy, int16_t wp);

// MGC o051p48
int16_t Square_Is_Swamp_MGC(int16_t wx, int16_t wy, int16_t wp);

// MGC o051p49
int16_t Square_Is_Desert_MGC(int16_t wx, int16_t wy, int16_t wp);

// MGC o051p50
int16_t Square_Is_Grasslands_MGC(int16_t wx, int16_t wy, int16_t wp);

// MGC o051p51
int16_t Square_Base_Food2(int16_t wx, int16_t wy, int16_t wp);

// MGC o051p52
int16_t City_Max_Population_MGC(int16_t wx, int16_t wy, int16_t wp);

// MGC o051p53
int16_t Get_Useable_City_Area_MGC(int16_t city_wx, int16_t city_wy, int16_t city_wp, int16_t * wx_array, int16_t * wy_array);

// MGC o051p54
void o051p54_empty_function(void);



/*

    MAGIC.EXE  ovr054

*/

// MGC o054p01
// WZD o151p01
int16_t Find_Shortest_Path(int16_t SrcX, int16_t SrcY, int16_t TgtX, int16_t TgtY, int16_t Wdt, int16_t Hgt, uint8_t * Map, uint8_t * Xs, uint8_t * Ys);

// MGC o054p02
// WZD o151p02
int16_t Find_Path_By_Segments(int16_t src_x, int16_t src_y, int16_t tgt_x, int16_t tgt_y, uint8_t * cost_map, uint8_t * segment_map, uint8_t * path_xs, uint8_t * path_ys, int8_t * path_costs, int16_t moves, int16_t use_straight_line);
// MGC o054p03
// WZD o151p03
int16_t Find_Shortest_Path_In_Window(int16_t src_x, int16_t src_y, int16_t tgt_x, int16_t tgt_y, uint8_t * xs, uint8_t * ys, uint8_t * cost_map);
// MGC o054p04
// WZD o151p04
int16_t Find_Segment_Route(int16_t src_x, int16_t src_y, int16_t tgt_x, int16_t tgt_y, uint8_t * xs, uint8_t * ys, uint8_t * segment_map);
// MGC o054p05
// WZD o151p05
int16_t Get_Segment_Border_Squares(int16_t src_seg_x, int16_t src_seg_y, int16_t tgt_seg_x, int16_t tgt_seg_y, int16_t * xs, int16_t * ys, uint8_t * cost_map);



/*

    MAGIC.EXE  ovr055

*/

// MGC o055p01
void Build_Connectivity_Graph(int8_t * move_map, uint8_t * result_map);



#ifdef __cplusplus
}
#endif

#endif  /* MAPGEN_H */
