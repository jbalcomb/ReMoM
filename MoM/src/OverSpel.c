/*
    ¿ Overland Spell Casting ?

    WIZARDS.EXE
        ovr135
*/

#include "../../STU/src/STU_DBG.h"
#include "../../STU/src/STU_GARB.h"

#include "../../MoX/src/Allocate.h"
#include "../../MoX/src/GENDRAW.h"
#include "../../MoX/src/LBX_Load.h"
#include "../../MoX/src/MOM_DAT.h"
#include "../../MoX/src/MOX_BITS.h"
#include "../../MoX/src/MOX_DAT.h"  /* _screen_seg */
#include "../../MoX/src/MOX_DEF.h"
#include "../../MoX/src/MOX_SET.h"  /* magic_set */
#include "../../MoX/src/MOX_T4.h"
#include "../../MoX/src/MOX_TYPE.h"
#include "../../MoX/src/random.h"

#include "AISPELL.h"
#include "CITYCALC.h"
#include "Explore.h"
#include "ItemMake.h"
#include "ItemScrn.h"
#include "Items.h"
#include "../../MoX/src/MOM_DEF.h"
#include "MOM_SCR.h"
#include "MainScr.h"
#include "SBookScr.h"
#include "SCastScr.h"
#include "SPELLDEF.h"
#include "DIPLOMAC.h"
#include "NEXTTURN.h"
#include "Outpost.h"
#include "Spellbook.h"
#include "Spells128.h"
#include "Spells129.h"
#include "Spells130.h"
#include "Spells132.h"
#include "Spells137.h"
#include "SPLMASTR.h"
#include "UNITTYPE.h"
#include "WZD_o059.h"

#include "../../ext/stu_compat.h"

#include <string.h>

#include "OverSpel.h"



// WZD dseg:6A42                                                 BEGIN:  ovr135 - Initialized Data

// WZD dseg:6A42
char specfx_lbx_file__ovr135[] = "SpEcFx";

// WZD dseg:6A49
char cnst_Dispel_Msg_2[] = " has been dispelled.";

// WZD dseg:6A5E
char message_lbx_file__ovr135[] = "message";

// WZD dseg:6A66
char str_SuppressMagic[] = "Suppress Magic";
// WZD dseg:6A75
char str_Tranquility[] = "Tranquility";
// WZD dseg:6A81
char str_LifeForce[] = "Life Force";

// WZD dseg:6A8C
char cnst_SpellError_1_2[] = "That unit already has ";
// WZD dseg:6AA3
char cnst_SpellError_2_2[] = " cast on it";
// WZD dseg:6AAF
char aOnlyNormalUnit[] = "Only normal units may have ";
// WZD dseg:6ACB
char aCastOnThem[] = " cast on them";
// WZD dseg:6AD9
char aOnlyNormalUn_0[] = "Only normal units and created undead may have ";
// WZD dseg:6B08
char aThatCityAlread[] = "That city already has ";

// WZD dseg:6B1F
char cnst_SpellError_4[] = " spell has failed.";

// WZD dseg:6B32
char aSpellBlast[] = "Spell Blast";

// WZD dseg:6B3E
char aDisjunction[] = "Disjunction";

// WZD dseg:6B4A                                                 END:  ovr135 - Initialized Data



/*
    WIZARDS.EXE  ovr135
*/

// WZD o135p01
/*
; returns the spell index corresponding to a specific
; offset in the city enchantments array, based on the
; parameters stored in the spell records
*/
/*
    gives spell_dx
    takes city_enchantment_idx
*/
int16_t Get_Spell_For_City_Enchantment(int16_t city_enchantment_idx)
{
    int16_t spell_idx = 0;
    int16_t itr = 0;

    spell_idx = spl_NONE;

    if((city_enchantment_idx == NATURE_WARD) || (city_enchantment_idx == DEATH_WARD))
    {

        spell_idx = spl_Spell_Ward;

    }

    for(itr = spl_Earth_To_Mud; ((itr < spl_MAX_SPELL_COUNT) && (spell_idx == spl_NONE)); itr++)
    {

        if((spell_data_table[itr].type == scc_City_Enchantment_Positive) || (spell_data_table[itr].type == scc_City_Enchantment_Negative))
        {

            if(spell_data_table[itr].ce_idx == city_enchantment_idx)
            {

                spell_idx = itr;

            }

        }

    }

    return spell_idx;
    
}


// WZD o135p02
/*
; applies dispel resistance retorts to the passed
; spell cost based on its realm, returning the
; effective cost as a 32bit value in dx:ax
*/
/*

archmage
It is also twice as difficult for an enemy wizard to dispel an Archmage’s spells.
Chaos Mastery
In addition, chaos spells cast by a wizard with this special ability are twice as difficult to dispel.
Nature Mastery
It also makes nature spells cast by a wizard with this special ability twice as difficult to dispel.
Sorcery Mastery
In addition, Sorcery Mastery makes sorcery spells cast by a wizard twice as difficult to dispel as normal.

*/
int16_t Calculate_Dispel_Difficulty(int16_t casting_cost, int16_t player_idx, int16_t magic_realm)
{
    int16_t multiplyer = 0;

    multiplyer = 1;

    if(player_idx != ST_UNDEFINED)
    {

        switch(magic_realm)
        {
            case sbr_Nature:
            {
                if(_players[player_idx].nature_mastery > 0) { multiplyer += 1; }
            } break;

            case sbr_Sorcery:
            {
                if(_players[player_idx].sorcery_mastery > 0) { multiplyer += 1; }
            } break;

            case sbr_Chaos:
            {
                if(_players[player_idx].chaos_mastery > 0) { multiplyer += 1; }
            } break;
        }

        if(_players[player_idx].archmage > 0)
        {

            multiplyer += 1;
            
        }

    }

    return (casting_cost * multiplyer);

}


// WZD o135p03
void Cast_Disenchant(int16_t wx, int16_t wy, int16_t wp, int16_t player_idx, int16_t strength)
{
    int16_t spells[32] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    uint32_t test_bit = 0;
    SAMB_ptr dispell2_notify_background_seg = 0 ;
    SAMB_ptr dispell1_notify_background_seg = 0 ;
    int16_t notify_count = 0;
    int16_t threshold = 0 ;
    uint8_t * ptr_enchantments = 0 ;
    int16_t spell_idx = 0;
    int16_t city_enchantment_idx = 0 ;
    int16_t itr = 0;

    notify_count = 0;

    // SPECFX.LBX, 051  "DISPELL2"  ""
    dispell1_notify_background_seg = Far_Reload_Next(specfx_lbx_file__ovr135, 51, _screen_seg);

    // SPECFX.LBX, 052  "DISPELL2"  ""
    dispell2_notify_background_seg = Far_Reload_Next(specfx_lbx_file__ovr135, 52, _screen_seg);

    spells[ 0] = spl_Immolation;
    spells[ 1] = spl_Guardian_Wind;
    spells[ 2] = spl_Berserk;
    spells[ 3] = spl_Cloak_Of_Fear;
    spells[ 4] = spl_Black_Channels;
    spells[ 5] = spl_Wraith_Form;
    spells[ 6] = spl_Regeneration;
    spells[ 7] = spl_Path_Finding;
    spells[ 8] = spl_Water_Walking;
    spells[ 9] = spl_Resist_Elements;
    spells[10] = spl_Elemental_Armor;
    spells[11] = spl_Stone_Skin;
    spells[12] = spl_Iron_Skin;
    spells[13] = spl_Endurance;
    spells[14] = spl_Spell_Lock;
    spells[15] = spl_Invisibility;
    spells[16] = spl_Wind_Walking;
    spells[17] = spl_Flight;
    spells[18] = spl_Resist_Magic;
    spells[19] = spl_Magic_Immunity;
    spells[20] = spl_Flame_Blade;
    spells[21] = spl_Eldritch_Weapon;
    spells[22] = spl_True_Sight;
    spells[23] = spl_Holy_Weapon;
    spells[24] = spl_Heroism;
    spells[25] = spl_Bless;
    spells[26] = spl_Lionheart;
    spells[27] = spl_Giant_Strength;
    spells[28] = spl_Planar_Travel;
    spells[29] = spl_Holy_Armor;
    spells[30] = spl_Righteousness;
    spells[31] = spl_Invulnerability;

    for(itr = 0; itr < NUM_NODES; itr++)
    {

        if(((_NODES[itr].flags & NF_WARPED) > 0) && (_NODES[itr].wx == wx) && (_NODES[itr].wy == wy) && (_NODES[itr].wp == wp))
        {

            threshold = (strength + Calculate_Dispel_Difficulty(spell_data_table[spl_Warp_Node].casting_cost, ST_UNDEFINED, sbr_Chaos));

            threshold = ((strength * 250) / threshold);

            if(Random(250) <= threshold)
            {

                _NODES[itr].flags ^= NF_WARPED;

            }
        }

    }

    for(itr = 0; itr < _cities; itr++)
    {

        if((_CITIES[itr].wx == wx) && (_CITIES[itr].wy == wy) && (_CITIES[itr].wp == wp))
        {

            ptr_enchantments = (uint8_t *)&_CITIES[itr].enchantments[0];

            for(city_enchantment_idx = 0; city_enchantment_idx < 26; city_enchantment_idx++)
            {

                if((ptr_enchantments[city_enchantment_idx] > 0) && (ptr_enchantments[city_enchantment_idx] != (player_idx + 1)))
                {

                    spell_idx = Get_Spell_For_City_Enchantment(city_enchantment_idx);

                    threshold = (strength + Calculate_Dispel_Difficulty(spell_data_table[spell_idx].casting_cost, (ptr_enchantments[city_enchantment_idx] - 1), spell_data_table[spell_idx].magic_realm));

                    threshold = ((strength * 250) / threshold);

                    if(Random(250) <= threshold)
                    {

                        ptr_enchantments[city_enchantment_idx] = 0;

                        if(player_idx == HUMAN_PLAYER_IDX)
                        {

                            if(notify_count < 5)
                            {

                                if(notify_count < 4)
                                {

                                    far_strcpy(GUI_NearMsgString, spell_data_table[spell_idx].name);

                                    stu_strcat(GUI_NearMsgString, cnst_Dispel_Msg_2);  // " has been dispelled."

                                }
                                else
                                {

                                    Farload_Data_Static(message_lbx_file__ovr135, 0, &GUI_NearMsgString[0], 18, 1, 150);

                                }

                                Notify2(160, (40 + (notify_count * 25)), 2, GUI_NearMsgString, 0, dispell2_notify_background_seg, 0, 8, 0, 0, 0, 1, 0);

                                notify_count += 1;

                            }

                        }

                    }

                }

            }

        }

    }

    for(itr = 0; itr < _units; itr++)
    {

        /* OGBUG  matches on square and owner only: a removed unit record (owner_idx -1) on the square counts as an enemy unit, and its enchantments are rolled against */
        if((_UNITS[itr].wx == wx) && (_UNITS[itr].wy == wy) && (_UNITS[itr].wp == wp))
        {

            if(_UNITS[itr].owner_idx == player_idx)
            {

                if((_UNITS[itr].mutations & (C_STASISINIT | C_STASISLINGER)) != 0)
                {

                    spell_idx = spl_Stasis;

                    threshold = (strength + Calculate_Dispel_Difficulty(spell_data_table[spell_idx].casting_cost, _UNITS[itr].owner_idx, spell_data_table[spell_idx].magic_realm));

                    threshold = ((strength * 250) / threshold);

                    if(Random(250) <= threshold)
                    {

                        /* OGBUG  equality, not a bit test: a unit in first-turn Stasis with any other mutation bit set gets C_STASISLINGER toggled on instead, and stays in Stasis */
                        if(_UNITS[itr].mutations == C_STASISINIT)
                        {

                            _UNITS[itr].mutations ^= C_STASISINIT;

                        }
                        else
                        {

                            _UNITS[itr].mutations ^= C_STASISLINGER;

                        }

                        if(player_idx == HUMAN_PLAYER_IDX)
                        {

                            Farload_Data_Static(message_lbx_file__ovr135, 0, &GUI_NearMsgString[0], 20, 1, 150);

                            Notify2(160, (40 + (notify_count * 25)), 2, GUI_NearMsgString, 0, dispell1_notify_background_seg, 4, 8, 0, 0, 0, 1, 0);

                        }

                    }

                }

            }
            else  /* (_UNITS[itr].owner_idx == player_idx) */
            {

                if((_UNITS[itr].enchantments & UE_SPELL_LOCK) != 0)
                {

                    threshold = (strength + Calculate_Dispel_Difficulty(150, _UNITS[itr].owner_idx, sbr_Sorcery));

                    threshold = ((strength * 250) / threshold);

                    if(Random(250) <= threshold)
                    {

                        _UNITS[itr].enchantments ^= UE_SPELL_LOCK;

                    }

                }  /* ((_UNITS[itr].enchantments & UE_SPELL_LOCK) == 0) */
                else
                {

                    /* OGBUG  stops at bit 30: spells[31] Invulnerability (bit 31) is never dispelled */
                    for(city_enchantment_idx = 0; city_enchantment_idx < 31; city_enchantment_idx++)
                    {

                        test_bit = (1 << city_enchantment_idx);

                        if((_UNITS[itr].enchantments & test_bit) > 0)
                        {

                            /* OGBUG  every bit resists at casting_cost x 5, the price Casting_Cost() charges overland only for spells also castable in combat (Eligibility 0 / 2 / 3): an enchantment castable only overland is paid at x 1 and still resists at x 5 */
                            threshold = (strength + Calculate_Dispel_Difficulty((spell_data_table[spells[city_enchantment_idx]].casting_cost * 5), _UNITS[itr].owner_idx, spell_data_table[spells[city_enchantment_idx]].magic_realm));

                            threshold = ((strength * 250) / threshold);

                            if(Random(250) <= threshold)
                            {

                                _UNITS[itr].enchantments ^= test_bit;

                                if(player_idx == HUMAN_PLAYER_IDX)
                                {

                                    if(notify_count < 5)
                                    {

                                        if(notify_count < 4)
                                        {

                                            far_strcpy(GUI_NearMsgString, spell_data_table[spells[city_enchantment_idx]].name);

                                            stu_strcat(GUI_NearMsgString, cnst_Dispel_Msg_2);  // " has been dispelled."

                                        }
                                        else
                                        {

                                            Farload_Data_Static(message_lbx_file__ovr135, 0, &GUI_NearMsgString[0], 19, 1, 150);

                                        }

                                        Notify2(160, (40 + (notify_count * 25)), 2, GUI_NearMsgString, 0, dispell1_notify_background_seg, 4, 8, 0, 0, 0, 1, 0);

                                        notify_count += 1;

                                    }

                                }

                            }


                        }

                    }

                }

            }

        }

    }

}


// WZD o135p04
/*
*/
/*
    returns ST_TRUE if the map square has a viable target
    checks Nodes for Warped
*/
int16_t Square_Has_Disenchant_Target(int16_t wx, int16_t wy, int16_t wp)
{
    int16_t itr = 0;
    int16_t found_target_flag = 0;

    found_target_flag = ST_FALSE;

    for(itr = 0; itr < _cities; itr++)
    {

        if((_CITIES[itr].wx == wx) && (_CITIES[itr].wy == wy) && (_CITIES[itr].wp == wp))
        {

            found_target_flag = ST_TRUE;

        }
        
    }

    if(found_target_flag == ST_FALSE)
    {

        for(itr = 0; itr < NUM_NODES; itr++)
        {

            if(((_NODES[itr].flags & NF_WARPED) > 0) && (_NODES[itr].wx == wx) && (_NODES[itr].wy == wy) && (_NODES[itr].wp == wp))
            {

                found_target_flag = ST_TRUE;

            }

        }

    }


    if(found_target_flag == ST_FALSE)
    {

        for(itr = 0; itr < NUM_NODES; itr++)
        {

            if((_UNITS[itr].wx == wx) && (_UNITS[itr].wy == wy) && (_UNITS[itr].wp == wp))
            {

                found_target_flag = ST_TRUE;

            }

        }

    }

    return found_target_flag;

}


// WZD o135p05
/*

IDA Group Colors
    scc_Summoning                  ( 0)  #24 reddish-brown
    scc_Unit_Enchantment           ( 1)  #43 pea green
    scc_City_Enchantment_Positive  ( 2)  #14 blueish lighter
    scc_City_Enchantment_Negative  ( 3)  #14 blueish lighter
    scc_Direct_Damage_Fixed        ( 4)  #32 purple
    scc_Special_Spell              ( 5)      darker orange
    scc_Global_Enchantment         ( 9)  #13 ~ blue, greyish/greenish
    scc_Crafting_Spell             (11)  #17 mauve

    scc_Direct_Damage_Variable     (22)  #31 redish purple

*/
void Cast_Spell_Overland(int16_t player_idx)
{
    char spell_name[LEN_SPELL_NAME] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t show_message_flag = 0;
    int16_t blast_mana_cost = 0;
    int16_t item_list[1] = { 0 };
    int16_t multi_purpose_value = 0;
    int16_t cast_can_continue = 0;
    int16_t target_wy = 0;
    int16_t target_wp = 0;
    int16_t wp = 0;
    int16_t wy = 0;
    int16_t spell_target_idx = 0; /* also gets used as &wx */
    int16_t itr_players = 0;
    int16_t itr_cities = 0;
    int16_t itr_units = 0;
    int16_t threshold = 0;
    int16_t enchantments_idx = 0;
    uint8_t * ptr_enchantments = 0;  // (uint8_t *)&_CITIES[].enchantments[0]
    int16_t spell_idx = 0;


    if(player_idx == HUMAN_PLAYER_IDX) { show_message_flag = ST_TRUE; }
    else { show_message_flag = ST_FALSE; }

    cast_can_continue = ST_TRUE;

    g_ai_recompute_needed = ST_FALSE;

    spell_idx = _players[player_idx].casting_spell_idx;

    if(spell_idx == spl_NONE) { return; }


    stu_strcpy(spell_name, spell_data_table[spell_idx].name);


    /*
        BEGIN:  Suppress Magic
    */
    {
        // "Tries to prevent, with a strength 500 dispelling force, all enemy overland spells and enchantments."

        // To calculate Suppress Magic's dispelling potency against the target spell, the game uses the following formula:
        // Potency = (500 / (500 + TSCC)) * 100
        // Where TSCC is the total Casting Cost of the targeted enemy spell.

        for(itr_players = 0; ((itr_players < _num_players) && (cast_can_continue == ST_TRUE)); itr_players++)
        {

            if((_players[itr_players].Globals[SUPPRESS_MAGIC] > 0) && (itr_players != player_idx))
            {

                threshold = (500 + Calculate_Dispel_Difficulty(_players[player_idx].casting_cost_original, player_idx, spell_data_table[spell_idx].magic_realm));

                threshold = (125000 / threshold);  // 250 * 500 = 125000

                if(Random(250) <= threshold)
                {

                    Fizzle_Spell_Popup(player_idx, itr_players, spell_idx, str_SuppressMagic);

                    cast_can_continue = ST_FALSE;

                }

            }

        }
    }
    /*
        END:  Suppress Magic
    */


    /*
        BEGIN:  Tranquility  (~== Suppress Chaos Magic)
    */
    {
        if((spell_data_table[spell_idx].magic_realm == sbr_Chaos) && (cast_can_continue == ST_TRUE))
        {

            for(itr_players = 0; ((itr_players < _num_players) && (cast_can_continue == ST_TRUE)); itr_players++)
            {

                if((_players[itr_players].Globals[TRANQUILITY] > 0) && (itr_players != player_idx))
                {

                    threshold = (500 + Calculate_Dispel_Difficulty(_players[player_idx].casting_cost_original, player_idx, spell_data_table[spell_idx].magic_realm));

                    threshold = (125000 / threshold);

                    if(Random(250) <= threshold)
                    {

                        Fizzle_Spell_Popup(player_idx, itr_players, spell_idx, str_Tranquility);

                        cast_can_continue = ST_FALSE;

                    }

                }

            }

        }
    }
    /*
        END:  Tranquility  (~== Suppress Chaos Magic)
    */



    /*
        BEGIN:  Life Force  (~== Suppress Death Magic)
    */
    {
        if((spell_data_table[spell_idx].magic_realm == sbr_Death) && (cast_can_continue == ST_TRUE))
        {

            for(itr_players = 0; ((itr_players < _num_players) && (cast_can_continue == ST_TRUE)); itr_players++)
            {

                if((_players[itr_players].Globals[LIFE_FORCE] > 0) && (itr_players != player_idx))
                {

                    threshold = (500 + Calculate_Dispel_Difficulty(_players[player_idx].casting_cost_original, player_idx, spell_data_table[spell_idx].magic_realm));

                    threshold = (125000 / threshold);

                    if(Random(250) <= threshold)
                    {

                        Fizzle_Spell_Popup(player_idx, itr_players, spell_idx, str_LifeForce);

                        cast_can_continue = ST_FALSE;

                    }

                }

            }

        }
    }
    /*
        END:  Life Force  (~== Suppress Death Magic)
    */


    if(cast_can_continue == ST_TRUE)
    {
        g_active_spell_idx = spell_idx;
        if(spell_idx == spl_Spell_Of_Mastery)
        {
            Play_Mastery_Win_Flic(player_idx);  /* OG-MoM NO_RETURN; HACK  set flag, fall back to Screen_Control() */
            g_ai_recompute_needed = ST_TRUE;  /* OGBUG: dead code -- in the OG, Play_Mastery_Win_Flic() ends in Execute_Program() and never returns */
        }
        else
        {

            switch(spell_data_table[spell_idx].type)
            {
                // Air Elemental, Angel, Arch Angel, Basilisk, Behemoth, Chaos Spawn, Chimeras, Cockatrices, Colossus, Death Knights, Demon Lord, Djinn, Doom Bat, Earth Elemental, Efreet, Fire Elemental, Fire Giant, Floating Island, Gargoyles, Ghouls, Giant Spiders, Gorgons, Great Drake, Great Wyrm, Guardian Spirit, Hell Hounds, Hydra, Magic Spirit, Nagas, Night Stalker, Phantom Beast, Phantom Warriors, Shadow Demons, Skeletons, Sky Drake, Sprites, Stone Giant, Storm Giant, Unicorns, War Bears, Wraiths
                case scc_Summoning:
                {
                    /* the human can summon while there are fewer than 980 units, the AI only while there are fewer than 950 */
                    if((_units < 980) && ((player_idx == HUMAN_PLAYER_IDX) || (_units < 950)))
                    {
                        if(spell_idx == spl_Floating_Island)
                        {
                            g_ai_recompute_needed = ST_TRUE;
                            Cast_Floating_Island(player_idx);
                        }
                        else
                        {
                            Create_Unit(spell_data_table[spell_idx].unit_type, player_idx, _players[player_idx].summon_wx, _players[player_idx].summon_wy, _players[player_idx].summon_wp, ST_UNDEFINED);
                            Evict_Weakest_Unit((_units - 1));
                        }
                        /* ~ rarity === {"Weak", "Avg", "Powerful", "Mighty"} - "Creature Summons" in MUSIC.LBX */
                        multi_purpose_value = ((spell_idx - 1) % NUM_SPELLS_PER_MAGIC_REALM);
                        multi_purpose_value = (multi_purpose_value / 10);
                        if(spell_idx != spl_Floating_Island)
                        {

                            if(
                                (player_idx == HUMAN_PLAYER_IDX)
                                ||
                                (
                                    (magic_set.enemy_spells == ST_TRUE)
                                    &&
                                    (_players[HUMAN_PLAYER_IDX].Dipl.Contacted[player_idx] == ST_TRUE)
                                    &&
                                    (_players[HUMAN_PLAYER_IDX].Globals[DETECT_MAGIC] > 0)
                                )
                            )
                            {
                                Play_Summon_Flic(spell_data_table[spell_idx].unit_type, multi_purpose_value, player_idx);
                                g_ai_recompute_needed = ST_TRUE;
                            }
                        }
                        UNITS_FINISHED((_units - 1), ST_FALSE);
                        _UNITS[(_units - 1)].moves2 = _UNITS[(_units - 1)].moves2_max;
                        if(player_idx == HUMAN_PLAYER_IDX)
                        {
                            _active_world_x = _UNITS[(_units - 1)].wx;
                            _active_world_y = _UNITS[(_units - 1)].wy;
                            _map_plane = _UNITS[(_units - 1)].wp;
                            /* OGBUG  Select_Stack_At_Unit() is called with nothing pushed: its unit_idx is the stale word on top of the stack (the caller's saved register), not the new unit (_units - 1), so it selects and centres on another unit's stack, or reads past the live units */
                            /* HACK */  Select_Stack_At_Unit(Stack_Garbage_Range(0, (_units - 1)));  /* CLAUDE */  /* OG: no argument, so the callee takes the caller's saved DI register as unit_idx; the stand-in stays inside the live units */
                        }
                        cast_can_continue = ST_TRUE;
                    }
                    else
                    {
                        if(player_idx == HUMAN_PLAYER_IDX)
                        {
                            Farload_Data_Static(message_lbx_file__ovr135, 0, &GUI_NearMsgString[0], 21, 1, 150);  // "Maximum unit count exceeded.  Summons fails."
                            Warning_Box0(GUI_NearMsgString);
                        }
                        cast_can_continue = ST_FALSE;
                    }
                } break;  /* case scc_Summoning: */
                
                // BOTH:  Doom Bolt, Fire Storm, Ice Storm, Star Fires, Warp Lightning
                case scc_Direct_Damage_Fixed:  //  4
                {
                    if(player_idx == HUMAN_PLAYER_IDX)
                    {
                        cast_can_continue = Spell_Casting_Screen(stt_Enemy_Group, &spell_target_idx, &wy, &wp, &target_wy, &target_wp, &spell_name[0]);
                    }
                    else
                    {
                        cast_can_continue = Get_Map_Square_Target_For_Spell(stt_Enemy_Group, &spell_target_idx, &wy, &wp, spell_idx, player_idx);
                    }
                    if(cast_can_continue == ST_TRUE)
                    {
                        for(itr_cities = 0; itr_cities < _cities; itr_cities++)
                        {
                            if(
                                (_CITIES[itr_cities].wx == _UNITS[spell_target_idx].wx)
                                &&
                                (_CITIES[itr_cities].wy == _UNITS[spell_target_idx].wy)
                                &&
                                (_CITIES[itr_cities].wp == _UNITS[spell_target_idx].wp)
                            )
                            {
                                cast_can_continue = Apply_Automatic_Spell_Counters(spell_idx, itr_cities, player_idx, show_message_flag);
                            }
                        }
                    }
                    if(cast_can_continue == ST_TRUE)
                    {
                        if(
                            (player_idx == HUMAN_PLAYER_IDX)
                            ||
                            (_UNITS[spell_target_idx].owner_idx == HUMAN_PLAYER_IDX)
                            ||
                            (
                                (Square_Is_Scouted(_UNITS[spell_target_idx].wx, _UNITS[spell_target_idx].wy, _UNITS[spell_target_idx].wp) != ST_FALSE)
                                &&
                                (magic_set.enemy_spells == ST_TRUE)
                            )
                        )
                        {
                            g_ai_recompute_needed = ST_TRUE;
                            Allocate_Reduced_Map_2();
                            Load_Spell_Anim(spell_idx);
                            Load_Spell_Sound(spell_idx);
                            Play_Spell_Anim(_UNITS[spell_target_idx].wx, _UNITS[spell_target_idx].wy, _UNITS[spell_target_idx].wp);
                            Full_Draw_Main_Screen();
                        }
                        /* SPELLY */  Change_Relations(-3, player_idx, _UNITS[spell_target_idx].owner_idx, 8, 0, spell_target_idx);
                        /* SPELLY */  Cast_Attack_Spell_On_Enemy_Stack(spell_target_idx, spell_idx);
                    }
                } break;  /* case scc_Direct_Damage_Fixed: */

                // Berserk, Black Channels, Bless, Cloak of Fear, Elemental Armor, Endurance, Flight, Giant Strength, Guardian Wind, Haste, Immolation, Invisibility, Invulnerability, Iron Skin, Lionheart, Magic Immunity, Path Finding, Planar Travel, Regeneration, Resist Elements, Resist Magic, Righteousness, Spell Lock, Stone Skin, True Sight, Water Walking, Wind Walking, Wraith Form
                case scc_Unit_Enchantment:
                // Eldritch Weapon, Flame Blade, Heroism, Holy Armor, Holy Weapon
                case scc_Unit_Enchantment_Normal_Only:
                {

                    if(player_idx == HUMAN_PLAYER_IDX)
                    {

                        multi_purpose_value = ST_FALSE;
                        cast_can_continue = ST_TRUE;

                        while((multi_purpose_value == ST_FALSE) && (cast_can_continue == ST_TRUE))
                        {

                            multi_purpose_value = ST_TRUE;

                            cast_can_continue = Spell_Casting_Screen(stt_Friendly_Unit, &spell_target_idx, &wy, &wp, &target_wy, &target_wp, &spell_name[0]);

                            if(cast_can_continue == ST_TRUE)
                            {

                                if((_UNITS[spell_target_idx].enchantments & spell_data_table[spell_idx].enchantments) != 0)
                                {
                                    multi_purpose_value = ST_FALSE;
                                    Allocate_Reduced_Map_2();
                                    Full_Draw_Main_Screen();
                                    stu_strcpy(GUI_NearMsgString, cnst_SpellError_1_2);
                                    stu_strcat(GUI_NearMsgString, spell_name);
                                    stu_strcat(GUI_NearMsgString, cnst_SpellError_2_2);
                                    Warning_Box0(GUI_NearMsgString);
                                }

                                if((spell_idx == spl_Stone_Skin) && ((_UNITS[spell_target_idx].enchantments & UE_IRON_SKIN) != 0))
                                {
                                    multi_purpose_value = ST_FALSE;
                                    Allocate_Reduced_Map_2();
                                    Full_Draw_Main_Screen();
                                    Farload_Data_Static(message_lbx_file__ovr135, 0, &GUI_NearMsgString[0], 22, 1, 150);  // "Stone Skin is not cumulative with Iron Skin."
                                    Warning_Box0(GUI_NearMsgString);
                                }

                                if((spell_idx == spl_Resist_Elements) && ((_UNITS[spell_target_idx].enchantments & UE_ELEMENTAL_ARMOR) != 0))
                                {
                                    multi_purpose_value = ST_FALSE;
                                    Allocate_Reduced_Map_2();
                                    Full_Draw_Main_Screen();
                                    Farload_Data_Static(message_lbx_file__ovr135, 0, &GUI_NearMsgString[0], 23, 1, 150);
                                    Warning_Box0(GUI_NearMsgString);
                                }

                                if(
                                    (spell_idx == spl_Resist_Magic)
                                    &&
                                    ((_UNITS[spell_target_idx].enchantments & UE_WRAITH_FORM) != 0)
                                )
                                {
                                    multi_purpose_value = ST_FALSE;
                                    Allocate_Reduced_Map_2();
                                    Full_Draw_Main_Screen();
                                    Farload_Data_Static(message_lbx_file__ovr135, 0, &GUI_NearMsgString[0], 24, 1, 150);
                                    Warning_Box0(GUI_NearMsgString);
                                }

                                if((spell_data_table[spell_idx].type == scc_Unit_Enchantment_Normal_Only) || (spell_idx == spl_Chaos_Channels))
                                {
                                    /* OGBUG  Unit_Is_Normal() does not reject Chaos Channeled units (CC_ARMOR / CC_FLIGHT / CC_BREATH), so an already Chaos Channeled unit can be targeted again */
                                    if(Unit_Is_Normal(spell_target_idx) == ST_FALSE)
                                    {
                                        multi_purpose_value = ST_FALSE;
                                        Allocate_Reduced_Map_2();
                                        Full_Draw_Main_Screen();
                                        stu_strcpy(GUI_NearMsgString, aOnlyNormalUnit);
                                        stu_strcat(GUI_NearMsgString, spell_name);
                                        stu_strcat(GUI_NearMsgString, aCastOnThem);
                                        Warning_Box0(GUI_NearMsgString);
                                    }
                                }

                                if(
                                    (spell_idx == spl_Immolation)
                                    &&
                                    ((_unit_type_table[_UNITS[spell_target_idx].type].Attribs_2 & USA_IMMOLATION) != 0)
                                )
                                {
                                    multi_purpose_value = ST_FALSE;
                                    Allocate_Reduced_Map_2();
                                    Full_Draw_Main_Screen();
                                    Farload_Data_Static(message_lbx_file__ovr135, 0, &GUI_NearMsgString[0], 87, 1, 150);
                                    Warning_Box0(GUI_NearMsgString);
                                }

                                if(
                                    (spell_idx == spl_Cloak_Of_Fear)
                                    &&
                                    ((_unit_type_table[_UNITS[spell_target_idx].type].Attribs_2 & USA_CAUSEFEAR) != 0)
                                )
                                {
                                    multi_purpose_value = ST_FALSE;
                                    Allocate_Reduced_Map_2();
                                    Full_Draw_Main_Screen();
                                    Farload_Data_Static(message_lbx_file__ovr135, 0, &GUI_NearMsgString[0], 87, 1, 150);
                                    Warning_Box0(GUI_NearMsgString);
                                }

                                if(
                                    (spell_idx == spl_True_Sight)
                                    &&
                                    ((_unit_type_table[_UNITS[spell_target_idx].type].Attribs_1 & USA_IMMUNITY_ILLUSION) != 0)
                                )
                                {
                                    multi_purpose_value = ST_FALSE;
                                    Allocate_Reduced_Map_2();
                                    Full_Draw_Main_Screen();
                                    Farload_Data_Static(message_lbx_file__ovr135, 0, &GUI_NearMsgString[0], 87, 1, 150);
                                    Warning_Box0(GUI_NearMsgString);
                                }

                                if(
                                    (spell_idx == spl_Magic_Immunity)
                                    &&
                                    ((_unit_type_table[_UNITS[spell_target_idx].type].Attribs_1 & USA_IMMUNITY_MAGIC) != 0)
                                )
                                {
                                    multi_purpose_value = ST_FALSE;
                                    Allocate_Reduced_Map_2();
                                    Full_Draw_Main_Screen();
                                    Farload_Data_Static(message_lbx_file__ovr135, 0, &GUI_NearMsgString[0], 87, 1, 150);
                                    Warning_Box0(GUI_NearMsgString);
                                }

                                if(
                                    (spell_idx == spl_Planar_Travel)
                                    &&
                                    ((_unit_type_table[_UNITS[spell_target_idx].type].Abilities & UA_PLANARTRAVEL) != 0)
                                )
                                {
                                    multi_purpose_value = ST_FALSE;
                                    Allocate_Reduced_Map_2();
                                    Full_Draw_Main_Screen();
                                    Farload_Data_Static(message_lbx_file__ovr135, 0, &GUI_NearMsgString[0], 87, 1, 150);
                                    Warning_Box0(GUI_NearMsgString);
                                }

                                if(
                                    (spell_idx == spl_Invisibility)
                                    &&
                                    ((_unit_type_table[_UNITS[spell_target_idx].type].Abilities & UA_INVISIBILITY) != 0)
                                )
                                {
                                    multi_purpose_value = ST_FALSE;
                                    Allocate_Reduced_Map_2();
                                    Full_Draw_Main_Screen();
                                    Farload_Data_Static(message_lbx_file__ovr135, 0, &GUI_NearMsgString[0], 87, 1, 150);
                                    Warning_Box0(GUI_NearMsgString);
                                }

                                if(
                                    (spell_idx == spl_Wraith_Form)
                                    &&
                                    ((_unit_type_table[_UNITS[spell_target_idx].type].Abilities & UA_NONCORPOREAL) != 0)
                                )
                                {
                                    multi_purpose_value = ST_FALSE;
                                    Allocate_Reduced_Map_2();
                                    Full_Draw_Main_Screen();
                                    Farload_Data_Static(message_lbx_file__ovr135, 0, &GUI_NearMsgString[0], 87, 1, 150);
                                    Warning_Box0(GUI_NearMsgString);
                                }

                                if(
                                    (spell_idx == spl_Wind_Walking)
                                    &&
                                    ((_unit_type_table[_UNITS[spell_target_idx].type].Abilities & UA_WINDWALKING) != 0)
                                )
                                {
                                    multi_purpose_value = ST_FALSE;
                                    Allocate_Reduced_Map_2();
                                    Full_Draw_Main_Screen();
                                    Farload_Data_Static(message_lbx_file__ovr135, 0, &GUI_NearMsgString[0], 87, 1, 150);
                                    Warning_Box0(GUI_NearMsgString);
                                }

                                if(
                                    (spell_idx == spl_Regeneration)
                                    &&
                                    ((_unit_type_table[_UNITS[spell_target_idx].type].Abilities & UA_REGENERATION) != 0)
                                )
                                {
                                    multi_purpose_value = ST_FALSE;
                                    Allocate_Reduced_Map_2();
                                    Full_Draw_Main_Screen();
                                    Farload_Data_Static(message_lbx_file__ovr135, 0, &GUI_NearMsgString[0], 87, 1, 150);
                                    Warning_Box0(GUI_NearMsgString);
                                }

                                if(
                                    (spell_idx == spl_Black_Channels)
                                    &&
                                    (Unit_Is_Normal(spell_target_idx) == ST_FALSE)
                                    &&
                                    ((_UNITS[spell_target_idx].mutations & UM_UNDEAD) == 0)
                                )
                                {
                                    multi_purpose_value = ST_FALSE;
                                    Allocate_Reduced_Map_2();
                                    Full_Draw_Main_Screen();
                                    stu_strcpy(GUI_NearMsgString, aOnlyNormalUn_0);
                                    stu_strcat(GUI_NearMsgString, spell_name);
                                    stu_strcat(GUI_NearMsgString, aCastOnThem);
                                    Warning_Box0(GUI_NearMsgString);
                                }

                            }  /* if(cast_can_continue == ST_TRUE)  */

                        }  /* while((multi_purpose_value == ST_FALSE) && (cast_can_continue == ST_TRUE)) */

                    }
                    else
                    {

                        cast_can_continue = Get_Unit_Target_For_Spell(stt_Friendly_Unit, &spell_target_idx, spell_idx, player_idx);

                    }

                    // @@After_CastUnitEnch
                    if(cast_can_continue == ST_TRUE)
                    {
                        if(player_idx == HUMAN_PLAYER_IDX)
                        {
                            Allocate_Reduced_Map_2();
                            Load_Spell_Sound(spell_idx);
                            Load_Spell_Anim(spell_idx);
                            Play_Spell_Anim(_UNITS[spell_target_idx].wx, _UNITS[spell_target_idx].wy, _UNITS[spell_target_idx].wp);
                            Full_Draw_Main_Screen();
                        }
                        _UNITS[spell_target_idx].enchantments |= spell_data_table[spell_idx].enchantments;
                        if(spell_idx == spl_Heroism) { _UNITS[spell_target_idx].Level = (int8_t)Calc_Unit_Level(spell_target_idx); }
                        if(spell_idx == spl_Black_Channels) { _UNITS[spell_target_idx].mutations |= UM_UNDEAD; }
                    }

                } break;  /* case scc_Unit_Enchantment, scc_Unit_Enchantment_Normal_Only:*/

                // Altar of Battle, Astral Gate, Cloud of Shadow, Consecration, Dark Rituals, Earth Gate, Flying Fortress, Gaias Blessing, Heavenly Light, Inspirations, Natures Eye, Prosperity, Stream of Life, Summoning Circle, Wall of Darkness, Wall of Fire
                case scc_City_Enchantment_Positive:  //  2
                {
                    if(player_idx == HUMAN_PLAYER_IDX)
                    {
                        multi_purpose_value = ST_FALSE;
                        cast_can_continue = ST_TRUE;
                        while((multi_purpose_value == ST_FALSE) && (cast_can_continue == ST_TRUE))
                        {
                            multi_purpose_value = ST_TRUE;
                            cast_can_continue = Spell_Casting_Screen(stt_Friendly_City, &spell_target_idx, &wy, &wp, &target_wy, &target_wp, &spell_name[0]);
                            if(cast_can_continue == ST_TRUE)
                            {
                                if(spell_idx == spl_Summoning_Circle)
                                {
                                    if(
                                        (_CITIES[spell_target_idx].wx == _players[HUMAN_PLAYER_IDX].summon_wx)
                                        &&
                                        (_CITIES[spell_target_idx].wy == _players[HUMAN_PLAYER_IDX].summon_wy)
                                        &&
                                        (_CITIES[spell_target_idx].wp == _players[HUMAN_PLAYER_IDX].summon_wp)
                                    )
                                    {
                                        multi_purpose_value = ST_FALSE;
                                        Full_Draw_Main_Screen();
                                        Farload_Data_Static(message_lbx_file__ovr135, 0, &GUI_NearMsgString[0], 25, 1, 150);
                                        Warning_Box0(GUI_NearMsgString);
                                    }
                                }
                                else
                                {
                                    ptr_enchantments = (uint8_t *)&_CITIES[spell_target_idx].enchantments[0];
                                    if(ptr_enchantments[spell_data_table[spell_idx].ce_idx] > 0)
                                    {
                                        multi_purpose_value = ST_FALSE;
                                        Full_Draw_Main_Screen();
                                        stu_strcpy(GUI_NearMsgString, aThatCityAlread);  // "That city already has "
                                        stu_strcat(GUI_NearMsgString, spell_name);
                                        stu_strcat(GUI_NearMsgString, cnst_SpellError_2_2);  // " cast on it"
                                        Warning_Box0(GUI_NearMsgString);
                                    }
                                }
                            }
                        }
                    }
                    else
                    {
                        cast_can_continue = Get_City_Target_For_Spell(stt_Friendly_City, &spell_target_idx, spell_idx, player_idx);
                    }
                    // ovr135:18D3  @@CE2AfterWhileCityEnchantmentAndPlayerIdx:
                    if(cast_can_continue == ST_TRUE)  // ...else @@END_CityEnchantment
                    {
                        if(
                            (player_idx == HUMAN_PLAYER_IDX)
                            ||
                            (_CITIES[spell_target_idx].owner_idx == HUMAN_PLAYER_IDX)
                            ||
                            (
                                (magic_set.enemy_spells == ST_TRUE)
                                &&
                                (SQUARE_EXPLORED(_CITIES[spell_target_idx].wx, _CITIES[spell_target_idx].wy, _CITIES[spell_target_idx].wp))
                                &&
                                (_players[HUMAN_PLAYER_IDX].Globals[DETECT_MAGIC] > 0)
                            )
                        )
                        {
                            g_ai_recompute_needed = ST_TRUE;
                            Play_City_Spell_Flic(spell_target_idx, spell_idx, player_idx);
                        }
                        if(spell_idx == spl_Summoning_Circle)
                        {
                            _players[player_idx].summon_wx = _CITIES[spell_target_idx].wx;
                            _players[player_idx].summon_wy = _CITIES[spell_target_idx].wy;
                            _players[player_idx].summon_wp = _CITIES[spell_target_idx].wp;
                        }
                        else
                        {
                            ptr_enchantments = (uint8_t *)&_CITIES[spell_target_idx].enchantments[0];
                            enchantments_idx = spell_data_table[spell_idx].ce_idx;
                            ptr_enchantments[enchantments_idx] = (player_idx + 1);
                        }
                        if(
                            (player_idx == HUMAN_PLAYER_IDX)
                            ||
                            (_CITIES[spell_target_idx].owner_idx == HUMAN_PLAYER_IDX)
                            ||
                            (
                                (magic_set.enemy_spells == ST_TRUE)
                                &&
                                (SQUARE_EXPLORED(_CITIES[spell_target_idx].wx, _CITIES[spell_target_idx].wy, _CITIES[spell_target_idx].wp))
                                &&
                                (_players[HUMAN_PLAYER_IDX].Globals[DETECT_MAGIC] > 0)
                            )
                        )
                        {
                            Show_Off_City_Spell(spell_target_idx, spell_idx, player_idx);
                        }
                        if((player_idx == HUMAN_PLAYER_IDX) && (spell_idx == spl_Natures_Eye))
                        {
                            Set_Square_Explored_Flags_Range(_CITIES[spell_target_idx].wx, _CITIES[spell_target_idx].wy, _CITIES[spell_target_idx].wp, 5);
                        }
                        if(spell_idx == spl_Consecration) { Apply_Consecration(spell_target_idx); }
                    }
                } break;  /* case scc_City_Enchantment_Positive: */

                case scc_Crafting_Spell:  // 11
                {

                    if(player_idx == HUMAN_PLAYER_IDX)
                    {

                        Play_Summon_Flic(-1, 3, player_idx);

                        item_list[0] = Activate_Item(MAX_ITEM_COUNT);

                        Process_Item_Pool(1, &item_list[0]);

                    }
                    else
                    {

                        item_list[0] = Activate_Item((136 - player_idx));

                        Player_Process_Item_Pool(player_idx, 1, &item_list[0]);

                    }

                    current_screen = scr_Main_Screen;

                    cast_can_continue = ST_TRUE;

                } break;

                // Chaos Rift, Cursed Lands, Evil Presence, Famine, Pestilence
                case scc_City_Enchantment_Negative:  //  3
                {
                    if(player_idx == HUMAN_PLAYER_IDX)
                    {

                        multi_purpose_value = ST_FALSE;

                        cast_can_continue = ST_TRUE;

                        while((multi_purpose_value == ST_FALSE) && (cast_can_continue == ST_TRUE))
                        {
                            cast_can_continue = Spell_Casting_Screen(stt_Enemy_City, &spell_target_idx, &wy, &wp, &target_wy, &target_wp, &spell_name[0]);
                            if(cast_can_continue == ST_TRUE)
                            {
                                ptr_enchantments = (uint8_t *)&_CITIES[spell_target_idx].enchantments[0];
                                if(ptr_enchantments[spell_data_table[spell_idx].ce_idx] > 0)
                                {
                                    Full_Draw_Main_Screen();
                                    stu_strcpy(GUI_NearMsgString, aThatCityAlread);  // "That city already has "
                                    stu_strcat(GUI_NearMsgString, spell_name);
                                    stu_strcat(GUI_NearMsgString, cnst_SpellError_2_2);  // " cast on it"
                                    Warning_Box0(GUI_NearMsgString);
                                }
                                else
                                {
                                    if(
                                        (spell_idx == spl_Evil_Presence)
                                        &&
                                        (_CITIES[spell_target_idx].owner_idx < _num_players)
                                        &&
                                        (_players[_CITIES[spell_target_idx].owner_idx].spellranks[sbr_Death] > 0)
                                    )
                                    {
                                        Full_Draw_Main_Screen();
                                        Farload_Data_Static(message_lbx_file__ovr135, 0, &GUI_NearMsgString[0], 26, 1, 150);  // "Evil Presence has no effect on cities whose controller can cast Death magic."
                                        Warning_Box0(GUI_NearMsgString);
                                    }
                                    else
                                    {
                                        multi_purpose_value = ST_TRUE;
                                    }
                                }
                            }
                        }
                    }
                    else
                    {
                        cast_can_continue = Get_City_Target_For_Spell(stt_Enemy_City, &spell_target_idx, spell_idx, player_idx);
                    }
                    if(cast_can_continue == ST_TRUE)
                    {
                        cast_can_continue = Apply_Automatic_Spell_Counters(spell_idx, spell_target_idx, player_idx, show_message_flag);
                    }
                    if(cast_can_continue == ST_TRUE)
                    {
                        if(
                            (player_idx == HUMAN_PLAYER_IDX)
                            ||
                            (_CITIES[spell_target_idx].owner_idx == HUMAN_PLAYER_IDX)
                            ||
                            (
                                (magic_set.enemy_spells == ST_TRUE)
                                &&
                                (SQUARE_EXPLORED(_CITIES[spell_target_idx].wx, _CITIES[spell_target_idx].wy, _CITIES[spell_target_idx].wp))
                                &&
                                (_players[HUMAN_PLAYER_IDX].Globals[DETECT_MAGIC] > 0)
                            )
                        )
                        {
                            g_ai_recompute_needed = ST_TRUE;
                            Allocate_Reduced_Map_2();
                            Mark_Block(_screen_seg);
                            Play_City_Spell_Flic(spell_target_idx, spell_idx, player_idx);
                        }
                        ptr_enchantments = (uint8_t *)&_CITIES[spell_target_idx].enchantments[0];
                        enchantments_idx = spell_data_table[spell_idx].ce_idx;
                        ptr_enchantments[enchantments_idx] = (player_idx + 1);  // PLAYER_NUM();
                        if(
                            (player_idx == HUMAN_PLAYER_IDX)
                            ||
                            (_CITIES[spell_target_idx].owner_idx == HUMAN_PLAYER_IDX)
                            ||
                            (
                                (magic_set.enemy_spells == ST_TRUE)
                                &&
                                (SQUARE_EXPLORED(_CITIES[spell_target_idx].wx, _CITIES[spell_target_idx].wy, _CITIES[spell_target_idx].wp))
                                &&
                                (_players[HUMAN_PLAYER_IDX].Globals[DETECT_MAGIC] > 0)
                            )
                        )
                        {
                            Show_Off_City_Spell(spell_target_idx, spell_idx, player_idx);
                        }
                    }
                    /* OGBUG  Change_Relations_For_Bad_City_Spell() is called even when the cast failed: a curse stopped by Apply_Automatic_Spell_Counters() still costs the relations penalty, and a cancelled Spell_Casting_Screen() leaves spell_target_idx = -1, so the OG reads _CITIES[-1].owner_idx (the bytes before the _CITIES block) as the defender */
                    /* HACK */  if((spell_target_idx >= 0) && (spell_target_idx < NUM_CITIES))  /* CLAUDE */  /* bounds the _CITIES[] read; out of range, ReMoM skips the call, where the OG still passes the garbage owner byte on to Change_Relations() */
                    {
                        Change_Relations_For_Bad_City_Spell(player_idx, spell_idx, spell_target_idx);
                    }
                } break;  /* case scc_City_Enchantment_Negative: */

                // Armageddon, Aura of Majesty, Awareness, Chaos Surge, Charm of Life, Crusade, Detect Magic, Doom Mastery, Eternal Night, Evil Omens, Great Wasting, Herb Mastery, Holy Arms, Just Cause, Life Force, Meteor Storms, Natures Awareness, Natures Wrath, Planar Seal, Suppress Magic, Time Stop, Tranquility, Wind Mastery, Zombie Mastery
                case scc_Global_Enchantment:  // 9
                {

                    g_ai_recompute_needed = ST_TRUE;

                    Play_Global_Spell_Flic(player_idx, spell_idx);

                    cast_can_continue = ST_TRUE;

                    ptr_enchantments = &_players[player_idx].Globals[0];

                    enchantments_idx = spell_data_table[spell_idx].oe_idx;

                    ptr_enchantments[enchantments_idx] = (player_idx + 1);

                    if(spell_idx == spl_Time_Stop)
                    {

                        g_timestop_player_num = (player_idx + 1);

                    }

                    if(spell_idx == spl_Natures_Awareness)
                    {

                        Cast_Natures_Awareness(player_idx);

                    }

                    if(spell_idx == spl_Holy_Arms)
                    {

                        Cast_Holy_Arms(player_idx);

                    }

                    if(spell_idx == spl_Crusade)
                    {

                        for(itr_units = 0; itr_units < _units; itr_units++)
                        {

                            if(_UNITS[itr_units].owner_idx == player_idx)
                            {

                                _UNITS[itr_units].Level = (int8_t)Calc_Unit_Level(itr_units);

                            }

                        }

                    }

                    if(spell_idx == spl_Awareness)
                    {

                        Cast_Awareness(player_idx);

                    }

                    Change_Relations_For_Enchantments(player_idx, spell_idx, 1);

                } break;

                // Animate Dead, Black Wind, Call The Void, Change Terrain, Chaos Channels, Corruption, Cracks Call, Death Wish, Disrupt, Earth Lore, Earth to Mud, Earthquake, Enchant Road, Great Unsummoning, Healing, Incarnation, Lycanthropy, Magic Vortex, Move Fortress, Natures Cures, Plane Shift, Raise Dead, Raise Volcano, Recall Hero, Resurrection, Spell Binding, Spell Of Mastery, Spell Of Return, Spell Ward, Stasis, Summon Champion, Summon Hero, Transmute, Wall of Stone, Warp Creature, Warp Node, Warp Wood, Word of Recall
                case scc_Special_Spell:  //  5
                {
                    g_ai_recompute_needed = ST_TRUE;
                    if(spell_idx == spl_Spell_Of_Return)
                    {
                        Cast_Spell_Of_Return(player_idx);  /* the OG does not store a result for Cast_Spell_Of_Return() */
                    }
                    if(spell_idx == spl_Corruption) { cast_can_continue = Cast_Corruption(player_idx); }
                    if(spell_idx == spl_Earth_Lore) { cast_can_continue = Cast_Earth_Lore(player_idx); }
                    if(spell_idx == spl_Change_Terrain) { cast_can_continue = Cast_Change_Terrain(player_idx); }
                    if(spell_idx == spl_Stasis) { cast_can_continue = Cast_Stasis(player_idx); }
                    if(spell_idx == spl_Natures_Cures) { cast_can_continue = Cast_Natures_Cures(player_idx); }
                    if(spell_idx == spl_Move_Fortress) { cast_can_continue = Cast_Move_Fortress(player_idx); }
                    if(spell_idx == spl_Transmute) { cast_can_continue = Cast_Transmute(player_idx); }
                    if(spell_idx == spl_Wall_Of_Stone) { cast_can_continue = Cast_Wall_Of_Stone(player_idx); }
                    if(spell_idx == spl_Earthquake) { cast_can_continue = Cast_Earthquake(player_idx); }
                    if(spell_idx == spl_Word_Of_Recall) { cast_can_continue = Cast_Word_Of_Recall(player_idx); }
                    if(spell_idx == spl_Enchant_Road) { cast_can_continue = Cast_Enchant_Road(player_idx); }
                    if(spell_idx == spl_Spell_Ward) { cast_can_continue = Cast_Spell_Ward(player_idx); }
                    if(spell_idx == spl_Spell_Binding)
                    {
                        /* OGBUG  Cast_Spell_Binding() sets no return value on any of its exits, but the OG stores its return register into cast_can_continue: the value is whatever the callee left there */
                        Cast_Spell_Binding(player_idx);
                        /* HACK */  cast_can_continue = Stack_Garbage();  /* CLAUDE */  /* stand-in for the callee's leftover AX; only read by the Nature's Wrath check below, which needs a Chaos or Death spell */
                    }
                    if(spell_idx == spl_Chaos_Channels) { cast_can_continue = Cast_Chaos_Channels(player_idx); }
                    if(spell_idx == spl_Warp_Node) { cast_can_continue = Cast_Warp_Node(player_idx); }
                    if(spell_idx == spl_Raise_Volcano) { cast_can_continue = Cast_Raise_Volcano(player_idx); }
                    if(spell_idx == spl_Call_The_Void) { cast_can_continue = Cast_Call_The_Void(player_idx); }
                    if(spell_idx == spl_Plane_Shift) { cast_can_continue = Cast_Plane_Shift(player_idx); }
                    if(spell_idx == spl_Resurrection)
                    {
                        /* OGBUG  Cast_Resurrection() returns 0 only on its early exit; its other paths set no return value, but the OG stores its return register into cast_can_continue: the value is whatever the callee left there */
                        Cast_Resurrection(player_idx);
                        /* HACK */  cast_can_continue = Stack_Garbage();  /* CLAUDE */  /* stand-in for the callee's leftover AX; only read by the Nature's Wrath check below, which needs a Chaos or Death spell */
                    }
                    if(spell_idx == spl_Incarnation)
                    {
                        /* OGBUG  Cast_Incarnation() returns 0 only on its early exit; its other paths set no return value, but the OG stores its return register into cast_can_continue: the value is whatever the callee left there */
                        Cast_Incarnation(player_idx);
                        /* HACK */  cast_can_continue = Stack_Garbage();  /* CLAUDE */  /* stand-in for the callee's leftover AX; only read by the Nature's Wrath check below, which needs a Chaos or Death spell */
                    }
                    if(spell_idx == spl_Great_Unsummoning) { cast_can_continue = Cast_Great_Unsummoning(player_idx); }
                    if(spell_idx == spl_Death_Wish) { cast_can_continue = Cast_Death_Wish(player_idx); }
                    if(spell_idx == spl_Black_Wind) { cast_can_continue = Cast_Black_Wind(player_idx); }
                    if(spell_idx == spl_Lycanthropy) { cast_can_continue = Cast_Lycanthropy(player_idx); }
                    if(spell_idx == spl_Summon_Hero)
                    {
                        /* OGBUG  Cast_Summon_Hero() returns 0 only on its early exit; its other paths set no return value, but the OG stores its return register into cast_can_continue: the value is whatever the callee left there */
                        Cast_Summon_Hero(player_idx, 1);
                        /* HACK */  cast_can_continue = Stack_Garbage();  /* CLAUDE */  /* stand-in for the callee's leftover AX; only read by the Nature's Wrath check below, which needs a Chaos or Death spell */
                    }
                    if(spell_idx == spl_Summon_Champion)
                    {
                        /* OGBUG  Cast_Summon_Hero() returns 0 only on its early exit; its other paths set no return value, but the OG stores its return register into cast_can_continue: the value is whatever the callee left there */
                        Cast_Summon_Hero(player_idx, 2);
                        /* HACK */  cast_can_continue = Stack_Garbage();  /* CLAUDE */  /* stand-in for the callee's leftover AX; only read by the Nature's Wrath check below, which needs a Chaos or Death spell */
                    }
                } break;  /* case scc_Special_Spell:  //  5 */

                // WIZARD:  Cruel Unminding, Drain Power, Spell Blast, Subversion
                case scc_Target_Wizard:  //  6
                case scc_Infusable_Spell:  // 17
                {
                    if(player_idx == HUMAN_PLAYER_IDX)
                    {
                        spell_target_idx = ST_FALSE;
                        // ; check if there are any valid targets for wizard
                        // ; spells (contacted and not banished)
                        for(itr_players = 1; itr_players < _num_players; itr_players++)
                        {

                            if(
                                (_players[HUMAN_PLAYER_IDX].Dipl.Contacted[itr_players] == ST_TRUE)
                                &&
                                (_FORTRESSES[itr_players].active == ST_TRUE)
                            )
                            {
                                spell_target_idx = ST_TRUE;
                            }
                        }
                        if(spell_target_idx == ST_TRUE)
                        {
                            cast_can_continue = ST_TRUE;
                            spell_target_idx = Target_Wizard_Screen(spell_idx);
                        }
                        else
                        {
                            cast_can_continue = ST_FALSE;
                            Farload_Data_Static(message_lbx_file__ovr135, 0, &GUI_NearMsgString[0], 27, 1, 150);  // "You have no contact with any other wizards. Your "
                            // ; already copied here...
                            far_strcpy(&spell_name[0], spell_data_table[spell_idx].name);
                            stu_strcat(GUI_NearMsgString, &spell_name[0]);
                            stu_strcat(GUI_NearMsgString, cnst_SpellError_4);  // " spell has failed."
                            Warning_Box0(GUI_NearMsgString);
                        }
                    }
                    else
                    {
                        cast_can_continue = Get_Wizard_Target_For_Spell(&spell_target_idx, spell_idx, player_idx);
                        if(cast_can_continue == ST_TRUE)
                        {
                            switch(spell_data_table[spell_idx].Param0)
                            {
                                case 0:  // Spell Blast
                                {

                                    // target wizard's mana spent
                                    /* OGBUG  the AI pays the target spell's BASE casting_cost - casting_cost_remaining (the human pays casting_cost_original - casting_cost_remaining in Target_Wizard_Screen()): too much when the target's cost was reduced (remaining starts below base), too little for a variable-power target spell (original above base); the mana_reserve test uses the same figure */
                                    blast_mana_cost = (spell_data_table[_players[spell_target_idx].casting_spell_idx].casting_cost - _players[spell_target_idx].casting_cost_remaining);

                                    if(_players[player_idx].mana_reserve >= blast_mana_cost)
                                    {

                                        if(spell_target_idx == HUMAN_PLAYER_IDX)
                                        {

                                            Fizzle_Spell_Popup(HUMAN_PLAYER_IDX, player_idx, _players[HUMAN_PLAYER_IDX].casting_spell_idx, aSpellBlast);  // "Spell Blast"

                                        }

                                        _players[player_idx].mana_reserve -= blast_mana_cost;

                                        if(_players[spell_target_idx].casting_spell_idx != spl_Spell_Of_Return)
                                        {

                                            _players[spell_target_idx].casting_spell_idx = 0;
                                            _players[spell_target_idx].casting_cost_remaining = 0;
                                            _players[spell_target_idx].casting_cost_original = 0;

                                        }
                                        else
                                        {

                                            _players[spell_target_idx].casting_cost_remaining = Casting_Cost(spell_target_idx, spl_Spell_Of_Return, ST_FALSE);

                                        }

                                    }

                                } break;
                                case 1:
                                {
                                    Apply_Cruel_Unminding(spell_target_idx);
                                } break;
                                case 2:
                                {
                                    Apply_Drain_Power(spell_target_idx);
                                } break;
                                case 3:
                                {
                                    Apply_Subversion(spell_target_idx);
                                } break;
                            }
                        }
                    }
                } break;

                // COMBAT:  Possession, Shatter

                // BOTH:  Disenchant Area, Disenchant True
                case scc_Disenchants:  // 19
                {

                    if(player_idx == HUMAN_PLAYER_IDX)
                    {

                        multi_purpose_value = ST_FALSE;

                        cast_can_continue = ST_TRUE;

                        Allocate_Reduced_Map_2();

                        Mark_Block(_screen_seg);

                        while((multi_purpose_value == ST_FALSE) && (cast_can_continue == ST_TRUE))
                        {

                            cast_can_continue = Spell_Casting_Screen(stt_Map_Square, &spell_target_idx, &wy, &wp, &target_wy, &target_wp, &spell_name[0]);

                            if(cast_can_continue == ST_TRUE)
                            {

                                multi_purpose_value = Square_Has_Disenchant_Target(spell_target_idx, wy, wp);

                                if(multi_purpose_value == ST_FALSE)
                                {

                                    Full_Draw_Main_Screen();

                                    Farload_Data_Static(message_lbx_file__ovr135, 0, &GUI_NearMsgString[0], 28, 1, 150);  // "There is nothing to dispel in that area."

                                    Warning_Box0(GUI_NearMsgString);
                                }

                            }

                        }

                    }
                    else
                    {

                        cast_can_continue = Get_Map_Square_Target_For_Spell(stt_Map_Square, &spell_target_idx, &wy, &wp, spell_idx, player_idx);

                    }

                    if(cast_can_continue == ST_TRUE)
                    {

                        multi_purpose_value = ST_FALSE;


                        if(player_idx == HUMAN_PLAYER_IDX)
                        {

                            multi_purpose_value = ST_TRUE;

                        }
                        else
                        {

                            for(itr_cities = 0; ((itr_cities < _cities) && (multi_purpose_value == ST_FALSE)); itr_cities++)
                            {


                                if((_CITIES[itr_cities].wx == spell_target_idx) && (_CITIES[itr_cities].wy == wy) && (_CITIES[itr_cities].wp == wp))
                                {

                                    if(
                                        (_CITIES[itr_cities].owner_idx == HUMAN_PLAYER_IDX)
                                        ||
                                        (
                                            (magic_set.enemy_spells == ST_TRUE)
                                            &&
                                            (SQUARE_EXPLORED(_CITIES[itr_cities].wx, _CITIES[itr_cities].wy, _CITIES[itr_cities].wp) != ST_FALSE)
                                            &&
                                            (_players[HUMAN_PLAYER_IDX].Globals[DETECT_MAGIC] > 0)
                                        )
                                    )
                                    {

                                        g_ai_recompute_needed = ST_TRUE;

                                        multi_purpose_value = ST_TRUE;

                                        Allocate_Reduced_Map_2();

                                        Mark_Block(_screen_seg);

                                    }

                                }

                            }

                        }

                        for(itr_units = 0; ((itr_units < _units) && (multi_purpose_value == ST_FALSE)); itr_units++)
                        {

                            if((_UNITS[itr_units].wx == spell_target_idx) && (_UNITS[itr_units].wy == wy) && (_UNITS[itr_units].wp == wp))
                            {

                                if(
                                    (_UNITS[itr_units].owner_idx == HUMAN_PLAYER_IDX)
                                    ||
                                    (
                                        (Square_Is_Scouted(_UNITS[itr_units].wx, _UNITS[itr_units].wy, _UNITS[itr_units].wp) != ST_FALSE)
                                        &&
                                        (magic_set.enemy_spells == ST_TRUE)
                                        &&
                                        (_players[HUMAN_PLAYER_IDX].Globals[DETECT_MAGIC] > 0)
                                    )
                                )
                                {

                                    multi_purpose_value = ST_TRUE;

                                    g_ai_recompute_needed = ST_TRUE;

                                    Allocate_Reduced_Map_2();

                                    Mark_Block(_screen_seg);

                                }

                            }

                        }

                        if(multi_purpose_value == ST_TRUE)
                        {
                            g_ai_recompute_needed = ST_TRUE;
                            Load_Spell_Sound(spell_idx);
                            Load_Spell_Anim(spell_idx);
                            Play_Spell_Anim(spell_target_idx, wy, wp);
                            Full_Draw_Main_Screen();
                            Release_Block(_screen_seg);
                        }

                        if(_players[player_idx].runemaster > 0)
                        {

                            _players[player_idx].casting_cost_original *= 2;

                        }

                        if(spell_idx == spl_Disenchant_True)
                        {

                            _players[player_idx].casting_cost_original *= 3;

                        }

                        Cast_Disenchant(spell_target_idx, wy, wp, player_idx, _players[player_idx].casting_cost_original);
                    }

                } break;

                // OVERLAND:  Disjunction, Disjunction True
                case scc_Disjunctions:  // 20
                {

                    if(player_idx == HUMAN_PLAYER_IDX)
                    {

                        cast_can_continue = Global_Enchantment_Screen(spell_idx, player_idx);

                    }
                    else
                    {

                        /* for a Disjunction, spell_target_idx is the target player and wy the index of the target overland enchantment */
                        cast_can_continue = AI_Pick_Disjunction_Target(&spell_target_idx, &wy, spell_idx, player_idx);

                        if(cast_can_continue == ST_TRUE)
                        {

                            if(_players[player_idx].runemaster > 0)
                            {

                                _players[player_idx].casting_cost_original *= 2;

                            }

                            if(spell_idx == spl_Disjunction_True)
                            {

                                _players[player_idx].casting_cost_original *= 3;

                            }

                            enchantments_idx = Get_Spell_For_Overland_Enchantment(wy);

                            item_list[0] = (_players[player_idx].casting_cost_original + Calculate_Dispel_Difficulty(spell_data_table[enchantments_idx].casting_cost, spell_target_idx, spell_data_table[enchantments_idx].magic_realm));

                            item_list[0] = ((_players[player_idx].casting_cost_original * 250) / item_list[0]);

                            if(Random(250) <= item_list[0])
                            {

                                ptr_enchantments = &_players[spell_target_idx].Globals[0];

                                ptr_enchantments[spell_data_table[enchantments_idx].Param0] = 0;

                                Fizzle_Spell_Popup(spell_target_idx, player_idx, enchantments_idx, aDisjunction);  // "Disjunction"
                                
                            }

                        }

                    }

                } break;

            }

        }

    }





    if(cast_can_continue == ST_TRUE)
    {
        multi_purpose_value = ST_UNDEFINED;

        for(itr_players = 0; itr_players < _num_players; itr_players++)
        {

            if((_players[itr_players].Globals[NATURES_WRATH] > 0) && (itr_players != player_idx))
            {

                multi_purpose_value = itr_players;

            }

        }

        /*
        BEGIN:  Nature's Wrath
        */
        {
            if(
                (multi_purpose_value >= 0) &&
                ((spell_data_table[spell_idx].magic_realm == sbr_Chaos) ||
                 (spell_data_table[spell_idx].magic_realm == sbr_Death)))
            {
                g_ai_recompute_needed = ST_TRUE;
                Apply_Natures_Wrath(player_idx);
            }
        }
        /*
            END:  Nature's Wrath
        */
    }

    _players[player_idx].casting_cost_remaining = 0;
    _players[player_idx].casting_cost_original = 0;
    _players[player_idx].casting_spell_idx = 0;

}


// WZD o135p06
/**
 * @brief Converts a global-enchantment slot index (a @c Globals[] array offset) into the
 *        corresponding spell index from @c spell_data_table[].
 *
 * @details
 * The game stores each wizard's active overland enchantments in @c _players[].Globals[], a
 * fixed-size array whose slots are identified by named constants (e.g., @c ETERNAL_NIGHT,
 * @c SUPPRESS_MAGIC). This function is the reverse lookup: given one of those slot indices it
 * returns the @c spl_* spell index that represents the same enchantment in @c spell_data_table[].
 *
 * The primary caller is the AI disjunction path in @c Cast_Spell_Overland() (case
 * @c scc_Disjunctions), which uses the slot index returned by @c AI_Pick_Disjunction_Target() to look up
 * the full spell record so it can compute dispel difficulty and perform the Fizzle notification.
 *
 * @param oe_idx  A @c Globals[] slot index (0–23) identifying the target overland enchantment.
 *                Valid values are the named constants ETERNAL_NIGHT through AWARENESS.
 *
 * @return The @c spl_* spell index corresponding to @p oe_idx, or 0 if @p oe_idx does
 *         not match any recognised slot.
 *
 * @bug (OGBUG) In the original assembly, any @p oe_idx value greater than 23 causes the
 *      jump table to fall through to @c @@Done, returning the value of the DX register at the
 *      point of the call — effectively an uninitialized/undefined value. The C port returns 0
 *      from the @c default branch instead, which is a safe approximation but differs from
 *      original behaviour.
 */
int16_t Get_Spell_For_Overland_Enchantment(int16_t oe_idx)
{

    switch(oe_idx)
    {
        case ETERNAL_NIGHT:     return spl_Eternal_Night;
        case EVIL_OMENS:        return spl_Evil_Omens;
        case ZOMBIE_MASTERY:    return spl_Zombie_Mastery;
        case AURA_OF_MAJESTY:   return spl_Aura_Of_Majesty;
        case WIND_MASTERY:      return spl_Wind_Mastery;
        case SUPPRESS_MAGIC:    return spl_Suppress_Magic;
        case TIME_STOP:         return spl_Time_Stop;
        case NATURES_AWARENESS: return spl_Natures_Awareness;
        case NATURES_WRATH:     return spl_Natures_Wrath;
        case HERB_MASTERY:      return spl_Herb_Mastery;
        case CHAOS_SURGE:       return spl_Chaos_Surge;
        case DOOM_MASTERY:      return spl_Doom_Mastery;
        case GREAT_WASTING:     return spl_Great_Wasting;
        case METEOR_STORMS:     return spl_Meteor_Storms;
        case ARMAGEDDON:        return spl_Armageddon;
        case TRANQUILITY:       return spl_Tranquility;
        case LIFE_FORCE:        return spl_Life_Force;
        case CRUSADE:           return spl_Crusade;
        case JUST_CAUSE:        return spl_Just_Cause;
        case HOLY_ARMS:         return spl_Holy_Arms;
        case PLANAR_SEAL:       return spl_Planar_Seal;
        case CHARM_OF_LIFE:     return spl_Charm_Of_Life;
        case DETECT_MAGIC:      return spl_Detect_Magic;
        case AWARENESS:         return spl_Awareness;
        default:
            /* ¿ OGBUG: If oe_idx > 23, the assembly jumps directly to @@Done, returning the value of DX on entry (uninitialized/undefined). ? */
            /* CLAUDE */  /* OGBUG: yes -- cmp bx, 23 / jbe is unsigned, so any oe_idx above 23 or below 0 skips the table and returns DX as it came in; the one caller passes the slot AI_Pick_Disjunction_Target() picked from the 24 */
            /* HACK */ return 0;
    }

}