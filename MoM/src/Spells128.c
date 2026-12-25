/*
    WIZARDS.EXE
        ovr128
*/

#include "../../STU/src/STU_DBG.h"
#include "../../STU/src/STU_GARB.h"
#include "../../STU/src/STU_LOG.h"

#include "../../MoX/src/MOM_DEF.h"
#include "../../MoX/src/Util.h"
#include "../../MoX/src/Allocate.h"
#include "../../MoX/src/GENDRAW.h"
#include "../../MoX/src/LBX_Load.h"
#include "../../MoX/src/MOM_DAT.h"
#include "../../MoX/src/MOX_DAT.h"
#include "../../MoX/src/MOX_DEF.h"
#include "../../MoX/src/MOX_TYPE.h"
#include "../../MoX/src/random.h"

#include "AISPELL.h"
#include "CITYCALC.h"
#include "DIPLOMAC.h"
#include "MainScr.h"
#include "NEXTTURN.h"
#include "SBookScr.h"   /* Full_Draw_Main_Screen() */
#include "Spellbook.h"

#include "../../ext/stu_compat.h"

#include "Spells128.h"



// WZD 36AA:661C                                                 BEGIN:  ovr128 - Initialized Data

// WZD 36AA:661C
char cnst_ConqSpell_Msg1[] = "You find no new spells in the ruins.";
// WZD 36AA:6641
char cnst_ConqSpell_Msg2[] = "You found a ";
// WZD 36AA:664E
char cnst_ConqSpell_Msg3[] = " spell in the ruins.";
// WZD 36AA:6663
char cnst_ConqSpell_Msg4[] = " spell and a ";
// WZD 36AA:6671
char cnst_ConqSpell_Msg5[] = " spell, a ";
// WZD 36AA:667C
char spellscr_lbx_file__ovr128[] = "Spellscr";

// WZD 36AA:6685 00                                                  align 2

// WZD 36AA:6685                                                 END:  ovr128 - Initialized Data



/*
    WIZARDS.EXE  ovr128
*/

// WZD o128p01
/**
 * @brief Replenishes the player's research candidate list and ensures active spell selection.
 *
 * @details
 * This function manages the player's spell research pipeline by:
 *
 * 1. **Building the candidate pool** — Calls @c Build_Research_Spell_List() to generate a list
 *    of spells eligible for research based on the player's current spellbooks and known spells.
 *
 * 2. **Filling empty slots** — Iteratively populates empty entries in @c _players[player_idx].research_spells[],
 *    selecting new candidates from the pool using @c Random(). After each addition, the candidate
 *    pool is refreshed to account for the newly researchable spell. Continues until all slots are
 *    full or the candidate pool is exhausted.
 *
 * 3. **Fallback to Spell of Mastery** — If the research list is not full and the candidate pool
 *    is empty, adds @c spl_Spell_Of_Mastery to any remaining empty slots, unless the player
 *    already knows or is researching Spell of Mastery.
 *
 * 4. **Sorting for efficiency** — Calls @c Sort_Research_List() to reorder candidates by
 *    estimated research time (spell cost divided by per-realm research income).
 *
 * 5. **Spell selection** — If no spell is currently being researched (@c researching_spell_idx
 *    is @c spl_NONE) and candidates are available, prompts the player to select a spell using
 *    @c Spell_Research_Select() (human) or @c AI_Spell_Research_Select() (AI). Sets the initial
 *    @c research_cost_remaining for the selected spell. This step is skipped on turn 1.
 *
 * The function is called during turn initialization and when new spellbooks are acquired. Extensive
 * diagnostic logging is enabled to trace RNG calls and research slot assignments for determinism
 * debugging.
 *
 * @param player_idx Index of the player whose research candidates are being refreshed.
 *
 * @return The number of populated entries in the player's @c research_spells array after this call.
 *         Returns a value in the range [0, @c NUM_RESEARCH_SPELLS].
 *
 * @note Research slot selection uses @c Random(), which advances the RNG state. Callers must be
 *       aware that this function's behavior depends on both the player's current spellbooks and
 *       the RNG state.
 * @note If the player is human, the research selection prompt may block awaiting user input.
 * @note @c research_cost_remaining is only updated when a new spell is selected; it is not reset
 *       if the player is already researching a spell.
 * @note The function logs diagnostic information at @c LOG_CAT_SPELLS128 level for troubleshooting
 *       research nondeterminism.
 *
 * @see Build_Research_Spell_List(), Sort_Research_List(), Spell_Research_Select(), AI_Spell_Research_Select()
 */
int16_t Update_Research_List(int16_t player_idx)
{
    int16_t * research_list = 0;
    int16_t skip_som = 0;
    int16_t spell_realm_idx = 0;
    int16_t spell_realm = 0;
    int16_t spells_cnt = 0;
    int16_t research_list_idx = 0;
    int16_t spells_max = 0;
    int16_t itr = 0;

    TRACE_ENTER();


    /* Phase 1: Init */
    spells_max = NUM_RESEARCH_SPELLS;
    m_spell_list_count = 0;
    spells_cnt = 0;
    skip_som = ST_FALSE;

    research_list = (int16_t *)Allocate_First_Block_Near(200);
    Build_Research_Spell_List(player_idx, &research_list[0]);

    if(_players[player_idx].spells_list[(spl_Spell_Of_Mastery - 1)] == sls_Known)
    {
        skip_som = ST_TRUE;
    }
    else
    {
        for(itr = 0; itr < spells_max; itr++)
        {
            if(_players[player_idx].research_spells[itr] > spl_NONE)
            {
                spells_cnt++;
                if(_players[player_idx].research_spells[itr] == spl_Spell_Of_Mastery) { skip_som = ST_TRUE; }
            }
        }
    }


    /* Fill empty research slots with new spells from the list */
    while((spells_cnt < spells_max) && (m_spell_list_count > 0))
    {
        research_list_idx = (Random(m_spell_list_count) - 1);

        spells_cnt++;

        for(itr = 0; itr < spells_max; itr++)
        {
            if(_players[player_idx].research_spells[itr] == spl_NONE)
            {
                _players[player_idx].research_spells[itr] = research_list[research_list_idx];
                spell_realm_idx = ((research_list[research_list_idx] - 1) % NUM_SPELLS_PER_MAGIC_REALM);
                spell_realm = ((research_list[research_list_idx] - 1) / NUM_SPELLS_PER_MAGIC_REALM);
                _players[player_idx].spells_list[((spell_realm * NUM_SPELLS_PER_MAGIC_REALM) + spell_realm_idx)] = sls_Researchable;
                /* Refresh the eligible pool for the next slot */
                Build_Research_Spell_List(player_idx, &research_list[0]);
                break;
            }
        }
    }

    /* Re-count active research slots */
    spells_cnt = 0;
    for(itr = 0; itr < spells_max; itr++)
    {
        if(_players[player_idx].research_spells[itr] > spl_NONE) { spells_cnt++; }
    }


    /* If list isn't full and no spells are left in the pool, check if we must add Spell of Mastery */
    if((spells_cnt < spells_max) && (m_spell_list_count == 0) && (skip_som == ST_FALSE))
    {
        for(itr = 0; itr < spells_max; itr++)
        {
            if(_players[player_idx].research_spells[itr] == spl_NONE)
            {
                _players[player_idx].research_spells[itr] = spl_Spell_Of_Mastery;
                break;
            }
        }
    }


    Sort_Research_List(player_idx, spells_cnt);


    /* If no spell is currently being researched, prompt for selection */
    if((_players[player_idx].researching_spell_idx == spl_NONE) && (spells_cnt > 0) && (_turn > 1))
    {
        if(player_idx == HUMAN_PLAYER_IDX) { Spell_Research_Select(); }
        else { AI_Spell_Research_Select(player_idx); }
        /* Set the research cost remaining for the newly selected spell */
        if(_players[player_idx].researching_spell_idx == spl_Spell_Of_Mastery)
        {
            _players[player_idx].research_cost_remaining = _players[player_idx].som_research_cost;
        }
        else
        {
            _players[player_idx].research_cost_remaining = spell_data_table[_players[player_idx].researching_spell_idx].research_cost;
        }
    }

    TRACE_EXIT();

    return spells_cnt;
    
}


// WZD o128p02
/**
 * @brief Compiles a list of the lowest-rarity knowable spells from each magic realm that are
 *        available for research by the specified player.
 *
 * @details
 * For each of the five standard magic realms (Nature, Sorcery, Chaos, Life, Death), this function
 * scans the player's spell availability and selects **one** spell of the lowest available rarity
 * tier (tier 0 = spell indices 0–9, tier 1 = 10–19, etc.) that has a status of @c sls_Knowable
 * (accessible to the player but not yet researched or known).
 *
 * After processing the standard realms, the Arcane realm is handled separately: the function
 * collects **all** Knowable spells from the first 12 indices (excluding indices 3 and 8 once the
 * first Knowable spell from Arcane has been found).
 *
 * The spell indices are stored in @p research_list as 1-indexed values (i.e., spell_idx + 1).
 * The total count of collected spells is written to the global variable @c m_spell_list_count,
 * which is used by @c Update_Research_List() as the pool size for random selection.
 *
 * @param player_idx     Index of the player whose available spells are being scanned.
 * @param[out] research_list  Output buffer where collected spell indices (1-indexed) are stored.
 *                            Caller is responsible for allocating sufficient space (recommended
 *                            at least 60 elements to accommodate all possible spells).
 *
 * @note Modifies the global @c m_spell_list_count with the total number of collected spells.
 *       This global is critical for the @c Random() pool in @c Update_Research_List().
 * @note Spell indices are stored as @c (realm * NUM_SPELLS_PER_MAGIC_REALM) + (spell_realm_idx + 1),
 *       yielding 1-indexed spell enums suitable for use in @c spell_data_table[].
 * @note The function does not clear the output buffer; it assumes pre-initialization or that
 *       the caller will use only the first @c m_spell_list_count entries.
 * @note Status value @c sls_Knowable indicates spells the player can research based on their
 *       current spellbooks, but which are neither known (@c sls_Known) nor unknown (@c sls_Unknown).
 *
 * @see Update_Research_List(), m_spell_list_count, Research_Status
 */
void Build_Research_Spell_List(int16_t player_idx, int16_t research_list[])
{
    int16_t rarity = 0;
    int16_t itr_realms = 0;
    int16_t flag = 0;
    int16_t itr_spells = 0;

    m_spell_list_count = 0;

    for(itr_realms = 0; itr_realms <= 4; itr_realms++)
    {
        flag = ST_FALSE;
        for(itr_spells = 0; itr_spells < NUM_SPELLS_PER_MAGIC_REALM; itr_spells++)
        {
            if(flag == ST_FALSE)
            {
                rarity = (itr_spells / 10);  // updates until the first 'knowable'
            }
            if((itr_spells / 10) > rarity) { break; }
            if(_players[player_idx].spells_list[((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) + itr_spells)] == sls_Knowable)
            {
                research_list[m_spell_list_count] = ((itr_realms * NUM_SPELLS_PER_MAGIC_REALM) + (itr_spells + 1));
                m_spell_list_count++;
                flag = ST_TRUE;
            }
        }
    }

    flag = ST_FALSE;
    for(itr_spells = 0; itr_spells < 12; itr_spells++)
    {
        if(flag == ST_TRUE && (itr_spells == 3 || itr_spells == 8)) { break; }
        if(_players[player_idx].spells_list[((sbr_Arcane * NUM_SPELLS_PER_MAGIC_REALM) + itr_spells)] == sls_Knowable)
        {
            research_list[(m_spell_list_count)] = ((sbr_Arcane * NUM_SPELLS_PER_MAGIC_REALM) + (itr_spells + 1));
            m_spell_list_count++;
            flag = ST_TRUE;
        }
    }

}


// WZD o128p03
int16_t Pick_Random_Treasure_Spell(int16_t player_idx, int16_t rarity)
{
    int16_t Invalid_Realms[NUM_MAGIC_REALMS] = { 0, 0, 0, 0, 0, 0 };
    int16_t Max_Rarity = 0;
    int16_t Spell_Found = 0;
    int16_t Random_Result = 0;
    int16_t Valid_Realm_Count = 0;
    int16_t In_Realm_Index = 0;
    int16_t Added_Rarity = 0;
    int16_t itr;
    int16_t magic_realm = 0;

    Valid_Realm_Count = 0;
    Spell_Found = 0;

    // DNM, because no item powers have mt_Arcane? which wouldn't make sense anyway?
    for(itr = 0; itr < NUM_MAGIC_REALMS; itr++)
    {
        // ¿ ; conflicting condition - will never jump ?
        /* OGBUG  the loop runs 0..5 but tests itr == 6 for Arcane, so Arcane (itr 5) reads spellranks[5], which is the word at s_WIZARD +64h = the alchemy (low byte) and warlord (high byte) retorts: Arcane is a valid realm only for a wizard with Alchemy or Warlord */
        /* HACK */  // bound the spellranks[5] read: build the same word from alchemy / warlord
        if(
            (itr == NUM_MAGIC_REALMS)
            ||
            (((itr < NUM_MAGIC_TYPES) ? _players[player_idx].spellranks[itr] : (int16_t)(((uint16_t)(uint8_t)_players[player_idx].warlord << 8) | (uint16_t)(uint8_t)_players[player_idx].alchemy)) > 0)
        )
        {
            Valid_Realm_Count++;
            Invalid_Realms[itr] = ST_FALSE;
        }
        else
        {
            Invalid_Realms[itr] = ST_TRUE;
        }
    }

    while((Valid_Realm_Count > 0) && (Spell_Found == ST_FALSE))
    {
        Random_Result = Random(Valid_Realm_Count);  // {0,1,2,3,4,5,6}

        itr = 0;
        magic_realm = 0;
        while(Random_Result != itr)
        {
            if(Invalid_Realms[magic_realm] == ST_FALSE) { itr++; }
            magic_realm++;
        }

        magic_realm--;

        if(magic_realm == sbr_Arcane)  /* _Arcane ... enum Realm_Byte*/
        {
            Max_Rarity = 3;
        }
        else if(_players[player_idx].spellranks[magic_realm] == 1)
        {
            Max_Rarity = 2;
        }
        else if(_players[player_idx].spellranks[magic_realm] == 2)
        {
            Max_Rarity = 3;
        }
        else
        {
            Max_Rarity = 4;
        }

        for(Added_Rarity = 0; ((Added_Rarity < 4) && (Spell_Found == ST_FALSE)); Added_Rarity++)
        {
            Random_Result = (Random(10) - 1);

            for(itr = 0; ((itr < 10) && (Spell_Found == ST_FALSE)); itr++)
            {
                if(magic_realm == sbr_Arcane)  /* _Arcane */
                {
                    In_Realm_Index = (Random(11) - 1);
                }
                else
                {
                    In_Realm_Index = (((Random_Result + itr) % 10) + ((((rarity + Added_Rarity) - 1) % Max_Rarity) * 10));
                }

                if(_players[player_idx].spells_list[((magic_realm * NUM_SPELLS_PER_MAGIC_REALM) + In_Realm_Index)] != sls_Known)
                {
                    Spell_Found = ST_TRUE;
                    In_Realm_Index = (((magic_realm * 40) + In_Realm_Index) + 1);
                }

            }

        }

        /* OGBUG  the realm just tried is written VALID (0, not 1) while Valid_Realm_Count drops by 1: an exhausted realm stays pickable and the highest-numbered valid realm becomes unreachable, so a treasure spell can fail while a realm still has spells */
        Invalid_Realms[magic_realm] = ST_FALSE;
        Valid_Realm_Count--;
    }

    if(Spell_Found == ST_FALSE) { In_Realm_Index = 0; }

    // @@Done:
    return In_Realm_Index;
}

// WZD o128p04
/*
player_idx is listen_player
*/
int16_t Calc_Spell_Value(int16_t player_idx, int16_t spell_idx)
{
    int16_t spell_realm_idx = 0;
    int16_t spell_value = 0;
    int16_t magic_realm = 0;

    spell_value = spell_data_table[spell_idx].research_cost;

    magic_realm = spell_data_table[spell_idx].magic_realm;

    spell_realm_idx = ((spell_idx - 1) / NUM_SPELLS_PER_MAGIC_REALM);  // ¿ thinks it's getting spell_num, rather than spell_idx ?

    if(
        (
            (magic_realm != sbr_Arcane)
            &&
            (_players[player_idx].spellranks[magic_realm] == 0)
        )
        ||
        (
            (magic_realm != sbr_Arcane)
            &&
            (_players[player_idx].spellranks[magic_realm] == 1)
            &&
            (spell_realm_idx >= (2 * NUM_SPELLS_PER_MAGIC_RARITY))
        )
        ||
        (
            (magic_realm != sbr_Arcane)
            &&
            (_players[player_idx].spellranks[magic_realm] == 2)
            &&
            (spell_realm_idx >= (3 * NUM_SPELLS_PER_MAGIC_RARITY))
        )
    )
    {

        spell_value = ST_UNDEFINED;

    }
    else
    {

        if(_players[player_idx].spells_list[((magic_realm * NUM_SPELLS_PER_MAGIC_REALM) + spell_realm_idx)] == sls_Known)
        {

            spell_value = 0;

        }
        else
        {

            if(_players[player_idx].spells_list[((magic_realm * NUM_SPELLS_PER_MAGIC_REALM) + spell_realm_idx)] == sls_Researchable)
            {

                spell_value -= (spell_value / 10);  // - 10%

            }

            if(_players[player_idx].spells_list[((magic_realm * NUM_SPELLS_PER_MAGIC_REALM) + spell_realm_idx)] == sls_Unknown)
            {

                spell_value += (spell_value / 2);  // + 50%

            }

        }

    }

    return spell_value;

}


// WZD o128p05
int16_t Get_Differential_Spell_List(int16_t player1, int16_t player2, int16_t min_value, uint8_t spell_list[])
{
    // uint8_t candidate_list[60] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    /* HACK */  uint8_t candidate_list[NUM_SPELLS] = { 0 };  /* the OG's 60 bytes (bp-48h) can overflow; see the OGBUG at the write below. NUM_SPELLS keeps every candidate inside the array. */
    int16_t candidate_idx = 0;
    int16_t spell_realm_idx = 0;
    int16_t spell_idx = 0;
    int16_t spell_count = 0;
    int16_t spell_value = 0;
    int16_t itr = 0;
    int16_t magic_realm = 0;
    int16_t candidate_count = 0;

    for(itr = 0; itr < 10; itr++)
    {

        spell_list[itr] = 0;

    }

// create a list of spells that are in a realm that both
// wizards have at least one book of, and are known by
// the second wizard but not the first

    candidate_count = 0;

    // spl_Detect_Magic        = 206,
    for(itr = spl_Earth_To_Mud; itr < spl_Spell_Of_Return; itr++)
    {

        magic_realm = spell_data_table[itr].magic_realm;

        spell_realm_idx = ((itr - 1) % NUM_SPELLS_PER_MAGIC_REALM);  // spell indices start at 1, the places in spells_list[] at 0

        if(((magic_realm != sbr_Arcane) && ((_players[player1].spellranks[magic_realm] == 0) || (_players[player2].spellranks[magic_realm] == 0))))
        {

            itr += (NUM_SPELLS_PER_MAGIC_REALM - 1);

        }
        else
        {

            if(
                (_players[player2].spells_list[((magic_realm * NUM_SPELLS_PER_MAGIC_REALM) + spell_realm_idx)] == sls_Known)
                &&
                (_players[player1].spells_list[((magic_realm * NUM_SPELLS_PER_MAGIC_REALM) + spell_realm_idx)] != sls_Known)
            )
            {

                /* OGBUG: stack overflow -- candidate_list holds 60 spells, but nothing stops this loop at 60, and the second wizard can know many more spells
                   than that which the first does not. Candidates 61 to 70 land in the other locals; those are set again before they are used, but
                   Random(candidate_count) can later pick one of those places and zero it. The 72nd copies the low byte of itr into its high byte, which
                   either ends the loop or, for a spell index of 128 or more, makes itr negative so the loop runs on through memory before
                   spell_data_table[]. Any more overwrite the saved BP and the return address. */
                candidate_list[candidate_count] = (uint8_t)itr;

                candidate_count++;

            }

        }

    }

    spell_count = 0;

    if(candidate_count > 0)
    {

        for(itr = 0; ((itr < 100) && (spell_count < 10)); itr++)
        {

            candidate_idx = (Random(candidate_count) - 1);

            spell_idx = candidate_list[candidate_idx];

            candidate_list[candidate_idx] = 0;
            
            if(spell_idx != spl_NONE)
            {

                spell_value = Calc_Spell_Value(player1, spell_idx);

                if(spell_value >= min_value)
                {

                    /* OGBUG: dead store -- magic_realm and spell_realm_idx are computed here and not read again before the function returns; the spell_idx use itself is right; */
                    magic_realm = spell_data_table[spell_idx].magic_realm;

                    spell_realm_idx = ((spell_idx - 1) % NUM_SPELLS_PER_MAGIC_REALM);  // ¿ thinks it's getting spell_num, rather than spell_idx ?

                    spell_list[spell_count] = (uint8_t)spell_idx;

                    spell_count++;

                }

            }

        }

    }

    return spell_count;

}

// WZD o128p06
/*

*/
void Change_Relations_For_Bad_City_Spell(int16_t player_idx, int16_t spell_idx, int16_t city_idx)
{
    int16_t sw_spell_idx = 0;

    sw_spell_idx = spell_idx;

    switch(sw_spell_idx)
    {

        case spl_Earthquake:  // 0x1A  26
        {
            Change_Relations(-9, player_idx, _CITIES[city_idx].owner_idx, 13, city_idx, spell_idx);
        } break;

        case spl_Corruption:  // 0x55  85
        {
            Change_Relations(-25, player_idx, _CITIES[city_idx].owner_idx, 13, city_idx, spell_idx);
        } break;

        case spl_Raise_Volcano:  // 0x62  98
        {
            Change_Relations(-50, player_idx, _CITIES[city_idx].owner_idx, 13, city_idx, spell_idx);

        } break;

        case spl_Chaos_Rift:  // 0x6E  110
        {
            Change_Relations(-5, player_idx, _CITIES[city_idx].owner_idx, 13, city_idx, spell_idx);

        } break;

        case spl_Call_The_Void:  // 0x77  119
        {
            Change_Relations(-20, player_idx, _CITIES[city_idx].owner_idx, 13, city_idx, spell_idx);

        } break;

        case spl_Evil_Presence:  // 0xB7  183
        {
            Change_Relations(-5, player_idx, _CITIES[city_idx].owner_idx, 13, city_idx, spell_idx);

        } break;

        case spl_Famine:  // 0xBD  189
        {
            Change_Relations(-5, player_idx, _CITIES[city_idx].owner_idx, 13, city_idx, spell_idx);

        } break;

        case spl_Cursed_Lands:  // 0xBE  190
        {
            Change_Relations(-5, player_idx, _CITIES[city_idx].owner_idx, 13, city_idx, spell_idx);

        } break;

        case spl_Pestilence:  // 0xC4  196
        {
            Change_Relations(-8, player_idx, _CITIES[city_idx].owner_idx, 13, city_idx, spell_idx);
            
        } break;

    }

}

// WZD o128p07
/*
; initiates a diplomatic reaction towards the specified
; player for the selected global spell from every other
; wizard
;
; WARNING: the per-turn divisors make the action values
; very small or even zero
*/
/*
spl_Spell_Of_Mastery    - 50  10
spl_Eternal_Night       - 12  12
spl_Evil_Omens          - 20  12
spl_Zombie_Mastery      - 14  12
spl_Aura_Of_Majesty     + 10   0
spl_Wind_Mastery        -  4  12
spl_Suppress_Magic      - 25  12
spl_Time_Stop              0  12
spl_Natures_Awareness       0  12
spl_Natures_Wrath       - 20  12
spl_Herb_Mastery           0  12
spl_Chaos_Surge         - 10  12
spl_Doom_Mastery        -  8  12
spl_Great_Wasting       - 20  12
spl_Meteor_Storms        - 15  12
spl_Armageddon          - 25  12
spl_Tranquility         - 20  12
spl_Life_Force          - 20  12
spl_Crusade             - 10  12
spl_Just_Cause             0  12
spl_Holy_Arms           -  5  12

*/
/*
    updates diplomatic relations for all other wizards, with the caster of the overland enchantment, based on which spell is being cast

XREF:
    Start_Overland_Spell()
    Cast_Spell_Overland()
    WIZ_ProcessGlobals()


*/
void Change_Relations_For_Enchantments(int16_t player_idx, int16_t spell_idx, int16_t divisor)
{
    int16_t itr_players = 0;

    for(itr_players = 0; itr_players < _num_players; itr_players++)
    {

        if(itr_players != player_idx)
        {

            if(spell_idx == spl_Spell_Of_Mastery) { Change_Relations((-50 / divisor), player_idx, itr_players, 10, 0, spell_idx); }

            if(spell_idx == spl_Eternal_Night) { Change_Relations((-12 / divisor), player_idx, itr_players, 12, 0, spell_idx); }

            if(
                (spell_idx == spl_Evil_Omens)
                &&
                (
                    (_players[itr_players].spellranks[sbr_Life] > 0)
                    ||
                    (_players[itr_players].spellranks[sbr_Nature] > 0)
                )
            )
            {
                Change_Relations((-20 / divisor), player_idx, itr_players, 12, 0, spell_idx);
            }

            if(spell_idx == spl_Zombie_Mastery) { Change_Relations((-14 / divisor), player_idx, itr_players, 12, 0, spell_idx); }

            if(spell_idx == spl_Aura_Of_Majesty) { Change_Relations((10 / divisor), player_idx, itr_players, 0, 0, spell_idx); }

            if(spell_idx == spl_Wind_Mastery) { Change_Relations((-4 / divisor), player_idx, itr_players, 12, 0, spell_idx); }

            if(spell_idx == spl_Suppress_Magic) { Change_Relations((-4 / divisor), player_idx, itr_players, 12, 0, spell_idx); }

            if(spell_idx == spl_Time_Stop) { Change_Relations((0 / divisor), player_idx, itr_players, 12, 0, spell_idx); }

            if(spell_idx == spl_Natures_Awareness) { Change_Relations((0 / divisor), player_idx, itr_players, 12, 0, spell_idx); }

            if(
                (spell_idx == spl_Natures_Wrath)
                &&
                (
                    (_players[itr_players].spellranks[sbr_Chaos] > 0)
                    ||
                    (_players[itr_players].spellranks[sbr_Death] > 0)
                )
            )
            {
                Change_Relations((-20 / divisor), player_idx, itr_players, 12, 0, spell_idx);
            }

            if(spell_idx == spl_Herb_Mastery) { Change_Relations((0 / divisor), player_idx, itr_players, 12, 0, spell_idx); }

            if((spell_idx == spl_Chaos_Surge) && (_players[itr_players].spellranks[sbr_Chaos] == 0))
            {
                Change_Relations((-10 / divisor), player_idx, itr_players, 12, 0, spell_idx);
            }

            if(spell_idx == spl_Doom_Mastery) { Change_Relations((-8 / divisor), player_idx, itr_players, 12, 0, spell_idx); }

            if(spell_idx == spl_Great_Wasting) { Change_Relations((-20 / divisor), player_idx, itr_players, 12, 0, spell_idx); }

            if(spell_idx == spl_Meteor_Storms) { Change_Relations((-15 / divisor), player_idx, itr_players, 12, 0, spell_idx); }

            if(spell_idx == spl_Armageddon) { Change_Relations((-25 / divisor), player_idx, itr_players, 12, 0, spell_idx); }

            if((spell_idx == spl_Tranquility) && (_players[itr_players].spellranks[sbr_Chaos] > 0))
            {
                Change_Relations((-20 / divisor), player_idx, itr_players, 12, 0, spell_idx);
            }

            if((spell_idx == spl_Life_Force) && (_players[itr_players].spellranks[sbr_Death] > 0))
            {
                Change_Relations((-20 / divisor), player_idx, itr_players, 12, 0, spell_idx);
            }

            if(spell_idx == spl_Crusade) { Change_Relations((-10 / divisor), player_idx, itr_players, 12, 0, spell_idx); }

            if(spell_idx == spl_Just_Cause) { Change_Relations((0 / divisor), player_idx, itr_players, 12, 0, spell_idx); }

            if(spell_idx == spl_Holy_Arms) { Change_Relations((-5 / divisor), player_idx, itr_players, 12, 0, spell_idx); }

        }

    }

}


// WZD o128p08
/**
 * @brief Sorts a player's available research candidates by estimated completion speed.
 *
 * Computes an effective research income for each magic realm using the player's
 * current research point allocation and per-realm research bonus, then reorders
 * the populated prefix of @c _players[player_idx].research_spells so spells with
 * the lowest estimated research time appear first.
 *
 * The comparison uses each spell's research cost divided by the derived realm
 * research income. If a realm has no computed income, the raw research cost is
 * used instead. The implementation performs an insertion sort over the first
 * @p count entries in the player's research list.
 *
 * @param player_idx Index of the player whose @c research_spells array is sorted.
 * @param count Number of populated entries at the start of the research list to
 *              include in the sort.
 *
 * @note This function updates global player state in place and does not return a
 *       value.
 */
void Sort_Research_List(int16_t player_idx, int16_t count)
{
    int16_t realm_research_incomes[NUM_MAGIC_REALMS] = { 0, 0, 0, 0, 0, 0 };
    int16_t cost2 = 0;
    int16_t cost1 = 0;
    int16_t research_idx2 = 0;
    int16_t spell_idx2 = 0;
    int16_t research_points = 0;
    int16_t research_bonus_percentage = 0;
    int16_t itr = 0;
    int16_t research_idx1 = 0;
    int16_t spell_idx1 = 0;  // DNE in Dasm

    Update_Players_Magic_Power();

    Player_Magic_Power_Distribution(&research_bonus_percentage, &research_bonus_percentage, &research_points, player_idx);

    // ~== Build_Spellbook()
    for(itr = 0; itr < NUM_MAGIC_REALMS; itr++)
    {
        /* OGBUG: research bonus calculated using an arbitrary spell of the realm, which won't always include all relevant bonuses, and may also add wrong ones */
        research_bonus_percentage = Player_Spell_Research_Bonus(player_idx, ((itr * NUM_SPELLS_PER_MAGIC_REALM) + 1));
        realm_research_incomes[itr] = research_points + ((research_points * research_bonus_percentage) / 100);
    }

    for(research_idx2 = 1; research_idx2 < count; research_idx2++)
    {
        spell_idx2 = _players[player_idx].research_spells[research_idx2];
        research_idx1 = (research_idx2 - 1);
        spell_idx1 = _players[player_idx].research_spells[research_idx1];  // DNE in Dasm
        if(realm_research_incomes[spell_data_table[spell_idx1].magic_realm] == 0) { cost1 = spell_data_table[spell_idx1].research_cost; }
        else { cost1 = (spell_data_table[spell_idx1].research_cost / realm_research_incomes[spell_data_table[spell_idx1].magic_realm]); }
        if(realm_research_incomes[spell_data_table[spell_idx2].magic_realm] == 0) { cost2 = spell_data_table[spell_idx2].research_cost; }
        else { cost2 = (spell_data_table[spell_idx2].research_cost / realm_research_incomes[spell_data_table[spell_idx2].magic_realm]); }

        while((research_idx1 > -1) && (cost1 > cost2))
        {
            _players[player_idx].research_spells[(research_idx1 + 1)] = _players[player_idx].research_spells[research_idx1];
            research_idx1--;
            if(research_idx1 > -1)
            {
                spell_idx1 = _players[player_idx].research_spells[research_idx1];  // DNE in Dasm
                if(realm_research_incomes[spell_data_table[spell_idx1].magic_realm] == 0) { cost1 = spell_data_table[spell_idx1].research_cost; }
                else { cost1 = (spell_data_table[spell_idx1].research_cost / realm_research_incomes[spell_data_table[spell_idx1].magic_realm]); }
            }
        }
        _players[player_idx].research_spells[(research_idx1 + 1)] = spell_idx2;
    }

}

// WZD o128p09
/*
awards the selected wizard a spellbook of the
specified realm, adding knowable spells as necessary,
and ensuring that they have research candidates if
possible

OGBUG  the spells-per-book table disagrees with the new-game library (Init_Spell_Libraries()'s limits per book count) in three cells, so a wizard who gains a book can end up with a
       different library than one who started with that many books: [1][3], the 2nd book, makes a very rare spell knowable where a 2-book wizard has none; [9][2], the 10th
       book, makes 2 rare spells knowable where the new game adds 1; and [9][3] makes 1 very rare spell knowable where the new game adds 3
OGBUG  at 11 or more books the row is read past the end of the table, into the return address and the arguments (the OGBUG at the existing_books test): with 11 books the grants
       decrement the return address and the player_idx / magic_realm arguments, so the book can go to another realm, and with 12 or more they decrement the caller's frame

book_spell_table[existing_books] is the number of common, uncommon, rare and very rare spells the next book makes knowable.
*/
void Give_Player_Spellbook(int16_t player_idx, int16_t magic_realm)
{
    int16_t realm_spells[10] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t book_spell_table[10][4] = {
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 }
    };
    int16_t random_realm_spell = 0;
    int16_t existing_books = 0;
    int16_t rarity_spell_idx = 0;
    int16_t realm_spell_count = 0;
    int16_t itr = 0;
    /* HACK */  int16_t oob_book_spells[4] = { 0, 0, 0, 0 };  /* CLAUDE */  /* stand-in for the rows past book_spell_table[9] */
    /* HACK */  int16_t * book_spells_row = 0;  /* CLAUDE */

    book_spell_table[0][0] = 3;
    book_spell_table[0][1] = 1;
    book_spell_table[0][2] = 0;
    book_spell_table[0][3] = 0;
    book_spell_table[1][0] = 2;
    book_spell_table[1][1] = 1;
    book_spell_table[1][2] = 1;
    book_spell_table[1][3] = 1;  /* OGBUG: the new-game library has no very rare spell at 2 books (see the header) */
    book_spell_table[2][0] = 1;
    book_spell_table[2][1] = 1;
    book_spell_table[2][2] = 1;
    book_spell_table[2][3] = 1;
    book_spell_table[3][0] = 1;
    book_spell_table[3][1] = 1;
    book_spell_table[3][2] = 1;
    book_spell_table[3][3] = 1;
    book_spell_table[4][0] = 1;
    book_spell_table[4][1] = 1;
    book_spell_table[4][2] = 1;
    book_spell_table[4][3] = 1;
    book_spell_table[5][0] = 1;
    book_spell_table[5][1] = 1;
    book_spell_table[5][2] = 1;
    book_spell_table[5][3] = 1;
    book_spell_table[6][0] = 1;
    book_spell_table[6][1] = 2;
    book_spell_table[6][2] = 1;
    book_spell_table[6][3] = 1;
    book_spell_table[7][0] = 0;
    book_spell_table[7][1] = 2;
    book_spell_table[7][2] = 1;
    book_spell_table[7][3] = 1;
    book_spell_table[8][0] = 0;
    book_spell_table[8][1] = 0;
    book_spell_table[8][2] = 2;
    book_spell_table[8][3] = 1;
    book_spell_table[9][0] = 0;
    book_spell_table[9][1] = 0;
    book_spell_table[9][2] = 2;  /* OGBUG: the new-game library adds 1 rare spell at 10 books (see the header) */
    book_spell_table[9][3] = 1;  /* OGBUG: the new-game library adds 3 very rare spells at 10 books (see the header) */

    existing_books = _players[player_idx].spellranks[magic_realm];

    /* OGBUG  the grants are skipped only when existing_books == 10; at 11+ books book_spell_table[existing_books] is past the 10-row table: row 11 is the return IP / CS and the player_idx / magic_realm arguments, so each grant there decrements one of them (later grants go to another realm's slots, the book to another realm, and the function returns through the changed segment), and rows 12+ are the caller's frame */
    if(existing_books != 10)
    {
        /* HACK */  /* CLAUDE */  /* OG: book_spell_table[existing_books] with no bound; rows 10+ are the locals, the return address and the arguments, so ReMoM uses a stand-in row: the return IP / CS as large garbage counts, then copies of player_idx and magic_realm */
        if(existing_books < 10)
        {
            book_spells_row = &book_spell_table[existing_books][0];
        }
        else
        {
            oob_book_spells[0] = Stack_Garbage_Range(0, INT16_MAX);
            oob_book_spells[1] = Stack_Garbage_Range(0, INT16_MAX);
            oob_book_spells[2] = player_idx;
            oob_book_spells[3] = magic_realm;
            book_spells_row = &oob_book_spells[0];
        }
        for(itr = 0; itr < 4; itr++)
        {
            realm_spell_count = 0;
            
            for(rarity_spell_idx = 0; rarity_spell_idx < NUM_SPELLS_PER_MAGIC_RARITY; rarity_spell_idx++)
            {
                if(_players[player_idx].spells_list[((magic_realm * NUM_SPELLS_PER_MAGIC_REALM) + (itr * NUM_SPELLS_PER_MAGIC_RARITY) + rarity_spell_idx)] == sls_Unknown)
                {
                    realm_spells[realm_spell_count] = ((itr * NUM_SPELLS_PER_MAGIC_RARITY) + rarity_spell_idx);
                    realm_spell_count++;
                }
            }

            while(
                (realm_spell_count > 0)
                &&
                // (book_spell_table[existing_books][itr] > 0)
                (book_spells_row[itr] > 0)  /* HACK */
            )
            {
                random_realm_spell = (Random(realm_spell_count) - 1);

                _players[player_idx].spells_list[((magic_realm * NUM_SPELLS_PER_MAGIC_REALM) + realm_spells[random_realm_spell])] = sls_Knowable;

                Delete_Structure_Near(random_realm_spell, (uint8_t *)&realm_spells[0], sizeof(realm_spells[0]), realm_spell_count);

                realm_spell_count--;

                // book_spell_table[existing_books][itr]--;
                book_spells_row[itr]--;  /* HACK */
            }
        }
    }

    _players[player_idx].spellranks[magic_realm]++;

    Update_Research_List(player_idx);

}


// WZD o128p10
/*
Gives the player the spells Enchant Item and Create Artifact.
OGBUG: dead code -- no caller
*/
void Player_Gets_Item_Spells(int16_t player_idx)
{
    Player_Gets_Spell(player_idx, spl_Enchant_Item, 0);
    Player_Gets_Spell(player_idx, spl_Create_Artifact, 0);
}


// WZD o128p11
int16_t Plunder_Spells(int16_t winner_idx, int16_t loser_idx)
{
    uint8_t spell_list[60] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t spell_list_idx = 0;
    SAMB_ptr new_spell_img = 0;
    // char p_spell_name;
    /* HACK */  char p_spell_name[LEN_SPELLDAT_NAME] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };  /* OG: the uninitialised 1-byte local above (bp-0Dh), whose value is used as the destination address (see the OGBUG at the switch); */
    int16_t awarded_spells[3] = { 0, 0, 0 };
    int16_t spell_idx = 0;
    int16_t spell_count = 0;
    int16_t awarded_count = 0;
    if(winner_idx == NEUTRAL_PLAYER_IDX || loser_idx == NEUTRAL_PLAYER_IDX)
    {
        return 0;
    }
    spell_count = Get_Differential_Spell_List(winner_idx, loser_idx, 0, &spell_list[0]);
    for(awarded_count = 0; awarded_count < spell_count && awarded_count < 2;)
    {
        spell_list_idx = (Random(spell_count) - 1);
        spell_idx = spell_list[spell_list_idx];
        if(spell_idx != spl_NONE)
        {
            /* OGBUG  New_Research 0: if this is the winner's research spell, researching_spell_idx is left negative with no prompt to choose a new one (see Player_Gets_Spell) */
            Player_Gets_Spell(winner_idx, spell_idx, 0);
            spell_list[spell_list_idx] = spl_NONE;
            awarded_spells[awarded_count] = spell_idx;
            awarded_count++;
        }
    }
    if(winner_idx == 0)
    {
        Allocate_Reduced_Map_2();
        Full_Draw_Main_Screen();
        Copy_On_To_Off();
        Copy_Off_To_Back();
        /* OGBUG  each spell name is far_strcpy'd to 0000:(cbw of the uninitialised byte at bp-0Dh), which far_strcpy turns into DS:that offset (DS:0000..007F or DS:FF80..FFFF), and strcat then reads the name back from that same near address: the value of p_spell_name is passed where its address was meant, so the start or the end of the data segment is overwritten */
        switch(awarded_count)
        {
            case 0:
                stu_strcpy(GUI_NearMsgString, cnst_ConqSpell_Msg1);  // "You find no new spells in the ruins."
                break;
            case 1:
                stu_strcpy(GUI_NearMsgString, cnst_ConqSpell_Msg2);  // "You found a "
                stu_strcpy(p_spell_name, spell_data_table[awarded_spells[0]].name);
                stu_strcat(GUI_NearMsgString, p_spell_name);
                stu_strcat(GUI_NearMsgString, cnst_ConqSpell_Msg3);  // " spell in the ruins."
                break;
            case 2:
                stu_strcpy(GUI_NearMsgString, cnst_ConqSpell_Msg2);  // "You found a "
                stu_strcpy(p_spell_name, spell_data_table[awarded_spells[0]].name);
                stu_strcat(GUI_NearMsgString, p_spell_name);
                stu_strcat(GUI_NearMsgString, cnst_ConqSpell_Msg4);  // " spell and a "
                stu_strcpy(p_spell_name, spell_data_table[awarded_spells[1]].name);
                stu_strcat(GUI_NearMsgString, p_spell_name);
                stu_strcat(GUI_NearMsgString, cnst_ConqSpell_Msg3);  // " spell in the ruins."
                break;
            case 3:
                stu_strcpy(GUI_NearMsgString, cnst_ConqSpell_Msg2);  // "You found a "
                stu_strcpy(p_spell_name, spell_data_table[awarded_spells[0]].name);
                stu_strcat(GUI_NearMsgString, p_spell_name);
                stu_strcat(GUI_NearMsgString, cnst_ConqSpell_Msg5);  // " spell, a "
                stu_strcpy(p_spell_name, spell_data_table[awarded_spells[1]].name);
                stu_strcat(GUI_NearMsgString, p_spell_name);
                stu_strcat(GUI_NearMsgString, cnst_ConqSpell_Msg4);  // " spell and a "
                stu_strcpy(p_spell_name, spell_data_table[awarded_spells[2]].name);
                stu_strcat(GUI_NearMsgString, p_spell_name);
                stu_strcat(GUI_NearMsgString, cnst_ConqSpell_Msg3);  // " spell in the ruins."
                break;
            default:
                break;
        }
        // SPELLSCR.LBX, 060  "SMLRESCH"    ""
        new_spell_img = Far_Reload_Next(spellscr_lbx_file__ovr128, 60, _screen_seg);
        Notify2(0, 40, 2, GUI_NearMsgString, 0, new_spell_img, 0, 9, 0, 0, 0, 1, 0);
    }
    /* HACK */  /* CLAUDE */  /* no return value in the asm here (AX is whatever the last call left); no caller reads it */
    return 0;
}
