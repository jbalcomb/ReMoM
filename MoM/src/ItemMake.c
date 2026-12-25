/*
    ENCHANT
    Make Item
    ...itemmake (IM)
    
    WIZARDS.EXE
        ovr115
*/

#include "../../STU/src/STU_DBG.h"
#include "../../STU/src/STU_GARB.h"

#include "../../MoX/src/Allocate.h"
#include "../../MoX/src/FLIC_Draw.h"
#include "../../MoX/src/Fields.h"
#include "../../MoX/src/Fonts.h"
#include "../../MoX/src/GENDRAW.h"
#include "../../MoX/src/LBX_Load.h"
#include "../../MoX/src/MOM_DAT.h"
#include "../../MoX/src/MOM_DEF.h"
#include "../../MoX/src/MOX_BASE.h"
#include "../../MoX/src/MOX_DAT.h"
#include "../../MoX/src/MOX_T4.h"
#include "../../MoX/src/random.h"
#include "../../MoX/src/Util.h"

#include "ItemView.h"
#include "NEXTTURN.h"
#include "Spellbook.h"
#include "Spells137.h"

#include "../../ext/stu_compat.h"

#include <stdlib.h>
#include <string.h>

#include "ItemMake.h"



#pragma pack(push)
#pragma pack(2)
struct s_ITEM_TYPE_ICONS_ENTRY
{
    int16_t start;
    int16_t count;
};
#pragma pack(pop)



// WZD o115p01
static void Load_Item_Make_Screen(void);
// WZD o115p02
static void Draw_Item_Make_Screen(void);
// WZD o115p03
char * Get_Item_Type_Name(int16_t item_idx);
// WZD o115p04
static const char * Get_Item_Name(int16_t item_idx);
// WZD o115p05
static int16_t Get_Item_Cost(int16_t item_idx);
// WZD o115p06
static void Build_Item_Make_Spell_List(void);
// WZD o115p07
static void Add_Item_Make_Screen_Fields(void);
// WZD o115p08
int16_t Item_Make_Screen(int16_t player_idx, int16_t type);
// WZD o115p09
static void Create_Item_Record(int16_t item_idx);
// WZD o115p10
static int16_t Build_Item_Powers_List(int16_t player_idx, int16_t max_cost);
// WZD o115p11
static void Draw_Item_Make_Spellbook_Popup(void);
// WZD o115p12
static int16_t Item_Make_Spellbook_Popup(void);
// WZD o115p13
static int16_t Add_Item(int16_t itemdata_idx);
// WZD o115p14
int16_t Activate_Item(int16_t old_item_idx);
// WZD o115p15
static void Create_Random_Item(int16_t Power, int16_t Value);
// WZD o115p16
int16_t Make_Item(int16_t power, int16_t spellranks[], int16_t value);



// WZD dseg:5BCC                                                 BEGIN:  ovr115 - Initialized Data

// WZD dseg:5BCC
uint8_t COL_DeselectItemName[4] = { 17, 9, 8, 8 };

// WZD dseg:5BD0
uint8_t m_itemmake_colors1[4] = { 0, 177, 178, 179};
// WZD dseg:5BD4
uint8_t m_itemmake_colors2[4] = { 0, 31, 29, 28};

// WZD dseg:5BD8
int16_t m_item_type_base_cost[10] = {100, 100, 100, 100, 300, 200, 50, 100, 100, 300};

// WZD dseg:5BEC
/*
don't know why duplicated in CRP_ITEM_IconRanges_2
Item_Type_Icon_Ranges is used in Item_Make_Screen()
CRP_ITEM_IconRanges_2 is used in Create_Random_Item()
maybe defined locally and compiled moved them out?
*/
struct s_ITEM_TYPE_ICONS_ENTRY ITEM_IconRanges[10] =
{
    {0, 9},
    {9, 11},
    {20, 9},
    {29, 9},
    {38, 9},
    {107, 9},
    {72, 35},
    {62, 10},
    {47, 8},
    {55, 7}
};
// WZD dseg:5C14
struct s_ITEM_TYPE_ICONS_ENTRY CRP_ITEM_IconRanges_2[10] =
{
    {  0,  9},
    {  9, 11},
    { 20,  9},
    { 29,  9},
    { 38,  9},
    {107,  9},
    { 72, 35},
    { 62, 10},
    { 47,  8},
    { 55,  7}
};

// WZD dseg:5C3C
char itempow_lbx_file__ovr115[] = "ITEMPOW";
// WZD dseg:5C43
char empty_string__ovr115[] = "";
// WZD dseg:5C44
char spellscr_lbx_file__ovr115[] = "SPELLSCR";
// WZD dseg:5C4D
char cnst_TimesSign_2[] = " x";
// WZD dseg:5C50
char cnst_Cost_Col[] = "Cost:";
// WZD dseg:5C55
char cnst_Space_4[] = " ";
// WZD dseg:5C57
char cnst_Amulet[] = "Amulet";
// WZD dseg:5C5E
char cnst_Ring[] = "Ring";
// WZD dseg:5C63
char cnst_Cloak[] = "Cloak";
// WZD dseg:5C69
char cnst_Gauntlet[] = "Gauntlet";
// WZD dseg:5C72
char cnst_Helm[] = "Helm";
// WZD dseg:5C77
char cnst_Orb[] = "Orb";
// WZD dseg:5C7B
char cnst_Sword[] = "Sword";
// WZD dseg:5C81
char cnst_Mace[] = "Mace";
// WZD dseg:5C86
char cnst_Axe[] = "Axe";
// WZD dseg:5C8A
char cnst_Bow[] = "Bow";
// WZD dseg:5C8E
char cnst_Staff[] = "Staff";
// WZD dseg:5C94
char cnst_Wand[] = "Wand";
// WZD dseg:5C99
char cnst_Misc[] = "Misc";
// WZD dseg:5C9E
char cnst_Shield[] = "Shield";
// WZD dseg:5CA5
char cnst_ChainMail[] = "Chain";
// WZD dseg:5CB0
char cnst_PlateMail[] = "Plate";
// WZD dseg:5CBB
char cnst_Strength_2[] = "Strength";
// WZD dseg:5CC4
char cnst_Accuracy[] = "Accuracy";
// WZD dseg:5CCD
char cnst_Defense_3[] = "Defense";
// WZD dseg:5CD5
char cnst_Wizardry[] = "Wizardry";
// WZD dseg:5CDE
char cnst_Power[] = "Power";
// WZD dseg:5CE4
char cnst_Speed[] = "Speed";
// WZD dseg:5CEA
char cnst_Protection[] = "Protection";
// WZD dseg:5CF5
char cnst_Plus_4[] = "+";
// WZD dseg:5CF7
char cnst_Sp_Of_Sp_4[] = " of ";
// WZD dseg:5CFC
char cnst_HOTKEY_Esc18[] = "\x1B";
// WZD dseg:5CFE
char message_lbx_file__ovr115[] = "message";
// WZD dseg:5D06
char cnst_Charges[] = "Charges";
// WZD dseg:5D0E
char cnst_HOTKEY_F_3[] = "F";
// WZD dseg:5D10
char cnst_HOTKEY_B_4[] = "B";
// WZD dseg:5D12
char itemdata_lbx_file__ovr115[] = "Itemdata";

// WZD dseg:5D1B 00                                              align 2

// WZD dseg:5D1B                                                 END:  ovr115 - Initialized Data





// WZD dseg:C8B6                                                 BEGIN:  ovr115 - Uninitialized Data

// WZD dseg:C8B6
// ; array of 4 2-state images (unselected - selected)
SAMB_ptr m_itemmake_charges_segs[4];
// WZD dseg:C8BE
SAMB_ptr IMG_IC_SpellCharges;
// WZD dseg:C8C0
int16_t * Some_IC_Alloc_5;
// WZD dseg:C8C2
SAMB_ptr * m_itemmake_weapon_highlight_buttons_seg;
// WZD dseg:C8C4
SAMB_ptr * m_itemmake_weapon_buttons_seg;
// WZD dseg:C8C6
int16_t * ITEM_PwrLabel_States;
// WZD dseg:C8C8
int16_t * m_itemmake_weapon_type_powers_list;

// WZD dseg:C8CA
struct s_ITEM_POWER * _ITEM_POWERS;

// WZD dseg:C8CC
int16_t word_4336C;

// WZD dseg:C8CE
/*
    ¿ 4 arrays of 4 colors - normal, highlight, ... ?
    ~ [4][4] {177,178,179,180}
*/
uint8_t * m_itemmake_item_name_input_colors;
// WZD dseg:C8D0
int16_t m_itemmake_icon_window_left_arrow_button;
// WZD dseg:C8D2
int16_t m_itemmake_item_name_field;
// WZD dseg:C8D4
int16_t * m_itemmake_weapon_power_fields;
// WZD dseg:C8D6
int16_t m_itemmake_icon_window_right_arrow_button;
// WZD dseg:C8D8
int16_t m_itemmake_cost_window_ok_button;
// WZD dseg:C8DA
int16_t * m_itemmake_weapon_fields;

// WZD dseg:C8DC
/*
shared with 'Hire / Merchant' ovr127, which allocate it again for themselves, though the Unit View has its own, UV_item_icon_pict_seg (see the OGBUG in Load_Hire_Hero_Popup())

Load_Merchant_Popup()
    ITEM_Draw_Seg = Allocate_Next_Block(_screen_seg, 1200);

*/
SAMB_ptr m_itemmake_item_icon_bitmap_seg;

// WZD dseg:C8DE
int16_t m_itemmake_spellbook_idx;

// WZD dseg:C8E0
int16_t niu_did_select_spell;

// WZD dseg:C8E2
int16_t m_itemmake_item_icon_idx;

// WZD dseg:C8E4
SAMB_ptr m_itemmake_cost_window_ok_seg;

// WZD dseg:C8E6
int16_t m_itemmake_item_powers_count;

// WZD dseg:C8E8
int16_t m_itemmake_item_powers_array[MAX_ITEM_POWERS];

// WZD dseg:C8F0
int16_t m_itemmake_power_list_counts[3];

// WZD dseg:C8F6
int16_t m_itemmake_item_cost;

// WZD dseg:C8F8
int16_t m_itemmake_weapon_type_bits;

// WZD dseg:C8F8                                                 END:  ovr115 - Uninitialized Data



/*
    WIZARDS.EXE  ovr115
*/

// WZD o115p01
/*
; creates the memory allocations and loads the
; resources for the item crafting interface
; NOT ALL VALUES ARE IDENTIFIED YET!
*/
/*

*/
static void Load_Item_Make_Screen(void)
{
    SAMB_ptr Item_Crafting_BG = 0;
    int16_t itr = 0;

    _ITEM_POWERS = (struct s_ITEM_POWER * )Allocate_First_Block_Near(2010);

    m_itemmake_weapon_type_powers_list = (int16_t *)Allocate_Next_Block_Near(108);  // 54 2-byte values

    ITEM_PwrLabel_States = (int16_t *)Allocate_Next_Block_Near(108);  // 54 2-byte values

    m_itemmake_weapon_buttons_seg = (SAMB_ptr *)Allocate_Next_Block_Near((10 * sizeof(SAMB_ptr)));  // was 10 * 2 = 20, now 10 * 8 = 80

    m_itemmake_weapon_fields = (int16_t * )Allocate_Next_Block_Near(20);  // 10 2-byte values

    m_itemmake_item_name_input_colors = (uint8_t *)Allocate_Next_Block_Near(16);  // [4][4] 16, 1-byte, unsigned color values

    m_itemmake_weapon_power_fields = (int16_t *)Allocate_Next_Block_Near(108);  // 54 2-byte values

    m_itemmake_weapon_highlight_buttons_seg = (SAMB_ptr *)Allocate_Next_Block_Near((10 * sizeof(SAMB_ptr)));  // was 10 * 2 = 20, now 10 * 8 = 80

    Some_IC_Alloc_5 = (int16_t *)Allocate_Next_Block_Near(120);

    Farload_Data_Static(itempow_lbx_file__ovr115, 0, &_ITEM_POWERS[0], 0, 67, 30);

    // SPELLSCR.LBX, 013  "ENCHANT"     ""
    Item_Crafting_BG = Far_Reload(spellscr_lbx_file__ovr115, 13, _screen_seg);

    Set_Page_Off();

    Draw(0, 0, Item_Crafting_BG);

    Copy_Off_To_Back();

    Set_Page_On();

    // SPELLSCR.LBX, 024  "ENCHBUTT"    ""
    m_itemmake_cost_window_ok_seg = Far_Reload(spellscr_lbx_file__ovr115, 24, _screen_seg);

    for(itr = 0; itr < 16; itr++)
    {

        m_itemmake_item_name_input_colors[itr] = (177 + (itr % 4));

    }

    for(itr = 0; itr < 10; itr++)
    {

        // SPELLSCR.LBX, 014  "ENCHBUTT"    "sword"
        // SPELLSCR.LBX, 015  "ENCHBUTT"    "mace"
        // SPELLSCR.LBX, 016  "ENCHBUTT"    "axe"
        // SPELLSCR.LBX, 017  "ENCHBUTT"    "bow"
        // SPELLSCR.LBX, 018  "ENCHBUTT"    "staff"
        // SPELLSCR.LBX, 019  "ENCHBUTT"    "wand"
        // SPELLSCR.LBX, 020  "ENCHBUTT"    "misc"
        // SPELLSCR.LBX, 021  "ENCHBUTT"    "shield"
        // SPELLSCR.LBX, 022  "ENCHBUTT"    "chain"
        // SPELLSCR.LBX, 023  "ENCHBUTT"    "plate"
        m_itemmake_weapon_buttons_seg[itr] = Far_Reload_Next(spellscr_lbx_file__ovr115, (14 + itr), _screen_seg);

    }

    for(itr = 0; itr < 10; itr++)
    {

        // SPELLSCR.LBX, 025  "ENCHBUTT"    "sword gold"
        // SPELLSCR.LBX, 026  "ENCHBUTT"    "mace gold"
        // SPELLSCR.LBX, 027  "ENCHBUTT"    "axe gold"
        // SPELLSCR.LBX, 028  "ENCHBUTT"    "bow gold"
        // SPELLSCR.LBX, 029  "ENCHBUTT"    "staff gold"
        // SPELLSCR.LBX, 030  "ENCHBUTT"    "wand gold"
        // SPELLSCR.LBX, 031  "ENCHBUTT"    "misc gold"
        // SPELLSCR.LBX, 032  "ENCHBUTT"    "shield gold"
        // SPELLSCR.LBX, 033  "ENCHBUTT"    "chain gold"
        // SPELLSCR.LBX, 034  "ENCHBUTT"    "plate gold"
        m_itemmake_weapon_highlight_buttons_seg[itr] = Far_Reload_Next(spellscr_lbx_file__ovr115, (25 + itr), _screen_seg);

    }

    // SPELLSCR.LBX, 035  "ENCHBUTT"    "left pic button"
    m_itemmake_icon_window_left_arrow_seg = Far_Reload_Next(spellscr_lbx_file__ovr115, 35, _screen_seg);

    // SPELLSCR.LBX, 036  "ENCHBUTT"    "right pic button"
    m_itemmake_icon_window_right_arrow_seg = Far_Reload_Next(spellscr_lbx_file__ovr115, 36, _screen_seg);

    // SPELLSCR.LBX, 037  "CHARGES1"    ""
    IMG_IC_SpellCharges = Far_Reload_Next(spellscr_lbx_file__ovr115, 37, _screen_seg);

    for(itr = 0; itr < 4; itr++)
    {

        // SPELLSCR.LBX, 038  "CHARGES"     "x1"
        // SPELLSCR.LBX, 039  "CHARGES"     "x2"
        // SPELLSCR.LBX, 040  "CHARGES"     "x3"
        // SPELLSCR.LBX, 041  "CHARGES"     "x4"
        m_itemmake_charges_segs[itr] = Far_Reload_Next(spellscr_lbx_file__ovr115, (38 + itr), _screen_seg);

    }

    m_itemmake_item_icon_bitmap_seg = Allocate_Next_Block(_screen_seg, 30);  // 30 PR  480 B

    niu_did_select_spell = 0;

    m_itemmake_weapon_type_bits = 1;

}


// WZD o115p02
static void Draw_Item_Make_Screen(void)
{
    int16_t attribute_column = 0;
    int16_t itr_current_columns_counts = 0;
    int16_t y_start = 0;
    int16_t x_start = 0;
    uint8_t colors1[COLOR_SET_COUNT] = { 0, 177, 178, 179 };
    uint8_t colors2[COLOR_SET_COUNT] = { 0, 31, 29, 28 };
    int16_t cost_reduction = 0;
    int16_t item_cost = 0;
    int16_t powers_count = 0;
    int16_t itr = 0;

    Copy_Back_To_Off();

    for(attribute_column = 0; attribute_column < 3; attribute_column++)
    {

        powers_count = 0;

        for(itr_current_columns_counts = 0; itr_current_columns_counts < attribute_column; itr_current_columns_counts++)
        {

            powers_count += m_itemmake_power_list_counts[itr_current_columns_counts];

        }

        if((m_itemmake_weapon_type_powers_list[powers_count] == ST_UNDEFINED) && (attribute_column == 2))
        {

            y_start = 36;

        }
        else
        {

            y_start = 41;

        }

        x_start = (10 + (attribute_column * 85));

        if(attribute_column == 2)
        {

            x_start += 17;

        }

        for(itr = 0; m_itemmake_power_list_counts[attribute_column] > itr; itr++)
        {

            if(m_itemmake_weapon_type_powers_list[(powers_count + itr)] == ST_UNDEFINED)
            {

                y_start += 3;

            }
            else
            {

                if(ITEM_PwrLabel_States[(powers_count + itr)] != ST_TRUE)
                {

                    Set_Outline_Color(18);

                    Set_Remap_Font_Style(3, colors2);

                    Set_Font_Style_Shadow_Up(3, 15, 0, 0);

                    if(attribute_column == 2)
                    {

                        Print(x_start, y_start, _ITEM_POWERS[(m_itemmake_weapon_type_powers_list[(powers_count + itr)])].name);

                    }
                    else
                    {

                        _ITEM_POWERS[(m_itemmake_weapon_type_powers_list[(powers_count + itr)])].name[3] = '\0';

                        Print_Right((x_start + 10), y_start, _ITEM_POWERS[(m_itemmake_weapon_type_powers_list[(powers_count + itr)])].name);

                        Print((x_start + 14), y_start, &_ITEM_POWERS[(m_itemmake_weapon_type_powers_list[(powers_count + itr)])].name[4]);

                        _ITEM_POWERS[(m_itemmake_weapon_type_powers_list[(powers_count + itr)])].name[3] = ' ';


                    }

                    Set_Outline_Color(16);

                    Set_Remap_Font_Style(3, colors2);

                    Set_Font_Style_Shadow_Up(3, 15, 0, 0);

                    if(attribute_column == 2)
                    {
                        Print(x_start, y_start, _ITEM_POWERS[(m_itemmake_weapon_type_powers_list[(powers_count + itr)])].name);

                    }
                    else
                    {


                        _ITEM_POWERS[(m_itemmake_weapon_type_powers_list[(powers_count + itr)])].name[3] = '\0';

                        Print_Right((x_start + 10), y_start, _ITEM_POWERS[(m_itemmake_weapon_type_powers_list[(powers_count + itr)])].name);

                        Print((x_start + 14), y_start, &_ITEM_POWERS[(m_itemmake_weapon_type_powers_list[(powers_count + itr)])].name[4]);

                        _ITEM_POWERS[(m_itemmake_weapon_type_powers_list[(powers_count + itr)])].name[3] = ' ';

                    }

                }
                else
                {

                    Set_Outline_Color(18);

                    Set_Remap_Font_Style(3, colors1);

                    Set_Font_Style_Shadow_Up(3, 15, 0, 0);

                    if(m_itemmake_weapon_type_powers_list[(powers_count + itr)] == 65)  // "Spell Charges"
                    {

                        itr_current_columns_counts = Print_Far(x_start, y_start, spell_data_table[_ITEMS[MAX_ITEM_COUNT].embed_spell_idx].name);

                        itr_current_columns_counts = Print(itr_current_columns_counts, y_start, cnst_TimesSign_2);

                        Print_Integer(itr_current_columns_counts, y_start, _ITEMS[MAX_ITEM_COUNT].embed_spell_cnt);

                    }
                    else
                    {

                        if(attribute_column == 2)
                        {

                            Print(x_start, y_start, _ITEM_POWERS[(m_itemmake_weapon_type_powers_list[(powers_count + itr)])].name);

                        }
                        else
                        {

                            _ITEM_POWERS[(m_itemmake_weapon_type_powers_list[(powers_count + itr)])].name[3] = '\0';

                            Print_Right((x_start + 10), y_start, _ITEM_POWERS[(m_itemmake_weapon_type_powers_list[(powers_count + itr)])].name);

                            Print((x_start + 14), y_start, &_ITEM_POWERS[(m_itemmake_weapon_type_powers_list[(powers_count + itr)])].name[4]);

                            _ITEM_POWERS[(m_itemmake_weapon_type_powers_list[(powers_count + itr)])].name[3] = ' ';


                        }

                    }

                    Set_Outline_Color(16);

                    Set_Remap_Font_Style(3, colors1);

                    Set_Font_Style_Shadow_Up(3, 15, 0, 0);

                    if(m_itemmake_weapon_type_powers_list[(powers_count + itr)] == 65)  // "Spell Charges"
                    {

                        itr_current_columns_counts = Print_Far(x_start, y_start, spell_data_table[_ITEMS[MAX_ITEM_COUNT].embed_spell_idx].name);

                        itr_current_columns_counts = Print(itr_current_columns_counts, y_start, cnst_TimesSign_2);

                        Print_Integer(itr_current_columns_counts, y_start, _ITEMS[MAX_ITEM_COUNT].embed_spell_cnt);

                    }
                    else
                    {

                        if(attribute_column == 2)
                        {
                            Print(x_start, y_start, _ITEM_POWERS[(m_itemmake_weapon_type_powers_list[(powers_count + itr)])].name);

                        }
                        else
                        {

                            _ITEM_POWERS[(m_itemmake_weapon_type_powers_list[(powers_count + itr)])].name[3] = '\0';

                            Print_Right((x_start + 10), y_start, _ITEM_POWERS[(m_itemmake_weapon_type_powers_list[(powers_count + itr)])].name);

                            Print((x_start + 14), y_start, &_ITEM_POWERS[(m_itemmake_weapon_type_powers_list[(powers_count + itr)])].name[4]);

                            _ITEM_POWERS[(m_itemmake_weapon_type_powers_list[(powers_count + itr)])].name[3] = ' ';

                        }
                        
                    }

                }

                y_start += 11;

            }

        }

    }

    Set_Remap_Font_Style(3, &COL_DeselectItemName[0]);

    Set_Font_Style_Shadow_Down(3, 15, 4, 4);

    Set_Outline_Color(17);

    x_start = Print(198, 185, cnst_Cost_Col);

    cost_reduction = Casting_Cost_Reduction(HUMAN_PLAYER_IDX, spl_Enchant_Item);

    item_cost = m_itemmake_item_cost;

    item_cost -= ((item_cost * cost_reduction) / 100);

    // x_start = Print_Integer((x_start - 1), 185, item_cost);
    /* HACK */  x_start = Print_Integer((x_start + 4), 185, item_cost);

    Draw_Item_Icon_With_Enchantment_Outline(MAX_ITEM_COUNT, m_itemmake_item_icon_bitmap_seg);

    Draw_Bitmap_Sprite(4, 5, m_itemmake_item_icon_bitmap_seg);

    Cycle_Item_Enchantment_Animation();

}


// WZD o115p03
/*
; returns a pointer to the near string that corresponds to the base item type name for the item's icon
Sword, Mace, Axe, Bow, Staff, Wand, Misc, Shield, Chain, Plate, Amulet, Ring, Cloak, Gauntlet, Helm, Orb
*/
char * Get_Item_Type_Name(int16_t item_idx)
{
    char * Misc_Item_Names[6] = { 0, 0, 0, 0, 0, 0 };
    char * Base_Item_Names[10] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t item_icon_idx = 0;

    Misc_Item_Names[0] = cnst_Amulet;
    Misc_Item_Names[1] = cnst_Ring;
    Misc_Item_Names[2] = cnst_Cloak;
    Misc_Item_Names[3] = cnst_Gauntlet;
    Misc_Item_Names[4] = cnst_Helm;
    Misc_Item_Names[5] = cnst_Orb;

    Base_Item_Names[0] = cnst_Sword;
    Base_Item_Names[1] = cnst_Mace;
    Base_Item_Names[2] = cnst_Axe;
    Base_Item_Names[3] = cnst_Bow;
    Base_Item_Names[4] = cnst_Staff;
    Base_Item_Names[5] = cnst_Wand;
    Base_Item_Names[6] = cnst_Misc;
    Base_Item_Names[7] = cnst_Shield;
    Base_Item_Names[8] = cnst_ChainMail;
    Base_Item_Names[9] = cnst_PlateMail;

    item_icon_idx = _ITEMS[item_idx].icon_idx;

    if(_ITEMS[item_idx].type == it_Misc)
    {
        if(item_icon_idx <= 77) { return Misc_Item_Names[0]; }
        else if(item_icon_idx <= 83) { return Misc_Item_Names[1]; }
        if(item_icon_idx <= 89) { return Misc_Item_Names[2]; }
        else if(item_icon_idx <= 93) { return Misc_Item_Names[3]; }
        else if(item_icon_idx <= 100) { return Misc_Item_Names[4]; }
        else { return Misc_Item_Names[5]; }
    }

    return Base_Item_Names[_ITEMS[item_idx].type];
}


// WZD o115p04
/*

; returns a volatile pointer to a default name generated from the item's selected powers

*/
static const char * Get_Item_Name(int16_t item_idx)
{
    char spell_name[LEN_SPELL_NAME] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    char * Attrib_Suffixes[7] = { 0, 0, 0, 0, 0, 0, 0 };
    /* OGBUG  item_name is a 30-byte buffer in this function's stack frame (bp-36h) and its address is the return value; the callers copy it straight away */
    /* OGBUG  a '+N' name can be longer than the 30 bytes, e.g. "+6 Plate Mail of Invulnerability" (32 characters + NUL), and strcat() writes past item_name into temp_buffer; the 3 x Delete_Structure_Near(0, item_name, 1, 30) below only shift the first 30 bytes, so that name becomes "Plate Mail of Invulnerabili" */
    // static char item_name[LEN_ITEM_NAME] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    /* HACK */  static char item_name[(LEN_ITEM_NAME + LEN_ITEM_NAME)] = { 0 };  /* CLAUDE */  // static, so the returned pointer stays valid; oversized, so the overflowing strcat() stays inside the buffer (the trim below still works on the first LEN_ITEM_NAME bytes, as in the OG)
    char temp_buffer[LEN_TEMP_BUFFER] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t Have_Prefix = 0;
    int16_t Unprocessed_Powers[NUM_ITEM_POWERS] = { 0, 0, 0, 0 };
    int16_t Highest_Index_Power = 0;
    int16_t item_type = 0;
    int16_t item_type_bit_idx = 0;
    int16_t itr = 0;


    Attrib_Suffixes[0] = cnst_Strength_2;
    Attrib_Suffixes[1] = cnst_Accuracy;
    Attrib_Suffixes[2] = cnst_Defense_3;
    Attrib_Suffixes[3] = cnst_Wizardry;
    Attrib_Suffixes[4] = cnst_Power;
    Attrib_Suffixes[5] = cnst_Speed;
    Attrib_Suffixes[6] = cnst_Protection;


    item_type_bit_idx = m_itemmake_weapon_type_bits;
    item_type = 0;
    while(item_type_bit_idx > 1)
    {
        item_type++;
        item_type_bit_idx = (item_type_bit_idx >> 1);
    }

    for(itr = 0; itr < NUM_ITEM_POWERS; itr++)
    {
        Unprocessed_Powers[itr] = m_itemmake_item_powers_array[itr];
    }


    Have_Prefix = ST_FALSE;

    for(itr = 0; itr < NUM_ITEM_POWERS; itr++)
    {
        if((Unprocessed_Powers[itr] > -1) && (Unprocessed_Powers[itr] < 6) && (item_type < it_Misc))
        {
            stu_strcpy(item_name, cnst_Plus_4);
            stu_itoa((Unprocessed_Powers[itr] + 1), temp_buffer, 10);
            stu_strcat(item_name, temp_buffer);
            stu_strcat(item_name, cnst_Space_4);
            stu_strcat(item_name, Get_Item_Type_Name(item_idx));  // Sword, Mace, Axe, Bow, Staff, Wand, Misc, Shield, Chain, Plate, Amulet, Ring, Cloak, Gauntlet, Helm, Orb

            Unprocessed_Powers[itr] = -2;

            Have_Prefix = ST_TRUE;

            break;
        }
    }

    for(itr = 0; itr < 4; itr++)
    {
        if((Unprocessed_Powers[itr] > 5) && (Unprocessed_Powers[itr] < 12) && (item_type > it_Misc))
        {
            stu_strcpy(item_name, cnst_Plus_4);
            stu_itoa((Unprocessed_Powers[itr] - 5), temp_buffer, 10);
            stu_strcat(item_name, temp_buffer);
            stu_strcat(item_name, cnst_Space_4);
            stu_strcat(item_name, Get_Item_Type_Name(item_idx));

            Unprocessed_Powers[itr] = -2;

            Have_Prefix = ST_TRUE;

            break;
        }
    }


    if(Have_Prefix != ST_TRUE)
    {
        if(item_type == it_Misc)
        {
            // jmp     short $+2
        }
        stu_strcpy(item_name, Get_Item_Type_Name(item_idx));
    }


    Highest_Index_Power = -1;

    for(itr = 0; itr < NUM_ITEM_POWERS; itr++)
    {
        if(Unprocessed_Powers[itr] > Highest_Index_Power) { Highest_Index_Power = Unprocessed_Powers[itr]; }
    }

    if(Highest_Index_Power > -1)
    {
        stu_strcat(item_name, cnst_Sp_Of_Sp_4);

        if(Highest_Index_Power < 33) { stu_strcat(item_name, Attrib_Suffixes[_ITEM_POWERS[Highest_Index_Power].type]); }
        else if(Highest_Index_Power == 65)
        {
            stu_strcpy(spell_name, spell_data_table[(uint8_t)_ITEMS[item_idx].embed_spell_idx].name);
            stu_strcat(item_name, spell_name);
            if(strlen(item_name) < 26)
            {
                stu_strcat(item_name, cnst_TimesSign_2);
                stu_itoa((int8_t)_ITEMS[item_idx].embed_spell_cnt, temp_buffer, 10);
                stu_strcat(item_name, temp_buffer);
            }
        }
        else
        {
            stu_strcat(item_name, _ITEM_POWERS[Highest_Index_Power].name);
        }

    }

    if(Have_Prefix == ST_TRUE)
    {
        if(strlen(item_name) > 26)
        {
            for(itr = 0; itr < 3; itr++)
            {
                Delete_Structure_Near(0, (uint8_t *)&item_name, 1, 30);
            }
        }
    }

    return item_name;
}


// WZD o115p05
/*
; calculates and returns the total cost of crafting the
; selected item, accounting for its base cost (but not
; any retorts)
*/
static int16_t Get_Item_Cost(int16_t item_idx)
{
    int16_t item_type_base_cost[10] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t item_type = 0;
    int16_t item_type_bit_idx = 0;
    int16_t itr = 0;
    int16_t item_cost = 0;

    memcpy(item_type_base_cost, m_item_type_base_cost, 20);

    item_type_bit_idx = m_itemmake_weapon_type_bits;
    item_type = 0;
    while(item_type_bit_idx > 1)
    {
        item_type++;
        item_type_bit_idx = (item_type_bit_idx >> 1);
    }

    item_cost = item_type_base_cost[item_type];

    for(itr = 0; itr < NUM_ITEM_POWERS; itr++)
    {
        if(m_itemmake_item_powers_array[itr] > -1)
        {
            if(m_itemmake_item_powers_array[itr] == 65)
            {
                item_cost += (spell_data_table[_ITEMS[item_idx].embed_spell_idx].casting_cost * _ITEMS[item_idx].embed_spell_cnt * 20);
            }
            else
            {
                if((item_type == it_Misc) && (m_itemmake_item_powers_array[itr] < 33))
                {
                    (item_cost += _ITEM_POWERS[m_itemmake_item_powers_array[itr]].cost * 2);
                }
                else
                {
                    item_cost += _ITEM_POWERS[m_itemmake_item_powers_array[itr]].cost;
                }
            }
        }
    }

    return item_cost;
}


// WZD o115p06
static void Build_Item_Make_Spell_List(void)
{
    int16_t var_5 = 0;
    int16_t var_4 = 0;
    int16_t itr2 = 0;
    int16_t itr1 = 0;

    m_spell_list_count = 0;

    for(itr1 = 0; itr1 < 92; itr1++)
    {

        Some_IC_Alloc_5[itr1] = 0;

    }

    for(itr1 = 0; itr1 < NUM_MAGIC_REALMS; itr1++)
    {

        for(itr2 = 0; itr2 < NUM_SPELLS_PER_MAGIC_REALM; itr2++)
        {

            var_4 = 0;

            var_5 = (((itr1 * NUM_SPELLS_PER_MAGIC_REALM) + itr2) + 1);

            if(_players[HUMAN_PLAYER_IDX].spells_list[((itr1 * NUM_SPELLS_PER_MAGIC_REALM) + itr2)] == 2)
            {

                if((spell_data_table[var_5].Eligibility != 1) && (spell_data_table[var_5].Eligibility != 5))
                {

                    Some_IC_Alloc_5[m_spell_list_count] = var_5;

                    m_spell_list_count++;

                }

            }

        }

    }


}


// WZD o115p07
/*
; creates the controls for the item creation screen,
; including the name edit box and all the buttons and
; power labels, setting inactive ones to index -1000
*/
/*
 2 icon window arrows
 1 item name window input field
 ? attribute enchantments
 ? spell-specific enchantments
 1 cost window ok button
10 weapon buttons
*/
static void Add_Item_Make_Screen_Fields(void)
{
    int16_t x_start = 0;
    int16_t FullList_LoopVar = 0;
    int16_t itr_current_columns_counts = 0;
    int16_t itr = 0;
    int16_t itr_columns = 0;
    int16_t y_start = 0;

    Clear_Fields();

    Set_Remap_Font_Style(1, COL_DeselectItemName);

    Set_Font_Style(1, 15, 4, 4);

    Set_Alias_Color(17);

    // item name window
    m_itemmake_item_name_field = Add_Input_Field(30, 13, 118, &GUI_NearMsgString[0], LEN_ITEM_MAKE_NAME, 0, 0, 0, m_itemmake_item_name_input_colors, empty_string__ovr115, ST_UNDEFINED);

    // weapon buttons
    for(itr = 0; itr < 10; itr++)
    {

        if((m_itemmake_weapon_type_bits & (1 << itr)) != 0)
        {

            // selected / highlighted
            m_itemmake_weapon_fields[itr] = Add_Button_Field((156 + (33 * (itr % 5))), (3 + (15 * (itr / 5))), empty_string__ovr115, m_itemmake_weapon_highlight_buttons_seg[itr], empty_string__ovr115, ST_UNDEFINED);

        }
        else
        {

            // deselected / normal
            m_itemmake_weapon_fields[itr] = Add_Button_Field((156 + (33 * (itr % 5))), (3 + (15 * (itr / 5))), empty_string__ovr115, m_itemmake_weapon_buttons_seg[itr], empty_string__ovr115, ST_UNDEFINED);

        }

    }

    m_itemmake_cost_window_ok_button = Add_Button_Field(281, 180, empty_string__ovr115, m_itemmake_cost_window_ok_seg, cnst_HOTKEY_Esc18, ST_UNDEFINED);

    m_itemmake_icon_window_left_arrow_button = Add_Button_Field(4, 24, empty_string__ovr115, m_itemmake_icon_window_left_arrow_seg, empty_string__ovr115, ST_UNDEFINED);

    m_itemmake_icon_window_right_arrow_button = Add_Button_Field(17, 24, empty_string__ovr115, m_itemmake_icon_window_right_arrow_seg, empty_string__ovr115, ST_UNDEFINED);

    // 
    for(itr_columns = 0; itr_columns < 3; itr_columns++)
    {

        FullList_LoopVar = 0;

        for(itr_current_columns_counts = 0; itr_current_columns_counts < itr_columns; itr_current_columns_counts++)
        {

            FullList_LoopVar += m_itemmake_power_list_counts[itr_current_columns_counts];

        }

        if((m_itemmake_weapon_type_powers_list[FullList_LoopVar] == ST_UNDEFINED) && (itr_columns == 2))
        {

            y_start = 36;

        }
        else
        {

            y_start = 41;

        }

        x_start = (10 + (itr_columns * 85));

        if(itr_columns == 2)
        {
            
            x_start += 17;

        }

        for(itr = 0; m_itemmake_power_list_counts[itr_columns] > itr; itr++)
        {

            if(m_itemmake_weapon_type_powers_list[(FullList_LoopVar + itr)] == ST_UNDEFINED)
            {

                m_itemmake_weapon_power_fields[(FullList_LoopVar + itr)] = INVALID_FIELD;

                y_start += 3;

            }
            else
            {

                if(itr_columns != 2)
                {

                    m_itemmake_weapon_power_fields[(FullList_LoopVar + itr)] = Add_Hidden_Field(x_start, (y_start - 2), (x_start + 78),(y_start + 7), empty_string__ovr115, ST_UNDEFINED);

                    y_start += 11;

                }
                else
                {

                    m_itemmake_weapon_power_fields[(FullList_LoopVar + itr)] = Add_Hidden_Field(x_start, (y_start - 2), (x_start + 98),(y_start + 7), empty_string__ovr115, ST_UNDEFINED);

                    y_start += 11;

                }

            }

        }

    }

}

// WZD o115p08
/*

if(spell_data_table[spell_idx].type == scc_Crafting_Spell)
    if(spell_idx == spl_Enchant_Item)
        _players[player_idx].casting_cost_remaining = IDK_CreateArtifact(0, 0);
    else if(spell_idx == spl_Create_Artifact)
        _players[player_idx].casting_cost_remaining = IDK_CreateArtifact(0, 1);

*/
int16_t Item_Make_Screen(int16_t player_idx, int16_t type)
{
    struct s_ITEM_TYPE_ICONS_ENTRY Item_Type_Icon_Ranges[10] = { {0,0}, {0,0}, {0,0}, {0,0}, {0,0}, {0,0}, {0,0}, {0,0}, {0,0}, {0,0} };
    char message[LEN_MESSAGE_STRING] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t weapon_type_num = 0;
    int16_t itr2 = 0;
    int16_t cost_reduction = 0;
    int16_t G_Removed_Power = 0;
    int16_t in_text_edit = 0;
    int16_t leave_screen = 0;
    int16_t input_field_idx = 0;
    int16_t var_6 = 0;
    int16_t itr_field_arrays = 0;  // used to iter on powers fields and weapons fields
    int16_t max_power_cost = 0;
    int16_t itr = 0;
    int16_t item_power_type = 0;

    memcpy(Item_Type_Icon_Ranges, ITEM_IconRanges, (10 * sizeof(struct s_ITEM_TYPE_ICONS_ENTRY)));
    
    memset(&_ITEMS[MAX_ITEM_COUNT], 0, sizeof(struct s_ITEM));

    if(type != 0)  /* Create Artifact */
    {

        max_power_cost = 10000;

    }
    else  /* Enchant Item */
    {

        max_power_cost = 200;

    }
    
    m_itemmake_item_icon_idx = 0;

    weapon_type_num = it_Sword;

    m_itemmake_weapon_type_bits = 1;  // meaningless value or actually the correct bits for sword?

    in_text_edit = ST_FALSE;

    Load_Item_Make_Screen();

    Build_Item_Powers_List(player_idx, max_power_cost);

    Assign_Auto_Function(Draw_Item_Make_Screen, 2);

    m_itemmake_item_powers_count = 0;

    for(itr = 0; itr < 4; itr++)
    {

        m_itemmake_item_powers_array[itr] = -2;

    }

    _page_flip_effect = pfe_Dissolve;

    leave_screen = ST_FALSE;

    for(itr2 = 0; itr2 < 54; itr2++)
    {

        ITEM_PwrLabel_States[itr2] = 0;

    }

    m_itemmake_item_cost = Get_Item_Cost(MAX_ITEM_COUNT);

    /* OGBUG: harmless -- the asm passes strcpy() a third argument, 0, which strcpy() ignores: the 0 is pushed before Get_Item_Name() is called, Get_Item_Name()
       gets only the item index (pop cx), and strcpy() is followed by add sp, 6. Probably a slip in the source; the call for item 136 passes the usual two. */
    stu_strcpy(GUI_NearMsgString, Get_Item_Name(MAX_ITEM_COUNT));

    Create_Item_Record(MAX_ITEM_COUNT);

    Add_Item_Make_Screen_Fields();

Item_Make_Screen_Loop:
    while(leave_screen == ST_FALSE)
    {

        input_field_idx = Get_Input();


        if(input_field_idx == m_itemmake_cost_window_ok_button)
        {

            leave_screen = ST_TRUE;

        }


        /*
            BEGIN: Left-Click Item Power
        */
        for(itr_field_arrays = 0; (m_itemmake_power_list_counts[0] + m_itemmake_power_list_counts[1] + m_itemmake_power_list_counts[2]) > itr_field_arrays; itr_field_arrays++)
        {

            if(m_itemmake_weapon_power_fields[itr_field_arrays] == input_field_idx)
            {


                if(_ITEM_POWERS[m_itemmake_weapon_type_powers_list[itr_field_arrays]].type != ipt_Special)
                {

                    var_6 = _ITEM_POWERS[m_itemmake_weapon_type_powers_list[itr_field_arrays]].type;

                    itr2 = 0;
                    while(_ITEM_POWERS[m_itemmake_weapon_type_powers_list[itr2]].type != var_6)
                    {
                        itr2++;
                    }

                    while(_ITEM_POWERS[m_itemmake_weapon_type_powers_list[itr2]].type == var_6)
                    {
                    
                        if(itr_field_arrays != itr2)
                        {

                            if(ITEM_PwrLabel_States[itr2] > 0)
                            {

                                m_itemmake_item_powers_count--;

                                for(itr = 0; itr < 4; itr++)
                                {

                                    if(m_itemmake_item_powers_array[itr] == m_itemmake_weapon_type_powers_list[itr2])
                                    {

                                        _ITEMS[MAX_ITEM_COUNT].powers ^= _ITEM_POWERS[m_itemmake_weapon_type_powers_list[itr2]].powers;

                                        Delete_Structure_Near(itr, (uint8_t *)&m_itemmake_item_powers_array[0], 2, 4);

                                        m_itemmake_item_powers_array[3] = -2;

                                    }

                                }

                            }
                            ITEM_PwrLabel_States[itr2] = 0;

                        }

                        itr2++;

                    }

                }

                for(itr = 0; itr < 4; itr++)
                {

                    if(m_itemmake_item_powers_array[itr] == m_itemmake_weapon_type_powers_list[itr_field_arrays])
                    {

                        /* OGBUG  un-picking "Spell Charges" (power 65) by clicking it again removes the power but leaves _ITEMS[MAX_ITEM_COUNT].embed_spell_idx / embed_spell_cnt set (only the weapon-type change below clears them); Create_Item_Record() carries them over, so the finished item keeps the spell and charges while Get_Item_Cost() and Get_Item_Name() no longer count them */
                        _ITEMS[MAX_ITEM_COUNT].powers ^= _ITEM_POWERS[m_itemmake_weapon_type_powers_list[itr_field_arrays]].powers;

                        Delete_Structure_Near(itr, (uint8_t *)&m_itemmake_item_powers_array[0], 2, 4);

                        m_itemmake_item_powers_array[3] = -2;

                        m_itemmake_item_powers_count--;

                        TOGGLE(ITEM_PwrLabel_States[itr_field_arrays]);

                        G_Removed_Power = ST_TRUE;

                    }

                }

                if(m_itemmake_item_powers_count == 4)
                {

                    Clear_Fields();

                    Farload_Data_Static(message_lbx_file__ovr115, 0, &message[0], 0, 1, 150);  // "only 4 powers may be enchanted into an item"

                    Warning_Box0(message);

                }
                else
                {

                    if(G_Removed_Power != ST_TRUE)
                    {

                        if(m_itemmake_weapon_type_powers_list[itr_field_arrays] == 65)
                        {

                            Build_Item_Make_Spell_List();

                            itr2 = (uint8_t)Item_Make_Spellbook_Popup();

                            if(itr2 > 0)
                            {

                                _ITEMS[MAX_ITEM_COUNT].embed_spell_idx = (int8_t)itr2;

                                niu_did_select_spell = ST_TRUE;

                                m_itemmake_item_powers_array[m_itemmake_item_powers_count] = m_itemmake_weapon_type_powers_list[itr_field_arrays];

                                m_itemmake_item_powers_count++;

                                TOGGLE(ITEM_PwrLabel_States[itr_field_arrays]);

                            }
                            else
                            {

                                _ITEMS[MAX_ITEM_COUNT].embed_spell_cnt = 0;

                                _ITEMS[MAX_ITEM_COUNT].embed_spell_idx = 0;

                                niu_did_select_spell = ST_FALSE;

                            }

                            Assign_Auto_Function(Draw_Item_Make_Screen, 2);

                        }
                        else
                        {

                            m_itemmake_item_powers_array[m_itemmake_item_powers_count] = m_itemmake_weapon_type_powers_list[itr_field_arrays];

                            m_itemmake_item_powers_count++;

                            TOGGLE(ITEM_PwrLabel_States[itr_field_arrays]);

                        }

                    }

                }

                G_Removed_Power = ST_FALSE;

                m_itemmake_item_cost = Get_Item_Cost(MAX_ITEM_COUNT);

            }

        }
        /*
            END: Left-Click Item Power
        */


        /*
            BEGIN:  Weapon Buttons
        */
        for(itr_field_arrays = 0; itr_field_arrays < 10; itr_field_arrays++)
        {

            if(m_itemmake_weapon_fields[itr_field_arrays] == input_field_idx)
            {

                m_itemmake_weapon_type_bits = (1 << itr_field_arrays);

                itr2 = m_itemmake_weapon_type_bits;

                weapon_type_num = 0;

                while(itr2 > 1)
                {

                    weapon_type_num += 1;

                    itr2 >>= 1;

                }

                m_itemmake_item_icon_idx = Item_Type_Icon_Ranges[weapon_type_num].start;

                _ITEMS[MAX_ITEM_COUNT].icon_idx = m_itemmake_item_icon_idx;

                Build_Item_Powers_List(player_idx, max_power_cost);

                for(itr2 = 0; (m_itemmake_power_list_counts[0] + m_itemmake_power_list_counts[1] + m_itemmake_power_list_counts[2]) > itr2; itr2++)
                {

                    ITEM_PwrLabel_States[itr2] = ST_FALSE;

                    for(itr = 0; itr < 4; itr++)
                    {

                        if(m_itemmake_weapon_type_powers_list[itr2] == m_itemmake_item_powers_array[itr])
                        {

                            m_itemmake_item_powers_array[itr] += 100;

                            ITEM_PwrLabel_States[itr2] = ST_TRUE;

                        }

                    }

                }

                for(itr = 0; itr < 4; itr++)
                {

                    if(m_itemmake_item_powers_array[itr] < 100)
                    {

                        if(m_itemmake_item_powers_array[itr] > -1)
                        {

                            if(m_itemmake_item_powers_array[itr] == 65)
                            {

                                _ITEMS[MAX_ITEM_COUNT].embed_spell_cnt = 0;

                                _ITEMS[MAX_ITEM_COUNT].embed_spell_idx = 0;

                            }

                            _ITEMS[MAX_ITEM_COUNT].powers ^= _ITEM_POWERS[m_itemmake_item_powers_array[itr]].powers;

                            Delete_Structure_Near(itr, (uint8_t *)&m_itemmake_item_powers_array[0], 2, 4);

                            itr--;

                            m_itemmake_item_powers_array[3] = -2;

                            m_itemmake_item_powers_count--;

                        }

                    }
                    else
                    {

                        m_itemmake_item_powers_array[itr] -= 100;

                    }

                }

                m_itemmake_item_cost = Get_Item_Cost(MAX_ITEM_COUNT);

                break;

            }

        }
        /*
            END:  Weapon Buttons
        */


        // item name window
        if(input_field_idx == m_itemmake_item_name_field)
        {

            in_text_edit = ST_TRUE;

        }


        // icon window
        if(input_field_idx == m_itemmake_icon_window_left_arrow_button)
        {

            m_itemmake_item_icon_idx--;

            if(Item_Type_Icon_Ranges[weapon_type_num].start > m_itemmake_item_icon_idx)
            {
                m_itemmake_item_icon_idx += Item_Type_Icon_Ranges[weapon_type_num].count;
            }

        }

        if(input_field_idx == m_itemmake_icon_window_right_arrow_button)
        {
            
            m_itemmake_item_icon_idx++;

            if((Item_Type_Icon_Ranges[weapon_type_num].start + Item_Type_Icon_Ranges[weapon_type_num].count) == m_itemmake_item_icon_idx)
            {
                m_itemmake_item_icon_idx = Item_Type_Icon_Ranges[weapon_type_num].start;
            }

        }


        Add_Item_Make_Screen_Fields();

        Create_Item_Record(MAX_ITEM_COUNT);

        if(in_text_edit == ST_FALSE)
        {

            /* OGBUG: harmless -- the asm passes strcpy() a third argument, 0, which strcpy() ignores: the 0 is pushed before Get_Item_Name() is called, Get_Item_Name()
               gets only the item index (pop cx), and strcpy() is followed by add sp, 6. Probably a slip in the source; the call for item 136 passes the usual two. */
            stu_strcpy(GUI_NearMsgString, Get_Item_Name(MAX_ITEM_COUNT));

        }

        if(leave_screen == ST_FALSE)
        {
            
            Set_Page_Off();

            Draw_Item_Make_Screen();

            Draw_Visible_Fields();

            Toggle_Pages_Effect();

            _page_flip_effect = pfe_Default;

        }

    }

    /* OGBUG  the Artificer / Runemaster discount comes off the returned casting cost only; the item already built in _ITEMS[137] by Create_Item_Record() keeps its full cost, and Destroy_Item() pays half of that, so with both retorts (25% paid) smashing the item returns more mana than it cost */
    cost_reduction = Casting_Cost_Reduction(HUMAN_PLAYER_IDX, spl_Enchant_Item);

    m_itemmake_item_cost -= ((m_itemmake_item_cost * cost_reduction) / 100);

    if(m_itemmake_item_powers_count == 0)
    {

        Farload_Data_Static(message_lbx_file__ovr115, 0, &message[0], 1, 1, 150);

        leave_screen = Confirmation_Box(message);

        m_itemmake_item_cost = 0;

        if(leave_screen == ST_FALSE) { goto Item_Make_Screen_Loop; }

    }

    Clear_Fields();

    return m_itemmake_item_cost;

}

// WZD o115p09
static void Create_Item_Record(int16_t item_idx)
{
    int16_t embed_spell_cnt;
    int16_t embed_spell_idx;
    int16_t weapon_type_num;
    int16_t weapon_type_bits;
    int16_t itr;

    embed_spell_idx = _ITEMS[item_idx].embed_spell_idx;

    embed_spell_cnt = _ITEMS[item_idx].embed_spell_cnt;

    memset(&_ITEMS[item_idx], 0, sizeof(_ITEMS[0]));

    stu_strcpy(_ITEMS[item_idx].name, GUI_NearMsgString);

    _ITEMS[item_idx].embed_spell_idx = (int8_t)embed_spell_idx;

    _ITEMS[item_idx].embed_spell_cnt = embed_spell_cnt;

    weapon_type_bits = m_itemmake_weapon_type_bits;

    weapon_type_num = 0;

    while(weapon_type_bits > 1)
    {

        weapon_type_num++;

        weapon_type_bits = (weapon_type_bits >> 1);

    }

    _ITEMS[item_idx].icon_idx = (int8_t)m_itemmake_item_icon_idx;

    _ITEMS[item_idx].type = (int8_t)weapon_type_num;

    _ITEMS[item_idx].cost = m_itemmake_item_cost;

    switch(weapon_type_num)
    {

        case it_Sword:
        case it_Mace:
        case it_Axe:
        {
            _ITEMS[item_idx].Slot_Type = 1;  /* Sword_Slot */
        } break;

        case it_Bow:
        {
            _ITEMS[item_idx].Slot_Type = 2;  /* Bow_Slot */
        } break;

        case it_Staff:
        case it_Wand:
        {
            _ITEMS[item_idx].Slot_Type = 4;  /* Staff_Slot */
        } break;

        case it_Misc:
        {
            _ITEMS[item_idx].Slot_Type = 6;  /* Misc_Slot */
        } break;

        case it_Shield:
        case it_Chainmail:
        case it_Platemail:
        {
            _ITEMS[item_idx].Slot_Type = 5;  /* Armor_Slot */
        } break;

        default:
        {
            STU_DEBUG_BREAK();
        } break;

    }

    for(itr = 0; itr < NUM_ITEM_POWERS; itr++)
    {
        
        if(m_itemmake_item_powers_array[itr] > -1)
        {
            if(m_itemmake_item_powers_array[itr] < 6) { _ITEMS[item_idx].attack = (m_itemmake_item_powers_array[itr] + 1); }
            else if(m_itemmake_item_powers_array[itr] < 12) { _ITEMS[item_idx].defense = (m_itemmake_item_powers_array[itr] - 5); }
            else if(m_itemmake_item_powers_array[itr] < 15) { _ITEMS[item_idx].tohit = (m_itemmake_item_powers_array[itr] - 11); }
            else if(m_itemmake_item_powers_array[itr] < 19) { _ITEMS[item_idx].moves2 = ((m_itemmake_item_powers_array[itr] - 14) * 2); }
            else if(m_itemmake_item_powers_array[itr] < 25) { _ITEMS[item_idx].resistance = (m_itemmake_item_powers_array[itr] - 18); }
            else if(m_itemmake_item_powers_array[itr] < 29) { _ITEMS[item_idx].spell_skill = ((m_itemmake_item_powers_array[itr] - 24) * 5); }
            else if(m_itemmake_item_powers_array[itr] < 33) { _ITEMS[item_idx].spell_save = (m_itemmake_item_powers_array[itr] - 28); }
            else { _ITEMS[item_idx].powers |= _ITEM_POWERS[m_itemmake_item_powers_array[itr]].powers; }
        }
    }

    if(weapon_type_num == it_Chainmail) { _ITEMS[item_idx].defense += 1; }

    if(weapon_type_num == it_Platemail) { _ITEMS[item_idx].defense += 2; }

}


// WZD o115p10
// ITEM_Get_IC_Powers()
/*
; sets up the global arrays for displaying the item
; powers that the player can enchant into an item of
; the type specified by ITEM_Current_TypeBit
*/
/*

called when a weapon button field is matched

*/
static int16_t Build_Item_Powers_List(int16_t player_idx, int16_t max_power_cost)
{
    int16_t last_powers_count = 0;
    int16_t prev_weapon_type = 0;
    int16_t power_count = 0;
    int16_t column_idx = 0;
    int16_t itr = 0;

    power_count = ST_FALSE;

    last_powers_count = 0;

    column_idx = 0;

// clear the counts per column
    for(itr = 0; itr < 3; itr++)
    {

        m_itemmake_power_list_counts[itr] = 0;

    }

    for(itr = 0; itr < NUM_ITEM_POWER_BASIC; itr++)
    {

        if((_ITEM_POWERS[itr].item_types & m_itemmake_weapon_type_bits) > 0)
        {

            if(_ITEM_POWERS[itr].cost <= max_power_cost)
            {

                if(power_count != 0)
                {

                    if(_ITEM_POWERS[itr].type != prev_weapon_type)
                    {

                        m_itemmake_weapon_type_powers_list[power_count] = ST_UNDEFINED;

                        last_powers_count = power_count;

                        m_itemmake_power_list_counts[column_idx] += 1;

                        power_count++;

                    }

                }

                prev_weapon_type = _ITEM_POWERS[itr].type;

                m_itemmake_power_list_counts[column_idx] += 1;

                if(m_itemmake_power_list_counts[column_idx] > 17)
                {

                    if(m_itemmake_weapon_type_powers_list[(power_count - 1)] == ST_UNDEFINED)
                    {
                        
                        power_count--;

                        m_itemmake_power_list_counts[column_idx] -= 1;

                    }

                }

                if(m_itemmake_power_list_counts[column_idx] > 16)
                {

                    // put it in the second column
                    m_itemmake_power_list_counts[(1 + column_idx)] = (m_itemmake_power_list_counts[column_idx] - last_powers_count);

                    // mark the end of the first column
                    m_itemmake_power_list_counts[column_idx] = last_powers_count;

                    column_idx++;

                }

                m_itemmake_weapon_type_powers_list[power_count] = itr;

                power_count++;

            }

        }

    }

    column_idx = 2;

    for(itr = 33; itr < 66; itr++)
    {

        if((_ITEM_POWERS[itr].item_types & m_itemmake_weapon_type_bits) > 0)
        {

            if(
                (_players[player_idx].spellranks[_ITEM_POWERS[itr].magic_realm] >= (int8_t)_ITEM_POWERS[itr].Books_or_Bonus)
                &&
                _ITEM_POWERS[itr].cost <= max_power_cost
            )

            {

                m_itemmake_weapon_type_powers_list[power_count] = itr;

                m_itemmake_power_list_counts[column_idx] += 1;

                power_count++;

            }

        }

    }

    return power_count;

}


// WZD o115p11
static void Draw_Item_Make_Spellbook_Popup(void)
{
    uint8_t colors2[5] = { 0, 0, 0, 0, 0 };
    uint8_t colors1[5] = { 0, 0, 0, 0, 0 };
    int16_t var_6 = 0;
    int16_t var_4 = 0;
    int16_t y_start = 0;
    int16_t x_start = 0;
    int16_t itr = 0;

    x_start = 28;
    y_start = 12;

    Draw_Item_Make_Screen();

    Reset_Animation_Frame(m_itemmake_cost_window_ok_seg);

    Draw(281, 180, m_itemmake_cost_window_ok_seg);

    Draw(x_start, y_start, _spellbook_small_seg);

    colors1[0] =  19;
    colors1[1] = 177;
    colors1[2] = 178;
    colors1[3] = 179;
    colors1[4] = 179;

    Set_Outline_Color(0);

    Set_Alias_Color(19);

    Set_Remap_Font_Style(4, &colors1[0]);

    Set_Font_Style_Outline(4, 15, ST_NULL, ST_NULL);

    Farload_Data_Static(message_lbx_file__ovr115, 0, &GUI_NearMsgString[0], 2, 1, 150);  // "Choose a spell to embed in this item"

    Print_Centered(160, 2, GUI_NearMsgString);

    for(itr = 1; itr < 5; itr++)
    {

        colors1[itr] = 39;

    }

    for(itr = 1; itr < 5; itr++)
    {

        colors2[itr] = 166;

    }

    if(word_4336C > 0)
    {

        Draw((x_start + 13), (y_start + 4), _spellbook_small_left_corner_seg);

    }

    if((word_4336C + 28) < m_spell_list_count)
    {

        Draw((x_start + 258), (y_start + 4), _spellbook_small_right_corner_seg);

    }

    for(itr = 0; itr < 28; itr++)
    {

        if(m_itemmake_spellbook_idx == itr)
        {

            Set_Outline_Color(186);

            Set_Remap_Font_Style(3, &colors2[0]);

        }
        else
        {

            Set_Outline_Color(192);

            Set_Remap_Font_Style(3, &colors1[0]);

        }

        Set_Font_Style_Shadow_Down(3, 15, ST_NULL, ST_NULL);

        Print_Far((x_start + 30 + ((itr / 14) * 130)), (y_start + 7 + ((itr % 14) * 10)), spell_data_table[Some_IC_Alloc_5[(word_4336C + itr)]].name);

    }

    if(m_itemmake_spellbook_idx >= 0)
    {

        if(m_itemmake_spellbook_idx > 13)
        {

            var_6 = (m_itemmake_spellbook_idx - 13);

            var_4 = 1;

        }
        else
        {

            var_6 = m_itemmake_spellbook_idx;

            var_4 = 0;

        }

        SETMAX(var_6, 11);

        if(m_itemmake_spellbook_idx == 0)
        {

            var_6 = 1;

        }

        Draw((x_start + 155) - (var_4 * 140), (y_start + (var_6 * 10) - 4), IMG_IC_SpellCharges);

        Set_Outline_Color(192);

        Set_Remap_Font_Style(3, &colors1[0]);

        Set_Font_Style_Shadow_Down(3, 15, ST_NULL, ST_NULL);

        Print_Centered(((x_start + 204) - (var_4 * 140)), (y_start + (var_6 * 10) + 1), cnst_Charges);  // "Charges"

    }

}


// WZD o115p12
static int16_t Item_Make_Spellbook_Popup(void)
{
    char string[LEN_STRING] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t spell_fields[28] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t backward_field = 0;
    int16_t forward_field = 0;
    int16_t y_start = 0;
    int16_t x_start = 0;
    int16_t itr2 = 0;
    int16_t bookmark_field = 0;
    int16_t input_field_idx = 0;
    int16_t return_value = 0;
    int16_t itr = 0;
    int16_t leave_screen = 0;

    stu_strcpy(string, GUI_NearMsgString);


    x_start = 28;
    y_start = 12;

    Draw_Palette(_spellbook_small_seg);

    Update_Glass_Remap_Darken_Block();

    m_itemmake_spellbook_idx = ST_UNDEFINED;

    Clear_Fields();

    word_4336C = 0;

    Assign_Auto_Function(Draw_Item_Make_Spellbook_Popup, 2);

    /* OGBUG  the bookmark's hotkey string is passed as -1 (ST_UNDEFINED), not a string, so Add_Hidden_Field() takes the byte at DS:FFFF as its hotkey */
    /* CLAUDE */ /* HACK */ bookmark_field = Add_Hidden_Field(187, 168, 205, 199, empty_string__ovr115, ST_UNDEFINED);  /* asm: (char *)ST_UNDEFINED as the hotkey string; -1 is not an address here */

    forward_field = Add_Hidden_Field((x_start + 259), (y_start + 2), (x_start + 272), (y_start + 15), cnst_HOTKEY_F_3, ST_UNDEFINED);

    backward_field = Add_Hidden_Field((x_start +  13), (y_start + 2), (x_start +  26), (y_start + 14), cnst_HOTKEY_B_4, ST_UNDEFINED);

    /* OGBUG  Set_Font_Style_Shadow_Down() is called with two arguments, so its color2 and color3 are whatever words are on the stack, not 0 */
    Set_Font_Style_Shadow_Down(3, 15, ST_NULL, ST_NULL);


    for(itr = 0; itr < 28; itr++)
    {

        spell_fields[itr] = Add_Hidden_Field((x_start + 28 + ((itr / 14) * 130)), (y_start + 7 + ((itr % 14) * 10)), (x_start + 133 + ((itr / 14) * 130)), (y_start + 16 + ((itr % 14) * 10)), empty_string__ovr115, ST_UNDEFINED);

    }

    leave_screen = ST_FALSE;

    while(leave_screen == ST_FALSE)
    {

        input_field_idx = Get_Input();

        if(input_field_idx == bookmark_field)
        {
            
            return_value = ST_FALSE;

            leave_screen = ST_TRUE;

        }

        if(input_field_idx == forward_field)
        {

            if((word_4336C + 28) < m_spell_list_count)
            {

                word_4336C += 28;
                
            }

        }

        if(input_field_idx == backward_field)
        {
            
            if(word_4336C > 0)
            {
                
                word_4336C -= 28;

            }

        }

        for(itr = 0; itr < 28; itr++)
        {

            if(spell_fields[itr] == input_field_idx)
            {

                if(Some_IC_Alloc_5[(word_4336C + itr)] > 0)
                {

                    return_value = Some_IC_Alloc_5[(word_4336C + itr)];
                    
                    m_itemmake_spellbook_idx = itr;

                    // 1AEE  6894  MAX_ITEM_COUNT * 50 = 6850  6894 - 6850 = 44  2C  /* 2C */  int16_t  embed_spell_cnt;
                    _ITEMS[MAX_ITEM_COUNT].embed_spell_cnt = 0;

                    Clear_Fields();

                    if(itr > 13)
                    {

                        leave_screen = ST_TRUE;

                        itr -= 14;
                        
                        if(itr > 10)
                        {

                            itr = 10;

                        }

                    }
                    else
                    {

                        leave_screen = ST_FALSE;

                        if(itr > 11)
                        {

                            itr = 11;

                        }

                    }

                    for(itr2 = 0; itr2 < 4; itr2++)
                    {

                        spell_fields[itr2] = Add_Button_Field(((itr2 * 23) + (158 + x_start) - (leave_screen * 140)), (11 + (itr * 10) + y_start + (leave_screen * 10)), empty_string__ovr115, m_itemmake_charges_segs[itr2], empty_string__ovr115, ST_UNDEFINED);

                    }

                    /* OGBUG: dead store -- the loop is left by the break below, so itr is not read again */
                    itr = m_spell_list_count;

                    while(_ITEMS[MAX_ITEM_COUNT].embed_spell_cnt == 0)
                    {

                        input_field_idx = Get_Input();

                        for(itr2 = 0; itr2 < 4; itr2++)
                        {

                            if(spell_fields[itr2] == input_field_idx)
                            {

                                _ITEMS[MAX_ITEM_COUNT].embed_spell_cnt = (itr2 + 1);
                            
                            }

                        }

                        if(_ITEMS[MAX_ITEM_COUNT].embed_spell_cnt == 0)
                        {

                            Set_Page_Off();

                            Draw_Item_Make_Spellbook_Popup();

                            Toggle_Pages_Effect();

                        }

                    }

                    leave_screen = ST_TRUE;

                    break;

                }

            }

        }

        if(leave_screen == ST_FALSE)
        {

            Set_Page_Off();

            Draw_Item_Make_Spellbook_Popup();
            
            Toggle_Pages_Effect();

        }

    }

    stu_strcpy(GUI_NearMsgString, string);

    return return_value;

}


// WZD o115p13
static int16_t Add_Item(int16_t itemdata_idx)
{
    struct s_ITEM_DATA itemdata =
    {
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, /* name[LEN_ITEM_NAME] */
        0,                 /* icon_idx */
        0,                 /* field_1F */
        0,                 /* field_20 */
        0,                 /* field_21 */
        0,                 /* cost */
        0,                 /* field_24 */
        0,                 /* field_25 */
        0,                 /* field_26 */
        0,                 /* moves */
        0,                 /* field_28 */
        0,                 /* field_29 */
        0,                 /* field_2A */
        0,                 /* field_2B */
        0,                 /* field_2C */
        0,                 /* field_2D */
        0,                 /* field_2E */
        0,                 /* field_2F */
        0,                 /* field_30 */
        0,                 /* field_31 */
        { 0, 0, 0, 0, 0 }, /* spellranks[5] */
        0                  /* flag */
    };
    int16_t item_idx = 0;
    if(itemdata_idx != ST_UNDEFINED)
    {
        /* OGBUG  the prefab's 'in game' mark is set here and never cleared: no WIZARDS.EXE code writes _prefab_item_table except this store and Load_Game (Remove_Item only zeroes the record's cost, Destroy_Item sets it to -1), so a prefab item that is destroyed, sold or lost can never be generated again by Make_Item */
        _prefab_item_table[itemdata_idx] = 1;

        Farload_Data_Static(itemdata_lbx_file__ovr115, 0, &itemdata, itemdata_idx, 1, 56);
        itemdata.moves *= 2;  /* convert moves to moves2 */
        Copy_Memory((uint8_t *)&_ITEMS[RANDOM_ITEM_IDX], (uint8_t *)&itemdata, sizeof(_ITEMS[0]));
    }
    item_idx = Activate_Item(RANDOM_ITEM_IDX);
    return item_idx;
}


// WZD o115p14
/*
; copies the item into the first empty slot of the
; active part of the item table (0-131)
; returns the new index if successful, or -1 if not

XREF:


e.g.,
Add_Item()
    Activate_Item(136)
G_OVL_Cast()
    j_ITEM_MoveToActive(136)
    j_ITEM_MoveToActive(137)
*/
int16_t Activate_Item(int16_t old_item_idx)
{
    int16_t new_item_idx = 0;
    int16_t itr = 0;
    new_item_idx = ST_UNDEFINED;;
    for(itr = 0; itr < LAST_ACTIVE_ITEM_IDX; itr++)
    {
        if(_ITEMS[itr].cost <= 0)
        {
            Copy_Memory((uint8_t *)&_ITEMS[itr], (uint8_t *)&_ITEMS[old_item_idx], sizeof(_ITEMS[0]));
            new_item_idx = itr;
            break;
        }
    }
    return new_item_idx;
}


// WZD o115p15
/*
; generates a random item into index $88 (136)
; WARNING: can only use stat-boosting powers
; WARNING: value is checked only after adding a power

pass Value = 0 to randomly generate a value between 700 and 1700

*/
static void Create_Random_Item(int16_t Power, int16_t Value)
{
    struct s_ITEM_TYPE_ICONS_ENTRY Item_Type_Icon_Ranges[10];
    int16_t tries;
    int16_t max_item_power_cnt;
    int16_t not_done;
    int16_t item_power_idx;
    int16_t max_item_cost;
    int16_t weapon_type;
    int16_t itr;
    int16_t power_ctr;

    /* HACK */  weapon_type = Stack_Garbage();  /* CLAUDE */  // OG reads [bp+weapon_type] before it is set; see the OGBUG below

    memcpy(&Item_Type_Icon_Ranges, &CRP_ITEM_IconRanges_2, 40);

    power_ctr = 0;

    m_itemmake_item_cost = 0;

    for(itr = 0; itr < 4; itr++)
    {
        m_itemmake_item_powers_array[itr] = -2;
    }

    if(Value == 0)
    {
        Value = (700 + (Random(10) * 100));  // {700,...,1700}
    }

    if(Power == 1)
    {
        max_item_cost = 200;
        max_item_power_cnt = 2;
    }
    else
    {
        max_item_cost = 20000;
        /* OGBUG  weapon_type is tested here before it is rolled below (asm: loc_971F2 compares [bp+weapon_type]; it is first written after the Random(10) at loc_97215), so whether a Power != 1 item gets 4 or 3 powers depends on whatever an earlier call left in that stack slot, not on the item's type */
        if((weapon_type < it_Axe) || (weapon_type == it_Staff) || (weapon_type == it_Wand))
        {
            max_item_power_cnt = 4;  // ¿ ~== melee weapon ?  ...Sword, Mace, Axe, Staff, Wand
        }
        else
        {
            max_item_power_cnt = 3;  // ...Bow, Chain, Plate, Shield, Pendant, Brooch, Ring, Cloak, Gauntlet, Helmet, Orb
        }
    }

    weapon_type = (Random(10) - 1);  // {0, ..., 9}

    m_itemmake_weapon_type_bits = (1 << weapon_type);

    m_itemmake_item_icon_idx = ((Item_Type_Icon_Ranges[weapon_type].start + Random(Item_Type_Icon_Ranges[weapon_type].count)) - 1);

    _ITEMS[RANDOM_ITEM_IDX].embed_spell_idx = 0;

    _ITEMS[RANDOM_ITEM_IDX].embed_spell_cnt = 0;

    _ITEMS[RANDOM_ITEM_IDX].type = (int8_t)weapon_type;

    _ITEMS[RANDOM_ITEM_IDX].icon_idx = m_itemmake_item_icon_idx;

    // allocate for and load all of the item power data records
    _ITEM_POWERS = (struct s_ITEM_POWER * )Allocate_First_Block_Near(2010);  // 2010 B;  67 * 30 = 2010
    Farload_Data_Static(itempow_lbx_file__ovr115, 0, _ITEM_POWERS, 0, 67, 30);

    not_done = ST_TRUE;
    tries = 0;
    while(not_done != ST_FALSE)
    {
        tries++;
        item_power_idx = (Random(NUM_ITEM_POWER_BASIC) - 1);  // {0,...,32} *Basic* Item Powers
        if((_ITEM_POWERS[item_power_idx].item_types & m_itemmake_weapon_type_bits) > 0)
        {
            if(_ITEM_POWERS[item_power_idx].cost <= max_item_cost)
            {

                for(itr = 0; itr < power_ctr; itr++)
                {
                    if(_ITEM_POWERS[item_power_idx].type == _ITEM_POWERS[m_itemmake_item_powers_array[itr]].type)
                    {
                        item_power_idx = -1;
                        break;
                    }
                }

                if(item_power_idx >= 0)
                {
                    m_itemmake_item_powers_array[power_ctr] = item_power_idx;
                    m_itemmake_item_cost = Get_Item_Cost(RANDOM_ITEM_IDX);
                    stu_strcpy(GUI_NearMsgString, Get_Item_Name(RANDOM_ITEM_IDX));
                    Create_Item_Record(RANDOM_ITEM_IDX);
                    power_ctr++;
                }
            }
        }

        if(power_ctr > 0)
        {
            if(power_ctr == max_item_power_cnt) { not_done = ST_FALSE; }
            
            if(m_itemmake_item_cost > Value) { not_done = ST_FALSE; }
            if(tries > 50) { not_done = ST_FALSE; }
        }

    }

}


// WZD o115p16
/*

int16_t power           {0,1,2}  0: any prefab, 1: only one whose flag is 0, 2: only one whose flag is set
int16_t spellranks[]    the spellbooks of each of the 5 magic realms
int16_t value           {0,1000,1200,30000}  0: no cost target (Create_Random_Item() then picks one)

; generates a random item of the specified power level and value (roughly), either by choosing a prefab one or rolling randomly if that fails returns the index of the created item
a random item does not always get the intended number of powers: Create_Random_Item() tests weapon_type before it rolls it (the OGBUG there), so the 3-or-4 power cap follows a stale stack value
; WARNING: prefab items must match the books of the player
; WARNING: random items can only have stat-boosts

XREF:
    Determine_Event()
        Make_Item(2, _players[player_idx].spellranks, 0)
    Check_For_Offers()
        Make_Item(0, &bookshelf[0], 0)
    Generate_Lair_Treasure()
        Make_Item(_LAIRS[lair_idx].Item_Values[itr], _players[player_idx].spellranks, 0)
        Make_Item(0, &_players[player_idx].spellranks[0], 1200)
    Start_Overland_Spell()
        Make_Item(1, &_players[player_idx].spellranks[0], 1000)
        Make_Item(2, &_players[player_idx].spellranks[0], 30000)

*/
int16_t Make_Item(int16_t power, int16_t spellranks[], int16_t value)
{
    struct s_ITEM_DATA itemdata = { 0 };
    int8_t magic[5] = { 0, 0, 0, 0, 0 };
    int16_t artifact = 0;
    int16_t tries = 0;
    int16_t itr = 0;
    int16_t item_idx = 0;

    item_idx = ST_UNDEFINED;

    tries = 0;

    while((item_idx == ST_UNDEFINED) && (tries < 50))
    {
        tries++;

        item_idx = (Random(NUM_PREFAB_ITEMS) - 1);  // {0, ..., 249}

        Farload_Data_Static(itemdata_lbx_file__ovr115, 0, &itemdata, item_idx, 1, 56);

        if(_prefab_item_table[item_idx] == 1) { item_idx = ST_UNDEFINED; }

        for(itr = 0; itr < NUM_MAGIC_TYPES; itr++)
        {
            if(itemdata.spellranks[itr] > spellranks[itr]) { item_idx = ST_UNDEFINED; }
        }

        if(power == 1)
        {
            if(itemdata.flag > 0)  /* ~== flag == 1*/
            {
                item_idx = ST_UNDEFINED;
            }
        }

        if(power == 2)
        {
            if(itemdata.flag == 0) { item_idx = ST_UNDEFINED; }
        }

        /* CLAUDE */  /* a prefab is kept only if its cost is between half the target value and the value; with value 0 (no target) any prefab is kept */
        if((itemdata.cost > value) || ((value / 2) > itemdata.cost))
        {
            if(value != 0)
            {
                item_idx = ST_UNDEFINED;
            }
        }
    }

    if(item_idx == ST_UNDEFINED) { Create_Random_Item(power, value); }

    item_idx = Add_Item(item_idx);

    return item_idx;
}
