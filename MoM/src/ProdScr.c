/*
    Production Screen

    WIZARDS.EXE
        ovr056

*/

#include "../../STU/src/STU_DBG.h"

#include "../../ext/stu_compat.h"

#include "../../MoX/src/Allocate.h"
#include "../../MoX/src/FLIC_Draw.h"
#include "../../MoX/src/Fields.h"
#include "../../MoX/src/Fonts.h"
#include "../../MoX/src/GENDRAW.h"
#include "../../MoX/src/Graphics.h"
#include "../../MoX/src/LBX_Load.h"
#include "../../MoX/src/MOX_DAT.h"  /* _screen_seg */
#include "../../MoX/src/MOX_DEF.h"
#include "../../MoX/src/Timer.h"
#include "../../MoX/src/Video.h"

#include "CITYCALC.h"
#include "LOADER.h"
#include "MainScr.h"
#include "MOM_SCR.h"
#include "RACETYPE.h"
#include "Terrain.h"
#include "TerrType.h"
#include "UNITTYPE.h"
#include "UnitStat.h"
#include "UnitView.h"
#include "WZD_o059.h"

#include "ProdScr.h"



// WZD dseg:2D72                                                 ¿ BEGIN: ovr056 - Strings ?

// WZD dseg:2D72
char buildesc_lbx_file[] = "BUILDESC";

// WZD dseg:2D7B 1B 00                                           cnst_HOTKEY_Esc3 db 1Bh,0               ;
// WZD dseg:2D7D 54 68 65 72 65 20 61 72 65 20 61 6C 72 65 61 64+aThereAreAlreadyTooM db 'There are already too many units currently in the city.',0
// WZD dseg:2DB5 54 68 65 72 65 20 69 73 20 6E 6F 74 20 65 6E 6F+aThereIsNotEnoughPop db 'There is not enough population to support new construction.',0
// WZD dseg:2DF1 43 61 6E 63 65 6C 00                            cnst_Cancel db 'Cancel',0               ;
// WZD dseg:2DF8 4F 6B 00                                        cnst_Ok_BtnMsg db 'Ok',0                ;
// WZD dseg:2DFB 4F 00                                           cnst_HOTKEY_O_2 db 'O',0                ;
// WZD dseg:2DFD 53 70 65 61 72 6D 65 6E 00                      cnst_Spearmen_2 db 'Spearmen',0         ;
// WZD dseg:2E06 53 77 6F 72 64 73 6D 65 6E 00                   cnst_Swordsmen_2 db 'Swordsmen',0       ;

// WZD dseg:2E06                                                 ¿ END: ovr056 - Strings ?



// WZD dseg:BFF2                                                 ¿ BEGIN:  ovr056  Production Screen ?

char * building_description;
SAMB_ptr IDK_ProdScr_w42A94;
struct s_UV_List * prod_specials_list;
int16_t * product_indexes;
int16_t garrison_full;
int16_t G_CTY_ProdUnitCount;
int16_t G_CTY_ProducableCount2;
int16_t build_table_field_count;
SAMB_ptr PS_product_pict_seg;
int16_t UU_ProdScr_flag;
int16_t production_screen_ok_button;
int16_t production_screen_cancel_button;
// WZD dseg:C00E 00 00                                           _ulw_window_field dw 0                         ; DATA XREF: IDK_ULW_Add_Fields+20vw ...
// WZD dseg:C010 00 00                                           _ulw_full_screen_ESC_field dw 0               ; DATA XREF: Unit_List_Window_Pup+272vr ...
int16_t * product_fields;
int16_t bldg_list_y1;
int16_t bldg_list_x1;
int16_t list_item_height;
int16_t unit_list_y1;
int16_t unit_list_x1;
int16_t IDK_ProdScr_w42ABE;
int16_t IDK_ProdScr_w42AC0;
int16_t UU_height_28;
int16_t UU_width_90;
int16_t list_field_height;
int16_t list_field_width;
// current_item
int16_t current_item;
int16_t popup_base_y;
int16_t popup_base_x;

// WZD dseg:BFFC 00 00                                           G_CTY_ProdUnitCount dw 0                ; DATA XREF: Production_Screen+77vo ...
// WZD dseg:BFFE 00 00                                           G_CTY_ProducableCount2 dw 0             ; DATA XREF: Production_Screen+7Bvo ...
// WZD dseg:C000 00 00                                           build_table_field_count dw 0            ; DATA XREF: Production_Screen+7Fvo ...
// WZD dseg:C002 00 00                                           PS_product_pict_seg dw 0                ; DATA XREF: Production_Screen_Allocate_First_Block+15vw ...
// WZD dseg:C004 00 00                                           UU_ProdScr_flag dw 0                    ; DATA XREF: Production_Screen+1ACvw ...
// WZD dseg:C006 00 00                                           production_screen_ok_button dw 0        ; DATA XREF: Production_Screen+3BBvr ...
// WZD dseg:C008 00 00                                           production_screen_cancel_button dw 0    ; DATA XREF: Production_Screen+261vr ...
// WZD dseg:C00A 00                                              db    0
// WZD dseg:C00B 00                                              db    0
// WZD dseg:C00C 00                                              db    0
// WZD dseg:C00D 00                                              db    0
// WZD dseg:C00E 00 00                                           _ulw_window_field dw 0                         ; DATA XREF: IDK_ULW_Add_Fields+20vw ...
// WZD dseg:C010 00 00                                           _ulw_full_screen_ESC_field dw 0               ; DATA XREF: Unit_List_Window_Pup+272vr ...
// WZD dseg:C012 00 00                                           product_fields dw 0
// WZD dseg:C014 00 00                                           bldg_list_y1 dw 0            ; DATA XREF: Production_Screen+66vw ...
// WZD dseg:C016 00 00                                           bldg_list_x1 dw 0            ; DATA XREF: Production_Screen+5Dvw ...
// WZD dseg:C018 00 00                                           list_item_height dw 0            ; DATA XREF: Production_Screen+2Avw ...
// WZD dseg:C01A 00 00                                           unit_list_y1 dw 0           ; DATA XREF: Production_Screen+57vw ...
// WZD dseg:C01C 00 00                                           unit_list_x1 dw 0           ; DATA XREF: Production_Screen+4Evw ...
// WZD dseg:C01E 00 00                                           IDK_ProdScr_w42ABE dw 0                 ; DATA XREF: Production_Screen+42vw ...
// WZD dseg:C020 00 00                                           IDK_ProdScr_w42AC0 dw 0                 ; DATA XREF: Production_Screen+3Cvw ...
// WZD dseg:C022 00 00                                           UU_height_28 dw 0                ; DATA XREF: Production_Screen:loc_4E5F6vw ...
// WZD dseg:C024 00 00                                           UU_width_90 dw 0                ; DATA XREF: Production_Screen+30vw ...
// WZD dseg:C026 00 00                                           list_field_height dw 0              ; DATA XREF: Production_Screen+24vw ...
// WZD dseg:C028 00 00                                           list_field_width dw 0              ; DATA XREF: Production_Screen+1Evw ...
// WZD dseg:C02A 00                                              db    0
// WZD dseg:C02B 00                                              db    0
// WZD dseg:C02C 00 00                                           current_item dw 0              ; DATA XREF: Production_Screen+DFvw ...
// WZD dseg:C02E 00                                              db    0
// WZD dseg:C02F 00                                              db    0
// WZD dseg:C030 00                                              db    0
// WZD dseg:C031 00                                              db    0
// WZD dseg:C032 00                                              db    0
// WZD dseg:C033 00                                              db    0
// WZD dseg:C034 00                                              db    0
// WZD dseg:C035 00                                              db    0
// WZD dseg:C036 00                                              db    0
// WZD dseg:C037 00                                              db    0
// WZD dseg:C038 00                                              db    0
// WZD dseg:C039 00                                              db    0
// WZD dseg:C03A 00 00                                           popup_base_y dw 0           ; DATA XREF: Production_Screen+18vw ...
// WZD dseg:C03C 00 00                                           popup_base_x dw 0           ; DATA XREF: Production_Screen+12vw ...

// WZD dseg:C03C                                                 ¿ END:  ovr056  Production Screen ?



/*
    WIZARDS.EXE  ovr056
*/

// WZD o56p01
void Production_Screen(void)
{
    int16_t unit_array [MAX_STACK] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t unit_array_count = 0;
    int16_t hotkey_idx_ESC = 0;
    int16_t niu_first_draw = 0;
    int16_t DispCnt = 0;
    int16_t current_index = 0;
    int16_t active_product_idx = 0;
    int16_t screen_changed = 0;
    int16_t input_field_idx = 0;
    int16_t scanned_field = 0;
    int16_t itr = 0;
    int16_t leave_screen = 0;

    Cache_Graphics_Things();

    Deactivate_Help_List();

    popup_base_x = 0;
    popup_base_y = 0;

    list_field_width = 74;
    list_field_height = 11;
    list_item_height = 14;

    UU_width_90 = 90;
    UU_height_28 = 28;

    IDK_ProdScr_w42AC0 = 102;
    IDK_ProdScr_w42ABE = 55;

    unit_list_x1 = popup_base_x + 240;
    unit_list_y1 = popup_base_y + 4;
    bldg_list_x1 = popup_base_x;
    bldg_list_y1 = popup_base_y + 4;

    Set_Production_Screen_Help();

    Production_Screen_Load();

    Calculate_Product_Array(_city_idx, &build_table_field_count, &G_CTY_ProducableCount2, &G_CTY_ProdUnitCount, &product_indexes[0]);

    Army_At_City(_city_idx, &unit_array_count, unit_array);

    garrison_full = ST_FALSE;

    if(unit_array_count == MAX_STACK)
    {
        garrison_full = ST_TRUE;
    }

    active_product_idx = _CITIES[_city_idx].construction;

    for(itr = 0; itr < build_table_field_count; itr++)
    {
        if(product_indexes[itr] == active_product_idx)
        {
            current_item = itr;
            break;
        }
    }

    current_index = product_indexes[current_item];  // MoO2  _active_prod

    uv_specials_list_count = 0;

    /* CLAUDE */  /* REBUG */  // branch order 1:1 with ovr056/Production_Screen.asm 105-146 ('cmp [bx], 100 / jl' to the building case)
    // if(product_indexes[current_item] < 100)
    // {
    //     LBX_Load_Data_Static(buildesc_lbx_file, 0, (SAMB_ptr)building_description, product_indexes[current_item], 1, 200);
    // }
    // else
    // {
    //     active_product_idx = (product_indexes[current_item] - 100);
    //     Prod_Load_Battle_Unit(active_product_idx, global_battle_unit);
    //     Prod_Build_Specials_List(active_product_idx, prod_specials_list, &uv_specials_list_count);
    // }
    if(product_indexes[current_item] >= 100)
    {
        active_product_idx = (product_indexes[current_item] - 100);
        Prod_Load_Battle_Unit(active_product_idx, global_battle_unit);
        Prod_Build_Specials_List(active_product_idx, prod_specials_list, &uv_specials_list_count);
    }
    else
    {
        LBX_Load_Data_Static(buildesc_lbx_file, 0, (SAMB_ptr)building_description, product_indexes[current_item], 1, 200);
    }


    uv_specials_list_index = 0;
    uv_multipage = ST_FALSE;
    /* OGBUG  Production_Screen does not reset uv_hero (asm: no write to uv_hero between entry and the first Production_Screen_Add_Fields; only
              Unit_Statistics_Popup, Thing_View_Draw, UV_Setup_HireScr and UV_Setup_ProdScr write it).  After a hero's unit window it is still
              ST_TRUE, so the first Production_Screen_Add_Fields -> UV_Add_Specials_Fields shows 4 specials for a unit with fewer and reads past the end
              of prod_specials_list, until the first Production_Screen_Draw -> Thing_View_Draw clears it.  The list sits 20 bytes before the unit
              window's uv_specials_list_array in near_buffer (Near_Allocate_First(80) here, (100) in Unit_View_Allocate), so those entries are leftover,
              misaligned bytes of the hero's list.  OG 1.31 (STU-DOSBox, SAVECMBT.GAM, hero window -> New Haven -> Change): uv_hero=1 for 4 frames with
              2 specials and picts[2..3] = segment 0000 -- harmless in real mode.  ReMoM's 64-bit pointers fault in FLIC_Get_Width.  Clear it here, as
              UV_Setup_ProdScr does when another product is picked; nothing visible changes, since OG never draws those entries.  Test: DeMoM_ProdScr_After_Hero. */
    /* CLAUDE */ uv_hero = ST_FALSE;

    if(uv_specials_list_count > 9)
    {
        uv_multipage = ST_TRUE;
    }

    Deactivate_Auto_Function();

    Assign_Auto_Function(Production_Screen_Draw, 1);

    Production_Screen_Allocate_First_Block();

    UU_ProdScr_flag = ST_FALSE;

    screen_changed = ST_FALSE;

    niu_first_draw = ST_TRUE;

    Clear_Fields();

    Set_Page_Off();

    Copy_On_To_Off_Page();

    Load_Palette_From_Animation(unitview_small_background_seg);

    Apply_Palette();

    Clear_Palette_Changes(0, 255);

    Set_Palette_Changes(0, 255);

    Update_Remap_Color_Range(0, 1);

    Gradient_Fill(0, 0, 319, 199, 3, ST_NULL, ST_NULL, ST_NULL, ST_NULL);  // ...remap_block, Slope, Scale, Seed

    Copy_Off_To_Back();

    Set_Input_Delay(1);

    leave_screen = ST_FALSE;

    while(leave_screen == ST_FALSE)
    {
        Mark_Time();

        Clear_Fields();

        Production_Screen_Add_Fields();

        hotkey_idx_ESC = Add_Hot_Key("\x1B");

        input_field_idx = Get_Input();
        
        scanned_field = Scan_Input();

        /*
            Cancel Button  || ESC Hot-Key
        */
        if(
            (input_field_idx == production_screen_cancel_button)
            ||
            (input_field_idx == hotkey_idx_ESC)
        )
        {
            Play_Left_Click();
            leave_screen = ST_TRUE;
            current_screen = scr_City_Screen;
        }


        /*
            BEGIN:  Left-Click Build Table Left/Right
        */
        /* CLAUDE */  /* REBUG */  // restructured 1:1 with ovr056/Production_Screen.asm 244-366: test itr < depr count first (population warning in the else), and Set_Production_Screen_Help() + leave the loop only on the matched field
//        for(itr = 0; itr < build_table_field_count; itr++)
//        {
//            if(product_fields[itr] == input_field_idx)
//            {
//                Play_Left_Click();
//                Deactivate_Help_List();
//                if(itr >= G_CTY_ProducableCount2)
//                {
//                    // WZD dseg:2DB5 54 68 65 72 65 20 69 73 20 6E 6F 74 20 65 6E 6F+aThereIsNotEnoughPop db 'There is not enough population to support new construction.',0
//                    stu_strcpy(GUI_String_1, "There is not enough population to support new construction.");
//                    Warn1(GUI_String_1);
//                    Assign_Auto_Function(Production_Screen_Draw, 1);
//                    screen_changed = ST_TRUE;
//                }
//                else if((garrison_full == ST_TRUE) && (itr < G_CTY_ProdUnitCount))
//                {
//                    // WZD dseg:2D7D 54 68 65 72 65 20 61 72 65 20 61 6C 72 65 61 64+aThereAreAlreadyTooM db 'There are already too many units currently in the city.',0
//                    stu_strcpy(GUI_String_1, "There are already too many units currently in the city.");
//                    Warn1(GUI_String_1);
//                    Assign_Auto_Function(Production_Screen_Draw, 1);
//                    screen_changed = ST_TRUE;
//                }
//                else if(current_item == itr)
//                {
//                    /* Left-Click on what is already being produced - Close Pop-Up ~ ESC, Cancel, OK  ¿ ~== Double-Click ? */
//                    _CITIES[_city_idx].construction = product_indexes[current_item];
//                    leave_screen = ST_TRUE;
//                    current_screen = scr_City_Screen;
//                    Do_City_Calculations(_city_idx);
//                }
//                else
//                {
//                    current_item = itr;
//                    current_index = product_indexes[current_item];
//                    screen_changed = ST_TRUE;
//                    Production_Screen_Allocate_First_Block();
//                    if(current_index < 100)
//                    {
//                        LBX_Load_Data_Static(buildesc_lbx_file, 0, (SAMB_ptr)building_description, product_indexes[current_item], 1, 200);
//                    }
//                }
//            }
//            Set_Production_Screen_Help();
//        }
        for(itr = 0; itr < build_table_field_count; itr++)
        {
            if(product_fields[itr] == input_field_idx)
            {
                Play_Left_Click();
                Deactivate_Help_List();
                if(itr < G_CTY_ProducableCount2)
                {
                    if((garrison_full == ST_TRUE) && (itr < G_CTY_ProdUnitCount))
                    {
                        // WZD dseg:2D7D 54 68 65 72 65 20 61 72 65 20 61 6C 72 65 61 64+aThereAreAlreadyTooM db 'There are already too many units currently in the city.',0
                        stu_strcpy(GUI_String_1, "There are already too many units currently in the city.");
                        Warn1(GUI_String_1);
                        Assign_Auto_Function(Production_Screen_Draw, 1);
                        screen_changed = ST_TRUE;
                    }
                    else if(current_item == itr)
                    {
                        _CITIES[_city_idx].construction = product_indexes[current_item];
                        leave_screen = ST_TRUE;
                        current_screen = scr_City_Screen;
                        Do_City_Calculations(_city_idx);
                    }
                    else
                    {
                        current_item = itr;
                        current_index = product_indexes[current_item];
                        screen_changed = ST_TRUE;
                        Production_Screen_Allocate_First_Block();
                        if(current_index < 100)
                        {
                            LBX_Load_Data_Static(buildesc_lbx_file, 0, (SAMB_ptr)building_description, product_indexes[current_item], 1, 200);
                        }
                    }
                }
                else
                {
                    /* OGBUG  unreachable: Calculate_Product_Array ends with *depr_count = *total_count = product_count, and this loop only runs while itr < build_table_field_count (the total count), so 'itr >= G_CTY_ProducableCount2' is never true and the population warning is never shown */
                    // WZD dseg:2DB5 54 68 65 72 65 20 69 73 20 6E 6F 74 20 65 6E 6F+aThereIsNotEnoughPop db 'There is not enough population to support new construction.',0
                    stu_strcpy(GUI_String_1, "There is not enough population to support new construction.");
                    Warn1(GUI_String_1);
                    Assign_Auto_Function(Production_Screen_Draw, 1);
                    screen_changed = ST_TRUE;
                }
                Set_Production_Screen_Help();
                break;
            }
        }
        /*
            END:  Left-Click Build Table Left/Right
        */


        /*
            OK Button
        */
        if(input_field_idx == production_screen_ok_button)
        {
            Play_Left_Click();
            _CITIES[_city_idx].construction = product_indexes[current_item];
            leave_screen = ST_TRUE;
            current_screen = scr_City_Screen;
            Do_City_Calculations(_city_idx);
        }

        /*
            'Thing View' Up/Dn Buttons
        */
        UV_Handle_Arrow_Buttons(input_field_idx, &DispCnt); 

        if((leave_screen == ST_FALSE) && (screen_changed == ST_FALSE))
        {
            Copy_Back_To_Off();
            Production_Screen_Draw();
            PageFlip_FX();
            niu_first_draw = ST_FALSE;
            Release_Time(2);
        }
        screen_changed = ST_FALSE;
    }

    Deactivate_Auto_Function();

    Deactivate_Help_List();

    Clear_Fields();
    
    Reset_Window();

    // OGBUG: these should be one or the other, and not allow for neither
    if(production_screen_return_screen == 1)
    {
        current_screen = scr_Cities_Screen;
    }
    if(production_screen_return_screen == 2)
    {
        current_screen = scr_City_Screen;
    }

    _page_flip_effect = pfe_Dissolve;

    Clear_Palette_Changes(0, 255);

    Set_Palette_Changes(0, 223);

    Update_Remap_Gray_Palette();

    Cache_Graphics_Overland();

}


// WZD o56p02
void Production_Screen_Load(void)
{
    GUI_String_1 = (char *)Near_Allocate_First(80);
    /*HACK */  // picts[] pointer is 64-bit, ReMoM needs 1760;  prod_specials_list = (struct s_UV_List *)Near_Allocate_Next(1520);
    prod_specials_list = (struct s_UV_List *)Near_Allocate_Next(sizeof(struct s_UV_List));
    IDK_ProdScr_w42A94 = Near_Allocate_Next(110);
    product_indexes = (int16_t *)Near_Allocate_Next(40);  // 20 2-Byte, Signed  bldg_idx/unit_type_idx
    product_fields = (int16_t *)Near_Allocate_Next(50);  // 20 2-Byte, Signed  field_idx
    building_description = (char *)Near_Allocate_Next(200);
}


// WZD o56p03
void Production_Screen_Allocate_First_Block(void)
{
    int16_t unit_type;

    PS_product_pict_seg = Allocate_First_Block(_screen_seg, 30);  // 30 PR  480 B  21x21 == 441

    if(product_indexes[current_item] >= 100)
    {
        unit_type = (product_indexes[current_item] - 100);
        Load_Unit_Figure(unit_type, ST_TRUE);
    }

}


// WZD o56p04
void Production_Screen_Add_Fields(void)
{
    int16_t unit_item_cnt;
    int16_t UU_var_0A;
    int16_t y2;
    int16_t x2;
    int16_t y1;
    int16_t x1;
    int16_t itr;  // _SI_
    int16_t bldg_item_cnt;  // _DI_

    UU_var_0A = 0;

    bldg_item_cnt = 0;
    unit_item_cnt = 0;

    for(itr = 0; itr < build_table_field_count; itr++)
    {
        if(product_indexes[itr] < 100)
        {
            x1 = bldg_list_x1;
            y1 = (bldg_list_y1 + (bldg_item_cnt * list_item_height));
            // _help_entries[bldg_item_cnt].help_idx = HLP_BUILDING_OPTIONS
            /* CLAUDE */ /* REBUG */ _help_entries[bldg_item_cnt].help_idx = HLP_BUILDING_OPTIONS;  /* asm: mov ax, _DI_bldg_item_cnt / mov dx, 10 / imul dx / mov bx, ax / mov [word ptr _help_entries.help_00.help_idx+bx], HLP_BUILDING_OPTIONS */
            bldg_item_cnt++;
        }
        else
        {
            x1 = unit_list_x1;
            y1 = (unit_list_y1 + (unit_item_cnt * list_item_height));
            // _help_entries[(13 + unit_item_cnt)].help_idx = HLP_UNIT_OPTIONS
            /* CLAUDE */ /* REBUG */ _help_entries[(13 + unit_item_cnt)].help_idx = HLP_UNIT_OPTIONS;  /* asm: mov ax, [bp+unit_item_cnt] / mov dx, 10 / imul dx / mov bx, ax / mov [_help_entries.help_13.help_idx+bx], HLP_UNIT_OPTIONS */
            unit_item_cnt++;
        }
        x2 = x1 + list_field_width - 1;
        y2 = y1 + list_field_height - 1;

        product_fields[itr] = Add_Hidden_Field(x1, y1, x2, y2, "", ST_UNDEFINED);
    }

    UV_Clear_Specials_Fields();

    if(product_indexes[current_item] >= 100)
    {
        UV_Add_Specials_Fields((popup_base_x + 85), (popup_base_y + 108), prod_specials_list, uv_specials_list_count, uv_specials_list_index);

        // TODO  _help_entries[38].help_idx = -1;
        // TODO  _help_entries[39].help_idx = -1;
        // TODO  _help_entries[40].help_idx = -1;
        // TODO  _help_entries[41].help_idx = -1;
        /* BEGIN:   REBUG */
        /* BEGIN:   CLAUDE */
        /* asm: mov [_help_entries.help_38.help_idx], -1 ... mov [_help_entries.help_41.help_idx], -1 */
        _help_entries[38].help_idx = ST_UNDEFINED;
        _help_entries[39].help_idx = ST_UNDEFINED;
        _help_entries[40].help_idx = ST_UNDEFINED;
        _help_entries[41].help_idx = ST_UNDEFINED;
        /* END:     CLAUDE */
        /* END:     REBUG */
        for(itr = 0; itr < uv_specials_list_count; itr++)
        {
            // TODO  _help_entries[(38 + itr)].help_idx = [word ptr (_unit_type_table[prod_specials_list[itr]].Transport+3F0h)]
            /* CLAUDE */ /* REBUG */ _help_entries[(38 + itr)].help_idx = prod_specials_list->helps[itr];  /* asm: mov bx, [prod_specials_list] / add bx, itr*2 / mov ax, [bx+5A0h] (1.31 WIZARDS.lst 0004EC17; IDA's "_unit_type_table.Transport+3F0h" label is s_UV_List.helps) / mov [_help_entries.help_38.help_idx+bx], ax */
        }
    }

    Set_Font_Style(4, 4, 0, 0);
    Set_Alias_Color(203);

    production_screen_cancel_button = Add_Button_Field((popup_base_x + 99), (popup_base_y + 181), "Cancel", red_button_seg, "C", ST_UNDEFINED);

    production_screen_ok_button = INVALID_FIELD;

    production_screen_ok_button = Add_Button_Field((popup_base_x + 172), (popup_base_y + 181), "OK", red_button_seg, "O", ST_UNDEFINED);

}


// WZD o56p05
void Production_Screen_Draw(void)
{
    Set_Page_Off();
    Production_Screen_Draw_();
}


// WZD o56p06
void Production_Screen_Draw_(void)
{
    uint8_t colors[6] = {0, 0, 0, 0, 0, 0};
    int16_t build_table_bldg_item_cnt = 0;
    int16_t build_table_unit_item_cnt = 0;
    int16_t unit_type = 0;
    int16_t product_idx = 0;
    int16_t offset_y = 0;  /* OGBUG: dead store -- written (ystart + IDK_ProdScr_w42ABE), never read */
    int16_t offset_x = 0;  /* OGBUG: dead store -- written (xstart + IDK_ProdScr_w42AC0), never read */
    int16_t y2 = 0;  /* OGBUG: dead store -- written (ystart + UU_height_28), never read */
    int16_t x2 = 0;  /* OGBUG: dead store -- written (xstart + UU_width_90), never read */
    int16_t ystart = 0;
    int16_t itr = 0;
    int16_t xstart = 0;

    xstart = popup_base_x;
    ystart = popup_base_y;

    UU_ProdScr_flag = ST_FALSE;

    x2 = xstart + UU_width_90;
    y2 = ystart + UU_height_28;

    Set_Font_Style(2, 1, 0, 0);

    offset_x = xstart + IDK_ProdScr_w42AC0;
    offset_y = ystart + IDK_ProdScr_w42ABE;

    product_idx = product_indexes[current_item];

    if(product_idx < 100)
    {
        // TODO  [_help_entries.help_idx+118h], HLP_BUILDING_DESCRIPTION
        // TODO  [_help_entries.help_idx+122h], HLP_ALLOWS
        // TODO  [_help_entries.help_idx+12Ch], HLP_MAINTENANCE
        // TODO  [_help_entries.help_idx+136h], -1
        // TODO  [_help_entries.help_idx+14Ah], -1
        // TODO  [_help_entries.help_idx+154h], -1
        // TODO  [_help_entries.help_idx+15Eh], -1
        // TODO  [_help_entries.help_idx+168h], -1
        // TODO  [_help_entries.help_idx+172h], -1
        // TODO  [_help_entries.help_idx+17Ch], -1
        // TODO  [_help_entries.help_idx+186h], -1
        // TODO  [_help_entries.help_idx+190h], -1
        // TODO  [_help_entries.help_idx+19Ah], -1
        // TODO  [_help_entries.help_idx+1A4h], -1
        /* BEGIN:   REBUG */
        /* BEGIN:   CLAUDE */
        /* asm loc_4EDB4: mov [_help_entries.help_28.help_idx], HLP_BUILDING_DESCRIPTION ... mov [_help_entries.help_42.help_idx], -1  (no store to help_32) */
        _help_entries[28].help_idx = HLP_BUILDING_DESCRIPTION;
        _help_entries[29].help_idx = HLP_ALLOWS;
        _help_entries[30].help_idx = HLP_MAINTENANCE;
        _help_entries[31].help_idx = ST_UNDEFINED;
        _help_entries[33].help_idx = ST_UNDEFINED;
        _help_entries[34].help_idx = ST_UNDEFINED;
        _help_entries[35].help_idx = ST_UNDEFINED;
        _help_entries[36].help_idx = ST_UNDEFINED;
        _help_entries[37].help_idx = ST_UNDEFINED;
        _help_entries[38].help_idx = ST_UNDEFINED;
        _help_entries[39].help_idx = ST_UNDEFINED;
        _help_entries[40].help_idx = ST_UNDEFINED;
        _help_entries[41].help_idx = ST_UNDEFINED;
        _help_entries[42].help_idx = ST_UNDEFINED;
        /* END:     CLAUDE */
        /* END:     REBUG */
        UV_Setup_ProdScr(0);
    }
    else
    {
        // TODO  [_help_entries.help_idx+118h], -1
        // TODO  [_help_entries.help_idx+122h], -1
        // TODO  [_help_entries.help_idx+12Ch], -1
        // TODO  [_help_entries.help_idx+136h], HLP_UNIT_MOVES
        // TODO  [_help_entries.help_idx+14Ah], HLP_MELEE
        // TODO  [_help_entries.help_idx+154h], HLP_RANGE
        // TODO  [_help_entries.help_idx+15Eh], HLP_ARMOR
        // TODO  [_help_entries.help_idx+168h], HLP_RESISTANCE
        // TODO  [_help_entries.help_idx+172h], HLP_HITS
        // TODO  [_help_entries.help_idx+17Ch], -1
        // TODO  [_help_entries.help_idx+186h], -1
        // TODO  [_help_entries.help_idx+190h], -1
        // TODO  [_help_entries.help_idx+19Ah], -1
        // TODO  [_help_entries.help_idx+1A4h], HLP_UPKEEP
        /* BEGIN:   REBUG */
        /* BEGIN:   CLAUDE */
        /* asm loc_4ED2B: mov [_help_entries.help_28.help_idx], -1 ... mov [_help_entries.help_42.help_idx], HLP_UPKEEP  (no store to help_32) */
        _help_entries[28].help_idx = ST_UNDEFINED;
        _help_entries[29].help_idx = ST_UNDEFINED;
        _help_entries[30].help_idx = ST_UNDEFINED;
        _help_entries[31].help_idx = HLP_UNIT_MOVES;
        _help_entries[33].help_idx = HLP_MELEE;
        _help_entries[34].help_idx = HLP_RANGE;
        _help_entries[35].help_idx = HLP_ARMOR;
        _help_entries[36].help_idx = HLP_RESISTANCE;
        _help_entries[37].help_idx = HLP_HITS;
        _help_entries[38].help_idx = ST_UNDEFINED;
        _help_entries[39].help_idx = ST_UNDEFINED;
        _help_entries[40].help_idx = ST_UNDEFINED;
        _help_entries[41].help_idx = ST_UNDEFINED;
        _help_entries[42].help_idx = HLP_UPKEEP;
        /* END:     CLAUDE */
        /* END:     REBUG */

        unit_type = (product_idx - 100);
        Prod_Load_Battle_Unit(unit_type, global_battle_unit);
        Prod_Build_Specials_List(unit_type, prod_specials_list, &uv_specials_list_count);
        UV_Setup_ProdScr(uv_specials_list_count);
    }

    // ¿ draws at {74, 0} ?
    // overlap with build table left and right
    Thing_View_Draw((popup_base_x + list_field_width), popup_base_y, 0, product_idx, prod_specials_list, uv_specials_list_count, PS_product_pict_seg);

    build_table_unit_item_cnt = 0;
    build_table_bldg_item_cnt = 0;

    for(itr = 0; itr < build_table_field_count; itr++)
    {
        if(product_indexes[itr] < 100)
        {
            xstart = bldg_list_x1;
            ystart = (bldg_list_y1 + (build_table_bldg_item_cnt * list_item_height));
            Draw(xstart, ystart, IMG_CTY_LeftBldTab);
            build_table_bldg_item_cnt++;
        }
        else
        {
            xstart = unit_list_x1;
            ystart = (unit_list_y1 + (build_table_unit_item_cnt * list_item_height));
            Draw(xstart, ystart, IMG_CTY_RightBldTab);
            build_table_unit_item_cnt++;
        }

        if(itr < G_CTY_ProducableCount2)
        {
            colors[0] = PAL_TURQUOISE_DIM;
            colors[1] = ST_BLACK;
            Set_Outline_Color(PAL_TURQUOISE_LIGHT);
            if(itr == current_item)
            {
                colors[0] = PAL_TURQUOISE_LIGHT;
                colors[1] = PAL_TURQUOISE_BRIGHT;
                Set_Outline_Color(PAL_TURQUOISE_DARK);
            }
            if((garrison_full == ST_TRUE) && (itr < G_CTY_ProdUnitCount))
            {
                colors[0] = PAL_GREY_DARK;
                colors[1] = PAL_GREY_LIGHT;
            }
        }
        else
        {
            colors[0] = PAL_TURQUOISE_DIM;
            colors[1] = PAL_GREY_LIGHT;
            Set_Outline_Color(PAL_TURQUOISE_LIGHT);
        }

        // MoO2  mov     edx, offset _l_font_color_array
        // MoO2  mov     eax, 4
        // MoO2  call    Set_Font_Style_Shadow_Down
        Set_Font_Colors_15(2, &colors[0]);
        Set_Font_Style_Shadow_Down(2, 15, 0, 0);
        Set_Font_Spacing_Width(1);

        // if(product_indexes[itr] < 100)
        // {
        //     Print((xstart + 2), (ystart + 1), bldg_data_table[product_indexes[itr]].name);
        // }
        // else
        // {
        //     unit_type = (product_indexes[itr] - 100);
        //     Print((xstart + 3), (ystart + 1), *_unit_type_table[unit_type].name);
        // }
        /* BEGIN:   REBUG */
        /* BEGIN:   CLAUDE */
        /* asm loc_4EF27: cmp [word ptr bx], 100; jl loc_4EF71 -- the unit name first, the building name (Print_Far) at loc_4EF71 */
        if(product_indexes[itr] >= 100)
        {
            unit_type = (product_indexes[itr] - 100);
            Print((xstart + 3), (ystart + 1), *_unit_type_table[unit_type].name);
        }
        else
        {
            Print((xstart + 2), (ystart + 1), bldg_data_table[product_indexes[itr]].name);
        }
        /* END:     CLAUDE */
        /* END:     REBUG */
    }

}


// WZD o56p07
void Building_Allows_List(int16_t bldg_idx, int16_t * allows_list_count, int16_t allows_list[])
{
    int16_t allowed_bldg_idx = 0;
    int16_t reqd_terrtype = 0;
    int16_t cant_build = 0;
    int16_t city_race = 0;
    int16_t itr_cantbuild = 0;
    int16_t itr = 0;

    *allows_list_count = 0;

    /* Get the race of the current city being processed */
    city_race = _CITIES[_city_idx].race;

    /* Part 1: Check which buildings are unlocked by bldg_idx */
    for(itr = 0; itr < NUM_BUILDINGS; itr++)
    {
        cant_build = ST_FALSE;
        /* Verify if the city's race is prohibited from constructing building 'itr' */
        if(
            (bldg_data_table[itr].reqd_bldg_1 == bldg_idx) ||
            (bldg_data_table[itr].reqd_bldg_2 == bldg_idx))
        {
            for(itr_cantbuild = 0; itr_cantbuild < _race_type_table[city_race].cant_build_count; itr_cantbuild++)
            {
                if(_race_type_table[city_race].cant_build[itr_cantbuild] == itr)
                {
                    cant_build = ST_TRUE;
                    break;
                }
            }

            if(cant_build == ST_FALSE)
            {
                if(bldg_data_table[itr].reqd_bldg_1 > 100)
                {
                    reqd_terrtype = bldg_data_table[itr].reqd_terrain;
                    if(
                        /* enum e_BUILDING_TYPE_PREREQUISITE {} */
                        (City_Check_Terrain_Requisite(_city_idx, reqd_terrtype) == ST_TRUE) &&
                        (_CITIES[_city_idx].bldg_status[bldg_data_table[itr].reqd_bldg_2] != bs_Built)  // BUGBUG: drake178: may add replaced buildings to the list  /* CLAUDE: asm: cmp [es:bx+s_CITY.bldg_status], bs_Built / jz -- matches; reqd_bldg_1 is a terrain here, so the match was reqd_bldg_2 == bldg_idx and this reads the status of the building being viewed, not of itr; a Replaced bldg_idx passes, but the only caller is the Production Screen's view of a building not yet built */
                    )
                    {
                        allows_list[*allows_list_count] = itr;
                        *allows_list_count += 1;
                    }
                }
                else
                {
                    allowed_bldg_idx = City_Race_Can_Unlock_Building(bldg_idx, itr);
                    if(allowed_bldg_idx != ST_UNDEFINED)
                    {
                        allows_list[*allows_list_count] = allowed_bldg_idx;
                        *allows_list_count += 1;
                    }
                }
            }
        }
    }

    /* Part 2: Check which units are unlocked by bldg_idx */
    /* Unit IDs in the table range from 35 to 197 */
    for(itr = NUM_HERO_TYPES; itr < NUM_UNIT_TYPES; itr++)
    {
        /* Unit must either be race-specific to the city or a standard unit (rt_Standard) */
        if(
            (_unit_type_table[itr].race_type == city_race) ||
            (_unit_type_table[itr].race_type == rt_Standard))
        {
            /* Check if the unit requires 'bldg_idx' */
            if(
                (_unit_type_table[itr].reqd_bldg_1 == bldg_idx) ||
                (_unit_type_table[itr].reqd_bldg_2 == bldg_idx))
            {
                /* either required building is not bs_NotBuilt (built, replaced, or removed) */
                if(
                    (_CITIES[_city_idx].bldg_status[_unit_type_table[itr].reqd_bldg_1] != bs_NotBuilt) ||
                    (_CITIES[_city_idx].bldg_status[_unit_type_table[itr].reqd_bldg_2] != bs_NotBuilt))
                {
                    /* Units are stored in the allows_list with an offset of 100 to distinguish them from buildings */
                    allows_list[*allows_list_count] = (100 + itr);
                    *allows_list_count += 1;
                }
            }
        }
    }

}


// WZD o56p08
// drake178: CTY_GetProducables()
/*
fills the return array and counts
with the units and buildings/projects
that may be produced in the selected city based on its current state;
buildings are limited to the first 10(+2)
units are limited to 11, and will omit spearmen and swordsmen if there would be more
the total is limited to 20
called from Production_Screen()
    CTY_GetProducables(_city_idx, &build_table_field_count, &G_CTY_ProducableCount2, &G_CTY_ProdUnitCount, &product_indexes[0]);

seems like this might have been total, building, and unit count
called three other places, and all three ignore depr_count and unit_count
Production_Screen() uses Total1 and Total1 to iter over the product_indexes

*/
void Calculate_Product_Array(int16_t city_idx, int16_t * total_count, int16_t * depr_count, int16_t * unit_count, int16_t product_array[])
{
    int16_t bldg_max_adj_amt;
    int16_t UU_bldg_built_count;
    int16_t city_race;
    int16_t cant_build_flag;
    int16_t reqd_terrtype;
    int16_t itr_cant_build;
    int16_t itr;  // _SI_
    int16_t product_count;  // _DI_

    city_race = _CITIES[city_idx].race;

    product_count = 0;

    _CITIES[city_idx].bldg_cnt = 0;
    /* OGBUG  dead store: niu_bldg_built is counted below and never read */
    UU_bldg_built_count = 0;

    for(itr = 1; itr < NUM_BUILDINGS; itr++)
    {

        if(_CITIES[city_idx].bldg_status[itr] != bs_NotBuilt)
        {

            // _CITIES[city_idx].bldg_cnt++;
            /* CLAUDE */  /* REBUG */  /* asm: mov al, [es:bx+s_CITY.bldg_cnt] / inc al / push ax / ... / pop ax / mov [es:bx+s_CITY.bldg_cnt], al */
            _CITIES[city_idx].bldg_cnt = _CITIES[city_idx].bldg_cnt + 1;
        }

        if(_CITIES[city_idx].bldg_status[itr] == bs_Built)
        {

            UU_bldg_built_count++;

        }

    }

    for(itr = 35; ((itr < 198) && (product_count < 12)); itr++)
    {

        if(
            (_unit_type_table[itr].race_type == city_race)
            ||
            (_unit_type_table[itr].race_type == rt_Standard)
        )
        {

            if(
                /* OGBUG  dead test: the asm zero-extends the byte (mov ah, 0) before cmp ax, 0FFFFh, so this is never false */
                // (_unit_type_table[itr].reqd_bldg_1 != ST_UNDEFINED)
                ((uint8_t)_unit_type_table[itr].reqd_bldg_1 != ST_UNDEFINED)  /* CLAUDE */  /* REBUG */
                &&
                // (_unit_type_table[itr].reqd_bldg_2 != ST_UNDEFINED)
                ((uint8_t)_unit_type_table[itr].reqd_bldg_2 != ST_UNDEFINED)  /* CLAUDE */  /* REBUG */
            )
            {

                if(
                    // (_CITIES[city_idx].bldg_status[_unit_type_table[itr].reqd_bldg_1] != bs_NotBuilt)
                    (_CITIES[city_idx].bldg_status[(uint8_t)_unit_type_table[itr].reqd_bldg_1] != bs_NotBuilt)  /* CLAUDE */  /* REBUG */  /* asm: mov al, [_unit_type_table.reqd_bldg_1+bx] / mov ah, 0 (the index is zero-extended) */
                    &&
                    // (_CITIES[city_idx].bldg_status[_unit_type_table[itr].reqd_bldg_1] != bs_Removed)
                    (_CITIES[city_idx].bldg_status[(uint8_t)_unit_type_table[itr].reqd_bldg_1] != bs_Removed)  /* CLAUDE */  /* REBUG */  /* asm: mov al, [_unit_type_table.reqd_bldg_1+bx] / mov ah, 0 (the index is zero-extended) */
                    &&
                    // (_CITIES[city_idx].bldg_status[_unit_type_table[itr].reqd_bldg_2] != bs_NotBuilt)
                    (_CITIES[city_idx].bldg_status[(uint8_t)_unit_type_table[itr].reqd_bldg_2] != bs_NotBuilt)  /* CLAUDE */  /* REBUG */  /* asm: mov al, [_unit_type_table.reqd_bldg_2+bx] / mov ah, 0 (the index is zero-extended) */
                    &&
                    // (_CITIES[city_idx].bldg_status[_unit_type_table[itr].reqd_bldg_2] != bs_Removed)
                    (_CITIES[city_idx].bldg_status[(uint8_t)_unit_type_table[itr].reqd_bldg_2] != bs_Removed)  /* CLAUDE */  /* REBUG */  /* asm: mov al, [_unit_type_table.reqd_bldg_2+bx] / mov ah, 0 (the index is zero-extended) */
                )
                {

                    product_array[product_count] = (itr + 100);

                    // product_count++;
                    /* CLAUDE */  /* REBUG */  /* asm: mov ax, product_count / inc ax / mov product_count, ax */
                    product_count = product_count + 1;

                }

            }

        }

    }

    if(product_count > 11)
    {

        for(itr = 0; itr < product_count; itr++)
        {

            product_array[itr] = 0;

        }

        product_count = 0;

        for(itr = 35; ((itr < 198) && (product_count < 12)); itr++)
        {

            if(
                (_unit_type_table[itr].race_type == city_race)
                ||
                (_unit_type_table[itr].race_type == rt_Standard)
            )
            {

                if(
                    /* OGBUG  dead test: the asm zero-extends the byte (mov ah, 0) before cmp ax, -1, so this is never false */
                    // (_unit_type_table[itr].reqd_bldg_1 != -1)
                    ((uint8_t)_unit_type_table[itr].reqd_bldg_1 != ST_UNDEFINED)  /* CLAUDE */  /* REBUG */
                    &&
                    // (_unit_type_table[itr].reqd_bldg_2 != -1)
                    ((uint8_t)_unit_type_table[itr].reqd_bldg_2 != ST_UNDEFINED)  /* CLAUDE */  /* REBUG */
                )
                {

                    if
                    (
                        // (_CITIES[city_idx].bldg_status[_unit_type_table[itr].reqd_bldg_1] != bs_NotBuilt)
                        (_CITIES[city_idx].bldg_status[(uint8_t)_unit_type_table[itr].reqd_bldg_1] != bs_NotBuilt)  /* CLAUDE */  /* REBUG */  /* asm: mov al, [_unit_type_table.reqd_bldg_1+bx] / mov ah, 0 (the index is zero-extended) */
                        &&
                        // (_CITIES[city_idx].bldg_status[_unit_type_table[itr].reqd_bldg_1] != bs_Removed)
                        (_CITIES[city_idx].bldg_status[(uint8_t)_unit_type_table[itr].reqd_bldg_1] != bs_Removed)  /* CLAUDE */  /* REBUG */  /* asm: mov al, [_unit_type_table.reqd_bldg_1+bx] / mov ah, 0 (the index is zero-extended) */
                        &&
                        // (_CITIES[city_idx].bldg_status[_unit_type_table[itr].reqd_bldg_2] != bs_NotBuilt)
                        (_CITIES[city_idx].bldg_status[(uint8_t)_unit_type_table[itr].reqd_bldg_2] != bs_NotBuilt)  /* CLAUDE */  /* REBUG */  /* asm: mov al, [_unit_type_table.reqd_bldg_2+bx] / mov ah, 0 (the index is zero-extended) */
                        &&
                        // (_CITIES[city_idx].bldg_status[_unit_type_table[itr].reqd_bldg_2] != bs_Removed)
                        (_CITIES[city_idx].bldg_status[(uint8_t)_unit_type_table[itr].reqd_bldg_2] != bs_Removed)  /* CLAUDE */  /* REBUG */  /* asm: mov al, [_unit_type_table.reqd_bldg_2+bx] / mov ah, 0 (the index is zero-extended) */
                    )
                    {

                        // if(
                        //     (stu_stricmp("Spearmen", *_unit_type_table[itr].name) != 0)
                        //     &&
                        //     (stu_stricmp("Swordsmen", *_unit_type_table[itr].name) != 0)
                        // )
                        // {
                        // 
                        //     product_array[product_count] = (itr + 100);
                        // 
                        //     product_count++;
                        // 
                        // }
                        /* CLAUDE */  /* REBUG */  /* asm: push offset cnst_Spearmen_2 / push name / call stricmp (name is the 1st argument); or ax, ax / jz short (to the empty then's jmp short); ... or ax, ax / jnz short $+4 / jmp short (an empty then and an else; BCC 3.1 -c bytes checked) */
                        if(
                            (stu_stricmp(*_unit_type_table[itr].name, "Spearmen") == 0)
                            ||
                            (stu_stricmp(*_unit_type_table[itr].name, "Swordsmen") == 0)
                        )
                        {
                        }
                        else
                        {
                            product_array[product_count] = (itr + 100);
                            product_count = product_count + 1;
                        }
                    }

                }

            }

        }

    }

    /* OGBUG  dead stores: *depr_count is set to the unit count here and has 2 added after the building pass, but both are overwritten by *depr_count = product_count before the return */
    *depr_count = product_count;

    *unit_count = product_count;

    bldg_max_adj_amt = product_count;

    // ¿ ~== MoO2  Module: COLBLDG  Colony_Can_Build_Product_()
    /* OGBUG  the list is capped at 20 entries and the units fill it first (at most 12; at 12 the unit pass is redone without Spearmen and Swordsmen, still capped at 12), so a city with 12 buildable units lists at most 8 buildings and the remaining buildable buildings are left off */
    for(itr = 1; ((itr < NUM_BUILDINGS) && (product_count < 20)); itr++)
    {

        cant_build_flag = ST_FALSE;

        // if not already built/replaced
        if(
            (_CITIES[city_idx].bldg_status[itr] == bs_NotBuilt)
            ||
            (_CITIES[city_idx].bldg_status[itr] == bs_Removed)
        )
        {

            for(itr_cant_build = 0; itr_cant_build < _race_type_table[city_race].cant_build_count; itr_cant_build++)
            {

                if(_race_type_table[city_race].cant_build[itr_cant_build] == itr)
                {

                    cant_build_flag = ST_TRUE;

                    break;

                }

            }
            
            if(cant_build_flag == ST_FALSE)
            {

                if(bldg_data_table[itr].reqd_bldg_1 > 100)
                {

                    reqd_terrtype = bldg_data_table[itr].reqd_terrain;

                    /* enum e_BUILDING_TYPE_PREREQUISITE {} */
                    if(City_Check_Terrain_Requisite(city_idx, reqd_terrtype) == ST_TRUE)
                    {

                        if(
                            (_CITIES[city_idx].bldg_status[bldg_data_table[itr].reqd_bldg_2] != bs_NotBuilt)
                            &&
                            (_CITIES[city_idx].bldg_status[bldg_data_table[itr].reqd_bldg_2] != bs_Removed)
                        )
                        {

                            product_array[product_count] = itr;

                            // product_count++;
                            /* CLAUDE */  /* REBUG */  /* asm: mov ax, product_count / inc ax / mov product_count, ax */
                            product_count = product_count + 1;

                        }

                    }

                }
                else
                {

                    if(
                        (_CITIES[city_idx].bldg_status[bldg_data_table[itr].reqd_bldg_1] != bs_NotBuilt)
                        &&
                        (_CITIES[city_idx].bldg_status[bldg_data_table[itr].reqd_bldg_1] != bs_Removed)
                        &&
                        (_CITIES[city_idx].bldg_status[bldg_data_table[itr].reqd_bldg_2] != bs_NotBuilt)
                        &&
                        (_CITIES[city_idx].bldg_status[bldg_data_table[itr].reqd_bldg_2] != bs_Removed)
                    )
                    {

                        product_array[product_count] = itr;

                        // product_count++;
                        /* CLAUDE */  /* REBUG */  /* asm: mov ax, product_count / inc ax / mov product_count, ax */
                        product_count = product_count + 1;

                    }

                }

            }

        }

    }

    // *depr_count += 2;  // BUGBUG  drake178: will be overwritten before returning
    /* CLAUDE */  /* REBUG */  /* asm: mov ax, [bx] / add ax, 2 / mov [bx], ax */
    *depr_count = *depr_count + 2;

    /*
        Total Max    20
        Unit Max     12
        Bldg Max     12
        Bldg Min Max  8
        Maxes: product_count 20 = {12,8} ... {8,12}
    */
    bldg_max_adj_amt = (product_count - bldg_max_adj_amt);  // ~== product count - unit count = building count

    if(bldg_max_adj_amt > 12)
    {

        bldg_max_adj_amt = (bldg_max_adj_amt - 12);  // (bldg_max_adj_amt - 12) = count of building over the max of 12

        product_count = (product_count - bldg_max_adj_amt);  // truncate product_count

    }

    // *total_count = product_count;

    *depr_count = product_count;  // overrides the previous two assignments to depr_count

    *total_count = product_count;  /* CLAUDE */  /* REBUG */  // asm: depr_count@ is stored before total_count@

}


// WZD o56p09
/**
 * @brief Checks whether a city satisfies a terrain prerequisite for construction.
 *
 * Evaluates the city surroundings for a required building terrain prerequisite.
 * For @p btp_BREQ_Water, this scans the 3x3 area centered on the city for any
 * ocean-like square, handling horizontal world wrap and vertical bounds.
 * For all other prerequisite types, this scans the useable city area and checks
 * each square's derived building terrain prerequisite.
 *
 * @param city_idx Index of the city in the global city table.
 * @param btp_idx Required terrain prerequisite identifier (enum e_BUILDING_TYPE_PREREQUISITE).
 * @return int16_t ST_TRUE if at least one qualifying square is found; otherwise ST_FALSE.
 */
int16_t City_Check_Terrain_Requisite(int16_t city_idx, int16_t btp_idx)
{
    int16_t wy_array[CITY_AREA_SIZE] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t wx_array[CITY_AREA_SIZE] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t itr_wy = 0;
    int16_t itr_wx = 0;
    int16_t useable_city_area = 0;
    int16_t wy = 0;
    int16_t wx = 0;
    int16_t can_build_flag = ST_FALSE;
    int16_t square_wx = 0;
    int16_t building_terrain_type_prerequisite = 0;
    int16_t square_wy = 0;
    int16_t itr = 0;

    if(btp_idx == btp_BREQ_Water)
    {
        itr_wy = (_CITIES[city_idx].wy - 1);
        SETMIN(itr_wy, 0);

        itr_wx = (_CITIES[city_idx].wx - 1);
        // SETMIN(itr_wx, (itr_wx + WORLD_WIDTH));
        /* CLAUDE */  /* REBUG */  if(itr_wx < 0) { itr_wx = (itr_wx + WORLD_WIDTH); }  /* asm: cmp [bp+itr_wx], 0 / jge / add ax, WORLD_WIDTH (SETMIN() always added 60) */

        for(square_wy = itr_wy; square_wy < (itr_wy + 3); square_wy++)
        {
            // if(square_wy >= WORLD_HEIGHT)
            // {
            //     break;
            // }
            /* CLAUDE */  /* REBUG */  if(square_wy < WORLD_HEIGHT)  /* asm loc_4F7A7: cmp [bp+square_wy], e_WORLD_HEIGHT / jge loc_4F7FC (the row increment, not out of the loop) */
            {  /* CLAUDE */
                for(itr = itr_wx; itr < (itr_wx + 3); itr++)
                {
                    if(itr >= WORLD_WIDTH)
                    {
                        square_wx = (itr - WORLD_WIDTH);
                    }
                    else
                    {
                        square_wx = itr;
                    }

                    /* OGBUG  the break leaves only the column loop (jmp loc_4F7FC, the row increment): the row loop goes on testing the remaining rows after water is found; the result is the same, only extra Square_Is_OceanLike() calls */
                    if(Square_Is_OceanLike(square_wx, square_wy, _CITIES[city_idx].wp) == ST_TRUE)
                    {
                        can_build_flag = ST_TRUE;
                        break;
                    }
                }
            }  /* CLAUDE */

            // DNE  if(can_build_flag != ST_FALSE)
            // DNE  {
            // DNE      break;
            // DNE  }
        }
    }
    else
    {

        useable_city_area = Get_Useable_City_Area(_CITIES[city_idx].wx, _CITIES[city_idx].wy, _CITIES[city_idx].wp, &wx_array[0], &wy_array[0]);

        // for(itr = 0; itr < useable_city_area; itr++)
        /* CLAUDE */  /* REBUG */  for(itr = 0; ((itr < useable_city_area) && (can_build_flag == ST_FALSE)); itr++)  /* asm loc_4F8AB: cmp itr, [bp+useable_city_area] / jge / cmp [bp+can_build_flag], e_ST_FALSE / jz */
        {
            wx = wx_array[itr];
            wy = wy_array[itr];

            building_terrain_type_prerequisite = Building_Terrain_Type_Prerequisite(wx, wy, _CITIES[city_idx].wp);

            if(building_terrain_type_prerequisite == btp_idx)
            {
                can_build_flag = ST_TRUE;
            }

            // DNE  if(can_build_flag != ST_FALSE)
            // DNE  {
            // DNE      break;
            // DNE  }
        }
    }

    return can_build_flag;
    
}


// WZD o56p10
// drake178: CTY_GetProduceCost()
int16_t City_Production_Cost(int16_t production_idx, int16_t city_idx)
{
    int16_t tmp_production_idx;

    int16_t production_cost;  // _SI_

    production_cost = 0;

    tmp_production_idx = _CITIES[city_idx].construction;

    _CITIES[city_idx].construction = production_idx;

    if(_CITIES[city_idx].construction < 0)
    {
        STU_DEBUG_BREAK();
    }
    if(_CITIES[city_idx].construction > 298)
    {
        STU_DEBUG_BREAK();
    }

    production_cost = City_Current_Product_Cost(city_idx);

    production_cost -= _CITIES[city_idx].Prod_Accu;

    if(production_cost < 0)
    {
        production_cost = 0;
    }

    _CITIES[city_idx].construction = tmp_production_idx;

    if(_CITIES[city_idx].construction < -4)
    {
        STU_DEBUG_BREAK();
    }
    if(_CITIES[city_idx].construction > 298)
    {
        STU_DEBUG_BREAK();
    }

    return production_cost;
}


// WZD o56p11
// drake178: N/A
int16_t City_N_Turns_To_Produce(int16_t production_cost, int16_t city_idx)
{

    int16_t turns_to_produce;  // _SI_

    turns_to_produce = 0;

    if(_CITIES[city_idx].production_units <= 0)
    {
        if(City_Production_Cost(_CITIES[city_idx].construction, city_idx) == 0)
        {
            turns_to_produce = 1;
        }
        else
        {
            turns_to_produce = 999;
        }
    }
    else
    {
        turns_to_produce = (production_cost / _CITIES[city_idx].production_units);
        
        // TODO  ROUNDUP()
        if((production_cost % _CITIES[city_idx].production_units) != 0)
        {
            turns_to_produce += 1;
        }

        if(turns_to_produce == 0)
        {
            turns_to_produce = 1;
        }
    }

    return turns_to_produce;
}


// WZD o56p12
/*
//CLAUDE
uu_allowed_by_bldg_idx is the building whose Allows list is being built; never read.
Likely left over from an "is bldg_idx the missing prerequisite" test: as written, any building with at least one unbuilt prerequisite qualifies, even if its other prerequisite is also missing.
*/
int16_t City_Race_Can_Unlock_Building(int16_t uu_allowed_by_bldg_idx, int16_t building)
{
    int16_t bldg_list[NUM_BUILDINGS] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    int16_t city_race = 0;
    int16_t result = 0;
    int16_t itr = 0;
    int16_t j = 0;  // _CX_
    for(itr = 0; itr < NUM_BUILDINGS; itr++)
    {
        bldg_list[itr] = ST_TRUE;
    }
    city_race = _CITIES[_city_idx].race;
    result = ST_UNDEFINED;
    if(
        (_CITIES[_city_idx].bldg_status[bldg_data_table[building].reqd_bldg_1] != bs_Built) ||
        (_CITIES[_city_idx].bldg_status[bldg_data_table[building].reqd_bldg_2] != bs_Built))
    {
        for(j = 0; j < _race_type_table[city_race].cant_build_count; j++)
        {
            bldg_list[_race_type_table[city_race].cant_build[j]] = ST_FALSE;
        }
        for(itr = 0; itr < 50; itr++)
        {
            for(j = 0; j < NUM_BUILDINGS; j++)
            {
                if(bldg_data_table[j].reqd_bldg_1 > 100)
                {
                    if(bldg_list[bldg_data_table[j].reqd_bldg_2] == ST_FALSE)
                    {
                        bldg_list[j] = ST_FALSE;
                    }
                }
                else
                {
                    if(bldg_list[bldg_data_table[j].reqd_bldg_1] == ST_FALSE)
                    {
                        bldg_list[j] = ST_FALSE;
                    }
                    if(bldg_list[bldg_data_table[j].reqd_bldg_2] == ST_FALSE)
                    {
                        bldg_list[j] = ST_FALSE;
                    }
                }
            }
        }
        if(bldg_list[building] == ST_TRUE)
        {
            result = building;
        }
    }
    return result;
}
