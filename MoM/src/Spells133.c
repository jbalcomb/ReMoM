/*
    WIZARDS.EXE
        ovr133
*/

#include "../../STU/src/STU_DBG.h"
#include "../../STU/src/STU_GARB.h"

#include "../../MoX/src/Allocate.h"
#include "../../MoX/src/FLIC_Draw.h"
#include "../../MoX/src/Fields.h"
#include "../../MoX/src/GENDRAW.h"
#include "../../MoX/src/Graphics.h"
#include "../../MoX/src/LBX_Load.h"
#include "../../MoX/src/MOM_DAT.h"
#include "../../MoX/src/MOM_DEF.h"
#include "../../MoX/src/MOX_DAT.h"
#include "../../MoX/src/MOX_DEF.h"
#include "../../MoX/src/MOX_SET.h"
#include "../../MoX/src/MOX_T4.h"
#include "../../MoX/src/MOX_TYPE.h"
#include "../../MoX/src/SOUND.h"
#include "../../MoX/src/Timer.h"
#include "../../MoX/src/random.h"

#include "CMBTDEF.h"
#include "Combat.h"
#include "NEXTTURN.h"
#include "OverSpel.h"  /* Calculate_Dispel_Difficulty() */
#include "RACETYPE.h"
#include "SBookScr.h"
#include "Spellbook.h"
#include "Spells129.h"
#include "UNITTYPE.h"

#include "../../ext/stu_compat.h"

#include <assert.h>
#include <stdlib.h>

#include "Spells133.h"



// WZD  dseg:68FC                                                 BEGIN:  ovr133 - Initialized Data

// WZD  dseg:68FC
char cnst_CounterMsg1[] = "Your ";
// WZD  dseg:6902
char cnst_Apostrophe[] = "' ";
// WZD  dseg:6905
char cnst_Possessive[] = "'s ";
// WZD  dseg:6909
char cnst_CounterMsg2[] = " spell has caused ";
// WZD  dseg:691C
char cnst_CounterMsg3[] = "The power of ";
// WZD  dseg:6929
char cnst_CounterMsg7[] = "the ";
// WZD  dseg:692E
char cnst_Rlm1_Sorcery_2[] = "Sorcery";
// WZD  dseg:6936
char cnst_Rlm2_Chaos_2[] = "Chaos";
// WZD  dseg:693C
char cnst_Rlm0_Nature_2[] = "Nature";
// WZD  dseg:6943
char cnst_CounterMsg4[] = " Node has caused ";
// WZD  dseg:6955
char cnst_CounterMsg5[] = "your ";
// WZD  dseg:695B
char cnst_CounterMsg6[] = " spell to fizzle.";
// WZD  dseg:696D
char soundfx_lbx_file__ovr133__1of2[] = "soundfx";
// WZD  dseg:6975
char soundfx_lbx_file__ovr133__2of2[] = "SOUNDFX";
// WZD  dseg:697D
char monster_lbx_file__ovr133[] = "monster";
// WZD  dseg:6985
char specfx_lbx_file__ovr133[] = "specfx";
// WZD  dseg:698C
char cmbtfx_lbx_file__ovr133[] = "cmbtfx";

// WZD  dseg:6993 00                                              align 2

// WZD  dseg:6993                                                 END:  ovr133 - Initialized Data




/*
    WIZARDS.EXE  ovr133
*/

// WZD o133p01
void Apply_Warp_Creature(int16_t battle_unit_idx)
{
    int16_t warp = 0;
    warp = -2;
    /* OGBUG  never exits if the unit already has all three warp flags; the AI target scan skips warped units, but the human target picker doesn't, so a 4th human Warp Creature on the same unit that fails resistance hangs */
    while(warp < 0)
    {
        warp = Random(3);
        switch(warp)
        {
            case 1:
            {
                if((battle_units[battle_unit_idx].combat_effects & bue_Warped_Attack) == 0)
                {
                    battle_units[battle_unit_idx].combat_effects |= bue_Warped_Attack;
                }
                else
                {
                    warp = -1;
                }
            } break;
            case 2:
            {
                if((battle_units[battle_unit_idx].combat_effects & bue_Warped_Defense) == 0)
                {
                    battle_units[battle_unit_idx].combat_effects |= bue_Warped_Defense;
                }
                else
                {
                    warp = -2;
                }
            } break;
            case 3:
            {
                if((battle_units[battle_unit_idx].combat_effects & bue_Warped_Resist) == 0)
                {
                    battle_units[battle_unit_idx].combat_effects |= bue_Warped_Resist;
                }
                else
                {
                    warp = -3;
                }
            } break;
        }
    }
}


// WZD o133p02
/*
Wrack:
Death. Combat Enchantment. Casting Cost: 40 mana. Rare.
Wracks all non-death creatures with the agonies of darkness
every combat turn. All enemy figures that cannot resist this pain
lose one hit point.
*/
void Apply_Wrack(int16_t player_idx)
{
    // count of damages per battle unit
    int8_t Damage_Per_Unit_Array[MAX_BATTLE_UNIT_SLOT_COUNT] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } ;
    // populated with battle_unit_idx
    int8_t Damaged_Unit_Array[MAX_BATTLE_UNIT_SLOT_COUNT] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } ;
    int16_t screen_y = 0 ;
    int16_t screen_x = 0 ;
    int16_t figure_ctr = 0 ;  /// used to index Damaged_Unit_Array[]
    int16_t damage_types[NUM_DAMAGE_TYPES] = { 0, 0, 0 } ;
    uint32_t enchantments = 0 ;
    int16_t anim_size = 0 ;
    int16_t itr1 = 0 ;
    int16_t itr2 = 0;
    int16_t itr3 = 0;
    damage_types[0] = 1;
    damage_types[2] = 0;
    damage_types[1] = 0;
    figure_ctr = 0;
    for(itr1 = 0; itr1 < MAX_BATTLE_UNIT_SLOT_COUNT; itr1++)
    {
        Damage_Per_Unit_Array[itr1] = 0;
    }
    Mark_Block(_screen_seg);
    anim_size = Spell_Animation_Load_Graphics(spl_Wrack);
    // perform a resistance check for each figure of every enemy unit, storing the results into the local arrays
    for(itr1 = 0; itr1 < _combat_total_unit_count; itr1++)
    {
        enchantments = (_UNITS[battle_units[itr1].unit_idx].enchantments | battle_units[itr1].enchantments | battle_units[itr1].item_enchantments);
        /* OGBUG  a unit with Wraith Form (UE_WRAITH_FORM, 0x20, the bit the Magic Immunity ability has in Attribs_1) in its unit / battle / item enchantments is skipped, so Wraith Form shields it from Wrack */
        if(
            (battle_units[itr1].controller_idx != player_idx)
            &&
            (battle_units[itr1].status == bus_Active)
            &&
            // ((battle_units[itr1].enchantments & UE_WRAITH_FORM) == 0)  /* ; BUG: this enchantment should not help here */
            ((enchantments & UE_WRAITH_FORM) == 0)  /* CLAUDE */  /* REBUG */  /* asm: tests the OR of the three enchantment sets */
            &&
            ((battle_units[itr1].Attribs_1 & USA_IMMUNITY_DEATH) == 0)
        )
        {
            for(itr2 = 0; battle_units[itr1].figure_cnt > itr2; itr2++)
            {
                if(Combat_Resistance_Check(battle_units[itr1], 1, sbr_Death) > 0)
                {
                    /* OGBUG  Damaged_Unit_Array has 36 entries and no bound: failures 37 .. 40 are written over screen_y / screen_x (rewritten before use), the 41st over the low byte of figure_ctr, which drops back to this unit's index + 1 and later entries overwrite the start of the list */
                    // Damaged_Unit_Array[figure_ctr] = (int8_t)itr1;
                    /* HACK */  /* CLAUDE */  /* OG: entry 36 .. 39 is screen_y / screen_x, entry 40 is figure_ctr's low byte */
                    if(figure_ctr < MAX_BATTLE_UNIT_SLOT_COUNT)
                    {
                        Damaged_Unit_Array[figure_ctr] = (int8_t)itr1;
                    }
                    else if(figure_ctr == (MAX_BATTLE_UNIT_SLOT_COUNT + 4))
                    {
                        figure_ctr = itr1;
                    }
                    Damage_Per_Unit_Array[itr1] += 1;
                    figure_ctr++;
                }
            }
        }
    }
    for(itr1 = 0; (FLIC_Get_FrameCount(spell_animation_seg) + figure_ctr) > itr1; itr1++)
    {
        if(((FLIC_Get_FrameCount(spell_animation_seg) + figure_ctr) / 2) == itr1)
        {
            /* OGBUG  the list holds one entry per failed figure, and each entry deals the unit's whole failure count, so a unit with k failed figures takes k x k damage instead of k */
            for(itr2 = 0; itr2 < figure_ctr; itr2++)
            {
                if(Damage_Per_Unit_Array[Damaged_Unit_Array[itr2]] > 0)
                {
                    damage_types[0] = Damage_Per_Unit_Array[Damaged_Unit_Array[itr2]];
                    Battle_Unit_Commit_Damage(Damaged_Unit_Array[itr2], &damage_types[0]);
                }
            }
        // Set_Page_Off();
        // Combat_Screen_Draw();
        // for(itr3 = 0; itr3 < figure_ctr; itr3++)
        // {
        //     Combat_Grid_Screen_Coordinates(battle_units[Damaged_Unit_Array[itr3]].cgx, battle_units[Damaged_Unit_Array[itr3]].cgy, 4, 4, &screen_x, &screen_y);
        //     if(anim_size == 0)
        //     {
        //         screen_x -= 14;
        //         screen_y -= 21;
        //     }
        //     else
        //     {
        //         screen_x -= 28;
        //         screen_y -= 30;
        //     }
        //     Set_Animation_Frame(spell_animation_seg, (itr1 - itr3));
        //     Clipped_Draw(screen_x, screen_y, spell_animation_seg);
        // }
        // PageFlip_FX();
        }
        /* CLAUDE */  /* REBUG */  /* asm: the draw runs for every frame, not only the damage frame, and each figure's animation is drawn only while itr3 <= itr1 <= itr3 + frame count */
        Set_Page_Off();
        Combat_Screen_Draw();
        for(itr3 = 0; itr3 < figure_ctr; itr3++)
        {
            if(
                (itr3 <= itr1)
                &&
                ((itr3 + FLIC_Get_FrameCount(spell_animation_seg)) >= itr1)
            )
            {
                Combat_Grid_Screen_Coordinates(battle_units[Damaged_Unit_Array[itr3]].cgx, battle_units[Damaged_Unit_Array[itr3]].cgy, 4, 4, &screen_x, &screen_y);
                if(anim_size == 0)
                {
                    screen_x -= 14;
                    screen_y -= 21;
                }
                else
                {
                    screen_x -= 28;
                    screen_y -= 30;
                }
                Set_Animation_Frame(spell_animation_seg, (itr1 - itr3));
                Clipped_Draw(screen_x, screen_y, spell_animation_seg);
            }
        }
        PageFlip_FX();
    }
    Release_Block(_screen_seg);
}


// WZD o133p03
void Apply_Call_Lightning(int16_t player_idx)
{
    int16_t damage_types[NUM_DAMAGE_TYPES] = { 0, 0, 0 };
    int16_t bolts = 0;
    uint32_t enchantments = 0;
    int16_t tries = 0;
    int16_t itr = 0;
    for(itr = 0; itr < NUM_DAMAGE_TYPES; itr++)
    {
        damage_types[itr] = 0;
    }
    Mark_Block(_screen_seg);
    Spell_Animation_Load_Graphics(spl_Call_Lightning);
    Combat_Load_Spell_Sound_Effect(spl_Lightning_Bolt);
    bolts = (Random(3) + 2);
    tries = 0;
    /* OGBUG  each bolt picks Random(_combat_total_unit_count) up to 30 times and needs a living enemy plus Random(2) == 1, so with many dead or friendly entries in the battle list bolts are silently lost */
    while((bolts > 0) && (tries < 30))
    {
        tries++;
        itr = (Random(_combat_total_unit_count) -1);
        enchantments = (_UNITS[battle_units[itr].unit_idx].enchantments | battle_units[itr].enchantments | battle_units[itr].item_enchantments);
        /* OGBUG  a unit with Wraith Form (UE_WRAITH_FORM, 0x20, the bit the Magic Immunity ability has in Attribs_1) in its unit / battle / item enchantments is never picked; Magic Immune units are */
        if(
            (battle_units[itr].controller_idx != player_idx)
            &&
            (battle_units[itr].status == bus_Active)
            &&
            // ((battle_units[itr].enchantments & UE_WRAITH_FORM) == 0)
            ((enchantments & UE_WRAITH_FORM) == 0)  /* CLAUDE */  /* REBUG */  /* asm: tests the OR of the three enchantment sets */
            &&
            (Random(2) == 1)
        )
        {
            Mark_Time();
            /* OGBUG  the bolt's damage comes from spell_data_table[spl_Wall_Of_Stone] (spell 3), not from Call Lightning's own record */
            Compute_Battle_Unit_Damage_From_Spell(spl_Wall_Of_Stone, itr, &damage_types[0], 0);
            Animate_Lightning_Bolt(battle_units[itr].cgx, battle_units[itr].cgy, ST_UNDEFINED);
            Battle_Unit_Commit_Damage(itr, &damage_types[0]);
            Release_Time((Random(10) + 3));
            bolts--;
            tries = 0;
        }
    }
    Mark_Time();
    Release_Time(12);
    Release_Block(_screen_seg);
    /* OGBUG  no matching Mark_Block() here: Combat_Load_Spell_Sound_Effect() marks World_Data only when sound effects are on, so with them off this rolls World_Data's used size back to whatever older mark it holds, and later allocations from it can overwrite live data */
    Release_Block(World_Data);
}


// WZD o133p04
/*
MoM Spellbook
Page 22  (PDF Page 24)
"""
Life Drain:
Death. Instant Combat. Casting Cost: 10+ mana. Common.
Siphons life from a target unit and gives it to the spell caster (if
the spell caster is a hero) or converts the drained life into mana (if
the spell caster is a wizard) at an exchange rate of three mana
gained for one hit point drained. Note that if the spell caster is a
hero, his or her hit points are allowed to rise above their normal
limit for the duration of the battle! This spell is classified as a lifestealing
attack (see Special Unit Abilities). When additional mana
is spent on this spell, the target unit has a harder time resisting the
attack (every additional five mana spent on the spell lowers the
target’s resistance by one).
"""
*/
void Apply_Life_Drain(int16_t target_idx, int16_t damage_types[], int16_t caster_idx, int16_t mana)
{
    int16_t itr = 0;
    int16_t save_mod = 0;
    int16_t extra_save_bonus = 0;
    int16_t damage = 0;
    for(itr = 0; itr < NUM_DAMAGE_TYPES; itr++)
    {
        damage_types[itr] = 0;
    }
    extra_save_bonus = ((mana - spell_data_table[spl_Life_Drain].casting_cost) / 5);
    if(extra_save_bonus < 0)
    {
        extra_save_bonus = 0;
    }
    save_mod = -extra_save_bonus;
    damage = Combat_Resistance_Check(battle_units[target_idx], save_mod, sbr_Death);
    if(damage > 0)
    {
        damage_types[dt_Drain] = damage;
        if(caster_idx >= CASTER_IDX_BASE)
        {
            /* OGBUG: should use `_players[].mana_reserve`, not `_players[].spell_casting_skill` */
            _players[(caster_idx - CASTER_IDX_BASE)].spell_casting_skill += (damage * LIFE_DRAIN_MANA_PER_HIT_POINT);
        }
        else
        {
            Battle_Unit_Heal(caster_idx, damage, 1);
        }
    }
}


// WZD o133p05
void Wall_Rise(int16_t spell_idx, int16_t caster_idx)
{
    int16_t frame_count = 0;
    int16_t itr_cgx = 0;
    int16_t itr_cgy = 0;
    int16_t wall_type = 0;
    frame_count = 10;
    if(spell_idx == spl_Wall_Of_Stone)
    {
        wall_type = 0;
    }
    else if(spell_idx == spl_Wall_Of_Fire)
    {
        wall_type = 1;
    }
    else
    {
        wall_type = 2;
    }
    if(wall_type == 1)
    {
        frame_count -= 2;
    }
    Wall_Rise_Load(wall_type);
    _wall_rise_on = ST_TRUE;
    switch(wall_type)
    {
        case 0:
        {
            // mark the city as Walled, and mark all wall sections as intact
            // BUG: would also mark the center sections although there is no wall there (but the spell can't be cast in combat in v1.31 anyway)
            battlefield->walled = ST_TRUE;
            for(itr_cgy = 0; itr_cgy < 4; itr_cgy++)
            {
                for(itr_cgx = 0; itr_cgx < 4; itr_cgx++)
                {
                    battlefield->walls[itr_cgy][itr_cgx] = 1;
                }
            }
        } break;
        case 1:
        {
            /* OGBUG  sets only battlefield->wall_of_fire, no battlefield->city_enchantments slot; Combat_Cast_Disenchant() finds walls only through that slot, so a Wall of Fire cast in the battle is never dispelled */
            battlefield->wall_of_fire = ST_TRUE;
        } break;
        case 2:
        {
            /* OGBUG  sets only battlefield->wall_of_darkness, no battlefield->city_enchantments slot; Combat_Cast_Disenchant() finds walls only through that slot, so a Wall of Darkness cast in the battle is never dispelled */
            battlefield->wall_of_darkness = ST_TRUE;
        } break;
    }
    for(_wall_rise_frame = 0; _wall_rise_frame < frame_count; _wall_rise_frame++)
    {
        Set_Page_Off();
        Combat_Screen_Draw();
        Combat_Cast_Spell_Message(caster_idx, spell_idx);
        PageFlip_FX();
    }
    _wall_rise_on = ST_FALSE;
}


// WZD o133p06
void Combat_Spell_Counter_Message(int16_t caster_idx, int16_t type, int16_t spell_idx, char * title)
{
    char buffer[LEN_TEMP_STRING] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t hero_slot_idx = 0;
    int16_t itr_frames = 0;
    int16_t string_length = 0;
    char * caster_type_name = NULL;
    if(type == 5)
    {
        stu_strcpy(GUI_NearMsgString, cnst_CounterMsg3); /* "The power of " */
        if(battlefield->center_square_structure == CS_SorceryNode)
        {
            stu_strcat(GUI_NearMsgString, cnst_Rlm1_Sorcery_2); /* "Sorcery" */
        }
        else if(battlefield->center_square_structure == CS_ChaosNode)
        {
            stu_strcat(GUI_NearMsgString, cnst_Rlm2_Chaos_2); /* "Chaos" */
        }
        else if(battlefield->center_square_structure == CS_NatureNode)
        {
            stu_strcat(GUI_NearMsgString, cnst_Rlm0_Nature_2); /* "Nature" */
        }
        stu_strcat(GUI_NearMsgString, cnst_CounterMsg4); /* " Node has caused " */
    }
    else if(type == 0)
    {
        stu_strcpy(GUI_NearMsgString, cnst_CounterMsg1); /* "Your " */
        stu_strcat(GUI_NearMsgString, title);
        stu_strcat(GUI_NearMsgString, cnst_CounterMsg2); /* " spell has caused " */
    }
    else
    {
        stu_strcpy(GUI_NearMsgString, _players[type].name);
        string_length = (int16_t)stu_strlen(_players[type].name);
        if(_players[type].name[string_length - 1] == 's')
        {
            stu_strcat(GUI_NearMsgString, cnst_Apostrophe); /* "' " */
        }
        else
        {
            stu_strcat(GUI_NearMsgString, cnst_Possessive); /* "'s " */
        }
        stu_strcat(GUI_NearMsgString, title);
        stu_strcat(GUI_NearMsgString, cnst_CounterMsg2); /* " spell has caused " */
    }
    if(caster_idx == CASTER_IDX_BASE)
    {
        stu_strcat(GUI_NearMsgString, cnst_CounterMsg5); /* "your " */
    }
    else if(caster_idx < CASTER_IDX_BASE)
    {
        hero_slot_idx = _UNITS[battle_units[caster_idx].unit_idx].Hero_Slot;
        if(hero_slot_idx > -1)
        {
            stu_strcpy(buffer, _players[battle_units[caster_idx].controller_idx].Heroes[hero_slot_idx].name);
            stu_strcat(GUI_NearMsgString, buffer);
            string_length = (int16_t)stu_strlen(buffer);
            if(buffer[string_length - 1] == 's')
            {
                stu_strcat(GUI_NearMsgString, cnst_Apostrophe); /* "' " */
            }
            else
            {
                stu_strcat(GUI_NearMsgString, cnst_Possessive); /* "'s " */
            }
        }
        else
        {
            stu_strcat(GUI_NearMsgString, cnst_CounterMsg7); /* "the " */
            caster_type_name = *_unit_type_table[_UNITS[battle_units[caster_idx].unit_idx].type].name;
            stu_strcat(GUI_NearMsgString, caster_type_name);
            string_length = (int16_t)stu_strlen(caster_type_name);
            if(caster_type_name[string_length - 1] == 's')
            {
                stu_strcat(GUI_NearMsgString, cnst_Apostrophe); /* "' " */
            }
            else
            {
                stu_strcat(GUI_NearMsgString, cnst_Possessive); /* "'s " */
            }
        }
    }
    else
    {
        stu_strcat(GUI_NearMsgString, _players[caster_idx - CASTER_IDX_BASE].name);
        string_length = (int16_t)stu_strlen(_players[caster_idx - CASTER_IDX_BASE].name);
        if(_players[caster_idx - CASTER_IDX_BASE].name[string_length - 1] == 's')
        {
            stu_strcat(GUI_NearMsgString, cnst_Apostrophe); /* "' " */
        }
        else
        {
            stu_strcat(GUI_NearMsgString, cnst_Possessive); /* "'s " */
        }
    }
    stu_strcpy(buffer, spell_data_table[spell_idx].name);
    stu_strcat(GUI_NearMsgString, buffer);
    stu_strcat(GUI_NearMsgString, cnst_CounterMsg6); /* " spell to fizzle." */
    if(_auto_combat_flag == ST_FALSE)
    {
        Warn1(GUI_NearMsgString);
    }
    else
    {
        Play_Standard_Click();
        for(itr_frames = 0; itr_frames < 30; itr_frames++)
        {
            Mark_Time();
            Set_Page_Off();
            Combat_Screen_Draw();
            Combat_Spell_Counter_Message_Box_Draw();
            PageFlip_FX();
            Release_Time(2);
        }
    }
}


// WZD o133p07
int16_t Combat_Spell_Dispel_Attempt(int16_t dispel_strength, int16_t spell_cast, int16_t player_idx, int16_t magic_realm)
{
    int16_t chance = 0;
    int16_t difficulty = 0;
    difficulty = Calculate_Dispel_Difficulty(spell_cast, player_idx, magic_realm) + dispel_strength;
    chance = (int16_t)(((int32_t)250 * dispel_strength) / difficulty);
    if(Random(250) > chance)
    {
        return ST_FALSE;
    }
    return ST_TRUE;
}


// WZD o133p08
void Animate_Cracks_Call(int16_t cgx, int16_t cgy, int16_t caster_idx)
{
    int16_t frame = 0;
    int16_t frame_count = 0;  // DNE in Dasm
    if(SND_SpellCast != (SAMB_ptr)ST_UNDEFINED)
    {
        Play_Sound(SND_SpellCast, SND_SpellCast_size);
    }
    cmbt_cell_effect_cgx = cgx;
    cmbt_cell_effect_cgy = cgy;
    cmbt_cell_effect_seg = spell_animation_seg;
    cmbt_cell_effect_active = ST_TRUE;
    frame_count = FLIC_Get_FrameCount(spell_animation_seg);
    for(frame = 0; (frame_count * CELL_EFFECT_ANIM_HOLD) > frame; frame++)  /* HACK  to slow down the cycle */
    {
        cmbt_cell_effect_frame = frame;
        Set_Page_Off();
        Combat_Screen_Draw();
        Combat_Cast_Spell_Message(caster_idx, spl_Cracks_Call);
        PageFlip_FX();
    }
    cmbt_cell_effect_active = ST_FALSE;
}


// WZD o133p09
/*
    spl_Ice_Bolt, spl_Fire_Bolt, spl_Fireball, spl_Doom_Bolt
*/
void Combat_Spell_Animation_Bolt(int16_t cgx, int16_t cgy, int16_t spell_idx, int16_t caster_idx)
{
    int16_t sw_spell_idx = 0;
    int16_t cgy_add = 0;
    int16_t cgx_add = 0;
    int16_t frame_num = 0;
    int16_t screen_y = 0;
    int16_t screen_x = 0;
    int16_t frame_count = 0;
    Combat_Grid_Screen_Coordinates(cgx, cgy, 4, 4, &screen_x, &screen_y);
    sw_spell_idx = spell_idx;
    switch(sw_spell_idx)
    {
        case spl_Fire_Bolt:
        {
            screen_x -= 16;
            screen_y -= 20;
            cgx = (screen_x + 110);
            cgy = (screen_y - 66);
            cgx_add = -10;
            cgy_add = 6;
            frame_count = 11;
        } break;
        case spl_Fireball:
        {
            screen_x -= 14;
            screen_y -= 21;
            cgx = (screen_x + 110);
            cgy = (screen_y - 66);
            cgx_add = -10;
            cgy_add = 6;
            frame_count = 16;
        } break;
        case spl_Ice_Bolt:
        {
            screen_x -= 17;
            screen_y -= 20;
            cgx = (screen_x + 110);
            cgy = (screen_y - 110);
            cgx_add = -10;
            cgy_add = 10;
            frame_count = 11;
        } break;
        case spl_Doom_Bolt:
        {
            screen_x -= 14;
            screen_y -= 25;
            cgx = screen_x;
            cgy = (screen_y - 72);
            cgx_add = 0;
            cgy_add = 6;
            frame_count = 13;
        } break;
        default:
        {
            STU_DEBUG_BREAK();
        } break;
    }
    Set_Page_Off();
    Combat_Screen_Draw();
    Combat_Cast_Spell_Message(caster_idx, spell_idx);
    Copy_Off_To_Back();
    Mark_Block(_screen_seg);
    Spell_Animation_Load_Graphics(spell_idx);
    if(SND_SpellCast != (SAMB_ptr)ST_UNDEFINED)
    {
        Play_Sound(SND_SpellCast, SND_SpellCast_size);
    }
    for(frame_num = 0; frame_num < frame_count; frame_num++)
    {
        Mark_Time();
        if(spell_idx == spl_Fireball)
        {
            Set_Animation_Frame(spell_animation_seg, frame_num);
        }
        else if(spell_idx == spl_Doom_Bolt)
        {
            Set_Animation_Frame(spell_animation_seg, (frame_num / 4));
        }
        else
        {
            if((frame_count - 1) == frame_num)
            {
                Set_Animation_Frame(spell_animation_seg, 3);
            }
            else
            {
                Set_Animation_Frame(spell_animation_seg, (frame_num % 3));
            }
        }
        Set_Page_Off();
        Copy_Back_To_Off();
        if(frame_num > 10)
        {
            Clipped_Draw(screen_x, screen_y, spell_animation_seg);
            PageFlip_FX();
            Release_Time(2);
        }
        else
        {
            Clipped_Draw(cgx, cgy, spell_animation_seg);
            cgx += cgx_add;
            cgy += cgy_add;
            PageFlip_FX();
            Release_Time(1);
        }
    }
    Release_Block(_screen_seg);
    Combat_Compose_Background();
}


// WZD o133p10
/*
(spell_data_table[spell_idx].type != scc_Battlefield_Spell)
(spell_data_table[spell_idx].type != scc_Combat_Counter_Magic)
(spell_data_table[spell_idx].type != scc_Disenchants)
(spell_idx != spl_Raise_Dead)
(spell_idx != spl_Animate_Dead)
∴
Fireball, Fire Bolt, Ice Bolt, Doom Bolt;  Lightning Bolt;  Cracks Call
...
    spell_idx != spl_Fireball, spl_Fire_Bolt, spl_Ice_Bolt, spl_Doom_Bolt
    spell_idx != spl_Lightning_Bolt
    spell_idx != spl_Cracks_Call
    ...
        ¿ ..., Magic Vortex, ... ?
*/
void Combat_Spell_Animation_Default(int16_t cgx, int16_t cgy, int16_t anim_size, int16_t caster_idx, int16_t spell_idx)
{
    int16_t screen_y = 0;
    int16_t screen_x = 0;
    int16_t frame_count = 0;
    int16_t frame = 0;
    Combat_Grid_Screen_Coordinates(cgx, cgy, 4, 4, &screen_x, &screen_y);
    if(anim_size == 0)
    {
        screen_x -= 14;
        screen_y -= 25;
    }
    else
    {
        screen_x -= 28;
        screen_y -= 30;
    }
    if(SND_SpellCast != (SAMB_ptr)ST_UNDEFINED)
    {
        Play_Sound(SND_SpellCast, SND_SpellCast_size);
    }
    frame_count = FLIC_Get_FrameCount(spell_animation_seg);
    Reset_Animation_Frame(spell_animation_seg);
    for(frame = 0; frame < frame_count; frame++)
    {
        Mark_Time();
        Combat_Screen_Draw();
        Combat_Cast_Spell_Message(caster_idx, spell_idx);
        Clipped_Draw(screen_x, screen_y, spell_animation_seg);
        PageFlip_FX();
        Release_Time(2);
    }
}

// WZD o133p11
void Battle_Unit_Teleport(int16_t battle_unit_idx, int16_t cgx, int16_t cgy)
{
    int16_t fade_step_per_frame = 0;
    SAMB_ptr sound_seg = NULL;
    int16_t origin_cgy = 0;
    int16_t origin_cgx = 0;
    int16_t dst_screen_y = 0;
    int16_t dst_screen_x = 0;
    int16_t src_screen_y = 0;
    int16_t src_screen_x = 0;
    int16_t i = 0;
    uint32_t sound_seg_size = 0;
    /* Get screen coordinates for the unit's current (origin) position */
    Combat_Grid_Screen_Coordinates(battle_units[battle_unit_idx].cgx, battle_units[battle_unit_idx].cgy, 4, 4, &src_screen_x, &src_screen_y);
    /* Get screen coordinates for the teleport destination (target) */
    Combat_Grid_Screen_Coordinates(cgx, cgy, 4, 4, &dst_screen_x, &dst_screen_y);
    /* Adjust drawing offsets to center the unit sprite */
    src_screen_x -= 13;
    dst_screen_x -= 13;
    src_screen_y -= 27;
    dst_screen_y -= 27;
    /* Set animation speed based on user settings */
    if(magic_set.movement_animations != ST_FALSE)
    {
        fade_step_per_frame = 20;
    }
    else
    {
        fade_step_per_frame = 50;
    }
    /* Store original coordinates for math later */
    origin_cgx = battle_units[battle_unit_idx].cgx;
    origin_cgy = battle_units[battle_unit_idx].cgy;
    Mark_Block(World_Data);
    /* Handle teleport sound effect */
    if(magic_set.sound_effects == ST_TRUE)
    {
        Play_Sound(sound_silent_seg, sound_silent_seg_size);
        // SOUNDFX.LBX, 011  "TELEPOR2"  "Teleport"
        sound_seg = LBX_Reload_Next(soundfx_lbx_file__ovr133__1of2, SFX_Teleport, World_Data);
        sound_seg_size = lbxload_entry_length;
        Play_Sound(sound_seg, sound_seg_size);
    }
    /* Prepare for animation: capture unit image and hide the actual unit */
    Battle_Unit_Compose_Bitmap(battle_unit_idx);
    battle_units[battle_unit_idx].status = bus_Dead;
    Release_Block(World_Data);
    /* Teleport Animation Loop */
    /* i starts at 150 and decrements; used for cross-fade timing */
    for(i = 150; i > 0; i -= fade_step_per_frame)
    {
        Mark_Time();
        Set_Page_Off();
        Combat_Screen_Draw();
        /* Phase 1: Fade out from Origin (i from 150 down to 50) */
        if(i > 50)
        {
            Create_Picture(45, 42, scratch_bitmap_seg);
            Copy_Bitmap_To_Bitmap(scratch_bitmap_seg, battle_unit_scratch_seg);
            /* Vanish_Bitmap(bitmap, visibility_percent) */
            Vanish_Bitmap(scratch_bitmap_seg, i - 50);
            FLIC_Set_LoopFrame_1(scratch_bitmap_seg);
            Draw_Picture_Windowed(src_screen_x, src_screen_y, scratch_bitmap_seg);
        }
        /* Phase 2: Fade in at Target (i from 100 down to 0) */
        if(i <= 100)
        {
            Create_Picture(45, 42, scratch_bitmap_seg);
            Copy_Bitmap_To_Bitmap(scratch_bitmap_seg, battle_unit_scratch_seg);
            Vanish_Bitmap(scratch_bitmap_seg, 100 - i);
            FLIC_Set_LoopFrame_1(scratch_bitmap_seg);
            Draw_Picture_Windowed(dst_screen_x, dst_screen_y, scratch_bitmap_seg);
        }
        PageFlip_FX();
        Release_Time(2);
    }
    /* Finalize unit state and position */
    battle_units[battle_unit_idx].status = bus_Active;
    battle_units[battle_unit_idx].cgx = cgx;
    battle_units[battle_unit_idx].cgy = cgy;
    /* Adjust smooth-scrolling/target offsets so the unit doesn't "jump" visually after move */
    battle_units[battle_unit_idx].target_cgx -= (origin_cgx - cgx);
    battle_units[battle_unit_idx].target_cgy -= (origin_cgy - cgy);
    Set_Page_Off();
    Combat_Screen_Draw();
    PageFlip_FX();
}


// WZD o133p12
void Battle_Unit_Tunnel(int16_t battle_unit_idx, int16_t cgx, int16_t cgy)
{
    SAMB_ptr sound_seg = 0;
    int16_t origin_cgy = 0;
    int16_t origin_cgx = 0;
    int16_t dst_screen_y = 0;
    int16_t dst_screen_x = 0;
    int16_t src_screen_y = 0;
    int16_t src_screen_x = 0;
    int16_t i = 0;
    uint32_t sound_seg_size = 0;
    /* Calculate screen coordinates for the origin and target */
    Combat_Grid_Screen_Coordinates(battle_units[battle_unit_idx].cgx, battle_units[battle_unit_idx].cgy, 4, 4, &src_screen_x, &src_screen_y);
    Combat_Grid_Screen_Coordinates(cgx, cgy, 4, 4, &dst_screen_x, &dst_screen_y);
    /* Adjust drawing offsets (centering the figure) */
    src_screen_x -= 13;
    dst_screen_x -= 13;
    src_screen_y -= 27;
    dst_screen_y -= 27;
    origin_cgx = battle_units[battle_unit_idx].cgx;
    origin_cgy = battle_units[battle_unit_idx].cgy;
    Mark_Block(World_Data);
    if(magic_set.sound_effects == ST_TRUE)
    {
        /* Play sound effects for tunneling */
        Play_Sound(sound_silent_seg, sound_silent_seg_size);
        // SOUNDFX.LBX, 012  "TUNNEL V"  "Tunneling"
        sound_seg = LBX_Reload_Next(soundfx_lbx_file__ovr133__1of2, SFX_Tunneling, World_Data);
        sound_seg_size = lbxload_entry_length;
        Play_Sound(sound_seg, sound_seg_size);
    }
    /* Create the bitmap image of the unit for the animation */
    Battle_Unit_Compose_Bitmap(battle_unit_idx);
    Release_Block(World_Data);
    /* Set unit to dead/hidden status during the animation so the screen redraw doesn't show it at the grid pos */
    battle_units[battle_unit_idx].status = bus_Dead;
    /* Animation Part 1: Submerging at the origin */
    for(i = 4; i > 0; )
    {
        Mark_Time();
        Set_Page_Off();
        Combat_Screen_Draw();
        /* Prepare the figure bitmap with a "vanish" effect */
        Create_Picture(45, 42, scratch_bitmap_seg);
        Copy_Bitmap_To_Bitmap(scratch_bitmap_seg, battle_unit_scratch_seg);
        Vanish_Bitmap(scratch_bitmap_seg, i * 20); /* percent = 80, 60, 40, 20 */
        /* Set a window to clip the unit as it "sinks" into the ground */
        Set_Window(0, 0, 319, src_screen_y + 30);
        FLIC_Set_LoopFrame_1(scratch_bitmap_seg);
        /* Draw the unit sinking (Y position increases) */
        Draw_Picture_Windowed(src_screen_x, (src_screen_y + ((5 - i) * 5)), scratch_bitmap_seg);
        Reset_Window();
        PageFlip_FX();
        Release_Time(2);
        i--;
    }
    /* Final static frame at origin before jump */
    Set_Page_Off();
    Combat_Screen_Draw();
    PageFlip_FX();
    /* Animation Part 2: Emerging at the target destination */
    for(i = 0; i < 5; )
    {
        Mark_Time();
        Set_Page_Off();
        Combat_Screen_Draw();
        Create_Picture(45, 42, scratch_bitmap_seg);
        Copy_Bitmap_To_Bitmap(scratch_bitmap_seg, battle_unit_scratch_seg);
        Vanish_Bitmap(scratch_bitmap_seg, i * 20); /* percent = 0, 20, 40, 60, 80 */
        /* Set a window to clip the unit as it "rises" from the ground */
        Set_Window(0, 0, 319, dst_screen_y + 30);
        FLIC_Set_LoopFrame_1(scratch_bitmap_seg);
        /* Draw the unit rising (Y position decreases) */
        Draw_Picture_Windowed(dst_screen_x, ((dst_screen_y + 20) - (i * 5)), scratch_bitmap_seg);
        Reset_Window();
        PageFlip_FX();
        Release_Time(2);
        i++;
    }
    /* Finalize unit position and state */
    battle_units[battle_unit_idx].status = bus_Active;
    battle_units[battle_unit_idx].cgx = cgx;
    battle_units[battle_unit_idx].cgy = cgy;
    /* Update move target/destination relative to the jump distance */
    battle_units[battle_unit_idx].target_cgx -= (origin_cgx - cgx);
    battle_units[battle_unit_idx].target_cgy -= (origin_cgy - cgy);
    Set_Page_Off();
    Combat_Screen_Draw();
    PageFlip_FX();
}


// WZD ovr133p13
void Battle_Unit_Summon_Animation(int16_t battle_unit_idx, int16_t cgx, int16_t cgy, int16_t spell_idx, int16_t player_idx)
{
    int16_t uu_screen_x = 0;
    int16_t uu_screen_y = 0;
    int16_t screen_x = 0;
    int16_t screen_y = 0;
    int16_t anim_ctr = 0;
    cmbt_cell_effect_cgx = battle_units[battle_unit_idx].cgx;
    cmbt_cell_effect_cgy = battle_units[battle_unit_idx].cgy;
    Combat_Grid_Screen_Coordinates(cgx, cgy, 4, 4, &screen_x, &screen_y);
    uu_screen_x = (screen_x - 14);
    uu_screen_y = (screen_y - 25);
    screen_x -= 13;
    screen_y -= 27;
    Mark_Block(_screen_seg);
    Spell_Animation_Load_Graphics(spl_Fire_Elemental);
    cmbt_cell_effect_seg = spell_animation_seg;
    cmbt_cell_effect_active = ST_TRUE;
    Mark_Block(World_Data);
    if(magic_set.sound_effects == ST_TRUE)
    {
        Play_Sound(sound_silent_seg, sound_silent_seg_size);
        // SOUNDFX.LBX, 107  "SUMMON2 "  "Combat Summoning"
        SND_SpellCast = LBX_Reload_Next(soundfx_lbx_file__ovr133__2of2, SFX_CombatSummon, World_Data);
        SND_SpellCast_size = lbxload_entry_length;
    }
    else
    {
        SND_SpellCast = (SAMB_ptr)ST_UNDEFINED;
    }
    if(battle_units[battle_unit_idx].controller_idx == _combat_attacker_player)
    {
        battle_units[battle_unit_idx].target_cgx = 8;
    }
    else
    {
        battle_units[battle_unit_idx].target_cgx = 14;
    }
    battle_units[battle_unit_idx].target_cgy = 12;
    Battle_Unit_Compose_Bitmap(battle_unit_idx);
    battle_units[battle_unit_idx].status = bus_Dead;
    if(SND_SpellCast != (SAMB_ptr)ST_UNDEFINED)
    {
        Play_Sound(SND_SpellCast, SND_SpellCast_size);
    }
    for(anim_ctr = 0; anim_ctr < 16; anim_ctr++)
    {
        cmbt_cell_effect_frame = (anim_ctr * CELL_EFFECT_ANIM_HOLD);  /* HACK  to slow down the cycle */
        Mark_Time();
        if(anim_ctr == 14)
        {
            battle_units[battle_unit_idx].status = bus_Active;
        }
        Set_Page_Off();
        Combat_Screen_Draw();
        Combat_Cast_Spell_Message(player_idx, spell_idx);
        Create_Picture(45, 42, scratch_bitmap_seg);
        Copy_Bitmap_To_Bitmap(scratch_bitmap_seg, battle_unit_scratch_seg);
        if(
            (anim_ctr > 6)
            &&
            (anim_ctr < 14)
        )
        {
            Vanish_Bitmap(scratch_bitmap_seg, ((anim_ctr - 6) * 14));
            Set_Window(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, (screen_y + 30));
            FLIC_Set_LoopFrame_1(scratch_bitmap_seg);
            Draw_Picture_Windowed(screen_x, ((screen_y + 21) - ((anim_ctr - 6) * 3)), scratch_bitmap_seg);
            Reset_Window();
        }
        PageFlip_FX();
        Release_Time(2);
    }
    Set_Page_Off();
    Combat_Screen_Draw();
    PageFlip_FX();
    cmbt_cell_effect_active = ST_FALSE;
    Release_Block(_screen_seg);
    Release_Block(World_Data);
}


// WZD o133p14
void Animate_Lightning_Bolt(int16_t cgx, int16_t cgy, int16_t caster_idx)
{
    int16_t screen_y = 0;
    int16_t screen_x = 0;
    int16_t itr = 0;
    for(itr = 0; itr < 5; itr++)
    {
        Combat_Screen_Draw();
        if(caster_idx > ST_UNDEFINED)
        {
            Combat_Cast_Spell_Message(caster_idx, spl_Lightning_Bolt);
        }
        PageFlip_FX();
    }
    // ; repeast three redraws of the combat screen, with a Lightning Bolt spellcast message if Caster_ID is greater than -1, drawing a random frame of the loaded GUI_SpellAnimGFX@ each time, and initiating GUI_Spell_SFX@ playback on the first frame
    for(itr = 0; itr < 2; itr++)
    {
        Set_Page_Off();
        Combat_Screen_Draw();
        if(caster_idx > ST_UNDEFINED)
        {
            Combat_Cast_Spell_Message(caster_idx, spl_Lightning_Bolt);
        }
        Combat_Grid_Screen_Coordinates(cgx, cgy, 4, 4, &screen_x, &screen_y);
        if(itr == 0)
        {
            if(magic_set.sound_effects == ST_TRUE)
            {
                Play_Sound(SND_SpellCast, SND_SpellCast_size);
            }
        }
        Set_Animation_Frame(spell_animation_seg, (Random(4) - 1));
        Clipped_Draw(screen_x, (screen_y - 199), spell_animation_seg);  // DEDU  `- 199`?
        PageFlip_FX();
    }
    for(itr = 0; itr < 5; itr++)
    {
        Combat_Screen_Draw();
        if(caster_idx > ST_UNDEFINED)
        {
            Combat_Cast_Spell_Message(caster_idx, spl_Lightning_Bolt);
        }
        PageFlip_FX();
    }
    Set_Page_Off();
    Combat_Screen_Draw();
    PageFlip_FX();
}


// WZD o133p15
void Magic_Vortex_Create(int16_t player_idx, int16_t cgx, int16_t cgy)
{
    _vortexes[_vortex_count].cgx = cgx;
    _vortexes[_vortex_count].cgy = cgy;
    _vortexes[_vortex_count].move_cgx = cgx;
    _vortexes[_vortex_count].move_cgy = cgy;
    _vortexes[_vortex_count].stage = 0;
    _vortexes[_vortex_count].owner_idx = player_idx;
    _vortex_count++;
}


// segrax
// WZD o133p16
// drake178: CMB_SetVortexCursor()
/*
*/
/*

*/
void Vortex_Move_Screen_Assign_Mouse_Images(int vortex_idx)
{
    int16_t pointer_offset = 0;
    int16_t cgy = 0;
    int16_t screen_y = 0; 
    int16_t screen_x = 0;
    int16_t cgx = 0;  // _DI_
    int16_t movement_cost = 0;  // DNE in DAsm
    int16_t delta_x = 0;        // DNE in DAsm
    int16_t delta_y = 0;         // DNE in DAsm

    pointer_offset = 4;

    _combat_mouse_grid->image_num = crsr_RedCross;

    screen_x = Pointer_X() + pointer_offset;
    screen_y = Pointer_Y() + pointer_offset;

    frame_active_flag = ST_TRUE;

    frame_active_cgx = _vortexes[vortex_idx].cgx;
    frame_active_cgy = _vortexes[vortex_idx].cgy;

    frame_anim_cycle = ((frame_anim_cycle + 1) % 3);

    // if(screen_y <= (168 + pointer_offset))
    /* CLAUDE */ /* REBUG */ if((pointer_offset + SCREEN_YBOT_CMBT) > screen_y)  /* asm: mov ax, [bp+pointer_offset]; add ax, 168; cmp ax, [bp+screen_y]; jg short loc_B7E42 -- the grid scan runs only for screen_y < 172, not <= 172 */
    {

        frame_scanned_flag = ST_FALSE;

        cgx = Get_Combat_Grid_Cell_X(screen_x, screen_y);
        cgy = Get_Combat_Grid_Cell_Y(screen_x, screen_y);

        if(
            (_vortexes[vortex_idx].cgx != cgx)
            ||
            (_vortexes[vortex_idx].cgy != cgy)
        )
        {

            movement_cost = battlefield->MoveCost_Teleport[((cgy * COMBAT_GRID_WIDTH) + cgx)];
            delta_x = (cgx - _vortexes[vortex_idx].cgx);
            delta_y = (cgy - _vortexes[vortex_idx].cgy);

//             if(
//                 (battlefield->MoveCost_Teleport[cgx] != -1) // INF
//                 &&
//                 (abs((cgx - _vortexes[vortex_idx].cgx)) <= 1) &&
//                 (abs((cgy - _vortexes[vortex_idx].cgy)) <= 1)
//             )

            if(
                (movement_cost != INF)  /* CLAUDE: was `!= -1`; MoveCost_Teleport is now uint8_t so INF (0xFF) no longer sign-extends to -1 in movement_cost */
                &&
                (abs(delta_x) <= 1)
                &&
                (abs(delta_y) <= 1)
            )
            {

                frame_scanned_flag = ST_TRUE;
                frame_scanned_cgx = cgx;
                frame_scanned_cgy = cgy;

                _combat_mouse_grid->image_num = crsr_WingedBoot;

            }

        }

    }

    _combat_mouse_grid->center_offset = 2;
    _combat_mouse_grid->x1 = SCREEN_XMIN;
    _combat_mouse_grid->y1 = SCREEN_YMIN;
    _combat_mouse_grid->x2 = SCREEN_XMAX;
    _combat_mouse_grid->y2 = SCREEN_YMAX;

    Set_Mouse_List(1, _combat_mouse_grid);

}


// segrax
// WZD o133p17
// drake178: CMB_VortexPlayerMove()
void Vortex_Move_Screen(int vortex_idx)
{
    int16_t target_cgy = 0;
    int64_t grid_sx = 0; // TODO  explain why int64_t here
    int64_t grid_sy = 0;
    int16_t combat_grid_field = 0;
    int16_t input_field_idx = 0;
    int16_t leave_screen = 0;
    int16_t target_cgx = 0;  // _DI_
    
    if(
        (_vortexes[vortex_idx].owner_idx == HUMAN_PLAYER_IDX)
        &&
        (_auto_combat_flag == ST_FALSE)
    )
    {

        Clear_Fields();

        combat_grid_field = Add_Grid_Field(0, 0, 1, 1, 319, 168, &grid_sx, &grid_sy, ST_UNDEFINED);

        leave_screen = ST_FALSE;

        _active_battle_unit = ST_UNDEFINED;

        while(leave_screen == ST_FALSE)
        {

            Mark_Time();

            input_field_idx = Get_Input();

            if(input_field_idx == combat_grid_field)
            {

                target_cgx = Get_Combat_Grid_Cell_X((int16_t)(grid_sx + 4), (int16_t)(grid_sy + 4));
                target_cgy = Get_Combat_Grid_Cell_Y((int16_t)(grid_sx + 4), (int16_t)(grid_sy + 4));

                if(
                    (_vortexes[vortex_idx].cgx != target_cgx)
                    ||
                    (_vortexes[vortex_idx].cgy != target_cgy)
                )
                {

                    if(battlefield->MoveCost_Teleport[((target_cgy * COMBAT_GRID_WIDTH) + target_cgx)] != INF)  /* CLAUDE: was `!= -1`; MoveCost_Teleport is now uint8_t */
                    {

                        if(
                            (abs(target_cgx - _vortexes[vortex_idx].cgx) <= 1)
                            &&
                            (abs(target_cgy - _vortexes[vortex_idx].cgy) <= 1)
                        )
                        {

                            Vortex_Move_And_Attack(vortex_idx, target_cgx, target_cgy);

                            leave_screen = ST_TRUE;

                        }

                    }

                }

            }

            if(leave_screen == ST_FALSE)
            {

                Combat_Screen_Draw();

                Vortex_Move_Screen_Assign_Mouse_Images(vortex_idx);

                PageFlip_FX();

                Release_Time(2);

            }

        }

    }

}


// segrax
// WZD o133p18
// drake178: CMB_ProcessVortices()
/*
; processes the movement of magic votrices - 3 random
; moves, then one player selected one
;
; BUGs: the player can't move their vortex if actions
; are locked out, and the AI never gets its 4th move
*/
void Vortex_Combat_Round(void)
{
    int16_t tries = 0;
    int16_t curr_cgy = 0;
    int16_t curr_cgx = 0;
    int16_t next_cgy = 0;
    int16_t itr = 0;
    int16_t next_cgx = 0;
    int16_t dx = 0;
    int16_t vortex_idx = 0;  // _SI_

    if(magic_set.sound_effects == ST_TRUE)
    {
        Play_Sound(sound_silent_seg, sound_silent_seg_size);

        Mark_Block(World_Data);

        // SOUNDFX.LBX, 007  "FLYERS2 "  "Flyers, small"
        SND_SpellCast = LBX_Reload_Next(soundfx_lbx_file__ovr133__1of2, SFX_Flyer_S, World_Data);
        SND_SpellCast_size = lbxload_entry_length;

        Release_Block(World_Data);
    }

    for(vortex_idx = 0; vortex_idx < _vortex_count; vortex_idx++)
    {

        for(itr = 0; itr < 3; itr++)
        {

            curr_cgx = _vortexes[vortex_idx].cgx;
            curr_cgy = _vortexes[vortex_idx].cgy;

            next_cgx = curr_cgx;
            next_cgy = curr_cgy;

            // tries = 0;
            // while(tries < 50)
            // {

            //     if(
            //         (next_cgx != curr_cgx)
            //         ||
            //         (next_cgy != curr_cgy)
            //     )
            //     {

            //         if(
            //             (battlefield->MoveCost_Teleport[((next_cgy * COMBAT_GRID_WIDTH) + next_cgx)] != INF)  /* CLAUDE: was `!= ST_UNDEFINED` (== -1); MoveCost_Teleport is now uint8_t */
            //             &&
            //             (next_cgx >= 0)
            //             &&
            //             (next_cgx <= COMBAT_GRID_WIDTH)
            //             &&
            //             (next_cgy >= 0)
            //             &&
            //             (next_cgy <= COMBAT_GRID_HEIGHT)
            //         )
            //         {

            //             // ¿ BUGBUG  typo, should be 2 ...same or 1 adjacent in all 8 directions ...adjacent unit check does x<=1 and y<=1 separently ?
            //             if(DIST(next_cgx, _vortexes[vortex_idx].move_cgx, next_cgy, _vortexes[vortex_idx].move_cgy) > 1)
            //             {

            //                 break;

            //             }

            //         }

            //     }

            //     tries++;

            //     // Generate random next position
            //     // ... {1,2,3} - 2 = {-1,0,+1}
            //     // 3^2  {{-1,-1},{0,-1},{+1,-1}
            //     //      {{-1, 0},{0, 0},{+1, 0}
            //     //      {{-1,+1},{0,+1},{+1,+1}
            //     next_cgx = (curr_cgx + (Random(3) - 2));
            //     next_cgy = (curr_cgy + (Random(3) - 2));

            // }

            // assert( (next_cgx >= (curr_cgx - 1)) && (next_cgx <= (curr_cgx + 1)) );
            // assert( (next_cgy >= (curr_cgy - 1)) && (next_cgy <= (curr_cgy + 1)) );

            // // ¿ Do it, even if we never got valid values ?
            // Vortex_Move_And_Attack(vortex_idx, next_cgx, next_cgy);
            /* CLAUDE */  /* REBUG */  /* asm: one loop that re-rolls until the square differs from curr, is not INF in MoveCost_Teleport, passes the bounds tests, and is more than 1 (Manhattan) from move_cgx / move_cgy - only that last test gives up after 50 tries */
            tries = 0;
            /* OGBUG  MoveCost_Teleport[] is read before the bounds tests, and the tests are > COMBAT_GRID_WIDTH / > COMBAT_GRID_HEIGHT, so column COMBAT_GRID_WIDTH and row COMBAT_GRID_HEIGHT (one past the grid) are accepted and the vortex can move off the grid */
            while(
                (
                    (next_cgx == curr_cgx)
                    &&
                    (next_cgy == curr_cgy)
                )
                ||
                (battlefield->MoveCost_Teleport[((next_cgy * COMBAT_GRID_WIDTH) + next_cgx)] == INF)
                ||
                (next_cgx < 0)
                ||
                (next_cgx > COMBAT_GRID_WIDTH)
                ||
                (next_cgy < 0)
                ||
                (next_cgy > COMBAT_GRID_HEIGHT)
                ||
                (
                    (DIST(next_cgx, _vortexes[vortex_idx].move_cgx, next_cgy, _vortexes[vortex_idx].move_cgy) <= 1)
                    &&
                    (tries < 50)
                )
            )
            {
                tries++;
                next_cgx = (curr_cgx + (Random(3) - 2));
                next_cgy = (curr_cgy + (Random(3) - 2));
            }
            Vortex_Move_And_Attack(vortex_idx, next_cgx, next_cgy);

        }

        _vortexes[vortex_idx].move_cgx = _vortexes[vortex_idx].cgx;
        _vortexes[vortex_idx].move_cgy = _vortexes[vortex_idx].cgy;

        Vortex_Move_Screen(vortex_idx);

    }

}


// segrax
// WZD o133p19
// drake178: CMB_VortexMovement()
/*
; moves a Magic Vortex from its current location to the
; target square using an 8-step animation, processing its
; damage after reaching the destination
; prev coordinates are set to / used as next ones for
; the duration of the movement
*/
/*
Dasm shows 1:3 chance of lightning bolt, not 1:4 as stated in the manual and OSG.

*/
void Vortex_Move_And_Attack(int vortex_idx, int next_cgx, int next_cgy)
{
    int16_t prev_cgx = 0;
    int16_t prev_cgy = 0;
    uint32_t enchantments = 0;
    int16_t damage_types[3] = { 0, 0, 0 };
    int16_t delta_y = 0;
    int16_t delta_x = 0;
    int16_t itr = 0;  // _SI_
    int16_t battle_unit_idx = 0;  // _SI_
    struct s_MAGIC_VORTEX * vortex = 0;  // DNE in Dasm


    vortex = &_vortexes[vortex_idx];


    prev_cgx = vortex->cgx;
    prev_cgy = vortex->cgy;

    frame_active_flag = ST_FALSE;

    vortex->move_cgx = next_cgx;
    vortex->move_cgy = next_cgy;

    if(magic_set.sound_effects == ST_TRUE)
    {
        Play_Sound(SND_SpellCast, SND_SpellCast_size);
    }

    for(itr = 0; itr < 8; itr++)
    {
        vortex->stage = itr;
        Set_Page_Off();
        Combat_Screen_Draw();
        PageFlip_FX();
    }

    vortex->cgx = next_cgx;
    vortex->cgy = next_cgy;

    if(
        (next_cgx >= MIN_CGX_CITY)
        &&
        (next_cgx <= MAX_CGX_CITY)
        &&
        (next_cgy >= MIN_CGY_CITY)
        &&
        (next_cgy <= MAX_CGY_CITY)
    )
    {

        _combat_city_damage += 5;

    }

    vortex->move_cgx = prev_cgx;
    vortex->move_cgy = prev_cgy;

    vortex->stage = 0;

    for(battle_unit_idx = 0; battle_unit_idx < _combat_total_unit_count; battle_unit_idx++)
    {
        
        enchantments = (_UNITS[battle_units[battle_unit_idx].unit_idx].enchantments | battle_units[battle_unit_idx].enchantments | battle_units[battle_unit_idx].item_enchantments);

        if(
            (battle_units[battle_unit_idx].cgx == next_cgx)
            &&
            (battle_units[battle_unit_idx].cgy == next_cgy)
            &&
            ((battle_units[battle_unit_idx].Attribs_1 & USA_IMMUNITY_MAGIC) == 0)
            &&
            ((enchantments & UE_RIGHTEOUSNESS) == 0)
        )
        {

            damage_types[0] = 5;
            damage_types[1] = 0;
            damage_types[2] = 0;

            Battle_Unit_Commit_Damage(battle_unit_idx, &damage_types[0]);

        }

        delta_x = abs(battle_units[battle_unit_idx].cgx - next_cgx);
        delta_y = abs(battle_units[battle_unit_idx].cgy - next_cgy);

        if(
            (delta_x <= 1)
            &&
            (delta_y <= 1)
            &&
            (delta_x + delta_y != 0)
            &&
            (Random(3) == 1)
        )
        {

            Compute_Battle_Unit_Damage_From_Spell(spl_Lightning_Bolt, battle_unit_idx, &damage_types[0], 0);

            Battle_Unit_Commit_Damage(battle_unit_idx, &damage_types[0]);

        }

    }

}


// WZD o133p20
void Cast_Call_Chaos(int16_t caster_idx, int16_t anims_on)
{
    int16_t unit_cgy[MAX_BATTLE_UNIT_SLOT_COUNT] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t unit_cgx[MAX_BATTLE_UNIT_SLOT_COUNT] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t unit_anim_delay[MAX_BATTLE_UNIT_SLOT_COUNT] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    SAMB_ptr effect_anim[cce_MAX] = { ST_NULL, ST_NULL, ST_NULL, ST_NULL, ST_NULL, ST_NULL, ST_NULL, ST_NULL };
    int16_t effects[MAX_BATTLE_UNIT_SLOT_COUNT] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t screen_y = 0;
    int16_t screen_x = 0;
    int16_t player_idx = 0;
    int16_t effect_frame_count = 0;
    int16_t highest_frame_count = 0;
    int16_t frame = 0;
    int16_t battle_unit_idx = 0;
    /* OGBUG  effects[] is uninitialized; the anims-off path passes it to Apply_Call_Chaos() before it is filled */
    /* HACK */  for(battle_unit_idx = 0; battle_unit_idx < MAX_BATTLE_UNIT_SLOT_COUNT; battle_unit_idx++)
    /* HACK */  {
    /* HACK */      effects[battle_unit_idx] = Stack_Garbage();
    /* HACK */  }
    // MONSTER.LBX, 047  "BLANK"    ""
    // SPECFX.LBX, 003  "UNCHANT2"  "Life"
    // SPECFX.LBX, 002  "CHAOS"     "Chaos"
    // CMBTFX.LBX, 033  "FIREPILL"  "Fire Storm"
    // CMBTFX.LBX, 003  "WARPLITE"  "Warp Lightning"
    // CMBTFX.LBX, 004  "DISINTEG"  "disintegrate"
#define LOAD_ANIMS_LOCAL()                                                                                                  \
do {                                                                                                                        \
    effect_anim[cce_Nothing]        = LBX_Reload(     monster_lbx_file__ovr133, 47, _screen_seg);   /* no effect      */    \
    effect_anim[cce_Heal_5]         = LBX_Reload_Next( specfx_lbx_file__ovr133,  3, _screen_seg);   /* healing        */    \
    effect_anim[cce_Chaos_Channel]  = LBX_Reload_Next( specfx_lbx_file__ovr133,  2, _screen_seg);   /* chaos channels */    \
    effect_anim[cce_Warp_Creature]  = effect_anim[cce_Chaos_Channel];                               /* warp creature  */    \
    effect_anim[cce_Fire_Bolt_15]   = LBX_Reload_Next( cmbtfx_lbx_file__ovr133, 33, _screen_seg);   /* fire bolt      */    \
    effect_anim[cce_Warp_Lightning] = LBX_Reload_Next( cmbtfx_lbx_file__ovr133,  3, _screen_seg);   /* warp lightning */    \
    effect_anim[cce_Doom_Bolt]      = effect_anim[cce_Warp_Lightning];                              /* doom bolt      */    \
    effect_anim[cce_Disintegrate]   = LBX_Reload_Next( cmbtfx_lbx_file__ovr133,  4, _screen_seg);   /* disintegrate   */    \
} while(0)
    if(caster_idx >= CASTER_IDX_BASE)
    {
        player_idx = (caster_idx - CASTER_IDX_BASE);
    }
    else
    {
        player_idx = battle_units[caster_idx].controller_idx;
    }
    highest_frame_count = 0;
    if(anims_on == ST_FALSE)
    {
        Apply_Call_Chaos(player_idx, &effects[0]);  /* OGBUG: the effect array is not yet filled out */
        return;
    }
    Copy_On_To_Off_Page();
    Copy_Off_To_Back();
    for(battle_unit_idx = 0; battle_unit_idx < _combat_total_unit_count; battle_unit_idx++)
    {
        if(
            (battle_units[battle_unit_idx].controller_idx != player_idx)
            &&
            (battle_units[battle_unit_idx].status == bus_Active)
        )
        {
            unit_anim_delay[battle_unit_idx] = (Random(5) - 1);
            unit_cgx[battle_unit_idx] = battle_units[battle_unit_idx].cgx;
            unit_cgy[battle_unit_idx] = battle_units[battle_unit_idx].cgy;
        }
        else
        {
            unit_anim_delay[battle_unit_idx] = ST_UNDEFINED;
        }
    }
    Combat_Compose_Background();
    Set_Page_Off();
    Combat_Screen_Draw();
    PageFlip_FX();
    Copy_On_To_Off_Page();
    Copy_Off_To_Back();
    Save_ScreenSeg();
    LOAD_ANIMS_LOCAL();
    for(battle_unit_idx = 0; battle_unit_idx < _combat_total_unit_count; battle_unit_idx++)
    {
        effects[battle_unit_idx] = (Random(8) - 1);
        effect_frame_count = FLIC_Get_FrameCount(effect_anim[effects[battle_unit_idx]]);
        if(effect_frame_count > highest_frame_count)
        {
            highest_frame_count = effect_frame_count;
        }
    }
    if(magic_set.sound_effects == ST_TRUE)
    {
        Combat_Load_Spell_Sound_Effect(spl_Call_Chaos);
        if(SND_SpellCast != (SAMB_ptr)ST_UNDEFINED)
        {
            Play_Sound(SND_SpellCast, SND_SpellCast_size);
        }
    }
    for(frame = 0; (highest_frame_count + 4) > frame; frame++)
    {
        Mark_Time();
        Set_Page_Off();
        if(((highest_frame_count + 4) / 2) == frame)
        {
            Restore_ScreenSeg();
            Apply_Call_Chaos(player_idx, &effects[0]);
            /* OGBUG: the background is not redrawn, so the following lines are useless */
            Set_Page_Off();
            Combat_Screen_Draw();
            Combat_Cast_Spell_Message(caster_idx, spl_Call_Chaos);
            Copy_Off_To_Back();
            Save_ScreenSeg();
            LOAD_ANIMS_LOCAL();
        }
        Copy_Back_To_Off();
        for(battle_unit_idx = 0; battle_unit_idx < _combat_total_unit_count; battle_unit_idx++)
        {
            if(unit_anim_delay[battle_unit_idx] > ST_UNDEFINED)
            {
                Combat_Grid_Screen_Coordinates(unit_cgx[battle_unit_idx], unit_cgy[battle_unit_idx], 4, 4, &screen_x, &screen_y);
                /* OGBUG: the Healing animation is also large, so should also have `(effects[battle_unit_idx] == cce_Heal_5)` */
                if(
                    (effects[battle_unit_idx] == cce_Chaos_Channel)
                    ||
                    (effects[battle_unit_idx] == cce_Warp_Creature)
                    ||
                    (effects[battle_unit_idx] == cce_Doom_Bolt)
                )
                {
                    screen_x -= 28;
                    screen_y -= 30;
                }
                else
                {
                    screen_x -= 14;
                    screen_y -= 27;
                }
                if(
                    ((frame - unit_anim_delay[battle_unit_idx]) < highest_frame_count)
                    &&
                    ((frame - unit_anim_delay[battle_unit_idx]) >= 0)
                )
                {
                    if(FLIC_Get_FrameCount(effect_anim[effects[battle_unit_idx]]) > (frame - unit_anim_delay[battle_unit_idx]))
                    {
                        Set_Animation_Frame(effect_anim[effects[battle_unit_idx]], (frame - unit_anim_delay[battle_unit_idx]));
                        Clipped_Draw(screen_x, screen_y, effect_anim[effects[battle_unit_idx]]);
                    }
                }
            }
        }
        PageFlip_FX();
        Release_Time(2);
    }
    Restore_ScreenSeg();
    Combat_Compose_Background();
}

// WZD o133p21
/*
...all enemy units.
Individual units may be randomly subjected to one of the following effects:
nothing, healing of five hits of damage, chaos channels, warp creature, fire bolt of strength 15, warp lightning, doom bolt or disintegrate.
*/
void Apply_Call_Chaos(int16_t player_idx, int16_t effects[])
{
    int16_t resist_fails = 0;
    int16_t damage_types[NUM_DAMAGE_TYPES] = { 0, 0, 0 };  /* OGBUG  damage_types[] is uninitialized */
    int16_t battle_unit_idx = 0;
    /* OGBUG  damage_types[] is uninitialized */
    /* HACK */  damage_types[0] = Stack_Garbage();
    /* HACK */  damage_types[1] = Stack_Garbage();
    /* HACK */  damage_types[2] = Stack_Garbage();
    for(battle_unit_idx = 0; battle_unit_idx < _combat_total_unit_count; battle_unit_idx++)
    {
        if(
            (battle_units[battle_unit_idx].controller_idx != player_idx)
            &&
            (battle_units[battle_unit_idx].status == bus_Active)
        )
        {
            switch(effects[battle_unit_idx])
            {
                case cce_Nothing:
                {
                    // "nothing"
                } break;
                case cce_Heal_5:
                {
                    if(battle_units[battle_unit_idx].race != rt_Death)
                    {
                        Battle_Unit_Heal(battle_unit_idx, 5, ST_FALSE);
                    }
                } break;
                case cce_Chaos_Channel:
                {
                    if(Unit_Is_Normal(battle_units[battle_unit_idx].unit_idx) != ST_FALSE)
                    {
                        Apply_Chaos_Channels(battle_units[battle_unit_idx].unit_idx);
                    }
                } break;
                case cce_Warp_Creature:
                {
                    resist_fails = Combat_Resistance_Check(battle_units[battle_unit_idx], -1, sbr_Chaos);
                    if(resist_fails > 0)
                    {
                        Apply_Warp_Creature(battle_unit_idx);
                    }
                } break;
                case cce_Fire_Bolt_15:
                {
                    Compute_Battle_Unit_Damage_From_Spell(spl_Fire_Bolt, battle_unit_idx, &damage_types[0], 15);
                    Battle_Unit_Commit_Damage(battle_unit_idx, damage_types);
                } break;
                case cce_Warp_Lightning:
                {
                    Compute_Battle_Unit_Damage_From_Spell(spl_Warp_Lightning, battle_unit_idx, &damage_types[0], 0);
                    Battle_Unit_Commit_Damage(battle_unit_idx, damage_types);
                } break;
                case cce_Doom_Bolt:
                {
                    Compute_Battle_Unit_Damage_From_Spell(spl_Doom_Bolt, battle_unit_idx, &damage_types[0], 0);
                    Battle_Unit_Commit_Damage(battle_unit_idx, damage_types);
                } break;
                case cce_Disintegrate:
                {
                    /* OGBUG  a resisting unit still gets Battle_Unit_Commit_Damage(), with whatever damage_types[] the previous fire bolt / warp lightning / doom bolt in this cast left (or never-initialized stack, if none) */
                    if(Combat_Effective_Resistance(battle_units[battle_unit_idx], sbr_Chaos) < 10)
                    {
                        damage_types[dt_Normal] = 0;
                        damage_types[dt_Drain] = 0;
                        damage_types[dt_Doom] = 200;
                    }
                    Battle_Unit_Commit_Damage(battle_unit_idx, damage_types);
                } break;
            }
        }
    }
}
