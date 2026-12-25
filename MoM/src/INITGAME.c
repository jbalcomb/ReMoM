/*
    MAGIC.EXE
    ovr056
*/

#include "../../MoX/src/MOM_DAT.h"
#include "../../MoX/src/MOM_DEF.h"  /* WORLD_SIZE, WORLD_OVERFLOW, NUM_PLANES (CI overrun inject) */
#include "../../MoX/src/MOX_DAT.h"
#include "../../MoX/src/MOX_DEF.h"
#include "../../MoX/src/random.h"

#include "../../STU/src/STU_LOG.h"  /* Init_Heroes Spells write trace */
#include "../../STU/src/STU_GD_MoM.h"  /* STU_GD_ONCE(), STU_GD_DO(), STU_GD_Dump_*() */  /* CLAUDE */

#include "NewGame.h"
#include "Spellbook.h"
#include "UNITTYPE.h"

#include "INITGAME.h"

#include "../../ext/stu_compat.h"

#include <string.h>
#include <stdio.h>





// MGC  dseg:2AD0
extern struct s_WIZARD_PRESET _wizard_presets_table[15];

// MGC  dseg:2C6A
extern struct s_DEFAULT_SPELLS _default_spells[5];

// MGC  dseg:354C
extern int16_t TBL_AI_Realm_PRS[6][6];
// MGC  dseg:3594
extern int16_t TBL_AI_Realm_OBJ[6][5];
// MGC  dseg:35D0
extern struct S_HERO_TEMPLATE _hero_premade_table[NUM_HERO_TYPES];

// ...oops... MGC  dseg:8A42 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00+_start_spells s_Init_Spells_Table <0>   ; DATA XREF: GAME_New_Screen_5+171vw ...
// MGC  dseg:8A42 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00+_player_start_spells s_Init_Base_Realms 6 dup(<0>)
// ...needed by INITGAME.c, so defn in NewGame.h
extern struct s_Init_Base_Realms _player_start_spells[PLAYER_COUNT_MAX];

// MGC o051p36
void Draw_Advancing_Fill_Message(int16_t percent);



// MGC o056p01
/**
 * @brief Initializes AI player profiles and their starting spell libraries.
 *
 * @details
 * Builds non-human wizard setup data for a new game by first generating AI
 * wizard profiles, then copying default realm spell selections into
 * `_player_start_spells` for each computer player, and finally creating each
 * AI wizard's known/knowable spell library.
 *
 * The neutral player record is also initialized with baseline values used by
 * neutral units/cities in world simulation.
 *
 * Side effects include mutation of global game-state tables such as
 * `_players[]` and `_player_start_spells[]`.
 *
 * @note Player index 0 (human) is skipped in the AI spell-copy loop; AI
 *       initialization begins at player index 1 and runs to `_num_players - 1`.
 *
 * @return void
 *
 * @see Init_Computer_Player_Profiles
 * @see Init_Spell_Libraries
 */
void Init_Computer_Players(void)
{
    int16_t itr_players = 0;
    int16_t itr2 = 0;

    TRACE_ENTER();

    Init_Computer_Player_Profiles();
    STU_GD_DO(STU_GD_Dump_Players("100_Wizard_Profile_P"));  /* CLAUDE */

    for(itr_players = 0; itr_players < _num_players; itr_players++)
    {
        LOG_TRACE(LOG_CAT_GENERAL, "DEBUG: _players[%d].spellranks[]: N%d, S%d, C%d, L%d, D%d",
                itr_players,
                _players[itr_players].spellranks[sbr_Nature],
                _players[itr_players].spellranks[sbr_Sorcery],
                _players[itr_players].spellranks[sbr_Chaos],
                _players[itr_players].spellranks[sbr_Life],
                _players[itr_players].spellranks[sbr_Death]);
    }
    // HERE:  We have logged and verified the spellranks values betwen OG-MoM and ReMoM, 100% match.

    for(itr2 = 0; itr2 < 13; itr2++)
    {
        LOG_TRACE(LOG_CAT_GENERAL, "DEBUG: _default_spells[%d]: N%d, S%d, C%d, L%d, D%d",
                itr2,
                _default_spells[sbr_Nature].spells[itr2],
                _default_spells[sbr_Sorcery].spells[itr2],
                _default_spells[sbr_Chaos].spells[itr2],
                _default_spells[sbr_Life].spells[itr2],
                _default_spells[sbr_Death].spells[itr2]);
    }

    for(itr_players = 1; itr_players < _num_players; itr_players++)
    {

        for(itr2 = 0; itr2 < 13; itr2++)
        {

            _player_start_spells[itr_players].realms[sbr_Nature].spells[itr2]   = _default_spells[sbr_Nature].spells[itr2];
            _player_start_spells[itr_players].realms[sbr_Sorcery].spells[itr2]  = _default_spells[sbr_Sorcery].spells[itr2];
            _player_start_spells[itr_players].realms[sbr_Chaos].spells[itr2]    = _default_spells[sbr_Chaos].spells[itr2];
            _player_start_spells[itr_players].realms[sbr_Life].spells[itr2]     = _default_spells[sbr_Life].spells[itr2];
            _player_start_spells[itr_players].realms[sbr_Death].spells[itr2]    = _default_spells[sbr_Death].spells[itr2];

        }

    }

    for(itr_players = 1; itr_players < _num_players; itr_players++)
    {
        for(itr2 = 0; itr2 < 13; itr2++)
        {
            LOG_TRACE(LOG_CAT_GENERAL, "DEBUG: _player_start_spells[%d]: N%d, S%d, C%d, L%d, D%d",
                    itr_players,
                    _player_start_spells[itr_players].realms[sbr_Nature].spells[itr2],
                    _player_start_spells[itr_players].realms[sbr_Sorcery].spells[itr2],
                    _player_start_spells[itr_players].realms[sbr_Chaos].spells[itr2],
                    _player_start_spells[itr_players].realms[sbr_Life].spells[itr2],
                    _player_start_spells[itr_players].realms[sbr_Death].spells[itr2]);
        }
    }

    Init_Spell_Libraries();
    STU_GD_DO(STU_GD_Dump_Players("101_Spell_Library_P"));  /* CLAUDE */

    _players[NEUTRAL_PLAYER_IDX].Defeated_Wizards = 0;

    _players[NEUTRAL_PLAYER_IDX].average_unit_cost = 0;

    TRACE_EXIT();
}


// MGC o056p02
/* COPILOT */
/**
 * @brief Finalizes per-player and global runtime state for a new game.
 *
 * @details
 * Runs the late initialization pass after the world, cities, and fortress
 * records already exist. The routine advances the world-building progress
 * display, clears item state, initializes hero data, resets player runtime
 * fields, seeds AI strategy timers, derives AI personalities/objectives,
 * copies fortress coordinates into each player's summoning-circle state,
 * clears message counters, and computes initial wizard-to-wizard diplomatic
 * relations.
 *
 * It then derives each active player's `capital_race` from the matching entry
 * in `_CITIES[]`, assigns the human player's starting gold from `_difficulty`,
 * and gives each AI player a fixed opening treasury plus an initial
 * `_ai_reevaluate_summoning_circle_countdown[]` delay randomized in the range `[80, 119]`.
 * CLAUDE: the range is [81, 120] -- Random(40) returns 1..40.
 *
 * @return void
 *
 * @note Expects `_num_players`, `_players[]`, `_CITIES[]`, and fortress data
 *       to have already been populated by earlier new-game setup.
 * @note Mutates several global runtime tables as part of the final startup
 *       pass.
 *
 * @see Draw_Advancing_Fill_Message
 * @see Initialize_Items
 * @see Init_Heroes
 * @see Init_Players
 * @see Init_AI_Strategy
 * @see Init_NPC_Personalities_Objectives
 * @see Init_Summoning_Circle_And_Spell_Of_Mastery
 * @see Initialize_Reports_MGC
 * @see Init_Diplomatic_Relations
 */
void Init_New_Game_Data(void)
{
    int16_t itr_players = 0;

    TRACE_ENTER();

    Draw_Advancing_Fill_Message(100);

    Initialize_Items();
    STU_GD_DO(STU_GD_Dump_Items("200_Initialize_Items_I"));  /* CLAUDE */

    Init_Heroes();
    STU_GD_DO(STU_GD_Dump_Players("201_Init_Heroes_P"));  /* CLAUDE */
    STU_GD_DO(STU_GD_Dump_Heroes("202_Init_Heroes_HE"));  /* CLAUDE */

    Init_Players();
    STU_GD_DO(STU_GD_Dump_Players("203_Init_Players_P"));  /* CLAUDE */

    Init_AI_Strategy();
    STU_GD_DO(STU_GD_Dump_Players("204_Init_CP_Strategy_P"));  /* CLAUDE */

    Init_NPC_Personalities_Objectives();
    STU_GD_DO(STU_GD_Dump_Players("205_Init_Magic_Pers_Obj_P"));  /* CLAUDE */

    Init_Summoning_Circle_And_Spell_Of_Mastery();
    STU_GD_DO(STU_GD_Dump_Players("206_Init_Summoning_Circle_P"));  /* CLAUDE */

    Initialize_Reports_MGC();

    for(itr_players = 0; itr_players < _num_players; itr_players++)
    {
        _players[itr_players].capital_race = _CITIES[itr_players].race;
    }
    STU_GD_DO(STU_GD_Dump_Players("207_capital_race_P"));  /* CLAUDE */  /* at-entry Init_Diplomatic_Relations() */

    Init_Diplomatic_Relations();
    STU_GD_DO(STU_GD_Dump_Players("208_Init_Diplomatic_Relations_P"));  /* CLAUDE */

    _players[HUMAN_PLAYER_IDX].gold_reserve = ((5 - _difficulty) * 25);
    for(itr_players = 1; itr_players < _num_players; itr_players++)
    {
        _players[itr_players].gold_reserve = 150;
        _ai_reevaluate_summoning_circle_countdown[itr_players] = (80 + Random(40));
    }
    STU_GD_DO(STU_GD_Dump_Players("209_gold_reserve_P"));  /* CLAUDE */  /* on-return Init_New_Game_Data() */

    TRACE_EXIT();

}


// MGC o056p03
/*
sets the starting relations between all wizards based
on their spellbooks
RE-CHECK: sets fields $182 to the visible relations
 and $4B0 to 0 - what are these?
 */
/*
    sets Grand Vizier to 'off'

*/
void Init_Diplomatic_Relations(void)
{
    int16_t p1_ranks = 0;
    int16_t p2_ranks = 0;
    int16_t max_chaos = 0;
    int16_t sum_life = 0;
    int16_t max_death = 0;
    int16_t itr_players1 = 0;
    int16_t itr_players2 = 0;
    int16_t score = 0;  /* player pair's initial diplomatic relation score */
    int16_t shared_ranks = 0;  // DNE in Dasm

    TRACE_ENTER();

    grand_vizier = ST_FALSE;

    for(itr_players1 = 0; itr_players1 < _num_players; itr_players1++)
    {

        for(itr_players2 = (itr_players1 + 1); itr_players2 < _num_players; itr_players2++)
        {

            max_death = _players[itr_players1].spellranks[sbr_Death];

            if(_players[itr_players2].spellranks[sbr_Death] > max_death) { max_death = _players[itr_players2].spellranks[sbr_Death]; }

            sum_life =  _players[itr_players1].spellranks[sbr_Life];
            sum_life += _players[itr_players2].spellranks[sbr_Life];

            max_chaos = _players[itr_players1].spellranks[sbr_Chaos];
            if(_players[itr_players2].spellranks[sbr_Chaos] > max_chaos) { max_chaos = _players[itr_players2].spellranks[sbr_Chaos]; }

            score = 0;
            if((sum_life > 0) && (max_death > 0))
            {
                score -= ((sum_life + max_death) * 5);
            }
            else
            {
                score += (sum_life * 2);
                score -= (max_death * 3);
            }

            score -= (max_chaos * 2);

            p2_ranks = _players[itr_players2].spellranks[sbr_Sorcery];
            p1_ranks = _players[itr_players1].spellranks[sbr_Sorcery];
            shared_ranks = MIN(p1_ranks,p2_ranks);
            score += (shared_ranks * 2);

            p2_ranks = _players[itr_players2].spellranks[sbr_Chaos];
            p1_ranks = _players[itr_players1].spellranks[sbr_Chaos];
            shared_ranks = MIN(p1_ranks,p2_ranks);
            score += (shared_ranks * 2);

            p2_ranks = _players[itr_players2].spellranks[sbr_Nature];
            p1_ranks = _players[itr_players1].spellranks[sbr_Nature];
            shared_ranks = MIN(p1_ranks,p2_ranks);
            score += (shared_ranks * 2);

            p2_ranks = _players[itr_players2].spellranks[sbr_Life];
            p1_ranks = _players[itr_players1].spellranks[sbr_Life];
            shared_ranks = MIN(p1_ranks,p2_ranks);
            score += (shared_ranks * 2);

            SETMIN(score,-90);

            _players[itr_players1].Dipl.Visible_Rel[itr_players2] = (int8_t)score;
            _players[itr_players2].Dipl.Visible_Rel[itr_players1] = (int8_t)score;

            _players[itr_players1].Dipl.Default_Rel[itr_players2] = (int8_t)score;
            _players[itr_players2].Dipl.Default_Rel[itr_players1] = (int8_t)score;

            _players[itr_players1].peace_duration[itr_players2] = 0;
            _players[itr_players2].peace_duration[itr_players1] = 0;

        }

    }

    TRACE_EXIT();

}


// MGC o056p04
void Initialize_Items(void)
{
    int16_t itr = 0;
    TRACE_ENTER();
    for(itr = 0; itr < NUM_ITEMS; itr++)
    {
        _ITEMS[itr].cost = 0;
    }
    for(itr = 0; itr < NUM_PREFAB_ITEMS; itr++)
    {
        _prefab_item_table[itr] = 0;
    }
    TRACE_EXIT();
}


// MGC o056p05
/*
sets the summon location and spell of mastery
research cost into the record of every wizard
*/
/*
    sets summon wx,wy,wp from fortress wx,wy,wp, for all players
    sets research cost for Spell of Mastery, for all players    
*/
void Init_Summoning_Circle_And_Spell_Of_Mastery(void)
{
    int16_t itr_players = 0;
    TRACE_ENTER();
    for(itr_players = 0; itr_players < _num_players; itr_players++)
    {
        _players[itr_players].summon_wp = _FORTRESSES[itr_players].wp;
        _players[itr_players].summon_wx = _FORTRESSES[itr_players].wx;
        _players[itr_players].summon_wy = _FORTRESSES[itr_players].wy;
        _players[itr_players].som_research_cost = spell_data_table[spl_Spell_Of_Mastery].research_cost;
        if(
            (_players[itr_players].spellranks[0] == 11) ||
            (_players[itr_players].spellranks[1] == 11) ||
            (_players[itr_players].spellranks[2] == 11) ||
            (_players[itr_players].spellranks[3] == 11) ||
            (_players[itr_players].spellranks[4] == 11)
        )
        {
            _players[itr_players].som_research_cost -= 3000;
        }
    }
    TRACE_EXIT();
}


// MGC o056p06
/*
sets the primary and secondary realms into each player's wizard record, then rolls out the AI personalities and objectives based on that and the retorts already stored
*/
/*
    sets Primary_Realm and Secondary_Realm for all players
    sets starting spells for AI players
    sets Personality and Object for AI players
*/
/**
 * @brief Derives primary/secondary realms, seeds AI starting spells, and assigns AI personality/objective.
 *
 * @details
 * Performs new-game magic-profile initialization in two stages:
 * - Human player: determines `Prim_Realm` and `Sec_Realm` from spellbook ranks,
 *   with secondary collapsing to primary when no second realm rank exists.
 * - AI players (`1 .. _num_players-1`):
 *   - determines primary/secondary realms from spellbook ranks,
 *   - grants realm-based starting summon spells,
 *   - on hard+ difficulty applies additional realm-based spell seeding,
 *   - builds weighted personality/objective pools from realm tables,
 *   - applies retort-based weight modifiers,
 *   - draws weighted random `Personality` and `Objective` assignments.
 *
 * The function also enforces realm-ethic constraints in weighting
 * (`Life` cannot be maniacal, `Death` cannot be peaceful) before weighted picks.
 *
 * @return void
 *
 * @note Mutates `_players[]` fields including `Prim_Realm`, `Sec_Realm`,
 *       `spells_list`, `Personality`, and `Objective`.
 * @note Uses global weighting tables `TBL_AI_Realm_PRS` and
 *       `TBL_AI_Realm_OBJ`.
 * @warning Preserves legacy behaviors and known quirks documented in nearby
 *          comments (including realm/spell mismatch checks in hard+ seeding).
 */
void Init_NPC_Personalities_Objectives(void)
{
    int16_t AI_OBJ_Weights[6] = { 0, 0, 0, 0, 0, 0 };
    int16_t AI_PRS_Weights[6] = { 0, 0, 0, 0, 0, 0 };
    int16_t Max_Value = 0;
    int16_t Random_Result = 0;
    int16_t Secondary_Realm = 0;
    int16_t Primary_Realm = 0;
    int16_t Picked_Objective = 0;
    int16_t Picked_Personality = 0;
    int16_t spellranks = 0;
    int16_t itr = 0;
    int16_t itr_players = 0;

    TRACE_ENTER();

    /* Phase 1 */
    /* Determine human player's primary and secondary realms */
    Primary_Realm = 0;
    spellranks = _players[HUMAN_PLAYER_IDX].spellranks[0];
    for(itr = 1; itr < NUM_MAGIC_TYPES; itr++)
    {
        if(_players[HUMAN_PLAYER_IDX].spellranks[itr] > spellranks)
        {
            Primary_Realm = itr;
            spellranks = _players[HUMAN_PLAYER_IDX].spellranks[itr];
        }
    }
    /* OGBUG  the secondary scan starts from Nature (0) with Nature's book count and takes only a realm with MORE books that is not the primary: with a Nature primary nothing can beat it, so Sec_Realm is always Nature too; a tie with Nature for second place also goes to Nature */
    Secondary_Realm = 0;
    spellranks = _players[HUMAN_PLAYER_IDX].spellranks[0];
    for(itr = 1; itr < NUM_MAGIC_TYPES; itr++)
    {
        if(_players[HUMAN_PLAYER_IDX].spellranks[itr] > spellranks)
        {
            if(itr != Primary_Realm)
            {
                Secondary_Realm = itr;
                spellranks = _players[HUMAN_PLAYER_IDX].spellranks[itr];
            }
        }
    }
    if(_players[HUMAN_PLAYER_IDX].spellranks[Secondary_Realm] == 0) { Secondary_Realm = Primary_Realm; }
    _players[HUMAN_PLAYER_IDX].Prim_Realm = Primary_Realm;
    _players[HUMAN_PLAYER_IDX].Sec_Realm = Secondary_Realm;


    /* Phase 2 */
    /* Loop through AI players */
    for(itr_players = 1; itr_players < _num_players; itr_players++)
    {
        Primary_Realm = 0;
        spellranks = _players[itr_players].spellranks[0];
        
        for(itr = 1; itr < NUM_MAGIC_TYPES; itr++)
        {
            if(_players[itr_players].spellranks[itr] > spellranks)
            {
                Primary_Realm = itr;
                spellranks = _players[itr_players].spellranks[itr];
            }
        }

        switch(Primary_Realm)
        {
            /* CLAUDE */  /* spells_list[] is indexed by (spell_idx - 1): asm spells_list+8 / +30h / +53h / +80h / +0A5h are Sprites, Nagas, Hell Hounds, Guardian Spirit, Ghouls (the same bytes as before; the old names were one spell low) */
            case sbr_Nature:
            {
                // _players[itr_players].spells_list[spl_Water_Walking] = sls_Known;
                _players[itr_players].spells_list[(spl_Sprites - 1)] = sls_Known;
            } break;
            case sbr_Sorcery:
            {
                // _players[itr_players].spells_list[spl_Counter_Magic] = sls_Known;
                _players[itr_players].spells_list[(spl_Nagas - 1)] = sls_Known;
            } break;
            case sbr_Chaos:
            {
                // _players[itr_players].spells_list[spl_Fire_Bolt] = sls_Known;
                _players[itr_players].spells_list[(spl_Hell_Hounds - 1)] = sls_Known;
            } break;
            case sbr_Life:
            {
                // _players[itr_players].spells_list[spl_True_Light] = sls_Known;
                _players[itr_players].spells_list[(spl_Guardian_Spirit - 1)] = sls_Known;
            } break;
            case sbr_Death:
            {
                // _players[itr_players].spells_list[spl_Black_Sleep] = sls_Known;
                _players[itr_players].spells_list[(spl_Ghouls - 1)] = sls_Known;
            } break;
        }

        if(_difficulty >= god_Hard)
        {
/* CLAUDE  original reconstruction: indexed spells_list[] by spell_idx, one byte high (asm spells_list+13h / +0Fh / +3Bh / +63h / +87h / +0B3h are (spell_idx - 1)); replaced below
            switch(Primary_Realm)
            {
                case sbr_Nature:
                {
                    if(_players[itr_players].spells_list[spl_Basilisk] == sls_Unknown)
                    {
                        _players[itr_players].spells_list[spl_Basilisk] = sls_Knowable;
                    }
                } break;
                case sbr_Sorcery:
                {
                    if(_players[itr_players].spells_list[spl_Basilisk] == sls_Unknown)
                    {
                        _players[itr_players].spells_list[spl_Phantom_Beast] = sls_Knowable;
                    }
                } break;
                case sbr_Chaos:
                {
                    if(_players[itr_players].spells_list[spl_Basilisk] == sls_Unknown)
                    {
                        _players[itr_players].spells_list[spl_Chimeras] = sls_Knowable;
                    }
                } break;
                case sbr_Life:
                {
                    if(_players[itr_players].spells_list[spl_Path_Finding] == sls_Unknown)
                    {
                        _players[itr_players].spells_list[spl_Unicorns] = sls_Knowable;
                    }
                } break;
                case sbr_Death:
                {
                    if(_players[itr_players].spells_list[spl_Basilisk] == sls_Unknown)
                    {
                        _players[itr_players].spells_list[spl_Shadow_Demons] = sls_Knowable;
                    }
                } break;
            }
*/
            /* OGBUG  only Nature tests its own summon: Sorcery, Chaos and Death test Basilisk's byte and Life tests Path Finding's, so Phantom Beast / Chimeras / Shadow Demons / Unicorns is set to sls_Knowable whatever it held: a Known one goes back to Knowable */
            switch(Primary_Realm)
            {
                case sbr_Nature:
                {
                    if(_players[itr_players].spells_list[(spl_Basilisk - 1)] == sls_Unknown)
                    {
                        _players[itr_players].spells_list[(spl_Basilisk - 1)] = sls_Knowable;
                    }
                } break;
                case sbr_Sorcery:
                {
                    if(_players[itr_players].spells_list[(spl_Basilisk - 1)] == sls_Unknown)
                    {
                        _players[itr_players].spells_list[(spl_Phantom_Beast - 1)] = sls_Knowable;
                    }
                } break;
                case sbr_Chaos:
                {
                    if(_players[itr_players].spells_list[(spl_Basilisk - 1)] == sls_Unknown)
                    {
                        _players[itr_players].spells_list[(spl_Chimeras - 1)] = sls_Knowable;
                    }
                } break;
                case sbr_Life:
                {
                    if(_players[itr_players].spells_list[(spl_Path_Finding - 1)] == sls_Unknown)
                    {
                        _players[itr_players].spells_list[(spl_Unicorns - 1)] = sls_Knowable;
                    }
                } break;
                case sbr_Death:
                {
                    if(_players[itr_players].spells_list[(spl_Basilisk - 1)] == sls_Unknown)
                    {
                        _players[itr_players].spells_list[(spl_Shadow_Demons - 1)] = sls_Knowable;
                    }
                } break;
            }
        }

        /* OGBUG  the secondary scan starts from Nature (0) with Nature's book count and takes only a realm with MORE books that is not the primary: with a Nature primary nothing can beat it, so Sec_Realm is always Nature too; a tie with Nature for second place also goes to Nature */
        Secondary_Realm = 0;
        spellranks = _players[itr_players].spellranks[0];
        for(itr = 1; itr < NUM_MAGIC_TYPES; itr++)
        {
            if(_players[itr_players].spellranks[itr] > spellranks)
            {
                if(itr != Primary_Realm)
                {
                    Secondary_Realm = itr;
                    spellranks = _players[itr_players].spellranks[itr];
                }
            }
        }
    
        if(_players[itr_players].spellranks[Secondary_Realm] == 0) { Secondary_Realm = Primary_Realm; }
    
        _players[itr_players].Prim_Realm = Primary_Realm;
    
        _players[itr_players].Sec_Realm = Secondary_Realm;
    
        for(itr = 0; itr < 6; itr++)
        {
            AI_PRS_Weights[itr] = TBL_AI_Realm_PRS[Primary_Realm][itr];
        }

        for(itr = 0; itr < 5; itr++)
        {
            AI_OBJ_Weights[itr] = TBL_AI_Realm_OBJ[Primary_Realm][itr];
        }

        if(_players[itr_players].warlord == 1)
        {
            AI_PRS_Weights[AI_PRS_RUTHLESS] += 2;
            AI_PRS_Weights[AI_PRS_AGGRESSIVE] += 3;
            AI_OBJ_Weights[AI_OBJ_MILITARIST] += 2;
            AI_OBJ_Weights[AI_OBJ_EXPANSIONIST] += 3;
        }

        if(_players[itr_players].chaos_mastery == 1)
        {
            AI_PRS_Weights[AI_PRS_CHAOTIC] += 3;
            AI_OBJ_Weights[AI_OBJ_THEURGIST] += 1;
        }

        if(_players[itr_players].nature_mastery == 1)
        {
            AI_PRS_Weights[AI_PRS_LAWFUL] += 3;
            AI_OBJ_Weights[AI_OBJ_THEURGIST] += 1;
        }

        if(_players[itr_players].infernal_power == 1) { AI_PRS_Weights[AI_PRS_MANIACAL] += 4; }

        if(_players[itr_players].divine_power == 1) { AI_PRS_Weights[AI_PRS_PEACEFUL] += 4; }

        if(_players[itr_players].channeler == 1) { AI_PRS_Weights[AI_PRS_AGGRESSIVE] += 2; }

/*
    BEGIN:  OBJ
*/
        if(_players[itr_players].alchemy == 1) { AI_OBJ_Weights[AI_OBJ_PERFECTIONIST] += 2; }

        if(_players[itr_players].archmage == 1) { AI_OBJ_Weights[AI_OBJ_THEURGIST] += 4; }

        if(_players[itr_players].myrran == 1) { AI_OBJ_Weights[AI_OBJ_EXPANSIONIST] += 4; }

        if(_players[itr_players].conjurer == 1) { AI_OBJ_Weights[AI_OBJ_MILITARIST] += 3; }
/*
    END:  OBJ
*/

        if(Primary_Realm == sbr_Life) { AI_PRS_Weights[AI_PRS_MANIACAL] = 0; }

        if(Primary_Realm == sbr_Death) { AI_PRS_Weights[AI_PRS_PEACEFUL] = 0; }

        Max_Value = 0;
        for(itr = 0; itr < 6; itr++)
        {
            Max_Value += AI_PRS_Weights[itr];
        }
        Random_Result = Random(Max_Value);
        Picked_Personality = 0;
        Random_Result -= AI_PRS_Weights[AI_PRS_MANIACAL];
        while((Random_Result > 0) && (Picked_Personality < 5))
        {
            Picked_Personality++;
            Random_Result -= AI_PRS_Weights[Picked_Personality];
        }

        Max_Value = 0;
        for(itr = 0; itr < 5; itr++)
        {
            Max_Value += AI_OBJ_Weights[itr];
        }
        Random_Result = Random(Max_Value);
        Picked_Objective = 0;
        Random_Result -= AI_OBJ_Weights[AI_OBJ_PRAGMATIST];
        while((Random_Result > 0) && (Picked_Objective < 4))
        {
            Picked_Objective++;
            Random_Result -= AI_OBJ_Weights[Picked_Objective];
        }

        _players[itr_players].Personality = Picked_Personality;

        _players[itr_players].Objective = Picked_Objective;

    }

    TRACE_EXIT();

}


// MGC o056p07
/*
MoO2  Module: DIPLOMAC  Init_Diplomatic_Relations_()
*/
/**
 * @brief Resets per-player AI strategy timers and relationship sentinel state.
 *
 * @details
 * Iterates across all active players in `_num_players` and clears the
 * reevaluation countdowns used by AI hostility, magic-strategy, and
 * magic-power logic. It also initializes every entry in each player's
 * `peace_duration[]` array to `ST_UNDEFINED`, then resets the four
 * undocumented `IDK_AI_Strategy_*` fields to the same sentinel value.
 *
 * Despite the function name, the reset is applied to every active player slot
 * rather than only computer-controlled wizards.
 *
 * @return void
 *
 * @note This routine mutates the global `_players[]` table in place.
 * @note `ST_UNDEFINED` is used here as an initialization sentinel, not as a
 *       countdown value.
 */
void Init_AI_Strategy(void)
{
    int16_t player_idx = 0;
    int16_t other_player_idx = 0;

    TRACE_ENTER();

    for(player_idx = 0; player_idx < _num_players; player_idx++)
    {
        _players[player_idx].reevaluate_hostility_countdown = 0;
        _players[player_idx].reevaluate_magic_strategy_countdown = 0;
        _players[player_idx].reevaluate_magic_power_countdown = 0;
        for(other_player_idx = 0; other_player_idx < _num_players; other_player_idx++)
        {
            _players[player_idx].peace_duration[other_player_idx] = ST_UNDEFINED;
        }
        _players[player_idx].niu_cp_target_1 = ST_UNDEFINED;
        _players[player_idx].niu_cp_target_2 = ST_UNDEFINED;
        _players[player_idx].cp_target_3 = ST_UNDEFINED;
        _players[player_idx].niu_cp_target_4 = ST_UNDEFINED;
    }

    TRACE_EXIT();
}


// MGC o056p08
/**
 * @brief Initializes baseline runtime state for every active player.
 *
 * @details
 * Walks the active player range `[0, _num_players)` and derives each
 * wizard's opening fame, nominal casting skill, and invested casting skill
 * from stored spellbook counts and retorts. It then clears or seeds the core
 * strategic resource fields used at game start, including mana, research,
 * casting progress, power-distribution ratios, tax rate, overland enchantment
 * flags, vault contents, and hero slot assignments.
 *
 * The routine computes a target `spell_skill` from the player's five realm
 * book counts, adds the Archmage bonus when present, doubles the result, and
 * increments `spell_casting_skill` until `Player_Nominal_Skill()` reaches that
 * derived target.
 *
 * @return void
 *
 * @note Mutates the global `_players[]` table in place.
 * @note Every player starts with `spl_Spell_Of_Mastery` marked with state `3`
 *       and all hero slots initialized to `ST_UNDEFINED`.
 *
 * @see Player_Nominal_Skill
 */
void Init_Players(void)
{
    int16_t itr_heroes = 0;
    int16_t itr_players = 0;
    int16_t spell_skill = 0;

    TRACE_ENTER();

    for(itr_players = 0; itr_players < _num_players; itr_players++)
    {
        if(_players[itr_players].famous == ST_TRUE) { _players[itr_players].fame = 10; }
        else { _players[itr_players].fame = 0; }
        spell_skill = (_players[itr_players].spellranks[0] + _players[itr_players].spellranks[1] + _players[itr_players].spellranks[2] + _players[itr_players].spellranks[3] + _players[itr_players].spellranks[4]);
        if(_players[itr_players].archmage != ST_FALSE) { spell_skill += 5; }
        /* Base skill is doubled for starting calculation */
        spell_skill += spell_skill;
        _players[itr_players].Nominal_Skill = 0;
        _players[itr_players].spell_casting_skill = 0;
        // The grow-until-reached loop lands spell_casting_skill at the smallest value where Player_Base_Casting_Skill returns spell_skill.
        // The inverse formula is N*(N-1)+1.
        while(_players[itr_players].Nominal_Skill < spell_skill)
        {
            _players[itr_players].spell_casting_skill += 1;
            _players[itr_players].Nominal_Skill = Player_Base_Casting_Skill(itr_players);
        }
        _players[itr_players].researching_spell_idx = spl_NONE;
        _players[itr_players].mana_reserve = 0;
        _players[itr_players].research_cost_remaining = 0;
        _players[itr_players].skill_ratio = 33;
        _players[itr_players].mana_ratio = 33;
        _players[itr_players].research_ratio = 34;
        _players[itr_players].spells_list[(spl_Spell_Of_Mastery - 1)] = sls_Researchable;  /* spells_list is indexed by spell - 1: 212 is Spell of Mastery */
        _players[itr_players].casting_spell_idx = spl_NONE;
        _players[itr_players].casting_cost_remaining = 0;
        _players[itr_players].Globals[ETERNAL_NIGHT] = 0;
        _players[itr_players].Globals[EVIL_OMENS] = 0;
        _players[itr_players].Globals[ZOMBIE_MASTERY] = 0;
        _players[itr_players].Globals[AURA_OF_MAJESTY] = 0;
        _players[itr_players].Globals[WIND_MASTERY] = 0;
        _players[itr_players].Globals[SUPPRESS_MAGIC] = 0;
        _players[itr_players].Globals[TIME_STOP] = 0;
        _players[itr_players].Globals[NATURES_AWARENESS] = 0;
        _players[itr_players].Globals[NATURES_WRATH] = 0;
        _players[itr_players].Globals[HERB_MASTERY] = 0;
        _players[itr_players].Globals[CHAOS_SURGE] = 0;
        _players[itr_players].Globals[DOOM_MASTERY] = 0;
        _players[itr_players].Globals[GREAT_WASTING] = 0;
        _players[itr_players].Globals[METEOR_STORMS] = 0;
        _players[itr_players].Globals[ARMAGEDDON] = 0;
        _players[itr_players].Globals[TRANQUILITY] = 0;
        _players[itr_players].Globals[LIFE_FORCE] = 0;
        _players[itr_players].Globals[CRUSADE] = 0;
        _players[itr_players].Globals[JUST_CAUSE] = 0;
        _players[itr_players].Globals[HOLY_ARMS] = 0;
        _players[itr_players].volcanoes = 0;
        _players[itr_players].Globals[DETECT_MAGIC] = 0;
        _players[itr_players].tax_rate = 2;
        _players[itr_players].Vault_Items[0] = ST_UNDEFINED;
        _players[itr_players].Vault_Items[1] = ST_UNDEFINED;
        _players[itr_players].Vault_Items[2] = ST_UNDEFINED;
        _players[itr_players].Vault_Items[3] = ST_UNDEFINED;
        for(itr_heroes = 0; itr_heroes < NUM_HERO_SLOTS; itr_heroes++)
        {
            _players[itr_players].Heroes[itr_heroes].unit_idx = ST_UNDEFINED;
        }
    }

    TRACE_EXIT();
}


// MGC o056p09
void Init_Computer_Player_Profiles(void)
{
    int16_t Realm_Retort_Available = 0;
    int16_t Realm_Index = 0;
    int16_t Bookshelf[5] = { 0, 0, 0, 0, 0 };
    int16_t myrran_count = 0;
    int16_t Picks_Left = 0;
    int16_t banners[5] = { 0, 0, 0, 0, 0 };
    int8_t * wsa_ptr = 0;  // Pointer to 'Wizard Special Abilities'
    int16_t Book_Count = 0;
    int16_t random_banner = 0;
    int16_t Trait_Value = 0;  // NOTE: used to index wsa_ptr[]
    int16_t Picks_Used = 0;
    int16_t Trait_Type = 0;
    int16_t Erasure_Dice = 0;
    int16_t Random_Result = 0;
    int16_t Portrait_Taken = 0;
    int16_t itr3 = 0;
    int16_t itr1 = 0;
    int16_t itr2 = 0;

    TRACE_ENTER();

    /* Phase 1: Initialize local banner tracking */
    for(itr1 = 0; itr1 < NUM_BANNER_SELECTIONS; itr1++)
    {
        banners[itr1] = ST_FALSE;
    }
    banners[_players[HUMAN_PLAYER_IDX].banner_id] = ST_TRUE;


BeginTopLevelPlayerLoop:


    /* Phase 2 */
    for(itr2 = 1; itr2 < _num_players; itr2++)
    {
        do {
            Portrait_Taken = ST_FALSE;
            Random_Result = Random(14) - 1; /* {0,...,13} */
            for(itr3 = 0; itr3 < itr2; itr3++)
            {
                if(_players[itr3].wizard_id == Random_Result) { Portrait_Taken = ST_TRUE; }
            }
        } while(Portrait_Taken != ST_FALSE);
        _players[itr2].wizard_id = (uint8_t)Random_Result;
    }
    for(itr2 = 1; itr2 < _num_players; itr2++)
    {
        stu_strcpy(_players[itr2].name, _wizard_presets_table[_players[itr2].wizard_id].name);
    }


    /* Phase 3 */
    for(itr2 = 1; itr2 < _num_players; itr2++)
    {
        _players[itr2].spellranks[sbr_Life] = _wizard_presets_table[_players[itr2].wizard_id].life;
        _players[itr2].spellranks[sbr_Death] = _wizard_presets_table[_players[itr2].wizard_id].death;
        _players[itr2].spellranks[sbr_Chaos] = _wizard_presets_table[_players[itr2].wizard_id].chaos;
        _players[itr2].spellranks[sbr_Nature] = _wizard_presets_table[_players[itr2].wizard_id].nature;
        _players[itr2].spellranks[sbr_Sorcery] = _wizard_presets_table[_players[itr2].wizard_id].sorcery;
        if(
            (Random(5) == 1)  // 1:5, 20%
            &&
            (_difficulty > god_Normal)
        )
        {
            Consolidate_Spell_Book_Realms(itr2);
        }
        wsa_ptr = &_players[itr2].alchemy;
        for(itr1 = 0; itr1 < NUM_WIZARD_SPECIAL_ABILITIES; itr1++)
        {
            wsa_ptr[itr1] = 0;
        }
        if(_wizard_presets_table[_players[itr2].wizard_id].special != ST_UNDEFINED)
        {
            wsa_ptr[_wizard_presets_table[_players[itr2].wizard_id].special] = ST_TRUE;
        }
    }


    /* Phase 4 */
    for(itr2 = 1; itr2 < _num_players; itr2++)
    {
        /* Calculate "Erasure Dice" to randomize/reduce AI starting power */
        switch(_difficulty)
        {
            case 0: { Erasure_Dice = 0; } break;
            case 1: { Erasure_Dice = 0; } break;
            case 2: { Erasure_Dice = Random(3); } break;
            case 3: { Erasure_Dice = (Random(3) + Random(3)); } break;
            case 4: { Erasure_Dice = (Random(5) + Random(5)); } break;
            case 5: { Erasure_Dice = (Random(8) + Random(8)); } break;
        }
        wsa_ptr = &_players[itr2].alchemy;
        for(itr1 = 0; itr1 < Erasure_Dice; itr1++)
        {
            Trait_Type = Random(6);
            switch(Trait_Type)  // - 1; <= 5;
            {
                case 1: { if(_players[itr2].spellranks[sbr_Life]    > 1) { _players[itr2].spellranks[sbr_Life]    -= 1; } } break;
                case 2: { if(_players[itr2].spellranks[sbr_Death]   > 1) { _players[itr2].spellranks[sbr_Death]   -= 1; } } break;
                case 3: { if(_players[itr2].spellranks[sbr_Chaos]   > 1) { _players[itr2].spellranks[sbr_Chaos]   -= 1; } } break;
                case 4: { if(_players[itr2].spellranks[sbr_Nature]  > 1) { _players[itr2].spellranks[sbr_Nature]  -= 1; } } break;
                case 5: { if(_players[itr2].spellranks[sbr_Sorcery] > 1) { _players[itr2].spellranks[sbr_Sorcery] -= 1; } } break;
                case 6: {
                    wsa_ptr = &_players[itr2].alchemy;
                    for(itr3 = 0; itr3 < NUM_WIZARD_SPECIAL_ABILITIES; itr3++)
                    {
                        /* OGBUG  the 'clear the retorts' roll counts 18 slots in itr3 but stores at wsa_ptr[itr1], itr1 being the reduction counter: it clears only retort number itr1, so AI wizards practically never lose their preset's retort */
                        wsa_ptr[itr1] = ST_FALSE;
                    }
                } break;
            }
        }
    }


    /* Phase 5 */
    for(itr2 = 1; itr2 < _num_players; itr2++)
    {
        wsa_ptr = &_players[itr2].alchemy;
        Picks_Used = (
            _players[itr2].spellranks[sbr_Life]
            +
            _players[itr2].spellranks[sbr_Death]
            +
            _players[itr2].spellranks[sbr_Nature]
            +
            _players[itr2].spellranks[sbr_Chaos]
            +
            _players[itr2].spellranks[sbr_Sorcery]
        );
        Book_Count = Picks_Used;
        for(itr1 = 0; itr1 < NUM_WIZARD_SPECIAL_ABILITIES; itr1++)
        {
            if(wsa_ptr[itr1] == 0) { continue; }
            if(itr1 == wsa_Myrran)
            {
                Picks_Used += 3;
            }
            else if(
                (itr1 == wsa_Warlord)
                ||
                (itr1 == wsa_Infernal_Power)
                ||
                (itr1 == wsa_Divine_Power)
                ||
                (itr1 == wsa_Famous)
                ||
                (itr1 == wsa_Channeller)
            )
            {
                Picks_Used += 2;
            }
            else
            {
                Picks_Used += 1;
            }
        }
        Picks_Left = 11;
        if(_difficulty == god_Hard) { Picks_Left = 13; }
        if(_difficulty == god_Impossible) { Picks_Left = 15; }
        while(Picks_Used < Picks_Left)
        {
            Trait_Type = Random(8);
            Trait_Value = (1 + Random(4));  // NOTE: used to index wsa_ptr[]
            /* clamps: Trait_Value vs (Picks_Left-Picks_Used) and vs (12-Book_Count) */
            /* if Trait_Value <= 0 -> Trait_Type = 6 ; if Trait_Type == 6 -> Trait_Value = 1 */
            if((Trait_Value + Picks_Used) > Picks_Left) { Trait_Value = (Picks_Left - Picks_Used); }
            if((Trait_Value + Book_Count) > 12) { Trait_Value = (12 - Book_Count); }
            if(Trait_Value <= 0) { Trait_Type = 6; }
            if(Trait_Type == 6) { Trait_Value = 1; }
            switch(Trait_Type)
            {
                case 1:  // add books to Life
                {
                    if((_players[itr2].spellranks[sbr_Life] < 11) && (_players[itr2].spellranks[sbr_Death] == 0))
                    {
                        _players[itr2].spellranks[sbr_Life] += Trait_Value;
                    }
                    if(_players[itr2].spellranks[sbr_Life] > 11) { _players[itr2].spellranks[sbr_Life] = 11; }
                } break;

                case 2:  // add books to Death
                {
                    if((_players[itr2].spellranks[sbr_Death] < 11) && (_players[itr2].spellranks[sbr_Life] == 0))
                    {
                        _players[itr2].spellranks[sbr_Death] += Trait_Value;
                    }
                    if(_players[itr2].spellranks[sbr_Death] > 11) { _players[itr2].spellranks[sbr_Death] = 11; }
                } break;

                case 3:  // add books to Nature
                {
                    if((_players[itr2].spellranks[sbr_Nature] < 11)) { _players[itr2].spellranks[sbr_Nature] += Trait_Value; }
                    if(_players[itr2].spellranks[sbr_Nature] > 11) { _players[itr2].spellranks[sbr_Nature] = 11; }
                } break;

                case 4:  // add books to Sorcery
                {
                    if((_players[itr2].spellranks[sbr_Sorcery] < 11)) { _players[itr2].spellranks[sbr_Sorcery] += Trait_Value; }
                    if(_players[itr2].spellranks[sbr_Sorcery] > 11) { _players[itr2].spellranks[sbr_Sorcery] = 11; }
                } break;

                case 5:  // add books to Chaos
                {
                    if((_players[itr2].spellranks[sbr_Chaos] < 11)) { _players[itr2].spellranks[sbr_Chaos] += Trait_Value; }
                    if(_players[itr2].spellranks[sbr_Chaos] > 11) { _players[itr2].spellranks[sbr_Chaos] = 11; }
                } break;

                case 6:
                case 7:
                case 8:
                {
                    Trait_Value = (Random(NUM_WIZARD_SPECIAL_ABILITIES) - 1);
                    if( (Trait_Value >= wsa_Chaos_Mastery) && (Trait_Value <= wsa_Divine_Power))
                    {
                        for(Realm_Index = 0; Realm_Index <= 4; Realm_Index++)
                        {
                            Bookshelf[Realm_Index] = _players[itr2].spellranks[Realm_Index];
                        }
                        if(_players[itr2].chaos_mastery > 0) { Bookshelf[sbr_Chaos] = 0; }
                        if(_players[itr2].nature_mastery > 0) { Bookshelf[sbr_Nature] = 0; }
                        if(_players[itr2].sorcery_mastery > 0) { Bookshelf[sbr_Sorcery] = 0; }
                        /* Semantically reads as "drop this realm from the weighted retort pool if the wizard already has the ability, or if picks are too tight to afford it" */
                        if((_players[itr2].divine_power > 0) || ((Picks_Left - 2) < Picks_Used)) { Bookshelf[sbr_Life] = 0; }
                        if((_players[itr2].infernal_power > 0) || ((Picks_Left - 2) < Picks_Used)) { Bookshelf[sbr_Death] = 0; }
                        Realm_Retort_Available = 0;
                        for(Realm_Index = 0; Realm_Index <= 4; Realm_Index++)
                        {
                            Realm_Retort_Available += Bookshelf[Realm_Index];
                        }
                        if(Realm_Retort_Available != 0)
                        {
                            Trait_Value = (2 + Get_Weighted_Choice(&Bookshelf[0], 5));
                            switch(Trait_Value)
                            {
                                case 2: { Trait_Value = wsa_Nature_Mastery;  } break;
                                case 3: { Trait_Value = wsa_Sorcery_Mastery; } break;
                                case 4: { Trait_Value = wsa_Chaos_Mastery;   } break;
                                case 5: { Trait_Value = wsa_Divine_Power;    } break;
                                case 6: { Trait_Value = wsa_Infernal_Power;  } break;
                            }
                            wsa_ptr[Trait_Value] = ST_TRUE;
                        }
                    }
                    else
                    {
                        if((Trait_Value == wsa_Warlord) || (Trait_Value == wsa_Channeller) || (Trait_Value == wsa_Famous))
                        {
                            if((Picks_Left - 1) > Picks_Used) { wsa_ptr[Trait_Value] = ST_TRUE; }
                        }
                        else if(Trait_Value == wsa_Myrran)
                        {
                            if((Picks_Left - 2) > Picks_Used) { wsa_ptr[Trait_Value] = ST_TRUE; }
                        }
                        else
                        {
                            wsa_ptr[Trait_Value] = ST_TRUE;
                        }
                    }
                } break;  /* END  case {6,7,8}: */

            }  /* END:  switch(Trait_Type) */

            /* after ... switch(Trait_Type) ... ```dasm @@AfterSwitchTrait_Type:  ; default ``` */

            Picks_Used = (
                _players[itr2].spellranks[sbr_Life]
                +
                _players[itr2].spellranks[sbr_Death]
                +
                _players[itr2].spellranks[sbr_Nature]
                +
                _players[itr2].spellranks[sbr_Chaos]
                +
                _players[itr2].spellranks[sbr_Sorcery]
            );
            Book_Count = Picks_Used;
            for(itr1 = 0; itr1 < NUM_WIZARD_SPECIAL_ABILITIES; itr1++)
            {
                if(wsa_ptr[itr1] == ST_FALSE) { continue; }
                if(itr1 == wsa_Myrran)
                {
                    Picks_Used += 3;
                }
                else if(
                        (itr1 == wsa_Warlord)
                        ||
                        (itr1 == wsa_Infernal_Power)
                        ||
                        (itr1 == wsa_Divine_Power)
                        ||
                        (itr1 == wsa_Famous)
                        ||
                        (itr1 == wsa_Channeller)
                )
                {
                    Picks_Used += 2;
                }
                else
                {
                    Picks_Used += 1;
                }
            }

        }

    }


    /* Phase 6: Myrran count sanity check */
    myrran_count = 0;
    for(itr1 = 1; itr1 < _num_players; itr1++)
    {
        if(_players[itr1].myrran != ST_FALSE) { myrran_count++; }
    }
    /* Requirement: At least 1 (but no more than 2) Myrrans on high difficulty / player counts */
    if((myrran_count < 1 || myrran_count > 2) && (_difficulty > god_Normal && _num_players > 3)) { goto BeginTopLevelPlayerLoop; }
    /* dead-code for changing Sss'ra */
    /* Patch for specific preset table index if logic fails? */
    /* 9Ah 154d / sizeof(s_WIZARD_PRESET) = 7 */
    /* {"Sss'ra",  4,  0,  0, 0,  4, wsa_Myrran}, */
    /* _wizard_presets_table[7].special = ST_UNDEFINED; */
    /* _wizard_presets_table[7].chaos = 7; */


/*
END:  ¿ jmp     @@BeginTopLevelPlayerLoop ?
*/


    /* Phase ? */
    for(itr2 = 1; itr2 < _num_players; itr2++)
    {
        if((_players[itr2].spellranks[sbr_Nature] > 3) && (banners[bc_Green] == ST_FALSE))
        {
            _players[itr2].banner_id = bc_Green;
            banners[bc_Green] = ST_TRUE;
        }
        else if((_players[itr2].spellranks[sbr_Chaos] > 3) && (banners[bc_Red] == ST_FALSE))
        {
            _players[itr2].banner_id = bc_Red;
            banners[bc_Red] = ST_TRUE;
        }
        else if((_players[itr2].spellranks[sbr_Sorcery] > 3) && (banners[bc_Blue] == ST_FALSE))
        {
            _players[itr2].banner_id = bc_Blue;
            banners[bc_Blue] = ST_TRUE;
        }
        else if((_players[itr2].spellranks[sbr_Death] > 3) && (banners[bc_Purple] == ST_FALSE))
        {
            _players[itr2].banner_id = bc_Purple;
            banners[bc_Purple] = ST_TRUE;
        }
        else
        {
            /* Pick random available banner */
            do {
                random_banner = (Random(5) - 1);
            } while(banners[random_banner] == ST_TRUE);
            banners[random_banner] = ST_TRUE;
            _players[itr2].banner_id = (uint8_t)random_banner;
        }
    }

    // @@Done

    TRACE_EXIT();

}


// MGC o056p10
/**
 * @brief Builds the starting spell library of every player.
 *
 * @details
 * Clears each player's spells_list[], then fills it realm by realm:
 * - Arcane: Magic Spirit .. Summon Champion become knowable and Spell of Return known; Spell of Mastery is left
 *   Unknown here (Init_Players() makes it researchable).
 * - a realm with 1 to 10 books: the (books - 1) starting spells picked on the new-game screens become known, the commons
 *   are filled with random knowable ones up to a count set by the book count, and a book-count number of random
 *   uncommons, rares and very rares become knowable (all of a rarity once the book count is high enough).
 * - a realm with 11 books: every spell is knowable, the ten commons and the three starting picks (spells[10..12]) known.
 *
 * Every player then knows Magic Spirit, and an Artificer also knows Enchant Item and Create Artifact.
 *
 * @note Expects `_num_players`, `_players[]`, and `_player_start_spells[]` to have been set up by the new-game screens.
 * @note The random picks use Random(), so the library depends on the random seed.
 */
void Init_Spell_Libraries(void)
{
    int16_t rarity_picks[10] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t common_count = 0;
    int16_t itr_commons = 0;
    int16_t rarity_idx = 0;
    int16_t pick_limit = 0;
    int16_t itr_spells = 0;
    int16_t itr_realms = 0;
    int16_t itr_players = 0;
    int16_t itr = 0;

    TRACE_ENTER();

    for(itr_players = 0; itr_players < _num_players; itr_players++)
    {

        for(itr_realms = 0; itr_realms < NUM_MAGIC_REALMS; itr_realms++)
        {
            for(itr_spells = 0; itr_spells < NUM_SPELLS_PER_MAGIC_REALM; itr_spells++)
            {
                _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) + itr_spells)] = 0;
            }
        }

        for(itr_realms = 0; itr_realms < NUM_MAGIC_REALMS; itr_realms++)
        {

            if(itr_realms == sbr_Arcane)
            {
                _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) +  0)] = sls_Knowable;  // spl_Magic_Spirit
                _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) +  1)] = sls_Knowable;
                _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) +  2)] = sls_Knowable;
                _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) +  3)] = sls_Knowable;
                _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) +  4)] = sls_Knowable;
                _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) +  5)] = sls_Knowable;
                _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) +  6)] = sls_Knowable;
                _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) +  7)] = sls_Knowable;
                _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) +  8)] = sls_Knowable;
                _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) +  9)] = sls_Knowable;
                _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) + 10)] = sls_Knowable;
                _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) + 11)] = sls_Knowable;  // spl_Summon_Champion
                // +12, Spell of Mastery, is skipped: Init_Players() makes it researchable
                _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) + 13)] = sls_Known;  // spl_Spell_Of_Return
                continue;
            }

            if(_players[itr_players].spellranks[itr_realms] == 0) { continue; }

            if(_players[itr_players].spellranks[itr_realms] == 11)
            {
                for(itr = 0; itr < NUM_SPELLS_PER_MAGIC_REALM; itr++)
                {
                    _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) + itr)] = sls_Knowable;
                }

                switch(itr_realms)
                {
                    case sbr_Nature:
                    {
                        for(itr_commons = 0; itr_commons < NUM_SPELLS_PER_MAGIC_RARITY; itr_commons++)
                        {
                            _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) + itr_commons)] = sls_Known;
                        }
                        _players[itr_players].spells_list[itr_realms * NUM_SPELLS_PER_MAGIC_REALM + ((_player_start_spells[itr_players].realms[sbr_Nature].spells[10] - 1) % NUM_SPELLS_PER_MAGIC_REALM)] = sls_Known;
                        _players[itr_players].spells_list[itr_realms * NUM_SPELLS_PER_MAGIC_REALM + ((_player_start_spells[itr_players].realms[sbr_Nature].spells[11] - 1) % NUM_SPELLS_PER_MAGIC_REALM)] = sls_Known;
                        _players[itr_players].spells_list[itr_realms * NUM_SPELLS_PER_MAGIC_REALM + ((_player_start_spells[itr_players].realms[sbr_Nature].spells[12] - 1) % NUM_SPELLS_PER_MAGIC_REALM)] = sls_Known;
                    } break;
                    case sbr_Death:
                    {
                        for(itr_commons = 0; itr_commons < NUM_SPELLS_PER_MAGIC_RARITY; itr_commons++)
                        {
                            _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) + itr_commons)] = sls_Known;
                        }
                        _players[itr_players].spells_list[itr_realms * NUM_SPELLS_PER_MAGIC_REALM + ((_player_start_spells[itr_players].realms[sbr_Death].spells[10] - 1) % NUM_SPELLS_PER_MAGIC_REALM)] = sls_Known;
                        _players[itr_players].spells_list[itr_realms * NUM_SPELLS_PER_MAGIC_REALM + ((_player_start_spells[itr_players].realms[sbr_Death].spells[11] - 1) % NUM_SPELLS_PER_MAGIC_REALM)] = sls_Known;
                        _players[itr_players].spells_list[itr_realms * NUM_SPELLS_PER_MAGIC_REALM + ((_player_start_spells[itr_players].realms[sbr_Death].spells[12] - 1) % NUM_SPELLS_PER_MAGIC_REALM)] = sls_Known;
                    } break;
                    case sbr_Chaos:
                    {
                        for(itr_commons = 0; itr_commons < NUM_SPELLS_PER_MAGIC_RARITY; itr_commons++)
                        {
                            _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) + itr_commons)] = sls_Known;
                        }
                        _players[itr_players].spells_list[itr_realms * NUM_SPELLS_PER_MAGIC_REALM + ((_player_start_spells[itr_players].realms[sbr_Chaos].spells[10] - 1) % NUM_SPELLS_PER_MAGIC_REALM)] = sls_Known;
                        _players[itr_players].spells_list[itr_realms * NUM_SPELLS_PER_MAGIC_REALM + ((_player_start_spells[itr_players].realms[sbr_Chaos].spells[11] - 1) % NUM_SPELLS_PER_MAGIC_REALM)] = sls_Known;
                        _players[itr_players].spells_list[itr_realms * NUM_SPELLS_PER_MAGIC_REALM + ((_player_start_spells[itr_players].realms[sbr_Chaos].spells[12] - 1) % NUM_SPELLS_PER_MAGIC_REALM)] = sls_Known;
                    } break;
                    case sbr_Life:
                    {
                        for(itr_commons = 0; itr_commons < NUM_SPELLS_PER_MAGIC_RARITY; itr_commons++)
                        {
                            _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) + itr_commons)] = sls_Known;
                        }
                        _players[itr_players].spells_list[itr_realms * NUM_SPELLS_PER_MAGIC_REALM + ((_player_start_spells[itr_players].realms[sbr_Life].spells[10] - 1) % NUM_SPELLS_PER_MAGIC_REALM)] = sls_Known;
                        _players[itr_players].spells_list[itr_realms * NUM_SPELLS_PER_MAGIC_REALM + ((_player_start_spells[itr_players].realms[sbr_Life].spells[11] - 1) % NUM_SPELLS_PER_MAGIC_REALM)] = sls_Known;
                        _players[itr_players].spells_list[itr_realms * NUM_SPELLS_PER_MAGIC_REALM + ((_player_start_spells[itr_players].realms[sbr_Life].spells[12] - 1) % NUM_SPELLS_PER_MAGIC_REALM)] = sls_Known;
                    } break;
                    case sbr_Sorcery:
                    {
                        for(itr_commons = 0; itr_commons < NUM_SPELLS_PER_MAGIC_RARITY; itr_commons++)
                        {
                            _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) + itr_commons)] = sls_Known;
                        }
                        _players[itr_players].spells_list[itr_realms * NUM_SPELLS_PER_MAGIC_REALM + ((_player_start_spells[itr_players].realms[sbr_Sorcery].spells[10] - 1) % NUM_SPELLS_PER_MAGIC_REALM)] = sls_Known;
                        _players[itr_players].spells_list[itr_realms * NUM_SPELLS_PER_MAGIC_REALM + ((_player_start_spells[itr_players].realms[sbr_Sorcery].spells[11] - 1) % NUM_SPELLS_PER_MAGIC_REALM)] = sls_Known;
                        _players[itr_players].spells_list[itr_realms * NUM_SPELLS_PER_MAGIC_REALM + ((_player_start_spells[itr_players].realms[sbr_Sorcery].spells[12] - 1) % NUM_SPELLS_PER_MAGIC_REALM)] = sls_Known;
                    } break;
                }

            }
            else  /* (_players[itr_players].spellranks[itr_realms] != 11) */
            {

                for(itr = 0; itr < NUM_SPELLS_PER_MAGIC_RARITY; itr++)
                {
                    rarity_picks[itr] = 0;
                }

                switch(_players[itr_players].spellranks[itr_realms])
                {
                    case  1: { pick_limit =  3; } break;
                    case  2: { pick_limit =  5; } break;
                    case  3: { pick_limit =  6; } break;
                    case  4: { pick_limit =  7; } break;
                    case  5: { pick_limit =  8; } break;
                    case  6: { pick_limit =  9; } break;
                    case  7: { pick_limit = 10; } break;
                    case  8: { pick_limit = 10; } break;
                    case  9: { pick_limit = 10; } break;
                    case 10: { pick_limit = 10; } break;
                }

                switch(itr_realms)
                {
                    case sbr_Nature:
                    {
                        for(itr = 0; (_players[itr_players].spellranks[itr_realms] - 1) > itr; itr++)
                        {
                            _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) + (_player_start_spells[itr_players].realms[sbr_Nature].spells[itr] - 1) % NUM_SPELLS_PER_MAGIC_REALM)] = sls_Known;
                        }
                    } break;
                    case sbr_Life:
                    {
                        for(itr = 0; (_players[itr_players].spellranks[itr_realms] - 1) > itr; itr++)
                        {
                            _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) + (_player_start_spells[itr_players].realms[sbr_Life].spells[itr] - 1) % NUM_SPELLS_PER_MAGIC_REALM)] = sls_Known;
                        }
                    } break;
                    case sbr_Death:
                    {
                        for(itr = 0; (_players[itr_players].spellranks[itr_realms] - 1) > itr; itr++)
                        {
                            _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) + (_player_start_spells[itr_players].realms[sbr_Death].spells[itr] - 1) % NUM_SPELLS_PER_MAGIC_REALM)] = sls_Known;
                        }
                    } break;
                    case sbr_Chaos:
                    {
                        for(itr = 0; (_players[itr_players].spellranks[itr_realms] - 1) > itr; itr++)
                        {
                            _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) + (_player_start_spells[itr_players].realms[sbr_Chaos].spells[itr] - 1) % NUM_SPELLS_PER_MAGIC_REALM)] = sls_Known;
                        }
                    } break;
                    case sbr_Sorcery:
                    {
                        for(itr = 0; (_players[itr_players].spellranks[itr_realms] - 1) > itr; itr++)
                        {
                            _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) + (_player_start_spells[itr_players].realms[sbr_Sorcery].spells[itr] - 1) % NUM_SPELLS_PER_MAGIC_REALM)] = sls_Known;
                        }
                    } break;
                }

/*
BEGIN: Knowable - Common
*/

                common_count = (_players[itr_players].spellranks[itr_realms] - 1);
                LOG_TRACE(LOG_CAT_GENERAL, "[ICPSL] @before-common    p=%d sbr=%d rank=%d limit=%d  initial=%d  rng_call=%llu", itr_players, itr_realms, _players[itr_players].spellranks[itr_realms], pick_limit, common_count, (unsigned long long)g_random_call_count);
                while(common_count < pick_limit)
                {
                    itr = (Random(NUM_SPELLS_PER_MAGIC_RARITY) - 1);
                    if(_players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) + itr)] == sls_Unknown)
                    {
                        _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) + itr)] = sls_Knowable;
                    }
                    common_count = 0;
                    for(itr = 0; itr < NUM_SPELLS_PER_MAGIC_RARITY; itr++)
                    {
                        if(_players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) + itr)] != sls_Unknown) { common_count++; }
                    }
                }
                LOG_TRACE(LOG_CAT_GENERAL, "[ICPSL] @after-common     p=%d sbr=%d rank=%d limit=%d  rng_call=%llu", itr_players, itr_realms, _players[itr_players].spellranks[itr_realms], pick_limit, (unsigned long long)g_random_call_count);

/*
END: Knowable - Common
*/

/*
BEGIN: Knowable - Uncommon
*/

                if(_players[itr_players].spellranks[itr_realms] > 7)
                {
                    for(itr = 0; itr < NUM_SPELLS_PER_MAGIC_RARITY; itr++)
                    {
                        _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) + 10 + itr)] = sls_Knowable;
                    }
                }
                else
                {
                    for(itr = 0; itr < NUM_SPELLS_PER_MAGIC_RARITY; itr++)
                    {
                        rarity_picks[itr] = 0;
                    }
                    switch(_players[itr_players].spellranks[itr_realms])
                    {
                        case  1: { pick_limit =  1; } break;
                        case  2: { pick_limit =  2; } break;
                        case  3: { pick_limit =  3; } break;
                        case  4: { pick_limit =  4; } break;
                        case  5: { pick_limit =  5; } break;
                        case  6: { pick_limit =  6; } break;
                        case  7: { pick_limit =  8; } break;
                        case  8: { pick_limit = 10; } break;
                        case  9: { pick_limit = 10; } break;
                        case 10: { pick_limit = 10; } break;
                    }
                    itr = 0;
                    LOG_TRACE(LOG_CAT_GENERAL, "[ICPSL] @before-uncommon  p=%d sbr=%d rank=%d limit=%d  rng_call=%llu", itr_players, itr_realms, _players[itr_players].spellranks[itr_realms], pick_limit, (unsigned long long)g_random_call_count);
                    while(itr < pick_limit)
                    {
                        rarity_idx = (Random(NUM_SPELLS_PER_MAGIC_RARITY) - 1);
                        if(rarity_picks[rarity_idx] != 1)
                        {
                            rarity_picks[rarity_idx] = 1;
                            itr++;
                        }
                    }
                    LOG_TRACE(LOG_CAT_GENERAL, "[ICPSL] @after-uncommon   p=%d sbr=%d rank=%d limit=%d  rng_call=%llu", itr_players, itr_realms, _players[itr_players].spellranks[itr_realms], pick_limit, (unsigned long long)g_random_call_count);
                    for(itr = 0; itr < NUM_SPELLS_PER_MAGIC_RARITY; itr++)
                    {
                        if(rarity_picks[itr] == 1)
                        {
                            _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) + 10 + itr)] = sls_Knowable;
                        }
                    }
                }

/*
END: Knowable - Uncommon
*/

/*
BEGIN: Knowable - Rare
*/

                if(_players[itr_players].spellranks[itr_realms] > 9)
                {
                    for(itr = 0; itr < NUM_SPELLS_PER_MAGIC_RARITY; itr++)
                    {
                        _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) + 20 + itr)] = sls_Knowable;
                    }
                }
                else
                {
                    for(itr = 0; itr < NUM_SPELLS_PER_MAGIC_RARITY; itr++)
                    {
                        rarity_picks[itr] = 0;
                    }
                    /* the switch has no case 10, and needs none: a 10-book realm takes the branch above */
                    switch(_players[itr_players].spellranks[itr_realms])
                    {
                        case  1: { pick_limit = 0; } break;
                        case  2: { pick_limit = 1; } break;
                        case  3: { pick_limit = 2; } break;
                        case  4: { pick_limit = 3; } break;
                        case  5: { pick_limit = 4; } break;
                        case  6: { pick_limit = 5; } break;
                        case  7: { pick_limit = 6; } break;
                        case  8: { pick_limit = 7; } break;
                        case  9: { pick_limit = 9; } break;
                    }
                    itr = 0;
                    LOG_TRACE(LOG_CAT_GENERAL, "[ICPSL] @before-rare      p=%d sbr=%d rank=%d limit=%d  rng_call=%llu", itr_players, itr_realms, _players[itr_players].spellranks[itr_realms], pick_limit, (unsigned long long)g_random_call_count);
                    while(itr < pick_limit)
                    {
                        rarity_idx = (Random(NUM_SPELLS_PER_MAGIC_RARITY) - 1);
                        if(rarity_picks[rarity_idx] != 1)
                        {
                            rarity_picks[rarity_idx] = 1;
                            itr++;
                        }
                    }
                    LOG_TRACE(LOG_CAT_GENERAL, "[ICPSL] @after-rare       p=%d sbr=%d rank=%d limit=%d  rng_call=%llu", itr_players, itr_realms, _players[itr_players].spellranks[itr_realms], pick_limit, (unsigned long long)g_random_call_count);
                    for(itr = 0; itr < NUM_SPELLS_PER_MAGIC_RARITY; itr++)
                    {
                        if(rarity_picks[itr] == 1)
                        {
                            _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) + 20 + itr)] = sls_Knowable;
                        }
                    }
                }

/*
END: Knowable - Rare
*/

/*
BEGIN: Knowable - Very Rare
*/

                if(_players[itr_players].spellranks[itr_realms] > 9)
                {
                    for(itr = 0; itr < NUM_SPELLS_PER_MAGIC_RARITY; itr++)
                    {
                        _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) + 30 + itr)] = sls_Knowable;
                    }
                }
                else
                {
                    for(itr = 0; itr < NUM_SPELLS_PER_MAGIC_RARITY; itr++)
                    {
                        rarity_picks[itr] = 0;
                    }
                    /* the switch has no case 10, and needs none: a 10-book realm takes the branch above */
                    switch(_players[itr_players].spellranks[itr_realms])
                    {
                        case  1: { pick_limit = 0; } break;
                        case  2: { pick_limit = 0; } break;
                        case  3: { pick_limit = 1; } break;
                        case  4: { pick_limit = 2; } break;
                        case  5: { pick_limit = 3; } break;
                        case  6: { pick_limit = 4; } break;
                        case  7: { pick_limit = 5; } break;
                        case  8: { pick_limit = 6; } break;
                        case  9: { pick_limit = 7; } break;
                    }
                    itr = 0;
                    LOG_TRACE(LOG_CAT_GENERAL, "[ICPSL] @before-very_rare p=%d sbr=%d rank=%d limit=%d  rng_call=%llu", itr_players, itr_realms, _players[itr_players].spellranks[itr_realms], pick_limit, (unsigned long long)g_random_call_count);
                    while(itr < pick_limit)
                    {
                        rarity_idx = (Random(NUM_SPELLS_PER_MAGIC_RARITY) - 1);
                        if(rarity_picks[rarity_idx] != 1)
                        {
                            rarity_picks[rarity_idx] = 1;
                            itr++;
                        }
                    }
                    LOG_TRACE(LOG_CAT_GENERAL, "[ICPSL] @after-very_rare  p=%d sbr=%d rank=%d limit=%d  rng_call=%llu", itr_players, itr_realms, _players[itr_players].spellranks[itr_realms], pick_limit, (unsigned long long)g_random_call_count);
                    for(itr = 0; itr < NUM_SPELLS_PER_MAGIC_RARITY; itr++)
                    {
                        if(rarity_picks[itr] == 1)
                        {
                            _players[itr_players].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) + 30 + itr)] = sls_Knowable;
                        }
                    }
                }

/*
END: Knowable - Very Rare
*/

            }

        }

        _players[itr_players].spells_list[(spl_Magic_Spirit - 1)] = sls_Known;
        if(_players[itr_players].artificer != 0)
        {
            _players[itr_players].spells_list[(spl_Enchant_Item - 1)] = sls_Known;
            _players[itr_players].spells_list[(spl_Create_Artifact - 1)] = sls_Known;
        }

    }

    TRACE_EXIT();

}



// MGC o056p11
/*
; clears the event data structure by setting the status
; of all events to 0
*/
/*

*/
void Initialize_Events(void)
{
    TRACE_ENTER();
    events_table->last_event_turn = 50;
    events_table->Meteor_Status = 0;
    events_table->Gift_Status = 0;
    events_table->Disjunction_Status = 0;
    events_table->marriage_status = 0;
    events_table->Earthquake_Status = 0;
    events_table->Pirates_Status = 0;
    events_table->Plague_Status = 0;
    events_table->Rebellion_Status = 0;
    events_table->Donation_Status = 0;
    events_table->Depletion_Status = 0;
    events_table->minerals_status = 0;
    events_table->Population_Boom_Status = 0;
    events_table->Good_Moon_Status = 0;
    events_table->Bad_Moon_Status = 0;
    events_table->Conjunction_Chaos_Status = 0;
    events_table->Conjunction_Nature_Status = 0;
    events_table->Conjunction_Sorcery_Status = 0;
    events_table->Mana_Short_Status = 0;
    STU_GD_DO(STU_GD_Dump_Players("Initialize_Events"));  /* CLAUDE */
    TRACE_EXIT();
}

// MGC o056p12
/**
 * @brief Initializes hero records for every player at new-game start.
 *
 * @details
 * Walks every player slot and every premade hero template, then seeds the
 * player-local hero records from `_hero_premade_table`. The routine resets the
 * hero level, starts from the template's warrior/mage/any pick budget, and
 * rolls randomized hero abilities until the available picks are consumed.
 *
 * Ability assignment rules are based on the premade template's `pick_type`:
 * - Warrior picks unlock martial abilities and some mixed traits.
 * - Mage picks unlock magical abilities, casting skill, and some mixed traits.
 * - Any/Both picks apply the same pool to both warrior and mage counters.
 *
 * The function also copies the template spell loadout into the runtime hero
 * record and emits trace logging for the generated spell state.
 *
 * @return void
 *
 * @note Mutates `_HEROES2[]` in place for all player slots and hero types.
 * @note Uses `Random(14)` repeatedly while drawing hero perks, so the final
 *       hero composition is intentionally nondeterministic.
 * @warning Preserves legacy behavior in the selection loop, including the
 *          original pick consumption pattern and the existing hero-template
 *          constraints.
 */
void Init_Heroes(void)
{
    int32_t abilities = 0;
    int16_t all_picks = 0;
    int16_t mage_picks = 0;
    int16_t casting_skill = 0;
    int16_t itr_hero_types = 0;
    int16_t itr_players = 0;
    int16_t warrior_picks = 0;

    TRACE_ENTER();

    for(itr_players = 0; itr_players < (NUM_PLAYERS - 1); itr_players++)
    {

        for(itr_hero_types = 0; itr_hero_types < NUM_HERO_TYPES; itr_hero_types++)
        {

            _HEROES2[itr_players]->heroes[itr_hero_types].Level = 0;

            warrior_picks = 0;
            mage_picks = 0;
            all_picks = 0;

            switch(_hero_premade_table[itr_hero_types].pick_type)
            {
                case 0:  /* Warrior */
                {
                    warrior_picks = _hero_premade_table[itr_hero_types].pick_count;
                } break;
                case 1:  /* Mage */
                {
                    mage_picks = _hero_premade_table[itr_hero_types].pick_count;
                } break;
                case 2:  /* All/Any/Both/Either/Neither */
                {
                    all_picks = _hero_premade_table[itr_hero_types].pick_count;
                } break;
            }

            abilities = _hero_premade_table[itr_hero_types].abilities;

            casting_skill = _hero_premade_table[itr_hero_types].casting_skill;

            if(all_picks > 0)
            {
                warrior_picks = all_picks;
                mage_picks = all_picks;
            }

            while((warrior_picks > 0) || (mage_picks > 0))
            {

                switch(Random(14) - 1)
                {
                    case 0:  /* Leadership */
                    {
                        if(((abilities & HSA_LEADERSHIP2) == 0) && (warrior_picks > 0)) { if((abilities & HSA_LEADERSHIP) != 0) { abilities ^= HSA_LEADERSHIP; abilities |= HSA_LEADERSHIP2; } else { abilities |= HSA_LEADERSHIP; } warrior_picks--; mage_picks--; }
                    } break;
                    case 1:  /* Legendary */
                    {
                        if(((abilities & HSA_LEGENDARY2) == 0) && (warrior_picks > 0)) { if((abilities & HSA_LEGENDARY) != 0) { abilities ^= HSA_LEGENDARY; abilities |= HSA_LEGENDARY2; } else { abilities |= HSA_LEGENDARY; } warrior_picks--; mage_picks--; }
                    } break;
                    case 2:  /* Armsmaster */
                    {
                        if(((abilities & HSA_ARMSMASTER2) == 0) && (warrior_picks > 0)) { if((abilities & HSA_ARMSMASTER) != 0) { abilities ^= HSA_ARMSMASTER; abilities |= HSA_ARMSMASTER2; } else { abilities |= HSA_ARMSMASTER; } warrior_picks--; mage_picks--; }
                    } break;
                    case 3:  /* Blademaster */
                    {
                        if(((abilities & HSA_BLADEMASTER2) == 0) && (warrior_picks > 0)) { if((abilities & HSA_BLADEMASTER) != 0) { abilities ^= HSA_BLADEMASTER; abilities |= HSA_BLADEMASTER2; } else { abilities |= HSA_BLADEMASTER; } warrior_picks--; mage_picks--; }
                    } break;
                    case 4:  /* Might */
                    {
                        if(((abilities & HSA_MIGHT2) == 0) && (warrior_picks > 0)) { if((abilities & HSA_MIGHT) != 0) { abilities ^= HSA_MIGHT; abilities |= HSA_MIGHT2; } else { abilities |= HSA_MIGHT; } warrior_picks--; mage_picks--; }
                    } break;
                    case 5:  /* Constitution */
                    {
                        if(((abilities & HSA_CONSTITUTION2) == 0) && (warrior_picks > 0)) { if((abilities & HSA_CONSTITUTION) != 0) { abilities ^= HSA_CONSTITUTION; abilities |= HSA_CONSTITUTION2; } else { abilities |= HSA_CONSTITUTION; } warrior_picks--; mage_picks--; }
                    } break;
                    case 6:  /* Arcane Power */
                    {
                        if(((abilities & HSA_ARCANE_POWER2) == 0) && (mage_picks > 0))
                        {
                            /* OGBUG: the Knight has no caster picks, this should be $1E (the Elven Archer) */
                            if(itr_hero_types != ut_Knight)  /* ¿ should ut_ElvenArcher  = 30 ? */
                            {
                                /* OGBUG: excludes the Warlock and the Chaos Warrior, this should be $1E (Ranged_Lightning) */
                                if(
                                    ((abilities & HSA_ARCANE_POWER) != 0)
                                    &&
                                    (_unit_type_table[itr_hero_types].Ranged_Type >= rat_Fireball)  /* ¿ should be rat_Lightning    =  30 ? */
                                    &&
                                    (_unit_type_table[itr_hero_types].Ranged_Type <= rat_Nat_Bolt)
                                )
                                {
                                    abilities ^= HSA_ARCANE_POWER;
                                    abilities |= HSA_ARCANE_POWER2;
                                }
                                else
                                {
                                    abilities |= HSA_ARCANE_POWER;
                                }
                                warrior_picks--;
                                mage_picks--;
                            }
                        }
                    } break;
                    case 7:  /* Prayermaster */
                    {
                        if(((abilities & HSA_PRAYERMASTER2) == 0) && (mage_picks > 0)) { if((abilities & HSA_PRAYERMASTER) != 0) { abilities ^= HSA_PRAYERMASTER; abilities |= HSA_PRAYERMASTER2; } else { abilities |= HSA_PRAYERMASTER; } warrior_picks--; mage_picks--; }
                    } break;
                    case 8:  /* Casting Skill */
                    {
                        if(mage_picks > 0) { casting_skill++; warrior_picks--; mage_picks--; }
                    } break;
                    case 9:  /* Noble */
                    {
                        if(((abilities & HSA_NOBLE) == 0) && (itr_hero_types != ut_Chosen)) { abilities |= HSA_NOBLE; warrior_picks--; mage_picks--; }
                    } break;
                    case 10:  /* Charm */
                    {
                        if(((abilities & HSA_CHARMED) == 0) && ((_unit_type_table[itr_hero_types].Attribs_1 & USA_IMMUNITY_MAGIC) == 0)) { abilities |= HSA_CHARMED; warrior_picks--; mage_picks--; }
                    } break;
                    /* OGBUG  case 11 (Lucky) has no break: every Lucky roll, a repeat one too, runs on into case 12 and also gives Agility / Super Agility while warrior picks remain, so a new Lucky can cost two picks */
                    case 11:  /* Lucky */
                    {
                        if((abilities & HSA_LUCKY) == 0) { abilities |= HSA_LUCKY; warrior_picks--; mage_picks--; }
                    }
                    case 12:  /* Agility */
                    {
                        if(((abilities & HSA_AGILITY2) == 0) && (warrior_picks > 0)) { if((abilities & HSA_AGILITY) != 0) { abilities ^= HSA_AGILITY; abilities |= HSA_AGILITY2; } else { abilities |= HSA_AGILITY; } warrior_picks--; mage_picks--; }
                    } break;
                    case 13:  /* Sage */
                    {
                        if(((abilities & HSA_SAGE2) == 0) && (mage_picks > 0)) { if((abilities & HSA_SAGE) != 0) { abilities ^= HSA_SAGE; abilities |= HSA_SAGE2; } else { abilities |= HSA_SAGE; } warrior_picks--; mage_picks--; }
                    } break;

                }

            }

            _HEROES2[itr_players]->heroes[itr_hero_types].abilities = abilities;
            _HEROES2[itr_players]->heroes[itr_hero_types].Casting_Skill = (int8_t)casting_skill;
            _HEROES2[itr_players]->heroes[itr_hero_types].Spells[0] = (uint8_t)_hero_premade_table[itr_hero_types].spell_1;
            _HEROES2[itr_players]->heroes[itr_hero_types].Spells[1] = (uint8_t)_hero_premade_table[itr_hero_types].spell_2;
            _HEROES2[itr_players]->heroes[itr_hero_types].Spells[2] = (uint8_t)_hero_premade_table[itr_hero_types].spell_3;
            _HEROES2[itr_players]->heroes[itr_hero_types].Spells[3] = (uint8_t)_hero_premade_table[itr_hero_types].spell_4;

            LOG_TRACE(LOG_CAT_GENERAL,
                "[Init_Heroes] p=%d ht=%d table_spells=(%d,%d,%d,%d) struct_after=(0x%02X,0x%02X,0x%02X,0x%02X) rng_call=%llu",
                itr_players, itr_hero_types,
                _hero_premade_table[itr_hero_types].spell_1,
                _hero_premade_table[itr_hero_types].spell_2,
                _hero_premade_table[itr_hero_types].spell_3,
                _hero_premade_table[itr_hero_types].spell_4,
                _HEROES2[itr_players]->heroes[itr_hero_types].Spells[0],
                _HEROES2[itr_players]->heroes[itr_hero_types].Spells[1],
                _HEROES2[itr_players]->heroes[itr_hero_types].Spells[2],
                _HEROES2[itr_players]->heroes[itr_hero_types].Spells[3],
                (unsigned long long)g_random_call_count);

        }

    }

    TRACE_EXIT();

}


// MGC o056p13
/*
zeroes the counters of all chancellor (scroll)
message types, clearing all event messages
*/
/*

*/
void Initialize_Reports_MGC(void)
{
    TRACE_ENTER();
    msg_unit_lost_ctr = 0;
    MSG_UnitKilled_Count = 0;
    MSG_UEsLost_Count = 0;
    MSG_CEsLost_Count = 0;
    MSG_GEs_Lost = ST_FALSE;
    MSG_CityGrowth_Count = 0;
    MSG_CityDeath_Count = 0;
    MSG_BldLost_Count = 0;
    MSG_CityLost_Count = 0;
    MSG_CityGained_Count = 0;
    TRACE_EXIT();
}


// MGC o056p14
/*
OON XREF:  none - no caller in MAGIC.EXE
MAGIC.EXE's twin of WIZARDS.EXE's Get_Hero_Slot_Types();  same result, but here Archer and Warrior share the Armor/Misc stores
*/
void Get_Hero_Slot_Types_MGC(int16_t unit_type_idx, int16_t item_slots[])
{
    if(_unit_type_table[unit_type_idx].hero_type == ht_Battlecaster)
    {
        item_slots[0] = ist_SwordStaff_Slot;
        item_slots[1] = ist_Armor_Slot;
        item_slots[2] = ist_Misc_Slot;
    }
    else if(_unit_type_table[unit_type_idx].hero_type == ht_Mage)
    {
        item_slots[0] = ist_Staff_Slot;
        item_slots[1] = ist_Misc_Slot;
        item_slots[2] = ist_Misc_Slot;
    }
    else
    {
        if(_unit_type_table[unit_type_idx].hero_type == ht_Archer)
        {
            item_slots[0] = ist_Bow_Slot;
        }
        else  /* ht_Warrior */
        {
            item_slots[0] = ist_Sword_Slot;
        }
        item_slots[1] = ist_Armor_Slot;
        item_slots[2] = ist_Misc_Slot;
    }
}


// MGC o056p15
/*
; PATCHED / rewritten
;
; if the wizard has two different realms of spellbooks,
; consolidates them into a single realm, chosen
; randomly from the two they have
;
; INCONSISTENT: ignores the Chaos + Nature combination
; WARNING: will not work properly if defaults are
;  altered to have 3 realms or Life + Death
*/
/*
  Death & Chaos
  Death & Nature
  Death & Sorcery
   Life & Chaos
   Life & Nature
   Life & Sorcery
Sorcery & Chaos
Sorcery & Nature
*/
void Consolidate_Spell_Book_Realms(int16_t player_idx)
{

    /*
        BEGIN:  Death & Chaos
    */
    if((_players[player_idx].spellranks[sbr_Death] != 0) && (_players[player_idx].spellranks[sbr_Chaos] != 0))
    {
        if(Random(2) == 1)
        {
            _players[player_idx].spellranks[sbr_Death] += _players[player_idx].spellranks[sbr_Chaos];
            _players[player_idx].spellranks[sbr_Chaos] = 0;
        }
        else
        {
            _players[player_idx].spellranks[sbr_Chaos] += _players[player_idx].spellranks[sbr_Death];
            _players[player_idx].spellranks[sbr_Death] = 0;
        }
    }
    /*
        END:  Death & Chaos
    */

    /*
        BEGIN:  Death & Nature
    */
    if((_players[player_idx].spellranks[sbr_Death] != 0) && (_players[player_idx].spellranks[sbr_Nature] != 0))
    {
        if(Random(2) == 1)
        {
            _players[player_idx].spellranks[sbr_Death] += _players[player_idx].spellranks[sbr_Nature];
            _players[player_idx].spellranks[sbr_Nature] = 0;
        }
        else
        {
            _players[player_idx].spellranks[sbr_Nature] += _players[player_idx].spellranks[sbr_Death];
            _players[player_idx].spellranks[sbr_Death] = 0;
        }
    }
    /*
        END:  Death & Nature
    */
   
    /*
        BEGIN:  Death & Sorcery
    */
    if((_players[player_idx].spellranks[sbr_Death] != 0) && (_players[player_idx].spellranks[sbr_Sorcery] != 0))
    {
        if(Random(2) == 1)
        {
            _players[player_idx].spellranks[sbr_Death] += _players[player_idx].spellranks[sbr_Sorcery];
            _players[player_idx].spellranks[sbr_Sorcery] = 0;
        }
        else
        {
            _players[player_idx].spellranks[sbr_Sorcery] += _players[player_idx].spellranks[sbr_Death];
            _players[player_idx].spellranks[sbr_Death] = 0;
        }
    }
    /*
        END:  Death & Sorcery
    */
   
    /*
        BEGIN:  Life & Chaos
    */
    if((_players[player_idx].spellranks[sbr_Life] != 0) && (_players[player_idx].spellranks[sbr_Chaos] != 0))
    {
        if(Random(2) == 1)
        {
            _players[player_idx].spellranks[sbr_Life] += _players[player_idx].spellranks[sbr_Chaos];
            _players[player_idx].spellranks[sbr_Chaos] = 0;
        }
        else
        {
            _players[player_idx].spellranks[sbr_Chaos] += _players[player_idx].spellranks[sbr_Life];
            _players[player_idx].spellranks[sbr_Life] = 0;
        }
    }
    /*
        END:  Life & Chaos
    */
   
    /*
        BEGIN:  Life & Nature
    */
    if((_players[player_idx].spellranks[sbr_Life] != 0) && (_players[player_idx].spellranks[sbr_Nature] != 0))
    {
        if(Random(2) == 1)
        {
            _players[player_idx].spellranks[sbr_Life] += _players[player_idx].spellranks[sbr_Nature];
            _players[player_idx].spellranks[sbr_Nature] = 0;
        }
        else
        {
            _players[player_idx].spellranks[sbr_Nature] += _players[player_idx].spellranks[sbr_Life];
            _players[player_idx].spellranks[sbr_Life] = 0;
        }
    }
    /*
        END:  Life & Nature
    */
   
    /*
        BEGIN:  Life & Sorcery
    */
    if((_players[player_idx].spellranks[sbr_Life] != 0) && (_players[player_idx].spellranks[sbr_Sorcery] != 0))
    {
        if(Random(2) == 1)
        {
            _players[player_idx].spellranks[sbr_Life] += _players[player_idx].spellranks[sbr_Sorcery];
            _players[player_idx].spellranks[sbr_Sorcery] = 0;
        }
        else
        {
            _players[player_idx].spellranks[sbr_Sorcery] += _players[player_idx].spellranks[sbr_Life];
            _players[player_idx].spellranks[sbr_Life] = 0;
        }
    }
    /*
        END:  Life & Sorcery
    */
   
    /*
        BEGIN:  Sorcery & Chaos
    */
    if((_players[player_idx].spellranks[sbr_Sorcery] != 0) && (_players[player_idx].spellranks[sbr_Chaos] != 0))
    {
        if(Random(2) == 1)
        {
            _players[player_idx].spellranks[sbr_Sorcery] += _players[player_idx].spellranks[sbr_Chaos];
            _players[player_idx].spellranks[sbr_Chaos] = 0;
        }
        else
        {
            _players[player_idx].spellranks[sbr_Chaos] += _players[player_idx].spellranks[sbr_Sorcery];
            _players[player_idx].spellranks[sbr_Sorcery] = 0;
        }
    }
    /*
        END:  Sorcery & Chaos
    */
   
    /*
        BEGIN:  Sorcery & Nature
    */
    if((_players[player_idx].spellranks[sbr_Sorcery] != 0) && (_players[player_idx].spellranks[sbr_Nature] != 0))
    {
        if(Random(2) == 1)
        {
            _players[player_idx].spellranks[sbr_Sorcery] += _players[player_idx].spellranks[sbr_Nature];
            _players[player_idx].spellranks[sbr_Nature] = 0;
        }
        else
        {
            _players[player_idx].spellranks[sbr_Nature] += _players[player_idx].spellranks[sbr_Sorcery];
            _players[player_idx].spellranks[sbr_Sorcery] = 0;
        }
    }
    /*
        END:  Sorcery & Nature
    */

}


// MGC o056p16
// === // WZD o121p02  Player_Base_Casting_Skill()


