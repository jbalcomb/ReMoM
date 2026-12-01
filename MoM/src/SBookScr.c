/*
    Spellbook Screen

    WIZARDS.EXE
        ovr134
    
    SPELLSCR.LBX
*/

#include "../../STU/src/STU_DBG.h"
#include "../../STU/src/STU_GARB.h"  /* CLAUDE */  // Stack_Garbage()
#include "../../STU/src/STU_LOG.h"

#include "../../MoX/src/Allocate.h"
#include "../../MoX/src/Fields.h"
#include "../../MoX/src/FLIC_Draw.h"
#include "../../MoX/src/Fonts.h"
#include "../../MoX/src/Help.h"
#include "../../MoX/src/GENDRAW.h"
#include "../../MoX/src/Graphics.h"
#include "../../MoX/src/LBX_Load.h"
#include "../../MoX/src/MOX_DAT.h"  /* _screen_seg */
#include "../../MoX/src/MOX_DEF.h"
#include "../../MoX/src/MOX_SET.h"  /* magic_set */
#include "../../MoX/src/SOUND.h"
#include "../../MoX/src/paragrph.h"
#include "../../MoX/src/Timer.h"

#include "CITYCALC.h"
#include "ItemMake.h"
#include "Items.h"
#include "MainScr.h"
#include "MainScr_Maps.h"
#include "MOM_SCR.h"
#include "NEXTTURN.h"
#include "OverSpel.h"
#include "SCastScr.h"
#include "Spellbook.h"
#include "Spells128.h"
#include "SPLMASTR.h"

#include "../../ext/stu_compat.h"

#include <stdlib.h>

#include "SBookScr.h"



// WZD dseg:6994                                                 BEGIN:  ovr134 - Initialized Data

// WZD dseg:6994
char hlpentry_lbx_file__ovr134[] = "hlpentry";

// WZD dseg:699C
char empty_string__ovr134[] = "";
// WZD dseg:699D
char hotkey_F__ovr134[] = "F";
// WZD dseg:699F
char hotkey_b__ovr134[] = "B";

// WZD dseg:69A1
char _msg_abort_1[] = "Do you wish to abort ";
// WZD dseg:69B6
char _msg_abort_2[] = "your ";
// WZD dseg:69BC
char _msg_abort_3[] = " spell?";

// WZD dseg:69C4 1B 00                                           
char hotkey_ESC__ovr134[] = "\x1B";

// WZD dseg:69C6
char message_lbx_file__ovr134[] = "message";

// WZD dseg:69CE
char specfx_lbx_file__ovr134__1of3[] = "Specfx";

// WZD dseg:69D5
char music_lbx_file__ovr134[] = "MUSIC";

// WZD dseg:69DB
char cnst_CounterMsg1_2[] = "Your ";
// WZD dseg:69E1
char cnst_Apostrophe_2[] = "\' ";
// WZD dseg:69E4
char cnst_Possessive_2[] = "\'s ";
// WZD dseg:69E8
char cnst_CounterMsg2_2[] = " spell has caused ";
// WZD dseg:69FB
char cnst_CounterMsg6_2[] = " spell to fizzle.";

// WZD dseg:6A0D
char cmbtfx_lbx_file__ovr134__1of2[] = "cmbtfx";
// WZD dseg:6A14
char specfx_lbx_file__ovr134__2of3[] = "specfx";
// WZD dseg:6A1B
char specfx_lbx_file__ovr134__3of3[] = "SPECFX";
// WZD dseg:6A22
char cmbtfx_lbx_file__ovr134__2of2[] = "CMBTFX";

// WZD dseg:6A29
char soundfx_lbx_file__ovr134__1of2[] = "SOUNDFX";
// WZD dseg:6A31
char newfound_lbx_file__ovr134[] = "NEWSOUND";

// WZD dseg:6A3A
char soundfx_lbx_file__ovr134__2of2[] = "soundfx";

// WZD dseg:6A3A                                                 END:  ovr134 - Initialized Data



/*
    WIZARDS.EXE  ovr134
*/

// WZD o134p01
static void Spell_Screen_Load(void)
{
    Allocate_Reduced_Map();
    Set_Page_Off();
    Reset_Map_Draw();
    Main_Screen_Draw();
    Gradient_Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, 3, ST_NULL, ST_NULL, ST_NULL, ST_NULL);  // ..., remap_block, Slope, Scale, Seed
    Draw(16, 10, _spellbook_small_seg);
    Copy_Off_To_Back();
    Set_Page_On();
    LBX_Load_Data_Static(hlpentry_lbx_file__ovr134, 0, (SAMB_ptr)_help_entries, 0, 15, 10);  // "Spell Book Help"
}


// WZD o134p02
void Spellbook_Screen_Draw(void)
{
    Copy_Back_To_Off();
    SmlBook_Draw(16, 10);
}


// WZD o134p03
void Spellbook_Screen(void)
{
    char temp_string[LEN_TEMP_STRING] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t spellbook_pages[(2 * 6)] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t hotkey_b = 0;
    int16_t hotkey_f = 0;
    int16_t spellbook_page_spell_index = 0;
    int16_t spell_idx = 0;
    int16_t confirmation = 0;
    int16_t hotkey_esc = 0;
    int16_t y_start = 0;
    int16_t did_select_spell = 0;
    int16_t player_is_casting = 0;
    int16_t itr_page_spell_count = 0;
    int16_t input_field_idx = 0;
    int16_t leave_screen = 0;
    int16_t itr_spellbook_page_count = 0;
    int16_t itr_spellbook_page_fields = 0;
    int16_t itr = 0;
    int16_t x_start = 0;
    did_select_spell = ST_FALSE;
    Main_Screen_Disable_Income_Warning();
    Load_Palette_From_Animation(_spellbook_small_seg);
    Set_Palette_Changes(0, 223);
    Clear_Palette_Changes(224, 255);
    Update_Remap_Gray_Palette();
    Reset_Cycle_Palette_Color();
    Spell_Screen_Load();
    Build_Spellbook(slt_Overland, 6);  // Book_Type, Page_Size
    g_spellbook_mode = 1;
    player_is_casting = ST_FALSE;
    for(itr_spellbook_page_count = 0; ((itr_spellbook_page_count < m_spellbook_page_count) && (player_is_casting == ST_FALSE)); itr_spellbook_page_count++)
    {
        // for(itr_page_spell_count = 0; m_spellbook_pages[itr_spellbook_page_count].count > itr_page_spell_count; itr_page_spell_count++)
        // {
        //     if(player_is_casting == ST_FALSE)
        //     {
        //         if(m_spellbook_pages[itr_spellbook_page_count].spell[itr_page_spell_count] == _players[HUMAN_PLAYER_IDX].casting_spell_idx)
        //         {
        //             if((itr_spellbook_page_count % 2) != 1)
        //             {
        //                 g_spellbook_left_page = itr_spellbook_page_count;
        //             }
        //             else
        //             {
        //                 g_spellbook_left_page = (itr_spellbook_page_count - 1);
        //             }
        //             player_is_casting = ST_TRUE;
        //         }
        //     }
        // }
        /* CLAUDE */  /* REBUG */  /* asm 101-104: cmp ax, [bp+itr_page_spell_count] / jle / cmp [bp+player_is_casting], e_ST_FALSE / jz - the casting test is in the loop condition */
        for(itr_page_spell_count = 0; ((m_spellbook_pages[itr_spellbook_page_count].count > itr_page_spell_count) && (player_is_casting == ST_FALSE)); itr_page_spell_count++)
        {
            /* CLAUDE */  /* REBUG */  /* asm 72-75: push [bx+s_SPELL_BOOK_PAGE__2.spell] / call abs / cmp ax, [_players.casting_spell_idx] */
            if(abs(m_spellbook_pages[itr_spellbook_page_count].spell[itr_page_spell_count]) == _players[HUMAN_PLAYER_IDX].casting_spell_idx)
            {
                /* CLAUDE */  /* REBUG */  /* asm 81-88: cmp dx, 1 / jnz loc_B8BFB - the odd page is the then-branch */
                if((itr_spellbook_page_count % 2) == 1)
                {
                    g_spellbook_left_page = (itr_spellbook_page_count - 1);
                }
                else
                {
                    g_spellbook_left_page = itr_spellbook_page_count;
                }
                player_is_casting = ST_TRUE;
            }
        }
    }
    if(player_is_casting == ST_FALSE)
    {
        g_spellbook_left_page = g_spellbook_last_left_page;
    }
    Assign_Auto_Function(Spellbook_Screen_Draw, 2);
    Set_Outline_Color(0);
    Set_Font_Style_Shadow_Down(0, 3, 0, 0);
    Clear_Fields();
    Set_Help_List((char *)&_help_entries[0], 15);
    x_start = 16;
    y_start = 12;
    for(itr_spellbook_page_fields = 0; itr_spellbook_page_fields < 6; itr_spellbook_page_fields++)
    {
        spellbook_pages[(itr_spellbook_page_fields + 0)] = Add_Hidden_Field((x_start + 16), (y_start + (itr_spellbook_page_fields * 22) + 17), (x_start + 137), (y_start + (itr_spellbook_page_fields * 22) + 34), "", ST_UNDEFINED);
    }
    for(itr_spellbook_page_fields = 0; itr_spellbook_page_fields < 6; itr_spellbook_page_fields++)
    {
        spellbook_pages[(itr_spellbook_page_fields + 6)] = Add_Hidden_Field((x_start + 148), (y_start + (itr_spellbook_page_fields * 22) + 17), (x_start + 268), (y_start + (itr_spellbook_page_fields * 22) + 34), "", ST_UNDEFINED);
    }
    /* OGBUG  the asm passes -1 (ST_UNDEFINED) as the hotkey string: Add_*_Field() reads the byte at DS:FFFF */
    hotkey_esc = Add_Hidden_Field(x_start + 159, y_start + 154, x_start + 177, y_start + 183, "", ST_UNDEFINED);
    hotkey_f   = Add_Hidden_Field(x_start + 259, y_start +   2, x_start + 272, y_start +  15, hotkey_F__ovr134, ST_UNDEFINED);
    hotkey_b   = Add_Hidden_Field(x_start +  13, y_start +   2, x_start +  26, y_start +  14, hotkey_b__ovr134, ST_UNDEFINED);
    leave_screen = ST_FALSE;
    while(leave_screen == ST_FALSE)
    {
        input_field_idx = Get_Input();
        for(itr = 0; itr < 6; itr++)
        {
            if(m_spellbook_pages[g_spellbook_left_page].count > itr)
            {
                if(abs(m_spellbook_pages[g_spellbook_left_page].spell[itr]) == HLP_PAGE_BACK)
                {
                    _help_entries[3 + itr].help_idx = HLP_SPELL_OF_RETURN;
                }
                else
                {
                    _help_entries[3 + itr].help_idx = abs(m_spellbook_pages[g_spellbook_left_page].spell[itr]);
                }
            }
            else
            {
                _help_entries[3 + itr].help_idx = ST_UNDEFINED;
            }
        }
        for(itr = 0; itr < 6; itr++)
        {
            if(m_spellbook_pages[g_spellbook_left_page + 1].count > itr)
            {
                // if(abs(m_spellbook_pages[g_spellbook_left_page + 1].spell[itr]) == HLP_PAGE_BACK)
                /* OGBUG  the right page's Spell of Return test (spell 214 == HLP_PAGE_BACK) reads the LEFT page's spell (asm loc_B8E5C: [SBK_OpenPage] with no inc): a right-page slot gets HLP_SPELL_OF_RETURN when the left page has Spell of Return in that slot, and a right-page Spell of Return gets help entry 214 (HLP_PAGE_BACK) */
                /* CLAUDE */  if(abs(m_spellbook_pages[g_spellbook_left_page].spell[itr]) == HLP_PAGE_BACK)
                {
                    _help_entries[9 + itr].help_idx = HLP_SPELL_OF_RETURN;
                }
                else
                {
                    _help_entries[9 + itr].help_idx = abs(m_spellbook_pages[g_spellbook_left_page + 1].spell[itr]);
                }
            }
            else
            {
                _help_entries[9 + itr].help_idx = ST_UNDEFINED;
            }
        }
        /*
            Hot-Key ESCAPE
        */
        if(input_field_idx == hotkey_esc)
        {
            Play_Left_Click__DUPE();
            leave_screen = ST_TRUE;
        }
        /*
            Hot-Key Page Forward
        */
        if(input_field_idx == hotkey_f)
        {
            if((m_spellbook_page_count - 2) > g_spellbook_left_page)
            {
                Play_Left_Click__DUPE();
                SmlBook_PageTurn(1, 0, 0);
                g_spellbook_left_page += 2;
            }
        }
        /*
            Hot-Key Page Backward
        */
        if(input_field_idx == hotkey_b)
        {
            if(g_spellbook_left_page > 1)
            {
                Play_Left_Click__DUPE();
                SmlBook_PageTurn(0, 0, 0);
                g_spellbook_left_page -= 2;
            }
        }
        /*
            BEGIN:  Left-Click Spellbook Page Spell Fields
        */
        for(itr_spellbook_page_fields = 0; itr_spellbook_page_fields < (2 * 6); itr_spellbook_page_fields++)
        {
            if(spellbook_pages[itr_spellbook_page_fields] == input_field_idx)
            {
                if(itr_spellbook_page_fields < 6)
                {
                    if(m_spellbook_pages[g_spellbook_left_page].count > itr_spellbook_page_fields)
                    {
                        Play_Left_Click();
                        spellbook_page_spell_index = itr_spellbook_page_fields;
                        spell_idx = m_spellbook_pages[g_spellbook_left_page].spell[itr_spellbook_page_fields];
                        if(spell_idx == _players[HUMAN_PLAYER_IDX].casting_spell_idx)
                        {
                            spell_idx = ST_UNDEFINED;
                            stu_strcpy(GUI_NearMsgString, _msg_abort_1);
                            stu_strcpy(temp_string, spell_data_table[_players[HUMAN_PLAYER_IDX].casting_spell_idx].name);
                            stu_strcat(GUI_NearMsgString, temp_string);
                            stu_strcat(GUI_NearMsgString, _msg_abort_3);
                            confirmation = Confirmation_Box(GUI_NearMsgString);
                            if(confirmation == ST_TRUE)
                            {
                                _players[HUMAN_PLAYER_IDX].casting_cost_remaining = 0;
                                _players[HUMAN_PLAYER_IDX].casting_cost_original = 0;
                                _players[HUMAN_PLAYER_IDX].casting_spell_idx = spl_NONE;
                                spell_idx = ST_UNDEFINED;
                                leave_screen = ST_TRUE;
                            }
                        }
                    }
                    /* CLAUDE */  /* REBUG */  /* asm loc_B9045: mov [bp+spell_idx], e_ST_UNDEFINED - was missing, so an empty slot reused the spell_idx of an earlier click */
                    else
                    {
                        spell_idx = ST_UNDEFINED;
                    }
                }
                else  /* (itr_spellbook_page_fields >= 6) */
                {
                    if(m_spellbook_pages[(g_spellbook_left_page + 1)].count > (itr_spellbook_page_fields - 6))
                    {
                        Play_Left_Click();
                        // spellbook_page_spell_index = (itr_spellbook_page_fields - 6);
                        spell_idx = m_spellbook_pages[(g_spellbook_left_page + 1)].spell[(itr_spellbook_page_fields - 6)];
                        spellbook_page_spell_index = itr_spellbook_page_fields;  /* CLAUDE */  /* REBUG */  /* asm 591-592: mov [bp+spell_idx], ax / mov [bp+spellbook_page_spell_index], _SI_itr - 6..11 for the right page; Spellbook_Mana_Adder_Screen() tests > 5 for the right page */
                        if(spell_idx == _players[HUMAN_PLAYER_IDX].casting_spell_idx)
                        {
                            spell_idx = ST_UNDEFINED;
                            stu_strcpy(GUI_NearMsgString, _msg_abort_1);
                            stu_strcpy(temp_string, spell_data_table[_players[HUMAN_PLAYER_IDX].casting_spell_idx].name);
                            stu_strcat(GUI_NearMsgString, temp_string);
                            stu_strcat(GUI_NearMsgString, _msg_abort_3);
                            confirmation = Confirmation_Box(GUI_NearMsgString);
                            if(confirmation == ST_TRUE)
                            {
                                _players[HUMAN_PLAYER_IDX].casting_cost_remaining = 0;
                                _players[HUMAN_PLAYER_IDX].casting_cost_original = 0;
                                _players[HUMAN_PLAYER_IDX].casting_spell_idx = spl_NONE;
                                // spell_idx = ST_UNDEFINED;
                                /* CLAUDE */  /* REBUG */  /* asm 639-642: the right page's abort sets remaining / original / casting_spell_idx and leave_screen only; spell_idx is already -1 (asm 596) */
                                leave_screen = ST_TRUE;
                            }
                        }
                    }
                    /* CLAUDE */  /* REBUG */  /* asm loc_B911B: mov [bp+spell_idx], e_ST_UNDEFINED - was missing, so an empty slot reused the spell_idx of an earlier click */
                    else
                    {
                        spell_idx = ST_UNDEFINED;
                    }
                }
                if(spell_idx > ST_UNDEFINED)
                {
                    if(_players[HUMAN_PLAYER_IDX].casting_spell_idx > spl_NONE)
                    {
                        stu_strcpy(GUI_NearMsgString, _msg_abort_1);
                        stu_strcpy(temp_string, spell_data_table[_players[HUMAN_PLAYER_IDX].casting_spell_idx].name);
                        stu_strcat(GUI_NearMsgString, temp_string);
                        stu_strcat(GUI_NearMsgString, _msg_abort_3);
                        confirmation = Confirmation_Box(GUI_NearMsgString);
                        if(confirmation == ST_TRUE)
                        {
                            _players[HUMAN_PLAYER_IDX].casting_cost_remaining -= _players[HUMAN_PLAYER_IDX].casting_cost_original;
                            _players[HUMAN_PLAYER_IDX].casting_cost_original = 0;
                            _players[HUMAN_PLAYER_IDX].casting_spell_idx = spl_NONE;
                        }
                        else
                        {
                            spell_idx = ST_UNDEFINED;
                        }
                    }
                    else
                    {
                        confirmation = ST_TRUE;
                    }
                    Questionable_Spell_Cast(spell_idx, &confirmation);
                    if(confirmation == ST_TRUE)
                    {
                        leave_screen = ST_TRUE;
                        did_select_spell = ST_TRUE;
                        _players[HUMAN_PLAYER_IDX].casting_spell_idx = spell_idx;
                    }
                }
            }
        }
        /*
            END:  Left-Click Spellbook Page Spell Fields
        */
        Assign_Auto_Function(Spellbook_Screen_Draw, 2);
        if(leave_screen == ST_FALSE)
        {
            Clear_Fields();
            x_start = 16;
            y_start = 12;
            for(itr_spellbook_page_fields = 0; itr_spellbook_page_fields < 6; itr_spellbook_page_fields++)
            {
                spellbook_pages[(0 + itr_spellbook_page_fields)] = Add_Hidden_Field((x_start + 16), (y_start + (itr_spellbook_page_fields * 22) + 17), (x_start + 137), (y_start + (itr_spellbook_page_fields * 22) + 34), "", ST_UNDEFINED);
            }
            for(itr_spellbook_page_fields = 0; itr_spellbook_page_fields < 6; itr_spellbook_page_fields++)
            {
                spellbook_pages[(6 + itr_spellbook_page_fields)] = Add_Hidden_Field((x_start + 148), (y_start + (itr_spellbook_page_fields * 22) + 17), (x_start + 268), (y_start + (itr_spellbook_page_fields * 22) + 34), "", ST_UNDEFINED);
            }
            hotkey_esc = Add_Hidden_Field(x_start + 159, y_start + 154, x_start + 177, y_start + 183, hotkey_ESC__ovr134, ST_UNDEFINED);
            hotkey_f   = Add_Hidden_Field(x_start + 259, y_start +   2, x_start + 272, y_start +  15, hotkey_F__ovr134,   ST_UNDEFINED);
            hotkey_b   = Add_Hidden_Field(x_start +  13, y_start +   2, x_start +  26, y_start +  14, hotkey_b__ovr134,   ST_UNDEFINED);
            Set_Page_Off();
            Spellbook_Screen_Draw();
            PageFlip_FX();
        }
    }  /* END:  while(leave_screen == ST_FALSE) */
    Deactivate_Auto_Function();
    current_screen = scr_Main_Screen;
    g_spellbook_last_left_page = g_spellbook_left_page;
    Clear_Fields();
    Main_Screen_Enable_Income_Warning();
    Deactivate_Help_List();
    if(did_select_spell == ST_TRUE)
    {
        Cast_Spell_Overland_Do(HUMAN_PLAYER_IDX, spell_idx, spellbook_page_spell_index);
    }
    else
    {
        Dissolve_Main_Screen();
    }
}


// WZD o134p04
// drake178: WIZ_SetOverlandSpell()
/*
; sets the selected spell as the current overland cast
; for the specified wizard, processes any pre-cast
; functions (slider, crafting, SoM animation) and, if
; the spell can be cast instantly, executes that too
; returns 1 if the spell was instant, or 0 otherwise
; UNEXPLORED SUBFUNCTIONS INSIDE, RE-EXPLORE!
*/
/*
handles spl_Enchant_Item, spl_Create_Artifact, spl_Spell_Of_Mastery

if "Instant", calls Cast_Spell_Overland()  (same as called from Next_Turn_Proc())

Spellbook_Screen() has only set _players[].casting_spell_idx...

¿ handles the 'slider' for variable power spells ?

¿ doesn't *know* it's for the human/current player ?

XREF:
    Spellbook_Screen()
    j_Cast_Spell_Overland_Do()
        AI_Spell_Select()

*/
int16_t Cast_Spell_Overland_Do(int16_t player_idx, int16_t spell_idx, int16_t spellbook_page_spell_index)
{
    int16_t cost_reduction = 0;
    int16_t item_idx = 0;
    int16_t did_cast_spell__iff_human_player = 0;
    int16_t instant_mana = 0;

    did_cast_spell__iff_human_player = ST_FALSE;

    _players[player_idx].casting_spell_idx = spell_idx;

    // if(_players[player_idx].Skill_Left > _players[player_idx].mana_reserve)
    // {
    //     instant_mana = _players[player_idx].mana_reserve;
    // }
    // else
    // {
    //     instant_mana = _players[player_idx].Skill_Left;
    // }
    /* CLAUDE */  /* REBUG */  // asm: cmp Skill_Left, mana_reserve; jle -> Skill_Left; fall-through mana_reserve; single store => ternary
    instant_mana = ((_players[player_idx].Skill_Left > _players[player_idx].mana_reserve) ? _players[player_idx].mana_reserve : _players[player_idx].Skill_Left);

    // if( (spell_data_table[spell_idx].type < scc_Infusable_Spell) || (player_idx != HUMAN_PLAYER_IDX) )
    /* CLAUDE */  /* REBUG */  // asm: cmp type, scc_Infusable_Spell; jl -> else; or player_idx; jnz -> else; fall-through Spellbook_Mana_Adder_Screen()
    if(
        (spell_data_table[spell_idx].type >= scc_Infusable_Spell)
        &&
        (player_idx == HUMAN_PLAYER_IDX)
    )
    {
        _players[player_idx].casting_cost_remaining = Casting_Cost(HUMAN_PLAYER_IDX, spell_idx, ST_FALSE);
        Spellbook_Mana_Adder_Screen(spell_idx, spellbook_page_spell_index);
    }
    else
    {
        if(spell_data_table[spell_idx].type == scc_Crafting_Spell)
        {
            if(spell_idx == spl_Enchant_Item)
            {
                if(player_idx == HUMAN_PLAYER_IDX)
                {
                    _players[player_idx].casting_cost_remaining = Item_Make_Screen(0, 0);
                    /* OGBUG  Item_Make_Screen() builds the item in _ITEMS[137], but casting_cost_original is read from _ITEMS[136] (asm [es:bx+1AB2h] = 136 * 32h + s_ITEM.cost), a different record, so the human's casting_cost_original is not the forged item's cost */
                    _players[player_idx].casting_cost_original = _ITEMS[136].cost;
                    Allocate_Reduced_Map();
                }
                else
                {
                    item_idx = Make_Item(1, &_players[player_idx].spellranks[0], 1000);
                    _players[player_idx].casting_cost_original = _ITEMS[item_idx].cost;
                    /* OGBUG  casting_cost_remaining is never set for the AI's item: it keeps its stale value from the previous spell and is then reduced by cost_reduction (bp-8), which is never written; a remaining cost of 0 then cancels the cast below */
                    /* HACK */  cost_reduction = Stack_Garbage();  // DNE in Dasm
                    _players[player_idx].casting_cost_remaining = (_players[player_idx].casting_cost_remaining - (int16_t)(((int32_t)_players[player_idx].casting_cost_remaining * (int32_t)cost_reduction) / 100));
                    memcpy(&_ITEMS[(136 - player_idx)], &_ITEMS[item_idx], sizeof(struct s_ITEM));
                    Remove_Item(item_idx);
                }
            }
            if(spell_idx == spl_Create_Artifact)
            {
                if(player_idx == HUMAN_PLAYER_IDX)
                {
                    _players[player_idx].casting_cost_remaining = Item_Make_Screen(0, 1);
                    /* OGBUG  as for Enchant Item: the forged item is in _ITEMS[137], casting_cost_original is read from _ITEMS[136] */
                    _players[player_idx].casting_cost_original = _ITEMS[136].cost;
                    Allocate_Reduced_Map();
                }
                else
                {
                    // item_idx = Make_Item(1, &_players[player_idx].spellranks[0], 30000);
                    item_idx = Make_Item(2, &_players[player_idx].spellranks[0], 30000);  /* CLAUDE */  /* REBUG */  // asm: mov ax, 2; push ax; call j_Make_Item
                    _players[player_idx].casting_cost_original = _ITEMS[item_idx].cost;
                    /* OGBUG  casting_cost_remaining is never set for the AI's item: it keeps its stale value from the previous spell and is then reduced by cost_reduction (bp-8), which is never written; a remaining cost of 0 then cancels the cast below */
                    /* HACK */  cost_reduction = Stack_Garbage();  // DNE in Dasm
                    _players[player_idx].casting_cost_remaining = (_players[player_idx].casting_cost_remaining - (int16_t)(((int32_t)_players[player_idx].casting_cost_remaining * (int32_t)cost_reduction) / 100));
                    memcpy(&_ITEMS[(136 - player_idx)], &_ITEMS[item_idx], sizeof(struct s_ITEM));
                    Remove_Item(item_idx);
                }
            }
            if(_players[player_idx].casting_cost_remaining == 0)
            {
                _players[player_idx].casting_cost_original = 0;
                _players[player_idx].casting_spell_idx = spl_NONE;
            }
        }
        else  /* (spell_data_table[spell_idx].type != scc_Crafting_Spell) */
        {
            
            if(spell_idx == spl_Spell_Of_Mastery)
            {

                Cast_Spell_Of_Mastery(player_idx);

                Change_Relations_For_Enchantments(player_idx, spl_Spell_Of_Mastery, 1);

            }

            _players[player_idx].casting_cost_original = spell_data_table[spell_idx].casting_cost;

            _players[player_idx].casting_cost_remaining  = Casting_Cost(player_idx, spell_idx, ST_FALSE);
            if( (player_idx != HUMAN_PLAYER_IDX) && (spell_data_table[spell_idx].type >= scc_Infusable_Spell) )
            {
                _players[player_idx].casting_cost_remaining *= 3;
                _players[player_idx].casting_cost_original *= 3;
            }
            if(_players[player_idx].casting_cost_remaining > _players[player_idx].casting_cost_original)
            {
                _players[player_idx].casting_cost_original = _players[player_idx].casting_cost_remaining;
                LOG_INFO(LOG_CAT_SBOOKSCR, "_players[player_idx].casting_cost_original: %d", _players[player_idx].casting_cost_original);
            }
        }
    }
    // else  /* ((spell_data_table[spell_idx].type >= scc_Infusable_Spell) && (player_idx == HUMAN_PLAYER_IDX)) */
    // {
    //     _players[player_idx].casting_cost_remaining = Casting_Cost(HUMAN_PLAYER_IDX, spell_idx, ST_FALSE);
    //     Spellbook_Mana_Adder_Screen(spell_idx, spellbook_page_spell_index);
    // }

    // if(_players[player_idx].casting_spell_idx == spl_NONE)
    // {
    //     _players[player_idx].casting_cost_original = 0;
    // }
    // else
    // {
    /* CLAUDE */  /* REBUG */  // asm: cmp casting_spell_idx, spl_NONE; jz -> casting_cost_original = 0; fall-through the human instant-cast block
    if(_players[player_idx].casting_spell_idx != spl_NONE)
    {
        if(player_idx == HUMAN_PLAYER_IDX)
        {
            // ((x) < (y) ? (x) : (y))
            // if(_players[player_idx].casting_cost_remaining < instant_mana)
            // if(instant_mana >= _players[player_idx].casting_cost_remaining)
            // instant_mana = ((_players[player_idx].casting_cost_remaining) < (instant_mana) ? (_players[player_idx].casting_cost_remaining) : (instant_mana));
            if(_players[player_idx].casting_cost_remaining < instant_mana)
            {
                instant_mana = _players[player_idx].casting_cost_remaining;
            }
            SETMIN(instant_mana, 0);

            if(_players[player_idx].casting_cost_remaining <= instant_mana)
            {
                _players[player_idx].Skill_Left -= instant_mana;
                _players[player_idx].mana_reserve -= instant_mana;
                // ; BUG  already tested, only true in this path
                if(player_idx == HUMAN_PLAYER_IDX)
                {
                    Dissolve_Main_Screen();
                }
                did_cast_spell__iff_human_player = ST_TRUE;
                Cast_Spell_Overland(player_idx);
            }
        }
    }
    else
    {
        _players[player_idx].casting_cost_original = 0;
    }

    if(spell_idx > spl_NONE)
    {
        if(spell_data_table[spell_idx].type < scc_Crafting_Spell)
        {
            if(player_idx == HUMAN_PLAYER_IDX)
            {
                Dissolve_Main_Screen();
            }
        }
    }

    return did_cast_spell__iff_human_player;

}


// WZD o134p05
void Questionable_Spell_Cast(int16_t spell_idx, int16_t * confirm_result)
{
    int16_t i = 0;
    int16_t confirm = 0;
    int16_t player_idx = 0;
    uint8_t * player_globals = NULL;
    int16_t has_target = 0;
    int16_t open_slot = 0;
    confirm = *confirm_result;
    /* Check 1: Plane Shift spell with Planar Seal active */
    if(spell_idx == spl_Plane_Shift)
    {
        has_target = ST_FALSE;
        for(i = 0; i < _num_players; i++)
        {
            if(_players[i].Globals[PLANAR_SEAL] > 0)
            {
                has_target = ST_TRUE;
            }
        }
        if(has_target == ST_TRUE)
        {
            LBX_Load_Data_Static(message_lbx_file__ovr134, 0, (SAMB_ptr)GUI_NearMsgString, 12, 1, 150);
            confirm = Confirmation_Box(GUI_NearMsgString);
        }
    }
    /* Check 2: Hero / Champion summoning spells with no open hero slot */
    if(spell_idx == spl_Incarnation || spell_idx == spl_Summon_Hero || spell_idx == spl_Summon_Champion)
    {
        open_slot = Hero_Slot_Open(HUMAN_PLAYER_IDX);
        if(open_slot == ST_UNDEFINED)
        {
            LBX_Load_Data_Static(message_lbx_file__ovr134, 0, (SAMB_ptr)GUI_NearMsgString, 13, 1, 150);
            confirm = Confirmation_Box(GUI_NearMsgString);
        }
    }
    /* Check 3: Disjunction / Spell Binding with no opponent overland enchantments active */
    if(spell_idx == spl_Disjunction_True || spell_idx == spl_Disjunction || spell_idx == spl_Spell_Binding)
    {
        has_target = ST_FALSE;
        for(player_idx = 1; player_idx < _num_players && !has_target; player_idx++)
        {
            player_globals = (uint8_t *)&_players[player_idx].Globals[0];
            for(i = 0; i < NUM_OVERLAND_ENCHANTMENTS && !has_target; i++)
            {
                if(player_globals[i] > 0)
                {
                    has_target = ST_TRUE;
                }
            }
        }
        if(has_target == ST_FALSE)
        {
            LBX_Load_Data_Static(message_lbx_file__ovr134, 0, (SAMB_ptr)GUI_NearMsgString, 14, 1, 150);
            confirm = Confirmation_Box(GUI_NearMsgString);
        }
    }
    /* Check 4: Spells targeting enemy fortress when no contacted enemy fortress exists */
    if(spell_data_table[spell_idx].type == scc_Target_Wizard || spell_data_table[spell_idx].type == scc_Infusable_Spell)
    {
        has_target = ST_FALSE;
        for(player_idx = 1; player_idx < _num_players; player_idx++)
        {
            if(_players[player_idx].Dipl.Contacted[HUMAN_PLAYER_IDX] == ST_TRUE)
            {
                if(_FORTRESSES[player_idx].active == ST_TRUE)
                {
                    has_target = ST_TRUE;
                }
            }
        }
        if(has_target == ST_FALSE)
        {
            LBX_Load_Data_Static(message_lbx_file__ovr134, 0, (SAMB_ptr)GUI_NearMsgString, 15, 1, 150);
            confirm = Confirmation_Box(GUI_NearMsgString);
        }
    }
    /* Check 5: Global enchantments already cast by player */
    if(spell_data_table[spell_idx].type == scc_Global_Enchantment)
    {
        player_globals = (uint8_t *)&_players[HUMAN_PLAYER_IDX].Globals[0];
        if(player_globals[spell_data_table[spell_idx].oe_idx] > 0)
        {
            LBX_Load_Data_Static(message_lbx_file__ovr134, 0, (SAMB_ptr)GUI_NearMsgString, 16, 1, 150);
            confirm = Confirmation_Box(GUI_NearMsgString);
        }
    }
    /* Check 6: Holy Weapon, when Holy Arms is already active */
    if(spell_idx == spl_Holy_Weapon)
    {
        if(_players[HUMAN_PLAYER_IDX].Globals[HOLY_ARMS] > 0)
        {
            LBX_Load_Data_Static(message_lbx_file__ovr134, 0, (SAMB_ptr)GUI_NearMsgString, 17, 1, 150);
            Warn0(GUI_NearMsgString);
            confirm = ST_FALSE;
        }
    }
    *confirm_result = confirm;
}


// WZD o134p06
/*
does a full draw of the main screen on the offscreen video page
and flips the current page to the offscreen video page
    PageFlip_FX() |-> Apply_Palette(); Toggle_Pages();

XREF:
    j_Full_Draw_Main_Screen()
        ...(58)
        (23) G_OVL_Cast()
        Cast_BlackWind(), Cast_CallOfTheVoid(), Cast_ChangeTerain(), Cast_ChaosChannels(), Cast_Corruption(), Cast_FloatingIsland(), Cast_Incarnation(), Cast_Lycantrophy(), Cast_NaturesCures(), Cast_RaiseVolcano(), Cast_Resurrection(), Cast_Stasis(), Cast_SummonHero(), Cast_WarpNode(), Cast_WordOfRecall()
        ...
        Chancellor_Screen()
        City_Built_Building_Message()
        Combat()
        Show_Event_Message()
        Hero_LevelUp_Popup()
        Hire_Hero_Popup()
        Summon_Animation()
        Player_Process_Item_Pool()
        WIZ_Banishment()
        Conquest_Spells()

*/
void Full_Draw_Main_Screen(void)
{
    Set_Page_Off();
    Reset_Map_Draw();
    Main_Screen_Draw();
    PageFlip_FX();
}


// WZD o134p07
void Dissolve_Main_Screen(void)
{
    Set_Page_Off();
    Reset_Map_Draw();
    Main_Screen_Draw();
    PageFlip_Dissolve();
}

// WZD o134p08
// drake178: OVL_CounterMessage()
/*
; displays the overland counter message for having
; successfully fizzled a spell as a type 1 red warning
; dialog, or does nothing if the human player is not
; involved in the action
*/
/*

"FIZZLE"
"Spell Failure Theme"

*/
void Fizzle_Notification(int16_t player_idx, int16_t counter_player_idx, int16_t spell_idx, char * counter_spell_name)
{
    char temp_string[LEN_TEMP_STRING] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    SAMB_ptr fizzle_seg = 0;
    int16_t Name_Length = 0;

    if(
        (player_idx != HUMAN_PLAYER_IDX)
        &&
        ((counter_player_idx != HUMAN_PLAYER_IDX))
    )
    {
        return;
    }

    Allocate_Reduced_Map();

    Set_Page_Off();

    Main_Screen_Draw();

    PageFlip_FX();

    Copy_On_To_Off_Page();

    g_ai_recompute_needed = ST_TRUE;

    Stop_All_Sounds__STUB();

    Mark_Block(_screen_seg);

    // SPECFX.LBX, 050  "FIZZLE"    ""
    fizzle_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__1of3, 50, _screen_seg);

    // MUSIC.LBX, 017 "MOM53 XM"    "Spell Failure Theme"
    SND_Spell_Music = LBX_Reload_Next(music_lbx_file__ovr134, MUSIC_Spell_Failure, _screen_seg);
    SND_Spell_Music_size = lbxload_entry_length;  // DNE in Dasm

    if(magic_set.background_music == ST_TRUE)
    {

        Play_Sound(SND_Spell_Music, SND_Spell_Music_size);

    }

    if(counter_player_idx == HUMAN_PLAYER_IDX)
    {

        stu_strcpy(GUI_NearMsgString, cnst_CounterMsg1_2);

    }
    else
    {

        stu_strcpy(GUI_NearMsgString, _players[counter_player_idx].name);

        Name_Length = (int16_t)strlen(_players[counter_player_idx].name);

        if(_players[counter_player_idx].name[(Name_Length - 1)] == 's')
        {
            stu_strcat(GUI_NearMsgString, cnst_Apostrophe_2);
        }
        else
        {
            stu_strcat(GUI_NearMsgString, cnst_Possessive_2);
        }

    }

    stu_strcat(GUI_NearMsgString, counter_spell_name);

    stu_strcat(GUI_NearMsgString, cnst_CounterMsg2_2);

    if(player_idx == HUMAN_PLAYER_IDX)
    {

        stu_strcat(GUI_NearMsgString, _msg_abort_2);

    }
    else
    {


        stu_strcpy(GUI_NearMsgString, _players[player_idx].name);

        Name_Length = (int16_t)strlen(_players[player_idx].name);

        if(_players[player_idx].name[(Name_Length - 1)] == 's')
        {
            stu_strcat(GUI_NearMsgString, cnst_Apostrophe_2);
        }
        else
        {
            stu_strcat(GUI_NearMsgString, cnst_Possessive_2);
        }

    }

    String_Copy_Far(temp_string, spell_data_table[spell_idx].name);

    stu_strcat(GUI_NearMsgString, temp_string);

    stu_strcat(GUI_NearMsgString, cnst_CounterMsg6_2);

    Copy_On_To_Off_Page();

    PageFlip_FX();

    Notify2(160, 80, 1, GUI_NearMsgString, 0, fizzle_seg, ST_UNDEFINED, 7, 0, 0, 0, 1, 0);

    Allocate_Reduced_Map();

    Set_Page_Off();

    Main_Screen_Draw();

    PageFlip_FX();

    // DOMSDOS  Stop_All_Sounds__STUB();

    // DOMSDOS  Play_Background_Music();
    Play_Background_Music();

    Release_Block(_screen_seg);

}


// WZD o134p09
// drake178: sub_B9D14()
// IDK_Spell_Cityscape_1__Load_Music
/*
OON XREF  IDK_Spell_Cityscape_1()
*/
void Load_City_Enchantment_Music(int16_t spell_idx, int16_t good_bad)
{

// MUSIC.LBX, 000 "MOM81 XM"    "Good Arcane"
// MUSIC.LBX, 001 "MOM103 X"    "Good Chaos"
// MUSIC.LBX, 002 "MOM75 XM"    "Good Death"
// MUSIC.LBX, 003 "MOM77 XM"    "Good Life"
// MUSIC.LBX, 004 "MOM73 XM"    "Good nature"
// MUSIC.LBX, 005 "MOM79 XM"    "Good Sorcery"
// MUSIC.LBX, 006 "MOM82 XM"    "Bad Arcane"
// MUSIC.LBX, 007 "MOM104 X"    "Bad Chaos"
// MUSIC.LBX, 008 "MOM76 XM"    "Bad Death"
// MUSIC.LBX, 009 "MOM78 XM"    "Bad Life"
// MUSIC.LBX, 010 "MOM74 XM"    "Bad Nature"
// MUSIC.LBX, 011 "MOM80 XM"    "Bad Sorcery"

    switch(spell_data_table[spell_idx].magic_realm)
    {
        case sbr_Life:
        {
            SND_Spell_Music = LBX_Reload(music_lbx_file__ovr134, (MUSIC_Good_Life + good_bad), SND_Music_Segment);
            SND_Spell_Music_size = lbxload_entry_length;
        } break;
        case sbr_Chaos:
        {
            SND_Spell_Music = LBX_Reload(music_lbx_file__ovr134, (MUSIC_Good_Chaos + good_bad), SND_Music_Segment);
            SND_Spell_Music_size = lbxload_entry_length;
        } break;
        case sbr_Sorcery:
        {
            SND_Spell_Music = LBX_Reload(music_lbx_file__ovr134, (MUSIC_Good_Sorcery + good_bad), SND_Music_Segment);
            SND_Spell_Music_size = lbxload_entry_length;
        } break;
        case sbr_Death:
        {
            SND_Spell_Music = LBX_Reload(music_lbx_file__ovr134, (MUSIC_Good_Death + good_bad), SND_Music_Segment);
            SND_Spell_Music_size = lbxload_entry_length;
        } break;
        case sbr_Nature:
        {
            SND_Spell_Music = LBX_Reload(music_lbx_file__ovr134, (MUSIC_Good_Nature + good_bad), SND_Music_Segment);
            SND_Spell_Music_size = lbxload_entry_length;
        } break;
        default:
        {
            SND_Spell_Music = LBX_Reload(music_lbx_file__ovr134, (MUSIC_Good_Arcane + good_bad), SND_Music_Segment);
            SND_Spell_Music_size = lbxload_entry_length;
        } break;
    }

}


// WZD o134p10
// drake178: GAME_LoadSpellAnim()
/*
; loads and appends the animation corresponding to the
; selected spell into the LBX_Sandbox_Segment after
; reallocating the battle figure space, assigning its
; segment pointer to the IMG_GAME_SpellAnim@ global
; returns 1 for Black Wind, Earth to Mud, and spells
; loading the generic realm effects; or 0 otherwise
; (indicates the draw location for the animation)
; CAN'T LOAD MULTIPLE ANIMATIONS ONE AFTER THE OTHER!
*/
int16_t Spell_Animation_Load_Graphics(int16_t spell_idx)
{
    int16_t sw_spell_idx = 0;
    int16_t return_value = 0;
    Allocate_Next_Block(_screen_seg, 1010);  // 1,010 PR  16,160 B
    return_value = ST_FALSE;
    sw_spell_idx = spell_idx;
    switch(sw_spell_idx)
    {
        case spl_Earth_To_Mud:
        {
            spell_animation_seg = LBX_Reload_Next(cmbtfx_lbx_file__ovr134__1of2, 14, _screen_seg);
            return_value = ST_TRUE;
        } break;
        case spl_Web:
        {
            spell_animation_seg = LBX_Reload_Next(cmbtfx_lbx_file__ovr134__1of2, 13, _screen_seg);
        } break;
        case spl_Cracks_Call:
        {
            // CMBTFX.LBX, 015  "CRACK"     "Cracks Call"
            spell_animation_seg = LBX_Reload_Next(cmbtfx_lbx_file__ovr134__1of2, 15, _screen_seg);
        } break;
        case spl_Ice_Bolt:
        {
            // spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__2of3, 11, _screen_seg);
            /* CLAUDE */ /* REBUG */ spell_animation_seg = LBX_Reload_Next(cmbtfx_lbx_file__ovr134__1of2, 11, _screen_seg);  /* asm: case_spl_Ice_Bolt: mov ax, 11 / jmp @@UseCmbfx -- CMBTFX.LBX 11, the Ice Bolt animation; SPECFX.LBX 11 is VOLCANO */
        } break;
        case spl_Change_Terrain:
        {
            spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__2of3, 8, _screen_seg);
        } break;
        case spl_Petrify:
        {
            // spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__2of3, 12, _screen_seg);
            /* CLAUDE */ /* REBUG */ spell_animation_seg = LBX_Reload_Next(cmbtfx_lbx_file__ovr134__1of2, 12, _screen_seg);  /* asm: case_spl_Petrify: mov ax, 12 / jmp @@UseCmbfx -- CMBTFX.LBX 12, PETRIFY; SPECFX.LBX 12 is CALLVOI2 */
        } break;
        case spl_Ice_Storm:
        {
            spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__2of3, 10, _screen_seg);
        } break;
        case spl_Call_Lightning:
        {
            spell_animation_seg = LBX_Reload_Next(cmbtfx_lbx_file__ovr134__2of2, 24, _screen_seg);
        } break;
        case spl_Dispel_Magic_True:
        {
            spell_animation_seg = LBX_Reload_Next(cmbtfx_lbx_file__ovr134__2of2, 26, _screen_seg);
        } break;
        case spl_Confusion:
        {
            spell_animation_seg = LBX_Reload_Next(cmbtfx_lbx_file__ovr134__2of2, 20, _screen_seg);
        } break;
        case spl_Psionic_Blast:
        {
            spell_animation_seg = LBX_Reload_Next(cmbtfx_lbx_file__ovr134__2of2, 16, _screen_seg);
        } break;
        case spl_Disenchant_True:
        {
            // spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__2of3, 13, _screen_seg);
            /* CLAUDE */ /* REBUG */ spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__2of3, 9, _screen_seg);  /* asm: jt_spell_idx_load_anim[11] = loc_B9F66: jmp short case_spl_Disenchant_Area -- mov ax, 9 / @@UseSpecfx, Disenchant Area's animation */
        } break;
        case spl_Vertigo:
        {
            spell_animation_seg = LBX_Reload_Next(cmbtfx_lbx_file__ovr134__2of2, 17, _screen_seg);
        } break;
        case spl_Spell_Blast:
        {
            spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__2of3, 40, _screen_seg);
        } break;
        case spl_Disjunction_True:
        {
            spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__2of3, 47, _screen_seg);
        } break;
        case spl_Banish:
        {
            spell_animation_seg = LBX_Reload_Next(cmbtfx_lbx_file__ovr134__2of2, 19, _screen_seg);
        } break;
        case spl_Mind_Storm:
        {
            spell_animation_seg = LBX_Reload_Next(cmbtfx_lbx_file__ovr134__2of2, 21, _screen_seg);
        } break;
        case spl_Stasis:
        {
            spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__2of3, 53, _screen_seg);
        } break;
        case spl_Spell_Binding:
        {
            spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__2of3, 44, _screen_seg);
        } break;
        case spl_Warp_Wood:
        {
            spell_animation_seg = LBX_Reload_Next(cmbtfx_lbx_file__ovr134__1of2, 2, _screen_seg);
        } break;
        case spl_Disrupt:
        {
            spell_animation_seg = LBX_Reload_Next(cmbtfx_lbx_file__ovr134__1of2, 1, _screen_seg);
        } break;
        case spl_Fire_Bolt:
        {
            spell_animation_seg = LBX_Reload_Next(cmbtfx_lbx_file__ovr134__1of2, 0, _screen_seg);
        } break;
        case spl_Corruption:
        {
            spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__2of3, 7, _screen_seg);
        } break;
        case spl_Fireball:      /* 0x60  96*/
        {
            spell_animation_seg = LBX_Reload_Next(cmbtfx_lbx_file__ovr134__1of2, 23, _screen_seg);
        } break;
        case spl_Raise_Volcano: /* 0x62  98*/
        {
            spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__3of3, 11, _screen_seg);
        } break;
        case spl_Warp_Lightning:
        {
            spell_animation_seg = LBX_Reload_Next(cmbtfx_lbx_file__ovr134__1of2, 3, _screen_seg);
        } break;
        case spl_Doom_Bolt:
        {
            spell_animation_seg = LBX_Reload_Next(cmbtfx_lbx_file__ovr134__1of2, 5, _screen_seg);
        } break;
        case spl_Magic_Vortex:
        {
            spell_animation_seg = LBX_Reload_Next(cmbtfx_lbx_file__ovr134__1of2, 25, _screen_seg);
        } break;
        case spl_Fire_Storm:
        {
            spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__3of3, 6, _screen_seg);
        } break;
        case spl_Flame_Strike:
        {
            // CMBTFX.LBX, 033  "FIREPILL"  "Fire Storm"
            spell_animation_seg = LBX_Reload_Next(cmbtfx_lbx_file__ovr134__1of2, 33, _screen_seg);
        } break;
        case spl_Disintegrate:
        {
            spell_animation_seg = LBX_Reload_Next(cmbtfx_lbx_file__ovr134__1of2, 4, _screen_seg);
        } break;
        case spl_Call_The_Void:
        {
            spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__2of3, 12, _screen_seg);
        } break;
        case spl_Star_Fires:
        {
            spell_animation_seg = LBX_Reload_Next(cmbtfx_lbx_file__ovr134__1of2, 9, _screen_seg);
        } break;
        case spl_Dispel_Evil:
        {
            spell_animation_seg = LBX_Reload_Next(cmbtfx_lbx_file__ovr134__1of2, 10, _screen_seg);
        } break;
        case spl_Life_Drain:
        {
            spell_animation_seg = LBX_Reload_Next(cmbtfx_lbx_file__ovr134__1of2, 6, _screen_seg);
        } break;
        case spl_Drain_Power:
        {
            spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__2of3, 42, _screen_seg);
        } break;
        case spl_Possession:
        {
            spell_animation_seg = LBX_Reload_Next(cmbtfx_lbx_file__ovr134__1of2, 8, _screen_seg);
        } break;
        case spl_Subversion:
        {
            // spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__2of3, 13, _screen_seg);
            /* CLAUDE */ /* REBUG */ spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__2of3, 43, _screen_seg);  /* asm: jt_spell_idx_load_anim[37] = IDA's case_spl_Drain_Power: mov ax, 43 / @@UseSpecfx -- SPECFX.LBX 43, SUBVERT (Drain Power is ncase_spl_Drain_Power, 42) */
        } break;
        case spl_Warp_Node:
        {
            spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__2of3, 13, _screen_seg);
        } break;
        case spl_Black_Wind:
        {
            spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__2of3, 14, _screen_seg);
            return_value = ST_TRUE;
        } break;
        case spl_Cruel_Unminding:
        {
            spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__2of3, 41, _screen_seg);
        } break;
        case spl_Word_Of_Death:
        {
            // SPECFX.LBX, 013  "WARPNODE"  "Warp node"
            // spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__2of3, 13, _screen_seg);
/* BEGIN:   REBUG */
/* BEGIN:   CLAUDE */
            /* asm: jump target case_spl_Black_Wind -- mov di, e_ST_TRUE / mov ax, 14 / @@UseSpecfx: SPECFX.LBX 14, BLACKWND, and returns ST_TRUE, as Black Wind does */
            spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__2of3, 14, _screen_seg);
            return_value = ST_TRUE;
/* END:     CLAUDE */
/* END:     REBUG */
        } break;
        case spl_Death_Spell:
        {
            // SPECFX.LBX, 013  "WARPNODE"  "Warp node"
            // spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__2of3, 13, _screen_seg);
/* BEGIN:   REBUG */
/* BEGIN:   CLAUDE */
            /* asm: jump target case_spl_Black_Wind -- mov di, e_ST_TRUE / mov ax, 14 / @@UseSpecfx: SPECFX.LBX 14, BLACKWND, and returns ST_TRUE, as Black Wind does */
            spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__2of3, 14, _screen_seg);
            return_value = ST_TRUE;
/* END:     CLAUDE */
/* END:     REBUG */
        } break;
        case spl_Dispel_Magic:
        {
            // SPECFX.LBX, 013  "WARPNODE"  "Warp node"
            // spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__2of3, 13, _screen_seg);
            /* CLAUDE */ /* REBUG */ spell_animation_seg = LBX_Reload_Next(cmbtfx_lbx_file__ovr134__2of2, 26, _screen_seg);  /* asm: jump target case_spl_Dispel_Magic_True: mov ax, 26 / jmp @@UseCmbfx -- CMBTFX.LBX 26, Dispel Magic True's animation */
        } break;
        case spl_Disenchant_Area:
        {
            spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__2of3, 9, _screen_seg);
        } break;
        case spl_Disjunction:
        {
            spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__2of3, 48, _screen_seg);
        } break;
        default:
        {
            if(
                (
                    (spell_data_table[spell_idx].type == scc_Summoning)
                    &&
                    (spell_idx != spl_Floating_Island)
                )
                ||
                (spell_idx == spl_Raise_Dead)
                ||
                (spell_idx == spl_Animate_Dead)
            )
            {
                // CMBTFX.LBX, 022  "SUMMON"    "Summoning"
                spell_animation_seg = LBX_Reload_Next(cmbtfx_lbx_file__ovr134__1of2, 22, _screen_seg);
                return_value = ST_FALSE;
            }
            else
            {
                // SPECFX.LBX, 000  "UNCHANT2"  "Nature"
                // SPECFX.LBX, 001  "UENCHANT"  "Sorcery"
                // SPECFX.LBX, 002  "CHAOS"     "Chaos"
                // SPECFX.LBX, 003  "UNCHANT2"  "Life"
                // SPECFX.LBX, 004  "UNCHANT2"  "Death"
                // SPECFX.LBX, 005  "UNCHANT2"  "Arcane"
                spell_animation_seg = LBX_Reload_Next(specfx_lbx_file__ovr134__2of3, spell_data_table[spell_idx].magic_realm, _screen_seg);
                return_value = ST_TRUE;
            }
        } break;
    }
    return return_value;
}

// WZD o134p11
// drake178: SPL_LoadSoundEffect()
/*
; appends the spell's sound effect into the sandbox,
; from SOUNDFX.LBX if the index value is positive, or
; NEWSOUND.LBX if negative; sets the resource pointer
; into SND_SpellCast@ if successful
*/
/*

*/
void Spell_Animation_Load_Sound_Effect(int16_t spell_idx)
{
    if(magic_set.sound_effects == ST_TRUE)
    {
        if(spell_data_table[spell_idx].Sound > ST_UNDEFINED)
        {
            SND_SpellCast = LBX_Reload_Next(soundfx_lbx_file__ovr134__1of2, spell_data_table[spell_idx].Sound, _screen_seg);
            SND_SpellCast_size = lbxload_entry_length;  // DNE in Dasm
        }
        else
        {
            SND_SpellCast = LBX_Reload_Next(newfound_lbx_file__ovr134, abs(spell_data_table[spell_idx].Sound), _screen_seg);
            SND_SpellCast_size = lbxload_entry_length;  // DNE in Dasm
        }
    }
    else
    {
        SND_SpellCast = (SAMB_ptr)ST_UNDEFINED;
    }
}


// WZD o134p12
// drake178: sub_BA1AF()
/*
*/
/*
DEDU  ¿ something specific to spell animations that have a target map square ?
CLAUDE: yes -- it scrolls the main map to the target square (Bring_Square_Into_View), plays the spell's sound, draws the animation centred on that square for frame_count + 3 frames, then restores the map position; the callers pass a unit's, a city's or a picked square

Where is the load for SND_SpellCast this uses?
    Spells132.C  Spell_Animation_Load_Sound_Effect
        |-> SBookScr.C  Spell_Animation_Load_Sound_Effect()
*/
void Spell_Animation_Screen(int16_t wx, int16_t wy, int16_t wp)
{
    int16_t map_p = 0;
    int16_t map_y = 0;
    int16_t map_x = 0;
    SAMB_ptr sound_buffer = NULL;
    int16_t screen_y = 0;
    int16_t screen_x = 0;
    int16_t itr = 0;  // _SI_
    int16_t frame_count = 0;  // _DI_
    int16_t sound_buffer_size = 0;  // DNE in Dasm

    screen_x = wx;

    screen_y = wy;

    sound_buffer = LBX_Reload_Next(soundfx_lbx_file__ovr134__2of2, SFX_Silence, _screen_seg);
    sound_buffer_size = lbxload_entry_length;

    frame_count = FLIC_Get_FrameCount(spell_animation_seg);

    if(frame_count < 12)
    {
        frame_count = 12;
    }

    map_x = _map_x;

    map_y = _map_y;

    map_p = _map_plane;

    Bring_Square_Into_View(&_map_x, &_map_y, wx, wy, wp);

    _map_plane = wp;

    World_To_Screen(_map_x, _map_y, &screen_x, &screen_y);

    if(SND_SpellCast != (SAMB_ptr)ST_UNDEFINED)
    {
        Play_Sound(SND_SpellCast, SND_SpellCast_size);
    }

    for(itr = 0; (frame_count + 3) > itr; itr++)
    {
        Mark_Time();
        Main_Screen_Draw();
        if(itr >= 3)
        {
            Clipped_Draw((screen_x - 20), (screen_y - 18), spell_animation_seg);
        }
        PageFlip_FX();
        Release_Time(2);
    }

    Mark_Time();

    Release_Time(5);

    Play_Sound(sound_buffer, sound_buffer_size);  // SFX_Silence

    _map_x = map_x;

    _map_y = map_y;

    _map_plane = map_p;

}
