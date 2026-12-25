/*
    Terrain
    Terrain Types
    Terrain Type Attributes


    WIZARDS.EXE
        ovr161
    
*/

#ifndef TERRAIN_H
#define TERRAIN_H

#include "../../MoX/src/MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif


/*
IDK
mixed-use bitfield
4-bit value
4 bits
*/
enum e_Terrain_Specials
{
    ts_NONE           =   0,
    ts_Iron           =   1,
    ts_Coal           =   2,
    ts_Silver         =   3,
    ts_Gold           =   4,
    ts_Gems           =   5,
    ts_Mithril        =   6,    /* "TERRAIN SPECIAL ... Mithril Ore" */
    ts_Adamantium     =   7,    /* "TERRAIN SPECIAL ... Adamantium"  */
    ts_QuorkCrystals  =   8,
    ts_CrysxCrystals  =   9,
    ts_HuntersLodge   =  16,    /* 0x10 */
    ts_Unknown_20     =  32,    /* 0x20  DEDU was corruption, <v.131? */
    /* CLAUDE */  /* open: nothing in ReMoM reads or writes 0x20 */
    ts_Wild_Game      =  64,    /* 0x40 */
    ts_Nightshade     = 128     /* 0x80 */
};

#define TS_NONE             0  // 0000
#define TS_IRON             1  // 0001
#define TS_COAL             2  // 0020
#define TS_SILVER           3  // 0011
#define TS_GOLD             4  // 0100
#define TS_GEMS             5  // 0101
#define TS_MITHRIL          6  // 0110
#define TS_ADAMANTIUM       7  // 0111
#define TS_QUORK            8  // 1000
#define TS_CRYSX            9  // 1001
#define TS_HUNTERSLODGE  0x10  // 0001
#define TS_UNKNOWN_20H   0x20  // 0010  DEDU was corruption?
/* CLAUDE */  /* see ts_Unknown_20 */
#define TS_WILDGAME      0x40  // 0100
#define TS_NIGHTSHADE    0x80  // 1000


/*
    Map Square Flags
        used for _map_square_flags[]

Meh. I put stuff in MoX_DEF.H that is meant to have access to this.
*/
// 0x01
// 0x02
// 0x04
#define MSF_ROAD        0x08
#define MSF_EROAD       0x10
#define MSF_CORRUPTION  0x20
#define MSF_UNKNOWN_40H 0x40    // wild game?
#define TF_NoRoad80     0x80    // ~== -1 ST_UNDEFINED



// WZD o161p01
void Clear_Square_Corruption(int16_t wx, int16_t wy, int16_t wp);

// WZD o161p02
int16_t Square_Is_Node(int16_t wx, int16_t wy, int16_t wp);

// WZD o161p03
int16_t Square_Food2(int16_t wx, int16_t wy, int16_t wp);

// WZD o161p04
int16_t Square_Production_Bonus(int16_t wx, int16_t wy, int16_t wp, int16_t have_gaias_blessing);

// WZD o161p05
int16_t Square_Gold_Bonus(int16_t wx, int16_t wy, int16_t wp);

// WZD o161p06
int16_t City_Road_Trade_Bonus(int16_t city_idx);

// WZD o161p07
int16_t Square_Is_River(int16_t wx, int16_t wy, int16_t wp);

// WZD o161p08
int16_t Square_Gold_Income(int16_t wx, int16_t wy, int16_t wp, int16_t have_miners_guild, int16_t are_dwarf);

// WZD o161p09
int16_t Square_Silver_Gold_Income(int16_t wx, int16_t wy, int16_t wp, int16_t have_miners_guild, int16_t are_dwarves);

// WZD o161p10
int16_t Square_Gold_Ore_Gold_Income(int16_t wx, int16_t wy, int16_t wp, int16_t have_miners_guild, int16_t are_dwarves);

// WZD o161p11
int16_t Square_Gems_Gold_Income(int16_t wx, int16_t wy, int16_t wp, int16_t have_miners_guild, int16_t are_dwarves);

// WZD o161p12
int16_t Square_Magic_Power(int16_t wx, int16_t wy, int16_t wp, int16_t have_miners_guild, int16_t are_dwarf);

// WZD o161p13
int16_t Square_Mithril_Power(int16_t wx, int16_t wy, int16_t wp, int16_t have_minersguild, int16_t are_dwarves);

// WZD o161p14
int16_t Square_Adamantium_Power(int16_t wx, int16_t wy, int16_t wp, int16_t have_minersguild, int16_t are_dwarves);

// WZD o161p15
int16_t Square_Quork_Power(int16_t wx, int16_t wy, int16_t wp, int16_t have_miners_guild, int16_t are_dwarves);

// WZD o161p16
int16_t Square_Crysx_Power(int16_t wx, int16_t wy, int16_t wp, int16_t have_miners_guild, int16_t are_dwarves);

// WZD o161p17
int16_t Square_Has_Mithril(int16_t wx, int16_t wy, int16_t wp);

// WZD o161p18
int16_t Square_Has_Adamantium(int16_t wx, int16_t wy, int16_t wp);

// WZD o161p19
int16_t Square_Unit_Cost_Reduction(int16_t wx, int16_t wy, int16_t wp, int16_t have_minersguild, int16_t are_dwarves);

// WZD o161p20
int16_t City_Best_Weapon(int16_t city_idx);

// WZD o161p21
int16_t Turns_To_Build_Road(int16_t wx, int16_t wy, int16_t wp);

// WZD o161p22
int16_t Square_Terrain_Cost(int16_t wx, int16_t wy, int16_t wp);

// WZD o161p23
int16_t Square_Is_Shoreline(int16_t wx, int16_t wy, int16_t wp);

// WZD o161p24
int16_t Square_Is_Forest(int16_t wx, int16_t wy, int16_t wp);

// WZD o161p25
int16_t Square_Is_Sailable(int16_t wx, int16_t wy, int16_t wp);

// WZD o161p26
int16_t Square_Is_Ocean(int16_t wx, int16_t wy, int16_t wp);

// WZD o161p27
int16_t Square_Is_Embarkable(int16_t wx, int16_t wy, int16_t wp);

// WZD o161p28
int16_t Square_Building_Terrain_Type(int16_t wx, int16_t wy, int16_t wp);

// WZD o161p29
int16_t Square_Is_Hills(int16_t wx, int16_t wy, int16_t wp);

// WZD o161p30
int16_t Square_Is_Mountain(int16_t wx, int16_t wy, int16_t wp);

// WZD o161p31
int16_t Square_Is_Desert(int16_t wx, int16_t wy, int16_t wp);

// WZD o161p32
int16_t Square_Is_Tundra(int16_t wx, int16_t wy, int16_t wp);

// WZD o161p33
int16_t Square_Is_Swamp(int16_t wx, int16_t wy, int16_t wp);

// WZD o161p34
int16_t Square_Is_Grasslands(int16_t wx, int16_t wy, int16_t wp);

// WZD o161p35
int16_t Square_Is_Volcano(int16_t wx, int16_t wy, int16_t wp);

// WZD o161p36
int16_t Square_Has_Corruption(int16_t wx, int16_t wy, int16_t wp);

// WZD o161p37
// int16_t o161p37_dead_function(int16_t wx, int16_t wy, int16_t wp);

// WZD o161p38
void Update_City_Nightshades(void);

// WZD o161p39
int16_t Square_Is_Land(int16_t wx, int16_t wy, int16_t wp);

// WZD o161p40
int16_t Square_Is_Water(int16_t wx, int16_t wy, int16_t wp);

// /* CLAUDE */  WZD o161p41  (not an id tag: defined in Terrain.c, no callers)
// int16_t Square_Gold_Bonus2(int16_t wx, int16_t wy, int16_t wp);



#ifdef __cplusplus
}
#endif

#endif  /* TERRAIN_H */
