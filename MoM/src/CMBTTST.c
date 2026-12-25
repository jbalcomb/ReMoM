
#include "CMBTTST.h"

#include "CMBTTSTU.h"

#include "CMBTDEF.h"

#include "../../MoX/src/Allocate.h"
#include "../../MoX/src/FLIC_Draw.h"
#include "../../MoX/src/Fields.h"
#include "../../MoX/src/Graphics.h"
#include "../../MoX/src/MOX_DAT.h"
#include "../../MoX/src/MOX_DEF.h"
#include "../../MoX/src/MOX_T4.h"  /* PageFlipEffect */
#include "../../MoX/src/MOX_TYPE.h"
#include "../../MoX/src/Timer.h"
#include "../../MoX/src/Video.h"



// MOM_Data.C
// dseg:973C
SAMB_ptr combat_background_bottom;
// WZD dseg:C550
SAMB_ptr battle_unit_picts_seg[(2 * MAX_STACK)];

/* CLAUDE */ char str_empty_string__CMBTTST[] = "";


void Make_Combat_Grid_Battle_Unit_Entities(void);
void Draw_Combat_Grid_Battle_Unit_Entities(void);


void Combat_Screen_TST_001_Draw(void);
void Combat_Screen_TST_002_Draw(void);
void Combat_Screen_TST_003_Draw(void);
void Combat_Screen_TST_004_Draw(void);



/*
    ¿ No-Op Tactical_Combat()  |-> Draw_Main_Combat_Screen() ?
*/
int16_t Combat_Screen_TST_001(int16_t combat_attacker_player_idx, int16_t combat_defender_player_idx, int16_t troops[], int16_t troop_count, int16_t wx, int16_t wy, int16_t wp, int16_t * item_count, int16_t item_list[])
{
    int16_t hotkey_ESC_field = 0;
    int16_t leave_screen = 0;
    int16_t input_field_idx = 0;

    // Set_Page_Off();
    // Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, ST_TRANSPARENT);
    // Reset_Window();
    // Clear_Fields();
    // Deactivate_Auto_Function();
    // Deactivate_Help_List();

    /*
        BEGIN: Combat Screen Compose Background
    */
    Set_Page_Off();
    Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, ST_TRANSPARENT);
    Reset_Window();
    Draw(0, 164, combat_background_bottom);
    Copy_Off_To_Back();
    /*
        END: Combat Screen Compose Background
    */

    _page_flip_effect = pfe_Default;

    Assign_Auto_Function(Combat_Screen_TST_001_Draw, 1);

    leave_screen = ST_FALSE;

    while(leave_screen == ST_FALSE)
    {
        Mark_Time();

        Clear_Fields();

        // hotkey_ESC_field = Add_Hidden_Field(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, "", ST_UNDEFINED);
        /* CLAUDE */ hotkey_ESC_field = Add_Hidden_Field(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, str_empty_string__CMBTTST, ST_UNDEFINED);

        input_field_idx = Get_Input();

        if(input_field_idx == hotkey_ESC_field)
        {
            leave_screen = ST_TRUE;
        }

        if(leave_screen == ST_FALSE)
        {
            Combat_Screen_TST_001_Draw();
            Toggle_Pages_Effect();
            Release_Time(1);
        }

    }

    // Deactivate_Auto_Function();
    // Deactivate_Help_List();
    // Reset_Window();

    return ST_FALSE;  // attacker did not win

}

/*
    
*/
void Combat_Screen_TST_001_Draw(void)
{
    // Tactical_Combat_Draw()
    Set_Page_Off();

    // Draw_Combat_Map
    Copy_Back_To_Off();
    Set_Page_Off();
    Set_Window(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, 163);
    Reset_Window();

    // Tactical_Combat_Draw()
    Reset_Window();
    
}



/*
    
*/
int16_t Combat_Screen_TST_002(int16_t combat_attacker_player_idx, int16_t combat_defender_player_idx, int16_t troops[], int16_t troop_count, int16_t wx, int16_t wy, int16_t wp, int16_t * item_count, int16_t item_list[])
{
    int16_t hotkey_ESC_field = 0;
    int16_t leave_screen = 0;
    int16_t input_field_idx = 0;

    // Set_Page_Off();
    // Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, ST_TRANSPARENT);
    // Reset_Window();
    // Clear_Fields();
    // Deactivate_Auto_Function();
    // Deactivate_Help_List();

    /*
        BEGIN: Combat Screen Compose Background
    */
    Set_Page_Off();
    Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, ST_TRANSPARENT);
    Reset_Window();
    Draw(0, 164, combat_background_bottom);
    Copy_Off_To_Back();
    /*
        END: Combat Screen Compose Background
    */

    _page_flip_effect = pfe_Default;

    Assign_Auto_Function(Combat_Screen_TST_002_Draw, 1);

    leave_screen = ST_FALSE;

    while(leave_screen == ST_FALSE)
    {

        Mark_Time();

        Clear_Fields();

        // hotkey_ESC_field = Add_Hidden_Field(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, "", ST_UNDEFINED);
        /* CLAUDE */ hotkey_ESC_field = Add_Hidden_Field(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, str_empty_string__CMBTTST, ST_UNDEFINED);

        input_field_idx = Get_Input();

        if(input_field_idx == hotkey_ESC_field)
        {
            leave_screen = ST_TRUE;
        }

        if(leave_screen == ST_FALSE)
        {

            Combat_Screen_TST_002_Draw();

            Toggle_Pages_Effect();

            Release_Time(1);

        }

    }

    // Deactivate_Auto_Function();
    // Deactivate_Help_List();
    // Reset_Window();

    return ST_FALSE;  // attacker did not win

}

/*
    
*/
void Combat_Screen_TST_002_Draw(void)
{
    // Tactical_Combat_Draw()
    Set_Page_Off();

    // Draw_Combat_Map
    Copy_Back_To_Off();
    Set_Page_Off();
    Set_Window(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, 163);
    Reset_Window();

    // Tactical_Combat_Draw()
    Reset_Window();
    
}



/*
    
*/
int16_t Combat_Screen_TST_003(int16_t combat_attacker_player_idx, int16_t combat_defender_player_idx, int16_t troops[], int16_t troop_count, int16_t wx, int16_t wy, int16_t wp, int16_t * item_count, int16_t item_list[])
{
    int16_t hotkey_ESC_field = 0;
    int16_t leave_screen = 0;
    int16_t input_field_idx = 0;

    // Set_Page_Off();
    // Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, ST_TRANSPARENT);
    // Reset_Window();
    // Clear_Fields();
    // Deactivate_Auto_Function();
    // Deactivate_Help_List();

    /*
        BEGIN: Combat Screen Compose Background
    */
    Set_Page_Off();
    Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, ST_TRANSPARENT);
    Reset_Window();
    Draw(0, 164, combat_background_bottom);
    Copy_Off_To_Back();
    /*
        END: Combat Screen Compose Background
    */

    _page_flip_effect = pfe_Default;

    Assign_Auto_Function(Combat_Screen_TST_003_Draw, 1);

    leave_screen = ST_FALSE;

    while(leave_screen == ST_FALSE)
    {
        Mark_Time();

        Clear_Fields();

        // hotkey_ESC_field = Add_Hidden_Field(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, "", ST_UNDEFINED);
        /* CLAUDE */ hotkey_ESC_field = Add_Hidden_Field(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, str_empty_string__CMBTTST, ST_UNDEFINED);

        input_field_idx = Get_Input();

        if(input_field_idx == hotkey_ESC_field)
        {
            leave_screen = ST_TRUE;
        }

        if(leave_screen == ST_FALSE)
        {
            Combat_Screen_TST_003_Draw();
            Toggle_Pages_Effect();
            Release_Time(1);
        }

    }

    // Deactivate_Auto_Function();
    // Deactivate_Help_List();
    // Reset_Window();

    return ST_FALSE;  // attacker did not win

}

/*
    
*/
void Combat_Screen_TST_003_Draw(void)
{
    // Tactical_Combat_Draw()
    Set_Page_Off();

    // Draw_Combat_Map
    Copy_Back_To_Off();
    Set_Page_Off();
    Set_Window(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, 163);
    Reset_Window();

    // Tactical_Combat_Draw()
    Reset_Window();
    
}



/*
    ...units...

    
*/
int16_t Combat_Screen_TST_004(int16_t combat_attacker_player_idx, int16_t combat_defender_player_idx, int16_t troops[], int16_t troop_count, int16_t wx, int16_t wy, int16_t wp, int16_t * item_count, int16_t item_list[])
{
    int16_t hotkey_ESC_field = 0;
    int16_t leave_screen = 0;
    int16_t input_field_idx = 0;
    int16_t defender_unit_count = 0;
    int16_t itr = 0;

    // Set_Page_Off();
    // Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, ST_TRANSPARENT);
    // Reset_Window();
    // Clear_Fields();
    // Deactivate_Auto_Function();
    // Deactivate_Help_List();

    /*
        BEGIN:  
    */
    Clear_Fields();  // if not here, Toggle_Pages() does Draw_Visible_Fields() over the Fill()
    Set_Page_Off();
    Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, ST_TRANSPARENT);
    Toggle_Pages();
    _page_flip_effect = pfe_Default;

    // Allocate_Combat_Base_Blocks()

    // battlefield = (struct s_BATTLEFIELD *)Allocate_First_Block(_screen_seg, 348);  // 348 PR, 5568 B
    battlefield = (struct s_BATTLEFIELD *)Allocate_First_Block(_screen_seg, ((sizeof(struct s_BATTLEFIELD) + 15) / 16));
    
    // combat_grid_entities = (struct s_COMBAT_ENTITY *)Allocate_Next_Block(_screen_seg, 482);  // 482 PR, 7712 B
    /* HACK */  /* CLAUDE */  /* 482 paragraphs hold the OG's 257 30-byte entities (count > MAX_ENTITIES stops at 257); ReMoM's s_COMBAT_ENTITY is 40 bytes (int64_t union), so size the block for 257 of them */
    combat_grid_entities = (struct s_COMBAT_ENTITY *)Allocate_Next_Block(_screen_seg, ((((MAX_ENTITIES + 1) * sizeof(struct s_COMBAT_ENTITY)) / SZ_PARAGRAPH_B) + 1));

    // Load_Combat_Screen()

    battle_units = (struct s_BATTLE_UNIT *)Allocate_Next_Block(_screen_seg, 249);

    Mark_Block(_screen_seg);

    for(itr = 0; itr < MAX_BATTLE_UNIT_COUNT; itr++)
    {

        battle_unit_picts_seg[itr] = Allocate_Next_Block(_screen_seg, 55);  // 55 PR  880 B

    }
    
    Release_Block(_screen_seg);

    _combat_wx = wx;
    _combat_wy = wy;
    _combat_wp = wp;
    _combat_attacker_player = combat_attacker_player_idx;
    _combat_defender_player = combat_defender_player_idx;

    // Build_Battlefield() |-> Draw_Combat_Background()
    /*
        BEGIN:  Combat Screen Compose Background
    */
    Set_Page_Off();
    Reset_Window();
    /* ~== draw terrain picts */ Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, COMBAT_MAP_YMAX, ST_GRAY);
    Draw(0, 164, combat_background_bottom);
    Copy_Off_To_Back();
    /*
        END:  Combat Screen Compose Background
    */
    
    defender_unit_count = TST_Prepare_All_Battle_Units(troop_count, troops);

//     if(_combat_attacker_player == _current_player_idx)
//         Set_Cur_Unit_To(0);  /* first attacker battle_unit_idx */
//     else
//         Set_Cur_Unit_To((_combat_total_unit_count - defender_unit_count));  /* first defender battle_unit_idx */
    _active_battle_unit = ST_UNDEFINED;

    // Reset_Cycle_Palette_Color();
    // Draw_Palette(combat_background_bottom);
    // Refresh_Palette();
    // Cycle_Palette_Color(198, 0, 0, 0, 55, 0, 0, 8);
    // Set_Palette_Changes(0, 243);
    // Update_Glass_Remap_Colors();

    // Tactical_Combat_Draw();
    Combat_Screen_TST_004_Draw();
    Toggle_Pages_Effect();

    Assign_Auto_Function(Combat_Screen_TST_004_Draw, 1);

    leave_screen = ST_FALSE;

    while(leave_screen == ST_FALSE)
    {
        Mark_Time();

        Clear_Fields();

        // hotkey_ESC_field = Add_Hidden_Field(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, "", ST_UNDEFINED);
        /* CLAUDE */ hotkey_ESC_field = Add_Hidden_Field(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, str_empty_string__CMBTTST, ST_UNDEFINED);

        input_field_idx = Get_Input();

        if(input_field_idx == hotkey_ESC_field)
        {
            leave_screen = ST_TRUE;
        }

        if(leave_screen == ST_FALSE)
        {
            Combat_Screen_TST_004_Draw();
            Toggle_Pages_Effect();
            Release_Time(1);
        }

    }

    // Deactivate_Auto_Function();
    // Deactivate_Help_List();
    // Reset_Window();

    return ST_FALSE;  // attacker did not win

}

/*
    
*/
void Combat_Screen_TST_004_Draw(void)
{
    // Tactical_Combat_Draw()
    Set_Page_Off();

    // Draw_Combat_Map
    Copy_Back_To_Off();
    Set_Page_Off();
    Set_Window(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, 163);
    Reset_Window();

    // BEGIN:  Tactical_Combat_Draw()
    Make_Combat_Grid_Battle_Unit_Entities();
    Draw_Combat_Grid_Battle_Unit_Entities();
    Reset_Window();
    
}
