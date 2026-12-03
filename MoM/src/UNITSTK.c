
/*
    WIZARDS.EXE
        ovr061

MoO2
    Module: SHIPSTK
    Module: SHIPMOVE

*/

#include "../../STU/src/STU_DBG.h"
#include "../../STU/src/STU_LOG.h"

#include "../../MoX/src/GENDRAW.h"
#include "../../MoX/src/MOM_DAT.h"
#include "../../MoX/src/MOX_DEF.h"
#include "../../MoX/src/MOX_TYPE.h"
#include "../../MoX/src/special.h"

#include "CITYCALC.h"
#include "../../MoX/src/random.h"
#include "MainScr.h"
#include "MainScr_Maps.h"
#include "Spellbook.h"
#include "Terrain.h"
#include "UNITTYPE.h"
#include "UnitMove.h"
#include "WZD_o059.h"

#include <assert.h>

#include "UNITSTK.h"



/*
    WIZARDS.EXE  ovr061
*/

// WZD o61p01
// AKA IDK_ActiveUnitStack_MovesOrPath_s53150()
/*
    Handles a left-click on a Unit in the Unit Window
    
    Mostly Just:
        _unit_stack[stack_idx].active = ST_FALSE || ST_TRUE

    May
        _active_stack_has_path = ST_FALSE;
        _UNITS[stack_unit_idx].Status = us_Ready;
        _UNITS[stack_unit_idx].Finished = ST_FALSE;
        _UNITS[stack_unit_idx].Rd_Constr_Left = ST_UNDEFINED;
        _UNITS[stack_unit_idx].Finished = ST_TRUE;
        all_units_moved = ST_FALSE;
*/
void Update_Stack_Active(int16_t stack_idx)
{
    int16_t DEPR_Local_Flag = 0;
    int16_t itr_unit_stack_count = 0;
    int16_t active_unit_stack_count = 0;
// stack_idx= word ptr  6

    int16_t stack_unit_idx = 0;
    int16_t itr_stack = 0;

    stack_unit_idx = _unit_stack[stack_idx].unit_idx;

    if(
        (_UNITS[stack_unit_idx].Status != us_ReachedDest)  /* "DONE" */
        &&
        (_UNITS[stack_unit_idx].moves2 >= 1)
    )
    {

        if(
            (reset_active_stack == ST_TRUE)
            &&
            (_unit_stack_count > 1)
            &&
            (_UNITS[stack_unit_idx].Status != us_Casting)
        )
        {

            active_unit_stack_count = 0;

            for(itr_stack = 0; itr_stack < _unit_stack_count; itr_stack++)
            {

                if(_unit_stack[itr_stack].active == ST_TRUE)
                {

                    active_unit_stack_count++;

                }

            }

            if(active_unit_stack_count > 1)
            {

                for(itr_stack = 0; itr_stack < _unit_stack_count; itr_stack++)
                {

                    _unit_stack[itr_stack].active = ST_FALSE;

                }
            }


        }

        reset_active_stack = ST_FALSE;

        stack_unit_idx = _unit_stack[stack_idx].unit_idx;

        if(_unit_stack[stack_idx].active == ST_FALSE)
        {

            if(_UNITS[stack_unit_idx].Status > us_Ready)
            {

                if(_UNITS[stack_unit_idx].moves2 > 0)
                {

                    DEPR_Local_Flag = ST_TRUE;

                    if(DEPR_Local_Flag == ST_TRUE)
                    {

                        _unit_stack[stack_idx].active = ST_TRUE;

                        if(_UNITS[stack_unit_idx].Status == us_GOTO)
                        {

                            _active_stack_has_path = ST_FALSE;

                        }
                        _UNITS[stack_unit_idx].Status = us_Ready;
                        _UNITS[stack_unit_idx].Finished = ST_FALSE;
                        _UNITS[stack_unit_idx].Rd_Constr_Left = ST_UNDEFINED;

                        if(_UNITS[stack_unit_idx].moves2 >= 1)
                        {

                            all_units_moved = ST_FALSE;

                            Reset_Draw_Active_Stack(); 

                        }
                        else
                        {

                            _unit_stack[stack_idx].active = ST_FALSE;

                            _UNITS[stack_unit_idx].Finished = ST_TRUE;

                        }

                    }

                }

            }
            else
            {

                if(_UNITS[stack_unit_idx].moves2 <= 0)
                {

                    _unit_stack[stack_idx].active = ST_FALSE;

                }
                else
                {

                    _unit_stack[stack_idx].active = ST_TRUE;

                }

            }

        }
        else
        {

            _unit_stack[stack_idx].active = ST_FALSE;

        }



        if(_UNITS[stack_unit_idx].Finished == ST_TRUE)
        {

            _unit_stack[stack_idx].active = ST_FALSE;

        }

        Stack_Moves_Active();

        Set_Unit_Action_Special();

    }

}



// WZD o61p02
// AKA Do_Move_Stack()
int16_t Move_Stack(int16_t move_x, int16_t move_y, int16_t player_idx, int16_t * map_x, int16_t * map_y, int16_t * map_p)
{
    int16_t unit_array[MAX_STACK] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, };
    int16_t unit_array_count = 0;
    int16_t unit_p = 0;
    int16_t unit_y = 0;
    int16_t unit_x = 0;
    int16_t movement_points_available = 0;
    int16_t move_type = 0;
    int16_t unit_idx = 0;

    int16_t itr_units = 0;

    assert(*map_x >= WORLD_XMIN && *map_x <= WORLD_XMAX);  /*  0 & 59 */
    assert(*map_y >= WORLD_YMIN && *map_y <= WORLD_YMAX);  /*  0 & 39 */

    move_type = 0;

    if(move_y != WORLD_YMIN && move_y != WORLD_YMAX)
    {
        Build_Moveable_Stack(&unit_array_count, &unit_array[0]);

        { int16_t _prev_unit_dbg = _unit; _unit = unit_array[0];
          LOG_INFO(LOG_CAT_GENERAL, "[_unit ASSIGN] %d -> %d", _prev_unit_dbg, _unit); }

        if(_stack_selection_changed == ST_TRUE)
        {
            _stack_selection_changed = ST_FALSE;
            _move_stack_hook_called = ST_FALSE;
        }
        if(_move_stack_hook_called == ST_FALSE)
        {
            o58p03_empty_function();
        }

        assert(*map_x >= WORLD_XMIN && *map_x <= WORLD_XMAX);  /*  0 & 59 */
        assert(*map_y >= WORLD_YMIN && *map_y <= WORLD_YMAX);  /*  0 & 39 */

        Move_Units(player_idx, move_x, move_y, move_type, map_x, map_y, *map_p, unit_array_count, &unit_array[0]);


        unit_idx = _unit;
        unit_x = _UNITS[unit_idx].wx;
        unit_y = _UNITS[unit_idx].wy;
        unit_p = _UNITS[unit_idx].wp;


        o62p01_empty_function(player_idx);
        movement_points_available = Stack_Moves();


        o62p01_empty_function(player_idx);
        Select_Unit_Stack(player_idx, map_x, map_y, *map_p, unit_x, unit_y);
        movement_points_available = Stack_Moves();


        if(movement_points_available < 1)
        {
            for(itr_units = 0; itr_units < unit_array_count; itr_units++)
            {
                if(_UNITS[unit_array[itr_units]].Status == us_Ready)
                {
                    _UNITS[unit_array[itr_units]].Finished = ST_TRUE;
                    _UNITS[unit_array[itr_units]].Status = us_ReachedDest;
                }
            }

            WIZ_NextIdleStack(player_idx, map_x, map_y, map_p);
        }

        Set_Unit_Draw_Priority();
        Reset_Stack_Draw_Priority();
        Set_Entities_On_Map_Window(*map_x, *map_y, *map_p);
        o59p10_empty_function();
        Reset_Draw_Active_Stack();
    }

    return ST_TRUE;
}

// WZD o61p03
/**
 * @brief Moves the selected unit's matching stack toward the requested destination.
 *
 * Builds a movement group from the selected unit's current square by matching
 * destination coordinates and road-construction state, then forwards that
 * group to Move_Units(). If every eligible unit in the group is actively road
 * building, the move is issued with the special road-building move mode.
 *
 * After the move attempt, units that failed to leave the origin square have
 * their pending movement order cleared when they are not road builders. The
 * routine then refreshes cached AI path data for the first remaining
 * non-road-building unit and, for the human player, updates the visible stack
 * and map rendering state.
 *
 * @param player_idx Owning player for the stack being moved.
 * @param unit_idx Lead unit used to identify the source square and original position.
 * @param dst_wx Destination world x coordinate.
 * @param dst_wy Destination world y coordinate.
 * @param map_x In-out pointer to the current map window x coordinate.
 * @param map_y In-out pointer to the current map window y coordinate.
 * @param map_p Current world plane for the move and path-cache update.
 *
 * @return ST_TRUE if Move_Units() reports a successful move, or ST_FALSE if no
 *         eligible units were found or the move could not be performed.
 *
 * @note This routine is used by automated stack progression, including
 *       next-idle-stack handling of pending goto orders.
 */
int16_t Stack_Move_To(int16_t player_idx, int16_t unit_idx, int16_t dst_wx, int16_t dst_wy, int16_t * map_x, int16_t * map_y, int16_t map_p)
{
    int16_t troops[MAX_STACK] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t roadbuilder_count = 0;
    int16_t unit_wy = 0;
    int16_t unit_wx = 0;
    int16_t did_move_stack = 0;
    int16_t troop_count = 0;
    int16_t Special_Move = 0;
    int16_t troop_unit_idx = 0;
    int16_t itr_troops = 0;
    struct s_UNIT * unit_ptr;

    TRACE_ENTER();

    /* Build the stack of units for moving, filtering for road builders if necessary */
    Build_RoadBuilder_Stack(&troop_count, &troops[0], dst_wx, dst_wy, player_idx, unit_idx);

    if(troop_count < 1)
    {
        return ST_FALSE;
    }

    roadbuilder_count = 0;
    Special_Move = 0;

    /* Count how many units in the stack are currently building roads */
    for (itr_troops = 0; itr_troops < troop_count; itr_troops++)
    {
        troop_unit_idx = troops[itr_troops];
        unit_ptr = &_UNITS[troop_unit_idx];

        if(unit_ptr->Rd_Constr_Left != ST_UNDEFINED)
        {
            roadbuilder_count++;
        }
    }

    /* If every unit in the stack is a road builder, set special move flag */
    if(roadbuilder_count == troop_count)
    {
        Special_Move = 2;  /* ¿ IIF 'Build Road' ? */
    }

    /* Store original location of the lead unit */
    unit_ptr = &_UNITS[unit_idx];
    unit_wx = (int16_t)unit_ptr->wx;
    unit_wy = (int16_t)unit_ptr->wy;

    /* Attempt to move the stack */
    did_move_stack = Move_Units(player_idx, dst_wx, dst_wy, Special_Move, map_x, map_y, map_p, troop_count, &troops[0]);

    /* Post-move logic: Check units that failed to move and reset their orders */
    for (itr_troops = 0; itr_troops < troop_count; itr_troops++)
    {
        unit_ptr = &_UNITS[troops[itr_troops]];
        /* If unit is still at original coordinates and isn't building a road */
        if((int16_t)unit_ptr->wx == unit_wx && (int16_t)unit_ptr->wy == unit_wy)
        {
            if(unit_ptr->Rd_Constr_Left == ST_UNDEFINED)
            {
                /* If unit was in GOTO or MOVE state and hasn't finished its turn */
                if((unit_ptr->Status == us_GOTO || unit_ptr->Status == us_Move) && unit_ptr->Finished == ST_FALSE)
                {
                    unit_ptr->Move_Failed = ST_TRUE;
                    unit_ptr->Status = us_Ready;
                    unit_ptr->dst_wx = 0;
                    unit_ptr->dst_wy = 0;
                }
            }
        }
    }
    /* Post-move pathing updates */
    for (itr_troops = 0; itr_troops < troop_count; itr_troops++)
    {
        unit_ptr = &_UNITS[troops[itr_troops]];
        /* Only process valid units that aren't road builders */
        if(unit_ptr->owner_idx != ST_UNDEFINED && unit_ptr->Rd_Constr_Left == ST_UNDEFINED)
        {
            if(unit_ptr->Status == us_Ready)
            {
                EMMDATAH_Map();
                Invalidate_AI_Move_Path(); /* Clears existing pathing data in EMS */
            }
            else
            {
                /* Recalculate and store long-range path */
                EMMDATAH_Map();
                Cache_AI_Move_Path(player_idx,
                    (int16_t)unit_ptr->wx,
                    (int16_t)unit_ptr->wy, 
                    (int16_t)unit_ptr->dst_wx,
                    (int16_t)unit_ptr->dst_wy, 
                    map_p,
                    &movepath_x_array[1],
                    &movepath_y_array[1],
                    movepath_cost_array);
            }
            /* Note: break-like behavior in assembly jump table suggests it exits loop after first path update for specific conditions */
            break;
        }
    }
    /* Refresh graphics if the moving player is the local player */
    if(player_idx == _current_player_idx)
    {
        o62p01_empty_function(player_idx);
        Set_Unit_Draw_Priority();
        Reset_Stack_Draw_Priority();
        Set_Entities_On_Map_Window(*map_x, *map_y, map_p);
        Reset_Draw_Active_Stack();
    }

    TRACE_EXIT();
    
    return did_move_stack;
}


// WZD o61p04
/*
updates _unit, in Next_Unit_Nearest_Available()
*/
void WIZ_NextIdleStack(int16_t player_idx, int16_t * map_x, int16_t * map_y, int16_t * map_p)
{
    int16_t niu_var8;
    int16_t next_unit_dst_wy;
    int16_t next_unit_dst_wx;
    int16_t next_unit_wy;
    int16_t next_unit_wx;
    int16_t all_done_none_available;
    int16_t done;
    int16_t next_unit_idx;

    niu_var8 = 0;

    all_done_none_available = ST_FALSE;

    done = ST_FALSE;

    Reset_Map_Draw();

    o62p01_empty_function(player_idx);

    while(done == ST_FALSE)
    {

        niu_next_stack_has_goto = ST_FALSE;

        all_done_none_available = Next_Unit_Nearest_Available(player_idx, map_p);  // updates `_unit`

        if(all_done_none_available == ST_TRUE)
        {
            all_units_moved = ST_TRUE;
            _active_stack_has_path = ST_FALSE;
            done = ST_TRUE;
        }
        else
        {
            next_unit_idx = _unit;  // just updated by Next_Unit_Nearest_Available()
            next_unit_wx = _UNITS[next_unit_idx].wx;
            next_unit_wy = _UNITS[next_unit_idx].wy;
            Select_Unit_Stack(player_idx, map_x, map_y, *map_p, next_unit_wx, next_unit_wy);  // calls Build_Unit_Stack() & Sort_Unit_Stack(); Sort_Unit_Stack() updates `_unit`;
        }

        // HERE: Found a Unit;  `_unit` has been updated;  and ?
        if(done == ST_FALSE)
        {
            done = ST_TRUE;

            // HERE:  Nay all_done_none_available / Yay GotNextUnit;  To be sure, assume we're good, but undo if this Unit is *busy* with a 'GOTO'
            // if it does have a 'GOTO' and that 'GOTO' is actually for 'Build Road', do some 'Build Road' process (which appears to update the map views)
            // or, not quite? cause the conditions are ORs?
            // @@Next_Unit_Goto
            if(_UNITS[_unit].Status == us_GOTO)
            {
                next_unit_dst_wx = _UNITS[_unit].dst_wx;
                next_unit_dst_wy = _UNITS[_unit].dst_wy;

                niu_next_stack_has_goto = ST_TRUE;

                // handling the end of the 'Go To' & 'Build Road'
                if(
                    (_UNITS[_unit].wx == next_unit_dst_wx)
                    &&
                    (_UNITS[_unit].wy == next_unit_dst_wy)
                    &&
                    (_UNITS[_unit].Rd_Constr_Left == ST_UNDEFINED)
                )
                {

                    _UNITS[_unit].Status = us_Ready;

                }
                else
                {

                    Allocate_Reduced_Map();
                    Stack_Move_To(player_idx, _unit, next_unit_dst_wx, next_unit_dst_wy, map_x, map_y, *map_p);
                    Allocate_Reduced_Map();

                }

                done = ST_FALSE;

            }
        }

    }  /* while(done == ST_FALSE) */

    if(all_units_moved == ST_FALSE)
    {
        next_unit_idx = _unit;
        next_unit_wx = _UNITS[next_unit_idx].wx;
        next_unit_wy = _UNITS[next_unit_idx].wy;
        Select_Unit_Stack(player_idx, map_x, map_y, *map_p, next_unit_wx, next_unit_wy);  // ...calls Build_Unit_Stack() & Sort_Unit_Stack(); Sort_Unit_Stack() updates `_unit`;
    }
    else
    {
        _unit_stack_count = 0;
        Set_Draw_Active_Stack_Always();
        Set_Entities_On_Map_Window(*map_x, *map_y, *map_p);
    }

    _stack_selection_changed = ST_TRUE;

}
/* GEMINI */
static void WIZ_NextIdleStack_GEMINI(int16_t player_idx, int16_t *map_x, int16_t *map_y, int16_t map_plane)
{
    int16_t unused_var_10 = 0;
    int16_t next_unit_dst_wy = 0;
    int16_t next_unit_dst_wx = 0;
    int16_t next_unit_wy = 0;
    int16_t next_unit_wx = 0;
    int16_t AllUnitsMoved = 0;
    int16_t done = 0;
    int16_t next_unit_idx = 0;

    /* Initialization */
    done = ST_FALSE;
    AllUnitsMoved = ST_FALSE;
    Reset_Map_Draw();
    
    o62p01_empty_function(player_idx);

    while(done == ST_FALSE)
    {
        niu_next_stack_has_goto = ST_FALSE;
        
        AllUnitsMoved = Next_Unit_Nearest_Available(player_idx, &map_plane);

        if(AllUnitsMoved == ST_TRUE)
        {
            all_units_moved = ST_TRUE;         /* global: all_units_moved */
            _active_stack_has_path = ST_FALSE; /* global: _active_stack_has_path */
            done = ST_TRUE;
        }
        else
        {
            next_unit_idx = _unit; /* global: current active unit index */
            
            /* Accessing _UNITS array: sizeof(s_UNIT) is 32 bytes (shl 5) */
            next_unit_wx = _UNITS[next_unit_idx].wx;
            next_unit_wy = _UNITS[next_unit_idx].wy;

            Select_Unit_Stack(player_idx, map_x, map_y, map_plane, next_unit_wx, next_unit_wy);

            if(done == ST_FALSE)
            {
                done = ST_TRUE; /* default to exit loop unless unit is in GOTO mode */

                if(_UNITS[_unit].Status == us_GOTO)
                {
                    next_unit_dst_wx = _UNITS[_unit].dst_wx;
                    next_unit_dst_wy = _UNITS[_unit].dst_wy;
                    niu_next_stack_has_goto = ST_TRUE;

                    /* Check if unit reached destination and is not busy with road construction */
                    if((_UNITS[_unit].wx == next_unit_dst_wx) && 
                        (_UNITS[_unit].wy == next_unit_dst_wy) && 
                        (_UNITS[_unit].Rd_Constr_Left == (int8_t)ST_UNDEFINED))
                    {
                        _UNITS[_unit].Status = us_Ready;
                    }
                    else
                    {
                        Allocate_Reduced_Map();
                        Stack_Move_To(player_idx, _unit, next_unit_dst_wx, next_unit_dst_wy, map_x, map_y, map_plane);
                        Allocate_Reduced_Map();
                    }
                    
                    /* Force loop to check for the next available unit after move attempt */
                    done = ST_FALSE;
                }
            }
        }
    }

    if(all_units_moved == ST_FALSE)
    {
        next_unit_idx = _unit;
        next_unit_wx = _UNITS[next_unit_idx].wx;
        next_unit_wy = _UNITS[next_unit_idx].wy;
        
        Select_Unit_Stack(player_idx, map_x, map_y, map_plane, next_unit_wx, next_unit_wy);
    }
    else
    {
        _unit_stack_count = 0;
        Set_Draw_Active_Stack_Always();
        
        /* Dereferencing map pointers for window update */
        Set_Entities_On_Map_Window(*map_x, *map_y, map_plane);
    }

    _stack_selection_changed = ST_TRUE;
}


// WZD o61p05
/*
OON XREF:  WIZ_NextIdleStack()

    returns {F,T} 

    next nearest available unit
        from _active_world_x, _active_world_y
    sets _unit, _active_world_x, _active_world_y
    may set _map_plane

    ~== *available* / *selectable*
        Finished != ST_TRUE

How to not keep selecting the same waiting stack/unit?

*/
int16_t Next_Unit_Nearest_Available(int16_t player_idx, int16_t * map_plane)
{
    int16_t uu_flag;
    int16_t tried_other_plane;
    int16_t itr_wait_units;
    int16_t Closest_Active_Unit;
    int16_t Closest_Active_Dist;
    int16_t Closest_Waiting_Unit;
    int16_t Closest_Waiting_Dist;
    int16_t itr_units;
    int16_t delta;
    int16_t all_done_none_available;
    int16_t done;
    int16_t current_world_plane;

    current_world_plane = *map_plane;

    Closest_Waiting_Dist = 1000;
    Closest_Waiting_Unit = ST_UNDEFINED;
    Closest_Active_Dist = 1000;
    Closest_Active_Unit = ST_UNDEFINED;

    tried_other_plane = ST_FALSE;

    uu_flag = ST_UNDEFINED;

    all_done_none_available = ST_FALSE;

    done = ST_FALSE;

    itr_units = 0;

    while(done == ST_FALSE)
    {
        assert(itr_units < MAX_UNIT_COUNT);
        assert(_units != 0);

        if(
            (_UNITS[itr_units].owner_idx == player_idx)
            &&
            (
                (_UNITS[itr_units].wp == current_world_plane)
                ||
                (_UNITS[itr_units].in_tower == ST_TRUE)
            )
            &&
            (_UNITS[itr_units].owner_idx != ST_UNDEFINED)  /* ¿ not dead / disbanded / banished / unsummoned ? */
            &&
            (_UNITS[itr_units].Finished == ST_FALSE)
        )
        {
            // TODO  figure out how to deal with delta being 0 for the previously select stack that set _active_world_x,y
            delta = Delta_XY_With_Wrap(_active_world_x, _active_world_y, _UNITS[itr_units].wx, _UNITS[itr_units].wy, WORLD_WIDTH);

            if(_UNITS[itr_units].Status == us_Wait)
            {
                // BUGBUG  reselects the same Unit  ... add logic/flag to allow currently selected unit to not be the next selected unit  ¿ or, just `itr_units != _unit` ?
                if(Closest_Waiting_Dist > delta)
                {
                    Closest_Waiting_Dist = delta;
                    Closest_Waiting_Unit = itr_units;
                }
            }
            else
            {
                if((_UNITS[itr_units].Status != us_Purify) && (_UNITS[itr_units].Status != us_Unknown_100))
                {
                    if(Closest_Active_Dist > delta)
                    {
                        Closest_Active_Dist = delta;
                        Closest_Active_Unit = itr_units;
                    }
                }
            }
        }

        itr_units++;
        // HERE: we've iterated through all of the units
        // processed unit count == total unit count
        if(itr_units == _units)
        {
            if(Closest_Active_Unit != ST_UNDEFINED)
            {
                done = ST_TRUE;
                
                if(current_world_plane == 2)
                {
                    current_world_plane = 0;
                }

                *map_plane = current_world_plane;

                { int16_t _prev_unit_dbg = _unit; _unit = Closest_Active_Unit;
                  LOG_INFO(LOG_CAT_GENERAL, "[_unit ASSIGN] %d -> %d", _prev_unit_dbg, _unit); }

                _active_world_x = _UNITS[_unit].wx;
                _active_world_y = _UNITS[_unit].wy;
            }
            /* OGBUG  the waiting units of this plane are taken (and every waiting unit reset to us_Ready) before the other plane is tried: after Wait the selection keeps cycling this plane's waiting units, and ready units on the other plane are never offered */
            else if(Closest_Waiting_Unit != ST_UNDEFINED)
            {
                if(current_world_plane == 2)
                {
                    current_world_plane = 0;
                }

                *map_plane = current_world_plane;

                { int16_t _prev_unit_dbg = _unit; _unit = Closest_Waiting_Unit;
                  LOG_INFO(LOG_CAT_GENERAL, "[_unit ASSIGN] %d -> %d", _prev_unit_dbg, _unit); }

                done = ST_TRUE;
                
                _active_world_x = _UNITS[_unit].wx;
                _active_world_y = _UNITS[_unit].wy;

                for(itr_wait_units = 0; itr_wait_units < _units; itr_wait_units++)
                {
                    if(_UNITS[itr_wait_units].owner_idx == player_idx)
                    {
                        if(_UNITS[itr_wait_units].Status == us_Wait)
                        {
                            UNITS_STATUS(itr_wait_units, us_Ready);
                        }
                    }
                }
            }
            else if(tried_other_plane != ST_TRUE)
            {
                tried_other_plane = ST_TRUE;
                current_world_plane = ((current_world_plane + 1) % 2);
                Closest_Waiting_Dist = 1000;
                Closest_Waiting_Unit = ST_UNDEFINED;
                Closest_Active_Dist = 1000;
                Closest_Active_Unit = ST_UNDEFINED;
                uu_flag = ST_UNDEFINED;
                itr_units = 0;
            }
            else
            {
                done = ST_TRUE;
                all_done_none_available = ST_TRUE;  // FAILED!!  tried both planes, neither Closest_Active_Unit nor Closest_Waiting_Unit
            }
        }
    }

    return all_done_none_available;
}
/* GEMINI */
static int Next_Unit_Nearest_Available__GEMINI(int player_idx, int /* near */ *map_plane)
{
    int uu_flag;
    int tried_other_plane;
    int itr_wait_units;
    int Closest_Active_Unit;
    int Closest_Active_Dist;
    int Closest_Waiting_Unit;
    int Closest_Waiting_Dist;
    int itr_units;
    int delta;
    int all_done_none_available;
    int done;
    int _DI_map_plane;
    int _SI_unit_idx;

    Closest_Waiting_Dist = 1000;
    Closest_Waiting_Unit = ST_UNDEFINED;
    Closest_Active_Dist = 1000;
    Closest_Active_Unit = ST_UNDEFINED;
    tried_other_plane = ST_FALSE;
    _DI_map_plane = *map_plane;
    uu_flag = ST_UNDEFINED;
    all_done_none_available = ST_FALSE;
    done = ST_FALSE;
    itr_units = 0;

    while(done == ST_FALSE)
    {
        _SI_unit_idx = itr_units;
        
        if(_UNITS[_SI_unit_idx].owner_idx != player_idx)
        {
            goto Check_Itr_Units;
        }

        if(_UNITS[_SI_unit_idx].wp != _DI_map_plane && _UNITS[_SI_unit_idx].in_tower != ST_TRUE)
        {
            goto Check_Itr_Units;
        }

        if(_UNITS[_SI_unit_idx].owner_idx == ST_UNDEFINED)
        {
            goto Check_Itr_Units;
        }

        if(_UNITS[_SI_unit_idx].Finished != ST_FALSE)
        {
            goto Check_Itr_Units;
        }

        delta = Delta_XY_With_Wrap(_active_world_x, _active_world_y, _UNITS[_SI_unit_idx].wx, _UNITS[_SI_unit_idx].wy, WORLD_WIDTH);

        if(_UNITS[_SI_unit_idx].Status == us_Wait)
        {
            if(Closest_Waiting_Dist > delta)
            {
                Closest_Waiting_Dist = delta;
                Closest_Waiting_Unit = _SI_unit_idx;
            }
            goto Check_Itr_Units;
        }
        else if(_UNITS[_SI_unit_idx].Status == us_Purify)
        {
            goto Check_Itr_Units;
        }
        else if(_UNITS[_SI_unit_idx].Status == us_Unknown_100)
        {
            goto Check_Itr_Units;
        }
        
        if(Closest_Active_Dist > delta)
        {
            Closest_Active_Dist = delta;
            Closest_Active_Unit = _SI_unit_idx;
        }

Check_Itr_Units:
        itr_units++;
        
        if(itr_units == _units)
        {
            if(Closest_Active_Unit != ST_UNDEFINED)
            {
                done = ST_TRUE;
                
                if(_DI_map_plane == 2)
                {
                    _DI_map_plane = 0;
                }
                
                *map_plane = _DI_map_plane;
                _unit = Closest_Active_Unit;
                _active_world_x = _UNITS[_unit].wx;
                _active_world_y = _UNITS[_unit].wy;
            }
            else if(Closest_Waiting_Unit != ST_UNDEFINED)
            {
                if(_DI_map_plane == 2)
                {
                    _DI_map_plane = 0;
                }
                
                *map_plane = _DI_map_plane;
                _unit = Closest_Waiting_Unit;
                done = ST_TRUE;
                _active_world_x = _UNITS[_unit].wx;
                _active_world_y = _UNITS[_unit].wy;
                
                for (itr_wait_units = 0; itr_wait_units < _units; itr_wait_units++)
                {
                    if(_UNITS[itr_wait_units].owner_idx == player_idx && _UNITS[itr_wait_units].Status == us_Wait)
                    {
                        _UNITS[itr_wait_units].Status = us_Ready;
                    }
                }
            }
            else
            {
                if(tried_other_plane != ST_TRUE)
                {
                    tried_other_plane = ST_TRUE;
                    _DI_map_plane = (_DI_map_plane + 1) % 2;
                    Closest_Waiting_Dist = 1000;
                    Closest_Waiting_Unit = ST_UNDEFINED;
                    Closest_Active_Dist = 1000;
                    Closest_Active_Unit = ST_UNDEFINED;
                    uu_flag = ST_UNDEFINED;
                    itr_units = 0;
                }
                else
                {
                    done = ST_TRUE;
                    all_done_none_available = ST_TRUE;
                }
            }
        }
    }

    return all_done_none_available;
}


// WZD o61p06
/*
    sets special_action_flag to {build,settle,purify,merge}
*/
void Set_Unit_Action_Special(void)
{
    int16_t troops[MAX_STACK] = {0,0,0,0,0,0,0,0,0};  // HACK? ...as compiled?
    int16_t troop_count;

    special_action_flag = ST_UNDEFINED;

    Active_Unit_Stack(&troop_count, &troops[0]);

    // sets special_action_flag to 0
    Unit_Action_Special_Build(troop_count, &troops[0]);

    // sets special_action_flag to 1
    Unit_Action_Special_Settle(troop_count, &troops[0]);

    // sets special_action_flag to 2
    Unit_Action_Special_Purify(troop_count, &troops[0]);

    // sets special_action_flag to 9
    Unit_Action_Special_Meld(troop_count, &troops[0]);

}

// WZD o61p07
/*
    count of Units in Stack with 'active'
    inout of count of units
    inout of array of unit indices
*/
void Active_Unit_Stack(int16_t * troop_count, int16_t troops[])
{
    int16_t itr_stack;

    *troop_count = 0;

    for(itr_stack = 0; itr_stack < _unit_stack_count; itr_stack++)
    {
        if(_unit_stack[itr_stack].active == ST_TRUE)
        {
            troops[*troop_count] = _unit_stack[itr_stack].unit_idx;
            *troop_count += 1;
        }
    }

}

// WZD o61p08
/*

*/
void Build_Moveable_Stack(int16_t * troop_count, int16_t troops[])
{
    int16_t moveable_troops[MAX_STACK] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    int16_t boatriders[MAX_STACK] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    int16_t transport_load = 0;
    int16_t boatriders_idx = 0;
    int16_t transport_capacity = 0;
    int16_t boatrider_count = 0;
    int16_t stack_has_transport = 0;
    int16_t moveable_troop_count = 0;
    int16_t l_troop_count = 0;
    int16_t itr_stack = 0;
    int16_t itr_boatriders = 0;
    stack_has_transport = ST_FALSE;
    transport_capacity = 0;
    for(itr_stack = 0; itr_stack < _unit_stack_count; itr_stack++)
    {
        if(
            (_unit_stack[itr_stack].active == ST_TRUE)
            &&
            (_UNITS[_unit_stack[itr_stack].unit_idx].Status != us_GOTO)
            &&
            (_unit_type_table[_UNITS[_unit_stack[itr_stack].unit_idx].type].Transport > 0)
        )
        {
            stack_has_transport = ST_TRUE;
            transport_capacity += _unit_type_table[_UNITS[_unit_stack[itr_stack].unit_idx].type].Transport;
        }
    }
    if(stack_has_transport == ST_TRUE)
    {
        l_troop_count = 0;
        moveable_troop_count = 0;
        for(itr_stack = 0; itr_stack < _unit_stack_count; itr_stack++)
        {
            if(
                (_unit_stack[itr_stack].active == ST_TRUE)
                &&
                (_UNITS[_unit_stack[itr_stack].unit_idx].Status != us_GOTO)
                &&
                (_unit_type_table[_UNITS[_unit_stack[itr_stack].unit_idx].type].Transport > 0)
            )
            {
                troops[moveable_troop_count] = _unit_stack[itr_stack].unit_idx;  // just boats, active, non-goto
                moveable_troop_count++;
            }
            moveable_troops[l_troop_count] = _unit_stack[itr_stack].unit_idx;  // all, active, non-goto
            l_troop_count++;
        }
        l_troop_count = moveable_troop_count;
        if(Square_Has_City(_UNITS[_unit_stack[0].unit_idx].wx, _UNITS[_unit_stack[0].unit_idx].wy, _UNITS[_unit_stack[0].unit_idx].wp) == ST_UNDEFINED)
        {
            for(itr_boatriders = 0; itr_boatriders < MAX_STACK; itr_boatriders++)
            {
                boatriders[itr_boatriders] = ST_UNDEFINED;
            }
            boatrider_count = Army_Boatriders(_unit_stack_count, &moveable_troops[0], &boatriders[0]);
            if(boatrider_count > 0)
            {
                l_troop_count = moveable_troop_count;
                boatriders_idx = 0;
                transport_load = 0;
                for(itr_stack = 0; itr_stack < _unit_stack_count; itr_stack++)
                {
                    /* OGBUG  boatriders_idx only advances when a boat rider is taken: the first boat rider left over (boats full, not a hero) stops the matching, so every later boat rider, heroes too, stays behind */
                    if(boatriders[boatriders_idx] == _unit_stack[itr_stack].unit_idx)
                    {
                        if(
                            (transport_load < transport_capacity) ||
                            (_UNITS[_unit_stack[itr_stack].unit_idx].type <= ut_Chosen)  /* Hero Unit */
                        )
                        {
                            troops[l_troop_count] = _unit_stack[itr_stack].unit_idx;
                            l_troop_count++;
                            boatriders_idx++;
                            if( _UNITS[_unit_stack[itr_stack].unit_idx].type > ut_Chosen)  /* Hero Unit */
                            {
                                transport_load++;
                            }
                        }
                    }
                }
                /* the same shape as Build_RoadBuilder_Stack */
                for(itr_stack = 0; itr_stack < _unit_stack_count; itr_stack++)
                {
                    if(
                        (Unit_Has_AirTravel_Item(_unit_stack[itr_stack].unit_idx) == ST_TRUE) ||
                        (Unit_Has_WaterTravel_Item(_unit_stack[itr_stack].unit_idx) == ST_TRUE) ||
                        (Unit_Has_Swimming(_unit_stack[itr_stack].unit_idx) == ST_TRUE) ||
                        (Unit_Has_WindWalking(_unit_stack[itr_stack].unit_idx) == ST_TRUE) ||
                        (Unit_Has_AirTravel(_unit_stack[itr_stack].unit_idx) == ST_TRUE))
                    {
                        /* OGBUG  a self-propelled unit on us_GOTO is left behind */
                        if(_UNITS[_unit_stack[itr_stack].unit_idx].Status != us_GOTO)
                        {
                            troops[l_troop_count] = _unit_stack[itr_stack].unit_idx;
                            l_troop_count++;
                        }
                    }
                }
            }
            else  /* !(boatrider_count > 0) */
            {
                // HERE: Yay TransPort, Nay City, Nay LandLubbers
                if(l_troop_count < _unit_stack_count)
                {
                    for(itr_stack = 0; itr_stack < _unit_stack_count; itr_stack++)
                    {
                        /* OGBUG  Army_Boatriders() found no unit that needs carrying: every non-transport unit comes along, active or not, EXCEPT a unit on us_GOTO, which stays behind */
                        if((_UNITS[_unit_stack[itr_stack].unit_idx].Status != us_GOTO) && (_unit_type_table[_UNITS[_unit_stack[itr_stack].unit_idx].type].Transport < 1))
                        {
                            troops[l_troop_count] = _unit_stack[itr_stack].unit_idx;
                            l_troop_count++;
                        }
                    }
                }
            }
        }
    }
    else  /* (stack_has_transport != ST_TRUE) */
    {
        // HERE:  no boats means we're on land
        l_troop_count = 0;
        for(itr_stack = 0; itr_stack < _unit_stack_count; itr_stack++)
        {
            if((_unit_stack[itr_stack].active == ST_TRUE) && (_UNITS[_unit_stack[itr_stack].unit_idx].Status != us_GOTO))
            {
                troops[l_troop_count] = _unit_stack[itr_stack].unit_idx;
                l_troop_count++;
            }
        }
    }
    *troop_count = l_troop_count;
}



// WZD o61p09
/*
OON XREF:  RdBd_UNIT_MoveStack_WIP()

; select the stack of units from a square that match the
; destination and road building left of the specified
; unit, and fill out the return values accordingly;
; accounting for transport units if the square has any,
; and only returning these if the square has a city on it
; BUG: considers Non_Corporeal units to be landlubbers
; that require transport to cross oceans

*/
void Build_RoadBuilder_Stack(int16_t * troop_count, int16_t troops[], int16_t dst_wx, int16_t dst_wy, int16_t player_idx, int16_t unit_idx)
{
    int16_t entire_stack_copy[MAX_STACK] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t boatriders[MAX_STACK] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t entire_stack[MAX_STACK] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t unit_roadbuild_count = 0;
    int16_t Unused_Local = 0;
    int16_t passenger_count = 0;
    int16_t boatrider_idx = 0;
    int16_t transport_capacity = 0;
    int16_t boatrider_count = 0;
    int16_t stack_has_transport = 0;
    int16_t unit_wp = 0;
    int16_t unit_wy = 0;
    int16_t unit_wx = 0;
    int16_t entire_stack_count = 0;
    int16_t boat_count = 0;
    int16_t l_troop_count = 0;
    int16_t itr_units = 0;  // _SI_
    int16_t itr = 0;  // _SI_


    unit_wx = _UNITS[unit_idx].wx;

    unit_wy = _UNITS[unit_idx].wy;

    unit_wp = _UNITS[unit_idx].wp;

    unit_roadbuild_count = _UNITS[unit_idx].Rd_Constr_Left;

    entire_stack_count = 0;

    for(itr_units = 0; itr_units < _units; itr_units++)
    {

        if(
            (_UNITS[itr_units].wp == unit_wp)
            &&
            (_UNITS[itr_units].wx == unit_wx)
            &&
            (_UNITS[itr_units].wy == unit_wy)
            &&
            (_UNITS[itr_units].owner_idx == player_idx))
        {

            entire_stack[entire_stack_count] = itr_units;

            entire_stack_count++;

        }

    }

    l_troop_count = 0;

    stack_has_transport = ST_FALSE;

    transport_capacity = 0;

    for(itr = 0; itr < entire_stack_count; itr++)
    {

        unit_idx = entire_stack[itr];

        if(
            (
                (_UNITS[unit_idx].Status == us_GOTO)
                ||
                (_UNITS[unit_idx].Status == us_Move)
            )
            &&
            (_UNITS[unit_idx].dst_wx == dst_wx)
            &&
            (_UNITS[unit_idx].dst_wy == dst_wy)
            &&
            (_unit_type_table[_UNITS[unit_idx].type].Transport > 0)
        )
        {

            stack_has_transport = ST_TRUE;

            transport_capacity += _unit_type_table[_UNITS[unit_idx].type].Transport;

        }
    }

    if(stack_has_transport == ST_TRUE)
    {

        l_troop_count = 0;

        boat_count = 0;

        for(itr = 0; itr < entire_stack_count; itr++)
        {

            unit_idx = entire_stack[itr];

            if(
                (
                    (_UNITS[unit_idx].Status == us_GOTO)
                    ||
                    (_UNITS[unit_idx].Status == us_Move)
                )
                &&
                (_UNITS[unit_idx].dst_wx == dst_wx)
                &&
                (_UNITS[unit_idx].dst_wy == dst_wy)
                &&
                (_unit_type_table[_UNITS[unit_idx].type].Transport > 0)
            )
            {

                troops[boat_count] = unit_idx;

                boat_count++;

            }

            entire_stack_copy[l_troop_count] = unit_idx;  // just a copy of the initial, entire stack

            l_troop_count++;

        }

        l_troop_count = boat_count;

        if(Square_Has_City(unit_wx, unit_wy, unit_wp) == ST_UNDEFINED)
        {

            for(itr = 0; itr < MAX_STACK; itr++)
            {

                boatriders[itr] = ST_UNDEFINED;

            }

            boatrider_count = Army_Boatriders(entire_stack_count, &entire_stack_copy[0], &boatriders[0]);

            Unused_Local = 0;

            if(boatrider_count > 0)
            {

                l_troop_count = boat_count;

                boatrider_idx = 0;

                passenger_count = 0;

                for(itr = 0; itr < entire_stack_count; itr++)
                {
                    unit_idx = entire_stack[itr];
                    /* OGBUG  heroes are tested against transport capacity before the hero test; once the boats are full a hero is left behind, though it never takes a seat */
                    /* OGBUG  passenger_count <= transport_capacity (Build_Moveable_Stack() uses <): on Go To the boats take one non-hero unit more than their capacity, e.g. 3 on a boat with room for 2 */
                    if((boatriders[boatrider_idx] == unit_idx) && (passenger_count <= transport_capacity))
                    {
                        troops[l_troop_count] = unit_idx;
                        l_troop_count++;
                        boatrider_idx++;
                        if(_UNITS[unit_idx].type > ut_Chosen)
                        {
                            passenger_count++;
                        }
                    }
                }

                for(itr = 0; itr < entire_stack_count; itr++)
                {

                    // TODO  macro - does or does not need a seat on a boat
                    if(
                        (Unit_Has_AirTravel_Item(entire_stack[itr]) == ST_TRUE)
                        ||
                        (Unit_Has_WaterTravel_Item(entire_stack[itr]) == ST_TRUE)
                        ||
                        (Unit_Has_Swimming(entire_stack[itr]) == ST_TRUE)
                        ||
                        (Unit_Has_WindWalking(entire_stack[itr]) == ST_TRUE)
                        ||
                        (Unit_Has_AirTravel(entire_stack[itr]) == ST_TRUE)
                    )
                    {

                        troops[l_troop_count] = entire_stack[itr];

                        l_troop_count++;

                    }

                }

            }  /* if(boatrider_count > 0) */
            else
            {

                if(l_troop_count < entire_stack_count)
                {

                    for(itr = 0; itr < entire_stack_count; itr++)
                    {

                        if(_unit_type_table[_UNITS[entire_stack[itr]].type].Transport < 1)
                        {

                            troops[l_troop_count] = entire_stack[itr];

                            l_troop_count++;

                        }

                    }

                }

            }  /* if(boatrider_count > 0) { ... } else */

        }  /* if(Square_Has_City(unit_wx, unit_wy, unit_wp) == ST_UNDEFINED) */

    }  /* if(stack_has_transport == ST_TRUE) */
    else
    {

        l_troop_count = 0;

        for(itr = 0; itr < entire_stack_count; itr++)
        {

            unit_idx = entire_stack[itr];

            if(
                (
                    (_UNITS[unit_idx].Status == us_GOTO)
                    ||
                    (_UNITS[unit_idx].Status == us_Move)
                )
                &&
                (_UNITS[unit_idx].dst_wx == dst_wx)
                &&
                (_UNITS[unit_idx].dst_wy == dst_wy)
                &&
                (_UNITS[unit_idx].moves2 > 0)
                &&
                (_UNITS[unit_idx].Rd_Constr_Left == unit_roadbuild_count)
            )
            {

                troops[l_troop_count] = unit_idx;

                l_troop_count++;

            }

        }

    }  /* if(stack_has_transport == ST_TRUE) { ... } else */

    *troop_count = l_troop_count;

}


// WZD o61p10
// drake178:  STK_BuildingPossible()
/*
; returns 1 if the stack is on a non-sailable square and
; has at least one unit with the construction ability;
; or 0 otherwise
; sets GUI_ExtraUnitAction to 0 if returning 1
*/
int16_t Unit_Action_Special_Build(int16_t troop_count, int16_t troops[])
{
    int16_t have_road_builders;
    int16_t unit_type;
    int16_t unit_idx;
    int16_t itr_troops;  // _DI_

    if(Square_Is_Sailable(_UNITS[troops[0]].wx, _UNITS[troops[0]].wy, _UNITS[troops[0]].wp) == ST_TRUE)
    {
        return ST_FALSE;
    }

    have_road_builders = ST_FALSE;

    for(itr_troops = 0; ((itr_troops < troop_count) && (have_road_builders == ST_FALSE)); itr_troops++)
    {
        unit_idx = troops[itr_troops];
        unit_type = _UNITS[unit_idx].type;
        if(_unit_type_table[unit_type].Construction > 0)
        {
            have_road_builders = ST_TRUE;
        }

    }

    if(have_road_builders != ST_TRUE)
    {
        return ST_FALSE;
    }
    else
    {
        special_action_flag = 0;
        return ST_TRUE;
    }

}


// WZD o61p11
/*
    sets special_action_flag
    returns {F,T} could 'Purify' 'Unit Action - Special
*/
int16_t Unit_Action_Special_Purify(int16_t troop_count, int16_t troops[])
{
    int16_t unit_wy;
    int16_t unit_wx;
    int16_t have_purifier;
    int16_t unit_type;
    int16_t unit_idx;
    int16_t itr_troops;  // _DI_

    have_purifier = ST_FALSE;

    for(itr_troops = 0; ((itr_troops < troop_count) && (have_purifier == ST_FALSE)); itr_troops++)
    {
        unit_idx = troops[itr_troops];
        unit_type = _UNITS[unit_idx].type;
        if((_unit_type_table[unit_type].Abilities & UA_PURIFY) != 0)
        {
            have_purifier = ST_TRUE;
        }
    }

    if(have_purifier != ST_TRUE)
    {
        return ST_FALSE;
    }

    unit_wx = _UNITS[troops[0]].wx;
    unit_wy = _UNITS[troops[0]].wy;

    if((_map_square_flags[((_map_plane * WORLD_SIZE) + (unit_wy * WORLD_WIDTH) + unit_wx)] & MSF_CORRUPTION) == MSF_CORRUPTION)
    {
        special_action_flag = 2;
        return ST_TRUE;
    }



    // C:\STU\devel\ReMoM\src\UNITSTK.C(1109) : warning C4715: 'Unit_Action_Special_Purify': not all control paths return a value
    return ST_FALSE;

}


// WZD o61p12
int16_t Unit_Action_Special_Meld(int16_t troop_count, int16_t troops[])
{
    int16_t guardian_spirit = 0;  /* asm: Guardian= word ptr -0Ch */
    int16_t node_idx = 0;
    int16_t Spirit = 0;
    int16_t unit_owner = 0;
    int16_t unit_type = 0;
    int16_t unit_idx = 0;
    int16_t itr_troops = 0;

    node_idx = Get_Map_Square_Magic_Node(_UNITS[troops[0]].wx, _UNITS[troops[0]].wy, _UNITS[troops[0]].wp);

    unit_owner = _UNITS[troops[0]].owner_idx;

    Spirit = ST_FALSE;
    guardian_spirit = ST_FALSE;

    if(node_idx == ST_UNDEFINED)
    {
        return ST_FALSE;
    }

//  for(itr_troops = 0; itr_troops < troop_count; itr_troops++)
//  {
//      unit_idx = troops[itr_troops];
//      unit_type = _UNITS[unit_idx].type;
//      if((_unit_type_table[unit_type].Abilities & UA_MELD) != 0)
//      {
//          // cmp     ax, es:[bx+(Guardian_Spirit*24h)+s_SPELL_DATA.Param0]
/* CLAUDE */  // ported in the REBUG block below
//          // TODO  if(_UNITS[unit_idx].type == spell_data_table[GUARDIAN_SPIRIT].Param0)
//          // TODO  melder_at_node = ST_TRUE;
//          // TODO  Spirit = ST_TRUE;
//          // TODO  break;
//          // TODO  else
//          // TODO  Spirit = ST_TRUE;
//          melder_at_node = ST_TRUE;
//          Spirit = ST_TRUE;
//      }

//      if(Spirit != ST_TRUE)
//      {
//          return ST_FALSE;
//      }

//      if(_NODES[node_idx].owner_idx != unit_owner)
//      {
//          if((_NODES[node_idx].flags & NF_WARPED) != 0)
//          {
//              return ST_FALSE;
//          }
//          else
//          {
//              special_action_flag = 9;
//              return ST_TRUE;
//          }
//      }
//      else
//      {
//          if((_NODES[node_idx].flags & NF_GUARDIAN) != 0)
//          {
//              return ST_FALSE;
//          }
//          else
//          {
//              if(melder_at_node != ST_TRUE)
//              {
//                  return ST_FALSE;
//              }
//              else
//              {
//                  special_action_flag = 9;
//                  return ST_TRUE;
//              }
//          }
//      }
//  }
    /* BEGIN:   REBUG */
    /* BEGIN:   CLAUDE */
    /* asm: the troop loop only sets the flags -- Guardian ([bp-0Ch]) and Spirit -- and breaks on a Guardian Spirit; the Spirit / node tests come after the loop.
       The reconstruction ran the tests inside the loop (a stack whose first unit cannot meld returned ST_FALSE) and set the Guardian flag for any melder (any melder could re-meld an own node). */
    for(itr_troops = 0; itr_troops < troop_count; itr_troops++)
    {
        unit_idx = troops[itr_troops];
        unit_type = _UNITS[unit_idx].type;
        if((_unit_type_table[unit_type].Abilities & UA_MELD) != 0)
        {
            if(_UNITS[unit_idx].type == spell_data_table[spl_Guardian_Spirit].unit_type)
            {
                guardian_spirit = ST_TRUE;
                Spirit = ST_TRUE;
                break;
            }
            else
            {
                Spirit = ST_TRUE;
            }
        }
    }

    if(Spirit != ST_TRUE)
    {
        return ST_FALSE;
    }

    if(_NODES[node_idx].owner_idx != unit_owner)
    {
        if((_NODES[node_idx].flags & NF_WARPED) != 0)
        {
            return ST_FALSE;
        }
        else
        {
            special_action_flag = 9;
            return ST_TRUE;
        }
    }
    else
    {
        if((_NODES[node_idx].flags & NF_GUARDIAN) != 0)
        {
            return ST_FALSE;
        }
        else
        {
            if(guardian_spirit != ST_TRUE)
            {
                return ST_FALSE;
            }
            else
            {
                special_action_flag = 9;
                return ST_TRUE;
            }
        }
    }
    /* END:     CLAUDE */
    /* END:     REBUG */



    // C:\STU\devel\ReMoM\src\UNITSTK.C(1190) : warning C4715: 'Unit_Action_Special_Meld': not all control paths return a value
    return ST_FALSE;

}

// WZD o61p13
/**
 * @brief Executes the meld special action for the currently active stack.
 *
 * Collects active units from the current selection into a temporary stack
 * buffer via Active_Unit_Stack(), then forwards that stack to
 * Army_Do_Meld() for node ownership resolution, guardian handling, and
 * meld-unit consumption.
 *
 * @return This function does not return a value. It may indirectly change
 *         node ownership/flags and may remove a meld unit through
 *         Army_Do_Meld().
 *
 * @note This wrapper contains no meld decision logic itself; it only gathers
 *       active-unit indices and delegates the operation.
 */
void Active_Army_Do_Meld(void)
{
    int16_t troops[MAX_STACK] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    int16_t troop_count = 0;
    Active_Unit_Stack(&troop_count, &troops[0]);
    Army_Do_Meld(troop_count, &troops[0]);
}


// WZD o61p14
/**
 * @brief Resolves node melding for an active stack on a magic node square.
 *
 * Uses the first unit in @p troops to identify the current node, rejects the
 * action if the stack is empty or the node is warped, then searches the stack
 * for a meld-capable unit to spend. If the node is neutral, already owned by
 * the acting player, or lacks a guardian flag, control is taken immediately.
 * If an enemy guardian is present, control is taken only on a 25% random roll;
 * failure triggers the guardian warning message.
 *
 * On success, the node owner is set to the acting player, and guardian status
 * is preserved/restored when the chosen meld unit is identified as a Guardian
 * Spirit type. The selected meld unit is always removed via Kill_Unit() at the
 * end of processing.
 *
 * @param troop_count Number of unit indices available in @p troops.
 * @param troops Array of unit indices representing the active stack.
 *
 * @return This function does not return a value. It may modify
 *         @c _NODES[node_idx].owner_idx, @c _NODES[node_idx].flags, display a
 *         warning message, and kill one unit.
 *
 * @note The current implementation preserves original behavior, including use
 *       of the lead unit context when selecting the unit consumed by melding.
 */
void Army_Do_Meld(int16_t troop_count, int16_t troops[])
{
    int16_t percentage = 0;
    int16_t did_take_node = 0;
    int16_t node_owner = 0;
    int16_t unit_owner = 0;
    int16_t node_has_garrison = 0;
    int16_t melder_unit_idx = 0;
    int16_t itr_troops = 0;
    int16_t unit_idx = 0;
    int16_t node_idx = 0;

    if(troop_count < 1)
    {
        return;
    }

    unit_idx = troops[0];

    node_idx = Get_Map_Square_Magic_Node(_UNITS[unit_idx].wx, _UNITS[unit_idx].wy, _UNITS[unit_idx].wp);

    if((_NODES[node_idx].flags & NF_WARPED) != 0)
    {
        return;
    }

    unit_owner = _UNITS[unit_idx].owner_idx;
    node_owner = _NODES[node_idx].owner_idx;

    node_has_garrison = ST_FALSE;
    melder_unit_idx = ST_UNDEFINED;
    for(itr_troops = 0; itr_troops < troop_count; itr_troops++)
    {
        unit_idx = troops[itr_troops];
        if((_unit_type_table[_UNITS[troops[itr_troops]].type].Abilities & UA_MELD) == 0)
        {
            continue;
        }
        if(_UNITS[unit_idx].type == spell_data_table[spl_Guardian_Spirit].unit_type)
        {
            melder_unit_idx = unit_idx;
            node_has_garrison = ST_TRUE;
            break;
        }
        else
        {
            melder_unit_idx = unit_idx;
        }
    }

    if(melder_unit_idx == ST_UNDEFINED)
    {
        return;
    }

    did_take_node = ST_FALSE;

    if(
        (node_owner == ST_UNDEFINED)
        ||
        (node_owner == unit_owner)
    )
    {
        did_take_node = ST_TRUE;
    }
    else
    {
        if((_NODES[node_idx].flags & NF_GUARDIAN) == 0)
        {
            did_take_node = ST_TRUE;
        }
        else
        {
            percentage = Random(100);
            if(percentage <= 25)
            {
                did_take_node = ST_TRUE;
                _NODES[node_idx].flags ^= NF_GUARDIAN;
            }
            else
            {
                if(unit_owner == _current_player_idx)
                {
                    Warn0(_msg_guardian_kills_spirit);  /* "The Guardian Spirit occupying this node kills your spirit." */
                }
            }
        }
    }

    if(did_take_node == ST_TRUE)
    {
        _NODES[node_idx].owner_idx = (int8_t)unit_owner;

        if(node_has_garrison == ST_TRUE)
        {
            _NODES[node_idx].flags |= NF_GUARDIAN;
        }
    }

    /* Must be will melded or we got killed, so make the Unit cease to exist */
    Kill_Unit(melder_unit_idx, kt_Dismissed);

}


// WZD o61p15
/*
; progress the purification counters of all purifying units, cleansing any squares where the treshold has been reached
; WARNING: the Target_X field may not be the best place to hold this information?
*/
void Next_Turn_Process_Purify(void)
{
    int16_t troops[MAX_STACK] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    int16_t unit_owner = 0;
    int16_t Purify_Progress = 0;
    int16_t troop_count = 0;
    int16_t unit_wp = 0;
    int16_t unit_wy = 0;
    int16_t unit_wx = 0;
    int16_t itr_units = 0;
    int16_t time_stop_flag = 0;
    int16_t itr_troops = 0;
    int16_t unit_idx = 0;

    for(itr_units = 0; itr_units < _units; itr_units++)
    {
        if(_UNITS[itr_units].owner_idx != ST_UNDEFINED)
        {
            time_stop_flag = ST_FALSE;
            if(
                (g_timestop_player_num > 0)
                &&
                ((_UNITS[itr_units].owner_idx + 1) != g_timestop_player_num)
            )
            {
                time_stop_flag = ST_TRUE;
            }

            if(time_stop_flag != ST_TRUE)
            {
                if(_UNITS[itr_units].Status == us_Purify)
                {
                    if((_unit_type_table[_UNITS[itr_units].type].Abilities & UA_PURIFY) != 0)
                    {
                        _UNITS[itr_units].Status = us_PurifyDone;
                    }
                    else
                    {
                        _UNITS[itr_units].Status = us_Ready;
                    }
                }
            }
        }
    }


    for(itr_units = 0; itr_units < _units; itr_units++)
    {
        if(_UNITS[itr_units].owner_idx != ST_UNDEFINED)
        {
            if(_UNITS[itr_units].Status == us_PurifyDone)
            {
                unit_wx = _UNITS[itr_units].wx;
                unit_wy = _UNITS[itr_units].wy;
                unit_wp = _UNITS[itr_units].wp;
                unit_owner = _UNITS[itr_units].owner_idx;

                Player_Army_At_Square(unit_wx, unit_wy, unit_wp, unit_owner, &troop_count, &troops[0]);

                Purify_Progress = 0;

                for(itr_troops = 0; itr_troops < troop_count; itr_troops++)
                {
                    if(_UNITS[troops[itr_troops]].Status == us_PurifyDone)
                    {
                        Purify_Progress += _UNITS[troops[itr_troops]].dst_wx;
                        _UNITS[troops[itr_troops]].dst_wx += 1;
                        _UNITS[troops[itr_troops]].Status = us_Purify;
                    }
                }

                if(Purify_Progress >= 4)
                {

                    Square_Clear_Corruption(_UNITS[troops[0]].wx, _UNITS[troops[0]].wy, _UNITS[troops[0]].wp);
                    // unit_idx = troops[(itr_troops - 1)];
                    // unit_wx = _UNITS[unit_idx].wx;
                    // unit_wy = _UNITS[unit_idx].wy;
                    // unit_wp = _UNITS[unit_idx].wp;
                    // Square_Clear_Corruption(unit_wx, unit_wy, unit_wp);

                    for(itr_troops = 0; itr_troops < troop_count; itr_troops++)
                    {
                        if(_UNITS[troops[itr_troops]].Status == us_Purify)
                        {
                            _UNITS[troops[itr_troops]].dst_wx = 0;
                            _UNITS[troops[itr_troops]].Status = us_Ready;
                            _UNITS[troops[itr_troops]].Finished = ST_TRUE;
                        }
                    }
                }
            }
        }
    }


    for(itr_units = 0; itr_units < _units; itr_units++)
    {
        if(_UNITS[itr_units].owner_idx != ST_UNDEFINED)
        {
            if(_UNITS[itr_units].Status == us_PurifyDone)
            {
                _UNITS[itr_units].Status = us_Purify;
            }
        }
    }

}



// WZD o61p16
/*
    counts units that are not busy {Patrol,Goto,Purify}
    returns ST_TRUE if any of the player's units are not *busy*
    logic feels inverted for the way it is tested
*/
int16_t Any_Units_Not_Busy(void)
{
    int16_t unit_count = 0;
    int16_t itr_units = 0;
    int16_t return_value = 0;

    unit_count = 0;

    for(itr_units = 0; itr_units < _units; itr_units++)
    {
        if(_UNITS[itr_units].owner_idx == _current_player_idx)
        {
            if(
                (_UNITS[itr_units].Status != us_Patrol)
                &&
                (_UNITS[itr_units].Status != us_GOTO)
                &&
                (_UNITS[itr_units].Status != us_Purify)
            )
            {
                unit_count++;
            }
        }
    }

    if(unit_count > 0)
    {
        return ST_TRUE;
    }
    else
    {
        return ST_FALSE;
    }

}
