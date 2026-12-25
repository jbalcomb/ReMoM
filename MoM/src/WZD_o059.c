/*
    WIZARDS.EXE
        ovr059
*/

#include "../../STU/src/STU_DBG.h"

#include "../../MoX/src/MOX_DAT.h"  /* _players[] */
#include "../../MoX/src/MOX_BASE.h"
#include "../../MoX/src/MOX_DEF.h"
#include "../../MoX/src/MOX_TYPE.h"
#include "../../MoX/src/GENDRAW.h"

#include "CITYCALC.h"
#include "Explore.h"
#include "Lair.h"
#include "../../MoX/src/MOM_DEF.h"
#include "MainScr.h"
#include "MainScr_Maps.h"  /* TILE_Explore(); */
#include "NEXTTURN.h"  /* CLAUDE */  /* Max_Scout_Range_At_Square() for Do_Plane_Button() */
#include "Outpost.h"
#include "Terrain.h"
#include "UNITTYPE.h"
#include "UnitMove.h"

#include "WZD_o059.h"
#include "../../STU/src/STU_LOG.h"


/*
    WIZARDS.EXE  ovr059
*/

// WZD o059p01
int16_t Player_Fortress_City(int16_t player_idx)
{
    int16_t city_idx = 0;
    int16_t itr_cities = 0;

    if(player_idx == NEUTRAL_PLAYER_IDX) { return ST_UNDEFINED; }

    city_idx = ST_UNDEFINED;

    for(itr_cities = 0; ((itr_cities < _cities) && (city_idx == ST_UNDEFINED)); itr_cities++)
    {
        if(
            (_FORTRESSES[player_idx].active == ST_TRUE)
            &&
            (_FORTRESSES[player_idx].wp == _CITIES[itr_cities].wp)
            &&
            (_FORTRESSES[player_idx].wx == _CITIES[itr_cities].wx)
            &&
            (_FORTRESSES[player_idx].wy == _CITIES[itr_cities].wy)
        )
        {
            city_idx = itr_cities;
        }
    }

    return city_idx;
}


// WZD o059p02
int16_t Player_Summon_City(int16_t player_idx)
{
    int16_t city_idx = 0;
    int16_t itr_cities = 0;

    if(player_idx == NEUTRAL_PLAYER_IDX) { return ST_UNDEFINED; }

    city_idx = ST_UNDEFINED;

    for(itr_cities = 0; ((itr_cities < _cities) && (city_idx == ST_UNDEFINED)); itr_cities++)
    {
        if(
            (_CITIES[itr_cities].wp == _players[player_idx].summon_wp) &&
            (_CITIES[itr_cities].wx == _players[player_idx].summon_wx) &&
            (_CITIES[itr_cities].wy == _players[player_idx].summon_wy)
        )
        {
            city_idx = itr_cities;
        }
    }

    return city_idx;
}


// WZD o059p03
/*

in-outs count and indices of units in city

*/
void Army_At_City(int16_t city_idx, int16_t * troop_count, int16_t troops[])
{
    int16_t itr = 0;

    *troop_count = 0;

    for(itr = 0; ((itr < _units) && (*troop_count < MAX_STACK)); itr++)
    {
        if(
            (_CITIES[city_idx].wp == _UNITS[itr].wp) &&
            (_CITIES[city_idx].wx == _UNITS[itr].wx) &&
            (_CITIES[city_idx].wy == _UNITS[itr].wy) &&
            (_CITIES[city_idx].owner_idx == _UNITS[itr].owner_idx)
        )
        {
            troops[*troop_count] = itr;
            *troop_count += 1;
        }
    }

}


// WZD o059p04
/**
 * @brief Collects all units owned by a specific player on a target square.
 *
 * Scans the global unit table and appends indices for units that match the
 * requested map coordinates and owner. A unit is considered present on the
 * square when it is on the requested plane, or marked as currently in a tower.
 *
 * The output count is reset to zero before scanning.
 *
 * @param wx World x-coordinate of the square to query.
 * @param wy World y-coordinate of the square to query.
 * @param wp World plane of the queried square.
 * @param player_idx Owning player index to filter units by.
 * @param troop_count Output pointer receiving the number of matching units.
 * @param troops Output array receiving matching unit indices from @c _UNITS.
 *
 * @return This function does not return a value.
 *
 * @note This routine does not enforce @c MAX_STACK bounds while writing to
 *       @p troops; callers are expected to provide sufficient capacity.
 */
void Player_Army_At_Square(int16_t wx, int16_t wy, int16_t wp, int16_t player_idx, int16_t * troop_count, int16_t troops[])
{
    int16_t itr = 0;

    *troop_count = 0;

    for(itr = 0; itr < _units; itr++)
    {
        if(
            ((_UNITS[itr].wp == wp) || (_UNITS[itr].in_tower == ST_TRUE)) &&
            (_UNITS[itr].wx == wx) &&
            (_UNITS[itr].wy == wy) &&
            (_UNITS[itr].owner_idx == player_idx)
        )
        {
            troops[*troop_count] = itr;
            *troop_count += 1;
        }
    }

}


// WZD o059p05
void Enemy_Army_At_Square(int16_t wx, int16_t wy, int16_t wp, int16_t player_idx, int16_t * troop_count, int16_t troops[])
{
    int16_t itr = 0;

    *troop_count = 0;

    for(itr = 0; itr < _units; itr++)
    {
        if(
            ((_UNITS[itr].wp == wp) || (_UNITS[itr].in_tower == ST_TRUE)) &&
            (_UNITS[itr].wx == wx) &&
            (_UNITS[itr].wy == wy) &&
            (_UNITS[itr].owner_idx != player_idx) &&
            (_UNITS[itr].owner_idx != ST_UNDEFINED)
        )
        {
            troops[*troop_count] = itr;
            *troop_count += 1;
        }
    }

}


// WZD o059p06
void Army_At_Square_2(int16_t wx, int16_t wy, int16_t wp, int16_t * troop_count, int16_t troops[])
{
    int16_t itr = 0;

    *troop_count = 0;

    for(itr = 0; ((itr < _units) && (*troop_count < MAX_STACK)); itr++)
    {
        if(
            (
                (_UNITS[itr].wp == wp)
                ||
                (_UNITS[itr].in_tower == ST_TRUE)
            )
            &&
            (_UNITS[itr].wx == wx)
            &&
            (_UNITS[itr].wy == wy)
            &&
            (_UNITS[itr].owner_idx != ST_UNDEFINED)
        )
        {

            troops[*troop_count] = itr;

            *troop_count += 1;

        }

    }

}


// WZD o059p07
/*
returns a list of the units occupying the selected
square, excluding any that are marked as owned by
player index -1

(slightly better than TILE_GetUnits)
*/
/*

vs Army_At_Square_2()
    doesn't check tower
    doesn't limit MAX_STACK

*/
void Army_At_Square_3(int16_t wx, int16_t wy, int16_t wp, int16_t * troop_count, int16_t troops[])
{
    int16_t itr_units = 0;

    *troop_count = 0;

    for(itr_units = 0; itr_units < _units; itr_units++)
    {

        if(
            (_UNITS[itr_units].wp == wp)
            &&
            (_UNITS[itr_units].wx == wx)
            &&
            (_UNITS[itr_units].wy == wy)
            &&
            (_UNITS[itr_units].owner_idx != ST_UNDEFINED)
        )
        {

            troops[*troop_count] = itr_units;

            *troop_count += 1;

        }

    }

}


// WZD o059p08
/*
*/
/*

vs Army_At_Square_2()
    doesn't limit MAX_STACK

vs Army_At_Square_3()
    does check tower

*/
/* OGBUG: dead code -- no caller */
void Army_At_Square_4(int16_t wx, int16_t wy, int16_t wp, int16_t * troop_count, int16_t troops[])
{

    int16_t itr_units = 0;

    *troop_count = 0;

    for(itr_units = 0; itr_units < _units; itr_units++)
    {

        if(
            (
                (_UNITS[itr_units].wp == wp)
                ||
                (_UNITS[itr_units].in_tower == ST_TRUE)
            )
            &&
            (_UNITS[itr_units].wx == wx)
            &&
            (_UNITS[itr_units].wy == wy)
            &&
            (_UNITS[itr_units].owner_idx != ST_UNDEFINED)
        )
        {

            troops[*troop_count] = itr_units;

            *troop_count += 1;

        }

    }

}


// WZD o059p09
/*
*/
/*

*/
int16_t Check_For_Settle_Button(int16_t troop_count, int16_t troops[])
{
    int16_t unit_type = 0;
    int16_t have_settlers = 0;
    int16_t itr_troops = 0;
    int16_t unit_idx = 0;

    have_settlers = ST_FALSE;

    for(itr_troops = 0; ((itr_troops < troop_count) && (have_settlers == ST_FALSE)); itr_troops++)
    {
        unit_idx = troops[itr_troops];
        unit_type = _UNITS[unit_idx].type;
        if(((_unit_type_table[unit_type].Abilities & UA_CREATEOUTPOST) != 0) && ((_UNITS[unit_idx].mutations & UM_UNDEAD) == 0))
        {
            have_settlers = ST_TRUE;
        }
    }

    unit_idx = troops[0];

    if(have_settlers == ST_TRUE)
    {
        if(Check_City_Site(_UNITS[unit_idx].wx, _UNITS[unit_idx].wy, _UNITS[unit_idx].wp) == 0)
        {
            special_action_flag = 1;
            return ST_TRUE;
        }
    }

    return ST_FALSE;
}


// WZD o059p10
void o059p10_empty_function(void)
{
// push    bp
// mov     bp, sp
// pop     bp
// retf
}


// WZD o059p11
/* OGBUG: dead code -- no caller */
void o059p11_empty_function(void)
{
// push    bp
// mov     bp, sp
// pop     bp
// retf
}


// WZD o059p12
/*
; returns the index (into Node_Table@) of the node if
; the square has one, or -1 if it doesn't
*/
/* 

*/
int16_t Get_Map_Square_Magic_Node(int16_t wx, int16_t wy, int16_t wp)
{
    int16_t node_idx = 0;
    int16_t itr = 0;

    node_idx = ST_UNDEFINED;

    for(itr = 0; ((itr < NUM_NODES) && (node_idx == ST_UNDEFINED)); itr++)
    {
        if((_NODES[itr].wp == wp) && (_NODES[itr].wx == wx) && (_NODES[itr].wy == wy)) { node_idx = itr; }
    }

    return node_idx;
}


// WZD o059p13
// TODO  rename; "Set_Stack_In_Tower" implies a return of a {F,T} status
/* CLAUDE */  /* open naming task */
/*
checks if stack is in a tower
sets unit's in_tower to {F,T}
updates explored
*/
void Set_Stack_In_Tower(int16_t troop_count, int16_t troops[], int16_t map_p)
{
    int16_t unit_wy = 0;
    int16_t unit_wx = 0;
    int16_t tower_idx = 0;
    int16_t units_in_tower = 0;
    int16_t unit_idx = 0;
    int16_t itr_towers = 0;
    int16_t itr_units = 0;

    if(troop_count < 1) { return; }

    unit_wx = _UNITS[troops[0]].wx;
    unit_wy = _UNITS[troops[0]].wy;

    units_in_tower = ST_FALSE;

    for(itr_towers = 0; (itr_towers < NUM_TOWERS) && (units_in_tower == ST_FALSE); itr_towers++)
    {
        if((_TOWERS[itr_towers].wx == unit_wx) && (_TOWERS[itr_towers].wy == unit_wy))
        {
            units_in_tower = ST_TRUE;
            tower_idx = itr_towers;
        }
    }

    if((units_in_tower == ST_TRUE) && (Planar_Seal_Is_Active() == ST_TRUE)) { units_in_tower = ST_FALSE; }

    if(units_in_tower == ST_TRUE)
    {
        for(itr_units = 0; itr_units < troop_count; itr_units++)
        {
            unit_idx = troops[itr_units];
            _UNITS[unit_idx].in_tower = ST_TRUE;
        }
        unit_idx = troops[0];
        _TOWERS[tower_idx].owner_idx = _UNITS[unit_idx].owner_idx;
        if(_UNITS[unit_idx].owner_idx == _current_player_idx)
        {
            Set_Square_Explored_Flags(_TOWERS[tower_idx].wx, _TOWERS[tower_idx].wy, 0);
            Set_Square_Explored_Flags(_TOWERS[tower_idx].wx, _TOWERS[tower_idx].wy, 1);
        }
    }
    else
    {
        for(itr_units = 0; itr_units < troop_count; itr_units++)
        {
            unit_idx = troops[itr_units];
            if(_UNITS[unit_idx].in_tower == ST_TRUE)
            {
                _UNITS[unit_idx].wp = (int8_t)map_p;
                _UNITS[unit_idx].in_tower = ST_FALSE;
            }
        }
    }

}


// WZD o059p14
/*
    updates all _UNITS[].in_tower
        including 'Planar Seal'
*/
void Update_Units_In_Towers(void)
{
    int16_t have_planar_seal = 0;
    int16_t itr_units = 0;
    int16_t itr_towers = 0;
    have_planar_seal = Planar_Seal_Is_Active();
    for(itr_units = 0; itr_units < _units; itr_units++)
    {
        _UNITS[itr_units].in_tower = ST_FALSE;
        for(itr_towers = 0; itr_towers < NUM_TOWERS; itr_towers++)
        {
            if(
                (_UNITS[itr_units].wx == _TOWERS[itr_towers].wx) &&
                (_UNITS[itr_units].wy == _TOWERS[itr_towers].wy))
            {
                if(have_planar_seal == ST_TRUE) { _UNITS[itr_units].in_tower = ST_FALSE; }
                else { _UNITS[itr_units].in_tower = ST_TRUE; }
            }
        }
    }
}


// WZD o059p15
/*

*/
void Dismiss_Unit(int16_t unit_idx)
{
    Kill_Unit(unit_idx, kt_Dismissed);
}


// WZD o059p16
void Reveal_Whole_Map(void)
{
    int16_t itr_y = 0;
    int16_t itr_x = 0;
    int16_t itr_players1 = 0;
    int16_t itr_players2 = 0;

    for(itr_y = 0; itr_y < WORLD_HEIGHT; itr_y++)
    {
        for(itr_x = 0; itr_x <WORLD_WIDTH; itr_x++)
        {
            SET_SQUARE_EXPLORED(itr_x, itr_y, 0, 0xF);
            SET_SQUARE_EXPLORED(itr_x, itr_y, 1, 0xF);
        }
    }

    for(itr_players1 = 0; itr_players1 < _num_players; itr_players1++)
    {
        for(itr_players2 = 0; itr_players2 < _num_players; itr_players2++)
        {
            _players[itr_players2].Dipl.Contacted[itr_players1] = ST_TRUE;
            _players[itr_players1].Dipl.Contacted[itr_players2] = ST_TRUE;
        }
    }

    _players[_current_player_idx].Globals[NATURES_AWARENESS] = ST_TRUE;

    Update_Scouted_And_Contacted();

    Reset_Map_Draw();

}

// WZD o059p17
/* OGBUG: dead code -- no caller */
void o059p17_empty_function(void)
{
// push    bp
// mov     bp, sp
// pop     bp
// retf
}


// WZD o059p18
void Set_Square_Explored_Flags_Range(int16_t wx, int16_t wy, int16_t wp, int16_t scout_range)
{
    int16_t y_start = 0;
    int16_t x_start = 0;
    int16_t curr_wx = 0;
    int16_t itr_wy = 0;
    int16_t itr_wx = 0;

    if(scout_range == 0) { return; }

    if(scout_range == 1)
    {
        Set_Square_Explored_Flags(wx, wy, wp);
        return;
    }

    scout_range--;

    y_start = (wy - scout_range);

    if(y_start < 0) { y_start = 0; }

    x_start = (wx - scout_range);

    if(x_start < 0) { x_start += WORLD_WIDTH; }

    scout_range = ((scout_range * 2) + 1);

    for(itr_wy = y_start; (y_start + scout_range) > itr_wy; itr_wy++)
    {
        if(itr_wy >= WORLD_HEIGHT) { continue; }
        for(itr_wx = x_start; (x_start + scout_range) > itr_wx; itr_wx++)
        {

            if(itr_wx < WORLD_WIDTH) { curr_wx = itr_wx; }
            else { curr_wx = itr_wx - WORLD_WIDTH; }

            Set_Square_Explored_Flags(curr_wx, itr_wy, wp);

        }

    }

}

// WZD o059p19
void Do_Plane_Button(int16_t player_idx, int16_t * map_x, int16_t * map_y, int16_t * map_plane)
{
    int16_t stack_is_on_tower = 0;
    int16_t stack_plane_shift = 0;
    int16_t scout_range = 0;
    int16_t unit_world_x = 0;
    int16_t unit_world_y = 0;
    int16_t stack_planar_travel = 0;
    int16_t unit_stack_unit_idx = 0;
    int16_t itr_towers = 0;
    int16_t orig_map_plane = 0;

    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: BEGIN: Do_Plane_Button(player_idx = %d, *map_x = %d, *map_y = %d, *map_plane = %d)", __FILE__, __LINE__, player_idx, *map_x, *map_y, *map_plane);

    _active_stack_has_path = 0;
    orig_map_plane = *map_plane;
    *map_plane = ((*map_plane + 1) % NUM_PLANES);
    stack_planar_travel = ST_FALSE;

    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: *map_plane: %d", __FILE__, __LINE__, *map_plane);

    /*
        Active Stack && Can Travel && Sealed
    */
    if(all_units_moved == ST_FALSE)
    {
        if(_unit_stack_count > 0)
        {
            stack_planar_travel = Stack_Has_Planar_Travel();
            if(stack_planar_travel == ST_TRUE)
            {
                if(Planar_Seal_Is_Active() == ST_TRUE)
                {
                    Warning_Box0(_msg_planar_seal_prevents);  // "Planar Seal prevents your units from changing planes."
                    // curr_map_plane = orig_map_plane;
                    *map_plane = orig_map_plane;
                    stack_planar_travel = 99;  // ¿ `99` means 'Yay Planar Trav, Yay Planar Seal' ?
                }
            }
        }
    }
    /*
        HERE: stack_planar_travel = {-1, 0, 1, 99}
        -1: default/undefined
        CLAUDE: there is no -1 -- asm: mov [bp+stack_planar_travel], e_ST_FALSE is the default, so 0 also covers 'no active stack'
         0: Stack_Has_Planar_Travel() == ST_FALSE && _unit_stack_count > 0 && all_units_moved == ST_FALSE
         1: Stack_Has_Planar_Travel() == ST_TRUE && Planar_Seal_Is_Active() == ST_FALSE && _unit_stack_count > 0 && all_units_moved == ST_FALSE
        99: Stack_Has_Planar_Travel() == ST_TRUE && Planar_Seal_Is_Active() == ST_TRUE && _unit_stack_count > 0 && all_units_moved == ST_FALSE
    */
    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: *map_plane: %d", __FILE__, __LINE__, *map_plane);

    /*
        BEGIN: Yay PlanarTravel, Nay PlanarSeal
    */
    if(stack_planar_travel == ST_TRUE)
    {
        stack_plane_shift = Stack_Can_Shift_Plane(_unit_stack[0].unit_idx, *map_plane);
        switch(stack_plane_shift)
        {
            case -2:
            {
                *map_plane = orig_map_plane;
                Warning_Box0(_msg_units_cant_planar_travel); // "The selected units cannot Planar Travel at this location."
                Reset_Map_Draw();
            } break;
            case -1:
            {
                for(itr_towers = 0; itr_towers < _unit_stack_count; itr_towers++)
                {
                    if(_unit_stack[itr_towers].active == ST_TRUE)
                    {
                        unit_stack_unit_idx = _unit_stack[itr_towers].unit_idx;
                        _UNITS[unit_stack_unit_idx].wp = (int8_t)*map_plane;
                    }
                }
                unit_stack_unit_idx = _unit_stack[0].unit_idx;
                unit_world_x = _UNITS[unit_stack_unit_idx].wx;
                unit_world_y = _UNITS[unit_stack_unit_idx].wy;
                Select_Unit_Stack(player_idx, map_x, map_y, *map_plane, unit_world_x, unit_world_y);
                scout_range = Max_Scout_Range_At_Square(player_idx, unit_world_x, unit_world_y, *map_plane);
                Set_Square_Explored_Flags_Range(unit_world_x, unit_world_y, *map_plane, scout_range);
                Contact_Players_In_Scouting_Range(player_idx, unit_world_x, unit_world_y, *map_plane, scout_range);  /* asm: call j_AI_ContactWizards */
                Update_Scouted_And_Contacted();
                Reset_Map_Draw();
            } break;
        }
    }
    /*
        END: Yay PlanarTravel, Nay PlanarSeal
    */
    /*
        BEGIN: Nay Active Stack OR Nay PlanarTravel OR Yay PlanarTravel, Yay PlanarSeal
    */
    else
    {
        // HERE: Yay PlanarTravel, Yay PlanarSeal falls through to '@@Done'
        if(stack_planar_travel != 99)
        {
            // HERE: Nay Active Stack OR Nay PlanarTravel NOT Yay PlanarTravel, Yay PlanarSeal
            // if(curr_map_plane == orig_map_plane)  /* ¿ ~== stack_planar_travel = 99 ? ¿ couln't possibly, but would only happens if Stack_Can_Shift_Plane() returned -2 ? */
            /* OGBUG: dead code -- with two planes, *map_plane is (orig_map_plane + 1) % 2 here (only the Planar Seal path, stack_planar_travel 99, put it back, and that skips this block), so the test is never true */
            if(*map_plane == orig_map_plane)
            {
                // curr_map_plane = ((curr_map_plane + 1) % NUM_PLANES);
                *map_plane = ((*map_plane + 1) % NUM_PLANES);
                _unit_stack_count = 0;
            }

            if(_unit_stack_count > 0)
            {
                // HERE: Yay Active Stack, Nay Astral Gate, Nay All Unit Have Planar Travel
                // THEN: Reset Plane, Red Notify
                if(Planar_Seal_Is_Active() == ST_TRUE)
                {
                    stack_is_on_tower = ST_FALSE;
                    unit_stack_unit_idx = _unit_stack[0].unit_idx;
                    unit_world_x = _UNITS[unit_stack_unit_idx].wx;
                    unit_world_y = _UNITS[unit_stack_unit_idx].wy;
                    for(itr_towers = 0; itr_towers < NUM_TOWERS && stack_is_on_tower == ST_FALSE; itr_towers++)
                    {
                        if(_TOWERS[itr_towers].wx == unit_world_x && _TOWERS[itr_towers].wy == unit_world_y) { stack_is_on_tower = ST_TRUE; }
                    }
                    // HERE: Yay/Nay Active Stack is on/inside a Tower of Wizardy
                    if(stack_is_on_tower == ST_TRUE)
                    {
                        // curr_map_plane = orig_map_plane;
                        *map_plane = orig_map_plane;
                        Warning_Box0(_msg_planar_seal_prevents);  // "Planar Seal prevents your units from changing planes."
                    }
                }
            }
        }
    }
    /*
        END: Nay PlanarTravel OR Yay PlanarTravel, Yay PlanarSeal
    */

// @@Done:
    Set_Unit_Draw_Priority();
    Reset_Stack_Draw_Priority();
    Build_Map_Entities(*map_x, *map_y, *map_plane);

    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: END: Do_Plane_Button(player_idx = %d, *map_x = %d, *map_y = %d, *map_plane = %d)", __FILE__, __LINE__, player_idx, *map_x, *map_y, *map_plane);

}

// WZD o059p20
/*
    returns {-2, -1, ¿ ... ?}
    -2: terrain is ocean||shore||river && 
*/
int16_t Stack_Can_Shift_Plane(int16_t unit_stack_unit_idx, int16_t map_plane)
{
    int16_t movement_mode_flags[6] = { 0xBB,0xBB,0xBB,0xBB,0xBB,0xBB };
    int16_t stack_array[MAX_STACK] = { 0xBB,0xBB,0xBB,0xBB,0xBB,0xBB,0xBB,0xBB,0xBB };
    int16_t city_has_spellward = 0;
    int16_t lair_idx = 0;
    int16_t city_idx = 0;
    int16_t unit_world_x = 0;
    int16_t unit_world_y = 0;
    int16_t stack_size = 0;
    int16_t unit_idx = 0;
    int16_t return_value = 0;

    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: BEGIN: Stack_Can_Shift_Plane(unit_stack_unit_idx = %d, map_plane = %d)", __FILE__, __LINE__, unit_stack_unit_idx, map_plane);

    unit_idx = unit_stack_unit_idx;

    return_value = -1;  // ¿ ST_SUCCESS ?

    Get_Active_Stack_Movement_Modes(&movement_mode_flags[0]);

    if(Square_Is_Sailable(_UNITS[unit_idx].wx, _UNITS[unit_idx].wy, map_plane) == ST_TRUE)
    {
        return_value = -2;  // ¿ -2 ~== Non-Walking Terrain ?

        if(
            (movement_mode_flags[MM_SWIMMING] > ST_FALSE)
            ||
            (movement_mode_flags[MM_SAILING] > ST_FALSE)
            ||
            (movement_mode_flags[MM_FLYING] > ST_FALSE)
        )
        {
            return_value = -1;  // ¿ ST_SUCCESS ?
        }
    }

    if(return_value == -1)
    {
        unit_world_x = _UNITS[unit_idx].wx;
        unit_world_y = _UNITS[unit_idx].wy;
        lair_idx = Square_Has_Lair(unit_world_x, unit_world_y, map_plane);
        if(lair_idx != -1)
        {
            return_value = -2;
        }
        else
        {
            city_idx = Square_Has_City(unit_world_x, unit_world_y, map_plane);
            if(city_idx != -1)
            {
                /* OGBUG  stack_size and stack_array are never set on this path (only the non-city branch below fills them): the Spell Ward test gets stack leftovers, not the travelling units (_unit_stack[]) */
                city_has_spellward = Stack_Blocked_By_Spell_Ward(city_idx, &stack_size, &stack_array[0]);
                if(city_has_spellward == ST_TRUE)
                {
                    return_value = -2;
                }
                else if(_CITIES[city_idx].owner_idx != _UNITS[unit_idx].owner_idx)
                {
                    return_value = -2;
                }
                else
                {
                    Player_Army_At_Square(unit_world_x, unit_world_y, map_plane, _UNITS[unit_idx].owner_idx, &stack_size, &stack_array[0]);
                    /* OGBUG  _unit_stack_count counts every unit of the selected stack, inactive (deselected / finished) ones too, though only the active ones shift: a partial stack onto a partly filled square can be refused although it would fit */
                    if((_unit_stack_count + stack_size) > MAX_STACK) { return_value = -2; }
                }
            }
            else
            {
                stack_size = 0;
                Enemy_Army_At_Square(unit_world_x, unit_world_y, map_plane, _UNITS[unit_idx].owner_idx, &stack_size, &stack_array[0]);
                if(stack_size > 0)
                {
                    return_value = -2;
                }
                else
                {
                    stack_size = 0;
                    Player_Army_At_Square(_UNITS[unit_idx].wx, _UNITS[unit_idx].wy, map_plane, _UNITS[unit_idx].owner_idx, &stack_size, &stack_array[0]);
                    /* OGBUG  _unit_stack_count counts every unit of the selected stack, inactive (deselected / finished) ones too, though only the active ones shift: a partial stack onto a partly filled square can be refused although it would fit */
                    if((_unit_stack_count + stack_size) > MAX_STACK) { return_value = -2; }
                }
            }
        }
    }

    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: END: Stack_Can_Shift_Plane(unit_stack_unit_idx = %d, map_plane = %d)", __FILE__, __LINE__, unit_stack_unit_idx, map_plane);

    return return_value;
}
