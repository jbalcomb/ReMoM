#include <gtest/gtest.h>
#include <cstdlib>
#include <cstring>

#ifdef __cplusplus
extern "C" {
#endif
#include "../../MoX/src/MOM_DAT.h"
#include "../../MoX/src/MOX_TYPE.h"
#include "../src/Combat.h"
#include "../src/UNITTYPE.h"

SAMB_ptr Reload_Melee_Sound(int16_t battle_unit_idx);
#ifdef __cplusplus
}
#endif

/*
    Both cases leave through the LBX error path: Error_Handler() -> Exit_With_Message() -> Dos_Exit_With_Message() -> exit(EXIT_FAILURE).
    Outside bin/Debug the .LBX file is not found; in bin/Debug it opens and the load fails later.  The message goes to the log, not stderr,
    so the check is the exit code: a crash (access violation) or any other exit status fails the test.
    Dos_Exit_With_Message() waits for a key when stdin is a console, so run MOM_tests.exe with stdin redirected (ctest does).
*/
class Reload_Melee_Sound_test : public ::testing::Test
{
protected:
    struct s_BATTLE_UNIT test_battle_units[1];
    struct s_UNIT test_units[1];

    struct s_BATTLE_UNIT * saved_battle_units = nullptr;
    struct s_UNIT * saved_units = nullptr;
    int16_t saved_sound_value = 0;

    void SetUp() override
    {
        memset(test_battle_units, 0, sizeof(test_battle_units));
        memset(test_units, 0, sizeof(test_units));

        saved_battle_units = battle_units;
        saved_units = _UNITS;
        saved_sound_value = _unit_type_table[0].Sound;

        battle_units = &test_battle_units[0];
        _UNITS = &test_units[0];

        test_battle_units[0].unit_idx = 0;
        test_units[0].type = 0;
    }

    void TearDown() override
    {
        _unit_type_table[0].Sound = saved_sound_value;
        _UNITS = saved_units;
        battle_units = saved_battle_units;
    }
};

TEST_F(Reload_Melee_Sound_test, Regression_LowNibble8_CurrentImplementationDies)
{
    _unit_type_table[0].Sound = 0x08;

    ASSERT_EXIT(
        {
            (void)Reload_Melee_Sound(0);
        },
        ::testing::ExitedWithCode(EXIT_FAILURE), "");
}

TEST_F(Reload_Melee_Sound_test, Regression_LowNibbleNon8_CurrentImplementationDies)
{
    _unit_type_table[0].Sound = 0x05;

    ASSERT_EXIT(
        {
            (void)Reload_Melee_Sound(0);
        },
        ::testing::ExitedWithCode(EXIT_FAILURE), "");
}
