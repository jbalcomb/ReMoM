/*
    Lair

    WIZARDS.EXE
        ovr083

BACKGRND.LBX
    LCONFIRM    lair confirm borde
    LCONFIRM    lair bottom w/butt
    LCONFIRM    lair bottom wo/but

NOTE: IDGI, but the FanDom MoM Wiki uses the term "Encounter Zone"
*/

#include "../../MoX/src/Allocate.h"
#include "../../MoX/src/FLIC_Draw.h"
#include "../../MoX/src/Fields.h"
#include "../../MoX/src/Fonts.h"
#include "../../MoX/src/GENDRAW.h"
#include "../../MoX/src/Graphics.h"
#include "../../MoX/src/LBX_Load.h"
#include "../../MoX/src/MOX_DAT.h"  /* _screen_seg */
#include "../../MoX/src/MOX_SET.h"  /* magic_set */
#include "../../MoX/src/Util.h"
#include "../../MoX/src/paragrph.h"
#include "../../MoX/src/random.h"
#include "../../MoX/src/SOUND.h"

#include "CITYCALC.h"
#include "City_ovr55.h"
#include "Combat.h"
#include "HIRE.h"
#include "ItemMake.h"
#include "ItemScrn.h"
#include "MainScr.h"
#include "MainScr_Maps.h"
#include "NEXTTURN.h"
#include "Spellbook.h"
#include "Spells128.h"
#include "UNITTYPE.h"
#include "WZD_o059.h"

#include <stdlib.h>

#include "../../ext/stu_compat.h"

#include "Lair.h"



// WZD dseg:4AB4                                                 ¿ BEGIN: ovr083 - Strings ?

// WZD dseg:4AE5
char cnst_ZeroString_0[] = "";

// WZD dseg:4B51
char cnst_Reward_Msg_9[] = "s";

// WZD dseg:4AE0
char cnst_Tower[] = "tower";
// WZD dseg:4AE6
char cnst_ChaosNode[] = "chaos node";
// WZD dseg:4AF1
char cnst_NatureNode[] = "nature node";
// WZD dseg:4AFD
char cnst_SorceryNode[] = "sorcery node";
// WZD dseg:4B0A
char cnst_Cave[] = "mysterious cave";
// WZD dseg:4B1A
char cnst_Dungeon[] = "dungeon";
// WZD dseg:4B22
char cnst_AncientTmpl[] = "ancient temple";
// WZD dseg:4B31
char cnst_Keep[] = "abandoned keep";
// WZD dseg:4B40
char cnst_Lair[] = "monster lair";
// WZD dseg:4B4D
char cnst_Ruins[] = "ruins";
// WZD dseg:4B53
char cnst_FallenTmpl[] = "fallen temple";



// WZD dseg:4B61
char cnst_EZ_Indef1[] = "a";
// WZD dseg:4B63
char cnst_EZ_Indef2[] = "an";
// WZD dseg:4B66
char cnst_EZ_Indef3[] = "some";


// WZD dseg:4AB4
char * TBL_EZ_Names[] =
{
    cnst_Tower,
    cnst_ChaosNode,
    cnst_NatureNode,
    cnst_SorceryNode,
    cnst_Cave,
    cnst_Dungeon,
    cnst_AncientTmpl,
    cnst_Keep,
    cnst_Lair,
    cnst_Ruins,
    cnst_FallenTmpl
};

// WZD dseg:4ACA
char * TBL_EZ_Indefinites[] = 
{
    cnst_EZ_Indef1,
    cnst_EZ_Indef1,
    cnst_EZ_Indef1,
    cnst_EZ_Indef1,
    cnst_EZ_Indef1,
    cnst_EZ_Indef1,
    cnst_EZ_Indef2,
    cnst_EZ_Indef2,
    cnst_EZ_Indef1,
    cnst_EZ_Indef3,
    cnst_EZ_Indef1
};


// WZD dseg:4B6B
char music_lbx_file__ovr083[] = "MUSIC";

// WZD dseg:4B71
char cnst_EZ_Msg_1[] = "You have found ";
// WZD dseg:4B7F
char cnst_EZ_Msg_2[] = " ";
// WZD dseg:4B81
char cnst_Dot6[] = ".";

// WZD dseg:4B83
char cnst_EZ_Msg_3[] = "  Scouts have spotted ";
// WZD dseg:4B9A
char cnst_EZ_Msg_4[] = " within the ";
// WZD dseg:4BA7
char cnst_EZ_Msg_5[] = ".  Do you wish to enter?";

// WZD dseg:4BC0
char reload_lbx_file__ovr083[] = "RELOAD";
// WZD dseg:4BC7
char cnst_RESOURCE_File[] = "RESOURCE";

// WZD dseg:4BD0
char cnst_Reward_Msg_1[] = "Inside you find ";
// WZD dseg:4BE1
char cnst_Reward_Msg_2[] = "absolutely nothing";
// WZD dseg:4BF4
char cnst_Reward_Msg_3[] = " gold";
// WZD dseg:4BFA
char cnst_Reward_Msg_4[] = " mana crystals";
// WZD dseg:4C09
char cnst_Reward_Msg_5[] = "a prisoner";
// WZD dseg:4C14
char cnst_Reward_Msg_6[] = " spell";
// WZD dseg:4C1B
char cnst_Reward_Msg_7[] = " spell book";
// WZD dseg:4C27
char cnst_Reward_Msg_8[] = "a retort of ";
// WZD dseg:4C34
char cnst_And[] = " and ";
// WZD dseg:4C3A
char cnst_Comma[] = ", ";

// WZD dseg:4C3D
char cnst_HOTKEY_Y_2[] = "Y";
// WZD dseg:4C3F
char cnst_HOTKEY_N_3[] = "N";
// WZD dseg:4C41
char cnst_HOTKEY_EscE[] = "\x1B";

// WZD dseg:4C43 00                                              db    0

// WZD dseg:4C43                                                 ¿ END: ovr083 - Strings ?



// WZD dseg:C2FC                                                 ¿ BEGIN" ovr083 - Uninitialized Data ?

// WZD dseg:C2FC
char * lair_message_box_text;
// WZD dseg:C2FE
int16_t lair_confirm_buttons_flag;

// WZD dseg:C2FE                                                 ¿ END" ovr083 - Uninitialized Data ?




// WZD o083p01
// DEDU  ¿ ~Lair_At_Square() ? ¿ ever tested for anything but !-1 ?
/* CLAUDE */  /* yes: the move path keeps the index (MainScr.c, _combat_environ_idx = lair_idx); the other callers only compare it with -1 */
int16_t Square_Has_Lair(int16_t wx, int16_t wy, int16_t wp)
{
    int16_t square_has_lair;
    int16_t itr_lairs;

    square_has_lair = ST_UNDEFINED;

    for(itr_lairs = 0; ((itr_lairs < NUM_LAIRS) && (square_has_lair == ST_UNDEFINED)); itr_lairs++)
    {
        if((_LAIRS[itr_lairs].wp == wp) && (_LAIRS[itr_lairs].intact == ST_TRUE) && (_LAIRS[itr_lairs].wy == wy) && (_LAIRS[itr_lairs].wx == wx))
        {
            square_has_lair = itr_lairs;
        }
    }

    return square_has_lair;
}

// WZD o083p02
void Clear_Lair(int16_t lair_idx)
{
    int16_t status;
    int16_t itr_lairs;

    _LAIRS[lair_idx].intact = ST_FALSE;

    // For Towers, clear the other side, as well.
    if(_LAIRS[lair_idx].type == lt_Tower)
    {
        status = ST_UNDEFINED;
        for(itr_lairs = 0; ((itr_lairs < NUM_LAIRS) && (status == ST_UNDEFINED)); itr_lairs++)
        {
            if(_LAIRS[itr_lairs].intact == ST_TRUE)
            {
                if((_LAIRS[itr_lairs].wy == _LAIRS[lair_idx].wy) && (_LAIRS[itr_lairs].wx == _LAIRS[lair_idx].wx))
                {
                    _LAIRS[itr_lairs].intact = ST_FALSE;
                    status = ST_FALSE;
                }
            }
        }
    }

}


// WZD o083p03
/* OGBUG: dead code -- no caller */
int16_t Lair_Combat_At_Square(int16_t player_idx, int16_t wx, int16_t wy, int16_t wp)
{
    int16_t lair_idx = 0;
    int16_t status = 0;

    lair_idx = Square_Has_Lair(wx, wy, wp);

    status = ST_TRUE;

    if(lair_idx != -1) { status = Lair_Combat(lair_idx, player_idx); }

    return status;
}

// WZD o083p04
/*
returns 1 if cleared, 0 if not, 99 if cancelled
*/
int16_t Lair_Combat(int16_t lair_idx, int16_t player_idx)
{
    int16_t reward_specials[2] = { 0, 0 };
    int16_t reward_special_count = 0;
    SAMB_ptr sound_seg = 0;
    int16_t previous_screen = 0;
    int16_t total_rewards = 0;
    int16_t reward_hero = 0;
    int16_t hero_slot = 0;
    int16_t reward_spell = 0;
    int16_t reward_items[3] = { 0, 0, 0 };
    int16_t treasure_window_y = 0;
    int16_t encounter_outcome = 0;

    Clear_Fields();

    notify_draw_offscr = ST_FALSE;  /* OGBUG: every store to notify_draw_offscr in WIZARDS.EXE and MAGIC.EXE is a 0, and all of them are in this function, so GENDRAW's modes 1 and 2 are never used */

    encounter_outcome = ST_TRUE;

    if(player_idx == _current_player_idx)
    {
        if(magic_set.event_music == ST_TRUE)
        {
            sound_seg = Far_Reload(music_lbx_file__ovr083, MUSIC_Site_Discovery, SND_Music_Segment);
            Play_Sound(sound_seg);
        }

        encounter_outcome = Do_Lair_Confirm(lair_idx);

        Set_Bit_Field(1, &_LAIRS[lair_idx].Misc_Flags);

        Play_Background_Music();

        if(encounter_outcome == ST_FALSE)
        {
            return 99;  // ~ LAIR_CONFIRM_CANCEL
        }

    }

    treasure_window_y = 100;  /* OGBUG: unused and changed to 60 below; only used for Lair_Treasure_Popup() */

    notify_draw_offscr = ST_FALSE;  /* OGBUG: redundant -- already 0 */

    /* reads the global, not lair_idx: the only live caller (Move_Units()) passes _combat_environ_idx as lair_idx, so the two are equal; these three lines are the same as Combat()'s lair setup. Lair_Combat_At_Square() would leave the global stale, but it has no caller */
    _combat_wx = _LAIRS[_combat_environ_idx].wx;
    _combat_wy = _LAIRS[_combat_environ_idx].wy;
    _combat_wp = _LAIRS[_combat_environ_idx].wp;

    if(
        (encounter_outcome == ST_TRUE)  /* OGBUG: redundant -- for the human a FALSE from Do_Lair_Confirm() has already returned 99, and for the AI it is still the ST_TRUE set above */
        &&
        ((_LAIRS[lair_idx].guard1_count & 0x0F) > 0)
    )
    {
        notify_draw_offscr = ST_FALSE;  /* OGBUG: redundant */

        encounter_outcome = Do_Lair_Combat(lair_idx, player_idx);
        
        if(player_idx == _current_player_idx)
        {
            // DEDU: ¿ bit 2 is ~ did_attack ? ¿ ever tested ? ¿ how diff from explored/visited ?
            /* CLAUDE */  /* set once the human has fought the guards; the Surveyor tests it to name the second guard type, where bit 1 (set above, once the human has seen the lair) only names the first */
            Set_Bit_Field(2, &_LAIRS[lair_idx].Misc_Flags);
        }

    }

    if((encounter_outcome == ST_TRUE) && (player_idx == _current_player_idx))
    {
        treasure_window_y = 60;
        Clear_Fields();
        Allocate_Reduced_Map_2();
        Clear_Palette_Changes(0, 255);
        Set_Palette_Changes(0, 223);
        Update_Glass_Remap_Darken_Block();
        Set_Page_Off();
        Draw_Main_Screen();
        Toggle_Pages_Effect();
        Copy_On_To_Off();
    }

    /*
        BEGIN: Fought & Won
    */
    if(encounter_outcome == ST_TRUE)
    {
        reward_special_count = 0;

        Generate_Lair_Treasure(player_idx, lair_idx, &reward_items[0], &reward_spell, &reward_hero, &hero_slot, &total_rewards, &reward_special_count, &reward_specials[0]);

        if(player_idx == _current_player_idx)
        {
            Lair_Treasure_Popup(lair_idx, treasure_window_y, &reward_items[0], reward_spell, hero_slot, total_rewards, reward_special_count, &reward_specials[0]);
        }

        Give_Lair_Gold_And_Mana(lair_idx, player_idx);

        notify_draw_offscr = ST_FALSE;  // ¿ ALWAYS 0 ?  /* OGBUG: redundant -- already 0 */

        /*
            BEGIN:  Hero Treasure (Prisoner)
        */
        if((hero_slot != ST_UNDEFINED) && (player_idx == _current_player_idx))
        {
            Set_Draw_Active_Stack_Always();
            // int16_t Hire_Hero_Popup(int16_t hero_slot_idx, int16_t unit_type_idx, int16_t hire_type)
            /* OGBUG  Hire_Hero() creates the prisoner at the fortress and Hire_Hero_Popup() (hire_type 2, not moved to the summon circle) runs Evict_Weakest_From_Full_Stack() there: a fortress holding 9 units gets a unit (or the new hero itself) bumped out before the hero is moved to the lair square below */
            if(Hire_Hero_Popup(hero_slot, reward_hero, 2) == ST_TRUE)
            {
                _UNITS[(_units - 1)].wx = (int8_t)_combat_wx;
                _UNITS[(_units - 1)].wy = (int8_t)_combat_wy;
                _UNITS[(_units - 1)].wp = (int8_t)_combat_wp;
            }
            Reset_Draw_Active_Stack();
        }
        /*
            END:  Hero Treasure (Prisoner)
        */


        /*
            BEGIN:  Item Treasure
        */
        /* OGBUG  only the human gets the item pool: for an AI, Generate_Lair_Treasure() has already created the items (and flagged their prefabs as used), but nothing here gives them to anyone, so the item records leak */
        if((_LAIRS[lair_idx].Item_Count > 0) && (player_idx == _current_player_idx))
        {
            previous_screen = current_screen;
            Clear_Fields();
            Allocate_Reduced_Map_2();
            Clear_Palette_Changes(0, 255);
            Set_Palette_Changes(0, 223);
            Update_Glass_Remap_Darken_Block();
            Set_Page_Off();
            Draw_Main_Screen();
            Toggle_Pages_Effect();
            Copy_On_To_Off();

            item_pool_in_process = ST_TRUE;
            m_item_wx = _LAIRS[lair_idx].wx;
            m_item_wy = _LAIRS[lair_idx].wy;
            m_item_wp = _LAIRS[lair_idx].wp;
            Process_Item_Pool(_LAIRS[lair_idx].Item_Count, &reward_items[0]);
            item_pool_in_process = ST_FALSE;

            current_screen = previous_screen;
        }
        /*
            END:  Item Treasure
        */


        /*
            BEGIN:  Spell Treasure
        */

        if(reward_spell > -1) { Player_Gets_Spell(player_idx, reward_spell, 1); }
        /*
            END:  Spell Treasure
        */


        Clear_Lair(lair_idx);

    }
    /*
        END: Fought & Won
    */

    // DEDU: ¿ ~generic* reset message box ? ¿ Macro ?  /* CLAUDE */  /* asm: mov [confirmation_box_x_offset], 0 / mov [confirmation_box_y_offset], 0 -- two plain stores; OGBUG: redundant -- these are the only stores to either offset in WIZARDS.EXE or MAGIC.EXE, and both are 0, so the offsets are always 0 */
    confirmation_box_x_offset = 0;
    confirmation_box_y_offset = 0;
    notify_draw_offscr = ST_FALSE;  // ¿ ALWAYS 0 ?  /* OGBUG: redundant -- already 0 */

    if(player_idx == _current_player_idx) { Check_Research_Spell(0); }

    // goto Done;
//
// Done_Cancel:
//     encounter_outcome = 99;  // ~ LAIR_CONFIRM_CANCEL
//
// Done:
    return encounter_outcome;
}


// WZD o083p05
int16_t Do_Lair_Confirm(int16_t lair_idx)
{
    int16_t choice;
    int16_t lair_is_node;
    int16_t lair_has_guardians;
    char * temp_string;
    SAMB_ptr lair_confirm_pict;
    int16_t lair_type;

    Set_Mouse_List(1, mouse_list_default);

    lair_type = _LAIRS[lair_idx].type;

    lair_message_box_text = (char *)Allocate_First_Block_Near(500);

    temp_string = (char *)Allocate_Next_Block_Near(100);  /* OGBUG: dead store -- allocated, never used */

    stu_strcpy(lair_message_box_text, cnst_EZ_Msg_1);  // "You have found"

    stu_strcat(lair_message_box_text, TBL_EZ_Indefinites[lair_type]);

    stu_strcat(lair_message_box_text, cnst_EZ_Msg_2);  // " "

    stu_strcat(lair_message_box_text, TBL_EZ_Names[lair_type]);

    stu_strcat(lair_message_box_text, cnst_Dot6);  // "."


    lair_has_guardians = ST_FALSE;

    if( (_LAIRS[lair_idx].guard1_count & 0x0F) != 0)
    {
        lair_has_guardians = ST_TRUE;

        stu_strcat(lair_message_box_text, cnst_EZ_Msg_3);  // "  Scouts have spotted "

        if(_unit_type_table[_LAIRS[lair_idx].guard1_unit_type].Figures == 1)
        {
            stu_strcat(lair_message_box_text, An(*_unit_type_table[_LAIRS[lair_idx].guard1_unit_type].name));
            stu_strcat(lair_message_box_text, cnst_EZ_Msg_2);
        }

        stu_strcat(lair_message_box_text, *_unit_type_table[_LAIRS[lair_idx].guard1_unit_type].name);

        stu_strcat(lair_message_box_text, cnst_EZ_Msg_4);  // " within the "

        stu_strcat(lair_message_box_text, TBL_EZ_Names[lair_type]);

        stu_strcat(lair_message_box_text, cnst_EZ_Msg_5);  // ".  Do you wish to enter?"

    }


    // {chaos node, nature node, sorcery node}
    lair_is_node = ST_FALSE;
    if((lair_type > lt_Tower) && (lair_type < lt_Cave)) { lair_is_node = ST_TRUE; }

    Save_Screen_Seg();

    lair_confirm_pict = Far_Reload(reload_lbx_file__ovr083, (9 + lair_type), _screen_seg);    // "RELOAD" ... {LAIR, CHAOS, NATURE, WATER, LAIR, LAIR, LAIR, LAIR, LAIR, LAIR, LAIR}

    confirmation_button_yes_seg = Far_Reload_Next(cnst_RESOURCE_File, 3, _screen_seg);  // "RESOURCE" ... CONFMBUT yes

    confirmation_button_no_seg = Far_Reload_Next(cnst_RESOURCE_File, 4, _screen_seg);   // "RESOURCE" ... CONFMBUT no

    choice = Lair_Confirm_Popup(160, 60, lair_message_box_text, lair_confirm_pict, 0, 0, lair_has_guardians, lair_is_node);

    Restore_Screen_Seg();

    if(lair_has_guardians == ST_FALSE) { choice = ST_TRUE; }

    return choice;
}

// WZD o083p06
/*
; composes and displays the treasure notification dialog from the passed parameters
a gold or mana reward of exactly 1 is not listed (the OGBUGs in the body)

XREF:  Lair_Combat()
*/
void Lair_Treasure_Popup(int16_t lair_idx, int16_t window_y, int16_t item_list[], int16_t spell, int16_t hero_slot, int16_t total_rewards, int16_t reward_special_count, int16_t reward_specials[])
{

    char spell_name[30] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t list_count = 0;
    int16_t lair_item_count = 0;
    SAMB_ptr lair_treasure_notify_pict_seg = 0;
    int16_t amount[3] = { 0, 0, 0 };
    char * item_type_names[3] = { 0, 0, 0 };
    char * temp_string = 0;
    int16_t itr = 0;

    lair_message_box_text = (char *)Allocate_First_Block_Near(500);

    temp_string = (char *)Allocate_Next_Block_Near(100);

    for(itr = 0; itr < 3; itr++)
    {
        item_type_names[itr] = (char *)Allocate_Next_Block_Near(20);
    }

    // RELOAD.LBX, 20  020  TREASUR2
    lair_treasure_notify_pict_seg = Far_Reload(reload_lbx_file__ovr083, 20, _screen_seg);

    stu_strcpy(lair_message_box_text, cnst_Reward_Msg_1);  // "Inside you find "

    /* total_rewards counts gold, mana, spell or special, prisoner, items and specials (Generate_Lair_Treasure()), so 0 is a lair with nothing in it; a reward of exactly 1 gold or mana counts but is not listed (the OGBUGs below) */
    if(total_rewards < 1)
    {
        stu_strcat(lair_message_box_text, cnst_Reward_Msg_2);  // "absolutely nothing"
    }

    list_count = 0;

    /* OGBUG  '> 1': a treasure of exactly 1 gold is granted (Give_Lair_Gold_And_Mana()) but not listed */
    if(_LAIRS[lair_idx].Loot_Gold > 1)
    {
        Add_Comma_Or_And(&list_count, total_rewards, lair_message_box_text);
        stu_itoa(_LAIRS[lair_idx].Loot_Gold, temp_string, 10);
        stu_strcat(lair_message_box_text, temp_string);
        stu_strcat(lair_message_box_text, cnst_Reward_Msg_3);  // " gold"
    }

    /* OGBUG  '> 1': a treasure of exactly 1 mana is granted (Give_Lair_Gold_And_Mana()) but not listed */
    if(_LAIRS[lair_idx].Loot_Mana > 1)
    {
        Add_Comma_Or_And(&list_count, total_rewards, lair_message_box_text);
        stu_itoa(_LAIRS[lair_idx].Loot_Mana, temp_string, 10);
        stu_strcat(lair_message_box_text, temp_string);
        stu_strcat(lair_message_box_text, cnst_Reward_Msg_4);  // " mana crystals"
    }

    if(hero_slot != ST_UNDEFINED)
    {
        Add_Comma_Or_And(&list_count, total_rewards, lair_message_box_text);
        stu_strcat(lair_message_box_text, cnst_Reward_Msg_5);  // "a prisoner"
    }

    if(spell > ST_UNDEFINED)
    {
        Add_Comma_Or_And(&list_count, total_rewards, lair_message_box_text);
        stu_strcpy(spell_name, spell_data_table[spell].name);
        stu_strcat(lair_message_box_text, An(spell_name));
        stu_strcat(lair_message_box_text, cnst_EZ_Msg_2);  // " "
        stu_strcat(lair_message_box_text, spell_name);
        stu_strcat(lair_message_box_text, cnst_Reward_Msg_6);  // " spell"
    }

    if(reward_special_count > 0)
    {
        amount[0] = 1;
        amount[1] = 1;
        if(reward_special_count > 1)
        {
            if(reward_specials[0] == reward_specials[1])
            {
                amount[0] = 2;
                amount[1] = -1;
                reward_special_count--;
                total_rewards--;
            }
        }

        for(itr = 0; itr < reward_special_count; itr++)
        {
            Add_Comma_Or_And(&list_count, total_rewards, lair_message_box_text);
            if(reward_specials[itr] < 100)
            {
                stu_itoa(amount[itr], temp_string, 10);
                stu_strcat(lair_message_box_text, temp_string);
                stu_strcat(lair_message_box_text, cnst_EZ_Msg_2);
                /* CLAUDE */ /* values below 100 are book realms from Get_Lair_Magic_Realm() (Give_Special_Treasure()), 0..4, inside rtn16[5]; MSVC's C6385 warning here cannot see that */
                stu_strcat(lair_message_box_text, rtn16[reward_specials[itr]]);
                stu_strcat(lair_message_box_text, cnst_Reward_Msg_7);  // " spell book"
                if(amount[itr] > 1) { stu_strcat(lair_message_box_text, cnst_Reward_Msg_9); }
            }
            else
            {
                stu_strcat(lair_message_box_text, cnst_Reward_Msg_8);  // "a retort of "
                stu_strcat(lair_message_box_text, _wizard_abilities_names[(reward_specials[itr] - 100)]);
            }
        }
    }

    lair_item_count = _LAIRS[lair_idx].Item_Count;

    if(lair_item_count > 0)
    {
        amount[0] = -1;
        amount[1] = -1;
        amount[2] = -1;

        for(itr = 0; itr < lair_item_count; itr++)
        {
            amount[itr] = 1;
            stu_strcpy(item_type_names[itr], Get_Item_Type_Name(item_list[itr]));
        }

        /* CLAUDE */ /* items of the same type are merged into one entry, and each merged-away entry takes one off total_rewards */
        if(amount[1] != -1)
        {
            if(stu_stricmp(item_type_names[0], item_type_names[1]) == 0)
            {
                amount[0]++;
                amount[1] = -1;
            }
        }
        if(amount[2] != -1)
        {
            if(stu_stricmp(item_type_names[0], item_type_names[2]) == 0)
            {
                amount[0]++;
                amount[2] = -1;
            }
        }
        if((amount[1] != -1) && (amount[2] != -1))
        {
            if(stu_stricmp(item_type_names[1], item_type_names[2]) == 0)
            {
                amount[1]++;
                amount[2] = -1;
            }
        }
        for(itr = 0; itr < lair_item_count; itr++)
        {
            if(amount[itr] == -1) { total_rewards--; }
        }

        for(itr = 0; itr < lair_item_count; itr++)
        {
            if(amount[itr] != -1)
            {
                Add_Comma_Or_And(&list_count, total_rewards, lair_message_box_text);
                if(amount[itr] > 1)
                {
                    stu_itoa(amount[itr], temp_string, 10);
                    stu_strcat(lair_message_box_text, temp_string);
                    stu_strcat(lair_message_box_text, cnst_EZ_Msg_2);  // " "
                    stu_strcat(lair_message_box_text, item_type_names[itr]);
                    stu_strcat(lair_message_box_text, cnst_Reward_Msg_9);
                }
                else
                {
                    stu_strcpy(temp_string, item_type_names[itr]);
                    stu_strcat(lair_message_box_text, An(temp_string));
                    stu_strcat(lair_message_box_text, cnst_EZ_Msg_2);  // " "
                    stu_strcat(lair_message_box_text, temp_string);
                }
            }
        }
    }


    stu_strcat(lair_message_box_text, cnst_Dot6);

    Notify1(190, window_y, 3, lair_message_box_text, 0, lair_treasure_notify_pict_seg, 2, 8, 0, 0, 0, 2, 0);

}


// WZD o083p07
void Give_Lair_Gold_And_Mana(int16_t lair_idx, int16_t player_idx)
{
    Add_Player_Gold(player_idx, _LAIRS[lair_idx].Loot_Gold);
    Add_Player_Mana(player_idx, _LAIRS[lair_idx].Loot_Mana);
}


// WZD o083p08
void Add_Comma_Or_And(int16_t * size, int16_t count, char * list)
{
    *size = (*size + 1);
    if(*size == count)
    {
        /* CLAUDE */ if(*size > 1) { stu_strcat(list, cnst_And); }
    }
    else
    {
        /* CLAUDE */ if(*size > 1) { stu_strcat(list, cnst_Comma); }
    }
}


// WZD o083p09
/*
    https://owl.purdue.edu/owl/general_writing/grammar/articles_a_versus_an.html

...a and an are different forms of the same word, the indefinite article that often precedes a noun.
     a is used before a noun that starts with a consonant sound.
    an is used before a noun that starts with a vowel sound.

Maybe, probably, the string optimizer made this look crazy.
In MoO2, it's just "an" and "a" strings, with a check for language set to English.
*/
char * An(char * word)
{
    char * an;
    char * a;
    char * indefinite_article_string;  // DNE in Dasm

    an = cnst_EZ_Indef2;      // "an"
    a = cnst_EZ_Indef1;  // "a"

    switch(word[0])
    {
        case 'A':
        case 'a':
        case 'E':
        case 'e':
        case 'I':
        case 'i':
        case 'O':
        case 'o':
        case 'U':
        case 'u':
        {
            indefinite_article_string = an;
        } break;
        default:
        {
            indefinite_article_string = a;
        } break;
    }

    return indefinite_article_string;
    
}


// WZD o083p10
/*

*/
void Generate_Lair_Treasure(int16_t player_idx, int16_t lair_idx, int16_t items[], int16_t * spell, int16_t * hero, int16_t * hero_slot, int16_t * total_rewards, int16_t * reward_special_count, int16_t reward_specials[])
{
    int16_t troops[MAX_STACK] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t troop_count = 0;
    int16_t lair_item_count = 0;
    int16_t Prisoner_Reward = 0;
    int16_t Spell_Or_Special = 0;
    int16_t Mana_Reward = 0;
    int16_t Gold_Reward = 0;
    int16_t itr = 0;
    int16_t rewards_count = 0;  /* CLAUDE */  // asm: _DI_total_rewards, stored to *total_rewards once at the end


    Gold_Reward = _LAIRS[lair_idx].Loot_Gold;

    Mana_Reward = _LAIRS[lair_idx].Loot_Mana;

    Spell_Or_Special = _LAIRS[lair_idx].Spell_n_Special;

    Prisoner_Reward = Test_Bit_Field(0, &_LAIRS[lair_idx].Misc_Flags);

    lair_item_count = _LAIRS[lair_idx].Item_Count;  // 1-byte, signed


    for(itr = 0; itr < lair_item_count; itr++)
    {
        /* OGBUG  the lair's stored item value is passed as Make_Item()'s Power (the item kind) and its Value (cost limit) is 0, so the value is never used as a cost and any prefab the wizard's books allow can be picked */
        items[itr] = Make_Item(_LAIRS[lair_idx].Item_Values[itr], _players[player_idx].spellranks, 0);
    }

    *reward_special_count = 0;
    *spell = -1;
    if(Spell_Or_Special > 0)
    {
        switch(Spell_Or_Special)
        {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            {
                *spell = Pick_Random_Treasure_Spell(player_idx, Spell_Or_Special);
                if(*spell < spl_Earth_To_Mud)  /* First Spell Index (Earth_to_Mud) */
                {
                    Spell_Or_Special = 0;
                    *spell = -1;
                }
            } break;
            case 5:
            {
                Give_Special_Treasure(player_idx, lair_idx, 1, reward_special_count, reward_specials);
                if(*reward_special_count < 1)
                {
                    if(_LAIRS[lair_idx].Item_Count < 3)
                    {
                        _LAIRS[lair_idx].Item_Count += 1;
                        lair_item_count = _LAIRS[lair_idx].Item_Count;
                        items[(lair_item_count - 1)] = Make_Item(0, &_players[player_idx].spellranks[0], 1200);
                    }
                    else
                    {
                        _LAIRS[lair_idx].Loot_Mana += 1000;
                    }
                }
            } break;
            case 6:
            {
                Give_Special_Treasure(player_idx, lair_idx, 2, reward_special_count, reward_specials);
                if(*reward_special_count < 1)
                {
                    if(_LAIRS[lair_idx].Item_Count < 3)
                    {
                        _LAIRS[lair_idx].Item_Count += 1;
                        lair_item_count = _LAIRS[lair_idx].Item_Count;
                        items[(lair_item_count - 1)] = Make_Item(0, &_players[player_idx].spellranks[0], 1200);
                    }
                    else
                    {
                        _LAIRS[lair_idx].Loot_Mana += 1000;
                    }
                }
            } break;
        }
    }

    *hero = -1;
    *hero_slot = -1;

    if(Prisoner_Reward > 0)
    {
        Player_Army_At_Square(_combat_wx, _combat_wy, _combat_wp, player_idx, &troop_count, &troops[0]);
        if(troop_count >= MAX_STACK)
        {
            Prisoner_Reward = 0;
            *hero_slot = -1;
        }
        else
        {
            *hero = Pick_Random_Hero(player_idx, 1, Prisoner_Reward);
            if(*hero > -1)
            {
                // ; returns the index of the first empty hero slot that the player has, or -1 if they have 6 heroes
                *hero_slot = Hero_Slot_Open(player_idx);
                if(*hero_slot == -1) { Prisoner_Reward = 0; }
            }
            else
            {
                Prisoner_Reward = 0;
            }
        }
    }

    rewards_count = 0;
    /* '> 0' is the habit: gold and mana are amounts, Spell_Or_Special is 0 for none, Prisoner_Reward is a boolean -- none is ever negative */
    if(Gold_Reward > 0)
    {
        rewards_count++;
    }
    if(Mana_Reward > 0) { rewards_count++; }
    if(Spell_Or_Special > 0) { rewards_count++; }
    if(Prisoner_Reward > 0) { rewards_count++; }
    rewards_count += lair_item_count;
    rewards_count += *reward_special_count;
    *total_rewards = rewards_count;

}


// WZD o083p11
/*
    only caller: Do_Lair_Confirm()
*/
/* OGBUG: unused -- lair_confirm_start_x / lair_confirm_start_y are never read; lair_confirm_pict_x / y only go to notify_pict1_x / y, which this dialog does not draw with */
int16_t Lair_Confirm_Popup(int16_t lair_confirm_start_x, int16_t lair_confirm_start_y, char * lair_message_box_text, SAMB_ptr lair_confirm_pict, int16_t lair_confirm_pict_x, int16_t lair_confirm_pict_y, int16_t lair_has_guardians, int16_t lair_is_node)
{
    int16_t choice = 0;
    int16_t message_box_field = 0;
    int16_t hotkey_ESC = 0;
    int16_t no_button = 0;
    int16_t yes_button = 0;
    int16_t leave_screen = 0;
    int16_t message_box_height = 0;
    int16_t max_para_height = 0;
    int16_t tmp_text_y2 = 0;
    int16_t input_field_idx = 0;

    Save_Alias_Colors();

    Set_Remap_Font_Style(0, COL_Dialog_Text);

    Copy_On_To_Off();

    Draw_Palette(lair_confirm_pict);

    Refresh_Palette();

    message_box_text = lair_message_box_text;

    lair_confirm_buttons_flag = lair_has_guardians;

    notify_pict1 = lair_confirm_pict;

    notify_pict1_x = lair_confirm_pict_x;

    notify_pict1_y = lair_confirm_pict_y;

    notify_color_slide = lair_is_node;

    /* OGBUG  Set_Font_Style() is called with three arguments, so its fourth, color3, is whatever word is on the stack, not 0 */
    Set_Font_Style(4, 4, 15, ST_NULL);

    Set_Paragraph_Exclusion_Area(0, 0, 57, 45);

    max_para_height = Get_Paragraph_Max_Height(166, message_box_text);

    message_box_height = (34 + max_para_height);

    message_box_x = 68;

    message_box_y = ((SCREEN_HEIGHT - message_box_height) / 2);

    tmp_text_y2 = max_para_height;
    if(tmp_text_y2 < 70) { tmp_text_y2 = 75; }

    /* OGBUG  max_para_height is measured with font 4's own line pitch, 11 (height 10 + vertical spacing 1), but Draw_Lair_Confirm_Popup() prints the text with Set_Font_LF(2), a 12-pixel pitch: each line after the first is 1 pixel lower than measured, and from 7 lines on, the text runs down into the bottom piece of the box */
    tmp_text_y2 = (tmp_text_y2 + (message_box_y + 6));

    Clear_Fields();

    yes_button = INVALID_FIELD;
    no_button = INVALID_FIELD;
    message_box_field = INVALID_FIELD;

    if(lair_confirm_buttons_flag == ST_TRUE)
    {

        yes_button = Add_Button_Field((message_box_x + 100), (tmp_text_y2 + 5), cnst_ZeroString_0, confirmation_button_yes_seg, cnst_HOTKEY_Y_2, ST_UNDEFINED);

        no_button = Add_Button_Field((message_box_x + 17), (tmp_text_y2 + 5), cnst_ZeroString_0, confirmation_button_no_seg, cnst_HOTKEY_N_3, ST_UNDEFINED);

        message_box_field = Add_Hidden_Field(message_box_x, message_box_y, (message_box_x + 184), (tmp_text_y2 + 28), cnst_ZeroString_0, ST_UNDEFINED);

    }

    hotkey_ESC = Add_Hidden_Field(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, cnst_HOTKEY_EscE, ST_UNDEFINED);

    Assign_Auto_Function(Draw_Lair_Confirm_Popup, 1);

    choice = ST_TRUE;

    leave_screen = ST_FALSE;

    while(leave_screen == ST_FALSE)
    {

        input_field_idx = abs(Get_Input());

        /* OGBUG: dead code -- input_field_idx is an abs(), so it is never -1 */
        if((input_field_idx == -1) || (input_field_idx == no_button) || (input_field_idx == hotkey_ESC))
        {
            leave_screen = ST_TRUE;
            choice = ST_FALSE;
        }

        if(input_field_idx == yes_button)
        {
            leave_screen = ST_TRUE;
            choice = ST_TRUE;
        }

        Draw_Lair_Confirm_Popup();
        Toggle_Pages_Effect();
    }

    Deactivate_Auto_Function();
    Clear_Fields();
    Restore_Alias_Colors();
    Reset_Window();
    Reset_Paragraph_Exclusions();

    return choice;
}

// WZD o083p12
void Draw_Lair_Confirm_Popup(void)
{
    int16_t max_para_height;
    int16_t tmp_text_y2;

    Set_Font_Style(4, 4, 15, ST_NULL);

    Set_Paragraph_Exclusion_Area(0, 0, 57, 45);

    max_para_height = Get_Paragraph_Max_Height(166, message_box_text);

    Reset_Paragraph_Exclusions();

    Set_Page_Off();

    tmp_text_y2 = max_para_height;

    if(tmp_text_y2 < 70) { tmp_text_y2 = 75; }

    /* OGBUG  max_para_height is measured with font 4's own line pitch, 11 (height 10 + vertical spacing 1), but Draw_Lair_Confirm_Popup() prints the text with Set_Font_LF(2), a 12-pixel pitch: each line after the first is 1 pixel lower than measured, and from 7 lines on, the text runs down into the bottom piece of the box */
    tmp_text_y2 = (tmp_text_y2 + (message_box_y + 6));

    Set_Window(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, tmp_text_y2);

    Clipped_Draw(message_box_x, message_box_y, lair_confirm_border_seg);

    Reset_Window();

    Draw((message_box_x + 7), (message_box_y + 7), notify_pict1);

    if(lair_confirm_buttons_flag != ST_FALSE) { Draw(message_box_x, tmp_text_y2, lair_bottom_with_button_seg); }
    else { Draw(message_box_x, tmp_text_y2, lair_bottom_without_button_seg); }

    Set_Remap_Font_Style(4, COL_ConfirmShadows);

    Set_Font_Style(4, 15, 15, ST_NULL);

    Set_Font_LF(2);

    Set_Paragraph_Exclusion_Area(message_box_x, message_box_y, (message_box_x + 58), (message_box_y + 55));

    Print_Paragraph((message_box_x + 10), (message_box_y + 11), 166, message_box_text, 0);

    Set_Paragraph_Exclusion_Area(message_box_x, message_box_y, (message_box_x + 57), (message_box_y + 55));

    Print_Paragraph((message_box_x + 9), (message_box_y + 11), 166, message_box_text, 0);

    Set_Alias_Color(18);

    Set_Remap_Font_Style(4, COL_Dialog_Text);

    Set_Font_Style(4, 4, 15, ST_NULL);

    Set_Font_LF(2);

    Set_Paragraph_Exclusion_Area(message_box_x, message_box_y, (message_box_x + 57), (message_box_y + 55));

    Print_Paragraph((message_box_x + 9), (message_box_y + 10), 166, message_box_text, 0);

    if(notify_color_slide == ST_TRUE)
    {
        Cycle_Palette(247, 8, notify_color_slide_cycle);
        notify_color_slide_cycle = ((notify_color_slide_cycle + 1) % 8);
    }

}


// WZD o083p13
/*
gives the wizard 'points' spell picks' worth of spellbooks and retorts and lists them in reward_specials[]: a book realm (0..4), or 100 + the retort index

XREF:
    Generate_Lair_Treasure()
*/
void Give_Special_Treasure(int16_t player_idx, int16_t lair_idx, int16_t points, int16_t * reward_special_count, int16_t reward_specials[])
{
    int16_t book_realm = 0;
    int16_t tries = 0;
    int16_t valid_reward = 0;
    int16_t finished = 0;
    int16_t double_pick_retorts[5] = { 0, 0, 0, 0, 0 };
    int16_t book_count = 0;
    int16_t random_result = 0;
    int16_t retort_count = 0;
    int8_t * retorts = NULL;
    int16_t points_spent = 0;
    int16_t retort_idx = 0;
    int16_t itr = 0;

    // all 5 retorts that cost 2 spell-picks
    double_pick_retorts[0] = rtt_Warlord;
    double_pick_retorts[1] = rtt_Channeller;
    double_pick_retorts[2] = rtt_Divine_Power;
    double_pick_retorts[3] = rtt_Famous;
    double_pick_retorts[4] = rtt_Infernal_Power;

    *reward_special_count = 0;

    finished = ST_FALSE;

    points_spent = 0;
    while((points_spent < points) && (finished == ST_FALSE))
    {
        retort_count = 0;
        /* the retorts are separate int8_t fields from alchemy on (s_WIZARD +064), walked as an array */
        retorts = &_players[player_idx].alchemy;
        for(itr = 0; itr < NUM_WIZARD_SPECIAL_ABILITIES; itr++)
        {
            if(retorts[itr] == 1) { retort_count++; }
        }

        random_result = Random(100);

        book_count = 0;
        for(itr = 0; itr < NUM_MAGIC_TYPES; itr++)
        {
            book_count += _players[player_idx].spellranks[itr];
        }

        if((retort_count > 5) && (book_count > 12)) { finished = ST_UNDEFINED; }


        if(finished == ST_FALSE)
        {
            if(retort_count > 5) { random_result = 0; }
            if(book_count > 12) { random_result = 100; }

            if(random_result < 75)
            {
                book_realm = Get_Lair_Magic_Realm(lair_idx);
                valid_reward = ST_TRUE;
                if((book_realm == sbr_Life) && (_players[player_idx].spellranks[sbr_Death] > 0)) { valid_reward = ST_FALSE; }
                if((book_realm == sbr_Death) && (_players[player_idx].spellranks[sbr_Life] > 0)) { valid_reward = ST_FALSE; }
                if(valid_reward == ST_TRUE)
                {
                    Give_Player_Spellbook(player_idx, book_realm);
                    reward_specials[*reward_special_count] = book_realm;
                    *reward_special_count += 1;
                }
            }
            else
            {
                for(tries = 0; tries < 100; tries++)
                {
                    retort_idx = (Random(NUM_WIZARD_SPECIAL_ABILITIES) - 1);
                    if(retorts[retort_idx] == 0)
                    {
                        valid_reward = ST_FALSE;
                        for(itr = 0; ((itr < 5) && (valid_reward == ST_FALSE)); itr++)
                        {
                            if(double_pick_retorts[itr]  == retort_idx) { valid_reward = ST_TRUE; }
                        }
                        if(retort_idx == rtt_Myrran) { valid_reward = ST_FALSE; }
                        /* OGBUG  Infernal Power, Divine Power and Famous are in double_pick_retorts[], so they always take this branch, which has no Life / Death book check and no +10 fame; those checks sit in the single-pick branch below and never fire */
                        if(valid_reward == ST_TRUE)
                        {
                            if((points_spent == 0) && (points == 2))
                            {
                                retorts[retort_idx] = 1;
                                tries = 1000;
                                reward_specials[*reward_special_count] = (100 + retort_idx);
                                *reward_special_count = 1;
                                finished = ST_UNDEFINED;
                            }
                        }
                        else
                        {
                            /* valid_reward said "is a double-pick retort"; this single-pick branch reuses it for its own checks */
                            valid_reward = ST_TRUE;
                            if(retort_idx == rtt_Myrran) { valid_reward = ST_FALSE; }
                            if((retort_idx == rtt_Infernal_Power) && (_players[player_idx].spellranks[sbr_Life] > 0)) { valid_reward = ST_FALSE; }
                            if((retort_idx == rtt_Divine_Power) && (_players[player_idx].spellranks[sbr_Death] > 0)) { valid_reward = ST_FALSE; }
                            if(valid_reward == ST_TRUE)
                            {
                                retorts[retort_idx] = 1;
                                reward_specials[*reward_special_count] = (100 + retort_idx);
                                *reward_special_count += 1;
                                if(retort_idx == rtt_Famous) { _players[player_idx].fame += 10; }
                                tries = 1000;
                            }
                        }  /* if(valid_reward == ST_TRUE) {} else {} */
                    }  /* if(retorts[retort_idx] == 0) */
                }  /* for(tries = 0; tries < 100; tries++) */
            }  /* if(random_result < 75) {} else {} */
        }  /* if(finished == ST_FALSE) */

        /* every pass spends a point, also one that gave nothing: a forbidden book, a double-pick retort on a 1-point treasure, or 100 tries without a retort */
        points_spent++;

    }  /* while((points_spent < points) && (finished == ST_FALSE)) */

}

// WZD o083p14
int16_t Get_Lair_Magic_Realm(int16_t lair_idx)
{
    int16_t magic_realm = 0;

    switch(_LAIRS[lair_idx].type)
    {
        case lt_Chaos_Node:
        {
            magic_realm = sbr_Chaos;
        } break;
        case lt_Nature_Node:
        {
            magic_realm = sbr_Nature;
        } break;
        case lt_Sorcery_Node:
        {
            magic_realm = sbr_Sorcery;
        } break;
        case lt_Ancient_Temple:
        case lt_Fallen_Temple:
        {
            magic_realm = sbr_Life;
        } break;
        case lt_Dungeon:
        case lt_Keep:
        case lt_Ruins:
        {
            magic_realm = sbr_Death;
        } break;
        case lt_Cave:
        case lt_Monster_Lair:
        default:
        {
            magic_realm = (Random(5) - 1);
        } break;
    }

    return magic_realm;
}

