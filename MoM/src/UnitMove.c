/*
    WIZARDS.EXE
        ovr071
        ovr148

MoO2
    Module: SHIPMOVE

*/
/*
Movement Points

Movement Types

? Planar Travel ?


Elsewhere, ...
    ? Unit vs. Stack ?
    UNIT_
    STAK_

*/

#include "../../MoX/src/Util.h"
#include "../../MoX/src/MOM_DAT.h"
#include "../../MoX/src/MOX_TYPE.h"
#include "../../MoX/src/MOX_DEF.h"
#include "../../MoX/src/MOM_DEF.h"
#include "../../MoX/src/paragrph.h"
#include "../../MoX/src/special.h"  /* Path_Wrap() */
#include "../../MoX/src/EMS/EMS.h"

#include "MainScr.h"
#include "UNITTYPE.h"
#include "UnitMove.h"

#include "Combat.h"
#include "COMBINIT.h"
#include "Terrain.h"
#include "MovePath.h"

#include <stdlib.h>     /* abs() */
#include <string.h>     /* memcpy(), memset() */






// WZD  dseg:6F76                                                 BEGIN:  ovr148 - Initialized Data

// WZD  dseg:6F76
// ; an index into OvlMovePaths_EMS@
int16_t _ai_move_path_idx = ST_UNDEFINED;

// WZD  dseg:6F76                                                 END:  ovr148 - Initialized Data




/*
    WIZARDS.EXE  ovr071
*/

// WZD o71p01
// drake178: OVL_GetMoveTypes()
/*
    wrapper for Army_Movement_Modes()
    that assumes _unit_stack
*/
void Active_Stack_Movement_Modes(int16_t movement_mode_flags[])
{
    int16_t troops[MAX_STACK] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t stack_has_no_active_units = 0;
    int16_t troop_count = 0;
    int16_t itr = 0;

    stack_has_no_active_units = ST_TRUE;

    for(itr = 0; (itr < _unit_stack_count) && (stack_has_no_active_units == ST_TRUE); itr++)
    {
        if(_unit_stack[itr].active != ST_FALSE)
        {
            stack_has_no_active_units = ST_FALSE;
        }
    }

    if(stack_has_no_active_units == ST_TRUE)
    {
        for(itr = 0; itr < _unit_stack_count; itr++)
        {
            _unit_stack[itr].active = ST_TRUE;
        }
    }

    troop_count = 0;

    for(itr = 0; itr < _unit_stack_count; itr++)
    {
        if(_unit_stack[itr].active == ST_TRUE)
        {
            troops[troop_count] = _unit_stack[itr].unit_idx;
            troop_count++;
        }
    }

    Army_Movement_Modes(movement_mode_flags, &troops[0], troop_count);

    if(stack_has_no_active_units == ST_TRUE)
    {
        for(itr = 0; itr < _unit_stack_count; itr++)
        {
            _unit_stack[itr].active = ST_FALSE;
        }
    }

}


// WZD o71p02
// drake178: STK_GetMoveTypes()
void Army_Movement_Modes(int16_t movement_mode_flags[], int16_t troops[], int16_t troop_count)
{
    int16_t l_movement_modes_array[6] = { 0, 0, 0, 0, 0, 0 };
    int16_t swimming_units = 0;
    int16_t flying_units = 0;
    uint32_t item_enchantments = 0;
    int16_t units_with_same = 0;
    int16_t unit_type = 0;
    int16_t unit_idx = 0;
    int16_t itr_troops = 0;
    int16_t itr_modes = 0;

    // SCOPY@(sizeof(12), l_movement_modes_array, MoveType_Flags);
    // memcpy(l_movement_modes_array, MoveFlag_Array, 12);
    memcpy(l_movement_modes_array, &movement_modes_array, 12);

    flying_units = 0;
    swimming_units = 0;

    for(itr_modes = 0; itr_modes < 6; itr_modes++)
    {
        movement_mode_flags[itr_modes] = ST_FALSE;

        units_with_same = 0;
        item_enchantments = 0;
        
        for(itr_troops = 0; itr_troops < troop_count; itr_troops++)
        {
            unit_idx = troops[itr_troops];
            unit_type = _UNITS[unit_idx].type;
            item_enchantments = 0;
            if(_UNITS[unit_idx].Hero_Slot != -1)
            {
                item_enchantments = Battle_Unit_Item_Stats(unit_idx, global_battle_unit);
                item_enchantments = global_battle_unit->item_enchantments;
            }

            if((_unit_type_table[unit_type].Move_Flags & l_movement_modes_array[itr_modes]) == MV_FORESTER)
            {
                movement_mode_flags[itr_modes] = ST_TRUE;
            }
            if((_unit_type_table[unit_type].Move_Flags & l_movement_modes_array[itr_modes]) == MV_MOUNTAINEER)
            {
                movement_mode_flags[itr_modes] = ST_TRUE;
            }
            if((_unit_type_table[unit_type].Move_Flags & l_movement_modes_array[itr_modes]) == MV_SAILING)
            {
                movement_mode_flags[itr_modes] = ST_TRUE;
            }

            // if(
            //     ((_unit_type_table[unit_type].Move_Flags & movement_mode_flags[itr_modes]) == MV_FLYING) &&
            //     (_unit_type_table[unit_type].Transport > 0)
            // )
            /* CLAUDE */  /* REBUG */  /* asm: and ax, l_movement_modes_array[si] / cmp ax, MV_FLYING */
            if(
                ((_unit_type_table[unit_type].Move_Flags & l_movement_modes_array[itr_modes]) == MV_FLYING) &&
                (_unit_type_table[unit_type].Transport > 0)
            )
            {
                movement_mode_flags[itr_modes] = ST_TRUE;
            }

            if(
                (l_movement_modes_array[itr_modes] == MV_FORESTER) &&
                (
                    ((_UNITS[unit_idx].enchantments & UE_PATH_FINDING) != 0) ||
                    ((item_enchantments & UE_PATH_FINDING) != 0)
                )
            )
            {
                movement_mode_flags[itr_modes] = ST_TRUE;
            }

            if(
                (l_movement_modes_array[itr_modes] == MV_MOUNTAINEER) &&
                (
                    ((_UNITS[unit_idx].enchantments & UE_PATH_FINDING) != 0) ||
                    ((item_enchantments & UE_PATH_FINDING) != 0)
                )
            )
            {
                movement_mode_flags[itr_modes] = ST_TRUE;
            }

            // if(
            //     (movement_mode_flags[itr_modes] == MV_FLYING) &&
            /* CLAUDE */  /* REBUG */  /* asm: cmp l_movement_modes_array[si], MV_FLYING */
            if(
                (l_movement_modes_array[itr_modes] == MV_FLYING) &&
                (
                    ((_UNITS[unit_idx].enchantments & UE_WIND_WALKING) != 0) ||
                    ((_unit_type_table[unit_type].Abilities & UA_WINDWALKING) != 0)
                )
            )
            {
                movement_mode_flags[itr_modes] = ST_TRUE;
            }

            // if(
            //     (movement_mode_flags[itr_modes] == MV_FLYING) &&
            /* CLAUDE */  /* REBUG */  /* asm: cmp l_movement_modes_array[si], MV_FLYING */
            if(
                (l_movement_modes_array[itr_modes] == MV_FLYING) &&
                ((_UNITS[unit_idx].enchantments & (UE_WIND_WALKING | UE_FLIGHT)) != 0) &&
                (_unit_type_table[unit_type].Transport > 0)
            )
            {
                movement_mode_flags[itr_modes] = ST_TRUE;
            }

            if((_unit_type_table[unit_type].Move_Flags & l_movement_modes_array[itr_modes]) == l_movement_modes_array[itr_modes])
            {
                units_with_same++;

                if(l_movement_modes_array[itr_modes] == MV_SWIMMING)
                {
                    swimming_units++;
                }

                if(l_movement_modes_array[itr_modes] == MV_FLYING)
                {
                    flying_units++;  // BUGBUG:  drake178: applying this independently of artificial flight means that units that have both count as 2 flyers, and will each allow a ground unit to be carried along  /* OGBUG: true -- a natural flyer with Flight / Wind Walking / Chaos Channels flight is counted again in the MV_FLYING block below */
                }

                if(
                    ((_unit_type_table[unit_type].Abilities & UA_NONCORPOREAL) != 0) ||
                    ((_UNITS[unit_idx].enchantments & UE_WRAITH_FORM) != 0) ||
                    ((item_enchantments & UE_WRAITH_FORM) != 0)
                )
                {
                    units_with_same--;
                }

                /* OGBUG  (MV_FLYING && Non-Corporeal type) || Wraith Form || item Wraith Form: a Wraith Form unit takes one off swimming_units in every mode whose type flag it has, not only in the flying mode */
                /* the explicit parentheses keep the asm's grouping and silence GCC's -Wparentheses; do NOT regroup */
                if(
                    (
                        (l_movement_modes_array[itr_modes] == MV_FLYING)
                        &&
                        ((_unit_type_table[unit_type].Abilities & UA_NONCORPOREAL) != 0)
                    )
                    ||
                    ((_UNITS[unit_idx].enchantments & UE_WRAITH_FORM) != 0)
                    ||
                    ((item_enchantments & UE_WRAITH_FORM) != 0)
                )
                {
                    swimming_units--;
                }

            }

            if
            (
                (l_movement_modes_array[itr_modes] == MV_SWIMMING) &&
                (
                    ((_UNITS[unit_idx].enchantments & UE_WATER_WALKING) != 0) ||
                    ((item_enchantments & UE_WATER_WALKING) != 0)
                )
            )
            {
                units_with_same++;
                swimming_units++;  // BUGBUG:  drake178: natural swimmers with water walking now count as 2
            }

            /* OGBUG  counted separately from Water Walking above: a Water Walking unit that is also Non-Corporeal / Wraith Form adds 2 to units_with_same and swimming_units, so the 'every unit can cross water' count can be met one unit short */
            if
            (
                (l_movement_modes_array[itr_modes] == MV_SWIMMING) &&
                (
                    ((_unit_type_table[unit_type].Abilities & UA_NONCORPOREAL) != 0) ||
                    ((_UNITS[unit_idx].enchantments & UE_WRAITH_FORM) != 0) ||
                    ((item_enchantments & UE_WRAITH_FORM) != 0)
                )
            )
            {
                units_with_same++;
                swimming_units++;  // BUGBUG:  drake178: natural swimmers with water walking now count as 2  /* CLAUDE */  // copied note: this block is Non-Corporeal / Wraith Form; its double count is the OGBUG above
            }

            if(
                (l_movement_modes_array[itr_modes] == MV_FLYING) &&
                (
                    ((_UNITS[unit_idx].enchantments & (UE_WIND_WALKING | UE_FLIGHT)) != 0) ||
                    ((item_enchantments & (UE_WIND_WALKING | UE_FLIGHT)) != 0) ||
                    ((_UNITS[unit_idx].mutations & CC_FLIGHT) != 0)
                )
            )
            {
                units_with_same++;
                flying_units++;

                if(
                    ((_UNITS[unit_idx].enchantments & UE_WATER_WALKING) != 0) ||
                    ((item_enchantments & UE_WATER_WALKING) != 0) ||
                    ((_unit_type_table[unit_type].Abilities & UA_NONCORPOREAL) != 0) ||
                    ((_UNITS[unit_idx].enchantments & UE_WRAITH_FORM) != 0) ||
                    ((item_enchantments & UE_WRAITH_FORM) != 0)
                )
                {
                    swimming_units--;
                }
                
            }
        }

        if(units_with_same >= troop_count)
        {
            movement_mode_flags[itr_modes] = ST_TRUE;
        }

    }

    if((flying_units + swimming_units) >= troop_count)
    {
        movement_mode_flags[3] = ST_TRUE;
        if(flying_units < 1 || swimming_units < 1)
        {
            movement_mode_flags[3] = ST_TRUE;
            movement_mode_flags[5] = ST_TRUE;
            if(flying_units == 0)
            {
                movement_mode_flags[5] = ST_FALSE;
            }
            if(swimming_units == 0)
            {
                movement_mode_flags[3] = ST_FALSE;
            }
        }
    }

    movement_mode_flags[0] = ST_FALSE;

    units_with_same = 0;

    for(itr_troops = 0; itr_troops < troop_count; itr_troops++)
    {
        unit_idx = troops[itr_troops];
        unit_type = _UNITS[unit_idx].type;
        if(
            ((_unit_type_table[unit_type].Abilities & UA_NONCORPOREAL) != 0) ||
            ((_UNITS[unit_idx].enchantments & UE_WRAITH_FORM) != 0)  // BUGBUG:  drake178: ignores the item power  /* OGBUG: true -- this last pass has no item_enchantments test, so a hero's Wraith Form item does not count */
            /* || ((item_enchantments & UE_WRAITH_FORM) != 0) */
        )
        {
            units_with_same++;
        }
    }

    if(units_with_same == troop_count)
    {
        movement_mode_flags[1] = ST_TRUE;
        movement_mode_flags[2] = ST_TRUE;
    }

}


// WZD o71p03
int16_t Unit_Has_AirTravel(int16_t unit_idx)
{
    int16_t unit_type;
    int16_t has_airtravel;

    has_airtravel = ST_FALSE;

    unit_type = _UNITS[unit_idx].type;

    if((_unit_type_table[unit_type].Move_Flags & MV_FLYING) != 0)
    {
        has_airtravel = ST_TRUE;
    }

    
    if(
        ((_UNITS[unit_idx].enchantments & UE_WIND_WALKING) != 0)
        ||
        ((_UNITS[unit_idx].enchantments & UE_FLIGHT) != 0)
    )
    {
        has_airtravel = ST_TRUE;
    }
    
    if( (_UNITS[unit_idx].mutations & CC_FLIGHT) != 0)
    {
        has_airtravel = ST_TRUE;
    }

    return has_airtravel;
}

// WZD o71p04
// TODO  DEDU  warning: bitwise comparrison always evaluates to false
int16_t Unit_Has_WindWalking(int16_t unit_idx)
{
    int16_t has_windwalking;

    has_windwalking = ST_FALSE;

    if(
        ((_UNITS[unit_idx].enchantments & UE_WIND_WALKING) != 0)
        ||
        ((_unit_type_table[_UNITS[unit_idx].type].Abilities & UA_WINDWALKING) != 0)
    )
    {
        has_windwalking = ST_TRUE;
    }

    return has_windwalking;
}


// WZD o71p05
/*
    Movement Mode Sailing
    Movement Mode Swimming
    Unit Enchantment Water Walking
*/
int16_t Unit_Has_WaterTravel(int16_t unit_idx)
{
    int16_t unit_type;
    int16_t has_watertravel;

    has_watertravel = ST_FALSE;

    unit_type = _UNITS[unit_idx].type;

    if((_unit_type_table[unit_type].Move_Flags & MV_SAILING) != 0)
    {
        has_watertravel = ST_TRUE;
    }
    
    if((_unit_type_table[unit_type].Move_Flags & MV_SWIMMING) != 0)
    {
        has_watertravel = ST_TRUE;
    }

    if((_UNITS[unit_idx].enchantments & UE_WATER_WALKING) != 0)
    {
        has_watertravel = ST_TRUE;
    }

    return has_watertravel;
}


// WZD o71p06
/*
    Movement Mode Sailing
*/
int16_t Unit_Has_Sailing(int16_t unit_idx)
{
    int16_t unit_type;
    int16_t has_sailing;

    has_sailing = ST_FALSE;

    unit_type = _UNITS[unit_idx].type;

    if((_unit_type_table[unit_type].Move_Flags & MV_SAILING) != 0)
    {
        has_sailing = ST_TRUE;
    }

    return has_sailing;
}

// WZD o71p07
int16_t Unit_Has_Swimming(int16_t unit_idx)
{
    int16_t has_swimming;
    int16_t unit_type;

    has_swimming = ST_FALSE;

    unit_type = _UNITS[unit_idx].type;

    if( (_unit_type_table[unit_type].Move_Flags & MV_SWIMMING) != 0)
    {
        has_swimming = ST_TRUE;
    }

    if((_UNITS[unit_idx].enchantments & UE_WATER_WALKING) != 0)
    {
        has_swimming = ST_TRUE;
    }

    return has_swimming;
}


// WZD o71p08
int16_t Unit_Has_WindWalkingItem(int16_t unit_idx)
{
/*
proc o71p08_empty_function far
unit_idx= word ptr  6
push    bp
mov     bp, sp
xor     ax, ax
jmp     short $+2
pop     bp
retf
endp o71p08_empty_function
*/
    return ST_FALSE;
}


// WZD o71p09
int16_t Unit_Has_WaterTravel_Item(int16_t unit_idx)
{
// Meh.    uint32_t niu_item_enchantments = 0;
// Meh.    int16_t has_watertravel_item = 0;  // DNE in Dasm

// Meh?    has_watertravel_item = ST_FALSE;

// Meh.    if(_UNITS[unit_idx].Hero_Slot != -1)
// Meh.    {
// Meh.        niu_item_enchantments = Battle_Unit_Item_Stats(unit_idx, global_battle_unit);
// Meh.
// Meh.        if(
// Meh.            ((global_battle_unit->item_enchantments & UE_WIND_WALKING) != 0)
// Meh.            ||
// Meh.            ((global_battle_unit->item_enchantments & UE_FLIGHT) != 0)
// Meh.            )
// Meh.        {
// Meh.            has_watertravel_item = ST_TRUE;
// Meh.        }
// Meh.
// Meh.    }
// Meh.    else
// Meh.    {
// Meh.        has_watertravel_item = ST_FALSE;
// Meh.    }
// Meh.
// Meh.    return has_watertravel_item;

// Meh?    if(
// Meh?        (_UNITS[unit_idx].Hero_Slot == ST_UNDEFINED)
// Meh?        ||
// Meh?        ((niu_item_enchantments = Battle_Unit_Item_Stats(unit_idx, global_battle_unit) & UE_WATER_WALKING) == 0)
// Meh?    )
// Meh?    {
// Meh?        return ST_FALSE;
// Meh?    }
// Meh?    else
// Meh?    {
// Meh?        return ST_TRUE;
// Meh?    }

    if(
        (_UNITS[unit_idx].Hero_Slot == ST_UNDEFINED)
        ||
        ((Battle_Unit_Item_Stats(unit_idx, global_battle_unit) & UE_WATER_WALKING) == 0)
        )
    {
        return ST_FALSE;
    }
    else
    {
        return ST_TRUE;
    }

}


// WZD o71p010
int16_t Unit_Has_AirTravel_Item(int16_t unit_idx)
{
    uint32_t niu_item_enchantments;
    int16_t has_airtravel_item = ST_FALSE;

    if(_UNITS[unit_idx].Hero_Slot != -1)
    {
        niu_item_enchantments = Battle_Unit_Item_Stats(unit_idx, global_battle_unit);

        if(
            ( (global_battle_unit->item_enchantments & UE_WIND_WALKING) != 0) ||
            ( (global_battle_unit->item_enchantments & UE_FLIGHT) != 0)
        )
        {
            has_airtravel_item = ST_TRUE;
        }
    }

    return has_airtravel_item;
}

// WZD o71p011
int16_t Unit_Has_Invisibility(int16_t unit_idx)
{
    int32_t UU_battle_unit_item_enchantments;

    if(_UNITS[unit_idx].Hero_Slot != ST_UNDEFINED)
    {
        UU_battle_unit_item_enchantments = Battle_Unit_Item_Stats(unit_idx, global_battle_unit);
        if((global_battle_unit->item_enchantments & UE_INVISIBILITY) != 0)
        {
            return ST_TRUE;
        }
    }

    if(
        ((_UNITS[unit_idx].enchantments & UE_INVISIBILITY) != 0)
        ||
        ((_unit_type_table[_UNITS[unit_idx].type].Abilities & UA_INVISIBILITY) != 0)
    )
    {
        return ST_TRUE;
    }
    else
    {
        return ST_FALSE;
    }
}

// WZD o71p012
/* OGBUG: does not check hero items */
/**
 * @brief Checks whether a unit currently has the Endurance enchantment.
 *
 * This is a direct unit-enchantment test against @c UE_ENDURANCE on the
 * referenced unit entry in @c _UNITS.
 *
 * @param unit_idx Index of the unit in the global @c _UNITS table.
 *
 * @return @c ST_TRUE when the unit's enchantment bitfield contains
 *         @c UE_ENDURANCE; otherwise @c ST_FALSE.
 */
int16_t Unit_Has_Endurance(int16_t unit_idx)
{
    if((_UNITS[unit_idx].enchantments & UE_ENDURANCE) != 0)
    {
        return ST_TRUE;
    }
    else
    {
        return ST_FALSE;
    }
}


// WZD o71p013
int16_t Unit_Has_PlanarTravel_Item(int16_t unit_idx)
{
    int16_t has_planartravel_item;
    uint32_t niu_item_enchantments;

    if(_UNITS[unit_idx].Hero_Slot != ST_UNDEFINED)
    {

        niu_item_enchantments = Battle_Unit_Item_Stats(unit_idx, global_battle_unit);

        if(
            ( (global_battle_unit->item_enchantments & UE_PLANAR_TRAVEL) != 0)
        )
        {
            has_planartravel_item = ST_TRUE;
        }
        else
        {
            has_planartravel_item = ST_FALSE;
        }
        
    }
    else
    {
        has_planartravel_item = ST_FALSE;
    }

    return has_planartravel_item;
}

// WZD o71p014
/**
 * @brief Determine whether a unit currently has non-corporeal movement.
 *
 * Performs the full overland check for non-corporeality by testing the unit's
 * innate `UA_NONCORPOREAL` ability, the unit-level `UE_WRAITH_FORM`
 * enchantment, and hero item powers that grant `UE_WRAITH_FORM` after applying
 * item effects into `global_battle_unit`.
 *
 * @param unit_idx Global unit index to evaluate.
 *
 * @return `ST_TRUE` if the unit is naturally non-corporeal or currently gains
 *         Wraith Form from enchantments or hero items; otherwise `ST_FALSE`.
 *
 * @note Hero item powers are only checked when the unit occupies a valid hero
 *       slot.
 */
/* NOTE: this is an actual FULL check, considering natural ability, wraith form enchantment, and item powers */
/* NOTE: AI_Stacks_Wartime_Ocean_Movement_And_Cleanup() considers this to mean 'Seafaring' */
int16_t Unit_Has_NonCorporeal(int16_t unit_idx)
{
    uint32_t niu_item_enchantments = 0;
    int16_t unit_type = 0;
    unit_type = _UNITS[unit_idx].type;
    if((_unit_type_table[unit_type].Abilities & UA_NONCORPOREAL) != 0)
    {
        return ST_TRUE;
    }
    if((_UNITS[unit_idx].enchantments & UE_WRAITH_FORM) != 0)
    {
        return ST_TRUE;
    }
    if(_UNITS[unit_idx].Hero_Slot != ST_UNDEFINED)
    {
        niu_item_enchantments = Battle_Unit_Item_Stats(unit_idx, global_battle_unit);
        if((global_battle_unit->item_enchantments & UE_WRAITH_FORM) != 0)
        {
            return ST_TRUE;
        }
    }
    return ST_FALSE;
}



/*
    WIZARDS.EXE  ovr148
*/

// WZD o148p01
// UU_OVL_Return_2()
int16_t o148p01_empty_function(void)
{
/*
push    bp
mov     bp, sp
mov     ax, 2
jmp     short $+2
pop     bp
ret                                             ; retf after assembly (the -S artifact in the codegen doc)
*/
    return 2;
}


// WZD o148p02
// drake178: UU_OVL_GetLinePath()
/*
NIU  nothing in WIZARDS.EXE calls it (its thunk, j_UU_OVL_GetLinePath, has no callers)
a straight-line move path (Path_Wrap()) from src to dst, each step costing its square's moves2[] from Init_MovePathMap() alone (no Update_MovePathMap())
returns its length, or 0 if the destination square is impassable
*/
int16_t Move_Path_Straight_Line__NIU(int16_t src_wx, int16_t src_wy, int16_t dst_wx, int16_t dst_wy, int16_t wp, int8_t mvpth_x[], int8_t mvpth_y[], int8_t mvpth_c[], struct s_Movement_Modes movement_modes)
{
    int16_t path_length = 0;
    int16_t itr = 0;  // _DI_

    EMMDATAH_Map();

    Init_MovePathMap(movement_modes.Cavalry, movement_modes.Forester, movement_modes.Mountaineer, movement_modes.Swimming, movement_modes.Sailing, movement_modes.Flying, wp);

    if(movepath_cost_map->moves2[((dst_wy * WORLD_WIDTH) + dst_wx)] == (int8_t)INF)
    {

        return 0;

    }

    path_length = Path_Wrap(src_wx, src_wy, dst_wx, dst_wy, &mvpth_x[0], &mvpth_y[0], WORLD_WIDTH);

    for(itr = 0; itr < path_length; itr++)
    {

        mvpth_c[itr] = movepath_cost_map->moves2[((mvpth_y[itr] * WORLD_WIDTH) + mvpth_x[itr])];  /* asm: mov al, [bx] / mov ah, 0 - the coordinates are read as unsigned bytes */

    }

    return path_length;

}


// WZD o148p03
// STK_GetPath()
/*
¿ start of overland move-mode/path / pathfinding ?

    populates movepath_cost_map path, x's, y's, and cost's
    returns path length

    Return:
        int16_t movepath_length
            ¿ count of map sqaures from source to destion ?
            returns 0 if Init_MovePathMap() or Update_MovePathMap() determine the destion map square is *impassible*
    
    "Army", not "Stack" - takes troop_count, doesn't touch _unit_stack, _unit_stack_count
    ¿ Units_Move_Path() ?

    ¿ UU_PathingVar1:  debug counter for movement path cache hits ?
    ¿ UU_PathingVar2:  debug counter for movement path cache misses ?
    // WZD dseg:CA8A  UU_PathingVar1 dw 0
    // WZD dseg:CA8C  UU_PathingVar2 dw 0
    dbg_ai_move_path_cache_hits
    dbg_ai_move_path_cache_misses
    DEDUCE: ¿ the usage here, incrementing without initializing, is another clue that variables initialized to zero can/do get put in the Uninitialized Data Data Segment ?

*/
/*
    Overland shortest-path driver — see doc/PathFinding/MoM-MovePath-Compare.md ("Move_Path_Find — overland").

    The overland solver SPLITS the shared 5-step skeleton across two functions, where Find_Shortest_Path
    (MAPGEN.c) does all five in a single body:
        [Skeleton 1 + 3]  init parallel arrays + relaxation sweep  -> delegated to Move_Path_Find() (MovePath.c)
        [Skeleton 2]      bail if the destination square is impassable
        [Skeleton 4]      back-trace dst -> Reach_From[] self-link
        [Skeleton 5]      reverse + 1-D index -> (x, y)
    The inline [Skeleton step N] labels below mark steps 2/4/5; steps 1/3 run inside the Move_Path_Find() call.
*/
int16_t Make_Move_Path(int16_t MvMd_0, int16_t MvMd_1, int16_t MvMd_2, int16_t MvMd_3, int16_t MvMd_4, int16_t MvMd_5, int16_t src_wx, int16_t src_wy, int16_t dst_wx, int16_t dst_wy, int16_t wp, int8_t mvpth_x[], int8_t mvpth_y[], int8_t mvpth_c[], int16_t use_search_box, int16_t stack_moves2, int16_t boatrider_count, int16_t troop_count, int16_t player_idx)
{
    int16_t ext_y2 = 0;
    int16_t ext_x2 = 0;
    int16_t ext_y1 = 0;
    int16_t ext_x1 = 0;
    int16_t dst_world_map_idx = 0;
    int16_t itr_wy = 0;
    int16_t itr_wx = 0;
    int16_t itr = 0;  // _SI_
    int16_t path_length = 0;  // _DI_
    // int16_t * ptr_reached_from = 0;  // DNE in Dasm
    /* CLAUDE */  /* REBUG */  /* asm: no stores - the two statements that used these had no asm counterpart */
    // int16_t reached_from = 0;  // DNE in Dasm

    EMMDATAH_Map();

    use_search_box = ST_TRUE;
    stack_moves2 = 8;
    _ai_move_path_idx = ST_UNDEFINED;

    if(player_idx == HUMAN_PLAYER_IDX)
    {
        use_search_box = ST_FALSE;
    }
    else
    {
        for(itr = 0; (itr < 140) && (_ai_move_path_table[itr].src_wx != ST_UNDEFINED); itr++)
        {
            if(
                (_ai_move_path_table[itr].src_wx == src_wx)
                &&
                (_ai_move_path_table[itr].srx_wy == src_wy)
                &&
                (_ai_move_path_table[itr].dst_wx == dst_wx)
                &&
                (_ai_move_path_table[itr].dst_wy == dst_wy)
                &&
                (_ai_move_path_table[itr].wp == wp))
            {
                _ai_move_path_idx = itr;
            }
        }
        if(_ai_move_path_idx != ST_UNDEFINED)
        {
            memcpy(&mvpth_x[0], &_ai_move_path_table[_ai_move_path_idx].wx_array[0], _ai_move_path_table[_ai_move_path_idx].length);  /* asm: _fmemcpy(ds:mvpth_x, ...) */
            memcpy(&mvpth_y[0], &_ai_move_path_table[_ai_move_path_idx].wy_array[0], _ai_move_path_table[_ai_move_path_idx].length);
            memcpy(&mvpth_c[0], &_ai_move_path_table[_ai_move_path_idx].cost_array[0], _ai_move_path_table[_ai_move_path_idx].length);
            dbg_ai_move_path_cache_hits++;
            return _ai_move_path_table[_ai_move_path_idx].length;
        }
        else
        {
            dbg_ai_move_path_cache_misses++;
        }
    }

Calc_Move_Path:

    Init_MovePathMap(MvMd_0, MvMd_1, MvMd_2, MvMd_3, MvMd_4, MvMd_5, wp);

    // HERE: stack_moves2 has been hard-coded to 8, so ALWAYS jumps over
    // caps every passable square's cost at 2
    if(
        (player_idx == HUMAN_PLAYER_IDX)
        &&
        (stack_moves2 == 1)
    )
    {
        for(itr_wy = 0; itr_wy < WORLD_HEIGHT; itr_wy++)
        {
            for(itr_wx = 0; itr_wx < WORLD_WIDTH; itr_wx++)
            {
                if(
                    (movepath_cost_map->moves2[((itr_wy * WORLD_WIDTH) + itr_wx)] != ST_UNDEFINED) &&
                    (movepath_cost_map->moves2[((itr_wy * WORLD_WIDTH) + itr_wx)] > 2)
                )
                {
                    movepath_cost_map->moves2[((itr_wy * WORLD_WIDTH) + itr_wx)] = 2;
                }
            }
        }
    }

    // sets movepath_cost_map->moves2[] from movement_mode_cost_maps[wp].UU_MvMd, walking, forester, mountaineer, swimming, sailing
    Update_MovePathMap(&movepath_cost_map->moves2[0], boatrider_count, troop_count, wp, player_idx, dst_wx, dst_wy, src_wx, src_wy);

    /* [Skeleton step 2]  Bail if the destination square is impassable (MoM-MovePath-Compare.md, "The shared skeleton"); returns path_length 0 via Done_Return_Zero. */
    if(movepath_cost_map->moves2[((dst_wy * WORLD_WIDTH) + dst_wx)] == (int8_t)INF)  /* CLAUDE  (int8_t)INF == -1; impassable byte 0xFF on this signed moves2 map */
    {
        return 0;
    }

    if(use_search_box == ST_TRUE)
    {
        Move_Path_Search_Box(src_wx, src_wy, dst_wx, dst_wy, &ext_x1, &ext_y1, &ext_x2, &ext_y2);

        for(itr_wy = 0; itr_wy < ext_y1; itr_wy++)
        {
            for(itr_wx = 0; itr_wx < WORLD_WIDTH; itr_wx++)
            {
                movepath_cost_map->moves2[((itr_wy * WORLD_WIDTH) + itr_wx)] = (int8_t)INF;
            }
        }

        for(itr_wy = ext_y2 + 1; itr_wy < WORLD_HEIGHT; itr_wy++)
        {
            for(itr_wx = 0; itr_wx < WORLD_WIDTH; itr_wx++)
            {
                movepath_cost_map->moves2[((itr_wy * WORLD_WIDTH) + itr_wx)] = (int8_t)INF;
            }
        }

        /* OGBUG  ext_y2 is never capped (Move_Path_Search_Box()), so for a box near the bottom edge the two loops below run to row 48 and write 0xFF past moves2[], into Reach_Costs[] - harmless in the OG, because Move_Path_Find() resets Reach_Costs[] first */
        if(ext_x1 < ext_x2)
        {
            for(itr_wy = ext_y1; itr_wy <= ext_y2; itr_wy++)
            {
                /* HACK */  if(itr_wy >= WORLD_HEIGHT) { continue; }  /* bounds the OG's writes past moves2[]; Move_Path_Find() would reset them anyway */
                for(itr_wx = 0; itr_wx < ext_x1; itr_wx++)
                {
                    movepath_cost_map->moves2[((itr_wy * WORLD_WIDTH) + itr_wx)] = (int8_t)INF;
                }
                for(itr_wx = ext_x2 + 1; itr_wx < WORLD_WIDTH; itr_wx++)
                {
                    movepath_cost_map->moves2[((itr_wy * WORLD_WIDTH) + itr_wx)] = (int8_t)INF;
                }
            }
        }
        else  /* the box wraps around the map edge */
        {
            for(itr_wy = ext_y1; itr_wy <= ext_y2; itr_wy++)
            {
                /* HACK */  if(itr_wy >= WORLD_HEIGHT) { continue; }  /* bounds the OG's writes past moves2[]; Move_Path_Find() would reset them anyway */
                for(itr_wx = ext_x2 + 1; itr_wx < ext_x1; itr_wx++)
                {
                    movepath_cost_map->moves2[((itr_wy * WORLD_WIDTH) + itr_wx)] = (int8_t)INF;
                }
            }
        }

        Move_Path_Find(src_wx, src_wy, movepath_cost_map);

        path_length = 0;
        dst_world_map_idx = (dst_wy * WORLD_WIDTH) + dst_wx;

        while (movepath_cost_map->Reach_From[dst_world_map_idx] != dst_world_map_idx)
        {
            movepath_cost_map->Reverse_Path[path_length] = dst_world_map_idx;
            dst_world_map_idx = movepath_cost_map->Reach_From[dst_world_map_idx];
            path_length++;
        }

        for(itr = 0; itr < path_length; itr++)
        {
            itr_wx = movepath_cost_map->Reverse_Path[path_length - 1 - itr] % WORLD_WIDTH;
            itr_wy = movepath_cost_map->Reverse_Path[path_length - 1 - itr] / WORLD_WIDTH;
            mvpth_x[itr] = (int8_t)itr_wx;
            mvpth_y[itr] = (int8_t)itr_wy;
            mvpth_c[itr] = movepath_cost_map->moves2[((itr_wy * WORLD_WIDTH) + itr_wx)];
        }

        if(path_length == 0)
        {
            use_search_box = ST_FALSE;
            goto Calc_Move_Path;
        }
    }

    if(use_search_box == ST_FALSE)
    {
        /* [Skeleton steps 1 + 3]  Move_Path_Find runs the array init + relaxation sweep, filling Reach_Costs[]/Reach_From[]. */
        Move_Path_Find(src_wx, src_wy, movepath_cost_map);
        /* [Skeleton step 4]  Back-trace from the destination through Reach_From[] until a self-link, collecting Reverse_Path[] (path_length stays 0 if dst was never reached). */
        path_length = 0;
        dst_world_map_idx = ((dst_wy * WORLD_WIDTH) + dst_wx);
        while(movepath_cost_map->Reach_From[dst_world_map_idx] != dst_world_map_idx)
        {
            movepath_cost_map->Reverse_Path[path_length] = dst_world_map_idx;
            dst_world_map_idx = movepath_cost_map->Reach_From[dst_world_map_idx];
            path_length++;
        }
        /* [Skeleton step 5]  Reverse the collected indices and convert each 1-D index to (x, y) -> mvpth_x/y/c[]. */
        for(itr = 0; itr < path_length; itr++)
        {
            itr_wx = (movepath_cost_map->Reverse_Path[((path_length - 1) - itr)] % WORLD_WIDTH);
            itr_wy = (movepath_cost_map->Reverse_Path[((path_length - 1) - itr)] / WORLD_WIDTH);
            mvpth_x[itr] = (int8_t)itr_wx;
            mvpth_y[itr] = (int8_t)itr_wy;
            mvpth_c[itr] = movepath_cost_map->moves2[((itr_wy * WORLD_WIDTH) + itr_wx)];
        }
    }

    return path_length;
}


// WZD o148p04
// drake178: TILE_ExtendRange()
/*
the search box Make_Move_Path() uses for an AI path: the rows and columns spanned by src and dst, widened on each side by a quarter of the distance
    if the two are more than half the map apart (dx > 30) the box wraps around the map edge instead, widened by 5: box_x1 > box_x2
    box_x1 / box_x2 wrap into 0 .. WORLD_WIDTH - 1;  box_y1 is floored at 0
*/
void Move_Path_Search_Box(int16_t src_wx, int16_t src_wy, int16_t dst_wx, int16_t dst_wy, int16_t * box_x1, int16_t * box_y1, int16_t * box_x2, int16_t * box_y2)
{
    int16_t x_extend = 0;
    int16_t y_extend = 0;
    int16_t x_distance = 0;

    y_extend = (abs(src_wy - dst_wy) / 4);

    if(src_wy <= dst_wy)
    {

        *box_y1 = (src_wy - y_extend);

        *box_y2 = (dst_wy + y_extend);

    }
    else
    {

        *box_y1 = (dst_wy - y_extend);

        *box_y2 = (src_wy + y_extend);

    }

    if(*box_y1 < 0)
    {

        *box_y1 = 0;

    }

    /* OGBUG  clamps box_y1 again where box_y2 was meant: box_y1 is at most the smaller wy, so this never fires, and box_y2 is never capped - it can reach 39 + 39 / 4 = 48 (asm: cmp [word ptr di], e_WORLD_HEIGHT - DI holds the box_y1 pointer) */
    if(*box_y1 >= WORLD_HEIGHT)
    {

        *box_y1 = (WORLD_HEIGHT - 1);

    }

    x_distance = abs(src_wx - dst_wx);

    if(x_distance > (WORLD_WIDTH / 2))
    {

        x_extend = 5;

        if(src_wx <= dst_wx)
        {

            *box_x1 = (dst_wx - x_extend);

            *box_x2 = (src_wx + x_extend);

        }
        else
        {

            *box_x1 = (src_wx - x_extend);

            *box_x2 = (dst_wx + x_extend);

        }

    }
    else
    {

        x_extend = (x_distance / 4);

        if(src_wx <= dst_wx)
        {

            *box_x1 = (src_wx - x_extend);

            *box_x2 = (dst_wx + x_extend);

        }
        else
        {

            *box_x1 = (dst_wx - x_extend);

            *box_x2 = (src_wx + x_extend);

        }

    }

    if(*box_x1 < 0)
    {

        *box_x1 += WORLD_WIDTH;

    }

    if(*box_x2 >= WORLD_WIDTH)
    {

        *box_x2 -= WORLD_WIDTH;

    }

}


// WZD o148p05
// sub_D601B()
/*
NIU  nothing in WIZARDS.EXE calls it (its thunk, sub_3626F, has no callers)
builds a move path from src to dst into mvpth_x[] / mvpth_y[] / mvpth_c[], returns its length
    straight_line: Path_Wrap()'s straight line, every step costing 2
    otherwise: the back-trace of movepath_cost_map->Reach_From[] from dst (as in Make_Move_Path()), each step costing its moves2[]
*/
int16_t Move_Path_Build__NIU(int16_t straight_line, int16_t src_wx, int16_t src_wy, int16_t dst_wx, int16_t dst_wy, int8_t mvpth_x[], int8_t mvpth_y[], int8_t mvpth_c[])
{
    int16_t world_map_idx = 0;
    int16_t straight_length = 0;
    int16_t step_wx = 0;
    int16_t step_wy = 0;
    int16_t itr = 0;  // _SI_
    int16_t path_length = 0;  // _DI_

    EMMDATAH_Map();

    path_length = 0;

    if(straight_line != ST_FALSE)
    {

        straight_length = Path_Wrap(src_wx, src_wy, dst_wx, dst_wy, &mvpth_x[0], &mvpth_y[0], WORLD_WIDTH);

        for(itr = 0; itr < straight_length; itr++)
        {

            mvpth_c[itr] = 2;

        }

        return straight_length;

    }

    world_map_idx = ((dst_wy * WORLD_WIDTH) + dst_wx);

    while(movepath_cost_map->Reach_From[world_map_idx] != world_map_idx)
    {

        movepath_cost_map->Reverse_Path[path_length] = world_map_idx;

        world_map_idx = movepath_cost_map->Reach_From[world_map_idx];

        path_length++;

    }

    for(itr = 0; itr < path_length; itr++)
    {

        step_wx = (movepath_cost_map->Reverse_Path[((path_length - 1) - itr)] % WORLD_WIDTH);

        step_wy = (movepath_cost_map->Reverse_Path[((path_length - 1) - itr)] / WORLD_WIDTH);

        mvpth_x[itr] = (int8_t)step_wx;

        mvpth_y[itr] = (int8_t)step_wy;

        mvpth_c[itr] = movepath_cost_map->moves2[((step_wy * WORLD_WIDTH) + step_wx)];

    }

    return path_length;

}


// WZD o148p06
// drake178: STK_SetOvlMoveMap()
/*
; calculates the movement cost (in half MPs) map for
; the selected plane from the passed movement type
; matrix and stores it into Temp_MoveMap_EMS@
*/
/*

*/
void Init_MovePathMap(int16_t MvMd_0, int16_t MvMd_1, int16_t MvMd_2, int16_t MvMd_3, int16_t MvMd_4, int16_t MvMd_5, int16_t wp)
{
    int8_t * movemap_ptr = 0;
    int8_t * terrain_flags_ptr = 0;
    int16_t map_squares = 0;
    int16_t var_6 = 0;
    int16_t road_bits = 0;
    int16_t itr_squares = 0;
    int16_t itr_wy = 0;
    int16_t itr_wx = 0;

    EMMDATAH_Map();

    if(MvMd_5 == ST_TRUE) { goto Flying; }
    if(MvMd_4 == ST_TRUE) { goto Sailing; }
    if((MvMd_1 == ST_TRUE) && (MvMd_2 == ST_TRUE)) { goto Yay_Pathfinding; } else { goto Nay_Pathfinding; }


Flying:
{

        Set_Memory(&movepath_cost_map->moves2[0], 10080, 2);  // drake178: BUG: we only use 2400 (960h) bytes of this!
        terrain_flags_ptr = (int8_t *)&_map_square_flags[wp * WORLD_SIZE];
        movemap_ptr = (int8_t *)&movepath_cost_map->moves2;
        map_squares = WORLD_SIZE;
        road_bits = (MSF_ROAD | MSF_EROAD);
        for(itr_squares = 0; itr_squares < map_squares; itr_squares++)
        {
            if((terrain_flags_ptr[itr_squares] & road_bits) != 0)
            {
                movemap_ptr[itr_squares] = 0;
            }
        }

    goto Done;

}


Sailing:
{

    memcpy(&movepath_cost_map->moves2[0], &movement_mode_cost_maps[wp].sailing.moves2[0], WORLD_SIZE);

    goto Done;

}


Yay_Pathfinding:
{

    if(MvMd_3 == ST_TRUE)
    {
        for(itr_wy = 0; itr_wy < WORLD_HEIGHT; itr_wy++)
        {
            for(itr_wx = 0; itr_wx < WORLD_WIDTH; itr_wx++)
            {
                movepath_cost_map->moves2[((itr_wy * WORLD_WIDTH) + itr_wx)] = 1;
            }
        }
    }
    else
    {
        for(itr_wy = 0; itr_wy < WORLD_HEIGHT; itr_wy++)
        {
            for(itr_wx = 0; itr_wx < WORLD_WIDTH; itr_wx++)
            {
                if(movement_mode_cost_maps[wp].walking.moves2[((itr_wy * WORLD_WIDTH) + itr_wx)] == 0)
                {
                    movepath_cost_map->moves2[((itr_wy * WORLD_WIDTH) + itr_wx)] = 0;
                }
                else if(movement_mode_cost_maps[wp].walking.moves2[((itr_wy * WORLD_WIDTH) + itr_wx)] == (int8_t)INF)  // CLAUDE == -1
                {
                    movepath_cost_map->moves2[((itr_wy * WORLD_WIDTH) + itr_wx)] = (int8_t)INF;  // CLAUDE == -1
                }
                else
                {
                    movepath_cost_map->moves2[((itr_wy * WORLD_WIDTH) + itr_wx)] = 1;
                }

            }
        }
    }

    goto Done;

}


Nay_Pathfinding:
{

    if(MvMd_1 == ST_TRUE)
    {
        memcpy(&movepath_cost_map->moves2[0], &movement_mode_cost_maps[wp].forester.moves2[0], WORLD_SIZE);
        if(MvMd_3 == ST_TRUE)
        {
            Copy_Memory_Less_Than(&movepath_cost_map->moves2[0], &movement_mode_cost_maps[wp].swimming.moves2[0], WORLD_SIZE);
        }
        if(MvMd_2 == ST_TRUE)
        {
            Copy_Memory_Less_Than(&movepath_cost_map->moves2[0], &movement_mode_cost_maps[wp].mountaineer.moves2[0], WORLD_SIZE);
        }
    }
    else if(MvMd_2 == ST_TRUE)
    {
        memcpy(&movepath_cost_map->moves2[0], &movement_mode_cost_maps[wp].mountaineer.moves2[0], WORLD_SIZE);
        if(MvMd_3 == ST_TRUE)
        {
            Copy_Memory_Less_Than(&movepath_cost_map->moves2[0], &movement_mode_cost_maps[wp].swimming.moves2[0], WORLD_SIZE);
        }
        if(MvMd_2 == ST_TRUE)
        {
            Copy_Memory_Less_Than(&movepath_cost_map->moves2[0], &movement_mode_cost_maps[wp].mountaineer.moves2[0], WORLD_SIZE);
        }

    }
    else if(MvMd_3 == ST_TRUE)
    {
        memcpy(&movepath_cost_map->moves2[0], &movement_mode_cost_maps[wp].swimming.moves2[0], WORLD_SIZE);
    }
    else
    {
        memcpy(&movepath_cost_map->moves2[0], &movement_mode_cost_maps[wp].walking.moves2[0], WORLD_SIZE);
    }

    goto Done;

}


Done:

    return;
}


// WZD o148p07
/* GEMINI */
/**
 * Clears the long-range path for a unit on the overland map.
 * This is done by setting the first word (likely the status or length) 
 * of the corresponding MovePath structure to -1.
 * 
 * The function ensures the path index is within the valid range (1 to 139).
 * Note: Index 0 is ignored/treated as invalid.
 */
/*

Loaded_Game_Update()
    / *
        BEGIN:  AI CONT / MOVE
    * /
    for(itr = 0; itr < 100; itr++)
    {
        _ai_move_path_table[itr] = -1;  // DEDU - INF / ST_UNDEFINED?
    }
    _ai_move_path_idx = ST_UNDEFINED;
    ...

*/
void Invalidate_AI_Move_Path(void)
{
    /* OGBUG  the test is > 0, not >= 0: cache record 0 is never invalidated (its src_wx is never set to ST_UNDEFINED), so the path held in record 0 stays valid in the cache */
    if(
        (_ai_move_path_idx > 0)
        &&
        (_ai_move_path_idx < 140)
    )
    {
        _ai_move_path_table[_ai_move_path_idx].src_wx = -1;  // INF / ST_UNDEFINED?
    }
}

// WZD o148p08
/*
OON XREF:
    Stack_Move_To()
...handles all AI / CP / NPC movement on the overland map, including pathfinding and move execution, and calls this function to store the calculated long-range path for a unit.
*/
void Cache_AI_Move_Path(int16_t player_idx, int16_t src_wx, int16_t src_wy, int16_t dst_wx, int16_t dst_wy, int16_t plane, int8_t * wx_array, int8_t * wy_array, int8_t * cost_array)
{
    int16_t duplicate = 0;
    int16_t dst_idx = 0;
    int16_t i = 0;
    int16_t src_idx = 0;
    struct s_AI_MOVE_PATH * path_ptr = NULL;

    /* Only process for AI players */
    if(player_idx == HUMAN_PLAYER_IDX)
    {
        return;
    }

    src_idx = -1;
    dst_idx = -1;
    
    /* Find the source and destination indices within the provided path arrays */
    for(i = 0; i < 35; i++)
    {
        if(wx_array[i] == src_wx && wy_array[i] == src_wy)
        {
            src_idx = i;
        }

        if(wx_array[i] == dst_wx && wy_array[i] == dst_wy)
        {
            dst_idx = i;
        }

        /* Optimization: break if both found */
        if(src_idx != -1 && dst_idx != -1)
        {
            break;
        }
    }

    /* Valid path must contain both points and move forward in the array */
    if(src_idx == -1 || dst_idx == -1 || dst_idx <= src_idx)
    {
        return;
    }

    /* Find an empty slot in the move path table */
    i = 0;
    while((i < 140) && (_ai_move_path_idx == -1))
    {
        if(_ai_move_path_table[i].src_wx == -1)
        {
            _ai_move_path_idx = i;
        }
        i++;
    }

    /* If no empty slot is found, return */
    if(_ai_move_path_idx == -1)
    {
        return;
    }

    /* Check if this specific path is already stored in the table */
    /* OGBUG: ignores the plane ... `_ai_move_path_table[i]->wp == plane` */
    duplicate = ST_FALSE;
    for(i = 0; i < 140; i++)
    {
        if(_ai_move_path_table[i].src_wx == src_wx &&
            _ai_move_path_table[i].srx_wy == src_wy &&
            _ai_move_path_table[i].dst_wx == dst_wx &&
            _ai_move_path_table[i].dst_wy == dst_wy)
        {
            duplicate = ST_TRUE;
            break;
        }
    }

    if(duplicate == ST_TRUE)
    {
        return;
    }

    /* Record the new path into the allocated slot */
    path_ptr = &_ai_move_path_table[_ai_move_path_idx];

    path_ptr->src_wx = src_wx;
    path_ptr->srx_wy = src_wy;
    path_ptr->dst_wx = dst_wx;
    path_ptr->dst_wy = dst_wy;
    path_ptr->wp = plane;
    path_ptr->length = dst_idx - src_idx;

    /* Copy the step coordinates and costs (skipping the source square itself) */
    memcpy(path_ptr->wx_array,   &wx_array[src_idx + 1],   path_ptr->length);
    memcpy(path_ptr->wy_array,   &wy_array[src_idx + 1],   path_ptr->length);
    memcpy(path_ptr->cost_array, &cost_array[src_idx + 1], path_ptr->length);

}
