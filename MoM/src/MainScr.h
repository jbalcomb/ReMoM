#ifndef MAINSCR_H
#define MAINSCR_H


/*
    WIZARDS.EXE
    ovr057
    ovr058
    ovr061
    ovr062
    ovr063
    ovr064
    ovr095
    ovr097
*/

#include "../../MoX/src/MOX_TYPE.h"

#include "../../MoX/src/MOM_DEF.h"



// WZD dseg:2E12
extern int16_t DBG_Alt_A_State;
// WZD dseg:2E14
extern int16_t _given_chance_to_rename_home_city;



// WZD dseg:305E
extern int16_t unit_enchantment_animation_count;



// WZD dseg:3062
extern uint8_t enchantment_outline_colors[5][8][8];

// WZD  dseg:31AE
// char cnst_Moves[]  = "Moves:";



// WZD dseg:973E
extern int16_t _minimap_grid_field;
// WZD dseg:9740
extern int16_t _main_map_grid_field;

// WZD dseg:9742
// int16_t _minimap_grid_x;
extern int64_t _minimap_grid_x;
// WZD dseg:9744
// int16_t _minimap_grid_y;
extern int64_t _minimap_grid_y;

// WZD dseg:974E 
// int16_t _main_map_grid_x;
extern int64_t _main_map_grid_x;
// WZD dseg:9750 
// int16_t _main_map_grid_y;
extern int64_t _main_map_grid_y;





// WZD dseg:C03E                                                 BEGIN: Main_Screen

// WZD dseg:C03E
extern int16_t niu_overland_var_2;
// WZD dseg:C040
extern int16_t niu_overland_flag_4;
// WZD dseg:C042
extern int16_t _stack_selection_changed;
// WZD dseg:C044
extern int16_t _move_stack_hook_called;
// WZD dseg:C046
extern int16_t niu_map_screen_field_1;
// WZD dseg:C048
extern int16_t niu_map_screen_field_2;
// WZD dseg:C04A
extern int16_t niu_map_screen_field_3;
// WZD dseg:C04C
extern int16_t niu_map_screen_field_4;
// WZD dseg:9746
extern int16_t map_window_pixel_y;
// WZD dseg:9748
extern int16_t map_window_pixel_x;

// WZD dseg:C04E
extern int16_t special_action_flag;

// WZD dseg:C050
// int16_t _next_turn_button;

// WZD dseg:C052
extern int16_t g_unit_window_fields[MAX_STACK];

// WZD dseg:C064
extern int16_t niu_next_stack_has_goto;

// WZD dseg:C066
// int16_t _active_stack_path_length;



// WZD dseg:C072
extern int16_t _plane_button;



/*
                                        ¿ BEGIN: ovr052 Init_Terrain() ?
*/
// WZD dseg:CB5E                                                 ovr052

// WZD dseg:CB5E
extern SAMB_ptr node_warped_seg;                // ; reserved EMM header pointer for a single image

// WZD dseg:CB60
extern SAMB_ptr map_square_scratchpad_seg;              // alloc in Init_Terrain  // ; 70 * 16 = 1120 bytes


// WZD dseg:CB62
extern SAMB_ptr hunters_lodge_seg;                 // ; single-loaded image, called "hunter's lodge"

// WZD dseg:CB64
extern SAMB_ptr IMG_OVL_Nightshade;                // ; reserved EMM header pointer for a single image

// WZD dseg:CB66
extern SAMB_ptr IMG_OVL_WildGame;                  // ; reserved EMM header pointer for a single image

// WZD dseg:CB68
/* OGBUG: unused -- Init_Terrain() loads MAPBACK.LBX entry 87 ("mine") into it; nothing reads it */
extern SAMB_ptr mine_seg;

// WZD dseg:CB6A
extern SAMB_ptr IMG_OVL_Corruption;                        // ; reserved EMM header pointer for a single image

// WZD dseg:CB6C
/* OGBUG: unused -- Init_Terrain() loads MAPBACK.LBX entry 76 into it; nothing reads it */
extern SAMB_ptr mud_seg;

// WZD dseg:CB6E
/*
    load in Init_Terrain()
    MAPBACK.LBX  78-86
    SITES - coal, iron, silver, gold, gems, mithril, adamantium, quork, crysx
*/
extern SAMB_ptr mineral_site_segs[10];

// WZD dseg:CB80 00                                              db    0
// WZD dseg:CB81 00                                              db    0

// WZD dseg:CB82 
extern SAMB_ptr node_auras_seg[5];               // ; array of 5 reserved EMM header pointers for  ; 6 frame animations

// WZD dseg:CB8C 00                                              db    0
// WZD dseg:CB8D 00                                              db    0
// WZD dseg:CB8E
/* OGBUG: unused -- Init_Terrain() loads MAPBACK.LBX entry 88 ("lumber camp") into it; nothing reads it */
extern SAMB_ptr lumber_camp_seg;

// WZD dseg:CB90
extern SAMB_ptr node_warp_scratchpad_seg;                // ; used to save and manipulate the square graphics to ; display the warp node effect

// WZD dseg:CB92
extern SAMB_ptr _unit_colored_backgrounds_seg[6];    // load in Init_Terrain() ovr052

// WZD dseg:CB92                                                                                         ; DATA XREF: Init_Terrain+F3vw ...
// WZD dseg:CB92                                                                                         ; array of 6 reserved EMM header pointers
// WZD dseg:CB92                                                                                         ; (1 per banner color)
// WZD dseg:CB9E 00                                              db    0
// WZD dseg:CB9F 00                                              db    0

// WZD dseg:CBA0
extern SAMB_ptr eroads_seg[8];               // ; array of 8 reserved EMM header pointers  ; for 6 frame animations  ; clockwise 1-connection e.roads starting up
// WZD dseg:CBB0
extern SAMB_ptr eroad_lone_seg;             // ; reserved EMM header pointer for a 6 frame animation  ; no connection enchanted road
// WZD dseg:CBB0
extern SAMB_ptr roads_seg[8];                // ; array of 8 reserved EMM header pointers  ; clockwise 1-connection roads starting up
// WZD dseg:CBB2
extern SAMB_ptr road_lone_seg;              // ; reserved EMM header pointer for a single image  ; no connection normal road

// WZD dseg:CBC4
extern SAMB_ptr IMG_OVL_EZ_Cave;            // ; reserved EMM header pointer for a single image
// WZD dseg:CBC6
extern SAMB_ptr IMG_OVL_EZ_Dung;                   // ; reserved EMM header pointer for a single image
// WZD dseg:CBC8
extern SAMB_ptr IMG_OVL_EZ_ATmpl;                   // ; reserved EMM header pointer for a single image
// WZD dseg:CBCA
extern SAMB_ptr IMG_OVL_EZ_AKeep;                   // ; reserved EMM header pointer for a single image
// WZD dseg:CBCC
extern SAMB_ptr IMG_OVL_EZ_MLair;                   // ; reserved EMM header pointer for a single image
// WZD dseg:CBCE
extern SAMB_ptr IMG_OVL_EZ_Ruins;                   // ; reserved EMM header pointer for a single image
// WZD dseg:CBD0
extern SAMB_ptr IMG_OVL_EZ_FTmpl;                   // ; reserved EMM header pointer for a single image

// WZD dseg:CBD2 00 00                                           word_43672 dw 0

// WZD dseg:CBD4
extern SAMB_ptr tower_unowned_seg;                 // ; reserved EMM header pointer for a single image

// WZD dseg:CBD6
extern SAMB_ptr tower_owned_seg;                   // ; reserved EMM header pointer for a single image

// WZD dseg:CBD8
extern SAMB_ptr IMG_OVL_Walled_City;               // ; reserved EMM header pointer for a 5 frame image

// WZD dseg:CBDA
extern SAMB_ptr IMG_OVL_NoWall_City;               // ; reserved EMM header pointer for a 5 frame image

// WZD dseg:CBDC 00                                              db    0
// WZD dseg:CBDD 00                                              db    0
// WZD dseg:CBDE 00                                              db    0
// WZD dseg:CBDF 00                                              db    0
// WZD dseg:CBE0 00                                              db    0
// WZD dseg:CBE1 00                                              db    0
// WZD dseg:CBE2 00                                              db    0
// WZD dseg:CBE3 00                                              db    0
// WZD dseg:CBE4 00                                              db    0
// WZD dseg:CBE5 00                                              db    0
// WZD dseg:CBE6 00                                              db    0
// WZD dseg:CBE7 00                                              db    0
// WZD dseg:CBE8 00                                              unk_43688 db    0
// WZD dseg:CBE9 00                                              db    0
// WZD dseg:CBEA 00                                              db    0
// WZD dseg:CBEB 00                                              db    0
// WZD dseg:CBEC 00                                              unk_4368C db    0
// WZD dseg:CBED 00                                              db    0
// WZD dseg:CBEE 00                                              db    0
// WZD dseg:CBEF 00                                              db    0
// WZD dseg:CBF0 00                                              db    0
// WZD dseg:CBF1 00                                              db    0
// WZD dseg:CBF2 00                                              db    0
// WZD dseg:CBF3 00                                              db    0
// WZD dseg:CBF4 00                                              db    0
// WZD dseg:CBF5 00                                              db    0
// WZD dseg:CBF6 00                                              db    0
// WZD dseg:CBF7 00                                              db    0
// WZD dseg:CBF8 00                                              db    0
// WZD dseg:CBF9 00                                              db    0
// WZD dseg:CBFA 00                                              db    0
// WZD dseg:CBFB 00                                              db    0
// WZD dseg:CBFC 00                                              db    0
// WZD dseg:CBFD 00                                              db    0
// WZD dseg:CBFE 00                                              db    0
// WZD dseg:CBFF 00                                              db    0
// WZD dseg:CC00 00                                              db    0
// WZD dseg:CC01 00                                              db    0

// WZD dseg:CC02
extern SAMB_ptr unexplored_mask_seg[15];

// WZD dseg:CC1E 00                                              db    0
// WZD dseg:CC1F 00                                              db    0
// WZD dseg:CC20 00                                              db    0
// WZD dseg:CC21 00                                              db    0
// WZD dseg:CC22 00 00 00 00                                     terrain_lbx_001 dd 0                    ; DATA XREF: Init_Terrain+21vw ...
// WZD dseg:CC26 00 00                                           terrain_001_1 dw 0                      ; DATA XREF: Draw_Map_Terrain+C0vw ...
// WZD dseg:CC28 00 00                                           g_EmmHndl_TERRAIN dw 0                  ; DATA XREF: Init_Terrain:loc_4615Bvw ...
// WZD dseg:CC28                                                                                         ; EMM_Load_LBX handle
// WZD dseg:CC2A 00                                              db    0
// WZD dseg:CC2B 00                                              db    0
// WZD dseg:CC2C 00                                              db    0
// WZD dseg:CC2D 00                                              db    0
/*
                                        ¿ END: ovr052 Init_Terrain() ?
*/




#ifdef __cplusplus
extern "C" {
#endif
    /* C and Asm Function Prototypes */



/*
    WIZARDS.EXE  ovr067
*/
// WZD o067p01
void Draw_Maps(int16_t x, int16_t y, int16_t HTiles, int16_t VTiles, int16_t *MapX, int16_t *MapY, int16_t Plane, int16_t XPos, int16_t YPos, int16_t player_idx);
// WZD o067p02
void Legalize_Map_XY(void);
// WZD o067p05
void Set_Draw_Active_Stack_Never(void);
// WZD o067p08
void Set_Reduced_Map_Size(int16_t width, int16_t height);
// WZD o067p09
void Draw_Reduced_Map_Window(int16_t start_x, int16_t start_y, int16_t width, int16_t height);
// WZD o067p15
int16_t Square_Has_Passable_Tower(int16_t wx, int16_t wy);
/*
    WIZARDS.EXE  ovr068
*/
// WZD o068p03
void Get_Reduced_Map_Coords(int16_t * minimap_x, int16_t * minimap_y, int16_t mid_x, int16_t mid_y, int16_t minimap_width, int16_t minimap_height);
// WZD o068p09
void Draw_List_Reduced_Map(int16_t x, int16_t y, int16_t w, int16_t h, int16_t wp, int16_t wx, int16_t wy);
/*
    WIZARDS.EXE  ovr150
*/
// WZD o150p16
void Create_Reduced_Map_Picture(int16_t minimap_start_x, int16_t minimap_start_y, int16_t world_plane, byte_ptr minimap_pict_seg, int16_t minimap_width, int16_t minimap_height, int16_t mark_x, int16_t mark_y, int16_t mark_flag);



/*
    WIZARDS.EXE  ovr057

  Name, Start,  End, R, W, X, D, L, Align, Base,   Type,   Class, AD,   es,   ss,   ds,  fs,  gs
ovr057,  0000, 1C77, ?, ?, ?, ., L,  para, 4FB6, public, OVERLAY, 16, FFFF, FFFF, 36AA, N/A, N/A

0x0000
0x1C77

0x4FB6

0x36AA


; Segment type: Pure code
segment ovr057 para public 'OVERLAY' use16
assume cs:ovr057
assume es:nothing, ss:nothing, ds:dseg, fs:nothing, gs:nothing
; Attributes: bp-based frame
proc Main_Screen far
? 00042F20                 "Current offset in the input file"
? 0004FB60: Main_Screen    "Current location"


o57p01  Main_Screen()
o57p02  Add_Main_Map_Fields()
o57p03  Add_Unit_Action_Fields()
o57p04  Draw_Unit_Action_Buttons()
o57p05  Add_Game_Button_Fields()
o57p06  Draw_Game_Buttons()
o57p07  Add_Unit_Window_Fields()
o57p08  Draw_Main_Screen()
o57p09  Reset_Main_Map_Screen()
o57p10  ? Move_Active_Stack_By_Key() ? 

*/

/*
    WIZARDS.EXE  ovr057
*/
// WZD o057p01
void Main_Screen(void);

// WZD o057p02
void Add_Main_Map_Fields(void);

// WZD o057p03
void Add_Unit_Action_Fields(void);

// WZD o057p04
void Draw_Unit_Action_Buttons(void);

// WZD o057p05
void Add_Game_Button_Fields(void);

// WZD o057p06
void Draw_Game_Buttons(void);

// WZD o057p07
void Add_Unit_Window_Fields(void);

// WZD o057p08
void Draw_Main_Screen(void);

// WZD o057p09
void Reset_Main_Map_Screen(void);

// WZD o057p10
void Move_Active_Stack_By_Key(int16_t movement_direction);



/*
    WIZARDS.EXE  ovr058
*/

// WZD o058p01
void Draw_Unit_Window(int16_t start_x, int16_t start_y);

// WZD o058p02
void Set_Mouse_List_Default(void);

// WZD o058p03
void o058p03_empty_function(void);

// WZD o058p04
void Clear_Move_Stack_Hook_Called(void);

// WZD o058p05
void Update_Background_Music(void);

// WZD o058p06
int16_t Get_Background_Music(void);

// WZD o058p07
void Play_Background_Music(void);

// WZD o058p08
void Select_Stack_At_Unit(int16_t unit_idx);

// WZD o058p09
void Select_Stack_At_Summon(void);


/*
    WIZARDS.EXE  ovr062
*/

// WZD o062p01
int16_t o062p01_empty_function(int16_t player_idx);

// WZD o062p02
void Select_Unit_Stack(int16_t player_idx, int16_t * map_x, int16_t * map_y, int16_t map_plane, int16_t unit_x, int16_t unit_y);

// WZD o062p03
void Sort_Units_In_Stack(void);

// WZD o062p04
void Build_Unit_Stack(int16_t player_idx, int16_t world_plane, int16_t world_x, int16_t world_y);

// WZD o062p05
void Bring_Square_Into_View(int16_t * map_x, int16_t * map_y, int16_t wx, int16_t wy, int16_t wp);

// WZD o062p06
int16_t Scroll_Map_If_Square_On_Edge(int16_t *map_x, int16_t *map_y, int16_t unit_x, int16_t unit_y, int16_t map_width, int16_t map_height);

// WZD o062p07
int16_t o062p07_dead_function(int16_t troop_count, int16_t troops[]);

// WZD o062p08
void Set_Stack_Action(int16_t player_idx, int16_t * map_x, int16_t * map_y, int16_t * map_p, int16_t action, int16_t destination_x, int16_t destination_y);

// WZD o062p09
int16_t Teleport_Through_Earth_Gate(int16_t wx, int16_t wy, int16_t wp);

// WZD o062p10
void Map_Unit_Statistics_Popup(int16_t unit_idx, int16_t x1, int16_t y1, int16_t x2, int16_t y2);



/*
    WIZARDS.EXE  ovr063
*/
// WZD o063p01
void Draw_Reserves_Window(void);

// WZD o063p02
void Draw_Main_Map_Windows(int16_t * map_x, int16_t * map_y, int16_t map_plane, int16_t x_pos, int16_t y_pos, int16_t player_idx);

// WZD o063p03
void Draw_Unit_Enchantment_Outline(int16_t unit_idx);

// WZD o063p04
void Cycle_Unit_Enchantment_Animation(void);

// WZD o063p05
void Draw_Unit_Picture(int16_t x, int16_t y, int16_t unit_idx, int16_t flag);

// WZD o063p06
void Draw_Unit_Status_Figure(int16_t x, int16_t y, int16_t unit_idx, int16_t flag);

// WZD o063p07
void Draw_Unit_Attributes(int16_t x, int16_t y, int16_t unit_idx);

// WZD o063p08
void Draw_Movement_Bar(void);

// WZD o063p09
void Draw_Movement_Mode_Icons(int16_t x, int16_t y, int16_t unit_idx);

// WZD o063p10
int16_t Stack_Has_Planar_Travel(void);

// WZD o063p11
int16_t Stack_Is_On_Astral_Gate(void);

// WZD o063p12
int16_t Active_Stack_Moves(void);

// WZD o063p13
int16_t Stack_Moves(void);

// WZD o063p14
int16_t Square_Has_City_2(int16_t wx, int16_t wy, int16_t wp);

// WZD o063p15
int16_t Planar_Seal_Is_Active(void);



/*
    WIZARDS.EXE  ovr064
*/

// WZD o064p01
void Allocate_Reduced_Map_2(void);

// WZD o064p02
void Allocate_Reduced_Map(void);

// WZD o064p03
void Update_Reduced_Map_Picture(void);

// WZD o064p04
void Draw_Summary_Window(void);

// WZD o064p05
void Draw_Next_Turn_Button(void);

// WZD o064p06
void Disable_Income_Warning(void);

// WZD o064p07
void Enable_Income_Warning(void);

// WZD o064p08
void Draw_Locked_Unit_Action_Buttons(void);

// WZD o064p09
void Get_Unit_Window_Picture_XY(int16_t stack_idx, int16_t * x1, int16_t * y1, int16_t * x2, int16_t * y2);

// WZD o064p10
void Set_Active_Stack_Movement_Path(int16_t unit_idx);

// WZD o064p11
void Draw_Active_Stack_Movement_Path(int16_t path_length, int8_t movepath_x_array[], int8_t movepath_y_array[]);



/*
    WIZARDS.EXE  ovr095
*/

// WZD o095p01
int16_t Move_Units(int16_t player_idx, int16_t destination_x, int16_t destination_y, int16_t path_type, int16_t * map_x, int16_t * map_y, int16_t map_p, int16_t troop_count, int16_t troops[]);

// WZD o095p02
void Draw_Unit_Movement(int16_t player_idx, int16_t map_p, int16_t movepath_length, int16_t * map_x, int16_t * map_y, int16_t unit_array[], int16_t unit_array_count);

// WZD o095p03
int16_t Contact_Players_In_Scouting_Range(int16_t player_idx, int16_t wx, int16_t wy, int16_t wp, int16_t scout_range);

// WZD o095p04
void Update_Move_Path_Map(int8_t * ptr_movepath_cost_map_moves2, int16_t boatrider_count, int16_t troop_count, int16_t wp, int16_t player_idx, int16_t dst_wx, int16_t dst_wy, int16_t src_wx, int16_t src_wy);

// WZD o095p05
int16_t Get_Boat_Riders(int16_t troop_count, int16_t troops[], int16_t boatriders[]);

// WZD o095p06
void Fix_Patrol_On_Boats(int16_t troop_count, int16_t troops[]);



/*
    WIZARDS.EXE  ovr097
*/

// WZD o097p01
void Evaluate_Move_Path(int16_t player_idx, int8_t mvpth_x[], int8_t mvpth_y[], int16_t wp, int8_t mvpth_c[], int16_t moves2, int16_t * atackee_idx, int16_t * attack_flag, int16_t * path_length, int16_t * Cmplt, int16_t troops[], int16_t troop_count);

// WZD o097p02
// sub_7E597()
int16_t Other_Player_City_At_Square(int16_t wx, int16_t wy, int16_t wp, int16_t player_idx);  /* CLAUDE */

// WZD o097p03
int16_t Square_Has_City(int16_t wx, int16_t wy, int16_t wp);

// WZD o097p04
int16_t Army_Moves2(int16_t troops[], int16_t troops_count);

// WZD o097p05
int16_t Stack_Blocked_By_Spell_Ward(int16_t city_idx, int16_t * troop_count, int16_t * troops);

// WZD o097p06
int16_t City_Spell_Ward_Check(int16_t city_idx, int16_t * troop_count, int16_t troops[], int16_t * niu_troop_count, int16_t niu_troops[]);

// WZD o097p07
// OVL_SpellWardError()
void Show_Spell_Ward_Message(void);  /* CLAUDE */

// WZD o097p08
void Print_Moves_String(int16_t x_start, int16_t y_start, int16_t moves2, int16_t right_align_flag);



void Main_Screen_Draw_Debug_Information(void);



#ifdef __cplusplus
}
#endif



#endif  /* MAINSCR_H */