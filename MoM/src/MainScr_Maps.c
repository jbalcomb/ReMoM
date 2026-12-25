/*
    WIZARDS.EXE
        ovr067
        ovr068
        ovr150
*/
/*

// WZD o068p09
void Draw_List_Reduced_Map(int16_t x, int16_t y, int16_t w, int16_t h, int16_t wp, int16_t wx, int16_t wy)

// WZD o150p16
// "Reduced Map"/"World Window"
void Create_Reduced_Map_Picture(int16_t minimap_start_x, int16_t minimap_start_y, int16_t wp, byte_ptr minimap_pict_seg, int16_t minimap_width, int16_t minimap_height, int16_t mark_x, int16_t mark_y, int16_t mark_flag)

*/

#include "../../STU/src/STU_DBG.h"
#include "../../STU/src/STU_GARB.h"

#include "../../MoX/src/capture.h"
#include "../../MoX/src/EMS/EMS.h"  /* Fast_Map_EMM_Frame(), EMS_PFBA */
#include "../../MoX/src/Fonts.h"
#include "../../MoX/src/Graphics.h"
#include "../../MoX/src/MOX_BITS.h"
#include "../../MoX/src/MOX_DEF.h"
#include "../../MoX/src/FLIC_Draw.h"
#include "../../MoX/src/MOX_DAT.h"  /* _players[] */
#include "../../MoX/src/MOX_SET.h"  /* magic_set */
#include "../../MoX/src/MOX_T4.h"
#include "../../MoX/src/random.h"

#include "AIDUDES.h"  /* Map_Landmass_Data() */
#include "Explore.h"
#include "Integrity_Check.h"  /* Integrity_Terrain_Square_Is_Valid(), Integrity_Report_Refused_Squares() */
#include "MainScr.h"
#include "MOM_SCR.h"
#include "SCastScr.h"  /* Get_Square_Draw_Coords() */
#include "Terrain.h"
#include "TerrType.h"
#include "UnitMove.h"
#include "UNITTYPE.h"

#include <assert.h>
#include <string.h>

#include "MainScr_Maps.h"



// WZD dseg:3278                                                 BEGIN:  ovr068 - Initialized Data

// WZD dseg:3278
/*

SCT_BottomLeft   0x01  00000001
SCT_TopLeft      0x02  00000010
SCT_TopRight     0x04  00000100
SCT_BottomRight  0x08  00001000

*/
uint8_t NoSide_Explores[] =
{
    SCT_BottomLeft               | SCT_TopRight,
    SCT_BottomLeft | SCT_TopLeft | SCT_TopRight,
                     SCT_TopLeft                 | SCT_BottomRight,
    SCT_BottomLeft | SCT_TopLeft                 | SCT_BottomRight,
    SCT_BottomLeft               | SCT_TopRight | SCT_BottomRight,
                     SCT_TopLeft | SCT_TopRight | SCT_BottomRight
};
// WZD dseg:3278                                                 END:  ovr068 - Initialized Data



// WZD dseg:6FF4                                                 BEGIN: ovr150

// WZD dseg:6FF4
int16_t terrain_anim_ctr = 0;
// WZD dseg:6FF6
int16_t road_anim_ctr = 0;
// WZD dseg:6FF8
int16_t node_anim_ctr = 0;
// WZD dseg:6FFA db    0
// WZD dseg:6FFB db    0

// WZD dseg:6FFC
int16_t map_anim_cycle = 0;
// WZD dseg:6FFE
int16_t map_draw_prev_x = ST_UNDEFINED;
// WZD dseg:7000
int16_t map_draw_prev_y = ST_UNDEFINED;
// WZD dseg:7002
int16_t map_draw_sustain = 2;

// WZD dseg:7002                                                 END: ovr150

// WZD dseg:7004                                                 ovr057
// WZD dseg:7004                                                 ovr150
// WZD dseg:7004
int16_t dbg_show_square_info = ST_FALSE;

// WZD dseg:7006 00                                              db    0
// WZD dseg:7007 00                                              db    0
// WZD dseg:7008 00                                              db    0
// WZD dseg:7009 00                                              db    0

// WZD dseg:700A                                                 BEGIN: Draw_Minimap()
// WZD dseg:700A
uint8_t minimap_banner_colors[NUM_BANNER_COLORS] = {
    BANNER_COLOR_BLUE_171, 
    BANNER_COLOR_GREEN_216,
    BANNER_COLOR_PURPLE_205,
    BANNER_COLOR_RED_201,
    BANNER_COLOR_YELLOW_210,
    BANNER_COLOR_BROWN_050
};
// WZD dseg:7010
uint8_t minimap_neutral_color = NEUTRAL_PLAYER_BANNER_COLOR;
// END: Draw_Minimap()

// WZD dseg:7011
/* OGBUG  the readers draw each byte minus 1 (Draw_Map_Cities(), Draw_Map_Cities_In_Map_Window()), so only the purple row comes out as a clean ramp; blue, green, red and yellow get a wrong first shade */
/* OGBUG: unused -- no player has banner_id 5 or 6 here: neutral cities are remapped to NEUTRAL_CITY_REMAP_COLOR_BASE instead */
uint8_t city_banner_remap_colors[] = {
    [bc_Blue   * NUM_BANNER_REMAP_COLORS] =  96,  97,  98,  99, 100,   // BANNER_COLOR_BLUE_096
    [bc_Green  * NUM_BANNER_REMAP_COLORS] =  72,  73,  74,  75,  76,   // BANNER_COLOR_GREEN_072
    [bc_Purple * NUM_BANNER_REMAP_COLORS] = 205, 206, 207, 208, 209,   // BANNER_COLOR_PURPLE_205
    [bc_Red    * NUM_BANNER_REMAP_COLORS] = 201, 165, 203, 166,  45,   // BANNER_COLOR_RED_201
    [bc_Yellow * NUM_BANNER_REMAP_COLORS] = 209, 210, 211, 212, 213,   // BANNER_COLOR_YELLOW_209
    [bc_Brown  * NUM_BANNER_REMAP_COLORS] =  29,  29,  28,  28,  27,
                                             29,  29,  28,  28,  27
};

// WZD dseg:7034
int8_t m_node_warp_shear_array[20] = {0};              // ; 20 bytes randomized between -1, 0, or +1
// WZD dseg:7048
uint32_t warp_node_seed_save = 0xF9F9B;  /* 0F9F9Bh  1023899d  11111001111110011011b */

// WZD dseg:704A                                                 ? END:  ovr150 ?



// MoM_Data  // WZD dseg:974A
// MoM_Data  int16_t _prev_world_y;
// MoM_Data  // WZD dseg:974C
// MoM_Data  int16_t _prev_world_x;

// NIU?  // WZD dseg:9746
// NIU?  int16_t map_window_pixel_y;
// NIU?  // ; would be the top Y pixel position if the map was direct copied from another part of the VGA memory as it stands, it's repurposable
// NIU?  // set to 0 in GAME_Overland_Init()
// NIU?  // WZD dseg:9748
// NIU?  int16_t map_window_pixel_x;
// NIU?  // ; would be the left X pixel position if the map was direct copied from another part of the VGA memory as it stands, it's repurposable
// NIU?  // set to 0 in GAME_Overland_Init()


// WZD dseg:9CA8
// SAMB_ptr m_terrain_lbx_002;  // 2 * 762 color map indecies, by terrain type, for minimap
/* moved to MOM_DAT.c (WZD dseg:9CA8) as terrain_minimap_colors */



//                                          ¿ BEGIN: ~ Reduced/World Map  - Uninitialized Data ?

// WZD dseg:C11C
int16_t minimap_height;
int16_t reduced_map_height;

// WZD dseg:C11E
int16_t minimap_width;
int16_t reduced_map_width;

// WZD dseg:C120
int16_t minimap_y;
int16_t reduced_map_y;

// WZD dseg:C122
int16_t minimap_x;
int16_t reduced_map_x;

// WZD dseg:C124 00 00                                           dw 0

// WZD dseg:C126
int16_t reduced_map_mark_cycle;

//                                          ¿ END: ~ Reduced/World Map  - Uninitialized Data ?





// WZD dseg:CC22
/*
¿ "Terrain Type Record [Data]" ?
TERRAIN.LBX, 001
3048 bytes, 1524 values, 762 terain types
2-byte, unsigned
1 bit value for {F,T} terrain is animated
7 bit value for index of EMM Logical Page
8 bit value for index of picture record in EMM Page Frame

00 02
...
80 14
...
...
...
A4 3F
...
27 62
*/
uint16_t * m_terrain_lbx_001;
// WZD dseg:CC26
byte_ptr m_terrain_001_1;
// WZD dseg:CC28
SAMB_ptr EmmHndl_TERRAIN;





/*
    WIZARDS.EXE  ovr067
*/

// WZD o067p01
/*

screen x,y                   0,20
map w,h                     12,10
(current) map x,y           _map_x,y
(current) plane             _map_plane
target x,y                  _prev_world_x,y
player idx                  _current_player_idx

    Draw_Main_Screen() |-> Draw_Main_Map_Windows(&_map_x, &_map_y, _map_plane, _prev_world_x, _prev_world_y, _current_player_idx);



; draws the visible sections of the overland into the
; current draw segment, and the minimap into the
; Minimap_IMG_Seg allocation, according to the passed
; parameters:
;   x/y - main display pixel coordinates
;   H/map_height - horizontal/vertical map size, in squares
;   XPos/YPos/Plane - top left map coordinates, in squares, of world
;   MapX@/MapY@ - return values to set
; resets the draw window after finishing
*/
// void Draw_Maps(int16_t x, int16_t y, int16_t map_width, int16_t map_height, int16_t * map_xpos, int16_t * map_ypos, int16_t map_plane, int16_t xpos, int16_t ypos, int16_t player_idx)
void Draw_Maps(int16_t screen_x, int16_t screen_y, int16_t map_width, int16_t map_height, int16_t * map_x, int16_t * map_y, int16_t map_plane, int16_t xpos, int16_t ypos, int16_t player_idx)
{
    int16_t l_map_x;
    int16_t l_map_y;
    int16_t map_moved_flag;
    int16_t shift_right_flag;
    int16_t half_swap_flag;

    // CANT  assert(*map_x >= WORLD_XMIN && *map_x <= WORLD_XMAX);  /*  0 & 59 */
    assert(*map_x >= WORLD_XMIN && *map_x <= WORLD_WIDTH);  /*  0 & 60 */
    assert(*map_y >= WORLD_YMIN && *map_y <= WORLD_YMAX);  /*  0 & 39 */

    l_map_x = *map_x;
    l_map_y = *map_y;


    /*
        BEGIN: Map-Moved!!
    */
    map_moved_flag = ST_FALSE;

    if(xpos != l_map_x)
    {
        map_moved_flag = ST_TRUE;
        shift_right_flag = ST_FALSE;
        half_swap_flag = ST_FALSE;

        if(xpos < l_map_x) { shift_right_flag = ST_FALSE; }
        else { shift_right_flag = ST_TRUE; }

        if(xpos > 50 && l_map_x < 20)
        {
            shift_right_flag = ST_FALSE;
            half_swap_flag = ST_TRUE;
        }
        if(l_map_x > 50 && xpos < 20)
        {
            shift_right_flag = ST_TRUE;
            half_swap_flag = ST_TRUE;
        }


        if(shift_right_flag == ST_FALSE)
        {
            map_window_pixel_x -= SQUARE_WIDTH;
            l_map_x--;
            if(l_map_x < 0)
            {
                l_map_x = WORLD_WIDTH - 1;  // ? MoO2 _MAP_MAX_X ?
                map_window_pixel_x = (l_map_x * SQUARE_WIDTH);
            }
            if(half_swap_flag == ST_FALSE && l_map_x < xpos)
            {
                l_map_x = xpos;
                map_window_pixel_x = (l_map_x * SQUARE_WIDTH);
            }
        }
        else
        {
            map_window_pixel_x += SQUARE_WIDTH;
            l_map_x++;
            if(l_map_x == WORLD_WIDTH)
            {
                l_map_x = 0;
                map_window_pixel_x = 0;
            }
            if(half_swap_flag == ST_FALSE && l_map_x > xpos)
            {
                l_map_x = xpos;
                map_window_pixel_x = (l_map_x * SQUARE_WIDTH);
            }
        }
    }

    if(ypos != l_map_y)
    {
        map_moved_flag = ST_TRUE;

        if(ypos < l_map_y)
        {
            map_window_pixel_y -= SQUARE_HEIGHT;
            l_map_y--;
            if(l_map_y < ypos) { l_map_y = ypos; }
        }
        else
        {
            map_window_pixel_y += SQUARE_HEIGHT;
            l_map_y++;
            if(l_map_y > ypos) { l_map_y = ypos; }
        }
    }

    if(map_moved_flag == ST_TRUE)
    {
        Set_Unit_Draw_Priority();
        Reset_Stack_Draw_Priority();
        Build_Map_Entities(l_map_x, l_map_y, map_plane);

        if(player_idx == _current_player_idx)
        {
            _map_x = l_map_x;
            _map_y = l_map_y;
        }
    }
    /*
        END: Map-Moved!!
    */

    Get_Reduced_Map_Coords(&minimap_x, &minimap_y, ((l_map_x + (MAP_WIDTH/2)) % WORLD_WIDTH), (l_map_y + (MAP_HEIGHT/2)), minimap_width, minimap_height);

    Create_Reduced_Map_Picture(minimap_x, minimap_y, map_plane, _reduced_map_seg, minimap_width, minimap_height, 0, 0, 0);  // mark_x = 0, mark_y = 0, mark_flag = 0

    Draw_Map_Window(screen_x, screen_y, map_width, map_height, l_map_x, l_map_y, map_plane);

    if(map_moved_flag == ST_FALSE)
    {
        assert(*map_x >= WORLD_XMIN && *map_x <= WORLD_XMAX);
        assert(*map_y >= WORLD_YMIN && *map_y <= WORLD_YMAX);
        Draw_Active_Stack(*map_x, *map_y, map_plane);
    }

    Redraw_Map_Unexplored_Area(screen_x, screen_y, map_width, map_height, l_map_x, l_map_y, map_plane);

    Reset_Window();

    *map_x = l_map_x;
    *map_y = l_map_y;

}

// WZD o067p02
/* keeps the map window's scroll target in the world: _prev_world_y clamped to 0 .. WORLD_HEIGHT - MAP_HEIGHT, _prev_world_x wrapped to 0 .. 59; and _map_x set to 60 when a scroll from column 0 will wrap */
void Legalize_Map_XY(void)
{
    // bind Y on the bottom
    if(_prev_world_y + MAP_HEIGHT >= WORLD_HEIGHT) { _prev_world_y = WORLD_HEIGHT - MAP_HEIGHT; }

    // wrap X around to the right
    if(_prev_world_x >= WORLD_WIDTH) { _prev_world_x = _prev_world_x - WORLD_WIDTH; }

    // wrap X around to the left
    if(_prev_world_x < 0) { _prev_world_x = _prev_world_x + WORLD_WIDTH; }

    // bind Y on the top
    if(_prev_world_y < 0) { _prev_world_y = 0; }

    assert(_prev_world_x >= WORLD_XMIN && _prev_world_x <= WORLD_XMAX);  /*  0 & 59 */
    assert(_prev_world_y >= WORLD_YMIN && _prev_world_y <= WORLD_YMAX);  /*  0 & 59 */

    // ¿ reorient X if scroll will wrap ?
    if(_map_x == 0 && _prev_world_x > 49) { _map_x = WORLD_WIDTH; }

}


// WZD o067p03
/*
    OGBUG: dead code -- no caller (only the NX_ jump stub in stub067 points at it)
*/
void o067p03_dead_function(int16_t value)
{
    int16_t local_value;
    local_value = value;  /* OGBUG: dead store -- nothing reads local_value */
}


// WZD o067p04
void Set_Draw_Active_Stack_Always(void)
{
    draw_active_stack_flag = -1;
}


// WZD o067p05
void Set_Draw_Active_Stack_Never(void)
{
    draw_active_stack_flag = -2;
}

// WZD o067p06
// Reset_Active_Stack_Draw
void Reset_Draw_Active_Stack(void)
{
    if((all_units_moved == ST_FALSE) && (_unit_stack_count > 0))
    {

        draw_active_stack_flag = 0;

    }

    Reset_Map_Draw();

}

// WZD o067p07
/*
draws the first active unit of the active stack on its square of the movement map, unless stack drawing is off (draw_active_stack_flag -2) or the stack is on the other plane and
not in a tower; with draw-cycling (0..7) it draws on counts 4 to 7, so the stack blinks; it also redraws the reduced map, marking the stack's square
with always draw (draw_active_stack_flag -1), the test for another entity on the square reads outside entities_on_movement_map[] (the OGBUG at that test), so whether the stack is
drawn depends on whatever word the index lands on
*/
void Draw_Active_Stack(int16_t mmap_xw, int16_t mmap_yw, int16_t wp)
{
    int16_t in_view = 0;
    int16_t first_active_unit_stack_idx = 0;
    int16_t unit_xw = 0;
    int16_t unit_yw = 0;
    int16_t unit_idx = 0;
    int16_t itr_unit_stack = 0;

    assert(mmap_xw >= WORLD_XMIN && mmap_xw <= WORLD_XMAX);  /*  0 & 59 */
    assert(mmap_yw >= WORLD_YMIN && mmap_yw <= WORLD_YMAX);  /*  0 & 39 */

    if(draw_active_stack_flag != -2)  /* -2: never draw*/
    {
        if((_UNITS[_unit_stack[0].unit_idx].owner_idx != ST_UNDEFINED))
        {
            unit_idx = _unit_stack[0].unit_idx;
            if( (_UNITS[_unit_stack[0].unit_idx].wp == wp) || (_UNITS[_unit_stack[0].unit_idx].in_tower == ST_TRUE) )
            {
                unit_xw = _UNITS[unit_idx].wx;
                unit_yw = _UNITS[unit_idx].wy;
                in_view = Get_Square_Draw_Coords(mmap_xw, mmap_yw, &unit_xw, &unit_yw);

                // not never, not always, so must be set for draw-cycling, so increment the cycle
                if(draw_active_stack_flag != -1)  /* -1: always draw */
                {
                    draw_active_stack_flag = ((draw_active_stack_flag + 1) % 8);
                }

                if((draw_active_stack_flag == -1) || (draw_active_stack_flag > 3))  /* always draw OR draw if counter is {4,5,6,7} */
                {
                    /* always draw: only when the square holds no other entity; draw-cycling: always */
                    /* OGBUG  Get_Square_Draw_Coords() overwrote unit_xw / unit_yw with screen pixels, so this index is far outside entities_on_movement_map[] (12x10) and the always-draw test reads garbage */
                    // if(((draw_active_stack_flag == -1) && (entities_on_movement_map[(((unit_yw - mmap_yw) * MAP_WIDTH) + unit_xw)] == ST_UNDEFINED)) || (draw_active_stack_flag != -1))
                    /* HACK */  if(((draw_active_stack_flag == ST_UNDEFINED) && (Stack_Garbage() == ST_UNDEFINED)) || (draw_active_stack_flag != ST_UNDEFINED))
                    {

                        if(in_view == ST_TRUE)
                        {
                            first_active_unit_stack_idx = 0;
                            for(itr_unit_stack = 0; itr_unit_stack < _unit_stack_count; itr_unit_stack++)
                            {
                                if(_unit_stack[itr_unit_stack].active == ST_TRUE)
                                {
                                    first_active_unit_stack_idx = itr_unit_stack;
                                    break;
                                }
                            }
                            unit_idx = _unit_stack[first_active_unit_stack_idx].unit_idx;
                            Draw_Unit_Picture(unit_xw, unit_yw, unit_idx, 2);  /* 2: owner's banner-color background, no status letter */
                        }

                        unit_idx = _unit_stack[0].unit_idx;
                        // Draw_Minimap(minimap_x, minimap_y, wp, _reduced_map_seg, minimap_width, minimap_height, _UNITS[unit_idx].wx, _UNITS[unit_idx].wy, ST_TRUE);
                        Create_Reduced_Map_Picture(minimap_x, minimap_y, wp, _reduced_map_seg, minimap_width, minimap_height, _UNITS[unit_idx].wx, _UNITS[unit_idx].wy, ST_TRUE);

                    }
                }
            }
        }
    }

}

// WZD o067p08
void Set_Reduced_Map_Size(int16_t width, int16_t height)
{
    minimap_width = width;
    minimap_height = height;
}


// WZD o067p09
// "Reduced Map"/"World Window"
// void Draw_Minimap_Window(int16_t start_x, int16_t start_y, int16_t width, int16_t height)
void Draw_Reduced_Map_Window(int16_t start_x, int16_t start_y, int16_t width, int16_t height)
{
    int16_t color;
    int16_t line_x;
    int16_t line_y;

    color = REDUCED_MAP_BOX_COLOR;  // 0Dh  13d  Light Magenta / Bright Magenta

    Reset_Window();

    Draw_Bitmap_Sprite(start_x, start_y, _reduced_map_seg);

    line_x = width / 2;
    line_y = height / 2;
    line_x = line_x - (MAP_WIDTH  / 2);
    line_y = line_y - (MAP_HEIGHT / 2);
    line_x = line_x + start_x;
    line_y = line_y + start_y;

    Line(line_x - 1            , line_y - 1         , line_x + 1            , line_y - 1             , (uint8_t)color);  // top left
    Line(line_x - 1            , line_y - 1         , line_x - 1            , line_y + 1             , (uint8_t)color);  // left upper
    Line(line_x + MAP_WIDTH - 2, line_y - 1         , line_x + MAP_WIDTH    , line_y - 1             , (uint8_t)color);  // top right
    Line(line_x + MAP_WIDTH    , line_y - 1         , line_x + MAP_WIDTH    , line_y + 1             , (uint8_t)color);  // upper right
    Line(line_x - 1            , line_y + MAP_HEIGHT, line_x - 1            , line_y + MAP_HEIGHT - 2, (uint8_t)color);  // left lower
    Line(line_x - 1            , line_y + MAP_HEIGHT, line_x + 1            , line_y + MAP_HEIGHT    , (uint8_t)color);  // bottom left
    Line(line_x + MAP_WIDTH    , line_y + MAP_HEIGHT, line_x + MAP_WIDTH    , line_y + MAP_HEIGHT - 2, (uint8_t)color);  // right lower
    Line(line_x + MAP_WIDTH    , line_y + MAP_HEIGHT, line_x + MAP_WIDTH - 2, line_y + MAP_HEIGHT    , (uint8_t)color);  // bottom right

}


// WZD o067p10
void Build_Map_Entities(int16_t wx, int16_t wy, int16_t wp)
{
    int16_t city_in_view;
    int16_t entity_owner_idx;
    int16_t entity_wy;
    int16_t entity_wx;
    int16_t entity_wp;
    int16_t square_is_explored;
    int16_t square_is_scouted;
    int16_t itr_map_x;
    int16_t itr_map_y;
    int16_t itr_units;
    int16_t itr_cities;
    int16_t entity_mx;  // DNE in Dasm
    int16_t entity_my;  // DNE in Dasm
    int16_t prior_entity_idx;  // used to check if a Unit has already been placed

    city_in_view = ST_FALSE;
    entity_wy = 0;
    entity_wx = 0;


    for(itr_map_y = 0; itr_map_y < MAP_HEIGHT; itr_map_y++)
    {
        for(itr_map_x = 0; itr_map_x < MAP_WIDTH; itr_map_x++)
        {
            entities_on_movement_map[(itr_map_y * MAP_WIDTH) + itr_map_x] = ST_UNDEFINED;
        }
    }

    for(itr_units = 0; itr_units < _units; itr_units++)
    {
        entity_owner_idx = _UNITS[itr_units].owner_idx;
        entity_wx = _UNITS[itr_units].wx;
        entity_wy = _UNITS[itr_units].wy;
        entity_wp = _UNITS[itr_units].wp;
        square_is_scouted = Square_Is_Scouted(entity_wx, entity_wy, wp);

        if(entity_owner_idx != ST_UNDEFINED)
        {
            if(square_is_scouted == ST_TRUE)
            {
                if( (_UNITS[itr_units].wp == wp) || (_UNITS[itr_units].in_tower == ST_TRUE) )
                {
                    if( (entity_wy >= wy) && (entity_wy < wy + MAP_HEIGHT) )
                    {
                        if(
                             ((entity_wx >= wx) && (entity_wx < wx + MAP_WIDTH)) ||
                             ((entity_wx + WORLD_WIDTH >= wx) && (entity_wx + WORLD_WIDTH < wx + MAP_WIDTH))
                        )
                        {
                            if((entity_wx + WORLD_WIDTH >= wx) && (entity_wx + WORLD_WIDTH < wx + MAP_WIDTH))
                            {
                                entity_wx = (entity_wx + WORLD_WIDTH);
                            }
                            entity_mx = (entity_wx - wx);
                            entity_my = (entity_wy - wy);
                            prior_entity_idx = GET_MAP_ENTITY(entity_mx,entity_my);
                            /*
                                Add UNIT to entities_on_movement_map[]
                            */
                            if(prior_entity_idx != ST_UNDEFINED)
                            {
                                if(_UNITS[itr_units].Draw_Priority > _UNITS[prior_entity_idx].Draw_Priority)
                                {
                                    // Add UNIT to entities_on_movement_map[]
                                    SET_MAP_ENTITY(entity_mx, entity_my, itr_units);
                                }
                            }
                            else
                            {
                                if(_UNITS[itr_units].Draw_Priority > 0)
                                {
                                    // Add UNIT to entities_on_movement_map[]
                                    SET_MAP_ENTITY(entity_mx, entity_my, itr_units);
                                }
                                else
                                {
                                    if( (_UNITS[itr_units].Draw_Priority == 0) && (draw_active_stack_flag == -1) )  /* ALWAYS draw active stack */
                                    {
                                        // Add UNIT to entities_on_movement_map[]
                                        SET_MAP_ENTITY(entity_mx, entity_my, itr_units);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    for(itr_cities = 0; itr_cities < _cities; itr_cities++)
    {
        entity_wx = _CITIES[itr_cities].wx;
        entity_wy = _CITIES[itr_cities].wy;
        entity_wp = _CITIES[itr_cities].wp;
        square_is_explored = GET_SQUARE_EXPLORED(entity_wx, entity_wy, entity_wp);
        if(((entity_wp == wp) || (entity_wp == 2)) && (square_is_explored != ST_FALSE))
        {
            entity_wy = _CITIES[itr_cities].wy;
            if((entity_wy >= wy) && (entity_wy < wy + MAP_HEIGHT))
            {
                city_in_view = ST_FALSE;
                entity_my = (entity_wy - wy);
                entity_wx = _CITIES[itr_cities].wx;
                if(
                    ( (entity_wx >= wx) && (entity_wx < wx + MAP_WIDTH) ) ||
                    ( (entity_wx + WORLD_WIDTH >= wx) && (entity_wx + WORLD_WIDTH < wx + MAP_WIDTH) )
                )
                {
                    if( (entity_wx + WORLD_WIDTH >= wx) && (entity_wx + WORLD_WIDTH < wx + MAP_WIDTH) ) { entity_wx = (entity_wx + WORLD_WIDTH); }
                    entity_mx = (entity_wx - wx);
                    city_in_view = ST_TRUE;
                }
                if(city_in_view == ST_TRUE) { SET_MAP_ENTITY(entity_mx, entity_my, (itr_cities + MAX_UNIT_COUNT)); }
            }
        }
    }
}


// WZD o067p11
void Add_Nodes_To_Map_Entities(int16_t wx, int16_t wy, int16_t wp)
{
    int16_t var_4 = 0;
    int16_t node_wy = 0;
    int16_t itr = 0;
    int16_t node_wx = 0;

    for(itr = 0; itr < NUM_NODES; itr++)
    {

        if(_NODES[itr].wp == wp)
        {

            if(SQUARE_EXPLORED(wx,wy,wp))
            {

                if((node_wy = _NODES[itr].wy >= wy) && ((wy + MAP_HEIGHT) > node_wy))
                {

                    var_4 = ST_FALSE;

                    node_wy = (_NODES[itr].wy - wy);

                    node_wx = _NODES[itr].wx;

                    if((node_wx >= wx) && ((wx + MAP_WIDTH) > node_wx))
                    {
                        node_wx -= wx;
                        var_4 = ST_TRUE;
                    }
                    else
                    {
                        node_wx += WORLD_WIDTH;
                        if((node_wx >= wx) && ((wx + MAP_WIDTH) > node_wx))
                        {
                            node_wx -= wx;
                            var_4 = ST_TRUE;
                        }

                    }

                    if(var_4 == ST_TRUE)
                    {

                        entities_on_movement_map[((node_wy * MAP_WIDTH) + node_wx)] = (1100 + itr);

                    }

                }

            }

        }

    }

}

// WZD o067p12
/*
    Redraws the map squares around a screen point: three squares wide and up to three tall, starting one square left of and one square above the point.
    Draw_Unit_Movement() calls it for the moving stack's source and destination squares, after Draw_Maps().
    Clears the map-draw history so Draw_Map_Window() redraws every square, then puts the history back.
    Draw_Map_Units() treats a width of 3 as a section and offsets its entities lookup by the section's distance from _map_x, _map_y.
*/
void Draw_Map_Squares_Around_Screen_Point(int16_t screen_x, int16_t screen_y, int16_t wp, int16_t map_x, int16_t map_y)
{
    int16_t section_width = 0;
    int16_t section_wx = 0;
    int16_t section_screen_y = 0;
    int16_t section_screen_x = 0;
    int16_t section_height = 0;
    int16_t section_wy = 0;

    section_width = 3;

    section_height = 3;

    section_screen_x = (screen_x - SQUARE_WIDTH);

    section_screen_y = (screen_y - SQUARE_HEIGHT);

    if(section_screen_x < 0) { section_screen_x = 0; }

    if(section_screen_y < 0) { section_screen_y = 0; }

    section_wx = ((map_x + (section_screen_x / SQUARE_WIDTH)) % WORLD_WIDTH);

    section_wy = (map_y + ((section_screen_y - MAP_SCREEN_Y) / SQUARE_HEIGHT));

    /* OGBUG  tests >= WORLD_YMAX (39), not > : a section whose last row would be row 38 or 39 loses a row, and a section starting on row 38 is moved up to row 37
              by the test below while section_screen_y stays put, so world rows 37-38 are drawn where rows 38-39 are on screen */
    if((section_wy + section_height) >= WORLD_YMAX) { section_height--; }

    if(((section_wy - map_y) + section_height) > MAP_HEIGHT) { section_height--; }

    if((section_wy + section_height) >= WORLD_YMAX) { section_wy = (WORLD_HEIGHT - (section_height + 1)); }

    Save_Map_Draw_State();

    Reset_Map_Draw();

    /* NOTE: tests the global _map_y, not the map_y parameter (asm: sub ax, [_map_y]) - Draw_Unit_Movement() passes *map_y, so they are the same there */
    if((section_wy - _map_y) < 0)
    {
        section_wy++;
        section_screen_y += SQUARE_HEIGHT;
    }

    Draw_Map_Window(section_screen_x, section_screen_y, section_width, section_height, section_wx, section_wy, wp);

    Restore_Map_Draw_State();

}

// WZD o067p13
/*
    updates draw priority on ALL units in _UNITS
*/
void Set_Unit_Draw_Priority(void)
{
    int16_t draw_priority = 0;
    int16_t unit_idx = 0;

    for(unit_idx = 0; unit_idx < _units; unit_idx++)
    {

        draw_priority = _unit_type_table[_UNITS[unit_idx].type].Melee + _unit_type_table[_UNITS[unit_idx].type].Ranged;

        if(draw_priority == 0) { draw_priority = 1; }

        if(_unit_type_table[_UNITS[unit_idx].type].Transport > 0) { draw_priority = 50; }

        if(_UNITS[unit_idx].owner_idx == ST_UNDEFINED) { draw_priority = ST_UNDEFINED; }

        if((_UNITS[unit_idx].owner_idx != _current_player_idx) && (Unit_Has_Invisibility(unit_idx) == ST_TRUE)) { draw_priority = ST_UNDEFINED; }

        _UNITS[unit_idx].Draw_Priority = (int8_t)draw_priority;

    }

}


// WZD o067p14
void Reset_Stack_Draw_Priority(void)
{
    int16_t itr_unit_stack_count = 0;
    int16_t unit_idx = 0;
    for(itr_unit_stack_count = 0; itr_unit_stack_count < _unit_stack_count; itr_unit_stack_count++)
    {
        unit_idx = _unit_stack[itr_unit_stack_count].unit_idx;
        _UNITS[unit_idx].Draw_Priority = 0;
    }
}


// WZD o067p15
/*
; returns 1 if the square has a tower of wizardry and
; there is no Planar Seal active; or 0 otherwise
*/
/*
OON XREF:
    GAME_Overland_Init()
*/
int16_t Square_Has_Passable_Tower(int16_t wx, int16_t wy)
{
    int16_t itr_towers = 0;
    int16_t is_passible_tower = 0;
    int16_t active_planar_seal = 0;

    is_passible_tower = ST_FALSE;

    for(itr_towers = 0; itr_towers < NUM_TOWERS; itr_towers++)
    {

        if((wx == _TOWERS[itr_towers].wx) && (wy == _TOWERS[itr_towers].wy))
        {

            is_passible_tower = ST_TRUE;

        }

    }

    if(is_passible_tower == ST_TRUE)
    {

        if(Planar_Seal_Is_Active() == ST_TRUE)
        {

            is_passible_tower = ST_FALSE;

        }

    }

    return is_passible_tower;

}


/*
    WIZARDS.EXE  ovr068
*/

// WZD o068p01
/*
    map_x, map_y are the top-left corner of the movement map, in world coordinates
    seeting _prev_world_x, y causes the next map draw to jump to the new coordinates

    in: world_grid_x,ys is new world-map center
    in/out: map_x,map_y are cur/new map start
*/
void Center_Map(int16_t * map_x, int16_t * map_y, int16_t world_grid_x, int16_t world_grid_y, int16_t wp)
{
    int16_t tmp_world_grid_y = 0;
    int16_t tmp_world_grid_x = 0;
    if(world_grid_x >= WORLD_WIDTH) { world_grid_x -= WORLD_WIDTH; }
    if(world_grid_x < 0) { world_grid_x += WORLD_WIDTH; }
    tmp_world_grid_y = world_grid_y;
    tmp_world_grid_x = (world_grid_x - MAP_WIDTH_HALF);
    if(tmp_world_grid_x > 0) { *map_x = tmp_world_grid_x; }
    else { *map_x = ((tmp_world_grid_x + WORLD_WIDTH) / WORLD_WIDTH); }
    tmp_world_grid_y = (world_grid_y - MAP_HEIGHT_HALF);
    if(tmp_world_grid_y > 0) { *map_y = tmp_world_grid_y; }
    else { *map_y = 0; }
    if((*map_y + MAP_HEIGHT) >= WORLD_HEIGHT)
    {
        *map_y = (WORLD_HEIGHT - MAP_HEIGHT);  // (40 - 10) = 30  (World Height - Map Height)
    }
    _prev_world_x = *map_x;
    _prev_world_y = *map_y;
    map_window_pixel_x = (_prev_world_x * SQUARE_WIDTH);
    map_window_pixel_y = (_prev_world_y * SQUARE_HEIGHT);
    Set_Unit_Draw_Priority();
    Reset_Stack_Draw_Priority();
    Build_Map_Entities(*map_x, *map_y, wp);
}


// WZD o068p02
void Center_City_Map(int16_t * map_x, int16_t * map_y, int16_t world_grid_x, int16_t world_grid_y, int16_t wp)
{
    int16_t city_screen_map_world_grid_y = 0;
    int16_t city_screen_map_world_grid_x = 0;
    city_screen_map_world_grid_y = world_grid_y;
    city_screen_map_world_grid_x = (world_grid_x - 2);
    if(city_screen_map_world_grid_x <= 0) { *map_x = ((city_screen_map_world_grid_x + WORLD_WIDTH) % WORLD_WIDTH); }
    else { *map_x = city_screen_map_world_grid_x; }
    city_screen_map_world_grid_y = (world_grid_y - 2);
    if(city_screen_map_world_grid_y <= 0) { *map_y = 0; }
    else { *map_y = city_screen_map_world_grid_y; }
    if((*map_y + 5) >= WORLD_HEIGHT) { *map_y = (WORLD_HEIGHT - 5); }
    _prev_world_x = *map_x;
    _prev_world_y = *map_y;
    map_window_pixel_x = (_prev_world_x * SQUARE_WIDTH);
    map_window_pixel_y = (_prev_world_y * SQUARE_HEIGHT);
    Set_Unit_Draw_Priority();
    Reset_Stack_Draw_Priority();
    Build_Map_Entities(*map_x, *map_y, wp);
}



// WZD o068p03
/*
; sets the return values to the top left map square
; coordinates that should be displayed at the top left
; corner of the minimap
*/
/*
    in-outs the x,y for the top-left corner of the reduced map window

    mid_x   ((_map_x + (MAP_WIDTH  / 2)) % WORLD_WIDTH)
    mid_y   ( _map_y + (MAP_HEIGHT / 2))
        where, _map_x,y are the top left corner of the movement map in world coordinates

    translates the movement map center x,y to the reduced map window x,y, in world coordinates
*/
void Get_Reduced_Map_Coords(int16_t * minimap_x, int16_t * minimap_y, int16_t mid_x, int16_t mid_y, int16_t minimap_width, int16_t minimap_height)
{
    int16_t tmp_minimap_y = 0;
    int16_t tmp_minimap_x = 0;

    tmp_minimap_x = (mid_x - (minimap_width / 2));

    if(tmp_minimap_x > 0) { *minimap_x = tmp_minimap_x; }
    else { *minimap_x = ((tmp_minimap_x + WORLD_WIDTH) % WORLD_WIDTH); }

    tmp_minimap_y = (mid_y - (minimap_height / 2));

    *minimap_y = tmp_minimap_y;

}


// WZD o068p04
void Redraw_Map_Unexplored_Area(int16_t screen_x, int16_t screen_y, int16_t map_grid_width, int16_t map_grid_height, int16_t world_grid_x, int16_t world_grid_y, int16_t wp)
{
    int16_t itr_screen_x;
    int16_t itr_screen_y;
    int16_t itr_world_x;
    int16_t itr_world_y;
    int16_t curr_world_x;
    uint16_t terrain_001_index;
    uint8_t terrain_001_0;
    uint8_t animated_terrain_flag;
    uint8_t square_explored_flag;
    SAMB_ptr unexplored_mask_pict_seg;
    static int16_t refusing_squares = 0;  /* CLAUDE: Integrity_Report_Refused_Squares() state */
    int16_t square_is_valid = 0;  /* CLAUDE */
    int16_t refused_count = 0;  /* CLAUDE */
    int16_t refused_first_wx = 0;  /* CLAUDE */
    int16_t refused_first_wy = 0;  /* CLAUDE */

    /* CLAUDE: integrity guard (GitHub #21) -- with a bad plane every per-square read below lands outside _world_maps and _square_explored and draws a garbage mask picture (segfault in Draw); refuse the whole pass and report it once */
    if((wp < 0) || (wp >= NUM_PLANES))
    {
        Integrity_Report_Refused_Squares("Redraw_Map_Unexplored_Area", &refusing_squares, (int16_t)(map_grid_width * map_grid_height), world_grid_x, world_grid_y, wp);  /* CLAUDE */
        return;  /* CLAUDE */
    }

    itr_screen_y = screen_y;
    itr_world_y = world_grid_y;
    while(world_grid_y + map_grid_height > itr_world_y)
    {
        itr_screen_x = screen_x;
        itr_world_x = world_grid_x;
        while(world_grid_x + map_grid_width > itr_world_x)
        {
            if(itr_world_x < WORLD_WIDTH) { curr_world_x = itr_world_x; }
            else { curr_world_x = itr_world_x - WORLD_WIDTH; }
            square_is_valid = Integrity_Terrain_Square_Is_Valid(curr_world_x, itr_world_y, wp);  /* CLAUDE */
            if(square_is_valid != ST_TRUE)
            {
                if(refused_count == 0)
                {
                    refused_first_wx = curr_world_x;
                    refused_first_wy = itr_world_y;
                }
                refused_count++;
            }
            terrain_001_index = (square_is_valid == ST_TRUE) ? GET_2B_OFS(_world_maps, ((wp * WORLD_SIZE * 2) + (itr_world_y * WORLD_WIDTH * 2) + (curr_world_x * 2))) : 0;  /* CLAUDE */
            terrain_001_0 = GET_1B_OFS(m_terrain_lbx_001, (terrain_001_index * 2) + 0);
            animated_terrain_flag = ((terrain_001_0 & 0x80) != 0);  // ¿ prefer ((bitfield >> 7) & 0x01) - saves the CPU doing a full register-sized compare ?
            square_explored_flag = GET_SQUARE_EXPLORED(curr_world_x, itr_world_y, wp);
            if((square_explored_flag != 0x0) && (square_explored_flag != 0xF))
            {
                unexplored_mask_pict_seg = unexplored_mask_seg[square_explored_flag];
                Draw(itr_screen_x, itr_screen_y, unexplored_mask_pict_seg);
            }
            if(square_explored_flag == 0)
            {
                Clipped_Fill(itr_screen_x, itr_screen_y, (itr_screen_x + SQUARE_WIDTH - 1), (itr_screen_y + SQUARE_HEIGHT - 1), 0);
            }
            itr_screen_x += SQUARE_WIDTH;
            itr_world_x += 1;
        }
        itr_screen_y += SQUARE_HEIGHT;
        itr_world_y += 1;
    }
    Integrity_Report_Refused_Squares("Redraw_Map_Unexplored_Area", &refusing_squares, refused_count, refused_first_wx, refused_first_wy, wp);  /* CLAUDE */
}


// WZD o068p05
/*
    Draws every explored city on plane wp that falls in the map window, in its owner's banner colors (neutral: fixed colors 51..55).
    Same steps as Draw_Map_Cities() (o150p08), except that it always sets the main-screen map window instead of choosing the City Screen's.

OON XREF:
    Draw_Unit_Movement()
*/
void Draw_Map_Cities_In_Map_Window(int16_t screen_x, int16_t screen_y, int16_t map_grid_width, int16_t map_grid_height, int16_t world_grid_x, int16_t world_grid_y, int16_t wp)
{
    int16_t city_wx = 0;
    int16_t city_wy = 0;
    int16_t city_owner_idx = 0;
    SAMB_ptr city_pict_seg = ST_NULL;
    int16_t screen_start_x = 0;
    int16_t screen_start_y = 0;
    int16_t city_size = 0;
    int16_t itr_cities = 0;
    int16_t itr_color_remap = 0;
    Set_Window(MAP_SCREEN_X1, MAP_SCREEN_Y1, MAP_SCREEN_X2, MAP_SCREEN_Y2);
    for(itr_cities = 0; itr_cities < _cities; itr_cities++)
    {
        if(_CITIES[itr_cities].wp != wp) { continue; }
        city_wx = _CITIES[itr_cities].wx;
        city_wy = _CITIES[itr_cities].wy;
        if(GET_SQUARE_EXPLORED(city_wx, city_wy, wp) == ST_FALSE) { continue; }
        city_wx -= world_grid_x;
        if(city_wx < 0) { city_wx += WORLD_WIDTH; }
        city_wy -= world_grid_y;
        if((city_wy + 1) < 0) { continue; }
        if((city_wy - 1) >= map_grid_height) { continue; }
        if((city_wx + 1) < 0) { continue; }
        if((city_wx - 1) >= map_grid_width) { continue; }
        city_owner_idx = _CITIES[itr_cities].owner_idx;
        screen_start_x = (city_wx * SQUARE_WIDTH) + screen_x - CITY_PICTURE_OVERHANG;  // start 6 pixels early, to overdraw the City Picture
        screen_start_y = (city_wy * SQUARE_HEIGHT) + screen_y - CITY_PICTURE_OVERHANG;  // start 6 pixels early, to overdraw the City Picture
        if(city_owner_idx == NEUTRAL_PLAYER_IDX)
        {
            /* OGBUG  tests == bs_Replaced (0): bs_NotBuilt (0xFF) and bs_Built (1) both take the walled picture, so every city shows walls; should test == bs_Built */
            if(_CITIES[itr_cities].bldg_status[CITY_WALLS] == bs_Replaced)
            {
                city_pict_seg = IMG_OVL_NoWall_City;  // CITYNOWA
            }
            else
            {
                city_pict_seg = IMG_OVL_Walled_City;  // MAPCITY
            }

            city_size = (_CITIES[itr_cities].population - 1) / CITY_PICTURE_POPULATION_STEP;
            if(city_size > MAX_CITY_PICTURE_FRAME) { city_size = MAX_CITY_PICTURE_FRAME; }
            Set_Animation_Frame(city_pict_seg, city_size);
            Draw_Picture_To_Bitmap(city_pict_seg, map_square_scratchpad_seg);
            for(itr_color_remap = 0; itr_color_remap < NUM_BANNER_REMAP_COLORS; itr_color_remap++)
            {
                Replace_Color(map_square_scratchpad_seg, BANNER_REMAP_COLOR_BASE + itr_color_remap, NEUTRAL_CITY_REMAP_COLOR_BASE + itr_color_remap);
            }
        }
        else
        {
            /* OGBUG  tests == bs_Replaced (0): bs_NotBuilt (0xFF) and bs_Built (1) both take the walled picture, so every city shows walls; should test == bs_Built */
            if(_CITIES[itr_cities].bldg_status[CITY_WALLS] == bs_Replaced) { city_pict_seg = IMG_OVL_NoWall_City; }
            else { city_pict_seg = IMG_OVL_Walled_City; }
            city_size = (_CITIES[itr_cities].population - 1) / CITY_PICTURE_POPULATION_STEP;
            if(city_size > MAX_CITY_PICTURE_FRAME) { city_size = MAX_CITY_PICTURE_FRAME; }
            Set_Animation_Frame(city_pict_seg, city_size);
            Draw_Picture_To_Bitmap(city_pict_seg, map_square_scratchpad_seg);

            for(itr_color_remap = 0; itr_color_remap < NUM_BANNER_REMAP_COLORS; itr_color_remap++)
            {
                Replace_Color(
                    map_square_scratchpad_seg,
                    (BANNER_REMAP_COLOR_BASE + itr_color_remap),
                    (
                        city_banner_remap_colors[
                            (
                                (
                                    _players[city_owner_idx].banner_id * NUM_BANNER_REMAP_COLORS
                                )
                                + itr_color_remap
                            )
                        ]
                        - 1
                    )
                );
            }
        }
        Clipped_Draw_Bitmap_Sprite(screen_start_x, screen_start_y, map_square_scratchpad_seg);
    }
}


// WZD o068p06
/*
    called from Set_Stack_In_Tower()
        only for human_player_idx
    called from Set_Square_Explored_Flags_Range()

*/
void Set_Square_Explored_Flags(int16_t wx, int16_t wy, int16_t wp)
{
    uint8_t * ptr_square_explored = NULL;
    int16_t itr_wx = 0;
    int16_t wy_u2 = 0;
    int16_t wy_d2 = 0;
    int16_t wx_l2 = 0;
    int16_t wx_r2 = 0;
    int16_t wy_u1 = 0;
    int16_t wy_d1 = 0;
    int16_t wx_l1 = 0;
    int16_t wx_r1 = 0;

    ptr_square_explored = &_square_explored[(wp * WORLD_SIZE)];

    if(wy == 0)
    {
        ptr_square_explored[((wy * WORLD_WIDTH ) + wx)] = (SCT_BottomLeft | SCT_TopLeft | SCT_TopRight | SCT_BottomRight);
        return;
    }

    /*
        BEGIN: sanitize wy & wx
    */
    if(wy == 0)
    {
        wy_u1 = 0;
        wy_u2 = 0;
    }
    else
    {
        wy_u1 = wy - 1;
        wy_u2 = wy - 2;
        SETMIN(wy_u2, 0);
    }

    if(wy == WORLD_YMAX)
    {
        wy_d1 = WORLD_WIDTH - 1;  // 40 - 1 = 39
        wy_d2 = WORLD_WIDTH - 2;  // 40 - 2 = 38
    }
    else
    {
        wy_d1 = wy + 1;
        wy_d2 = wy + 2;
        SETMAX(wy_d2, WORLD_WIDTH);
    }

    if(wx == 0)
    {
        wx_l1 = WORLD_WIDTH - 1;  // 60 - 1 = 59
        wx_l2 = WORLD_WIDTH - 2;  // 60 - 2 = 58
    }
    else
    {
        wx_l1 = wx - 1;
        wx_l2 = wx - 2;
        if(wx_l2 < 0) { wx_l2 = WORLD_XMAX; }
    }

    if(wx == WORLD_XMAX)
    {
        wx_r1 = 0;
        wx_r2 = 1;
    }
    else
    {
        wx_r1 = wx + 1;
        wx_r2 = wx + 2;
    }
    /*
        END: sanitize wy & wx
    */

    SET_SQUARE_EXPLORED(wx_l1, wy_u1, wp, (GET_SQUARE_EXPLORED(wx_l1, wy_u1, wp) |                                               SCT_BottomRight));
    SET_SQUARE_EXPLORED(wx,    wy_u1, wp, (GET_SQUARE_EXPLORED(wx,    wy_u1, wp) | SCT_BottomLeft                              | SCT_BottomRight));
    SET_SQUARE_EXPLORED(wx_r1, wy_u1, wp, (GET_SQUARE_EXPLORED(wx_r1, wy_u1, wp) | SCT_BottomLeft                                               ));
    SET_SQUARE_EXPLORED(wx_l1, wy,    wp, (GET_SQUARE_EXPLORED(wx_l1, wy,    wp) |                                SCT_TopRight | SCT_BottomRight));
    SET_SQUARE_EXPLORED(wx,    wy,    wp, (GET_SQUARE_EXPLORED(wx,    wy,    wp) | SCT_BottomLeft | SCT_TopLeft | SCT_TopRight | SCT_BottomRight));
    SET_SQUARE_EXPLORED(wx_r1, wy,    wp, (GET_SQUARE_EXPLORED(wx_r1, wy,    wp) | SCT_BottomLeft | SCT_TopLeft                                 ));
    SET_SQUARE_EXPLORED(wx_l1, wy_d1, wp, (GET_SQUARE_EXPLORED(wx_l1, wy_d1, wp) |                                SCT_TopRight                  ));
    SET_SQUARE_EXPLORED(wx,    wy_d1, wp, (GET_SQUARE_EXPLORED(wx,    wy_d1, wp) |                  SCT_TopLeft | SCT_TopRight                  ));
    SET_SQUARE_EXPLORED(wx_r1, wy_d1, wp, (GET_SQUARE_EXPLORED(wx_r1, wy_d1, wp) |                  SCT_TopLeft                                 ));

    Fix_Square_Explored_Flags(wx, wy, wp);

    for(itr_wx = wx_l2; itr_wx < wx_r2; itr_wx++)
    {

        Fix_Square_Explored_Corner(itr_wx, wy_u2, wp);

    }

    Fix_Square_Explored_Corner(wx_r1, wy_u1, wp);

    Fix_Square_Explored_Corner(wx_r1, wy, wp);
    
    for(itr_wx = wx_l2; itr_wx < wx_r2; itr_wx++)
    {

        Fix_Square_Explored_Corner(itr_wx, wy_d1, wp);

    }

    Fix_Square_Explored_Corner(wx_l2, wy_u1, wp);

    Fix_Square_Explored_Corner(wx_l2, wy, wp);

    Fix_Square_Explored_Flags(wx, wy, wp);

}


// WZD o068p07
/*
; compares the square and it's bottom, right, and
; diagonal bottom-right neighbors to NoSide_Explores,
; and if all match one of them, removes the corner
; corresponding to the original square's bottom right one
;
; conceptually flawed, it should simply check whether
; there is any exploration on all 4 squares, rather than
; comparing them against the corner only masks
*/
/*

*/
void Fix_Square_Explored_Corner(int16_t wx, int16_t wy, int16_t wp)
{
    uint8_t * ptr_square_explored = 0;
    int16_t wy_d1 = 0;
    int16_t wx_r1 = 0;
    uint8_t CornerOnly_Explores[6] = { 0, 0, 0, 0, 0, 0 };
    int16_t IDK_itr2 = 0;
    int16_t IDK_itr1 = 0;

    memcpy(CornerOnly_Explores, NoSide_Explores, sizeof(NoSide_Explores));
    
    ptr_square_explored = &_square_explored[(wp * WORLD_SIZE)];
    
    wx_r1 = (wx + 1);
    
    wy_d1 = (wy + 1);
    
    IDK_itr2 = 0;
    
    for(IDK_itr1 = 0; IDK_itr1 < 6; IDK_itr1++)
    {
        if(ptr_square_explored[((wy * WORLD_WIDTH) + wx)] == CornerOnly_Explores[IDK_itr1])
        {
            IDK_itr2++;
            break;
        }
    }

    if(IDK_itr2 == 0) { return; }

    for(IDK_itr1 = 0; IDK_itr1 < 6; IDK_itr1++)
    {
        if(ptr_square_explored[((wy * WORLD_WIDTH) + wx_r1)] == CornerOnly_Explores[IDK_itr1])
        {
            IDK_itr2++;
            break;
        }
    }

    if(IDK_itr2 == 1) { return; }

    for(IDK_itr1 = 0; IDK_itr1 < 6; IDK_itr1++)
    {
        if(ptr_square_explored[((wy_d1 * WORLD_WIDTH) + wx)] == CornerOnly_Explores[IDK_itr1])
        {
            IDK_itr2++;
            break;
        }
    }

    if(IDK_itr2 == 2) { return; }

    for(IDK_itr1 = 0; IDK_itr1 < 6; IDK_itr1++)
    {
        if(ptr_square_explored[((wy_d1 * WORLD_WIDTH) + wx_r1)] == CornerOnly_Explores[IDK_itr1])
        {
            IDK_itr2++;
            break;
        }
    }

    /* OGBUG  right = wx + 1 and down = wy + 1 are not wrapped: at wx 59 the 'right' squares are column 0 of the next row, and at wy 39 the 'down' squares are Myrror's row 0 (from Arcanus) or past the Myrror table (from Myrror, into the next World_Data block, as in the OG); they are read, and written when all four match */
    if(IDK_itr2 == 4)
    {
        ptr_square_explored[((wy    * WORLD_WIDTH) + wx   )] = ptr_square_explored[((wy    * WORLD_WIDTH) + wx   )] | SCT_BottomRight;
        ptr_square_explored[((wy    * WORLD_WIDTH) + wx_r1)] = ptr_square_explored[((wy    * WORLD_WIDTH) + wx_r1)] | SCT_BottomLeft;
        ptr_square_explored[((wy_d1 * WORLD_WIDTH) + wx   )] = ptr_square_explored[((wy_d1 * WORLD_WIDTH) + wx   )] | SCT_TopRight;
        ptr_square_explored[((wy_d1 * WORLD_WIDTH) + wx_r1)] = ptr_square_explored[((wy_d1 * WORLD_WIDTH) + wx_r1)] | SCT_TopLeft;
    }

}


struct Explore_Matching
{
    int16_t Tile_Value;
    int16_t Adj_Scouting;
    int16_t Mark_Tile;
    int16_t Mark_Adj;
    int16_t Adj_Direction;
   
};


// WZD o068p08
/*
; entirely redundant, TILE_ExploreCorners, if it was
; implemented correctly, would deal with each and every
; one of these cases, and then some
;
; performs exploration matching of neighboring squares
; in a 5-by-5 rectangle around the selected square in an
; attempt to remove fog of war from between squares that
; are already explored
*/
/*
many of the array's entries only clear leftover fog whose cause was never tracked down, it lacks configurations that do occur (10, not checked here), and 5 of its values are wrong,
each tagged OGBUG where it is set: match_array[3].Mark_Adj, [16].Mark_Tile, [16].Mark_Adj, [24].Mark_Tile, [32].Mark_Adj
(SCT bits: 1 BottomLeft, 2 TopLeft, 4 TopRight, 8 BottomRight)
*/
void Fix_Square_Explored_Flags(int16_t wx, int16_t wy, int16_t wp)
{
    struct Explore_Matching match_array[38] = { { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0 } };
    uint8_t * ptr_square_explored = NULL;
    int16_t adjacent_explored = 0;
    int16_t square_explored = 0;
    int16_t itr_y = 0;
    int16_t match_count = 0;
    int16_t adjacent_wy = 0;
    int16_t start_wx = 0;
    int16_t itr_x = 0;
    int16_t itr_match = 0;
    int16_t square_wy = 0;
    int16_t square_wx = 0;
    int16_t adjacent_wx = 0;

    match_count = 38;
    
    match_array[0].Tile_Value = SCT_BottomLeft;
    match_array[0].Adj_Scouting = SCT_BottomRight;
    match_array[0].Mark_Tile = 9;
    match_array[0].Mark_Adj = 9;
    match_array[0].Adj_Direction = 0;
    match_array[1].Tile_Value = SCT_BottomLeft | SCT_TopLeft | SCT_BottomRight;
    match_array[1].Adj_Scouting = SCT_BottomLeft | SCT_TopRight | SCT_BottomRight;
    match_array[1].Mark_Tile = 15;
    match_array[1].Mark_Adj = 15;
    match_array[1].Adj_Direction = 0;
    match_array[2].Tile_Value = SCT_BottomLeft | SCT_TopLeft | SCT_TopRight;
    match_array[2].Adj_Scouting = SCT_TopLeft | SCT_TopRight | SCT_BottomRight;
    match_array[2].Mark_Tile = 15;
    match_array[2].Mark_Adj = 15;
    match_array[2].Adj_Direction = 0;
    match_array[3].Tile_Value = SCT_TopLeft;
    match_array[3].Adj_Scouting = SCT_TopRight | SCT_BottomRight;
    match_array[3].Mark_Tile = 6;
    match_array[3].Mark_Adj = 15;  /* OGBUG: 15 also marks the neighbour's BottomLeft, which touches the square's unexplored BottomRight; 14 would add only its TopLeft */
    match_array[3].Adj_Direction = 0;
    match_array[4].Tile_Value = SCT_BottomLeft | SCT_TopLeft | SCT_TopRight;
    match_array[4].Adj_Scouting = SCT_BottomLeft | SCT_TopLeft | SCT_BottomRight;
    match_array[4].Mark_Tile = 15;
    match_array[4].Mark_Adj = 15;
    match_array[4].Adj_Direction = 1;
    match_array[5].Tile_Value = SCT_TopLeft;
    match_array[5].Adj_Scouting = SCT_BottomLeft | SCT_BottomRight;
    match_array[5].Mark_Tile = 3;
    match_array[5].Mark_Adj = 11;
    match_array[5].Adj_Direction = 1;
    match_array[6].Tile_Value = SCT_TopLeft | SCT_TopRight;
    match_array[6].Adj_Scouting = SCT_BottomLeft | SCT_BottomRight;
    match_array[6].Mark_Tile = 15;
    match_array[6].Mark_Adj = 15;
    match_array[6].Adj_Direction = 1;
    match_array[7].Tile_Value = SCT_BottomLeft | SCT_TopLeft | SCT_TopRight | SCT_BottomRight;
    match_array[7].Adj_Scouting = SCT_BottomLeft | SCT_TopRight | SCT_BottomRight;
    match_array[7].Mark_Tile = 15;
    match_array[7].Mark_Adj = 15;
    match_array[7].Adj_Direction = 1;  // ; bogus configuration, should be fixed elsewhere
    match_array[8].Tile_Value = SCT_BottomLeft | SCT_TopLeft;
    match_array[8].Adj_Scouting = SCT_BottomRight;
    match_array[8].Mark_Tile = 11;
    match_array[8].Mark_Adj = 9;
    match_array[8].Adj_Direction = 0;
    match_array[9].Tile_Value = SCT_TopLeft;
    match_array[9].Adj_Scouting = SCT_BottomRight;
    match_array[9].Mark_Tile = 6;
    match_array[9].Mark_Adj = 9;
    match_array[9].Adj_Direction = 0;  // ; concept flaw, this should not yield extra scouting
    match_array[10].Tile_Value = SCT_BottomLeft | SCT_TopLeft | SCT_TopRight;
    match_array[10].Adj_Scouting = SCT_BottomLeft | SCT_TopLeft;
    match_array[10].Mark_Tile = 15;
    match_array[10].Mark_Adj = 3;
    match_array[10].Adj_Direction = 0;  // ; bogus configuration, should be fixed elsewhere
    match_array[11].Tile_Value = SCT_BottomLeft | SCT_TopLeft | SCT_TopRight | SCT_BottomRight;
    match_array[11].Adj_Scouting = SCT_TopLeft | SCT_TopRight | SCT_BottomRight;
    match_array[11].Mark_Tile = 15;
    match_array[11].Mark_Adj = 15;
    match_array[11].Adj_Direction = 0;  // ; bogus configuration, should be fixed elsewhere
    match_array[12].Tile_Value = SCT_BottomLeft | SCT_TopLeft | SCT_TopRight | SCT_BottomRight;
    match_array[12].Adj_Scouting = SCT_BottomLeft | SCT_TopRight | SCT_BottomRight;
    match_array[12].Mark_Tile = 15;
    match_array[12].Mark_Adj = 15;
    match_array[12].Adj_Direction = 0;  // ; bogus configuration, should be fixed elsewhere
    match_array[13].Tile_Value = SCT_BottomLeft | SCT_TopLeft | SCT_BottomRight;
    match_array[13].Adj_Scouting = SCT_BottomLeft | SCT_TopLeft | SCT_BottomRight;
    match_array[13].Mark_Tile = 11;
    match_array[13].Mark_Adj = 15;
    match_array[13].Adj_Direction = 1;  // ; bogus configuration, should be fixed elsewhere
    match_array[14].Tile_Value = SCT_BottomLeft | SCT_BottomRight;
    match_array[14].Adj_Scouting = SCT_BottomLeft | SCT_TopRight | SCT_BottomRight;
    match_array[14].Mark_Tile = 9;
    match_array[14].Mark_Adj = 15;
    match_array[14].Adj_Direction = 1;  // ; bogus configuration, should be fixed elsewhere
    match_array[15].Tile_Value = SCT_BottomLeft | SCT_TopLeft;
    match_array[15].Adj_Scouting = SCT_BottomLeft | SCT_TopLeft | SCT_TopRight | SCT_BottomRight;
    match_array[15].Mark_Tile = 15;
    match_array[15].Mark_Adj = 15;
    match_array[15].Adj_Direction = 0;  // ; bogus configuration, should be fixed elsewhere
    match_array[16].Tile_Value = SCT_TopRight;
    match_array[16].Adj_Scouting = SCT_BottomLeft | SCT_BottomRight;
    match_array[16].Mark_Tile = 15;  /* OGBUG: 15 also marks the square's left column; 12 would fill only the right column */
    match_array[16].Mark_Adj = 15;  /* OGBUG: 15 also marks the square below's TopLeft; 13 would add only its TopRight */
    match_array[16].Adj_Direction = 1;
    match_array[17].Tile_Value = SCT_BottomLeft | SCT_TopLeft | SCT_TopRight | SCT_BottomRight;
    match_array[17].Adj_Scouting = SCT_BottomLeft | SCT_TopLeft | SCT_TopRight;
    match_array[17].Mark_Tile = 15;
    match_array[17].Mark_Adj = 15;
    match_array[17].Adj_Direction = 2;  // ; bogus configuration, should be fixed elsewhere
    match_array[18].Tile_Value = SCT_BottomLeft | SCT_TopLeft | SCT_TopRight | SCT_BottomRight;
    match_array[18].Adj_Scouting = SCT_BottomLeft | SCT_TopRight | SCT_BottomRight;
    match_array[18].Mark_Tile = 15;
    match_array[18].Mark_Adj = 15;
    match_array[18].Adj_Direction = 1;  // ; bogus configuration, should be fixed elsewhere
    match_array[19].Tile_Value = SCT_BottomLeft | SCT_TopLeft | SCT_TopRight | SCT_BottomRight;
    match_array[19].Adj_Scouting = SCT_BottomLeft | SCT_TopLeft | SCT_BottomRight;
    match_array[19].Mark_Tile = 15;
    match_array[19].Mark_Adj = 15;
    match_array[19].Adj_Direction = 2;  // ; bogus configuration, should be fixed elsewhere
    match_array[20].Tile_Value = SCT_BottomLeft | SCT_TopLeft | SCT_TopRight | SCT_BottomRight;
    match_array[20].Adj_Scouting = SCT_BottomLeft | SCT_TopLeft;
    match_array[20].Mark_Tile = 15;
    match_array[20].Mark_Adj = 15;
    match_array[20].Adj_Direction = 2;  // ; bogus configuration, should be fixed elsewhere
    match_array[21].Tile_Value = SCT_TopLeft | SCT_TopRight | SCT_BottomRight;
    match_array[21].Adj_Scouting = SCT_BottomLeft | SCT_TopLeft | SCT_TopRight | SCT_BottomRight;
    match_array[21].Mark_Tile = 15;
    match_array[21].Mark_Adj = 15;
    match_array[21].Adj_Direction = 1;  // ; bogus configuration, should be fixed elsewhere
    match_array[22].Tile_Value = SCT_BottomLeft | SCT_TopLeft | SCT_TopRight;
    match_array[22].Adj_Scouting = SCT_BottomLeft | SCT_TopLeft | SCT_TopRight | SCT_BottomRight;
    match_array[22].Mark_Tile = 15;
    match_array[22].Mark_Adj = 15;
    match_array[22].Adj_Direction = 1;  // ; bogus configuration, should be fixed elsewhere
    match_array[23].Tile_Value = SCT_TopLeft;
    match_array[23].Adj_Scouting = SCT_BottomLeft;
    match_array[23].Mark_Tile = 3;
    match_array[23].Mark_Adj = 3;
    match_array[23].Adj_Direction = 1;
    match_array[24].Tile_Value = SCT_TopLeft | SCT_TopRight;
    match_array[24].Adj_Scouting = SCT_BottomLeft;
    match_array[24].Mark_Tile = 15;  /* OGBUG: 15 also marks the square's BottomRight; 7 would fill only the left column */
    match_array[24].Mark_Adj = 3;
    match_array[24].Adj_Direction = 1;
    match_array[25].Tile_Value = SCT_BottomLeft | SCT_TopLeft | SCT_BottomRight;
    match_array[25].Adj_Scouting = SCT_BottomLeft | SCT_TopLeft;
    match_array[25].Mark_Tile = 15;
    match_array[25].Mark_Adj = 3;
    match_array[25].Adj_Direction = 0;  // ; bogus configuration, should be fixed elsewhere
    match_array[26].Tile_Value = SCT_TopLeft;
    match_array[26].Adj_Scouting = SCT_TopRight;
    match_array[26].Mark_Tile = 6;
    match_array[26].Mark_Adj = 6;
    match_array[26].Adj_Direction = 0;
    match_array[27].Tile_Value = SCT_TopLeft | SCT_TopRight;
    match_array[27].Adj_Scouting = SCT_BottomRight;
    match_array[27].Mark_Tile = 14;
    match_array[27].Mark_Adj = 12;
    match_array[27].Adj_Direction = 1;
    match_array[28].Tile_Value = SCT_TopRight;
    match_array[28].Adj_Scouting = SCT_BottomRight;
    match_array[28].Mark_Tile = 12;
    match_array[28].Mark_Adj = 12;
    match_array[28].Adj_Direction = 1;
    match_array[29].Tile_Value = SCT_TopRight | SCT_BottomRight;
    match_array[29].Adj_Scouting = SCT_TopLeft | SCT_TopRight | SCT_BottomRight;
    match_array[29].Mark_Tile = 12;
    match_array[29].Mark_Adj = 15;
    match_array[29].Adj_Direction = 0;  // ; bogus configuration, should be fixed elsewhere
    match_array[30].Tile_Value = SCT_TopRight | SCT_BottomRight;
    match_array[30].Adj_Scouting = SCT_BottomLeft | SCT_TopRight | SCT_BottomRight;
    match_array[30].Mark_Tile = 12;
    match_array[30].Mark_Adj = 15;
    match_array[30].Adj_Direction = 0;  // ; bogus configuration, should be fixed elsewhere
    match_array[31].Tile_Value = SCT_BottomLeft | SCT_TopLeft;
    match_array[31].Adj_Scouting = SCT_TopRight;
    match_array[31].Mark_Tile = 7;
    match_array[31].Mark_Adj = 6;
    match_array[31].Adj_Direction = 0;
    match_array[32].Tile_Value = SCT_BottomLeft;
    match_array[32].Adj_Scouting = SCT_TopRight | SCT_BottomRight;
    match_array[32].Mark_Tile = 9;
    match_array[32].Mark_Adj = 15;  /* OGBUG: 15 also marks the neighbour's TopLeft, which touches the square's unexplored TopRight; 13 would add only its BottomLeft */
    match_array[32].Adj_Direction = 0;
    match_array[33].Tile_Value = SCT_TopLeft | SCT_TopRight;
    match_array[33].Adj_Scouting = SCT_BottomLeft | SCT_TopLeft | SCT_TopRight | SCT_BottomRight;
    match_array[33].Mark_Tile = 15;
    match_array[33].Mark_Adj = 15;
    match_array[33].Adj_Direction = 1;  // ; bogus configuration, should be fixed elsewhere
    match_array[34].Tile_Value = SCT_BottomLeft | SCT_BottomRight;
    match_array[34].Adj_Scouting = SCT_TopRight | SCT_BottomRight;
    match_array[34].Mark_Tile = 9;
    match_array[34].Mark_Adj = 15;
    match_array[34].Adj_Direction = 1;  // ; bogus configuration, should be fixed elsewhere
    match_array[35].Tile_Value = SCT_BottomLeft | SCT_TopLeft | SCT_TopRight | SCT_BottomRight;
    match_array[35].Adj_Scouting = SCT_TopRight | SCT_BottomRight;
    match_array[35].Mark_Tile = 15;
    match_array[35].Mark_Adj = 15;
    match_array[35].Adj_Direction = 1;  // ; bogus configuration, should be fixed elsewhere
    match_array[36].Tile_Value = SCT_BottomLeft | SCT_TopLeft | SCT_TopRight | SCT_BottomRight;
    match_array[36].Adj_Scouting = SCT_TopLeft;
    match_array[36].Mark_Tile = 15;
    match_array[36].Mark_Adj = 6;
    match_array[36].Adj_Direction = 1;  // ; bogus configuration, should be fixed elsewhere
    match_array[37].Tile_Value = SCT_BottomLeft | SCT_TopLeft | SCT_TopRight | SCT_BottomRight;
    match_array[37].Adj_Scouting = SCT_BottomLeft | SCT_TopRight;
    match_array[37].Mark_Tile = 15;
    match_array[37].Mark_Adj = 15;
    match_array[37].Adj_Direction = 1;  // ; bogus configuration, should be fixed elsewhere
    
    ptr_square_explored = &_square_explored[(wp * WORLD_SIZE)];
    
    start_wx = (wx - 2);

    if(start_wx < 0) { start_wx += WORLD_WIDTH; }
    
    square_wx = start_wx;

    square_wy = (wy - 2);

    if(square_wy < 1) { square_wy = 1; }

    for(itr_y = 0; itr_y < 5; itr_y++)
    {

        for(itr_x = 0; itr_x < 5; itr_x++)
        {

            square_wx = (start_wx + itr_x);
            
            if(square_wx >= WORLD_WIDTH) { square_wx -= WORLD_WIDTH; }

            square_explored = ptr_square_explored[((square_wy * WORLD_WIDTH) + square_wx)];

            for(itr_match = 0; itr_match < match_count; itr_match++)
            {

                if(match_array[itr_match].Tile_Value == square_explored)
                {

                    adjacent_wy = square_wy;

                    adjacent_wx = square_wx;
                    
                    switch(match_array[itr_match].Adj_Direction)
                    {
                        case 0:  // ; Tile_Right
                        {
                            adjacent_wx = (square_wx + 1);
                            if(adjacent_wx >= WORLD_WIDTH) { adjacent_wx -= WORLD_WIDTH; }
                        } break;
                        case 1:  // ; Tile_Below
                        {
                            adjacent_wy++;
                            if(adjacent_wy >= WORLD_HEIGHT) { adjacent_wy = WORLD_YMAX; }
                        } break;
                        case 2:  // ; Tile_Left
                        {
                            adjacent_wx = (square_wx - 1);
                            if(adjacent_wx < 0) { adjacent_wx = WORLD_XMAX; }
                        } break;

                    }

                    adjacent_explored = ptr_square_explored[((adjacent_wy * WORLD_WIDTH) + adjacent_wx)];
                    
                    if(match_array[itr_match].Adj_Scouting == adjacent_explored)
                    {

                        /* OGBUG  square_explored is not reloaded after this store: a later entry is still tested against the old value, and its store (old value | its Mark_Tile) replaces
                           this one, so when a square matches twice (e.g. 2 with [3] to the right and [5] below) the first match's marks on the square are lost */
                        ptr_square_explored[((square_wy * WORLD_WIDTH) + square_wx)] = (match_array[itr_match].Mark_Tile | square_explored);
                        
                        ptr_square_explored[((adjacent_wy * WORLD_WIDTH) + adjacent_wx)] = (match_array[itr_match].Mark_Adj | adjacent_explored);

                    }

                }

            }

        }

        square_wy++;

        if(square_wy >= WORLD_HEIGHT)
        {

            square_wy = WORLD_YMAX;

        }

    }

}


// WZD o068p09
/*
Draw_Army_List_Reduced_Map()
    |-> Draw_List_Reduced_Map(86, 164, 49, 33, unit_world_p, unit_world_x, unit_world_y)
Draw_City_List_Reduced_Map()
    |-> Draw_List_Reduced_Map(42, 162, 49, 33,, city_world_p, city_world_x, city_world_y);


x,y only used for call to Draw_Bitmap_Sprite()
    so, definitely just screen_x, screen_y

*/
void Draw_List_Reduced_Map(int16_t x, int16_t y, int16_t w, int16_t h, int16_t wp, int16_t wx, int16_t wy)
{
    int16_t mark_flag;
// minimap_y= word ptr -4
// minimap_x= word ptr -2
// x= word ptr  6
// y= word ptr  8
// minimap_width= word ptr  0Ah
// minimap_height= word ptr  0Ch
// Plane= word ptr  0Eh
// mid_x= word ptr  10h
// mid_y= word ptr  12h

    reduced_map_mark_cycle = ((reduced_map_mark_cycle + 1) % 8);

    mark_flag  = ST_FALSE;

    // NOTE: same logic as cycler on 'Main Screen' for 'Active Stack'
    if(reduced_map_mark_cycle < 4) { mark_flag = ST_TRUE; }

    Get_Reduced_Map_Coords(&reduced_map_x, &reduced_map_y, wx, wy, w, h);
    Create_Reduced_Map_Picture(reduced_map_x, reduced_map_y, wp, _reduced_map_seg, w, h, wx, wy, mark_flag);

    Reset_Window();
    Draw_Bitmap_Sprite(x, y, _reduced_map_seg);

}


/*
    WIZARDS.EXE  ovr150
*/

// WZD o150p01
void Reset_Map_Draw(void)
{

    map_draw_prev_x = ST_UNDEFINED;

    map_draw_prev_y = ST_UNDEFINED;

}

// WZD o150p02
/*
    Saves the map-draw history (last drawn x, y and the sustain count) and sets the last drawn x to ST_UNDEFINED, so the next Draw_Map_Window() redraws every square.
*/
void Save_Map_Draw_State(void)
{

    map_draw_prev_x_save = map_draw_prev_x;

    map_draw_prev_y_save = map_draw_prev_y;

    map_draw_sustain_save = map_draw_sustain;

    map_draw_prev_x = ST_UNDEFINED;

}

// WZD o150p03
/*
    Puts back the map-draw history saved by Save_Map_Draw_State().
*/
void Restore_Map_Draw_State(void)
{

    map_draw_prev_x = map_draw_prev_x_save;

    map_draw_prev_y = map_draw_prev_y_save;

    map_draw_sustain = map_draw_sustain_save;

}

// WZD o150p04
void Draw_Map_Window(int16_t screen_x, int16_t screen_y, int16_t map_w, int16_t map_h, int16_t map_x, int16_t map_y, int16_t map_p)
{
    int16_t map_draw_curr_x;
    int16_t map_draw_curr_y;

    /*
        x,y for the last time it thinks we drew the movement map
        x,y for the target of this request to draw the movement
        ~== curr. vs. prev.
    */
    map_draw_curr_x = map_x;
    map_draw_curr_y = map_y;


    if((map_draw_curr_x != map_draw_prev_x) || (map_draw_curr_y != map_draw_prev_y))
    {
        map_draw_full = ST_TRUE;
        map_draw_sustain = 1;
    }
    else
    {
        map_draw_sustain--;

        if(map_draw_sustain >= 0) { map_draw_full = ST_TRUE; }
        else { map_draw_full = ST_FALSE; }
    }

    map_draw_prev_x = map_draw_curr_x;
    map_draw_prev_y = map_draw_curr_y;

    Draw_Map_Terrain(screen_x, screen_y, map_w, map_h, map_draw_curr_x, map_draw_curr_y, map_p);
    Draw_Map_Minerals(screen_x, screen_y, map_w, map_h, map_draw_curr_x, map_draw_curr_y, map_p);
    Draw_Map_Biota(screen_x, screen_y, map_w, map_h, map_draw_curr_x, map_draw_curr_y, map_p);
    Draw_Map_Roads(screen_x, screen_y, map_w, map_h, map_draw_curr_x, map_draw_curr_y, map_p);
    Draw_Map_Cities(screen_x, screen_y, map_w, map_h, map_draw_curr_x, map_draw_curr_y, map_p);
    Draw_Map_Towers(screen_x, screen_y, map_w, map_h, map_draw_curr_x, map_draw_curr_y, map_p);
    Draw_Map_Lairs(screen_x, screen_y, map_w, map_h, map_draw_curr_x, map_draw_curr_y, map_p);
    Draw_Map_Units(screen_x, screen_y, map_w, map_h, map_draw_curr_x, map_draw_curr_y);
    Draw_Map_Nodes(screen_x, screen_y, map_w, map_h, map_draw_curr_x, map_draw_curr_y, map_p);
    Draw_Map_Unexplored_Area(screen_x, screen_y, map_w, map_h, map_draw_curr_x, map_draw_curr_y, map_p);

    Cycle_Map_Animations();

}


// WZD o150p05
void Draw_Map_Terrain(int16_t screen_x, int16_t screen_y, int16_t map_grid_width, int16_t map_grid_height, int16_t world_grid_x, int16_t world_grid_y, int16_t wp)
{
    int16_t terrain_tile_base;
    int16_t itr_world_x;
    int16_t itr_world_y;
    int16_t itr_screen_y;
    int16_t itr_screen_x;
    int16_t curr_world_x;
    uint8_t unexplored_area_flag;
    int16_t world_maps_offset;
    uint16_t terrain_001_index;  // DNE inm Dasm
    int16_t terrain_000_elpn = 0;
    uint8_t l_terrain_001_0;
    uint8_t l_terrain_001_1;  // DNE in Dasm
    byte_ptr terrain_pict_seg;
    static int16_t refusing_squares = 0;
    int16_t refused_count = 0;
    int16_t refused_first_wx = 0;
    int16_t refused_first_wy = 0;

    if(wp == 0)
    {
        terrain_tile_base = 0;
    }
    else
    {
        terrain_tile_base = 762; // 0x2FA
    }

    terrain_000_elpn = ST_UNDEFINED;

    itr_screen_y = screen_y;
    itr_world_y = world_grid_y;
    // while(world_grid_y + map_grid_height > itr_world_y)
    while(itr_world_y < (world_grid_y + map_grid_height))
    {
        itr_screen_x = screen_x;
        itr_world_x = world_grid_x;
        while(itr_world_x < (world_grid_x + map_grid_width))
        {
            if(itr_world_x >= WORLD_WIDTH) { curr_world_x = itr_world_x - WORLD_WIDTH; }
            else { curr_world_x = itr_world_x; }

            // DELETEME  unexplored_area_flag = _square_explored[(wp * WORLD_SIZE) + (itr_world_y * WORLD_WIDTH) + (curr_world_x)];
            // unexplored_area_flag = GET_SQUARE_EXPLORED(curr_world_x, itr_world_y, wp);
            /* CLAUDE: integrity guard (GitHub #21) -- a bad plane/square/terrain index read outside _square_explored, _world_maps, and the TERRAIN.LBX data and crashed in the picture draw; draw such a square as unexplored (the Fill below) and report it once */
            if(Integrity_Terrain_Square_Is_Valid(curr_world_x, itr_world_y, wp) == ST_TRUE)  /* CLAUDE */
            {
                unexplored_area_flag = GET_SQUARE_EXPLORED(curr_world_x, itr_world_y, wp);  /* CLAUDE */
            }
            else
            {
                if(refused_count == 0)
                {
                    refused_first_wx = curr_world_x;
                    refused_first_wy = itr_world_y;
                }  /* CLAUDE */
                refused_count++;  /* CLAUDE */
                unexplored_area_flag = ST_FALSE;  /* CLAUDE */
            }

            if(unexplored_area_flag == ST_FALSE)
            {
                Fill(itr_screen_x, itr_screen_y, (itr_screen_x + 19), (itr_screen_y + 17), 0);
            }
            else
            {
                world_maps_offset = ((wp * WORLD_SIZE * 2) + (itr_world_y * WORLD_WIDTH * 2) + (curr_world_x * 2));
                terrain_001_index = GET_2B_OFS(_world_maps,world_maps_offset);
                assert(terrain_001_index >= 0);
                assert(terrain_001_index <= TerType_Count);
                terrain_001_index += terrain_tile_base;
                terrain_001_index *= 2;  // because, sizeof(int16_t)
                l_terrain_001_0 = 0;
                l_terrain_001_0 = GET_1B_OFS(m_terrain_lbx_001, terrain_001_index + 0);
                l_terrain_001_1 = GET_1B_OFS(m_terrain_lbx_001, terrain_001_index + 1);

                assert( (l_terrain_001_0 == 0 && l_terrain_001_1 >= 2) || (l_terrain_001_0 != 0) );

                assert((l_terrain_001_0 & 0x7F) <= 41);  // highest  676032 / 16384 = 41.26171875  ...got 55

                map_draw_full = ST_TRUE;
                if( ((l_terrain_001_0 & 0x80) == 0) || (map_draw_full == ST_TRUE) )
                {
                    if((l_terrain_001_0 & 0x80) != 0)
                    {
                        l_terrain_001_0 = (l_terrain_001_0 & 0x7F);  // ~== -128  ... NOTE(JimBalcomb,20240915)  clear the sign-bit
                        l_terrain_001_1 += terrain_anim_ctr;
                    }

                    /* OGBUG: redundant -- terrain_000_elpn is never updated, so every square maps the pages again */
                    terrain_pict_seg = (EMS_PFBA + (l_terrain_001_1 * 384));
                    if(terrain_000_elpn != l_terrain_001_0) { Fast_Map_EMM_Frame(l_terrain_001_0, EmmHndl_TERRAIN); }
                    Draw_Bitmap_Sprite(itr_screen_x, itr_screen_y, terrain_pict_seg);
                }

            } /* if(unexplored_area_flag == ST_FALSE) */

            if(dbg_show_square_info != ST_FALSE)
            {
                Map_Landmass_Data();
                Set_Font_Style(0, 0, ST_NULL, ST_NULL);
                Print_Integer(itr_screen_x, (itr_screen_y + MAP_WIDTH), _landmasses[((_map_plane * WORLD_SIZE) + (itr_world_y * WORLD_WIDTH) + curr_world_x)]);  /* asm: add ax, e_MAP_WIDTH -- MAP_WIDTH (12), as a pixel offset */
                Set_Font_Style(0, 2, ST_NULL, ST_NULL);
                Print_Integer(itr_screen_x, itr_screen_y, curr_world_x);
            }

            itr_screen_x += SQUARE_WIDTH;
            itr_world_x++;
        }

        itr_screen_y += SQUARE_HEIGHT;
        itr_world_y++;
    }

    Integrity_Report_Refused_Squares("Draw_Map_Terrain", &refusing_squares, refused_count, refused_first_wx, refused_first_wy, wp);  /* CLAUDE */
}


// WZD o150p06
void Cycle_Map_Animations(void)
{
    map_anim_cycle = ((map_anim_cycle + 1) % 4);

    if(map_anim_cycle == 0)
    {
        terrain_anim_ctr = (terrain_anim_ctr + 1) % 4;
        node_anim_ctr = (node_anim_ctr + 1) % 6;
        road_anim_ctr = (road_anim_ctr + 1) % 6;
    }
}

// WZD o150p07
void Draw_Map_Unexplored_Area(int16_t screen_x, int16_t screen_y, int16_t map_grid_width, int16_t map_grid_height, int16_t world_grid_x, int16_t world_grid_y, int16_t wp)
{
    int16_t itr_screen_x;
    int16_t itr_screen_y;
    int16_t itr_world_x;
    int16_t itr_world_y;
    int16_t curr_world_x;
    uint16_t terrain_001_index;
    uint8_t terrain_001_0;
    uint8_t animated_terrain_flag;
    uint8_t square_explored_flag;
    SAMB_ptr unexplored_mask_pict_seg;
    static int16_t refusing_squares = 0;
    int16_t square_is_valid = 0;
    int16_t refused_count = 0;
    int16_t refused_first_wx = 0;
    int16_t refused_first_wy = 0;

    itr_screen_y = screen_y;
    itr_world_y = world_grid_y;
    while(world_grid_y + map_grid_height > itr_world_y)
    {
        itr_screen_x = screen_x;
        itr_world_x = world_grid_x;
        while(world_grid_x + map_grid_width > itr_world_x)
        {
            if(itr_world_x < WORLD_WIDTH) { curr_world_x = itr_world_x; }
            else { curr_world_x = itr_world_x - WORLD_WIDTH; }

            // terrain_001_index = GET_2B_OFS(_world_maps, ((wp * WORLD_SIZE * 2) + (itr_world_y * WORLD_WIDTH * 2) + (curr_world_x * 2)));
            /* CLAUDE: integrity guard (GitHub #21) -- a bad plane/square/terrain index read outside _world_maps, m_terrain_lbx_001, and _square_explored; skip such a square's mask and report it once */
            square_is_valid = Integrity_Terrain_Square_Is_Valid(curr_world_x, itr_world_y, wp);  /* CLAUDE */
            if(square_is_valid != ST_TRUE)
            {
                if(refused_count == 0)
                {
                    refused_first_wx = curr_world_x;
                    refused_first_wy = itr_world_y;
                }
                refused_count++;
            }
            terrain_001_index = (square_is_valid == ST_TRUE) ? GET_2B_OFS(_world_maps, ((wp * WORLD_SIZE * 2) + (itr_world_y * WORLD_WIDTH * 2) + (curr_world_x * 2))) : 0;  /* CLAUDE */
            terrain_001_0 = GET_1B_OFS(m_terrain_lbx_001, (terrain_001_index * 2) + 0);
            animated_terrain_flag = ((terrain_001_0 & 0x80) != 0);  // ¿ prefer ((bitfield >> 7) & 0x01) - saves the CPU doing a full register-sized compare ?

            // HERE: Redraw_Map_Unexplored_Area() does not test m_draw_full or animated terrain type bit

            if( (map_draw_full == ST_TRUE) || (animated_terrain_flag != ST_TRUE) )
            {
                square_explored_flag = (square_is_valid == ST_TRUE) ? GET_SQUARE_EXPLORED(curr_world_x, itr_world_y, wp) : 0;  /* CLAUDE: integrity guard -- 0 draws no mask */

                if( (square_explored_flag != 0) && (square_explored_flag != 15) )
                {
                    unexplored_mask_pict_seg = unexplored_mask_seg[square_explored_flag];
                    assert(unexplored_mask_pict_seg != NULL);
                    Draw(itr_screen_x, itr_screen_y, unexplored_mask_pict_seg);
                }
            }

            itr_screen_x += SQUARE_WIDTH;
            itr_world_x += 1;
        }

        itr_screen_y += SQUARE_HEIGHT;
        itr_world_y += 1;
    }

    Integrity_Report_Refused_Squares("Draw_Map_Unexplored_Area", &refusing_squares, refused_count, refused_first_wx, refused_first_wy, wp);  /* CLAUDE */
}

// WZD o150p08
void Draw_Map_Cities(int16_t screen_x, int16_t screen_y, int16_t map_grid_width, int16_t map_grid_height, int16_t world_grid_x, int16_t world_grid_y, int16_t wp)
{
    int16_t itr_cities = 0;
    int16_t city_x = 0;
    int16_t city_y = 0;
    int16_t city_owner = 0;
    int16_t screen_start_x = 0;
    int16_t screen_start_y = 0;
    SAMB_ptr city_pict_seg = 0;
    int16_t city_size = 0;
    int16_t itr_color_remap = 0;

    if(current_screen == scr_City_Screen)
    {
        /* OGBUG: wrong clip window -- the City Screen's map is 5 x 5 squares at (215, 4), so the window should end at (314, 93), but these are the main map's
           width and height (239 and 179) added to its corner, so a city picture that crosses the map's edge is not clipped. Nothing shows, because
           the City Screen draws city_background_seg over everything right after Draw_Maps(). */
        Set_Window(215, 4, 454, 183);
    }
    else
    {
        Set_Window(0, 20, 239, 199);
    }

    for(itr_cities = 0; itr_cities < _cities; itr_cities++)
    {
        if(_CITIES[itr_cities].wp == wp)
        {
            city_x = _CITIES[itr_cities].wx;
            city_y = _CITIES[itr_cities].wy;
            // DELETEME  if(_square_explored[((wp * WORLD_SIZE) + (city_y * WORLD_WIDTH) + city_x)] != ST_FALSE)
            if(GET_SQUARE_EXPLORED(city_x, city_y, wp)!= ST_FALSE)
            {
                city_x = city_x - world_grid_x;  // translate to map relative coordinates
                if(city_x < 0) { city_x = city_x + WORLD_WIDTH; }
                city_y = city_y - world_grid_y;  // translate to map relative coordinates

                if((city_y + 1) >= 0)
                {
                    if(city_y - 1 < map_grid_height)
                    {
                        if((city_x + 1) >= 0)
                        {
                            if(city_x - 1 < map_grid_width)
                            {
                                city_owner = _CITIES[itr_cities].owner_idx;
                                screen_start_x = screen_x + (city_x * SQUARE_WIDTH) - CITY_PICTURE_OVERHANG;  // start 6 pixels early, to overdraw the City Picture
                                screen_start_y = screen_y + (city_y * SQUARE_HEIGHT) - CITY_PICTURE_OVERHANG;  // start 6 pixels early, to overdraw the City Picture

                                if(city_owner == NEUTRAL_PLAYER_IDX)
                                {
                                    /* OGBUG  tests == bs_Replaced (0): bs_NotBuilt (0xFF) and bs_Built (1) both take the walled picture, so every city shows walls; should test == bs_Built */
                                    if(_CITIES[itr_cities].bldg_status[CITY_WALLS] == bs_Replaced)
                                    {
                                        city_pict_seg = IMG_OVL_NoWall_City;  // CITYNOWA
                                    }
                                    else
                                    {
                                        city_pict_seg = IMG_OVL_Walled_City;
                                    }
                                    city_size = (_CITIES[itr_cities].population - 1) / CITY_PICTURE_POPULATION_STEP;
                                    if(city_size > MAX_CITY_PICTURE_FRAME) { city_size = MAX_CITY_PICTURE_FRAME; }
                                    Set_Animation_Frame(city_pict_seg, city_size);
                                    Draw_Picture_To_Bitmap(city_pict_seg, map_square_scratchpad_seg);
                                    for(itr_color_remap = 0; itr_color_remap < NUM_BANNER_REMAP_COLORS; itr_color_remap++)
                                    {
                                        Replace_Color(map_square_scratchpad_seg, BANNER_REMAP_COLOR_BASE + itr_color_remap, NEUTRAL_CITY_REMAP_COLOR_BASE + itr_color_remap);
                                    }
                                }
                                else
                                {
                                    /* OGBUG  tests == bs_Replaced (0): bs_NotBuilt (0xFF) and bs_Built (1) both take the walled picture, so every city shows walls; should test == bs_Built */
                                    if(_CITIES[itr_cities].bldg_status[CITY_WALLS] == bs_Replaced)
                                    {
                                        city_pict_seg = IMG_OVL_NoWall_City;  // CITYNOWA
                                    }
                                    else
                                    {
                                        city_pict_seg = IMG_OVL_Walled_City;  // MAPCITY
                                    }

                                    city_size = (_CITIES[itr_cities].population - 1) / CITY_PICTURE_POPULATION_STEP;
                                    if(city_size > MAX_CITY_PICTURE_FRAME) { city_size = MAX_CITY_PICTURE_FRAME; }
                                    Set_Animation_Frame(city_pict_seg, city_size);
                                    Draw_Picture_To_Bitmap(city_pict_seg, map_square_scratchpad_seg);
                                    for(itr_color_remap = 0; itr_color_remap < NUM_BANNER_REMAP_COLORS; itr_color_remap++)
                                    {
                                        Replace_Color(map_square_scratchpad_seg, BANNER_REMAP_COLOR_BASE + itr_color_remap, (city_banner_remap_colors[((_players[city_owner].banner_id * NUM_BANNER_REMAP_COLORS) + itr_color_remap)] - 1));
                                    }
                                }

                                Clipped_Draw_Bitmap_Sprite(screen_start_x, screen_start_y, map_square_scratchpad_seg);

                            }
                        }
                    }
                }
            }
        }
    }

}

/* CLAUDE */  /* the WZD dseg offset of banner_remap_colors[] (MOM_DAT.c: WZD dseg:00AA), the value Draw_Map_Towers() passes as a color */
#define WZD_DSEG_OFFSET_BANNER_REMAP_COLORS  0x00AA

// WZD o150p09
void Draw_Map_Towers(int16_t screen_x, int16_t screen_y, int16_t map_grid_width, int16_t map_grid_height, int16_t world_grid_x, int16_t world_grid_y, int16_t wp)
{
    int16_t itr_towers;
    int16_t tower_x;
    int16_t tower_y;
    uint8_t unexplored_flag;
    int16_t tower_owner_idx;
    int16_t start_x;
    int16_t start_y;
    int16_t itr_color_remap;

    for(itr_towers = 0; itr_towers < NUM_TOWERS; itr_towers++)
    {
        tower_x = _TOWERS[itr_towers].wx;
        tower_y = _TOWERS[itr_towers].wy;

        // DELETEME  unexplored_flag = _square_explored[(wp * WORLD_SIZE) + (tower_y * WORLD_WIDTH) + tower_x];
        unexplored_flag = GET_SQUARE_EXPLORED(tower_x, tower_y, wp);

        if(unexplored_flag != ST_FALSE)
        {
            tower_x = tower_x - world_grid_x;
            if(tower_x < 0) { tower_x = tower_x + WORLD_WIDTH; }
            tower_y = tower_y - world_grid_y;
            if( !(tower_y < 0) )
            {
                if(tower_y < map_grid_height)
                {
                    if( !(tower_x < 0) )
                    {
                        if(tower_x < map_grid_width)
                        {
                            tower_owner_idx = _TOWERS[itr_towers].owner_idx;
                            start_x = screen_x + (tower_x * SQUARE_WIDTH);
                            start_y = screen_y + (tower_y * SQUARE_HEIGHT);
                            if(tower_owner_idx == ST_UNDEFINED)
                            {
                                // SITES    unowned tower
                                Draw_Picture_To_Bitmap(tower_unowned_seg, map_square_scratchpad_seg);
                            }
                            else
                            {
                                // SITES    owned tower
                                Draw_Picture_To_Bitmap(tower_owned_seg, map_square_scratchpad_seg);
                                for(itr_color_remap = 0; itr_color_remap < NUM_BANNER_REMAP_COLORS; itr_color_remap++)
                                {
                                    /* OGBUG  the replacement color pushed is the ADDRESS banner_id * 5 + offset banner_remap_colors (dseg:00AA), not the byte stored there, and the same one for all five shades: an owned tower is painted flat in palette entry 0xAA / 0xAF / 0xB4 / 0xB9 / 0xBE / 0xC3 by banner, not in its owner's banner colors */
                                    /* HACK */  Replace_Color(map_square_scratchpad_seg, (224 + itr_color_remap), (uint8_t)(WZD_DSEG_OFFSET_BANNER_REMAP_COLORS + (_players[tower_owner_idx].banner_id * 5)));
                                }
                            }

                            Draw_Bitmap_Sprite(start_x, start_y, map_square_scratchpad_seg);

                        }
                    }
                }
            }
        }
    }

}

// WZD o150p10
/*
    Draws Lairs (but, not *Lairs* that Towers or Nodes)
*/
void Draw_Map_Lairs(int16_t screen_x, int16_t screen_y, int16_t map_grid_width, int16_t map_grid_height, int16_t world_grid_x, int16_t world_grid_y, int16_t wp)
{
    int16_t itr_lairs;
    int16_t lair_x;
    int16_t lair_y;
    uint8_t unexplored_flag;
    int16_t start_x;
    int16_t start_y;

    for(itr_lairs = 0; itr_lairs < NUM_LAIRS; itr_lairs++)
    {
        if(_LAIRS[itr_lairs].wp == wp)
        {
            if(_LAIRS[itr_lairs].intact == ST_TRUE)
            {
                if(_LAIRS[itr_lairs].type > lt_Sorcery_Node)
                {
                    lair_x = _LAIRS[itr_lairs].wx;
                    lair_y = _LAIRS[itr_lairs].wy;

                    // DELETEME  unexplored_flag = _square_explored[(wp * WORLD_SIZE) + (lair_y * WORLD_WIDTH) + lair_x];
                    unexplored_flag = GET_SQUARE_EXPLORED(lair_x, lair_y, wp);

                    if(unexplored_flag != ST_FALSE)
                    {
                        lair_x = lair_x - world_grid_x;
                        if(lair_x < 0) { lair_x = lair_x + WORLD_WIDTH; }
                        lair_y = lair_y - world_grid_y;
                        if( !(lair_y < 0) )
                        {
                            if(lair_y < map_grid_height)
                            {
                                if( !(lair_x < 0) )
                                {
                                    if( lair_x < map_grid_width)
                                    {
                                        start_x = screen_x + (lair_x * SQUARE_WIDTH);
                                        start_y = screen_y + (lair_y * SQUARE_HEIGHT);
                                        /*
                                        mov     ax, _SI_itr_lairs
                                        mov     dx, 18h
                                        imul    dx
                                        les     bx, [_LAIRS]
                                        add     bx, ax
                                        mov     al, [es:bx+s_LAIR.Type]
                                        cbw
                                        shl     ax, 1
                                        mov     bx, ax
                                        push    (IMG_OVL_EZ_Cave@ - (2*lt_Cave))[bx]
                                        push    (IMG_OVL_EZ_Cave@ - (2*lt_Cave))[bx] ; sa_FLIC_Header
                                        */
                                        // TODO(JimBalcomb,20230701): figure out what is going on with this approach to the pict seg
                                        /* CLAUDE */  /* the seven IMG_OVL_EZ_* words sit back to back at dseg:CBC4-CBD0, in lair-type order, so the asm reads them as one array indexed by type - lt_Cave; ReMoM declares them as seven separate SAMB_ptr, so the switch below stands in (HACK) */
                                        // FWIW, they are in the same order in the Data Segment, Init_Terrain(), and enum (though I assume the enum is derived)
                                        // No-Workie  Draw(start_x, start_y, (SAMB_ptr)(IMG_OVL_EZ_Cave + ((_LAIRS[itr_lairs].Type - lt_Cave) * sizeof(SAMB_ptr))));
                                        // No-Workie  Draw(start_x, start_y, IMG_OVL_EZ_Cave + 1);
                                        // Workie  Draw(start_x, start_y, IMG_OVL_EZ_Cave);
                                        /* HACK */  switch(_LAIRS[itr_lairs].type)
                                        {
                                            case lt_Cave: {           Draw(start_x, start_y, IMG_OVL_EZ_Cave);  } break;
                                            case lt_Dungeon: {        Draw(start_x, start_y, IMG_OVL_EZ_Dung);  } break;
                                            case lt_Ancient_Temple: { Draw(start_x, start_y, IMG_OVL_EZ_ATmpl); } break;
                                            case lt_Keep: {           Draw(start_x, start_y, IMG_OVL_EZ_AKeep); } break;
                                            case lt_Monster_Lair: {   Draw(start_x, start_y, IMG_OVL_EZ_MLair); } break;
                                            case lt_Ruins: {          Draw(start_x, start_y, IMG_OVL_EZ_Ruins); } break;
                                            case lt_Fallen_Temple: {  Draw(start_x, start_y, IMG_OVL_EZ_FTmpl); } break;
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

}

// WZD o150p11
void Draw_Map_Nodes(int16_t screen_x, int16_t screen_y, int16_t map_grid_width, int16_t map_grid_height, int16_t world_grid_x, int16_t world_grid_y, int16_t wp)
{
    uint32_t tmp_random_seed = 0;
    int16_t current_shear = 0;
    int16_t start_y = 0;
    int16_t start_x = 0;
    int16_t shear_array_idx = 0;
    SAMB_ptr node_anim_seg = NULL;
    int16_t niu_node_power = 0;
    int16_t itr = 0;
    int16_t node_owner_idx = 0;
    int16_t itr_nodes = 0;
    int8_t node_aura_world_x = 0;
    int8_t node_aura_world_y = 0;

    uint8_t node_owner_banner_idx;
    int8_t node_power;
    int8_t node_aura_map_x;
    int8_t node_aura_map_y;
    int16_t node_anim_frame_idx;

    for(itr_nodes = 0; itr_nodes < NUM_NODES; itr_nodes++)
    {
        if(wp != _NODES[itr_nodes].wp) { continue; }
        node_owner_idx = _NODES[itr_nodes].owner_idx;
        if(node_owner_idx == ST_UNDEFINED) { continue; }
        if(magic_set.show_node_owners != ST_TRUE) { continue; }
        node_owner_banner_idx = _players[node_owner_idx].banner_id;
        node_anim_seg = node_auras_seg[node_owner_banner_idx];
        node_power = _NODES[itr_nodes].power;
        for(itr = 0; itr < node_power; itr++)
        {
            node_aura_world_x = _NODES[itr_nodes].Aura_Xs[itr];
            node_aura_world_y = _NODES[itr_nodes].Aura_Ys[itr];
            if(GET_SQUARE_EXPLORED(node_aura_world_x, node_aura_world_y, wp) == ST_FALSE) { continue; }
            node_aura_map_x = (node_aura_world_x - world_grid_x);
            if(node_aura_map_x < 0) { node_aura_map_x += WORLD_WIDTH; }
            node_aura_map_y = (node_aura_world_y - world_grid_y);
            if(node_aura_map_y < 0) { continue; }
            if(node_aura_map_y >= map_grid_height) { continue; }
            if(node_aura_map_x < 0) { continue; }
            if(node_aura_map_x >= map_grid_width) { continue; }
            start_x = (screen_x + (node_aura_map_x * SQUARE_WIDTH));
            start_y = (screen_y + (node_aura_map_y * SQUARE_HEIGHT));
            node_anim_frame_idx = ((node_anim_ctr + itr) % 6);
            Set_Animation_Frame(node_anim_seg, node_anim_frame_idx);
            Draw(start_x, start_y, node_anim_seg);
        }
        if(!(_NODES[itr_nodes].flags & NF_WARPED)) { continue; }
        node_aura_map_x = _NODES[itr_nodes].Aura_Xs[0];
        node_aura_map_y = _NODES[itr_nodes].Aura_Ys[0];
        if(GET_SQUARE_EXPLORED(node_aura_map_x, node_aura_map_y, wp) == ST_FALSE) { continue; }
        node_aura_map_x = node_aura_map_x - world_grid_x;
        if(node_aura_map_x < 0) { node_aura_map_x += WORLD_WIDTH; }
        node_aura_map_y = node_aura_map_y - world_grid_y;
        if(node_aura_map_y < 0) { continue; }
        if(node_aura_map_y >= map_grid_height) { continue; }
        if(node_aura_map_x < 0) { continue; }
        if(node_aura_map_x >= map_grid_width) { continue; }
        start_x = screen_x + (node_aura_map_x * SQUARE_WIDTH);
        start_y = screen_y + (node_aura_map_y * SQUARE_HEIGHT);
        Set_Animation_Frame(node_warped_seg, 0);
        Draw_Picture_To_Bitmap(node_warped_seg, map_square_scratchpad_seg);
        Set_Animation_Frame(node_warped_seg, 0);
        Screen_Bitmap_Capture(start_x, start_y, start_x + 19, start_y + 17, node_warp_scratchpad_seg);
        if(terrain_anim_ctr >= 0)
        {
            /* OGBUG: this is entirely unnecessary here and will have no effect on what follows */
            warp_node_seed_save = Get_Random_Seed();
            for(shear_array_idx = 0; shear_array_idx < 20; shear_array_idx++)
            {
                current_shear = m_node_warp_shear_array[shear_array_idx];
                if(Random(4) == 1) { current_shear++; }
                if(Random(4) == 1) { current_shear--; }
                SETMIN(current_shear, -1);
                SETMAX(current_shear, 1);
                m_node_warp_shear_array[shear_array_idx] = current_shear;
            }
        }
        /* OGBUG: replacing the random seed is pointless here, as the function inbetween uses its own generator and can't be manipulated this way */
        tmp_random_seed = Get_Random_Seed();
        Set_Random_Seed(warp_node_seed_save);
        Vanish_Bitmap(node_warp_scratchpad_seg, 50);
        Set_Random_Seed(tmp_random_seed);
        Shear_Array_Bitmap_X(&m_node_warp_shear_array[0], node_warp_scratchpad_seg);
        Shear_Array_Bitmap_Y(&m_node_warp_shear_array[0], node_warp_scratchpad_seg);
        Mask_Out_Bitmap_With_Bitmap(0, 0, node_warp_scratchpad_seg, map_square_scratchpad_seg);
        Draw_Bitmap_Sprite(start_x, start_y, node_warp_scratchpad_seg);
    }
}

// WZD o150p12
/*
    draws Terrain Specials - Biota - Wild Game, Hunters Lodge, Nightshade
*/
void Draw_Map_Biota(int16_t screen_x, int16_t screen_y, int16_t map_grid_width, int16_t map_grid_height, int16_t world_grid_x, int16_t world_grid_y, int16_t wp)
{
    int16_t itr_screen_x;
    int16_t itr_screen_y;
    int16_t itr_world_x;
    int16_t itr_world_y;
    int16_t curr_world_x;
    uint8_t unexplored_area;
    int16_t itr_cities;
    int16_t has_city;
    int16_t terrain_special;
    int16_t terrain_flag;
    SAMB_ptr site_pict_seg;

    itr_screen_y = screen_y;
    itr_world_y = world_grid_y;
    while(world_grid_y + map_grid_height > itr_world_y)
    {
        itr_screen_x = screen_x;
        itr_world_x = world_grid_x;
        while(world_grid_x + map_grid_width > itr_world_x)
        {
            if(itr_world_x < WORLD_WIDTH) { curr_world_x = itr_world_x; }
            else { curr_world_x = itr_world_x - WORLD_WIDTH; }

            unexplored_area = GET_SQUARE_EXPLORED(curr_world_x, itr_world_y, wp);

            if(unexplored_area != ST_FALSE)
            {
                terrain_special = _map_square_terrain_specials[(wp * WORLD_SIZE_DB) + (itr_world_y * WORLD_WIDTH) + (curr_world_x)];

                terrain_flag = _map_square_flags[(wp * WORLD_SIZE_DB) + (itr_world_y * WORLD_WIDTH) + (curr_world_x)];

                if((terrain_flag & MSF_CORRUPTION) != 0)
                {
                    site_pict_seg = IMG_OVL_Corruption;
                    Draw(itr_screen_x, itr_screen_y, site_pict_seg);
                }

                if((terrain_special & TS_WILDGAME) != 0)
                {
                    has_city = ST_FALSE;
                    for(itr_cities = 0; itr_cities < _cities; itr_cities++)
                    {
                        if((_CITIES[itr_cities].wx == curr_world_x) && (_CITIES[itr_cities].wy == itr_world_y) && (_CITIES[itr_cities].wp == wp))
                        {
                            has_city = ST_TRUE;
                        }
                    }

                    if(has_city == ST_FALSE)
                    {
                        site_pict_seg = IMG_OVL_WildGame;
                        Draw(itr_screen_x, itr_screen_y, site_pict_seg);

                        if((terrain_special & TS_HUNTERSLODGE) != 0)
                        {
                            site_pict_seg = hunters_lodge_seg;
                            Draw(itr_screen_x, itr_screen_y, site_pict_seg);
                        }
                    }
                }

                if((terrain_special & TS_NIGHTSHADE) != 0)
                {
                    site_pict_seg = IMG_OVL_Nightshade;
                    Draw(itr_screen_x, itr_screen_y, site_pict_seg);
                }

            }
            itr_screen_x += SQUARE_WIDTH;
            itr_world_x += 1;
        }
        itr_screen_y += SQUARE_HEIGHT;
        itr_world_y += 1;
    }

}

// WZD o150p13
/*
    draws Terrain Specials - Minerals
*/
void Draw_Map_Minerals(int16_t screen_x, int16_t screen_y, int16_t map_grid_width, int16_t map_grid_height, int16_t world_grid_x, int16_t world_grid_y, int16_t wp)
{
    uint8_t * square_explored_ptr = NULL;
    uint8_t * terrain_specials_ptr;
    int16_t terrain_special;
    int16_t has_city;
    int16_t curr_world_x;
    int16_t itr_screen_x;
    int16_t itr_screen_y;
    int16_t itr_world_x;
    int16_t itr_world_y;
    int16_t itr_cities;
    uint8_t unexplored_area;  // DNE in Dasm
    SAMB_ptr site_pict_seg;  // DNE in Dasm

    itr_screen_y = screen_y;

    itr_world_y = world_grid_y;

    while(world_grid_y + map_grid_height > itr_world_y)
    {
        itr_screen_x = screen_x;

        terrain_specials_ptr = (uint8_t *)(_map_square_terrain_specials + (wp * WORLD_SIZE) + (itr_world_y * WORLD_WIDTH));

        square_explored_ptr = (uint8_t *)(_square_explored + (wp * WORLD_SIZE) + (itr_world_y * WORLD_WIDTH));

        itr_world_x = world_grid_x;

        while(world_grid_x + map_grid_width > itr_world_x)
        {

            if(itr_world_x < WORLD_WIDTH)
            {

                curr_world_x = itr_world_x;

            }
            else
            {

                curr_world_x = itr_world_x - WORLD_WIDTH;

            }

            unexplored_area = *(square_explored_ptr + curr_world_x);

            if(unexplored_area != ST_FALSE)
            {

                terrain_special = (((int16_t)*(terrain_specials_ptr + curr_world_x)) & 0x0F);

                if(terrain_special != 0)
                {

                    has_city = 0;

                    for(itr_cities = 0; itr_cities < _cities; itr_cities++)
                    {

                        if((_CITIES[itr_cities].wx == curr_world_x) && (_CITIES[itr_cities].wy == itr_world_y) && (_CITIES[itr_cities].wp == wp))
                        {

                            has_city = 1;

                        }

                    }

                    if(has_city == 0)
                    {

                        site_pict_seg = mineral_site_segs[terrain_special];

                        Draw(itr_screen_x, itr_screen_y, site_pict_seg);

                    }

                }

            }

            itr_screen_x += SQUARE_WIDTH;

            itr_world_x += 1;

        }

        itr_screen_y += SQUARE_HEIGHT;

        itr_world_y += 1;

    }

}

// WZD o150p14
void Draw_Map_Roads(int16_t screen_x, int16_t screen_y, int16_t map_grid_width, int16_t map_grid_height, int16_t world_grid_x, int16_t world_grid_y, int16_t wp)
{
    int16_t itr_screen_x = 0;
    int16_t itr_screen_y = 0;
    int16_t itr_world_x = 0;
    int16_t itr_world_y = 0;
    int16_t curr_world_x = 0;
    uint8_t unexplored_area = 0;
    uint8_t * terrain_flags_table_sgmt = 0;
    int16_t terrain_flags_table_ofst = 0;
    uint8_t has_road = 0;
    uint8_t has_eroad = 0;
    int16_t itr_cities = 0;
    int16_t has_city = 0;

    itr_screen_y = screen_y;
    itr_world_y = world_grid_y;
    while(world_grid_y + map_grid_height > itr_world_y)
    {
        itr_screen_x = screen_x;
        itr_world_x = world_grid_x;
        while(world_grid_x + map_grid_width > itr_world_x)
        {
            if(itr_world_x < WORLD_WIDTH) { curr_world_x = itr_world_x; }
            else { curr_world_x = itr_world_x - WORLD_WIDTH; }

            unexplored_area = GET_SQUARE_EXPLORED(curr_world_x, itr_world_y, wp);
            if(unexplored_area != ST_FALSE)
            {
                terrain_flags_table_sgmt = (uint8_t *)_map_square_flags;
                terrain_flags_table_ofst = (wp * WORLD_SIZE) + ((itr_world_y - 1) * WORLD_WIDTH) + (curr_world_x - 1);
                // -------------
                // |  0|  1|  2|
                // -------------
                // | 60| 61| 62|
                // -------------
                // |120|121|122|
                // -------------
                // test order: N, NE, E, SE, S, SW, W, NW  (1, 2, 62, 122, 121, 120, 60, 0)

                has_road = (*(terrain_flags_table_sgmt + terrain_flags_table_ofst + 61) & 0x08); /* Road Flag */
                if(has_road != 0)
                {
                    has_eroad = (*(terrain_flags_table_sgmt + terrain_flags_table_ofst + 61) & 0x10); /* Enchanted Road Flag */
                    if(has_eroad == 0)
                    {
                        if((*(terrain_flags_table_sgmt + terrain_flags_table_ofst +   1) & 0x08) != 0)
                        {
                            Draw(itr_screen_x, itr_screen_y, roads_seg[0]);
                        }
                        if((*(terrain_flags_table_sgmt + terrain_flags_table_ofst +   2) & 0x08) != 0)
                        {
                            Draw(itr_screen_x, itr_screen_y, roads_seg[1]);
                        }
                        if((*(terrain_flags_table_sgmt + terrain_flags_table_ofst +  62) & 0x08) != 0)
                        {
                            Draw(itr_screen_x, itr_screen_y, roads_seg[2]);
                        }
                        if((*(terrain_flags_table_sgmt + terrain_flags_table_ofst + 122) & 0x08) != 0)
                        {
                            Draw(itr_screen_x, itr_screen_y, roads_seg[3]);
                        }
                        if((*(terrain_flags_table_sgmt + terrain_flags_table_ofst + 121) & 0x08) != 0)
                        {
                            Draw(itr_screen_x, itr_screen_y, roads_seg[4]);
                        }
                        if((*(terrain_flags_table_sgmt + terrain_flags_table_ofst + 120) & 0x08) != 0)
                        {
                            Draw(itr_screen_x, itr_screen_y, roads_seg[5]);
                        }
                        if((*(terrain_flags_table_sgmt + terrain_flags_table_ofst +  60) & 0x08) != 0)
                        {
                            Draw(itr_screen_x, itr_screen_y, roads_seg[6]);
                        }
                        if((*(terrain_flags_table_sgmt + terrain_flags_table_ofst +   0) & 0x08) != 0)
                        {
                            Draw(itr_screen_x, itr_screen_y, roads_seg[7]);
                        }                        
                    }
                    else
                    {
                        if((*(terrain_flags_table_sgmt + terrain_flags_table_ofst +   1) & 0x08) != 0)
                        {
                            Set_Animation_Frame(eroads_seg[0], road_anim_ctr);
                            Draw(itr_screen_x, itr_screen_y, eroads_seg[0]);
                        }
                        if((*(terrain_flags_table_sgmt + terrain_flags_table_ofst +   2) & 0x08) != 0)
                        {
                            Set_Animation_Frame(eroads_seg[1], road_anim_ctr);
                            Draw(itr_screen_x, itr_screen_y, eroads_seg[1]);
                        }
                        if((*(terrain_flags_table_sgmt + terrain_flags_table_ofst +  62) & 0x08) != 0)
                        {
                            Set_Animation_Frame(eroads_seg[2], road_anim_ctr);
                            Draw(itr_screen_x, itr_screen_y, eroads_seg[2]);
                        }
                        if((*(terrain_flags_table_sgmt + terrain_flags_table_ofst + 122) & 0x08) != 0)
                        {
                            Set_Animation_Frame(eroads_seg[3], road_anim_ctr);
                            Draw(itr_screen_x, itr_screen_y, eroads_seg[3]);
                        }
                        if((*(terrain_flags_table_sgmt + terrain_flags_table_ofst + 121) & 0x08) != 0)
                        {
                            Set_Animation_Frame(eroads_seg[4], road_anim_ctr);
                            Draw(itr_screen_x, itr_screen_y, eroads_seg[4]);
                        }
                        if((*(terrain_flags_table_sgmt + terrain_flags_table_ofst + 120) & 0x08) != 0)
                        {
                            Set_Animation_Frame(eroads_seg[5], road_anim_ctr);
                            Draw(itr_screen_x, itr_screen_y, eroads_seg[5]);
                        }
                        if((*(terrain_flags_table_sgmt + terrain_flags_table_ofst +  60) & 0x08) != 0)
                        {
                            Set_Animation_Frame(eroads_seg[6], road_anim_ctr);
                            Draw(itr_screen_x, itr_screen_y, eroads_seg[6]);
                        }
                        if((*(terrain_flags_table_sgmt + terrain_flags_table_ofst +   0) & 0x08) != 0)
                        {
                            Set_Animation_Frame(eroads_seg[7], road_anim_ctr);
                            Draw(itr_screen_x, itr_screen_y, eroads_seg[7]);
                        }                        
                    }

                }
            }

            itr_screen_x += SQUARE_WIDTH;
            itr_world_x += 1;
        }

        itr_screen_y += SQUARE_HEIGHT;
        itr_world_y += 1;
    }

}

// WZD o150p15
/*
includes specific handling for 3x3 maps - 'City Screen', etc.

*/
void Draw_Map_Units(int16_t screen_x, int16_t screen_y, int16_t map_grid_width, int16_t map_grid_height, int16_t world_grid_x, int16_t world_grid_y)
{
    int16_t map_start_x = 0;
    int16_t map_start_y = 0;
    int16_t itr_screen_x = 0;
    int16_t itr_screen_y = 0;
    int16_t itr_map_x = 0;
    int16_t itr_map_y = 0;
    int16_t unit_idx = 0;
    int16_t entities_index = 0;

    if(map_grid_width == 3)
    {
        map_start_x = world_grid_x - _map_x;
        if(map_start_x < 0) { map_start_x = map_start_x + WORLD_WIDTH; }
        if(map_start_x >= WORLD_WIDTH) { map_start_x = map_start_x - WORLD_WIDTH; }
        map_start_y = world_grid_y - _map_y;
    }
    else
    {
        map_start_x = 0;
        map_start_y = 0;
    }

    itr_screen_y = screen_y;
    itr_map_y = 0;
    while(itr_map_y < map_grid_height)
    {
        itr_screen_x = screen_x;
        itr_map_x = 0;
        while(itr_map_x < map_grid_width)
        {
            // unit_idx = entities_on_movement_map[ ((itr_map_y + map_start_y) * MAP_WIDTH) + (itr_map_x + map_start_x) ];
            entities_index = (((itr_map_y + map_start_y) * MAP_WIDTH) + (itr_map_x + map_start_x));
            unit_idx = entities_on_movement_map[entities_index];

            if((unit_idx != ST_UNDEFINED) && (unit_idx < MAX_UNIT_COUNT)) { Draw_Unit_Picture(itr_screen_x, itr_screen_y, unit_idx, 2); }

            itr_screen_x += SQUARE_WIDTH;
            itr_map_x += 1;
        }

        itr_screen_y += SQUARE_HEIGHT;
        itr_map_y += 1;
    }

/* CLAUDE */  // The commented-out block below is only a for() form of the two while() loops above; Borland emits the same code for both (asm: init; jmp test; body; increment; test), so there is nothing to port.
// TODO      for(itr_screen_y = screen_y, itr_map_y = 0; itr_map_y < map_grid_height; itr_screen_y += SQUARE_HEIGHT, itr_map_y++)
// TODO      {
// TODO          
// TODO          for(itr_screen_x = screen_x, itr_map_x = 0; itr_map_x < map_grid_width; itr_screen_x += SQUARE_WIDTH, itr_map_x++)
// TODO          {
// TODO  
// TODO              entities_index = (((itr_map_y + map_start_y) * MAP_WIDTH) + (itr_map_x + map_start_x));
// TODO  
// TODO              unit_idx = entities_on_movement_map[entities_index];
// TODO  
// TODO              if(
// TODO                  (unit_idx != ST_UNDEFINED)
// TODO                  &&
// TODO                  (unit_idx < MAX_UNIT_COUNT)
// TODO              )
// TODO              {
// TODO  
// TODO                  Draw_Unit_Picture(itr_screen_x, itr_screen_y, unit_idx, 2);
// TODO  
// TODO              }
// TODO  
// TODO          }
// TODO  
// TODO      }

}


// WZD o150p16
// "Reduced Map"/"World Window"
/*
Elsewhere, Draw_Reduced_Map_Window() is called to call Draw_Bitmap_Sprite() on _reduced_map_seg
*/
void Create_Reduced_Map_Picture(int16_t minimap_start_x, int16_t minimap_start_y, int16_t wp, byte_ptr minimap_pict_seg, int16_t minimap_width, int16_t minimap_height, int16_t mark_x, int16_t mark_y, int16_t mark_flag)
{
    int16_t terrain_type_idx_base = 0;
    int16_t terrain_type_idx = 0;
    uint8_t * explore_data_ptr = 0;
    uint8_t * world_data_ptr = 0;
    uint8_t * minimap_pict_data_ptr = 0;
    int16_t itr_minimap_height = 0;
    int16_t itr_minimap_width = 0;
    int16_t minimap_square_y = 0;
    int16_t minimap_square_x = 0;
    int8_t explored_flag = 0;
    uint8_t minimap_terrain_color = 0;
    int16_t itr_cities = 0;
    int16_t city_world_x = 0;
    int16_t city_world_y = 0;
    int16_t city_minimap_x = 0;
    int16_t city_minimap_y = 0;
    int16_t city_owner_idx = 0;
    int16_t mark_minimap_x = 0;
    int16_t mark_minimap_y = 0;
    uint8_t square_explored_flag = 0;  // DNE in Dasm
    int16_t minimap_square_y_gte_zero = 0;  // DNE in Dasm
    int16_t minimap_square_y_lt_world_height = 0;  // DNE in Dasm

    if(wp == 0) { terrain_type_idx_base = 0; } else { terrain_type_idx_base = NUM_TERRAIN_TYPES; }

    explore_data_ptr = (_square_explored + (wp * WORLD_SIZE));
    world_data_ptr = (_world_maps + (wp * WORLD_SIZE_DW));
    minimap_pict_data_ptr = minimap_pict_seg + SZ_PARAGRAPH_B;  // +1 segment (paragraph), for the animation/picture/bitmap header

    Create_Filled_Bitmap(minimap_width, minimap_height, minimap_pict_seg, ST_BLACK);
    
    for(itr_minimap_height = 0; itr_minimap_height < minimap_height; itr_minimap_height++)
    {
        for(itr_minimap_width = 0; itr_minimap_width < minimap_width; itr_minimap_width++)
        {
            minimap_square_y = (itr_minimap_height + minimap_start_y);
            minimap_square_x = (itr_minimap_width + minimap_start_x);
            if(minimap_square_x < 0) { minimap_square_x += WORLD_WIDTH; }
            if(minimap_square_x >= WORLD_WIDTH) { minimap_square_x -= WORLD_WIDTH; }
            if(
                (minimap_square_y >= 0)
                &&
                (minimap_square_y < WORLD_HEIGHT)
                &&
                (*(explore_data_ptr + (minimap_square_y * WORLD_WIDTH) + minimap_square_x) != ST_FALSE)
            )
            {
                terrain_type_idx = GET_2B_OFS(world_data_ptr, ((minimap_square_y * 120) + (minimap_square_x * 2)));
                terrain_type_idx += terrain_type_idx_base;
                minimap_terrain_color = terrain_minimap_colors[terrain_type_idx];
                *(minimap_pict_data_ptr + ((itr_minimap_width * minimap_height) + itr_minimap_height)) = minimap_terrain_color;
            }
        }
    }

    /*
        BEGIN: Loop Cities
    */
    for(itr_cities = 0; itr_cities < _cities; itr_cities++)
    {
        if(_CITIES[itr_cities].wp == wp)
        {
            city_world_x = _CITIES[itr_cities].wx;
            city_world_y = _CITIES[itr_cities].wy;
            if(*(explore_data_ptr + (city_world_y * WORLD_WIDTH) + city_world_x) != ST_FALSE)
            {
                city_minimap_x = city_world_x - minimap_start_x;
                if(city_minimap_x < 0) { city_minimap_x += WORLD_WIDTH; }
                city_minimap_y = city_world_y - minimap_start_y;
                if(city_minimap_y >= 0)
                {
                    if(city_minimap_y < minimap_height)
                    {
                        if(city_minimap_x >= 0)
                        {
                            if(city_minimap_x < minimap_width)
                            {
                                city_owner_idx = _CITIES[itr_cities].owner_idx;
                                if(city_owner_idx == NEUTRAL_PLAYER_IDX)
                                {
                                    *(minimap_pict_data_ptr + ((city_minimap_x * minimap_height) + city_minimap_y)) = minimap_neutral_color;
                                }
                                else
                                {
                                    *(minimap_pict_data_ptr + ((city_minimap_x * minimap_height) + city_minimap_y)) = minimap_banner_colors[_players[city_owner_idx].banner_id];
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    /*
        END: Loop Cities
    */

    if(mark_flag != ST_FALSE)
    {
        mark_minimap_x = mark_x - minimap_start_x;
        mark_minimap_y = mark_y - minimap_start_y;
        if(mark_minimap_x < 0) { mark_minimap_x += WORLD_WIDTH; }
        if(mark_minimap_x >= WORLD_WIDTH) { mark_minimap_x -= WORLD_WIDTH; }
        if(mark_minimap_y < 0) { mark_minimap_y += WORLD_HEIGHT; }
        /* OGBUG  a mark y past the bottom (>= WORLD_HEIGHT) is corrected on x (sub si, e_WORLD_HEIGHT): y stays out of range and the dot is not drawn, and x is shifted by 40 */
        if(mark_minimap_y >= WORLD_HEIGHT) { mark_minimap_x -= WORLD_HEIGHT; }
        if((mark_minimap_y >= 0) && (mark_minimap_y < minimap_height) && (mark_minimap_x >= 0) && (mark_minimap_x < minimap_width))
        {
            *(minimap_pict_data_ptr + ((mark_minimap_x * minimap_height) + mark_minimap_y)) = MINIMAP_MARK_COLOR;
        }
    }

}


// WZD o150p17
/*
OON XREF:
Cartograph_Screen()
    |-> Cartograph_Screen_Draw()
    |-> Draw_Cartographer_Map()
        |-> Draw_Cartographer_Map_Terrain(flag, cartograph_seg);
~ Draw_Map_Terrain()
*/
void Draw_Cartographer_Map_Terrain(int16_t cartograph_plane, SAMB_ptr cartograph_seg)
{
    byte_ptr ptr_cartograph_pict_palette = 0;
    byte_ptr ptr_current_palette = 0;
    SAMB_ptr cartograph_pict = 0;
    int16_t itr_colors = 0;
    int16_t square_explored_flag = 0;
    int16_t Color_Intensity = 0;
    byte_ptr terrain_pict_seg = 0;
    int16_t itr_world_height = 0;
    int16_t Map_Start_Offset = 0;
    uint16_t itr_palette = 0;
    int16_t terrain_000_elpn = 0;
    int16_t terrain_type = 0;
    int16_t l_terrain_001_0 = 0;
    int16_t l_terrain_001_1 = 0;  /* m_terrain_001_1 in the Dasm (dw global, written and read only here and in Draw_Map_Terrain) */
    int16_t itr_world_width = 0;
    byte_ptr src_sgmt = 0;
    byte_ptr dst_sgmt = 0;
    int16_t dst_ofst = 0;

    cartograph_pict = (cartograph_seg + (16 * SZ_PARAGRAPH_B));  /* cartograph_seg + 16 paragraphs; the first 256 bytes are the color LUT */
    Create_Blank_Bitmap(240, 160, cartograph_pict);  // (WORLD_WIDTH * 4) x (WORLD_HEIGHT * 4)
    ptr_current_palette = current_palette;
    ptr_cartograph_pict_palette = cartograph_seg;

    itr_colors = 0;
    itr_palette = 0;
    while(itr_palette < 768)
    {
        if(itr_colors == 102)
        {
            ptr_cartograph_pict_palette[itr_colors] = ST_TRANSPARENT;
        }
        else if(itr_colors == 103)
        {
            ptr_cartograph_pict_palette[itr_colors] = ST_TRANSPARENT;
        }
        else
        {
            Color_Intensity = ((ptr_current_palette[itr_palette] + ptr_current_palette[(itr_palette + 1)]) + (ptr_current_palette[(itr_palette + 2)] / 2));
            ptr_cartograph_pict_palette[itr_colors] = (uint8_t)(224 + (Color_Intensity / 5));
        }
        itr_colors += 1;
        itr_palette += 3;
    }

    terrain_000_elpn = ST_UNDEFINED;
    Map_Start_Offset = (256 /* (color LUT) */ + 16 /* (picture header) */);
    for(itr_world_width = 0; itr_world_width < WORLD_WIDTH; itr_world_width++)
    {
        for(itr_world_height = 0; itr_world_height < WORLD_HEIGHT; itr_world_height++)
        {
            if(GET_SQUARE_EXPLORED(itr_world_width, itr_world_height, cartograph_plane) != UNEXPLORED)
            {
                terrain_type = GET_2B_OFS(_world_maps, ((cartograph_plane * WORLD_SIZE * 2) + (itr_world_height * WORLD_WIDTH * 2) + (itr_world_width * 2)));
                l_terrain_001_0 = 0;
                l_terrain_001_0 = GET_1B_OFS(m_terrain_lbx_001, ((terrain_type * 2) + 0));
                l_terrain_001_1 = GET_1B_OFS(m_terrain_lbx_001, ((terrain_type * 2) + 1));
                if((l_terrain_001_0 & 0x80) != 0)
                {
                    l_terrain_001_1 += terrain_anim_ctr;
                    l_terrain_001_0 = (l_terrain_001_0 & 0x7F);
                }

                /* OGBUG: redundant -- terrain_000_elpn is never updated, so every square maps the pages again */
                terrain_pict_seg = (EMS_PFBA + (l_terrain_001_1 * 384));  // 24 paragraphs per picture
                if(terrain_000_elpn != l_terrain_001_0) { Fast_Map_EMM_Frame(l_terrain_001_0, EmmHndl_TERRAIN); }

                src_sgmt = (terrain_pict_seg + SZ_FLIC_HDR);  /* terrain_pict_seg + 1 paragraph: the 20x18 picture data, column-major */
                dst_sgmt = cartograph_seg;  /* also the color LUT: mov al, [es:bx] */
                dst_ofst = Map_Start_Offset;

                dst_sgmt[dst_ofst++] = dst_sgmt[src_sgmt[0x000]];
                dst_sgmt[dst_ofst++] = dst_sgmt[src_sgmt[0x005]];
                dst_sgmt[dst_ofst++] = dst_sgmt[src_sgmt[0x00A]];
                dst_sgmt[dst_ofst++] = dst_sgmt[src_sgmt[0x00F]];
                dst_ofst += 156;
                dst_sgmt[dst_ofst++] = dst_sgmt[src_sgmt[0x05A]];
                dst_sgmt[dst_ofst++] = dst_sgmt[src_sgmt[0x05F]];
                dst_sgmt[dst_ofst++] = dst_sgmt[src_sgmt[0x064]];
                dst_sgmt[dst_ofst++] = dst_sgmt[src_sgmt[0x069]];
                dst_ofst += 156;
                dst_sgmt[dst_ofst++] = dst_sgmt[src_sgmt[0x0B4]];
                dst_sgmt[dst_ofst++] = dst_sgmt[src_sgmt[0x0B9]];
                dst_sgmt[dst_ofst++] = dst_sgmt[src_sgmt[0x0BE]];
                dst_sgmt[dst_ofst++] = dst_sgmt[src_sgmt[0x0C3]];
                dst_ofst += 156;
                dst_sgmt[dst_ofst++] = dst_sgmt[src_sgmt[0x10E]];
                dst_sgmt[dst_ofst++] = dst_sgmt[src_sgmt[0x113]];
                dst_sgmt[dst_ofst++] = dst_sgmt[src_sgmt[0x118]];
                dst_sgmt[dst_ofst++] = dst_sgmt[src_sgmt[0x11D]];
            }
            Map_Start_Offset += 4;
        }
        Map_Start_Offset += 480;
    }

    Map_Start_Offset = 0;
    for(itr_world_width = 0; itr_world_width < WORLD_WIDTH; itr_world_width++)
    {
        for(itr_world_height = 0; itr_world_height < WORLD_HEIGHT; itr_world_height++)
        {
            square_explored_flag = GET_SQUARE_EXPLORED(itr_world_width, itr_world_height, cartograph_plane);
            if(square_explored_flag != UNEXPLORED)
            {
                if(square_explored_flag != EXPLORED)
                {
                    dst_ofst = Map_Start_Offset;
                    dst_sgmt = cartograph_pict;
                    switch(square_explored_flag - 1)
                    {
                    case 0x0:
                    {
                        dst_sgmt[(dst_ofst + 16)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 176)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 336)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 496)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 497)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 498)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 499)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 337)] = ST_TRANSPARENT;
                    }
                    break;
                    case 0x1:
                    {
                        dst_sgmt[(dst_ofst + 19)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 179)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 339)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 496)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 497)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 498)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 499)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 338)] = ST_TRANSPARENT;
                    }
                    break;
                    case 0x2:
                    {
                        dst_sgmt[(dst_ofst + 496)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 497)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 498)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 499)] = ST_TRANSPARENT;
                    }
                    break;
                    case 0x3:
                    {
                        dst_sgmt[(dst_ofst + 16)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 17)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 18)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 19)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 179)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 339)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 499)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 178)] = ST_TRANSPARENT;
                    }
                    break;
                    case 0x4:
                    {
                        dst_sgmt[(dst_ofst + 19)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 496)] = ST_TRANSPARENT;
                    }
                    break;
                    case 0x5:
                    {
                        dst_sgmt[(dst_ofst + 19)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 179)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 339)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 499)] = ST_TRANSPARENT;
                    }
                    break;
                    case 0x6:
                    {
                        dst_sgmt[(dst_ofst + 499)] = ST_TRANSPARENT;
                    }
                    break;
                    case 0x7:
                    {
                        dst_sgmt[(dst_ofst + 16)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 17)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 18)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 19)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 176)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 336)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 496)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 177)] = ST_TRANSPARENT;
                    }
                    break;
                    case 0x8:
                    {
                        dst_sgmt[(dst_ofst + 16)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 176)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 336)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 496)] = ST_TRANSPARENT;
                    }
                    break;
                    case 0x9:
                    {
                        dst_sgmt[(dst_ofst + 16)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 499)] = ST_TRANSPARENT;
                    }
                    break;
                    case 0xA:
                    {
                        dst_sgmt[(dst_ofst + 19)] = ST_TRANSPARENT;
                    }
                    break;
                    case 0xB:
                    {
                        dst_sgmt[(dst_ofst + 16)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 17)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 18)] = ST_TRANSPARENT;
                        dst_sgmt[(dst_ofst + 19)] = ST_TRANSPARENT;
                    }
                    break;
                    case 0xC:
                    {
                        dst_sgmt[(dst_ofst + 16)] = ST_TRANSPARENT;
                    }
                    break;
                    case 0xD:
                    {
                        dst_sgmt[(dst_ofst + 496)] = ST_TRANSPARENT;
                    }
                    break;
                    }
                }
            }
            Map_Start_Offset += 4;
        }
        Map_Start_Offset += 480;
    }
}

// WZD o150p18
// sub_DAFF4()
/*
vs.
Terrain.c
...
    // WZD o161p24
    / *
        regularly used as 'Square is Ocean-Terrain'
        also used as 'Square is Shore'

    WZD o161p22
    TILE_IsAISailable()
    WZD o161p24
    TILE_IsSailable()
    WZD o161p39
    Square_Is_Water()
    Square_Is_Sailable2() tests ranges, not only tt_OceanAnim: the FALSE ranges are tt_BugGrass (1) and land, rivers included (162-196, 233-451, the 4-way
    rivers 468-472, 602+), so no water square is unsailable.

    * /
    int16_t Square_Is_Sailable(int16_t wx, int16_t wy, int16_t wp)

What is the difference, if any, between
// WZD o161p24  Terrain.c  Square_Is_Sailable()
and
// WZD o150p18  MainScr_Maps.c  Square_Is_Sailable2()
?
It returns exactly what Square_Is_Sailable does for every terrain value:
Terrain Index   Sailable?
0               TRUE
1               FALSE
2-161           TRUE
162-196         FALSE
197-232         TRUE
233-451         FALSE
452-467         TRUE
468-472         FALSE
473-601         TRUE
602+            FALSE
So it's the same test written with ranges instead of the descending chain.
*/
int16_t Square_Is_Sailable2(int16_t wx, int16_t wy, int16_t wp)
{
    int16_t terrain_type = 0;
    uint16_t raw_terrain = 0;

    raw_terrain = *(uint16_t /* far */ *)(_world_maps + (wp * WORLD_SIZE * 2) + (wy * WORLD_WIDTH * 2) + (wx * 2));
    terrain_type = (int16_t)(raw_terrain % (uint16_t)NUM_TERRAIN_TYPES);

    if(terrain_type == tt_BugGrass) { return ST_FALSE; }

    if(terrain_type < tt_Grasslands1) { return ST_TRUE; }

    if(terrain_type > tt_RiverM_end && terrain_type < tt_Rivers_1st) { return ST_TRUE; }

    if(terrain_type > tt_Desert_Lst && terrain_type < tt_4WRiver1) { return ST_TRUE; }

    if(terrain_type > tt_4WRiver5 && terrain_type < tt_Tundra_1st) { return ST_TRUE; }

    return ST_FALSE;
}
