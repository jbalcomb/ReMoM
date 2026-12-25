/*
    WIZARDS.EXE
        ovr100

    Moo2
        Module: COLONIZE

*/

#include "../../STU/src/AI_METRICS.h"
#include "../../STU/src/STU_DBG.h"
#include "../../STU/src/STU_LOG.h"
#include "../../STU/src/STU_GD_MoM.h"  /* STU_GD_ONCE(), STU_GD_DO(), STU_GD_Dump_*() */  /* CLAUDE */

#include "../../MoX/src/MOM_DAT.h"
#include "../../MoX/src/MOM_DEF.h"
#include "../../MoX/src/MOX_BASE.h"
#include "../../MoX/src/MOX_DEF.h"
#include "../../MoX/src/MOX_TYPE.h"

#include "CITYCALC.h"
#include "Combat.h"
#include "Lair.h"
#include "MainScr.h"
#include "NEXTTURN.h"
#include "Outpost.h"
#include "Terrain.h"
#include "UnitMove.h"   // WTFMATE
#include "UNITSTK.h"
#include "UNITTYPE.h"   // WTFMATE
#include "WZD_o059.h"
#include "WZD_o143.h"   /* Get_Road_Path() */

#include "SETTLE.h"






/*
o100p04
IDK_Settle_s82061()
o100p05
Settle_Stack()
o77p01
Make_New_Outpost()


Module: COLONIZE
    Make_New_Colony_Or_Outpost_
        Address: 01:000E5EB3
    Make_New_Colony_
        Address: 01:000E6071
    Make_New_Outpost_
        Address: 01:000E607F
    Allocate_New_Colony_Slots_
        Address: 01:000E64F4

Module: MAINPUPS
    New_Colony_Confirmation_Box_
        Address: 01:000C9FC4

*/
/*
Program-Flow: Special Unit Action - Settle 

    IDK_Settle_s82061()
        |-> STK_GetMovableUnits()
        |-> Settle_Stack()
            |-> Make_New_Outpost(unit_x, unit_y, unit_p, unit_race, unit_owner_idx, unit_idx)
                |-> TILE_CanBeSettled()
                |-> CTY_CreateEmpty()

Warning_Box0(cnst_MaxCitiesError);  / * "No more outposts may be built." * /


Has Unit Type Ability 'Create Outpost' and NOT Unit Mutation - Undead

Manual:
**Build** outposts: settlers can build outposts (click on *build button*)
on map squares that are at least three map squares from any
other city.
...select the build option...
...build an outpost...

Game-Data:
"No more outposts may be built."
"New Outpost Founded"
"Outpost Of "
"New Outpost"
*/




// WZD o100p01
/* MoO2  Module: AIMOVE  Move_AI_() */
/**
 * @brief Processes one AI player's unit orders for the current turn slice.
 *
 * Saves the current map-view coordinates and plane, then iterates all units
 * owned by @p player_idx and dispatches behavior based on each unit's
 * `Status` (move, goto, build road, meld, settle, or seek transport). While
 * processing movement-capable orders, it captures pre-action state and emits
 * per-unit outcome metrics through AI_Metrics_Emit_Unit_Outcome().
 *
 * If Time Stop is active, only the casting player is allowed to proceed;
 * other players return immediately without processing units.
 *
 * @param player_idx Index of the AI player whose units should be processed.
 *
 * @return This function does not return a value. It may update unit orders,
 *         positions, statuses, and movement-failure flags through delegated
 *         unit-action routines.
 *
 * @note Regardless of movement results, the function restores global map view
 *       coordinates (`_map_x`, `_map_y`, `_prev_world_x`, `_prev_world_y`) and
 *       `_map_plane` to their saved pre-processing values before exiting the
 *       normal path.
 */
void Do_AI_Unit_Orders(int16_t player_idx)
{
    int16_t l_map_plane = 0;
    int16_t l_map_y = 0;
    int16_t l_map_x = 0;
    int16_t unit_idx = 0;

    TRACE_ENTER();

    /* CLAUDE */  /* GD point 614 -- _UNITS BEFORE Do_AI_Unit_Orders, the per-AI-player order
     * EXECUTION pass (dispatches each unit by Status: move/goto/road/meld/settle/ferry
     * via AI_Unit_Army_Do_*; this is where dst/Status actually get applied).  Pairs with
     * 615 to isolate this call's effect on _UNITS (the 911 movement divergence).
     * player_idx scalar records WHICH player.  Fire once (first AI player). */
    STU_GD_ONCE("614_AI_Execute_Orders_Entry_U", STU_GD_WRITE("[GD] 614_AI_Execute_Orders_Entry_U player_idx = %d", (int)player_idx); STU_GD_Dump_Units("614_AI_Execute_Orders_Entry_U"));  /* CLAUDE */

    /* Store current map state to restore later */
    l_map_x = _map_x;
    l_map_y = _map_y;
    l_map_plane = _map_plane;

    /* ¿ OGBUG: This is in and only in a per-player-loop that already checks for Time-Stop ? */  /* CLAUDE */  /* not redundant -- AI_Next_Turn() calls Do_AI_Unit_Orders(NEUTRAL_PLAYER_IDX) with no Time Stop test, so this is what holds the neutral player still */

    /* Time Stop Logic Check */
    if(g_timestop_player_num > 0)
    {
        /* If Time Stop is active, only the casting player can move units */
        if((player_idx + 1) != g_timestop_player_num)
        {
            /* CLAUDE */  /* GD 615 on the Time-Stop early-return path too -- OG's far-return
             * fires regardless of the internal path, so both sides dump here.  Shared
             * STU_GD_ONCE point -> fires once total (this OR the normal exit). */
            STU_GD_ONCE("615_AI_Execute_Orders_Return_U", STU_GD_Dump_Units("615_AI_Execute_Orders_Return_U"));  /* CLAUDE */
            return;
        }
    }

    /* Iterate through all units in the game world */
    for (unit_idx = 0; unit_idx < _units; unit_idx++)
    {

        /* Stops the current player's remaining units the instant one of its combats ends the game. Covers both CP and NP (same function). */
        /* EOG_HACK */  if(magic_master_idx != ST_UNDEFINED) { break; }

        /* Check if unit belongs to the player currently processing AI moves */
        if(_UNITS[unit_idx].owner_idx == (int8_t)player_idx)
        {

            /* AI_METRICS */    /* Snapshot state before movement for metrics */
            /* AI_METRICS */    int16_t pre_wx = _UNITS[unit_idx].wx;
            /* AI_METRICS */    int16_t pre_wy = _UNITS[unit_idx].wy;
            /* AI_METRICS */    int16_t pre_status = _UNITS[unit_idx].Status;
            /* AI_METRICS */    int16_t pre_dst_wx = _UNITS[unit_idx].dst_wx;
            /* AI_METRICS */    int16_t pre_dst_wy = _UNITS[unit_idx].dst_wy;

            /* Process unit orders based on its current Status */
            /* Switch based on unit status (2 to 16) */
            /* Logic: bx = status - 2; if(bx > 14) skip; */
            switch(_UNITS[unit_idx].Status)
            {
                case us_BuildRoad:
                {
                    Do_AI_Stack_Road(unit_idx);
                    Do_AI_Stack_Move(unit_idx);
                } break;
                case us_GOTO:
                {
                    Do_AI_Stack_Move(unit_idx);
                } break;
                case us_Meld:
                {
                    Do_AI_Stack_Meld(unit_idx);
                } break;
                case us_Settle:
                {
                    Do_AI_Stack_Settle(unit_idx);
                } break;
                case us_Ferry:
                {
                    Do_AI_Stack_Ferry(unit_idx);
                } break;
                case us_Move:
                {
                    Do_AI_Stack_Move(unit_idx);
                } break;
                case us_Purify:
                {
                    
                } break;
                default:
                    /* Cases 0-1, 4-8, 12-15 are skipped */
                    break;
            }

            /* AI_METRICS */    /* Emit unit outcome for non-idle units */
            /* AI_METRICS */    if(pre_status == us_GOTO || pre_status == us_Move || pre_status == us_BuildRoad)
            /* AI_METRICS */    {
            /* AI_METRICS */        AI_Metrics_Emit_Unit_Outcome(_turn, player_idx, unit_idx,
            /* AI_METRICS */            _UNITS[unit_idx].type, pre_status,
            /* AI_METRICS */            pre_wx, pre_wy,
            /* AI_METRICS */            pre_dst_wx, pre_dst_wy,
            /* AI_METRICS */            _UNITS[unit_idx].wx, _UNITS[unit_idx].wy,
            /* AI_METRICS */            _UNITS[unit_idx].Move_Failed);
            /* AI_METRICS */    }

        }

    }

    /* Restore map view coordinates and plane to state before AI movement */
    _map_x = l_map_x;
    _map_y = l_map_y;
    _prev_world_x = _map_x;
    _prev_world_y = _map_y;
    _map_plane = l_map_plane;
 
    TRACE_EXIT();

    /* CLAUDE */  /* GD point 615 -- _UNITS AFTER Do_AI_Unit_Orders (normal exit).  Shared
     * STU_GD_ONCE point with the Time-Stop early-return path.  Fire once. */
    STU_GD_ONCE("615_AI_Execute_Orders_Return_U", STU_GD_Dump_Units("615_AI_Execute_Orders_Return_U"));  /* CLAUDE */

}


// WZD o100p02
/**
 * @brief Executes AI meld handling for one unit's current stack square.
 *
 * If the referenced unit has already finished its turn, this routine exits
 * immediately. Otherwise it gathers the owning player's full army stack at the
 * unit's current coordinates, delegates node-resolution and meld consumption to
 * Meld_Army_With_Node(), and then resets every unit in that gathered stack to
 * @c us_Ready.
 *
 * @param unit_idx Index of the AI unit whose square is used to gather the
 *                 stack for meld processing.
 *
 * @return This function does not return a value. It may update unit statuses
 *         for all units on the square and may indirectly modify node state via
 *         Meld_Army_With_Node().
 *
 * @note The current implementation preserves legacy behavior that marks the
 *       entire gathered stack as @c us_Ready after meld handling.
 */
void Do_AI_Stack_Meld(int16_t unit_idx)
{
    int16_t troops[MAX_STACK] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t unit_owner_idx = 0;
    int16_t unit_wp = 0;
    int16_t unit_wy = 0;
    int16_t unit_wx = 0;
    int16_t troop_count = 0;
    int16_t itr_troops = 0;

    if(_UNITS[unit_idx].Finished == ST_TRUE) { return; }

    unit_wx = _UNITS[unit_idx].wx;
    unit_wy = _UNITS[unit_idx].wy;
    unit_wp = _UNITS[unit_idx].wp;
    unit_owner_idx = _UNITS[unit_idx].owner_idx;

    Player_Army_At_Square(unit_wx, unit_wy, unit_wp, unit_owner_idx, &troop_count, troops);

    Meld_Army_With_Node(troop_count, troops);

    for (itr_troops = 0; itr_troops < troop_count; itr_troops++)
    {
        _UNITS[troops[itr_troops]].Status = us_Ready;
    }

}


// WZD o100p03
void Do_AI_Stack_Settle(int16_t unit_idx)
{
    int16_t troops[MAX_STACK] =  { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t unit_owner_idx = 0;
    int16_t unit_wp = 0;
    int16_t unit_wy = 0;
    int16_t unit_wx = 0;
    int16_t troop_count = 0;
    int16_t itr_troops = 0;

    if(_UNITS[unit_idx].Finished ==ST_TRUE) { return; }

    unit_wx = _UNITS[unit_idx].wx;
    unit_wy = _UNITS[unit_idx].wy;
    unit_wp = _UNITS[unit_idx].wp;
    unit_owner_idx = _UNITS[unit_idx].owner_idx;

    Player_Army_At_Square(unit_wx, unit_wy, unit_wp, unit_owner_idx, &troop_count, troops);

    Settle_Stack(troop_count, troops);

    for(itr_troops = 0; itr_troops < troop_count; itr_troops++)
    {
        _UNITS[troops[itr_troops]].Status = us_Ready;
    }

}


// WZD o100p04
int16_t Settle_Active_Stack(void)
{
    int16_t troops[MAX_STACK] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t troop_count = 0;
    Build_Active_Stack(&troop_count, &troops[0]);
    return Settle_Stack(troop_count, &troops[0]);
}

// WZD o100p05
int16_t Settle_Stack(int16_t troop_count, int16_t troops[])
{
    int16_t unit_owner = 0;
    int16_t unit_race = 0;
    int16_t unit_wp = 0;
    int16_t unit_wy = 0;
    int16_t unit_wx = 0;
    int16_t stack_has_settler = 0;
    int16_t unit_type = 0;
    int16_t itr_troops = 0;
    int16_t unit_idx = 0;

    stack_has_settler = ST_FALSE;

    for(itr_troops = 0; ((itr_troops < troop_count) && (stack_has_settler == ST_FALSE)); itr_troops++)
    {
        unit_idx = troops[itr_troops];
        unit_type = _UNITS[unit_idx].type;
        if(((_unit_type_table[unit_type].Abilities & UA_CREATEOUTPOST) != 0) && ((_UNITS[unit_idx].mutations & UM_UNDEAD) == 0))
        {
            stack_has_settler = ST_TRUE;
            break;
        }
    }

    if(stack_has_settler != ST_TRUE) { return ST_FALSE; }

    unit_wx = _UNITS[unit_idx].wx;
    unit_wy = _UNITS[unit_idx].wy;
    unit_wp = _UNITS[unit_idx].wp;
    unit_owner = _UNITS[unit_idx].owner_idx;
    unit_race = _unit_type_table[unit_type].race_type;
    
    if(Make_New_Outpost(unit_wx, unit_wy, unit_wp, unit_race, unit_owner, unit_idx) == ST_TRUE) { return ST_TRUE; }

    return ST_FALSE;

}


// WZD o100p06
/**
 * @brief Attempts to move one AI-controlled unit stack toward its destination.
 *
 * This routine skips processing when the unit is already marked finished for
 * the turn. Otherwise, it rebuilds the reduced-map artifacts used by movement,
 * snapshots the current global map-view coordinates, and forwards movement to
 * Make_Stack_Move_To() using the unit's owner, destination square, and plane.
 *
 * The movement result from Make_Stack_Move_To() is returned unchanged.
 *
 * @param unit_idx Index into the global _UNITS array for the unit whose stack
 *                 should execute movement.
 *
 * @return ST_FALSE if the unit is already finished; otherwise the status value
 *         returned by Make_Stack_Move_To() indicating movement outcome.
 *
 * @note This function has side effects beyond unit position changes:
 *       - Recreates reduced-map state via Allocate_Reduced_Map() and
 *         Update_Reduced_Map_Picture().
 *       - Reads and writes global map-view coordinates (_map_x, _map_y) as
 *         part of legacy movement-call setup.
 */
int16_t Do_AI_Stack_Move(int16_t unit_idx)
{
    int16_t return_value = 0;
    int16_t unit_wy = 0;  /* OGBUG: dead store -- written, never read */
    int16_t unit_wx = 0;  /* OGBUG: dead store -- written, never read */
    int16_t unit_owner_idx = 0;
    int16_t unit_wp = 0;
    int16_t l_map_y = 0;
    int16_t l_map_x = 0;
    int16_t unit_dst_wy = 0;
    int16_t unit_dst_wx = 0;

    /* Check if unit is already finished */
    if(_UNITS[unit_idx].Finished == ST_TRUE) { return ST_FALSE; }

    /* OGBUG: wasted work -- like Reset_Main_Map_Screen(), this rebuilds the main screen's reduced map, and it does so for every AI unit's move, though nothing
       here or in the AI's moves reads it */
    Allocate_Reduced_Map_2();
    Update_Reduced_Map_Picture();

    /* Extract unit data to local variables */
    unit_dst_wx = (int16_t)_UNITS[unit_idx].dst_wx;
    unit_dst_wy = (int16_t)_UNITS[unit_idx].dst_wy;
    unit_wp = (int16_t)_UNITS[unit_idx].wp;
    unit_owner_idx = (int16_t)_UNITS[unit_idx].owner_idx;
    unit_wx = (int16_t)_UNITS[unit_idx].wx;
    unit_wy = (int16_t)_UNITS[unit_idx].wy;

    /* Logic involves temporary map coordinate storage */
    /* Assembly shows redundant assignment back to globals before passing pointers */
    l_map_x = _map_x;
    l_map_y = _map_y;
    _map_x = l_map_x;
    _map_y = l_map_y;

    /* Attempt to move the stack */
    /* DEDU  maybe, probably was just `return Make_Stack_Move_To();` */  /* CLAUDE */  /* no -- the asm stores the result in a frame slot first (mov [bp+return_value], ax) */
    return_value = Make_Stack_Move_To(
        unit_owner_idx, 
        unit_idx, 
        unit_dst_wx, 
        unit_dst_wy, 
        &l_map_x, 
        &l_map_y, 
        unit_wp
    );

    return return_value;
}


// WZD o100p07
/*
Searches the 3x3 squares around (wx, wy), row by row, for the first one with no lair, no city of player_idx, and room for player_idx's units (Stack_Space_At_Square() > 0).
Sets *found_wx, *found_wy to that square and returns its unit space; returns 0 if there is none.
The same search as Evict_Unit(), with the stop test in the column loop's condition.
OGBUG: dead code -- no caller
*/
int16_t Find_Nearby_Open_Square(int16_t wx, int16_t wy, int16_t wp, int16_t player_idx, int16_t * found_wx, int16_t * found_wy)
{
    int16_t target_square_wy = 0;
    int16_t target_square_wx = 0;
    int16_t unit_spaces = 0;
    int16_t found_square = 0;
    int16_t curr_wx = 0;
    int16_t range = 0;
    int16_t wx_start = 0;
    int16_t wy_start = 0;
    int16_t itr_wx = 0;
    int16_t itr_wy = 0;

    wy_start = (wy - 1);

    if(wy_start < 0) { wy_start = 0; }

    wx_start = (wx - 1);

    if(wx_start < 0) { wx_start += WORLD_WIDTH; }

    range = 3;

    found_square = ST_FALSE;

    unit_spaces = 0;

    for(itr_wy = wy_start; ((itr_wy < (wy_start + range)) && (found_square == ST_FALSE)); itr_wy++)
    {
        if(itr_wy < WORLD_HEIGHT)
        {
            for(itr_wx = wx_start; ((itr_wx < (wx_start + range)) && (found_square == ST_FALSE)); itr_wx++)
            {
                unit_spaces = 0;

                if(itr_wx >= WORLD_WIDTH) { curr_wx = (itr_wx - WORLD_WIDTH); }
                else { curr_wx = itr_wx; }

                if(
                    (Square_Has_Lair(curr_wx, itr_wy, wp) == -1) &&
                    (Player_City_At_Square(curr_wx, itr_wy, wp, player_idx) == -1)
                )
                {
                    unit_spaces = Stack_Space_At_Square(curr_wx, itr_wy, wp, player_idx);

                    if(unit_spaces > 0)
                    {
                        found_square = ST_TRUE;
                        target_square_wx = curr_wx;
                        target_square_wy = itr_wy;
                    }
                }
            }
        }
    }

    *found_wx = target_square_wx;
    *found_wy = target_square_wy;

    return unit_spaces;
}


// WZD o100p08
/*
Returns how many more of player_idx's units fit on the square: MAX_STACK minus the units already there.
Returns 0 if the square holds another player's units or a full stack, is sailable (water), or has a Tower of Wizardry.
OGBUG: dead code -- no caller except Find_Nearby_Open_Square(), which has none
*/
int16_t Stack_Space_At_Square(int16_t wx, int16_t wy, int16_t wp, int16_t player_idx)
{
    int16_t troops[MAX_STACK] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t found_tower = 0;
    int16_t unit_spaces = 0;
    int16_t troop_count = 0;
    int16_t itr = 0;
    int16_t is_land = 0;

    Army_At_Square_2(wx, wy, wp, &troop_count, &troops[0]);

    if(troop_count > 0)
    {
        if(_UNITS[troops[0]].owner_idx != player_idx) { return 0; }
        if(troop_count >= MAX_STACK) { return 0; }
    }

    is_land = ST_FALSE;  /* OGBUG: dead store -- both branches below overwrite it */

    unit_spaces = 0;

    if(Square_Is_Sailable(wx, wy, wp) == ST_TRUE) { is_land = ST_FALSE; }
    else { is_land = ST_TRUE; }

    found_tower = ST_FALSE;

    for(itr = 0; ((itr < NUM_TOWERS) && (found_tower == ST_FALSE)); itr++)
    {
        if((_TOWERS[itr].wx == wx) && (_TOWERS[itr].wy == wy)) { found_tower = ST_TRUE; }
    }

    if(found_tower == ST_TRUE) { is_land = ST_FALSE; }

    if(is_land == ST_TRUE) { unit_spaces = (MAX_STACK - troop_count); }

    return unit_spaces;
}


// WZD o100p09
/**
 * @brief Relocates a unit from an invalid/full square to a nearby legal square, or removes it.
 *
 * @details
 * This routine attempts to "push off" a unit by searching a local 3x3 neighborhood
 * around the unit's current coordinates for the first square that can accept it.
 * A candidate square is considered valid when:
 * - it is not the current combat square,
 * - it has no lair,
 * - it has no city owned by the same player,
 * - and @c Unit_Space_At_Square() reports available space (> 0).
 *
 * Search behavior:
 * 1. Capture unit position/owner.
 * 2. Compute starting scan coordinates near (wx - 1, wy - 1), with boundary
 *    adjustment and x-wrap handling.
 * 3. Scan up to a 3x3 region (row-major order), stopping at the first valid square.
 * 4. If found, move the unit to that target square and call @c Set_Stack_In_Tower()
 *    for post-move tower handling.
 * 5. If no legal square is found, dismiss the unit via @c Kill_Unit(unit_idx, 1).
 *
 * @param unit_idx Index of the unit in @c _UNITS[] to evict.
 *
 * @return This function returns no value.
 *
 * @note The search is first-fit; it does not evaluate "best" destination quality.
 * @note X coordinates wrap around world width; Y coordinates are clipped by explicit checks.
 * @note (OGBUG) Pre-adjusting start coordinates (instead of validating per-test
 *       coordinates) shifts the effective scan rectangle near map edges.
 * @note (OGBUG) Towers of Wizardry can be selected as push destinations due to
 *       legacy post-move handling behavior.
 *
 * @see Unit_Space_At_Square(), Set_Stack_In_Tower(), Kill_Unit(), Square_Has_Lair(), Player_City_At_Square()
 */
void Evict_Unit(int16_t unit_idx)
{
    int16_t troops[2] = { 0, 0 };
    int16_t target_square_wy = 0;
    int16_t target_square_wx = 0;
    int16_t unit_owner_idx = 0;
    int16_t unit_wp = 0;
    int16_t unit_wy = 0;
    int16_t unit_wx = 0;
    int16_t unit_spaces = 0;
    int16_t found_square = 0;
    int16_t curr_wx = 0;
    int16_t range = 0;
    int16_t wx_start = 0;
    int16_t wy_start = 0;
    int16_t itr_wx = 0;
    int16_t itr_wy = 0;
    unit_wx = _UNITS[unit_idx].wx;
    unit_wy = _UNITS[unit_idx].wy;
    unit_wp = _UNITS[unit_idx].wp;
    unit_owner_idx = _UNITS[unit_idx].owner_idx;
    wy_start = (unit_wy - 1);
    /* OGBUG: an evicted unit should go to a square next to it, but for a unit on the top row (wy 0) wy_start is clamped to 0 instead of the row above being
       skipped, so rows 0 to 2 are tried and the unit can be pushed two rows away. The columns are right: wx_start wraps to 59, and the loop maps 59 to 61
       onto 59, 0 and 1, the three columns around column 0. */
    if(wy_start < 0) { wy_start = 0; }
    wx_start = (unit_wx - 1);
    if(wx_start < 0)
    {
        wx_start += WORLD_WIDTH;
    }
    range = 3;
    found_square = ST_FALSE;
    unit_spaces = 0;
    for(itr_wy = wy_start; ((itr_wy < (wy_start + range)) && (found_square == ST_FALSE)); itr_wy++)
    {
        if(itr_wy < WORLD_HEIGHT)
        {
            for(itr_wx = wx_start; itr_wx < (wx_start + range); itr_wx++)
            {
                if(found_square == ST_FALSE)
                {
                    if(itr_wx < WORLD_WIDTH) { curr_wx = itr_wx; }
                    else { curr_wx = (itr_wx - WORLD_WIDTH); }
                    if((curr_wx != _combat_wx) || (itr_wy != _combat_wy))
                    {
                        if(
                            (Square_Has_Lair(curr_wx, itr_wy, unit_wp) == -1) &&
                            (Player_City_At_Square(curr_wx, itr_wy, unit_wp, unit_owner_idx) == -1)
                        )
                        {
                            unit_spaces = Unit_Space_At_Square(curr_wx, itr_wy, unit_wp, unit_owner_idx, unit_idx);
                            if(unit_spaces > 0)
                            {
                                found_square = ST_TRUE;
                                target_square_wx = curr_wx;
                                target_square_wy = itr_wy;
                            }
                        }
                    }
                }
            }
        }
    }
    if(unit_spaces > 0)
    {
        _UNITS[unit_idx].wx = (int8_t)target_square_wx;
        _UNITS[unit_idx].wy = (int8_t)target_square_wy;
        troops[0] = unit_idx;
        Set_Stack_In_Tower(1, &troops[0], _UNITS[unit_idx].wp);  /* OGBUG: Towers of Wizardry are not valid push destinations */
    }
    else
    {
        Kill_Unit(unit_idx, 1);
    }

}


// WZD o100p10
/*
Return:
0, if Unit's movement mode does not support the terrain type or there are already 9 units on the square
{1, ..., 9}, count of Units that could move to the target map square
~==
== 0, False
>= 1, True
*/
int16_t Unit_Space_At_Square(int16_t wx, int16_t wy, int16_t wp, int16_t player_idx, int16_t unit_idx)
{
    int16_t troops[MAX_STACK] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t trooper_idx = 0;
    int16_t have_windwalker = 0;
    int16_t unit_spaces = 0;
    int16_t troop_count = 0;
    int16_t itr = 0;
    int16_t is_legal_move = 0;

    Army_At_Square_2(wx, wy, wp, &troop_count, &troops[0]);

    if((troop_count > 0) && ((_UNITS[troops[0]].owner_idx != player_idx) || (troop_count >= MAX_STACK))) { return 0; }

    have_windwalker = ST_FALSE;

    /* OGBUG: redundant -- have_windwalker is ST_FALSE for the whole loop, so its test in the loop condition never ends it */
    for(itr = 0; ((itr < NUM_TOWERS) && (have_windwalker == ST_FALSE)); itr++)
    {
        if((_TOWERS[itr].wx == wx) && (_TOWERS[itr].wy == wy)) { return 0; }
    }

    is_legal_move = ST_FALSE;

    unit_spaces = 0;

    if(Square_Is_Sailable(wx, wy, wp) == ST_TRUE)
    {
        have_windwalker = ST_FALSE;
        if(Unit_Has_Wind_Walking(unit_idx) == ST_TRUE)
        {
            is_legal_move = ST_TRUE;
            have_windwalker = ST_TRUE;
        }

        if(have_windwalker == ST_FALSE)
        {
            have_windwalker = ST_FALSE;  /* OGBUG: redundant -- it is already ST_FALSE here */
            for(itr = 0; ((itr < troop_count) && (have_windwalker == ST_FALSE)); itr++)
            {
                trooper_idx = troops[itr];

                if(trooper_idx != ST_UNDEFINED)
                {
                    if(Unit_Has_Wind_Walking(trooper_idx) == ST_TRUE)
                    {
                        is_legal_move = ST_TRUE;
                        have_windwalker = ST_TRUE;
                    }
                }
            }
        }

        if(is_legal_move == ST_FALSE)
        {
            /* OGBUG  no Non-Corporeal (unit type) or Wraith Form test, which overland movement treats as water-capable: a Non-Corporeal unit is never placed on a water square */
            if((Unit_Has_Air_Travel(unit_idx) == ST_TRUE) || (Unit_Has_Water_Travel(unit_idx) == ST_TRUE)) { is_legal_move = ST_TRUE; }
        }
    }
    else
    {
        if((_unit_type_table[_UNITS[unit_idx].type].Move_Flags & MV_SAILING) != 0)
        {
            if(Unit_Has_Air_Travel(unit_idx) == ST_TRUE) { is_legal_move = ST_TRUE; }
            else { is_legal_move = ST_FALSE; }
        }
        else
        {
            is_legal_move = ST_TRUE;
        }
    }

    if(is_legal_move == ST_TRUE) { unit_spaces = (MAX_STACK - troop_count); }

    return unit_spaces;
}


// WZD o100p11
void Do_AI_Stack_Ferry(int16_t unit_idx)
{
    int16_t troops[MAX_STACK] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t unit_owner_idx = 0;
    int16_t unit_wp = 0;
    int16_t unit_wy = 0;
    int16_t unit_wx = 0;
    int16_t troop_count = 0;

    /* Check if unit is already finished its turn */
    if(_UNITS[unit_idx].Finished == ST_TRUE) { return; }

    /* Extract unit data for army search */
    unit_wx = _UNITS[unit_idx].wx;
    unit_wy = _UNITS[unit_idx].wy;
    unit_wp = _UNITS[unit_idx].wp;
    unit_owner_idx = _UNITS[unit_idx].owner_idx;

    /* Get list of units at the current location belonging to the owner */
    Player_Army_At_Square(unit_wx, unit_wy, unit_wp, unit_owner_idx, &troop_count, troops);

    /* 
     * In this AI context, dst_wx is repurposed as a counter/wait timer. 
     * The AI decrements it while waiting for transport or rendezvous.
     */
    _UNITS[unit_idx].dst_wx -= 1;

    /* 
     * Transition back to 'Ready' state if:
     * 1. The wait timer (dst_wx) has expired (< 1)
     * 2. There is more than one unit at the square (regrouped with army)
     */
    if(_UNITS[unit_idx].dst_wx < 1 || troop_count > 1)
    {
        _UNITS[unit_idx].Status = us_Ready;
        _UNITS[unit_idx].dst_wx = 0;
    }

}


// WZD o100p12
void Do_AI_Stack_Road(int16_t unit_idx)
{
    int16_t troops[MAX_STACK] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t construction_points = 0;
    int16_t troop_count = 0;
    int16_t unit_owner_idx = 0;
    int16_t unit_wp = 0;
    int16_t unit_wy = 0;
    int16_t unit_wx = 0;
    int16_t unit_dst_wy = 0;
    int16_t unit_dst_wx = 0;
    int16_t path_length = 0;  /* OGBUG: dead store -- Get_Road_Path()'s result is stored and never read */
    int16_t itr_troops = 0;

    if(_UNITS[unit_idx].Finished == ST_TRUE) { return; }

    /* Extract unit and target data */
    unit_wx = _UNITS[unit_idx].wx;
    unit_wy = _UNITS[unit_idx].wy;
    unit_wp = _UNITS[unit_idx].wp;
    unit_dst_wx = _UNITS[unit_idx].dst_wx;
    unit_dst_wy = _UNITS[unit_idx].dst_wy;
    unit_owner_idx = _UNITS[unit_idx].owner_idx;

    /* Get all units in the same square */
    Player_Army_At_Square(unit_wx, unit_wy, unit_wp, unit_owner_idx, &troop_count, troops);

    /* Calculate road path from current position to destination */
    path_length = Get_Road_Path(unit_wx, unit_wy, unit_dst_wx, unit_dst_wy, unit_wp, &movepath_x_array[2], &movepath_y_array[2]);

    construction_points = 0;

    /* First pass: Calculate total construction power of the stack */
    for(itr_troops = 0; itr_troops < troop_count; itr_troops++)
    {
        if(_UNITS[troops[itr_troops]].Status == us_BuildRoad)
        {
            /* Add unit's base construction capability from the type table */
            construction_points += _unit_type_table[_UNITS[troops[itr_troops]].type].Construction;

            /* If unit has 'Endurance' enchantment/ability, it contributes more */
            if(Unit_Has_Endurance(troops[itr_troops]) == ST_TRUE) { construction_points++; }
        }
    }

    /* Second pass: Initialize road building status for all participating units */
    for(itr_troops = 0; itr_troops < troop_count; itr_troops++)
    {
        if(_UNITS[troops[itr_troops]].Status == us_BuildRoad)
        {
            /* Transition status to GOTO (AI will move and build along the path) */
            _UNITS[troops[itr_troops]].Status = us_GOTO;

            /* Calculate base turns/points required for the next segment in the path */
            /* OGBUG  Get_Road_Path() returns the path without its start square, so this is the NEXT square's road time, not that of the square the road is built on first (the unit's own, as Set_Army_Road_Building() uses); and the result is not raised to at least 1 */
            _UNITS[troops[itr_troops]].Rd_Constr_Left = Turns_To_Build_Road(movepath_x_array[2], movepath_y_array[2], unit_wp);

            /* Divide total required points by stack's construction capacity */
            _UNITS[troops[itr_troops]].Rd_Constr_Left = _UNITS[troops[itr_troops]].Rd_Constr_Left / construction_points;

            /* Store the starting point of the current road segment */
            _UNITS[troops[itr_troops]].Rd_From_X = unit_wx;
            _UNITS[troops[itr_troops]].Rd_From_Y = unit_wy;
        }
    }

}


// WZD o100p13
/*
; returns 1 if the stack on the square can shift to the
; other plane, or 0 otherwise
*/
int16_t Stack_Can_Plane_Shift(int16_t wx, int16_t wy, int16_t wp)
{
    int16_t troops2[MAX_STACK] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t troops[MAX_STACK] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t wp2 = 0;
    int16_t stack_owner_idx = 0;
    int16_t trooper_idx = 0;
    int16_t have_windwalker = 0;
    int16_t unused_local = 0;
    int16_t troop_count2 = 0;
    int16_t troop_count = 0;
    int16_t itr_troops = 0;
    int16_t can_do = 0;


    if(Planar_Seal_Is_Active() == ST_TRUE)
    {

        return ST_FALSE;

    }


    Army_At_Square_3(wx, wy, wp, &troop_count, &troops[0]);


    if(troop_count < 1)
    {

        return ST_FALSE;

    }


    stack_owner_idx = _UNITS[troops[0]].owner_idx;


/* CLAUDE  original reconstruction, from here to the end of the function; replaced below to match the asm (ovr100/Map_Square_Troops_Can_Plane_Shift.asm)
    if(
        (troop_count > 1)
        &&
        (
            (_UNITS[troops[0]].owner_idx != stack_owner_idx)
            ||
            (troop_count >= MAX_STACK)
        )
    )
    {

        return ST_FALSE;

    }


    wp2 = (1 - wp);

    Army_At_Square_3(wx, wy, wp2, &troop_count2, &troops2[0]);


    if(
        (troop_count2 > 0)
        &&
        (
            (_UNITS[troops[0]].owner_idx != stack_owner_idx)
            ||
            (troop_count > MAX_STACK)
            ||
            ((troop_count2 + troop_count) > MAX_STACK)
        )
    )
    {

        return ST_FALSE;

    }


    if(
        (Square_Has_Lair(wx, wy, wp2) != ST_UNDEFINED)
        ||
        (Player_City_At_Square(wx, wy, wp2, stack_owner_idx) != ST_UNDEFINED)
    )
    {

        return ST_FALSE;

    }


    can_do = 0;

    unused_local = 0;

    if(Square_Is_Sailable(wx, wy, wp2) != ST_TRUE)
    {

        can_do = ST_TRUE;

        for(itr_troops = 0; ((itr_troops < troop_count) & (can_do == ST_TRUE)); itr_troops++)
        {

            if(
                ((_unit_type_table[_UNITS[troops[itr_troops]].type].Move_Flags & MV_SAILING) == 0)
                ||
                (Unit_Has_Air_Travel(troops[itr_troops]) != ST_TRUE)
            )
            {

                can_do = ST_FALSE;

            }
            else
            {

                can_do = ST_TRUE;

            }

        }

    }
    else
    {

        have_windwalker = ST_FALSE;

        for(itr_troops = 0; itr_troops < troop_count; itr_troops++)
        {

            if(Unit_Has_Wind_Walking(troops[itr_troops]) == ST_TRUE)
            {

                can_do = ST_TRUE;

                have_windwalker = ST_TRUE;

            }

        }

        if(have_windwalker == ST_FALSE)
        {

            have_windwalker = ST_FALSE;

            for(itr_troops = 0; ((itr_troops < troop_count2) & (have_windwalker == ST_FALSE)); itr_troops++)
            {

                trooper_idx = troops2[itr_troops];

                // ; conflicting condition - will never jump
                if(trooper_idx != ST_UNDEFINED)
                {

                    if(Unit_Has_Wind_Walking(trooper_idx) == ST_TRUE)
                    {

                        can_do = ST_TRUE;

                        have_windwalker = ST_TRUE;
                        
                    }

                }

            }

            if(have_windwalker == ST_FALSE)
            {

                for(itr_troops = 0; itr_troops < troop_count; itr_troops++)
                {

                    if(
                        (Unit_Has_Air_Travel(troops[itr_troops]) != ST_TRUE)
                        ||
                        (Unit_Has_Air_Travel_Item(troops[itr_troops]) != ST_TRUE)
                        ||
                        (Unit_Has_Swimming(troops[itr_troops]) != ST_TRUE)
                        ||
                        (Unit_Has_Water_Travel_Item(troops[itr_troops]) != ST_TRUE)
                    )
                    {

                        can_do = ST_FALSE;  // Dasm looks like `return;`

                    }
                    else
                    {

                        can_do = ST_TRUE;

                    }

                }

            }

        }

    }

*/

    /* CLAUDE */  /* asm: cmp [bp+troop_count], 0 / jle ... cmp [bp+troop_count], e_MAX_STACK / jl */
    /* OGBUG: redundant -- troop_count is at least 1 here */
    if(troop_count > 0)
    {
        /* OGBUG: dead code -- stack_owner_idx was just read from troops[0], so this test never fails */
        if(_UNITS[troops[0]].owner_idx != stack_owner_idx) { return ST_FALSE; }
        /* OGBUG  '>= MAX_STACK': a stack of exactly 9 units can never plane shift, though the destination test below allows 9 combined */
        if(troop_count >= MAX_STACK) { return ST_FALSE; }
    }

    wp2 = (1 - wp);

    Army_At_Square_3(wx, wy, wp2, &troop_count2, &troops2[0]);

    /* CLAUDE */  /* asm: the destination tests read troops2[0] and troop_count2 */
    if(troop_count2 > 0)
    {
        if(_UNITS[troops2[0]].owner_idx != stack_owner_idx) { return ST_FALSE; }
        if(troop_count2 > MAX_STACK) { return ST_FALSE; }
        if((troop_count2 + troop_count) > MAX_STACK) { return ST_FALSE; }
    }

/* OGBUG  Player_City_At_Square() matches only cities owned by stack_owner_idx, so an own city on the other plane blocks the shift and an enemy city there does not */

    if(Square_Has_Lair(wx, wy, wp2) != ST_UNDEFINED) { return ST_FALSE; }

    if(Player_City_At_Square(wx, wy, wp2, stack_owner_idx) != ST_UNDEFINED) { return ST_FALSE; }

    can_do = 0;

    unused_local = 0;  /* OGBUG: dead store -- never read */

    /* OGBUG  neither branch tests Non-Corporeal (unit type) or Wraith Form, which overland movement lets cross water: a Non-Corporeal stack cannot shift onto water */
    if(Square_Is_Sailable(wx, wy, wp2) == ST_TRUE)
    {

        have_windwalker = ST_FALSE;

        for(itr_troops = 0; itr_troops < troop_count; itr_troops++)
        {
            if(Unit_Has_Wind_Walking(troops[itr_troops]) == ST_TRUE)
            {
                can_do = ST_TRUE;
                have_windwalker = ST_TRUE;
            }
        }

        if(have_windwalker == ST_FALSE)
        {

            have_windwalker = ST_FALSE;  /* OGBUG: redundant -- it is already ST_FALSE here */

            for(itr_troops = 0; ((itr_troops < troop_count2) && (have_windwalker == ST_FALSE)); itr_troops++)
            {
                trooper_idx = troops2[itr_troops];
                // ; conflicting condition - will never jump
                if(trooper_idx != ST_UNDEFINED)
                {
                    if(Unit_Has_Wind_Walking(trooper_idx) == ST_TRUE)
                    {
                        can_do = ST_TRUE;
                        have_windwalker = ST_TRUE;
                    }
                }
            }

            if(have_windwalker == ST_FALSE)
            {
                for(itr_troops = 0; itr_troops < troop_count; itr_troops++)
                {
                    if(
                        (Unit_Has_Air_Travel(troops[itr_troops]) == ST_TRUE)
                        ||
                        (Unit_Has_Air_Travel_Item(troops[itr_troops]) == ST_TRUE)
                        ||
                        (Unit_Has_Swimming(troops[itr_troops]) == ST_TRUE)
                        ||
                        (Unit_Has_Water_Travel_Item(troops[itr_troops]) == ST_TRUE)
                    )
                    {
                        can_do = ST_TRUE;
                    }
                    else
                    {
                        return ST_FALSE;
                    }
                }
            }

        }

    }
    else
    {

        can_do = ST_TRUE;

        for(itr_troops = 0; ((itr_troops < troop_count) && (can_do == ST_TRUE)); itr_troops++)
        {
            if((_unit_type_table[_UNITS[troops[itr_troops]].type].Move_Flags & MV_SAILING) != 0)
            {
                if(Unit_Has_Air_Travel(troops[itr_troops]) == ST_TRUE) { can_do = ST_TRUE; }
                else { can_do = ST_FALSE; }
            }
            else
            {
                can_do = ST_TRUE;
            }
        }

    }

    return can_do;

}
