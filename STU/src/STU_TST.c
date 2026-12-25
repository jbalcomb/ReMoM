/*
    SimTex Universe (STU)
    Test

*/

#include "STU_DBG.h"
#include "STU_LOG.h"
#include "STU_TST.h"

#include "../../MoX/src/MOX_DAT.h"
#include "../../MoX/src/MOM_DEF.h"

#include "../../MoM/src/CITYCALC.h" /* Kill_Unit() */
#include "../../MoM/src/MainScr.h"  /* Build_Unit_Stack() */
#include "../../MoM/src/Spellbook.h"
#include "../../MoM/src/NEXTTURN.h" /* Delete_Dead_Units() */
#include "../../MoM/src/UNITSTK.h"  /* Next_Idle_Stack() */
#include "../../MoM/src/Terrain.h"  /* Square_Is_Land() */
#include "../../MoM/src/DIPLODEF.h" /* DIPL_War */
#include "../../MoM/src/WZD_o059.h" /* Set_Square_Explored_Flags_Range() */

#include "../../ext/stu_compat.h"  /* stu_strcmp -- scenario selection */



void TST_Cheat_Power(int16_t player_idx)
{

    // Alt-PWR Cheat_Power()
    // _players[itr1].mana_reserve = 10000;
    // _players[itr1].gold_reserve = 10000;
    // _players[itr1].spell_casting_skill = 10000;
    // _players[itr1].Nominal_Skill = Player_Base_Casting_Skill(itr1);
    // _players[itr1].Skill_Left = _players[itr1].Nominal_Skill;

    _players[player_idx].gold_reserve = 32767;  // MAX_SINT32

    // NOWORKIE  "-1", because of Print_Integer_Right()  _players[player_idx].mana_reserve = 65535;  // MAX_UINT16
    _players[player_idx].mana_reserve = 32767;  // MAX_SINT32

    _players[player_idx].spell_casting_skill = 32767;  // MAX_SINT32
    _players[player_idx].Nominal_Skill = Player_Base_Casting_Skill(player_idx);  // 181
    _players[player_idx].Skill_Left = _players[player_idx].Nominal_Skill;

}

void TST_Learn_Spell(int16_t player_idx, int16_t spell_idx)
{
    int16_t spell_realm_idx = 0;
    int16_t spell_realm = 0;
    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: BEGIN: TST_Learn_Spell(%d, %d)", __FILE__, __LINE__, player_idx, spell_idx);
    spell_realm = ((spell_idx - 1) / NUM_SPELLS_PER_MAGIC_REALM);
    spell_realm_idx = ((spell_idx - 1) % NUM_SPELLS_PER_MAGIC_REALM);
    _players[player_idx].spells_list[((spell_realm * NUM_SPELLS_PER_MAGIC_REALM) + spell_realm_idx)] = sls_Known;
    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: END:  TST_Learn_Spell(%d, %d)", __FILE__, __LINE__, player_idx, spell_idx);
}

/*
takes either Id or Location
kills all units in the stack

*/
void TST_Delete_Stack(int16_t target_unit_idx, int16_t target_wx, int16_t target_wy, int16_t target_wp)
{
    int16_t itr_units = 0;

    if(target_unit_idx != ST_UNDEFINED)
    {
        target_wx = _UNITS[target_unit_idx].wx;
        target_wy = _UNITS[target_unit_idx].wy;
        target_wp = _UNITS[target_unit_idx].wp;
    }
    for(itr_units = 0; itr_units < _units; itr_units++)
    {
        if(
            (_UNITS[itr_units].wx == target_wx)
            &&
            (_UNITS[itr_units].wy == target_wy)
            &&
            (_UNITS[itr_units].wp == target_wp)
        )
        {
            Kill_Unit(itr_units, kt_Normal);
        }
    }
    Delete_Dead_Units();

    /* Delete_Dead_Units -> Delete_Structure renumbers _UNITS[], so the currently-selected _unit and
       _unit_stack[] now hold pre-compaction indices (that is the Earth-Elemental-in-the-unit-window
       bug -- a stale index landing on a different unit).  Re-select via the game's own post-turn path
       (NEXTTURN.c:469 does exactly this): Next_Idle_Stack picks a valid idle stack, updates _unit,
       rebuilds _unit_stack[] fresh through Select_Unit_Stack -> Build_Unit_Stack, and sets the map
       focus.  Rebuilding for the deleted square instead would leave an empty (unselected) stack. */
    Next_Idle_Stack(HUMAN_PLAYER_IDX, &_map_x, &_map_y, &_map_plane);
}

/* Selected by ReMoM's `--patch <name>`.  NULL = inert; see STU_TST.h for why this is not gated
   behind STU_DEBUG. */
const char * g_tst_patch_scenario = NULL;


/*
    som_ready -- the human wizard knows the Spell of Mastery and can afford to cast it.

    This sets PRECONDITIONS ONLY.  Nothing here casts the spell, decides the game is over, or touches
    a presentation function.  After this runs, the player (or a .hms script) opens the spellbook and
    casts it, SBookScr.c hands off to Play_Mastery_Start_Flic(), casting accumulates over turns, and
    when it completes OverSpel.c calls Play_Mastery_Win_Flic() and the endgame plays out -- all the game's
    own logic.  That distinction is the whole point; see doc/@AI_Plans/BRA-Demo-Reel.md section 9.
*/
static void TST_Scenario_Som_Ready(int16_t player_idx)
{
    TST_Learn_Spell(player_idx, spl_Spell_Of_Mastery);
    TST_Cheat_Power(player_idx);

    LOG_INFO(LOG_CAT_GENERAL, "[TST] scenario 'som_ready': player %d knows Spell of Mastery; mana=%d skill=%d skill_left=%d", player_idx, _players[player_idx].mana_reserve, _players[player_idx].spell_casting_skill, _players[player_idx].Skill_Left);
}


/*
    som_casting -- the human wizard is mid-cast on the Spell of Mastery, one turn from completing.

    This is the second half of the two-part Spell-of-Mastery filming (BRA-Demo-Reel.md section 9.2).
    Part 1 (som_ready) films the human BEGINNING the cast; this films it COMPLETING and the endgame.
    The many turns of accumulation between the two are simply not filmed -- that is editing, not
    fabrication, and both halves are real game logic from states a real game reaches.

    Why this state is legitimately reachable: a wizard who selected the Spell of Mastery some turns
    ago and has been pouring skill into it every turn since holds exactly these fields.  We are not
    inventing a state, we are starting at turn 27 of 28 instead of playing the first 27.

    Nothing here casts anything.  On the next turn NEXTTURN.c's per-turn loop applies Skill_Left,
    drives casting_cost_remaining to 0, and the existing check at NEXTTURN.c:453 fires
    Cast_Spell_Overland() -> OverSpel.c -> Play_Mastery_Win_Flic() -> the endgame.  All the game's own code.
*/
static void TST_Scenario_Som_Casting(int16_t player_idx)
{
    int16_t one_turn_of_casting = 0;

    /*
        starting from SAVETEST.GAM
    */
    // When it hits next turn, the AI initiates combat with the human, so we need to patch the data so that doesn't happen. We need to delete the stack contain unit_idx 685 at 20,16
    TST_Delete_Stack(685, 20, 16, 0);

    TST_Learn_Spell(player_idx, spl_Spell_Of_Mastery);
    TST_Cheat_Power(player_idx);

    /* Leave less than a single turn's casting to do, so the very next Next Turn completes it.
       Nominal_Skill is what the per-turn loop subtracts (NEXTTURN.c:3350). */
    one_turn_of_casting = (_players[player_idx].Nominal_Skill / 2);
    if(one_turn_of_casting < 1)
    {
        one_turn_of_casting = 1;
    }

    _players[player_idx].casting_spell_idx = spl_Spell_Of_Mastery;
    _players[player_idx].casting_cost_original = (uint16_t)spell_data_table[spl_Spell_Of_Mastery].casting_cost;
    _players[player_idx].casting_cost_remaining = (uint16_t)one_turn_of_casting;

    LOG_INFO(LOG_CAT_GENERAL, "[TST] scenario 'som_casting': player %d mid-cast on Spell of Mastery; cost_original=%d cost_remaining=%d nominal_skill=%d", player_idx, _players[player_idx].casting_cost_original, _players[player_idx].casting_cost_remaining, _players[player_idx].Nominal_Skill);
}


/*
    som_casting_ariel -- som_casting, with the human wizard using Ariel's portrait (wizard_id 11).
    For DeMoM_Win_Animation: Play_Win_Flic() picks the hands picture by wizard_id, and Rjak's (6) is the default,
    so his win screen can't show whether the switch is right.  Ariel gets the female hands (WIN.LBX 18).
    Reachable: a custom wizard may take any portrait and keep any name; no AI in SAVETEST.GAM uses Ariel's.
*/
static void TST_Scenario_Som_Casting_Ariel(int16_t player_idx)
{
    TST_Scenario_Som_Casting(player_idx);
    _players[player_idx].wizard_id = 11;
    LOG_INFO(LOG_CAT_GENERAL, "[TST] scenario 'som_casting_ariel': player %d wizard_id=%d", player_idx, _players[player_idx].wizard_id);
}


/*
    som_casting_ai -- a computer wizard has paid the last of the Spell of Mastery's cost and finishes it on its next turn.
    For DeMoM_Lose_Animation: ending the human's turn runs the AI's turn, AI_Next_Turn() casts the spell (it casts when
    casting_cost_remaining is already 0 at the start of the AI's turn), and Play_Mastery_Loose_Flic() -> Play_Loose_Flic() runs.
    Reachable: the state a wizard is in after the Next Turn that paid the spell's last mana.
*/
static void TST_Scenario_Som_Casting_AI(int16_t player_idx)
{
    TST_Scenario_Som_Casting(player_idx);
    _players[player_idx].casting_cost_remaining = 0;
    LOG_INFO(LOG_CAT_GENERAL, "[TST] scenario 'som_casting_ai': player %d casting_cost_remaining=%d", player_idx, _players[player_idx].casting_cost_remaining);
}


/*
    conquest_ready --a human stack stands beside an AI wizard's fortress city, which has no garrison.
    For DeMoM_Conquest_Animation: the script moves the stack east into the city, the battle is resolved (strategic
    combat), and Change_City_Ownership() -> Resolve_Wizard_Conquest() -> Play_Conquest_Flic() runs as the game's own logic.
    Reachable: the garrison could have died in an earlier battle, and the human's fortress garrison could have walked there.
    The human's other units are put on patrol so Next_Idle_Stack() selects the staged stack.
*/
static void TST_Scenario_Conquest_Ready(int16_t player_idx, int16_t target_player_idx)
{
    int16_t fortress_wx = 0;
    int16_t fortress_wy = 0;
    int16_t fortress_wp = 0;
    int16_t home_wx = 0;
    int16_t home_wy = 0;
    int16_t home_wp = 0;
    int16_t stage_wx = 0;
    int16_t moved_count = 0;
    int16_t itr_units = 0;

    fortress_wx = _FORTRESSES[target_player_idx].wx;
    fortress_wy = _FORTRESSES[target_player_idx].wy;
    fortress_wp = _FORTRESSES[target_player_idx].wp;
    home_wx = _FORTRESSES[player_idx].wx;
    home_wy = _FORTRESSES[player_idx].wy;
    home_wp = _FORTRESSES[player_idx].wp;
    stage_wx = (fortress_wx - 1);

    if(Square_Is_Land(stage_wx, fortress_wy, fortress_wp) != ST_TRUE)
    {
        LOG_ERROR(LOG_CAT_GENERAL, "[TST] scenario 'conquest_ready': staging square (%d,%d,%d) west of player %d's fortress is not land -- nothing patched", stage_wx, fortress_wy, fortress_wp, target_player_idx);
        return;
    }

    for(itr_units = 0; itr_units < _units; itr_units++)
    {
        if((_UNITS[itr_units].wx == stage_wx) && (_UNITS[itr_units].wy == fortress_wy) && (_UNITS[itr_units].wp == fortress_wp) && (_UNITS[itr_units].owner_idx != ST_UNDEFINED))
        {
            LOG_ERROR(LOG_CAT_GENERAL, "[TST] scenario 'conquest_ready': staging square (%d,%d,%d) holds unit %d of player %d -- nothing patched", stage_wx, fortress_wy, fortress_wp, itr_units, _UNITS[itr_units].owner_idx);
            return;
        }
    }

    TST_Delete_Stack(ST_UNDEFINED, fortress_wx, fortress_wy, fortress_wp);

    /* at war, so moving in doesn't ask "You have a treaty with ...  Do you still wish to attack?" */
    _players[player_idx].Dipl.Dipl_Status[target_player_idx] = DIPL_War;
    _players[target_player_idx].Dipl.Dipl_Status[player_idx] = DIPL_War;

    for(itr_units = 0; itr_units < _units; itr_units++)
    {
        if(_UNITS[itr_units].owner_idx != player_idx) { continue; }
        if((_UNITS[itr_units].wx == home_wx) && (_UNITS[itr_units].wy == home_wy) && (_UNITS[itr_units].wp == home_wp) && (moved_count < MAX_STACK))
        {
            _UNITS[itr_units].wx = (int8_t)stage_wx;
            _UNITS[itr_units].wy = (int8_t)fortress_wy;
            _UNITS[itr_units].wp = (int8_t)fortress_wp;
            _UNITS[itr_units].moves2 = _UNITS[itr_units].moves2_max;
            _UNITS[itr_units].Finished = ST_FALSE;
            _UNITS[itr_units].Status = us_Ready;
            moved_count++;
        }
        else
        {
            _UNITS[itr_units].Status = us_Patrol;
            _UNITS[itr_units].Finished = ST_TRUE;  /* Find_Nearest_Ready_Unit() skips Finished units, as it does units given orders */
        }
    }

    Set_Square_Explored_Flags_Range(stage_wx, fortress_wy, fortress_wp, 2);

    Next_Idle_Stack(player_idx, &_map_x, &_map_y, &_map_plane);

    LOG_INFO(LOG_CAT_GENERAL, "[TST] scenario 'conquest_ready': player %d fortress (%d,%d,%d) emptied; %d units of player %d moved from (%d,%d,%d) to (%d,%d,%d); _unit=%d", target_player_idx, fortress_wx, fortress_wy, fortress_wp, moved_count, player_idx, home_wx, home_wy, home_wp, stage_wx, fortress_wy, fortress_wp, _unit);
}


void TST_Patch_Game_Data(void)
{
    int16_t player_idx = 0;
    int16_t spell_idx = 0;

    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: BEGIN: TST_Patch_Game_Data()", __FILE__, __LINE__);

    player_idx = HUMAN_PLAYER_IDX;

    // TST_Cheat_Power(player_idx);

    // TST_Learn_Spell(player_idx, spl_Earth_To_Mud);

    // _CITIES[0].enchantments[FLYING_FORTRESS] = ST_TRUE;
    // _CITIES[0].enchantments[CHAOS_WARD] = ST_TRUE;
    // _players[0].Globals[DETECT_MAGIC     ] = (0 + 1);  // 206  spl_Detect_Magic
    // _players[1].Globals[AWARENESS        ] = (1 + 1);  // 209  spl_Awareness



    /* Inert unless a scenario was explicitly requested.  A normal player's run returns here having
       changed nothing, which is exactly what this function does today. */
    if(g_tst_patch_scenario == NULL)
    {
        return;
    }

    LOG_INFO(LOG_CAT_GENERAL, "[TST] applying scenario patch '%s'", g_tst_patch_scenario);

    if(stu_strcmp(g_tst_patch_scenario, "som_ready") == 0)
    {
        TST_Scenario_Som_Ready(player_idx);
    }
    else if(stu_strcmp(g_tst_patch_scenario, "som_casting") == 0)
    {
        TST_Scenario_Som_Casting(player_idx);
    }
    else if(stu_strcmp(g_tst_patch_scenario, "som_casting_ariel") == 0)
    {
        TST_Scenario_Som_Casting_Ariel(player_idx);
    }
    else if(stu_strcmp(g_tst_patch_scenario, "som_casting_ai") == 0)
    {
        TST_Scenario_Som_Casting_AI(1);  /* SAVETEST.GAM: player 1 is Freya */
    }
    else if(stu_strcmp(g_tst_patch_scenario, "conquest_ready") == 0)
    {
        TST_Scenario_Conquest_Ready(player_idx, 3);  /* SAVETEST.GAM: player 3 is Kali */
    }
    else
    {
        LOG_INFO(LOG_CAT_GENERAL, "[TST] unknown scenario '%s' -- nothing patched", g_tst_patch_scenario);
    }



    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: END: TST_Patch_Game_Data()", __FILE__, __LINE__);
}
