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
 * 1. **Building the candidate pool** — Calls @c Build_Research_List() to generate a list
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
 * @see Build_Research_List(), Sort_Research_List(), Spell_Research_Select(), AI_Spell_Research_Select()
 */
int16_t Player_Research_Spells(int16_t player_idx)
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

    research_list = (int16_t *)Near_Allocate_First(200);
    Build_Research_List(player_idx, &research_list[0]);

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
                if(_players[player_idx].research_spells[itr] == spl_Spell_Of_Mastery)
                {
                    skip_som = ST_TRUE;
                }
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
                Build_Research_List(player_idx, &research_list[0]);
                break;
            }
        }
    }

    /* Re-count active research slots */
    spells_cnt = 0;
    for(itr = 0; itr < spells_max; itr++)
    {
        if(_players[player_idx].research_spells[itr] > spl_NONE)
        {
            spells_cnt++;
        }
    }


    /* If list isn't full and no spells are left in the pool, check if we must add Spell of Mastery */
    if(
        (spells_cnt < spells_max)
        &&
        (m_spell_list_count == 0)
        &&
        (skip_som == ST_FALSE)
    )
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
    if(
        (_players[player_idx].researching_spell_idx == spl_NONE)
        &&
        (spells_cnt > 0)
        &&
        (_turn > 1)
    )
    {
        if(player_idx == HUMAN_PLAYER_IDX)
        {
            Spell_Research_Select();
        }
        else
        {
            AI_Spell_Research_Select(player_idx);
        }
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
 * which is used by @c Player_Research_Spells() as the pool size for random selection.
 *
 * @param player_idx     Index of the player whose available spells are being scanned.
 * @param[out] research_list  Output buffer where collected spell indices (1-indexed) are stored.
 *                            Caller is responsible for allocating sufficient space (recommended
 *                            at least 60 elements to accommodate all possible spells).
 *
 * @note Modifies the global @c m_spell_list_count with the total number of collected spells.
 *       This global is critical for the @c Random() pool in @c Player_Research_Spells().
 * @note Spell indices are stored as @c (realm * NUM_SPELLS_PER_MAGIC_REALM) + (spell_realm_idx + 1),
 *       yielding 1-indexed spell enums suitable for use in @c spell_data_table[].
 * @note The function does not clear the output buffer; it assumes pre-initialization or that
 *       the caller will use only the first @c m_spell_list_count entries.
 * @note Status value @c sls_Knowable indicates spells the player can research based on their
 *       current spellbooks, but which are neither known (@c sls_Known) nor unknown (@c sls_Unknown).
 *
 * @see Player_Research_Spells(), m_spell_list_count, Research_Status
 */
void Build_Research_List(int16_t player_idx, int16_t research_list[])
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
            if((itr_spells / 10) > rarity)
            {
                break;
            }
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
        if(flag == ST_TRUE && (itr_spells == 3 || itr_spells == 8))
        {
            break;
        }
        if(_players[player_idx].spells_list[((sbr_Arcane * NUM_SPELLS_PER_MAGIC_REALM) + itr_spells)] == sls_Knowable)
        {
            research_list[(m_spell_list_count)] = ((sbr_Arcane * NUM_SPELLS_PER_MAGIC_REALM) + (itr_spells + 1));
            m_spell_list_count++;
            flag = ST_TRUE;
        }
    }

}


// WZD o128p03
int16_t WIZ_RollSpellReward(int16_t player_idx, int16_t rarity)
{
    // int16_t Invalid_Realms[NUM_MAGIC_TYPES] = { 0, 0, 0, 0, 0 };
    int16_t Invalid_Realms[NUM_MAGIC_REALMS] = { 0, 0, 0, 0, 0, 0 };  /* CLAUDE */  /* REBUG */  // asm: Invalid_Realms -18h..-0Dh = 6 words
    int16_t Max_Rarity = 0;
    int16_t Spell_Found = 0;
    int16_t Random_Result = 0;
    int16_t Valid_Realm_Count = 0;
    int16_t In_Realm_Index = 0;
    int16_t Added_Rarity = 0;
    int16_t itr;  // _SI_
    int16_t magic_realm = 0;  // _DI_

    Valid_Realm_Count = 0;
    Spell_Found = 0;

    // DNM, because no item powers have mt_Arcane? which wouldn't make sense anyway?
    // for(itr = 0; itr < NUM_MAGIC_TYPES; itr++)
    for(itr = 0; itr < NUM_MAGIC_REALMS; itr++)  /* CLAUDE */  /* REBUG */  // asm: cmp itr, e_NUM_MAGIC_REALMS; jl
    {
        // ¿ ; conflicting condition - will never jump ?
        // if(
        //     (itr == NUM_MAGIC_TYPES)
        //     ||
        //     (_players[player_idx].spellranks[itr] == 0)
        // )
        /* CLAUDE */  /* REBUG */  // asm: cmp itr, e_NUM_MAGIC_REALMS; jz -> valid; cmp spellranks[itr], 0; jle -> invalid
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
            if(Invalid_Realms[magic_realm] == ST_FALSE)
            {
                itr++;
            }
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

            // for(itr = 0; itr < 10; itr++)
            // {
            //     if(Spell_Found == ST_FALSE)
            //     {
            /* CLAUDE */  /* REBUG */  // asm loc_ABEAC: cmp itr, 10; jge; cmp Spell_Found, e_ST_FALSE; jz -> body
            for(itr = 0; ((itr < 10) && (Spell_Found == ST_FALSE)); itr++)
            {
                if(magic_realm == sbr_Arcane)  /* _Arcane */
                {
                    In_Realm_Index = (Random(11) - 1);
                }
                else
                {
                    // TODO(JimBalcomb,20240531): no way this is right - run in through the Struggle-Mode debugger
                    // In_Realm_Index = (((Random_Result + itr) % 10) + ((((rarity + Added_Rarity) - 1) / Max_Rarity) * 10));
                    /* CLAUDE */  /* REBUG */  // asm: idiv [bp+Max_Rarity]; mov ax, dx => remainder
                    In_Realm_Index = (((Random_Result + itr) % 10) + ((((rarity + Added_Rarity) - 1) % Max_Rarity) * 10));
                }

                // if(_players[player_idx].spells_list[((magic_realm * 40) + In_Realm_Index)] == 2)  /* S_Known ... enum Research_Status */
                /* CLAUDE */  /* REBUG */  // asm: cmp spells_list, sls_Known; jz -> skip
                if(_players[player_idx].spells_list[((magic_realm * NUM_SPELLS_PER_MAGIC_REALM) + In_Realm_Index)] != sls_Known)
                {
                    Spell_Found = ST_TRUE;
                    In_Realm_Index = (((magic_realm * 40) + In_Realm_Index) + 1);
                }

            }

        }

        /* OGBUG  the realm just tried is written VALID (0, not 1) while Valid_Realm_Count drops by 1: an exhausted realm stays pickable and the highest-numbered valid realm becomes unreachable, so a treasure spell can fail while a realm still has spells */
        Invalid_Realms[magic_realm] = ST_FALSE;  /* CLAUDE */  /* REBUG */  // asm @@Next_Magic_Realm_Count: mov [word ptr bx], 0
        Valid_Realm_Count--;
    }

    if(Spell_Found == ST_FALSE)
    {
        In_Realm_Index = 0;
    }

    // @@Done:
    return In_Realm_Index;
}

// WZD o128p04
/*
; returns -1 if the spell can't be learned based on the
; wizard's spellbooks; 0 if it's already known; its
; research cost if its knowable; 90% of that if it's
; already researchable; or 150% of it is not knowable,
; but learnable
*/
/*
player_idx is listen_player

*/
int16_t Calc_Spell_Value(int16_t player_idx, int16_t spell_idx)
{
    int16_t spell_realm_idx = 0;
    int16_t spell_value = 0;  // _SI_
    int16_t magic_realm = 0;  // _CX_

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
    /* ¿ BUGBUG  6 * 10 ? */
    // uint8_t candidate_list[60] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    /* HACK */  uint8_t candidate_list[NUM_SPELLS] = { 0 };  /* CLAUDE */  /* OG: 60 bytes at bp-48h, followed by candidate_idx, spell_realm_idx, spell_idx, spell_count, spell_value, itr and the saved BP / return address; sized so a 61st+ candidate stays inside the array */
    int16_t candidate_idx = 0;
    int16_t spell_realm_idx = 0;
    int16_t spell_idx = 0;
    int16_t spell_count = 0;
    int16_t spell_value = 0;
    int16_t itr = 0;
    int16_t magic_realm = 0;  // _SI_
    int16_t candidate_count = 0;  // _DI_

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

        // spell_realm_idx = ((itr - 1) / NUM_SPELLS_PER_MAGIC_REALM);  // ¿ thinks it's getting spell_num, rather than spell_idx ?
        spell_realm_idx = ((itr - 1) % NUM_SPELLS_PER_MAGIC_REALM);  /* CLAUDE */  /* REBUG */  /* asm: idiv, keeps DX (the remainder) */

        if(
            (
                (magic_realm != sbr_Arcane)
                &&
                (
                    (_players[player1].spellranks[magic_realm] == 0)
                    ||
                    (_players[player2].spellranks[magic_realm] == 0)
                )
            )
        )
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

                /* OGBUG  candidate_list has 60 bytes and no bound: candidates 61 .. 70 land in the other locals (rewritten before use, but Random(candidate_count) can later pick and zero one of them), the 72nd sets the high byte of itr to its low byte (ending the loop, or making itr negative for a spell index of 128+ so the loop runs on through spell_data_table[] before the start), and later ones overwrite the saved BP and return address */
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

                    // BUGBUG  dead code  ...or, should get spell_num, not use spell_idx?
                    /* OGBUG: dead store -- magic_realm and spell_realm_idx are computed here and not read again before the function returns; the spell_idx use itself is right (the remainder REBUG below) */
                    magic_realm = spell_data_table[spell_idx].magic_realm;

                    // spell_realm_idx = ((spell_idx - 1) / NUM_SPELLS_PER_MAGIC_REALM);  // ¿ thinks it's getting spell_num, rather than spell_idx ?
                    spell_realm_idx = ((spell_idx - 1) % NUM_SPELLS_PER_MAGIC_REALM);  /* CLAUDE */  /* REBUG */  /* asm: idiv, keeps DX (the remainder) */

                    spell_list[spell_count] = (uint8_t)spell_idx;

                    spell_count++;

                }

            }

        }

    }

    return spell_count;

}

// WZD o128p06
// drake178: sub_AC19E()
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
// drake178: WIZ_GE_Diplomacy()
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
    Cast_Spell_Overland_Do()
    Cast_Spell_Overland()
    WIZ_ProcessGlobals()


*/
void Change_Relations_For_Enchantments(int16_t player_idx, int16_t spell_idx, int16_t divisor)
{
    int16_t itr_players = 0;  // _DI_

    for(itr_players = 0; itr_players < _num_players; itr_players++)
    {

        if(itr_players != player_idx)
        {

            if(spell_idx == spl_Spell_Of_Mastery)
            {
                Change_Relations((-50 / divisor), player_idx, itr_players, 10, 0, spell_idx);
            }

            if(spell_idx == spl_Eternal_Night)
            {
                Change_Relations((-12 / divisor), player_idx, itr_players, 12, 0, spell_idx);
            }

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

            if(spell_idx == spl_Zombie_Mastery)
            {
                Change_Relations((-14 / divisor), player_idx, itr_players, 12, 0, spell_idx);
            }

            if(spell_idx == spl_Aura_Of_Majesty)
            {
                Change_Relations((10 / divisor), player_idx, itr_players, 0, 0, spell_idx);
            }

            if(spell_idx == spl_Wind_Mastery)
            {
                Change_Relations((-4 / divisor), player_idx, itr_players, 12, 0, spell_idx);
            }

            if(spell_idx == spl_Suppress_Magic)
            {
                Change_Relations((-4 / divisor), player_idx, itr_players, 12, 0, spell_idx);
            }

            if(spell_idx == spl_Time_Stop)
            {
                Change_Relations((0 / divisor), player_idx, itr_players, 12, 0, spell_idx);
            }

            if(spell_idx == spl_Natures_Awareness)
            {
                Change_Relations((0 / divisor), player_idx, itr_players, 12, 0, spell_idx);
            }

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

            if(spell_idx == spl_Herb_Mastery)
            {
                Change_Relations((0 / divisor), player_idx, itr_players, 12, 0, spell_idx);
            }

            if(
                (spell_idx == spl_Chaos_Surge)
                &&
                (_players[itr_players].spellranks[sbr_Chaos] == 0)
            )
            {
                Change_Relations((-10 / divisor), player_idx, itr_players, 12, 0, spell_idx);
            }

            if(spell_idx == spl_Doom_Mastery)
            {
                Change_Relations((-8 / divisor), player_idx, itr_players, 12, 0, spell_idx);
            }

            if(spell_idx == spl_Great_Wasting)
            {
                Change_Relations((-20 / divisor), player_idx, itr_players, 12, 0, spell_idx);
            }

            if(spell_idx == spl_Meteor_Storms)
            {
                Change_Relations((-15 / divisor), player_idx, itr_players, 12, 0, spell_idx);
            }

            if(spell_idx == spl_Armageddon)
            {
                Change_Relations((-25 / divisor), player_idx, itr_players, 12, 0, spell_idx);
            }

            if(
                (spell_idx == spl_Tranquility)
                &&
                (_players[itr_players].spellranks[sbr_Chaos] > 0)
            )
            {
                Change_Relations((-20 / divisor), player_idx, itr_players, 12, 0, spell_idx);
            }

            if(
                (spell_idx == spl_Life_Force)
                &&
                (_players[itr_players].spellranks[sbr_Death] > 0)
            )
            {
                Change_Relations((-20 / divisor), player_idx, itr_players, 12, 0, spell_idx);
            }

            if(spell_idx == spl_Crusade)
            {
                Change_Relations((-10 / divisor), player_idx, itr_players, 12, 0, spell_idx);
            }

            if(spell_idx == spl_Just_Cause)
            {
                Change_Relations((0 / divisor), player_idx, itr_players, 12, 0, spell_idx);
            }

            if(spell_idx == spl_Holy_Arms)
            {
                Change_Relations((-5 / divisor), player_idx, itr_players, 12, 0, spell_idx);
            }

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

    Players_Update_Magic_Power();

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
        if(realm_research_incomes[spell_data_table[spell_idx1].magic_realm] == 0)
        {
            cost1 = spell_data_table[spell_idx1].research_cost;
        }
        else
        {
            cost1 = (spell_data_table[spell_idx1].research_cost / realm_research_incomes[spell_data_table[spell_idx1].magic_realm]);
        }
        if(realm_research_incomes[spell_data_table[spell_idx2].magic_realm] == 0)
        {
            cost2 = spell_data_table[spell_idx2].research_cost;
        }
        else
        {
            cost2 = (spell_data_table[spell_idx2].research_cost / realm_research_incomes[spell_data_table[spell_idx2].magic_realm]);
        }

        while((research_idx1 > -1) && (cost1 > cost2))
        {
            _players[player_idx].research_spells[(research_idx1 + 1)] = _players[player_idx].research_spells[research_idx1];
            research_idx1--;
            if(research_idx1 > -1)
            {
                spell_idx1 = _players[player_idx].research_spells[research_idx1];  // DNE in Dasm
                if(realm_research_incomes[spell_data_table[spell_idx1].magic_realm] == 0)
                {
                    cost1 = spell_data_table[spell_idx1].research_cost;
                }
                else
                {
                    cost1 = (spell_data_table[spell_idx1].research_cost / realm_research_incomes[spell_data_table[spell_idx1].magic_realm]);
                }
            }
        }
        _players[player_idx].research_spells[(research_idx1 + 1)] = spell_idx2;
    }

}

// WZD o128p09
// drake178: WIZ_AddSpellbook()
/*
awards the selected wizard a spellbook of the
specified realm, adding knowable spells as necessary,
and ensuring that they have research candidates if
possible

CLAUDE: the 11- and 12-book BUGs below are the OGBUG at the existing_books test in the body (rows 11+ run past the table into the return address, the arguments and the caller's frame); the 'outdated table' BUG is the ¿ should be ? notes on rows 1 and 9
BUG: contains an outdated rarity per book table
BUG: if called with 11 books and missing very rare
 spells, the book the book is converted to a
 different realm instead
BUG: if called with 12 books and missing spells,
 memory corruption occurs and the effect is undefined

00000000 struc PerBook_Spells ; (sizeof=0x8, standard type)
00000000 Common dw ?
00000002 Uncommon dw ?
00000004 Rare dw ?
00000006 Very_Rare dw ?
00000008 ends PerBook_Spells

*/
void WIZ_AddSpellRank(int16_t player_idx, int16_t magic_realm)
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
    int16_t realm_spell_count = 0;  // _SI_
    int16_t itr = 0;  // _DI_
    /* HACK */  int16_t oob_book_spells[4] = { 0, 0, 0, 0 };  /* CLAUDE */  /* stand-in for the rows past book_spell_table[9] */
    /* HACK */  int16_t * book_spells_row = 0;  /* CLAUDE */

    book_spell_table[0][0] = 3;
    book_spell_table[0][1] = 1;
    book_spell_table[0][2] = 0;
    book_spell_table[0][3] = 0;
    book_spell_table[1][0] = 2;
    book_spell_table[1][1] = 1;
    book_spell_table[1][2] = 1;
    book_spell_table[1][3] = 1;  // ¿ ; BUG: should be 0 ?  /* CLAUDE: asm: mov [bp+Book_Spell_Table...], 1 -- the code is as the asm has it; nothing in the code says which value the designers meant, so this stays a question, not an OGBUG */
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
    book_spell_table[9][2] = 2;  // ¿ ; BUG: should be 1 ?  /* CLAUDE: asm: mov [bp+Book_Spell_Table...], 2 -- the code is as the asm has it; nothing in the code says which value the designers meant, so this stays a question, not an OGBUG */
    book_spell_table[9][3] = 1;  // ¿ ; BUG: should be 3 ?  /* CLAUDE: asm: mov [bp+Book_Spell_Table...], 1 -- the code is as the asm has it; nothing in the code says which value the designers meant, so this stays a question, not an OGBUG */

    existing_books = _players[player_idx].spellranks[magic_realm];

    /* OGBUG  the grants are skipped only when existing_books == 10 (cmp 10 / jnz); at 11+ books book_spell_table[existing_books] is past the 10-row table: row 11 is the return IP / CS and the player_idx / magic_realm arguments, so each grant there decrements one of them (later grants go to another realm's slots, the book to another realm, and the function returns through the changed segment), and rows 12+ are the caller's frame */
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
            
            for(rarity_spell_idx = 0; rarity_spell_idx < 10; rarity_spell_idx++)
            {
                // DEDU  sizeof() 40 and 10 for spells magic realm and rarity  /* CLAUDE: asm: imul 40 / imul 10 -- spells_list holds 40 spells per realm, 10 per rarity (common, uncommon, rare, very rare) */
                if(_players[player_idx].spells_list[((magic_realm * 40) + (itr * 10) + rarity_spell_idx)] == sls_Unknown)
                {
                    realm_spells[realm_spell_count] = ((itr * 10) + rarity_spell_idx);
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

                _players[player_idx].spells_list[((magic_realm * 40) + realm_spells[random_realm_spell])] = sls_Knowable;

                Clear_Structure(random_realm_spell, (uint8_t *)&realm_spells[0], sizeof(realm_spells[0]), realm_spell_count);

                realm_spell_count--;

                // book_spell_table[existing_books][itr]--;
                book_spells_row[itr]--;  /* HACK */
            }
        }
    }

    _players[player_idx].spellranks[magic_realm]++;

    Player_Research_Spells(player_idx);

}


// WZD o128p10
// sub_ACACC()


// WZD o128p11
// void Conquest_Spells(int16_t winner_idx, int16_t loser_idx)
/* CLAUDE */  /* REBUG */  /* asm: the early exit is xor ax, ax / jmp @@Done (a return 0 in an int function); the other path falls into @@Done without a return value; no caller reads AX */
int16_t Conquest_Spells(int16_t winner_idx, int16_t loser_idx)
{
    uint8_t spell_list[60] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t spell_list_idx = 0;
    SAMB_ptr new_spell_img = 0;
    // char p_spell_name;  /* OGBUG: should have been `char *`? */
    // char * p_spell_name;
    /* HACK */  char p_spell_name[LEN_SPELLDAT_NAME] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };  /* CLAUDE */  /* OG: an uninitialised word at bp-0Eh whose high byte is passed as the destination (see the OGBUG at the switch); ReMoM copies into a real buffer */
    int16_t awarded_spells[3] = { 0, 0, 0 };
    int16_t spell_idx = 0;
    int16_t spell_count = 0;
    int16_t awarded_count = 0;
    if(winner_idx == NEUTRAL_PLAYER_IDX || loser_idx == NEUTRAL_PLAYER_IDX)
    {
        // return;
        return 0;  /* CLAUDE */  /* REBUG */  /* asm: xor ax, ax / jmp @@Done */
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
        Allocate_Reduced_Map();
        Full_Draw_Main_Screen();
        Copy_On_To_Off_Page();
        Copy_Off_To_Back();
        /* OGBUG  each spell name is String_Copy_Far'd to 0000:(cbw of the uninitialised byte at bp-0Dh), which String_Copy_Far turns into DS:that offset (DS:0000..007F or DS:FF80..FFFF), and strcat then reads the name back from that same near address: the value of p_spell_name is passed where its address was meant, so the start or the end of the data segment is overwritten */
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
        new_spell_img = LBX_Reload_Next(spellscr_lbx_file__ovr128, 60, _screen_seg);
        Notify2(0, 40, 2, GUI_NearMsgString, 0, new_spell_img, 0, 9, 0, 0, 0, 1, 0);
    }
    /* HACK */  /* CLAUDE */  /* no return value in the asm here (AX is whatever the last call left); no caller reads it */
    return 0;
}
