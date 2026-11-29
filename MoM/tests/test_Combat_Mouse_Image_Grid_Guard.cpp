// Combat_Screen_Assign_Mouse_Images() (WZD o113p01) and Vortex_Move_Screen_Assign_Mouse_Images() (WZD o133p16) scan the combat grid under the
// pointer only above the bottom GUI. Both asm guards are `mov ax, [bp+pointer_offset]; add ax, 168; cmp ax, [bp+screen_y]; jg <scan>`:
// the scan runs for screen_y < 172 (pointer y < 168). The reconstruction had `screen_y <= 172`, so pointer y 168 still scanned the grid.

#include <gtest/gtest.h>

#include <cstring>

#ifdef __cplusplus
extern "C" {
#endif
#include "../../MoX/src/MOM_DAT.h"
#include "../../MoX/src/MOM_DEF.h"
#include "../../MoX/src/MOX_DEF.h"
#include "../../MoX/src/Mouse.h"
#include "../src/CMBMAGIC.h"
#include "../src/Combat.h"
#include "../src/SPELLDEF.h"
#include "../src/Spells133.h"
#ifdef __cplusplus
}
#endif

// Pointer (158, y) + 4 -> screen (162, y + 4). For y = 167 and y = 168 both land on combat grid square (15, 15).
static const int16_t TEST_POINTER_X = 158;
static const int16_t TEST_CGX = 15;
static const int16_t TEST_CGY = 15;
static const int16_t TEST_FLAG_SENTINEL = 7;  // neither ST_TRUE nor ST_FALSE: still 7 means the grid scan did not run

class Combat_Mouse_Image_Grid_Guard_test : public ::testing::Test
{
protected:
    int8_t test_action_map[COMBAT_GRID_HEIGHT][COMBAT_GRID_WIDTH];
    struct s_BATTLE_UNIT test_battle_units[1];
    struct s_UNIT test_units[1];
    struct s_MAGIC_VORTEX test_vortexes[1];
    struct s_mouse_list test_mouse_list[1];

    int8_t * saved_action_map[COMBAT_GRID_HEIGHT];
    struct s_BATTLE_UNIT * saved_battle_units = nullptr;
    struct s_UNIT * saved_units = nullptr;
    struct s_MAGIC_VORTEX * saved_vortexes = nullptr;
    struct s_mouse_list * saved_mouse_grid = nullptr;
    int16_t saved_vortex_count = 0;
    int16_t saved_target_type = 0;
    int16_t saved_pointer_x = 0;
    int16_t saved_pointer_y = 0;

    void SetUp() override
    {
        memcpy(saved_action_map, g_combat_grid_action_map, sizeof(saved_action_map));
        saved_battle_units = battle_units;
        saved_units = _UNITS;
        saved_vortexes = _vortexes;
        saved_mouse_grid = _combat_mouse_grid;
        saved_vortex_count = _vortex_count;
        saved_target_type = _combat_spell_target_type;
        saved_pointer_x = pointer_x;
        saved_pointer_y = pointer_y;

        memset(test_action_map, -1, sizeof(test_action_map));
        memset(test_battle_units, 0, sizeof(test_battle_units));
        memset(test_units, 0, sizeof(test_units));
        memset(test_vortexes, 0, sizeof(test_vortexes));
        memset(test_mouse_list, 0, sizeof(test_mouse_list));
        for(int itr = 0; itr < COMBAT_GRID_HEIGHT; itr++)
        {
            g_combat_grid_action_map[itr] = &test_action_map[itr][0];
        }
        test_action_map[TEST_CGY][TEST_CGX] = 0;  // battle unit 0 stands on the square under the pointer
        test_battle_units[0].controller_idx = HUMAN_PLAYER_IDX + 1;
        test_vortexes[0].cgx = TEST_CGX;
        test_vortexes[0].cgy = TEST_CGY;
        battle_units = &test_battle_units[0];
        _UNITS = &test_units[0];
        _vortexes = &test_vortexes[0];
        _combat_mouse_grid = &test_mouse_list[0];
        _vortex_count = 0;
        _combat_spell_target_type = cstt_EnemyUnit;
        frame_scanned_flag = TEST_FLAG_SENTINEL;
    }

    void TearDown() override
    {
        memcpy(g_combat_grid_action_map, saved_action_map, sizeof(saved_action_map));
        battle_units = saved_battle_units;
        _UNITS = saved_units;
        _vortexes = saved_vortexes;
        _combat_mouse_grid = saved_mouse_grid;
        _vortex_count = saved_vortex_count;
        _combat_spell_target_type = saved_target_type;
        pointer_x = saved_pointer_x;
        pointer_y = saved_pointer_y;
        frame_scanned_flag = ST_FALSE;
    }
};

TEST_F(Combat_Mouse_Image_Grid_Guard_test, SpellTargetScansGridAtPointerY167)
{
    pointer_x = TEST_POINTER_X;
    pointer_y = 167;
    Combat_Screen_Assign_Mouse_Images();
    EXPECT_EQ(frame_scanned_flag, ST_TRUE);
    EXPECT_EQ(frame_scanned_cgx, TEST_CGX);
    EXPECT_EQ(frame_scanned_cgy, TEST_CGY);
}

TEST_F(Combat_Mouse_Image_Grid_Guard_test, SpellTargetSkipsGridAtPointerY168)
{
    pointer_x = TEST_POINTER_X;
    pointer_y = 168;
    Combat_Screen_Assign_Mouse_Images();
    EXPECT_EQ(frame_scanned_flag, ST_FALSE);  // cleared before the guard, never set: the scan did not run
}

TEST_F(Combat_Mouse_Image_Grid_Guard_test, VortexMoveScansGridAtPointerY167)
{
    pointer_x = TEST_POINTER_X;
    pointer_y = 167;
    Vortex_Move_Screen_Assign_Mouse_Images(0);
    EXPECT_EQ(frame_scanned_flag, ST_FALSE);  // cleared inside the guard; the pointer is on the vortex's own square, so it stays clear
}

TEST_F(Combat_Mouse_Image_Grid_Guard_test, VortexMoveSkipsGridAtPointerY168)
{
    pointer_x = TEST_POINTER_X;
    pointer_y = 168;
    Vortex_Move_Screen_Assign_Mouse_Images(0);
    EXPECT_EQ(frame_scanned_flag, TEST_FLAG_SENTINEL);  // the clear is inside the guard: untouched means the scan did not run
}
