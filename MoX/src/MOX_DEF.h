#ifndef MOX_DEF_H
#define MOX_DEF_H

#include "MOM_DAT.h"
#include "MOX_BASE.h"
#include "MOX_UPD.h"
#include "Video.h"



/*
    LBX Entry File Signature / Magic Number
*/
#define SNDMAGSIG 0xDEAF
#define SNDVOCMAGSIG 0xDEAD



#define VIDEO_MODE_MODE_Y
// #define VIDEO_MODE_MODE_Y_2x
// #define VIDEO_MODE_MODE_Y_2x_XBGR
#define VIDEO_MODE       3  // vm_Mode_Y
// #define VIDEO_MODE       5  // vm_Mode_Y_2x
// #define VIDEO_MODE       6  // vm_Mode_Y_2x_XBGR



// // #define _TOGGLE_PAGES_  Toggle_Pages_Effect
// // #define _TOGGLE_PAGES  Toggle_Pages2
// #define TOGGLE_PAGES  Toggle_Pages_Effect



#define MOUSE_BUTTON_LEFT   1
#define MOUSE_BUTTON_RIGHT  2

#define INVALID_FIELD       -1000



// Define macro to swap two numbers
// #define SWAP(x, y, temp) temp = x; x = y; y = temp;  ... macro expansion(temp = x; x = y; y = temp;)
// x = x + y - ( y = x );
// #define SWAP(x, y, T) do { T SWAP = x; x = y; y = SWAP; } while(0)  ...  invoke: SWAP(a, b, int);
// 'Graphics Gems'
#define SWAP(x, y) (x ^= y ^= x ^= y)  // ... UB!!  Sequence Point Violation
// temp = x2; x2 = x1; x1 = temp;
// temp = y2; y2 = y1; y1 = temp;
#define SWAP_X() (temp = x2; x2 = x1; x1 = temp;)
#define SWAP_Y() (temp = y2; y2 = y1; y1 = temp;)
#define SWAP_SHORT(_v1_,_v2_,_t_) ((_t_) = (_v2_); (_v2_) = (_v1_); (_v1_) = (_t_);)

#define TOGGLE(_value_)  ( ( _value_ = (1 - (_value_)) ) )


#define UPPERCASE(_character_) do { if(((_character_) > 96) && ((_character_) < 123) ) { (_character_) -= 32; } } while(0)


/*
bit position of a single-bit mask; constant-folds, so it costs nothing at runtime

Yes — for an exact power of two you can fold the position out at compile time. The standard branchless log2:
Verified: all 32 single-bit masks round-trip, and it's a genuine constant expression — the compiler accepted it as a case label and as an array-size guard, both of which reject anything non-constant.
e.g.,
    BIT_POS(UE_HEROISM) → 24, BIT_POS(UE_FLIGHT) → 17, BIT_POS(UE_SPELL_LOCK) → 14.

*/
#define BIT_POS(_m_)  (                 \
    (((_m_) & 0xFFFF0000UL) ? 16 : 0) | \
    (((_m_) & 0xFF00FF00UL) ?  8 : 0) | \
    (((_m_) & 0xF0F0F0F0UL) ?  4 : 0) | \
    (((_m_) & 0xCCCCCCCCUL) ?  2 : 0) | \
    (((_m_) & 0xAAAAAAAAUL) ?  1 : 0) )

/*
#define MIN(a, b) (((a) <= (b)) ? (a) : (b))
#define MIN(a, b) (((a) <  (b)) ? (a) : (b))
...JL vs. JLE...
...JL would take b when a is equal to b
...that does not *feel* logical

*/
/*
1oom  (ReMoO1)
C:\STU\developp\1oom\src\comp.h
¿ ADDSATT(), SUBSATT(), SUBSAT0() ?

Eh?
    Min(), Max(), Clamp()
    SetMin(), SetMax(), SetRange()
*/
/*
#define ABS(x) (((x) < 0) ? -(x) : (x))
https://wiki.sei.cmu.edu/confluence/display/c/PRE12-C.+Do+not+define+unsafe+macros
*/
#define AbsVal(_val_) ( (_val_) < 0 ? (-(_val_)) : (_val_) )
#ifndef ABS
#define ABS(x) (((x) < 0) ? -(x) : (x))
#endif
#ifndef MIN
#define MIN(a, b)           ( ((a) <= (b)) ? (a) : (b) )
// #define MIN(a, b) (((a) <  (b)) ? (a) : (b))
#endif
#ifndef MAX
#define MAX(a, b)           ( ((a) >= (b)) ? (a) : (b) )
#endif
#ifndef IS_EVEN
#define IS_EVEN(_number_)   ( ((_number_) % 2 == 0) )
#endif
#ifndef IS_ODD
#define IS_ODD(_number_)    ( ((_number_) % 2 == 1) )
#endif
#ifndef SETABS
#define SETABS(x) do { if((x) < 0) { (x) = -(x); } } while(0)
#endif
#ifndef SETMIN
#define SETMIN(a, b) do { if((b) > (a)) { (a) = (b); } } while(0)
// #define SETMIN(a, b) do { if((a) < (b)) { (a) = (b); } } while(0)
#endif
#ifndef SETMAX
#define SETMAX(a, b) do { if((b) < (a)) { (a) = (b); } } while(0)
#endif
#ifndef SETRANGE
#define SETRANGE(a, b, c) do { if(((c) <= (b)) || ((b) > (a))) { (a) = (b); } else if((c) < (a)) { (a) = (c); } } while(0)
#endif
// e.g., _CITIES[itr].size = ((_CITIES[itr].population + 3) / 4);
#ifndef BUCKET
#define BUCKET(_value_, _size_) do { (((_value_) + ((_size_) - 1)) / (_size_) )} while(0)
#endif
// `1oom`
#define ADDSATT(_v_, _n_, _top_) do { int _t_; _t_ = (_v_) + (_n_); SETMIN(_t_, (_top_)); (_v_) = _t_; } while(0)
#define SUBSATT(_v_, _n_, _bot_) do { int _t_; _t_ = (_v_) - (_n_); SETMAX(_t_, (_bot_)); (_v_) = _t_; } while(0)
#define SUBSAT0(_v_, _n_) SUBSATT(_v_, _n_, 0)
#define TBLLEN(_t_) (sizeof((_t_)) / sizeof((_t_)[0]))

#define CLIPPED()  (x2 < screen_window_x1 || x1 > screen_window_x2 || y2 < screen_window_y1 || y1 > screen_window_y2)

/* CLAUDE */  /* the four TODO lines below: ABS() is defined above; nothing needs sgn() so far */
// TODO  // ¿ Fastest Possible Intel-CPU Absolute Value *Function* ?
// TODO  #define ABS(x)  ( x = (x >= 0) ? x : -x );
// TODO  /* CLAUDE */  /* see above */
// TODO  #define sgn(x)  ( (x < 0) ? -1 : ((x > 0) ? 1 : 0) )    /* macro to return the sign of a number */


/*
    Distance Calculations

orthogonal movement
diagonal
cardinal direction

Euclidean Distance
sqrt((x * x) + (y * y))
most well known method
this can cause issues later on

Manhattan Distance      AKA "taxicab distance" or "L1 distance"
|x1 - x2| + |y1 - y2|
more often use in 2D games, as it doesn't suffer from the issues that Euclidean distance does
notable difference Manhattan distance treats diagonal moves as being twice as expensive as a move in a cardinal direction

Chebyshev Distance

the Moore neighborhood

https://iq.opengenus.org/euclidean-vs-manhattan-vs-chebyshev-distance/

https://chris3606.github.io/GoRogue/articles/grid_components/measuring-distance.html
*/
#define DIST(_x1_,_x2_,_y1_,_y2_)               ( abs( ( (_x1_) - (_x2_) ) ) + abs( ( (_y1_) - (_y2_) ) ) )
#define ABS_DIST(_x1_,_x2_,_y1_,_y2_)           ( abs( ( (_x1_) - (_x2_) ) ) + abs( ( (_y1_) - (_y2_) ) ) )
#define MANHATTAN_DISTANCE(_x1_,_x2_,_y1_,_y2_) ( abs( ( (_x1_) - (_x2_) ) ) + abs( ( (_y1_) - (_y2_) ) ) )



/*
    Macros to translate coordinates from/to 'Movement Map', 'World Map', 'Reduced Map'
        ...
        ¿ including main_map_grid ?
        ¿ including reduced_map_grid ?
    
    MMAPX2WMAPX vs. MMX2WMX vs. MX2WX
    MMAPY2WMAPY vs. MMY2WMY vs. MY2WY
    ¿ congnitive effort to visually differentiate between MMAP, WMAP, RMAP, given the one character difference ?
    ¿ congnitive effort to eschew 'mx' as 'Mouse X', given the generally accepted practice in the industry ?
    ¿ lazy cunts and thier retarded concern for typing less characters ?

*/
#define MMAPX2WMAPX(_mmap_x_) { ( (_map_x + _main_map_grid_x) / WORLD_WIDTH ) }
#define MMAPY2WMAPY(_mmap_y_) { ( (_map_y + _main_map_grid_y) / WORLD_HEIGHT ) }
#define MMX2WMX(_mmx_) { ( (_map_x + _main_map_grid_x) / WORLD_WIDTH  ) }
#define MMY2WMY(_mmy_) { ( (_map_y + _main_map_grid_y) / WORLD_HEIGHT  ) }
#define MX2WX(_mx_) { ( (_map_x + _main_map_grid_x) / WORLD_WIDTH  ) }
#define MY2WY(_my_) { ( (_map_y + _main_map_grid_y) / WORLD_HEIGHT  ) }


/*
    Number <==> Index
*/
#define NUMBER2INDEX(_value_) ( (_value_) - 1 )
#define INDEX2NUMBER(_value_) ( (_value_) + 1 )
#define NUM2IDX(_value_)      ( (_value_) - 1 )
#define IDX2NUM(_value_)      ( (_value_) + 1 )
#define N2I(_value_)          ( (_value_) - 1 )
#define I2N(_value_)          ( (_value_) + 1 )




/*
    Player / Wizard
*/
#define PLAYER_NUM(_player_idx_)      ( (_player_idx_) + 1 )
#define PLAYER_IDX(_player_num_)      ( (_player_num_) - 1 )


/*/
    _FORTRESS accessor macros
    FORT ~== _FORTRESS
    X,Y,P ~== wx,wy,wp
*/
#define FORTX() ( _FORTRESSES[player_idx].wx )
#define FORTY() ( _FORTRESSES[player_idx].wy )
#define FORTP() ( _FORTRESSES[player_idx].wp )


#define CITYX() ( _CITIES[city_idx].wx )
#define CITYY() ( _CITIES[city_idx].wy )
#define CITYP() ( _CITIES[city_idx].wp )

#define CITIESX() ( _CITIES[itr_cities].wx )
#define CITIESY() ( _CITIES[itr_cities].wy )
#define CITIESP() ( _CITIES[itr_cities].wp )

/*
    _UNITS[] accessor macros
    depends on `unit_idx` local variable
    UNIT...()
    X,Y,P,O,T,L
    wx, wy, wp, owner_idx, type, level

*/
#define UNITX() ( _UNITS[unit_idx].wx  )
#define UNITY() ( _UNITS[unit_idx].wy  )
#define UNITP() ( _UNITS[unit_idx].wp  )
#define UNITOWNER() ( _UNITS[unit_idx].owner_idx )
#define UNITTYPE()  ( _UNITS[unit_idx].type      )
#define UNITLEVEL() ( _UNITS[unit_idx].level     )

// if(_unit_type_table[_UNITS[unit_idx].type].Transport > 0)

#define HEROTYPE()  ( _UNITS[unit_idx].type      )
#define HEROSLOT()  ( _UNITS[unit_idx].Hero_Slot )

// "Hero" ~== "Hero Unit"
// "Hero Item" vs. "Item" ... _players[].Heroes[].Items[hero_item_idx] vs. _ITEMS[item_idx]
// _players[_UNITS[unit_idx].owner_idx].Heroes[_UNITS[unit_idx].Hero_Slot].Items[0]
// HEROITEM(_UNITS[unit_idx].owner_idx, _UNITS[unit_idx].Hero_Slot, 0)
#define HEROITEM(_px_,_hx_,_ix_)  ( _players[_UNITS[unit_idx].owner_idx].Heroes[_UNITS[unit_idx].Hero_Slot].Items[0] )

#define NAY_HERO()  ( _UNITS[unit_idx].Hero_Slot <= ST_UNDEFINED )
#define YAY_HERO()  ( _UNITS[unit_idx].Hero_Slot > ST_UNDEFINED  )

/*
    "Battle Unit" - Combat

    Unit Index for _UNITS[]
    Battle Unit Index for _battle_units[]  (AKA _combat_data[])
    ¿ Battle Unit Owner vs. Unit Owner ?
    e.g.,
        battle_units[itr_battle_units].unit_idx
            BUNITIDX(itr_battle_units)
        _UNITS[battle_units[itr_battle_units].unit_idx].owner_idx
            UNITOWNER(BUNITIDX(itr_battle_units))
        _UNITS[battle_units[itr_battle_units].unit_idx].Hero_Slot
            HEROSLOT(BUNITIDX(itr_battle_units))

¿ UX for Unit Index ?
¿ BX for Battle Unit Index ?

Battle Unit is (not) Hero Unit
-reqd: Battle Unit Index
NAYBHERO()
YAYBHERO()
if(_UNITS[battle_units[itr_battle_units].unit_idx].Hero_Slot > -1)

*/

// #define BU_UI()            ( battle_units[bunit_idx].unit_idx  )
// #define BU_OI()            ( battle_units[bunit_idx].owner_idx )

#define BATTLE_UNIT_OWNER(_bux_)             ( _UNITS[battle_units[(_bux_)].unit_idx].owner_idx )
#define BATTLE_UNIT_HEROSLOT(_bux_)          ( _UNITS[battle_units[(_bux_)].unit_idx].Hero_Slot )
#define BATTLE_UNIT_UNIT_INDEX(_bux_)        ( battle_units[(_bux_)].unit_idx  )
#define BATTLE_UNIT_CONTROLLER_INDEX(_bux_)  ( battle_units[(_bux_)].controller_idx )
#define BATTLE_UNIT_STATUS(_bux_)  ( battle_units[(_bux_)].Status )

// #define BUNITIDX(_bux_)    do { battle_units[(_bux_)].unit_idx } while(0)
#define BUNITUNIT()         ( battle_units[battle_unit_idx].unit_idx   )
#define BUNITCONTROLLER()   ( battle_units[battle_unit_idx].controller_idx  )
#define BUNITOWNER()        ( _UNITS[BUNITUNIT()].owner_idx )
#define BUNITHEROSLOT()     ( _UNITS[BUNITUNIT()].Hero_Slot )

#define BUNITSUNIT()        ( battle_units[itr_battle_units].unit_idx  )
#define BUNITSCONTROLLER()  ( battle_units[itr_battle_units].controller_idx )
#define BUNITSOWNER()       ( _UNITS[BUNITSUNIT()].owner_idx )
#define BUNITSHEROSLOT()    ( _UNITS[BUNITSUNIT()].Hero_Slot )



#define POC_MACRO_1         silly
#define POC_MACRO_2         printf("hello, world\n")
#define POC_MACRO_3()       printf("hello, world\n")
#define POC_MACRO_4(_txt_)  printf(_txt_)


// #define CID customer_record.account.cid
// #define TOOFAR array[MAX_ARRAY_SIZE]
// 
// #define FOR_LOOP(n)  for(i=0; i<(n); i++)
// int i;
// FOR_LOOP(3)
// {
//   puts("Inside for loop\n");
// }





#define HU_LEADERSHIP()  ( (_HEROES[hero_owner_idx][hero_type].Abilities_LO & HSA_LO_LEADERSHIP) != 0)
// #define HERO_LEADERSHIP(_pi_,_ht_)  ( (_HEROES[(_pi_)][(_ht_)].Abilities_LO & HSA_LO_LEADERSHIP) != 0)
// #define HERO_LEADERSHIP(_player_idx_,_hero_type_)     ( ( _HEROES[(_player_idx_)][(_hero_type_)].Abilities_LO & HSA_LO_LEADERSHIP    ) != 0)
// #define HERO_LEADERSHIP2(_player_idx_,_hero_type_)    ( ( _HEROES[(_player_idx_)][(_hero_type_)].Abilities_LO & HSA_LO_LEADERSHIP2   ) != 0)
// #define HERO_LEGENDARY(_player_idx_,_hero_type_)      ( ( _HEROES[(_player_idx_)][(_hero_type_)].Abilities_LO & HSA_LO_LEGENDARY     ) != 0)
// #define HERO_LEGENDARY2(_player_idx_,_hero_type_)     ( ( _HEROES[(_player_idx_)][(_hero_type_)].Abilities_LO & HSA_LO_LEGENDARY2    ) != 0)
// #define HERO_BLADEMASTER(_player_idx_,_hero_type_)    ( ( _HEROES[(_player_idx_)][(_hero_type_)].Abilities_LO & HSA_LO_BLADEMASTER   ) != 0)
// #define HERO_BLADEMASTER2(_player_idx_,_hero_type_)   ( ( _HEROES[(_player_idx_)][(_hero_type_)].Abilities_LO & HSA_LO_BLADEMASTER2  ) != 0)
// #define HERO_ARMSMASTER(_player_idx_,_hero_type_)     ( ( _HEROES[(_player_idx_)][(_hero_type_)].Abilities_LO & HSA_LO_ARMSMASTER    ) != 0)
// #define HERO_ARMSMASTER2(_player_idx_,_hero_type_)    ( ( _HEROES[(_player_idx_)][(_hero_type_)].Abilities_LO & HSA_LO_ARMSMASTER2   ) != 0)
// #define HERO_CONSTITUTION(_player_idx_,_hero_type_)   ( ( _HEROES[(_player_idx_)][(_hero_type_)].Abilities_LO & HSA_LO_CONSTITUTION  ) != 0)
// #define HERO_CONSTITUTION2(_player_idx_,_hero_type_)  ( ( _HEROES[(_player_idx_)][(_hero_type_)].Abilities_LO & HSA_LO_CONSTITUTION2 ) != 0)
// #define HERO_MIGHT(_player_idx_,_hero_type_)          ( ( _HEROES[(_player_idx_)][(_hero_type_)].Abilities_LO & HSA_LO_MIGHT         ) != 0)
// #define HERO_MIGHT2(_player_idx_,_hero_type_)         ( ( _HEROES[(_player_idx_)][(_hero_type_)].Abilities_HI & HSA_HI_MIGHT2        ) != 0)
// #define HERO_ARCANE_POWER(_player_idx_,_hero_type_)   ( ( _HEROES[(_player_idx_)][(_hero_type_)].Abilities_HI & HSA_HI_ARCANE_POWER  ) != 0)
// #define HERO_ARCANE_POWER2(_player_idx_,_hero_type_)  ( ( _HEROES[(_player_idx_)][(_hero_type_)].Abilities_HI & HSA_HI_ARCANE_POWER2 ) != 0)
// #define HERO_SAGE(_player_idx_,_hero_type_)           ( ( _HEROES[(_player_idx_)][(_hero_type_)].Abilities_HI & HSA_HI_SAGE          ) != 0)
// #define HERO_SAGE2(_player_idx_,_hero_type_)          ( ( _HEROES[(_player_idx_)][(_hero_type_)].Abilities_HI & HSA_HI_SAGE2         ) != 0)
// #define HERO_PRAYERMASTER(_player_idx_,_hero_type_)   ( ( _HEROES[(_player_idx_)][(_hero_type_)].Abilities_HI & HSA_HI_PRAYERMASTER  ) != 0)
// #define HERO_PRAYERMASTER2(_player_idx_,_hero_type_)  ( ( _HEROES[(_player_idx_)][(_hero_type_)].Abilities_HI & HSA_HI_PRAYERMASTER2 ) != 0)
// #define HERO_AGILITY2(_player_idx_,_hero_type_)       ( ( _HEROES[(_player_idx_)][(_hero_type_)].Abilities_HI & HSA_HI_AGILITY2      ) != 0)
// #define HERO_LUCKY(_player_idx_,_hero_type_)          ( ( _HEROES[(_player_idx_)][(_hero_type_)].Abilities_HI & HSA_HI_LUCKY         ) != 0)
// #define HERO_CHARMED(_player_idx_,_hero_type_)        ( ( _HEROES[(_player_idx_)][(_hero_type_)].Abilities_HI & HSA_HI_CHARMED       ) != 0)
// #define HERO_NOBLE(_player_idx_,_hero_type_)          ( ( _HEROES[(_player_idx_)][(_hero_type_)].Abilities_HI & HSA_HI_NOBLE         ) != 0)
// #define HERO_FEMALE(_player_idx_,_hero_type_)         ( ( _HEROES[(_player_idx_)][(_hero_type_)].Abilities_HI & HSA_HI_FEMALE        ) != 0)
// #define HERO_AGILITY(_player_idx_,_hero_type_)        ( ( _HEROES[(_player_idx_)][(_hero_type_)].Abilities_HI & HSA_HI_AGILITY       ) != 0)

// DELETE  #define HERO_LEADERSHIP(_player_idx_,_hero_type_)     ( ( p_heroes[(_player_idx_)][(_hero_type_)].Abilities_LO & HSA_LO_LEADERSHIP    ) != 0)
// DELETE  #define HERO_LEADERSHIP2(_player_idx_,_hero_type_)    ( ( p_heroes[(_player_idx_)][(_hero_type_)].Abilities_LO & HSA_LO_LEADERSHIP2   ) != 0)
// DELETE  #define HERO_LEGENDARY(_player_idx_,_hero_type_)      ( ( p_heroes[(_player_idx_)][(_hero_type_)].Abilities_LO & HSA_LO_LEGENDARY     ) != 0)
// DELETE  #define HERO_LEGENDARY2(_player_idx_,_hero_type_)     ( ( p_heroes[(_player_idx_)][(_hero_type_)].Abilities_LO & HSA_LO_LEGENDARY2    ) != 0)
// DELETE  #define HERO_BLADEMASTER(_player_idx_,_hero_type_)    ( ( p_heroes[(_player_idx_)][(_hero_type_)].Abilities_LO & HSA_LO_BLADEMASTER   ) != 0)
// DELETE  #define HERO_BLADEMASTER2(_player_idx_,_hero_type_)   ( ( p_heroes[(_player_idx_)][(_hero_type_)].Abilities_LO & HSA_LO_BLADEMASTER2  ) != 0)
// DELETE  #define HERO_ARMSMASTER(_player_idx_,_hero_type_)     ( ( p_heroes[(_player_idx_)][(_hero_type_)].Abilities_LO & HSA_LO_ARMSMASTER    ) != 0)
// DELETE  #define HERO_ARMSMASTER2(_player_idx_,_hero_type_)    ( ( p_heroes[(_player_idx_)][(_hero_type_)].Abilities_LO & HSA_LO_ARMSMASTER2   ) != 0)
// DELETE  #define HERO_CONSTITUTION(_player_idx_,_hero_type_)   ( ( p_heroes[(_player_idx_)][(_hero_type_)].Abilities_LO & HSA_LO_CONSTITUTION  ) != 0)
// DELETE  #define HERO_CONSTITUTION2(_player_idx_,_hero_type_)  ( ( p_heroes[(_player_idx_)][(_hero_type_)].Abilities_LO & HSA_LO_CONSTITUTION2 ) != 0)
// DELETE  #define HERO_MIGHT(_player_idx_,_hero_type_)          ( ( p_heroes[(_player_idx_)][(_hero_type_)].Abilities_LO & HSA_LO_MIGHT         ) != 0)
// DELETE  #define HERO_MIGHT2(_player_idx_,_hero_type_)         ( ( p_heroes[(_player_idx_)][(_hero_type_)].Abilities_HI & HSA_HI_MIGHT2        ) != 0)
// DELETE  #define HERO_ARCANE_POWER(_player_idx_,_hero_type_)   ( ( p_heroes[(_player_idx_)][(_hero_type_)].Abilities_HI & HSA_HI_ARCANE_POWER  ) != 0)
// DELETE  #define HERO_ARCANE_POWER2(_player_idx_,_hero_type_)  ( ( p_heroes[(_player_idx_)][(_hero_type_)].Abilities_HI & HSA_HI_ARCANE_POWER2 ) != 0)
// DELETE  #define HERO_SAGE(_player_idx_,_hero_type_)           ( ( p_heroes[(_player_idx_)][(_hero_type_)].Abilities_HI & HSA_HI_SAGE          ) != 0)
// DELETE  #define HERO_SAGE2(_player_idx_,_hero_type_)          ( ( p_heroes[(_player_idx_)][(_hero_type_)].Abilities_HI & HSA_HI_SAGE2         ) != 0)
// DELETE  #define HERO_PRAYERMASTER(_player_idx_,_hero_type_)   ( ( p_heroes[(_player_idx_)][(_hero_type_)].Abilities_HI & HSA_HI_PRAYERMASTER  ) != 0)
// DELETE  #define HERO_PRAYERMASTER2(_player_idx_,_hero_type_)  ( ( p_heroes[(_player_idx_)][(_hero_type_)].Abilities_HI & HSA_HI_PRAYERMASTER2 ) != 0)
// DELETE  #define HERO_AGILITY2(_player_idx_,_hero_type_)       ( ( p_heroes[(_player_idx_)][(_hero_type_)].Abilities_HI & HSA_HI_AGILITY2      ) != 0)
// DELETE  #define HERO_LUCKY(_player_idx_,_hero_type_)          ( ( p_heroes[(_player_idx_)][(_hero_type_)].Abilities_HI & HSA_HI_LUCKY         ) != 0)
// DELETE  #define HERO_CHARMED(_player_idx_,_hero_type_)        ( ( p_heroes[(_player_idx_)][(_hero_type_)].Abilities_HI & HSA_HI_CHARMED       ) != 0)
// DELETE  #define HERO_NOBLE(_player_idx_,_hero_type_)          ( ( p_heroes[(_player_idx_)][(_hero_type_)].Abilities_HI & HSA_HI_NOBLE         ) != 0)
// DELETE  #define HERO_FEMALE(_player_idx_,_hero_type_)         ( ( p_heroes[(_player_idx_)][(_hero_type_)].Abilities_HI & HSA_HI_FEMALE        ) != 0)
// DELETE  #define HERO_AGILITY(_player_idx_,_hero_type_)        ( ( p_heroes[(_player_idx_)][(_hero_type_)].Abilities_HI & HSA_HI_AGILITY       ) != 0)

#define HERO_LEADERSHIP(_player_idx_,_hero_type_)     ( ( _HEROES2[(_player_idx_)]->heroes[(_hero_type_)].abilities & HSA_LEADERSHIP    ) != 0)
#define HERO_LEADERSHIP2(_player_idx_,_hero_type_)    ( ( _HEROES2[(_player_idx_)]->heroes[(_hero_type_)].abilities & HSA_LEADERSHIP2   ) != 0)
#define HERO_LEGENDARY(_player_idx_,_hero_type_)      ( ( _HEROES2[(_player_idx_)]->heroes[(_hero_type_)].abilities & HSA_LEGENDARY     ) != 0)
#define HERO_LEGENDARY2(_player_idx_,_hero_type_)     ( ( _HEROES2[(_player_idx_)]->heroes[(_hero_type_)].abilities & HSA_LEGENDARY2    ) != 0)
#define HERO_BLADEMASTER(_player_idx_,_hero_type_)    ( ( _HEROES2[(_player_idx_)]->heroes[(_hero_type_)].abilities & HSA_BLADEMASTER   ) != 0)
#define HERO_BLADEMASTER2(_player_idx_,_hero_type_)   ( ( _HEROES2[(_player_idx_)]->heroes[(_hero_type_)].abilities & HSA_BLADEMASTER2  ) != 0)
#define HERO_ARMSMASTER(_player_idx_,_hero_type_)     ( ( _HEROES2[(_player_idx_)]->heroes[(_hero_type_)].abilities & HSA_ARMSMASTER    ) != 0)
#define HERO_ARMSMASTER2(_player_idx_,_hero_type_)    ( ( _HEROES2[(_player_idx_)]->heroes[(_hero_type_)].abilities & HSA_ARMSMASTER2   ) != 0)
#define HERO_CONSTITUTION(_player_idx_,_hero_type_)   ( ( _HEROES2[(_player_idx_)]->heroes[(_hero_type_)].abilities & HSA_CONSTITUTION  ) != 0)
#define HERO_CONSTITUTION2(_player_idx_,_hero_type_)  ( ( _HEROES2[(_player_idx_)]->heroes[(_hero_type_)].abilities & HSA_CONSTITUTION2 ) != 0)
#define HERO_MIGHT(_player_idx_,_hero_type_)          ( ( _HEROES2[(_player_idx_)]->heroes[(_hero_type_)].abilities & HSA_MIGHT         ) != 0)
#define HERO_MIGHT2(_player_idx_,_hero_type_)         ( ( _HEROES2[(_player_idx_)]->heroes[(_hero_type_)].abilities & HSA_MIGHT2        ) != 0)
#define HERO_ARCANE_POWER(_player_idx_,_hero_type_)   ( ( _HEROES2[(_player_idx_)]->heroes[(_hero_type_)].abilities & HSA_ARCANE_POWER  ) != 0)
#define HERO_ARCANE_POWER2(_player_idx_,_hero_type_)  ( ( _HEROES2[(_player_idx_)]->heroes[(_hero_type_)].abilities & HSA_ARCANE_POWER2 ) != 0)
#define HERO_SAGE(_player_idx_,_hero_type_)           ( ( _HEROES2[(_player_idx_)]->heroes[(_hero_type_)].abilities & HSA_SAGE          ) != 0)
#define HERO_SAGE2(_player_idx_,_hero_type_)          ( ( _HEROES2[(_player_idx_)]->heroes[(_hero_type_)].abilities & HSA_SAGE2         ) != 0)
#define HERO_PRAYERMASTER(_player_idx_,_hero_type_)   ( ( _HEROES2[(_player_idx_)]->heroes[(_hero_type_)].abilities & HSA_PRAYERMASTER  ) != 0)
#define HERO_PRAYERMASTER2(_player_idx_,_hero_type_)  ( ( _HEROES2[(_player_idx_)]->heroes[(_hero_type_)].abilities & HSA_PRAYERMASTER2 ) != 0)
#define HERO_AGILITY2(_player_idx_,_hero_type_)       ( ( _HEROES2[(_player_idx_)]->heroes[(_hero_type_)].abilities & HSA_AGILITY2      ) != 0)
#define HERO_LUCKY(_player_idx_,_hero_type_)          ( ( _HEROES2[(_player_idx_)]->heroes[(_hero_type_)].abilities & HSA_LUCKY         ) != 0)
#define HERO_CHARMED(_player_idx_,_hero_type_)        ( ( _HEROES2[(_player_idx_)]->heroes[(_hero_type_)].abilities & HSA_CHARMED       ) != 0)
#define HERO_NOBLE(_player_idx_,_hero_type_)          ( ( _HEROES2[(_player_idx_)]->heroes[(_hero_type_)].abilities & HSA_NOBLE         ) != 0)
#define HERO_FEMALE(_player_idx_,_hero_type_)         ( ( _HEROES2[(_player_idx_)]->heroes[(_hero_type_)].abilities & HSA_FEMALE        ) != 0)
#define HERO_AGILITY(_player_idx_,_hero_type_)        ( ( _HEROES2[(_player_idx_)]->heroes[(_hero_type_)].abilities & HSA_AGILITY       ) != 0)


/*
Macro to get little-endian, 32-bit, unsigned value
item powers from s_ITEM structure
via `item_idx` or specified item index

offset to item powers field is 0x2E (46d)

item_powers = GET_4B_OFS((uint8_t*)&_ITEMS[item_idx], 0x2E);
*/
#define ITEM_OFS_POWERS  0x2E
#define GET_ITEM_POWERS(_item_idx_)  ( GET_4B_OFS((uint8_t*)&_ITEMS[(_item_idx_)], ITEM_OFS_POWERS) )

// #define ITEM_POWER(_item_idx_,_item_power_)  ( ((_ITEMS[(_item_idx_)].powers & (1 << (_item_power_))) != 0) )
#define ITEM_POWER(_item_idx_,_item_power_)  ( ((GET_4B_OFS((uint8_t*)&_ITEMS[(_item_idx_)], 0x2E) & (1 << (_item_power_))) != 0) )

// ip_Invulnerability = 32 ... warning C4293: '<<': shift count negative or too big, undefined behavior
// 1000 0000 0000 0000 0000 0000 0000 0000
//                                       ^ bit 1  ((_ITEMS[(_item_idx_)].powers & (1 << (0))) != 0)
// ^ bit 32 ((_ITEMS[(_item_idx_)].powers & (1 << (31))) != 0)
// ((_ITEMS[(_item_idx_)].powers & (1 << (_item_power_))) != 0)

// item_charges = _ITEMS[_players[_UNITS[unit_idx].owner_idx].Heroes[_UNITS[unit_idx].Hero_Slot].Items[0]].embed_spell_cnt;

// #define UNIT_ENCHANTMENT(_unit_idx_,_item_power_)  ( ((_ITEMS[(_item_idx_)].powers & (1 << (_item_power_))) != 0) )



/*
    Accessor Macros
        _world_map
            Terrain Type
        TBL_Terr_Specials

        _map_square_flags  AKA TBL_Terrain_Flags
            Volcano Player, Road - Regular, Road - Enchanted, Corruption

NOTE(JimBalcomb,20260302): These have been deprecated, do not use them anymore - GET_TERRAIN_TYPE, TERRAIN_TYPE, SET_TERRAIN_TYPE, TERRAIN_TYPE_INDEX.
use
    `terrain_type = p_world_map[wp][wy][wx];`
    `terrain_type = (p_world_map[wp][wy][wx] % NUM_TERRAIN_TYPES);`
*/
// #define GET_TERRAIN_TYPE(_value_, _size_) do { GET_2B_OFS(_world_maps, ((wp * WORLD_SIZE * 2) + (wy * WORLD_WIDTH * 2) + (wx * 2))) } while(0)
/*
    gets the uint16_t 'Terrain Type' from _world_maps
*/
/* DELETEME */  #define GET_TERRAIN_TYPE(_wx_, _wy_, _wp_)  ( (int16_t)GET_2B_OFS(_world_maps, (((_wp_) * WORLD_SIZE * 2) + ((_wy_) * WORLD_WIDTH * 2) + ((_wx_) * 2))) )

// terrain_type = (*( (uint16_t *)(_world_maps + ( (wp * WORLD_SIZE) + (wy * WORLD_WIDTH) + (wx) )) ) % NUM_TERRAIN_TYPES);
// NOWORKIE  #define TERRAIN_TYPE(_wx_, _wy_, _wp_)      ( (*( (uint16_t *)(_world_maps + ( ((_wp_) * WORLD_SIZE) + ((_wy_) * WORLD_WIDTH) + (_wx_) )) ) % NUM_TERRAIN_TYPES) )
/* DELETEME */  #define TERRAIN_TYPE_INDEX(_wx_, _wy_, _wp_)  ( (int16_t)GET_2B_OFS(_world_maps, (((_wp_) * WORLD_SIZE * 2) + ((_wy_) * WORLD_WIDTH * 2) + ((_wx_) * 2)))                     )
/* DELETEME */  #define TERRAIN_TYPE(_wx_, _wy_, _wp_)        ( (int16_t)GET_2B_OFS(_world_maps, (((_wp_) * WORLD_SIZE * 2) + ((_wy_) * WORLD_WIDTH * 2) + ((_wx_) * 2))) % NUM_TERRAIN_TYPES )
// ¿ TODO  #define TERRAIN_TYPE(_wx_, _wy_, _wp_)        ( p_world_map[(_wp_)][(_wy_)][(_wx_)] % NUM_TERRAIN_TYPES ) ?
/* CLAUDE */  /* not adopted: TERRAIN_TYPE() above is the one in use */

// #define SET_TERRAIN_TYPE(_terrain_type_) do { SET_2B_OFS(_world_maps, ((wp * WORLD_SIZE * 2) + (wy * WORLD_WIDTH * 2) + (wx * 2)), (_terrain_type_)) } while(0)
/*
    sets the uint16_t 'Terrain Type' in _world_maps
*/
/* DELETEME */  #define SET_TERRAIN_TYPE(_wx_, _wy_, _wp_, _terrain_type_)  ( SET_2B_OFS(_world_maps, (((_wp_) * WORLD_SIZE * 2) + ((_wy_) * WORLD_WIDTH * 2) + ((_wx_) * 2)), (_terrain_type_)) )
// #define SET_TERRAIN_TYPESET_2B_OFS(_ofs_,_val_) (                           CONTINUATIONSLASH
// *( (uint8_t *)(_world_maps)                                                 CONTINUATIONSLASH
//     +                                                                       CONTINUATIONSLASH
//     (((_wp_) * WORLD_SIZE * 2) + ((_wy_) * WORLD_WIDTH * 2) + ((_wx_) * 2)) CONTINUATIONSLASH
//     + 0                                                                     CONTINUATIONSLASH
// ) = ( (uint8_t)((_val_)     ) ),                                            CONTINUATIONSLASH
// *( (uint8_t *)(_world_maps)                                                 CONTINUATIONSLASH
//     +                                                                       CONTINUATIONSLASH
//     (((_wp_) * WORLD_SIZE * 2) + ((_wy_) * WORLD_WIDTH * 2) + ((_wx_) * 2)) CONTINUATIONSLASH
//     + 1                                                                     CONTINUATIONSLASH
// ) = ( (uint8_t)((_val_) >> 8) )                                             CONTINUATIONSLASH
// )


/*
    Terrain Special

4 bits as number
4 bits as flags

...( & 0x0F) ~== 'any mineral'
*/
#define GET_TERRAIN_SPECIAL(_wx_, _wy_, _wp_)           ( GET_1B_OFS( _map_square_terrain_specials, ( ((_wp_) * WORLD_SIZE) + ((_wy_) * WORLD_WIDTH) + (_wx_) )            ) )
#define SET_TERRAIN_SPECIAL(_wx_, _wy_, _wp_, _value_)  ( SET_1B_OFS( _map_square_terrain_specials, ( ((_wp_) * WORLD_SIZE) + ((_wy_) * WORLD_WIDTH) + (_wx_) ), (_value_) ) )


//            _square_explored[((0 * WORLD_SIZE) + (itr_y * WORLD_WIDTH) + itr_x)] = 0xF;  /* 0b11111111 */
//            _square_explored[((1 * WORLD_SIZE) + (itr_y * WORLD_WIDTH) + itr_x)] = 0xF;  /* 0b11111111 */
#define GET_SQUARE_EXPLORED(_wx_, _wy_, _wp_)           ( _square_explored[ ( ( (_wp_) * WORLD_SIZE ) + ( (_wy_) * WORLD_WIDTH ) + (_wx_) ) ]              )
#define SET_SQUARE_EXPLORED(_wx_, _wy_, _wp_, _value_) (_square_explored[(((_wp_) * WORLD_SIZE) + ((_wy_) * WORLD_WIDTH) + (_wx_))] = (uint8_t)(_value_))

#define UNEXPLORED  0x0  /* no bits are set */  /* test as 'any bits are set' */
#define EXPLORED    0xF  /* ¿ all bits are set ? */  /* test as 'all bits are set' */

#define SQUARE_UNEXPLORED(_wx_, _wy_, _wp_)             (  GET_SQUARE_EXPLORED((_wx_), (_wy_), (_wp_)) == UNEXPLORED  )
/* Intuitive?  explored means NOT unexplored */
#define SQUARE_EXPLORED(  _wx_, _wy_, _wp_)             (  !SQUARE_UNEXPLORED( (_wx_), (_wy_), (_wp_))                )
/* ¿ ...none, any, all... ? */


/*
    Map Square Flags

#define MSF_ROAD         0x08
#define TF_Enc_Road     0x10
#define MSF_CORRUPTION   0x20
#define TF_Unk_40       0x40
#define TF_NoRoad80     0x80  // ~== -1 ST_UNDEFINED
*/
#define MAP_SQUARE_FLAG(_wx_, _wy_, _wp_)               ( _map_square_flags[ ( ( (_wp_) * WORLD_SIZE ) + ( (_wy_) * WORLD_WIDTH ) + (_wx_) ) ]             )
#define GET_MAP_SQUARE_FLAG(_wx_, _wy_, _wp_)           ( _map_square_flags[ ( ( (_wp_) * WORLD_SIZE ) + ( (_wy_) * WORLD_WIDTH ) + (_wx_) ) ]             )
#define SET_MAP_SQUARE_FLAG(_wx_, _wy_, _wp_, _value_)  ( _map_square_flags[ ( ( (_wp_) * WORLD_SIZE ) + ( (_wy_) * WORLD_WIDTH ) + (_wx_) ) ] = (_value_) )
#define ADD_MAP_SQUARE_FLAG(_wx_, _wy_, _wp_, _value_)  ( _map_square_flags[ ( ( (_wp_) * WORLD_SIZE ) + ( (_wy_) * WORLD_WIDTH ) + (_wx_) ) ] |= (_value_) )
#define REM_MAP_SQUARE_FLAG(_wx_, _wy_, _wp_, _value_)  ( _map_square_flags[ ( ( (_wp_) * WORLD_SIZE ) + ( (_wy_) * WORLD_WIDTH ) + (_wx_) ) ] ^= (_value_) )

#define CLEAR_MAP_SQUARE_FLAGS_VOLCANO_PLAYER_IDX()  ( SET_MAP_SQUARE_FLAG(wx, wy, wp, (GET_MAP_SQUARE_FLAG(wx, wy, wp) & 0xF8)) )  /* 0b11111000 */

#define MAP_SQUARE_HAS_NO_ROAD(_wx_, _wy_, _wp_)  ( GET_MAP_SQUARE_FLAG((_wx_), (_wy_), (_wp_)) & TF_NoRoad80 )
#define MAP_SQUARE_HAS_ROAD(_wx_, _wy_, _wp_)  ( GET_MAP_SQUARE_FLAG((_wx_), (_wy_), (_wp_)) & (MSF_ROAD | MSF_EROAD) )
#define MAP_SQUARE_HAS_ROAD_REGULAR(_wx_, _wy_, _wp_)  ( GET_MAP_SQUARE_FLAG((_wx_), (_wy_), (_wp_)) & MSF_ROAD )
#define MAP_SQUARE_HAS_ROAD_ENCHANTED(_wx_, _wy_, _wp_)  ( GET_MAP_SQUARE_FLAG((_wx_), (_wy_), (_wp_)) & MSF_EROAD )
#define MAP_SQUARE_HAS_CORRUPTION(_wx_, _wy_, _wp_)  ( GET_MAP_SQUARE_FLAG((_wx_), (_wy_), (_wp_)) & MSF_CORRUPTION )
#define MAP_SQUARE_HAS_UNKOWN(_wx_, _wy_, _wp_)  ( GET_MAP_SQUARE_FLAG((_wx_), (_wy_), (_wp_)) & TF_Unk_40 )

#define MAP_SQUARE_CORRUPT(_wx_, _wy_, _wp_)  ( (GET_MAP_SQUARE_FLAG((_wx_), (_wy_), (_wp_)) & MSF_CORRUPTION) == 1 )
#define MAP_SQUARE_UNCORRUPT(_wx_, _wy_, _wp_)  ( (GET_MAP_SQUARE_FLAG((_wx_), (_wy_), (_wp_)) & MSF_CORRUPTION) == 0 )

// ovr094:06CF 26 F6 07 20                                     test    [byte ptr es:bx], TF_Corruption
// 26 F6 07 40                                     test    [byte ptr es:bx], TF_Unk_40




/*
entities_on_movement_map

Are there any other "entities"?
Combat Map?
So, just 'Overland' vs. 'Combat'?
GET/SET_ENTITY() vs. GET/SET_COMBAT_ENTITY()?


mov     ax, [_main_map_grid_y]
mov     dx, e_MAP_WIDTH_DB
imul    dx
mov     dx, [_main_map_grid_x]
shl     dx, 1
add     ax, dx
mov     bx, ax
mov     _SI_entity_idx, [entities_on_movement_map+bx]

mov     ax, [bp+entity_wy]
sub     ax, [bp+wy]
mov     dx, e_MAP_WIDTH_DB
imul    dx
mov     dx, [bp+entity_wx]
sub     dx, [bp+wx]
shl     dx, 1
add     ax, dx
mov     bx, ax
mov     [entities_on_movement_map+bx], itr


entity_map_x = entity_wx - wx;
entity_map_y = entity_wy - wy;
entity_table_idx = (entity_map_y * MAP_WIDTH) + entity_map_x;
entities_on_movement_map[entity_table_idx] = itr_units;

entity_table_idx = (entity_map_y * MAP_WIDTH) + entity_map_x;
entities_on_movement_map[entity_table_idx] = (itr_cities + MAX_UNIT_COUNT);

NO-WORKIE   prior_entity_idx = { entities_on_movement_map[((entity_map_y * MAP_WIDTH) + entity_map_x)]; }
NO-WORKIE   prior_entity_idx = { entities_on_movement_map[((entity_map_y * MAP_WIDTH) + entity_map_x)] };
NO-WORKIE   prior_entity_idx = ( entities_on_movement_map[((entity_map_y * MAP_WIDTH) + entity_map_x)]; )
NO-WORKIE   prior_entity_idx = ( entities_on_movement_map[((entity_map_y * MAP_WIDTH) + entity_map_x)] );
WORKIE      prior_entity_idx = ( entities_on_movement_map[((entity_map_y * MAP_WIDTH) + entity_map_x)] );

*/
// #define GET_MOVEMENT_MAP_ENTITY(_wx_, _wy_, _wp_)         ( entities_on_movement_map[ ( ( (_wp_) * WORLD_SIZE ) + ( (_wy_) * WORLD_WIDTH ) + (_wx_) ) ]             )
// #define SET_MOVEMENT_MAP_FLAG(_wx_, _wy_, _wp_, _value_)  ( entities_on_movement_map[ ( ( (_wp_) * WORLD_SIZE ) + ( (_wy_) * WORLD_WIDTH ) + (_wx_) ) ] = (_value_) )
/*
    assumes _main_map_grid_x, _main_map_grid_y
*/
#define GET_MAIN_MAP_ENTITY()              ( entities_on_movement_map[ ( ( (_main_map_grid_y) * MAP_WIDTH ) + (_main_map_grid_x) ) ]                  )
#define SET_MAIN_MAP_ENTITY(_entity_idx_)  ( entities_on_movement_map[ ( ( (_main_map_grid_y) * MAP_WIDTH ) + (_main_map_grid_x) ) ] = (_entity_idx_) )

#define GET_MAP_ENTITY(_mx_,_my_)               ( entities_on_movement_map[ ( ( (_my_) * MAP_WIDTH ) + (_mx_) ) ]                  )
#define SET_MAP_ENTITY(_mx_,_my_,_entity_idx_)  ( entities_on_movement_map[ ( ( (_my_) * MAP_WIDTH ) + (_mx_) ) ] = (_entity_idx_) )

/*

entity_my = (entity_wy - wy);
entity_mx = (entity_wx - wx);
world to map
ENTITY_MX(_entity_wx_,_wx_)
...feels pointless

if(
( (entity_wx >= wx) && (entity_wx < wx + MAP_WIDTH) ) ||
( (entity_wx + WORLD_WIDTH >= wx) && (entity_wx + WORLD_WIDTH < wx + MAP_WIDTH) )
)

if( (entity_wx + WORLD_WIDTH >= wx) && (entity_wx + WORLD_WIDTH < wx + MAP_WIDTH) )
{
entity_wx = (entity_wx + WORLD_WIDTH);
}

*/


/*
World Map - Landmass

*/
#define GET_LANDMASS(_wx_,_wy_,_wp_)                 ( _landmasses[ ( ( (_wp_) * WORLD_SIZE ) + ( (_wy_) * WORLD_WIDTH ) + (_wx_) ) ]                    )
#define SET_LANDMASS(_wx_,_wy_,_wp_,_landmass_idx_)  ( _landmasses[ ( ( (_wp_) * WORLD_SIZE ) + ( (_wy_) * WORLD_WIDTH ) + (_wx_) ) ] = (_landmass_idx_) )




// Find_Closest_Color() rejects a color when any of its red, green or blue differs by this much or more
#define REMAP_THRESHOLD  21



#define HUMAN_PLAYER_IDX                   0
#define NEUTRAL_PLAYER_IDX                 5
#define MOO_MONSTER_PLAYER_IDX             6

#define NUM_BANNER_SELECTIONS              5  // Newgame
#define NUM_BANNER_COLORS                  6
#define NEUTRAL_PLAYER_BANNER_COLOR_IDX    5
#define NEUTRAL_PLAYER_BANNER_COLOR       (PAL_TAN + 2)  // 50
#define BANNER_REMAP_COLOR_BASE          PAL_BRIGHT_GREEN  // 214; first of the 5 palette indices a unit / city picture uses for its owner's banner shades (Replace_Color())
#define NUM_BANNER_REMAP_COLORS            5  // banner shades per banner: banner_remap_colors[] / city_banner_remap_colors[] hold 5 per banner
#define NEUTRAL_CITY_REMAP_COLOR_BASE     (PAL_TAN + 3)  // 51; first of the 5 palette indices a neutral city's banner shades are remapped to
#define CITY_PICTURE_OVERHANG              6  // a city picture starts this many pixels up and left of its map square
#define CITY_PICTURE_POPULATION_STEP       4  // population per city-picture frame: frame = (population - 1) / 4
#define MAX_CITY_PICTURE_FRAME             4  // the largest city-picture frame



// MGC; 1-byte, signed;
enum e_BANNER_COLOR_ID
{
    bc_Blue  = 0,
    bc_Green  = 1,
    bc_Purple  = 2,
    bc_Red  = 3,
    bc_Yellow  = 4,
    bc_Brown  = 5
};



#define MAX_UNIT_COUNT                  1000    /* AKA MAX_UNITS  used by Create_Unit(); Apply_Production(); Check_For_Offers(); */
/* vs. whatever uses 1009? */
#define MAX_CITY_COUNT                   100
#define MAX_WHAT_COUNT  (MAX_UNIT_COUNT + MAX_CITY_COUNT)  // no idea what to call this ... entity_idx above this is Nodes

#define NATURAL_HEALER_ALREADY_APPLIED              66    /* > max plausible Figures × HP-per-figure */

#define MAX_CITY_POPULATION 25
#define MAX_CITY_POPULATION_NEUTRAL_PLAYER 8  // NOTE: *should* be ((_difficulty + 1) * 2))  (({0,1,2,3} + 1) * 2) = {2,4,6,8}
#define MAX_CITY_SIZE        5

#define MAX_LEVEL_HERO       7

// looks like both could have existed, maybe even MOX vs. MOM, with just one type in NEXTTURN.C
// just two different peoples ideas of a maximum integer value that leaves a little header to avoid an overflow?
#define MAX_SINT            30000
#define MAX_SINT2           32000
#define MAX_GOLD_RESERVE    30000
#define MAX_MANA_RESERVE    30000




// World (Grid) Dimensions, in Map Sqaures
#define WORLD_XSTART         0
#define WORLD_YSTART         0
#define WORLD_WIDTH         60
#define WORLD_HEIGHT        40
#define MAP_WIDTH           12
#define MAP_HEIGHT          10
#define MOVEMENT_MAP_WIDTH  12
#define MOVEMENT_MAP_HEIGHT 10
#define REDUCED_MAP_WIDTH   58
#define REDUCED_MAP_HEIGHT  30
/*
    World / Movement-Map Square Dimensions
*/
#define SQUARE_WIDTH        20  // in Pixels
#define SQUARE_HEIGHT       18  // in Pixels



#define CARTOGRAPHER_MAP_WIDTH  (WORLD_WIDTH  * 4)
#define CARTOGRAPHER_MAP_HEIGHT (WORLD_HEIGHT * 4)



#ifdef VIDEO_MODE_MODE_Y
#define SCREEN_WIDTH    320
#define SCREEN_HEIGHT   200
#define SCREEN_XMIN       0
#define SCREEN_YMIN       0
#define SCREEN_XMAX     319
#define SCREEN_YMAX     199
#define SCREEN_XMID     (SCREEN_WIDTH / 2)
#define SCREEN_YMID     (SCREEN_HEIGHT / 2)
#define SCREEN_XMID_168 168
#define SCREEN_YBOT_CMBT 168
#define CURSOR_WIDTH     16
#define CURSOR_HEIGHT    16
#endif
#ifdef VIDEO_MODE_MODE_Y_2x
#define SCREEN_WIDTH    640
#define SCREEN_HEIGHT   400
#define SCREEN_XMIN       0
#define SCREEN_YMIN       0
#define SCREEN_XMAX     639
#define SCREEN_YMAX     399
#define CURSOR_WIDTH     32
#define CURSOR_HEIGHT    32
#endif
#ifdef VIDEO_MODE_MODE_Y_2x_XBGR
#define SCREEN_WIDTH    640
#define SCREEN_HEIGHT   400
#define SCREEN_XMIN       0
#define SCREEN_YMIN       0
#define SCREEN_XMAX     639
#define SCREEN_YMAX     399
#define CURSOR_WIDTH     32
#define CURSOR_HEIGHT    32
#endif


/*
    Colors
    A color is an index into the current 256-color palette.  doc/MoX-Colors.md has the palettes, the ramps color by color, and what each range is used for.
*/

/*
    Palettes in FONTS.LBX, by the number Load_Palette() takes (it reads LBX entry number + 2)
*/
#define PALETTE_EMPERATO      0  /* main game palette: every in-game screen */
#define PALETTE_LOADSAVE      1  /* Load/Save Screen */
#define PALETTE_ARCANUS       2  /* Main Menu Screen */
#define PALETTE_WIZLAB        3  /* Conquest animation */
#define PALETTE_TEST          4  /* Spell of Mastery */
#define PALETTE_BACKGRND      5  /* Win animation */
#define PALETTE_LOSE          6  /* Lose animation */

/*
    Engine colors and ranges, in any palette
*/
#define ST_TRANSPARENT        0  /* skipped when a picture or bitmap is drawn */
#define ST_BLACK              1
#define LAST_SHARED_COLOR   223  /* 0-223 come from the loaded palette and are the same on every screen that uses it */
#define FIRST_SCREEN_COLOR  224  /* 224-255 are set by each screen's background picture (Draw_Palette()) */
#define NUM_SCREEN_COLORS    32
#define ST_REMAP_COLOR      232  /* first glass color: in a picture with its glass flag set, pixel ST_REMAP_COLOR + block draws the pixel underneath through that glass block */
#define NUM_GLASS_BLOCKS     24  /* 232-255; block recipes are remap_colors[] in the palette, built by Update_Glass_Remap_Colors() */
#define CYCLING_COLOR       198  /* the one color Cycle_Palette_Color() pulses; kept out of glass rebuilds */
#define NOTIFY_COLOR_SLIDE_1_FIRST  244  /* notify_color_slide 1: Cycle_Palette() over 244-254 */
#define NOTIFY_COLOR_SLIDE_1_COUNT   11
#define NOTIFY_COLOR_SLIDE_2_FIRST  247  /* notify_color_slide 2: Cycle_Palette() over 247-254 */
#define NOTIFY_COLOR_SLIDE_2_COUNT    8

/*
    Glass blocks, named by their recipe in FONTS.LBX: <blend color>_<percent of it>
    The pixel value is ST_REMAP_COLOR + block; Tint_Fill() and Gradient_Fill() take the block number.
    Block 0 is built in code, not from its recipe. 2 and 19, and 3 and 17, have the same recipe.
*/
enum e_GLASS_BLOCK
{
    gb_Black_50   =  0,
    gb_White_25   =  1,
    gb_White_40   =  2,
    gb_White_60   =  3,
    gb_White_80   =  4,
    gb_Black_80   =  5,
    gb_Black_60   =  6,
    gb_Black_40   =  7,
    gb_Black_20   =  8,
    gb_Blue_30    =  9,
    gb_Blue_70    = 10,
    gb_Black_15   = 11,
    gb_Black_25   = 12,
    gb_Azure_70   = 13,
    gb_Azure_30   = 14,
    gb_Azure_5    = 15,
    gb_White_70   = 16,
    gb_White_60_2 = 17,
    gb_White_50   = 18,
    gb_White_40_2 = 19,
    gb_White_30   = 20,
    gb_White_20   = 21,
    gb_Red_50     = 22,
    gb_None       = 23
};

/*
    EMPERATO ramps
    A color is written as ramp + step: PAL_RED + 5 is 45, the sixth red.
    The step is the shade's place in the ramp, not a percent.  Most ramps run light to dark, so a bigger step is a darker shade.
    The gray and brown ramps run the other way.
*/
#define PAL_GRAY             1  /*  1- 15  15 shades, near black (+0) to white (+14), about 7% brighter per step */
#define PAL_BROWN           16  /* 16- 31  16 shades, dark (+0) to light (+15) */
#define PAL_ROSE            32  /* 32- 39   8 shades, light (+0) to dark (+7), about 10-15% darker per step; this applies to every 8-shade ramp below */
#define PAL_RED             40  /* 40- 47 */
#define PAL_TAN             48  /* 48- 55 */
#define PAL_OLIVE           56  /* 56- 63 */
#define PAL_LIME            64  /* 64- 71 */
#define PAL_GREEN           72  /* 72- 79 */
#define PAL_SEA_GREEN       80  /* 80- 87 */
#define PAL_FLESH           88  /* 88- 95 */
#define PAL_SKY_BLUE        96  /* 96-103 */
#define PAL_BLUE           104  /* 104-111 */
#define PAL_VIOLET         112  /* 112-119 */
#define PAL_PURPLE         120  /* 120-127 */
#define PAL_ROSE_GRAY      128  /* 128-135 */
#define PAL_GREEN_GRAY     136  /* 136-143 */
#define PAL_BLUE_GRAY      144  /* 144-151 */
#define PAL_STEEL_BLUE     152  /* 152-159 */
#define PAL_FIRE           160  /* 160-167  pale yellow, yellow, amber, orange, orange red, red, dark red, maroon */
#define PAL_ICE            168  /* 168-175  pale cyan, cyan, sky, azure, blue, royal blue, navy, dark navy */
#define PAL_GOLD           176  /* 176-187  12 shades, light gold (+0) to dark brown (+11) */
#define PAL_WOOD           188  /* 188-196  9 browns, not in order */
#define PAL_TEAL           197
#define PAL_CYCLING_RED    198  /* CYCLING_COLOR; dark red until it is cycled */
#define PAL_PINK           199
#define PAL_BRIGHT_RED     200  /* 200-203  4 shades, light (+0) to dark (+3) */
#define PAL_BRIGHT_VIOLET  204  /* 204-208  5 shades, light (+0) to dark (+4); this applies to every 5-shade ramp below */
#define PAL_BRIGHT_YELLOW  209  /* 209-213 */
#define PAL_BRIGHT_GREEN   214  /* 214-218  also the banner shades in unit and city pictures (BANNER_REMAP_COLOR_BASE) */
#define PAL_BRIGHT_BLUE    219  /* 219-223 */

/*
    EMPERATO font color sets, the set numbers Set_Font_Style() takes
    Other palettes have their own sets.
*/
enum e_FONT_COLOR_SET
{
    fcs_White       =  0,
    fcs_Black       =  1,
    fcs_Red         =  2,
    fcs_Blue_Gray   =  3,
    fcs_Gold        =  4,
    fcs_Gold_Tan    =  5,
    fcs_Dark_Red    =  6,
    fcs_Light_Brown =  8,
    fcs_Steel_Blue  =  9,
    fcs_Blue_Violet = 10,
    fcs_Teal        = 11,
    fcs_Custom      = 15   /* filled by Set_Remap_Font_Style() */
};

/*
    EMPERATO colors by use
*/
#define ST_LIGHT_GRAY          (PAL_GRAY + 6)          /*   7  Nodes and Lairs on the Cartographer Screen */
#define ST_GRAY                (PAL_GRAY + 7)          /*   8 */
#define ST_WHITE               (PAL_GRAY + 14)         /*  15 */
#define ST_BROWN               (PAL_BROWN + 0)         /*  16  the Neutral Player's cities on the Cartographer Screen */
#define ST_GREEN               (PAL_GREEN_GRAY + 4)    /* 140  Towers on the Cartographer Screen */

#define MINIMAP_MARK_COLOR     (PAL_GRAY + 14)         /*  15 */
#define REDUCED_MAP_BOX_COLOR  (PAL_GRAY + 12)         /*  13 */

// Draw_Unit_Attributes()
#define DAMAGE_BAR_GREEN       (PAL_BRIGHT_GREEN + 3)   /* 217 */
#define DAMAGE_BAR_YELLOW      (PAL_BRIGHT_YELLOW + 2)  /* 211 */
#define DAMAGE_BAR_RED         (PAL_BRIGHT_RED + 2)     /* 202 */

/* ¿ Normal vs. Hero ? */
#define EXPERIENCE_LEVEL_SILVER
#define EXPERIENCE_LEVEL_GOLD
#define EXPERIENCE_LEVEL_RED

// Draw_Road_Build_Path_Line(): the first of 4 colors
#define ROAD_BUILD_BLUE        (PAL_BLUE + 4)           /* 108-111 */
#define ROAD_BUILD_RED         (PAL_BRIGHT_RED + 0)     /* 200-203 */

// Draw_Spell_Select_List()
#define SORCERY_BLUE           (PAL_ICE + 4)            /* 172 */
#define NATURE_GREEN           (PAL_BRIGHT_GREEN + 2)   /* 216 */
#define CHAOS_RED              (PAL_BRIGHT_RED + 1)     /* 201 */
#define LIFE_WHITE             (PAL_GRAY + 12)          /*  13 */
#define DEATH_PURPLE           (PAL_VIOLET + 2)         /* 114 */

// a banner's color on the Powergraph, Status, Magic and Cartographer screens; banner_flat_colors[] and minimap_banner_colors[] use other shades
#define BANNER_COLOR_BLUE      (PAL_ICE + 4)            /* 172 */
#define BANNER_COLOR_GREEN     (PAL_BRIGHT_GREEN + 2)   /* 216 */
#define BANNER_COLOR_PURPLE    (PAL_PURPLE + 4)         /* 124 */
#define BANNER_COLOR_RED       (PAL_BRIGHT_RED + 1)     /* 201 */
#define BANNER_COLOR_YELLOW    (PAL_BRIGHT_YELLOW + 2)  /* 211 */

// value-suffixed banner names, still used by minimap_banner_colors[], city_banner_remap_colors[] (comments) and Draw_Magic_Screen()
#define BANNER_COLOR_GREEN_072   (PAL_GREEN + 0)
#define BANNER_COLOR_BLUE_096    (PAL_SKY_BLUE + 0)
#define BANNER_COLOR_PURPLE_123  (PAL_PURPLE + 3)
#define BANNER_COLOR_BLUE_171    (PAL_ICE + 3)
#define BANNER_COLOR_RED_201     (PAL_BRIGHT_RED + 1)
#define BANNER_COLOR_PURPLE_205  (PAL_BRIGHT_VIOLET + 1)
#define BANNER_COLOR_YELLOW_209  (PAL_BRIGHT_YELLOW + 0)
#define BANNER_COLOR_YELLOW_210  (PAL_BRIGHT_YELLOW + 1)
#define BANNER_COLOR_GREEN_216   (PAL_BRIGHT_GREEN + 2)
#define BANNER_COLOR_BROWN_050   (PAL_TAN + 2)

// Draw_Production_Screen2()
#define PAL_GREY_DARK          (PAL_GRAY + 3)           /*   4 */
#define PAL_GREY_LIGHT         (PAL_GRAY + 4)           /*   5 */

/*
    Screen colors: Unit View palette (UNITVIEW.LBX 0, 1, 28 set 244-255: 244-254 turquoise, light to dark, 255 pale turquoise)
    Draw_Production_Screen2() draws on it.
*/
#define PAL_TURQUOISE_LIGHT  244
#define PAL_TURQUOISE_DARK   248
#define PAL_TURQUOISE_DIM    251
#define PAL_TURQUOISE_BRIGHT 255





/*
    MoO2 has Cls() and Cls_On()
    uses Set_Memory_()

    Main_Menu_Screen()
        Fill(0, 0, 319, 199, 0);
        Set_Page_On();
        Fill(0, 0, 319, 199, 0);
        Set_Page_Off();

*/
#define CLS()    {                  Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, ST_TRANSPARENT);                  }
#define CLS_ON() { Set_Page_On();   Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, ST_TRANSPARENT);  Set_Page_Off(); }
#define CLROFF() { Set_Page_Off();  Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, ST_TRANSPARENT);                  }
#define CLRON()  { Set_Page_On();   Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, ST_TRANSPARENT);                  }

#define ST_DARK  3  /* Gradient_Fill() fill type: darken through glass block gb_Black_50 (not a color) */
#define DARKEN_SCREEN()  { Gradient_Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, ST_DARK, ST_NULL, ST_NULL, ST_NULL, ST_NULL); }

/* CLAUDE */  /* the TODO lines below: the screens write these set-up lines out themselves (e.g. AdvsrScr.c, Allocate_First_Block_Near(100)); no macro needed */
// TODO  temp_string1 = (char *)Allocate_First_Block_Near(100);
// TODO  temp_string2 = (char *)Allocate_Next_Block_Near(100);
/* CLAUDE */  /* see above */
// TODO  full_screen_ESC_field = Add_Hidden_Field(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, hotkey_ESC, ST_UNDEFINED);
// char hotkey_ESC[] = "\x1B";





#endif /* MOX_DEF_H */
