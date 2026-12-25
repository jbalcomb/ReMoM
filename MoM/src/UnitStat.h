/*
    Unit Statistics Window
    ~& Unit Figure

    WIZARDS.EXE
        ovr072
*/

#ifndef UNITSTAT_H
#define UNITSTAT_H



// WZD dseg:C176                                                 ¿ BEGIN:  ovr072  Unit View ?

// int16_t uv_combat;
// int16_t uv_hero;
// int16_t uv_fill_base;
extern SAMB_ptr unit_figure_seg;
// int16_t unitview_dn_button;
// int16_t unitview_up_button;
// int16_t unitview_dismiss_button;
// int16_t unitview_ok_button;
// int16_t unitview_full_screen;
// int16_t unitview_button_box;
// int16_t unitview_window;
extern int16_t uv_specials_list_index;
extern int16_t uv_multipage;
/* CLAUDE */ extern int16_t uv_hero;  /* Production_Screen clears it -- see the OGBUG note there */
extern int16_t uv_specials_list_count;
extern struct s_UV_List * uv_specials_list_array;
// int32_t uv_specials_fields_ability_flags[8];
// int16_t uv_item_desc_fields[3];
// int16_t uv_item_icon_fields[3];

// dseg:C1C0
extern int16_t uv_special_desc_fields[8];

// dseg:C1D0
extern int16_t uv_special_icon_fields[8];

extern SAMB_ptr UV_item_icon_pict_seg;
// int16_t uv_unit_idx;
// int16_t uv_view_type;  // enum e_VIEW_TYPE
// int16_t UV_y_start;
// int16_t UV_x_start;

// WZD dseg:C1E8                                                 ¿ END:  ovr072  Unit View ?





#ifdef __cplusplus
extern "C" {
#endif



/*
    WIZARDS.EXE  ovr072
*/

// WZD o072p01
void Combat_Unit_Statistics_Popup(int16_t x_start, int16_t y_start, int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t view_type, int16_t unit_idx);

// WZD o072p02
void Overland_Unit_Statistics_Popup(int16_t x_start, int16_t y_start, int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t view_type, int16_t unit_idx);

// WZD o072p03
void Unit_Statistics_Popup(int16_t x_start, int16_t y_start, int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t view_type, int16_t unit_idx);

// WZD o072p04
void Draw_Unit_Statistics_Popup(void);

// WZD o072p05
void Draw_Unit_Or_Building_Info(int16_t x_start, int16_t y_start, int16_t view_type, int16_t thing_idx, struct s_UV_List * specials_list, int16_t specials_count, SAMB_ptr item_icon_pict_seg);

// WZD o072p06
void Draw_Unit_Upkeep_Icons(int16_t xstart, int16_t ystart, int16_t unit_or_neg_type);

// WZD o072p07
void Draw_Unit_Stat_Icons(int16_t xstart, int16_t ystart, int16_t icon_idx, int16_t Attrib, int16_t row_length, int16_t Gold, int16_t Grey);

// WZD o072p08
void Draw_Unit_Hits_Icons(int16_t xstart, int16_t ystart, int16_t icon_idx, int16_t hits_total, int16_t hits_damaged, int16_t row_length, int16_t hits_bonus);

// WZD o072p09
void Get_Moves_Type_Icon(int16_t move_flags, int16_t * moves_icon_idx);

// WZD o072p10
void Draw_Specials_List_Page(int16_t xstart, int16_t ystart, struct s_UV_List * specials_list, int16_t specials_count, int16_t specials_item, SAMB_ptr item_icon_pict_seg);

// WZD o072p11
void Add_Specials_List_Fields(int16_t xstart, int16_t ystart, struct s_UV_List * effect_list, int16_t effect_count, int16_t effect_item);

// WZD o072p12
// USW_SetFXHelp()
void Set_Specials_List_Help(struct s_UV_List * specials_list, int16_t specials_count, int16_t specials_index);

// WZD o072p13
void Add_Specials_Arrow_Fields(int16_t xstart, int16_t ystart);

// WZD o072p14
void Clear_Specials_List_Fields(void);

// WZD o072p15
void Evaluate_Specials_List_Input(int16_t input_field_idx, int16_t * display_count);

// WZD o072p16
void Get_Melee_Type_Icon(int16_t melee_type, int16_t * icon_idx);

// WZD o072p17
void Get_Ranged_Type_Icon(int16_t ranged_type, int16_t * icon_idx);

// WZD o072p18
void Setup_Hire_Unit_View(int16_t unit_idx, int16_t specials_list_count);

// WZD o072p19
void Setup_Product_Unit_View(int16_t specials_count);



#ifdef __cplusplus
}
#endif


#endif  /* UNITSTAT_H */
