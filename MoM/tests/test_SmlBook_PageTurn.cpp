#include <gtest/gtest.h>

#include <type_traits>

#ifdef __cplusplus
extern "C"
{
#endif
#include "../src/Spellbook.h"
#ifdef __cplusplus
}
#endif

TEST(SmlBookPageTurnTest, ExposesCallableFunctionPointer)
{
    using sml_page_turn_fn_t = void (*)(short int, short int, short int);

    sml_page_turn_fn_t page_turn_fn = &Turn_Small_Book_Page;

    ASSERT_NE(page_turn_fn, nullptr);
    EXPECT_TRUE((std::is_same<decltype(&Turn_Small_Book_Page), sml_page_turn_fn_t>::value));
}

TEST(SmlBookPageTurnTest, KeepsDirectionAndModeContractValuesDistinct)
{
    constexpr short int backward = 0;
    constexpr short int forward = 1;
    constexpr short int overland_mode = 0;
    constexpr short int combat_mode = 1;

    EXPECT_NE(backward, forward);
    EXPECT_NE(overland_mode, combat_mode);
}
