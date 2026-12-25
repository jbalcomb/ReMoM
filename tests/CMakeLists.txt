
include(GoogleTest)

add_executable(hello_test hello_test.cpp)
target_link_libraries(hello_test GTest::gtest_main)
gtest_discover_tests(hello_test
	PROPERTIES
        ENVIRONMENT_MODIFICATION PATH=path_list_prepend:${REMOM_TEST_PATH_ENV}
)



# =========================================================================
#  DeMoM Integration Tests
#
#  These tests use the DeMoM windowless executable to run game scenarios
#  and validate results. Each test is a pair:
#    1. Run DeMoM with a config + scenario (must exit 0)
#    2. Validate the output (save file exists, correct size)
#
#  The tests use CTest fixtures so the validation step only runs if
#  DeMoM completed successfully.
# =========================================================================

set(DEMOM_TEST_ASSETS "${PROJECT_SOURCE_DIR}/assets")
set(DEMOM_TEST_WORKDIR "$<TARGET_FILE_DIR:DeMoM>")

# Each DeMoM test group runs in its own working directory under the test build dir.  DeMoM writes its
# saves, dumps, logs and MAGIC.SET to the working directory; when every test ran in the bin dir, any
# other DeMoM run there (another session, a manual run, a parallel test group) overwrote SAVE1.GAM /
# SAVE9.GAM / the dumps mid-test.  The game data (LBX, CONFIG.MOM) stays in the bin dir, where
# copy_assets stages it, and REMOM_DATA_DIR points DeMoM at it.
#
# demom_stage_workdir(GROUP [DEBUG_ONLY] FILES f...) adds DeMoM_<GROUP>_Stage: wipe the group's
# directory and copy FILES in (FIXTURES_SETUP DeMoM_<GROUP>_Workdir).  Every DeMoM run in the group
# requires that fixture.  DEBUG_ONLY matches a group whose tests are CONFIGURATIONS Debug.
set(DEMOM_TEST_DATA_DIR "$<TARGET_FILE_DIR:DeMoM>")
set(DEMOM_WORK_ROOT "${CMAKE_CURRENT_BINARY_DIR}/demom_work")

function(demom_stage_workdir group)
    cmake_parse_arguments(STAGE "DEBUG_ONLY" "" "FILES" ${ARGN})
    string(REPLACE ";" "|" files "${STAGE_FILES}")
    if(STAGE_DEBUG_ONLY)
        set(configurations CONFIGURATIONS Debug)
    else()
        set(configurations "")
    endif()
    add_test(
        NAME DeMoM_${group}_Stage
        ${configurations}
        COMMAND ${CMAKE_COMMAND}
            -DWORK_DIR=${DEMOM_WORK_ROOT}/${group}
            -DFILES=${files}
            -P "${CMAKE_CURRENT_SOURCE_DIR}/stage_demom_workdir.cmake"
    )
    set_tests_properties(DeMoM_${group}_Stage PROPERTIES
        FIXTURES_SETUP DeMoM_${group}_Workdir
        LABELS "demom;integration;stage"
    )
endfunction()

demom_stage_workdir(WorldGen         FILES "${DEMOM_TEST_ASSETS}/MAGIC.SET")
demom_stage_workdir(Continue         FILES "${DEMOM_TEST_ASSETS}/MAGIC.SET")
demom_stage_workdir(NextTurn         FILES "${DEMOM_TEST_ASSETS}/MAGIC.SET")
demom_stage_workdir(AIBehavior       DEBUG_ONLY FILES "${DEMOM_TEST_ASSETS}/MAGIC.SET")
demom_stage_workdir(Combat_Strategic FILES "${DEMOM_TEST_ASSETS}/MAGIC.SET" "${DEMOM_TEST_ASSETS}/SAVECMBT.GAM")
demom_stage_workdir(Cast_Summon      FILES "${DEMOM_TEST_ASSETS}/MAGIC.SET" "${DEMOM_TEST_ASSETS}/SAVECMBT.GAM")
demom_stage_workdir(AI_Dead_Units    FILES "${DEMOM_TEST_ASSETS}/MAGIC.SET" "${DEMOM_TEST_ASSETS}/SAVECMBT.GAM")
demom_stage_workdir(ProdScr_After_Hero FILES "${DEMOM_TEST_ASSETS}/MAGIC.SET" "${DEMOM_TEST_ASSETS}/SAVECMBT.GAM")
demom_stage_workdir(Lair_Retry_Attack_Stale_Near FILES "${DEMOM_TEST_ASSETS}/MAGIC.SET" "${DEMOM_TEST_ASSETS}/SAVE_LAIR_ISSUE29.GAM")
demom_stage_workdir(Lair_Stage_Point_Empty_Slot FILES "${DEMOM_TEST_ASSETS}/MAGIC.SET" "${DEMOM_TEST_ASSETS}/SAVE_LAIR_STAGE_POINT.GAM")
demom_stage_workdir(ProdScr_Specials_Help FILES "${DEMOM_TEST_ASSETS}/MAGIC.SET" "${DEMOM_TEST_ASSETS}/SAVECMBT.GAM")
demom_stage_workdir(L61              FILES "${DEMOM_TEST_ASSETS}/MAGIC.SET")
demom_stage_workdir(OG_Stage0        FILES "${DEMOM_TEST_ASSETS}/MAGIC.SET")
demom_stage_workdir(Pool_Poison_NewGame FILES "${DEMOM_TEST_ASSETS}/MAGIC.SET")
demom_stage_workdir(OG_Continue      FILES "${DEMOM_TEST_ASSETS}/MAGIC.SET" "${DEMOM_TEST_ASSETS}/SAVE_OG_STAGE0.GAM=SAVE9.GAM")
demom_stage_workdir(Pool_Poison_Continue FILES "${DEMOM_TEST_ASSETS}/MAGIC.SET" "${DEMOM_TEST_ASSETS}/SAVE_OG_STAGE0.GAM=SAVE9.GAM")

# --- Smoke Test: World Generation ---
# Verifies: engine init, config parsing, wizard profile, world gen,
#           event init, finalize tables, save file creation, clean exit.

add_test(
    NAME DeMoM_WorldGen_Run
    COMMAND $<TARGET_FILE:DeMoM>
        --newgame "${DEMOM_TEST_ASSETS}/test_worldgen.ini"
        --scenario "${DEMOM_TEST_ASSETS}/test_worldgen_smoke.hms"
    WORKING_DIRECTORY "${DEMOM_WORK_ROOT}/WorldGen"
)
set_tests_properties(DeMoM_WorldGen_Run PROPERTIES
    ENVIRONMENT "REMOM_DATA_DIR=${DEMOM_TEST_DATA_DIR}"
    FIXTURES_REQUIRED DeMoM_WorldGen_Workdir
    TIMEOUT 30
    FIXTURES_SETUP DeMoM_WorldGen
    LABELS "demom;integration;worldgen"
)

add_test(
    NAME DeMoM_WorldGen_Validate
    COMMAND ${CMAKE_COMMAND}
        -DSAVE_FILE=${DEMOM_WORK_ROOT}/WorldGen/SAVE9.GAM
        -DEXPECTED_SIZE=123300
        -P "${CMAKE_CURRENT_SOURCE_DIR}/validate_save.cmake"
)
set_tests_properties(DeMoM_WorldGen_Validate PROPERTIES
    FIXTURES_REQUIRED DeMoM_WorldGen
    LABELS "demom;integration;worldgen"
)

# --- Structured Field Assertions ---
# Asserts a curated list of meaningful fields against expected values defined
# in assert_worldgen.txt.  Unlike a full-file comparator, this only fails when
# fields the game actually reads back have changed — uninitialized regions of
# the save format do not affect the result.

add_executable(compare_save_text compare_save_text.c)
add_executable(check_save_fields check_save_fields.c)
add_executable(check_dump_differences check_dump_differences.c)

add_test(
    NAME DeMoM_WorldGen_Fields
    COMMAND $<TARGET_FILE:check_save_fields>
        ${DEMOM_WORK_ROOT}/WorldGen/SAVE9.txt
        ${CMAKE_CURRENT_SOURCE_DIR}/assert_worldgen.txt
)
set_tests_properties(DeMoM_WorldGen_Fields PROPERTIES
    FIXTURES_REQUIRED DeMoM_WorldGen
    LABELS "demom;integration;worldgen"
)

# --- OOB Autotiling harness (PLAN-Static-Pool-Allocator Phase 3) ---
# Pins the plane-1 (Myrror) last-row world_map tiles.  During Simtex_Autotiling
# the south-neighbour autotile reads p_world_map[1][40][x] -- one row past the
# [2][40][60] array (WORLD_HEIGHT=40): an OG-faithful OOB read past _world_maps.
# The static pool puts addressable, deterministic memory there, so the read no
# longer faults, and Clear_World_Maps_Overrun() (ALLOC.c) writes what a fresh OG
# process has there at the start of every New Game.  A pool regression (crash,
# garbage, wrong layout) would perturb these seed-pinned last-row values.  Reuses the DeMoM_WorldGen fixture's SAVE9.txt (no extra run).
add_test(
    NAME DeMoM_OOB_Autotiling
    COMMAND $<TARGET_FILE:check_save_fields>
        ${DEMOM_WORK_ROOT}/WorldGen/SAVE9.txt
        ${CMAKE_CURRENT_SOURCE_DIR}/assert_oob_autotiling.txt
)
set_tests_properties(DeMoM_OOB_Autotiling PROPERTIES
    FIXTURES_REQUIRED DeMoM_WorldGen
    LABELS "demom;integration;worldgen;oob"
)


# --- OG-verified New Game: DeMoM vs OG-MoM, same seeds and choices ---
# Drives the New Game screens from the Main Menu with the choices and seeds of the
# OG-MoM 1.31 DOSBox run that made the Stage 0 canonical save, then checks the save
# against values read from OG's save (assert_og_stage0_newgame.txt): every field of
# the dump that ReMoM reproduces (31614 of them); its header lists what is left out.

add_test(
    NAME DeMoM_OG_Stage0_Run
    COMMAND $<TARGET_FILE:DeMoM>
        --menu --seed1 0x000DFD10 --seed2 0x000DFF29
        --scenario "${DEMOM_TEST_ASSETS}/test_og_stage0_newgame.hms"
        --dump-save SAVE1.GAM
    WORKING_DIRECTORY "${DEMOM_WORK_ROOT}/OG_Stage0"
)
set_tests_properties(DeMoM_OG_Stage0_Run PROPERTIES
    ENVIRONMENT "REMOM_DATA_DIR=${DEMOM_TEST_DATA_DIR};REMOM_POOL_POISON=0"
    FIXTURES_REQUIRED DeMoM_OG_Stage0_Workdir
    TIMEOUT 60
    FIXTURES_SETUP DeMoM_OG_Stage0_Ran
    LABELS "demom;integration;worldgen;og"
)

add_test(
    NAME DeMoM_OG_Stage0_Fields
    COMMAND $<TARGET_FILE:check_save_fields>
        ${DEMOM_WORK_ROOT}/OG_Stage0/SAVE1.txt
        ${CMAKE_CURRENT_SOURCE_DIR}/assert_og_stage0_newgame.txt
)
set_tests_properties(DeMoM_OG_Stage0_Fields PROPERTIES
    FIXTURES_REQUIRED DeMoM_OG_Stage0_Ran
    LABELS "demom;integration;worldgen;og"
)


# --- Poison mode: which fields come from memory nothing wrote ---
# REMOM_POOL_POISON=1 fills the pool with 0xCC, and each new block header with 0xAAAA / 0xBBBB /
# 0xCCCC, where the default is 0, as in a fresh OG process (MoX/src/Allocate_Pool.h).  So a field
# that differs between a run with it on and a run with it off came from memory nothing wrote.  Each
# pair below runs one scenario both ways, and check_dump_differences fails unless the fields that
# differ are exactly the ones its list names: memory the game never writes (unused slots, pad bytes)
# and the reads of it that are known and match the OG.  A field that turns up outside the list is a
# read of never-written memory that nobody has looked at yet.  After looking, rewrite the list with
#   python3 tools/dump_differences.py ZERO.txt POISON.txt --header LIST.txt > NEW.txt
# The zero runs set REMOM_POOL_POISON=0 so a developer's environment can't turn them into poison runs.

# New Game, as DeMoM_OG_Stage0_Run, with poison mode on; compared with DeMoM_OG_Stage0_Run's save.
add_test(
    NAME DeMoM_Pool_Poison_NewGame_Run
    COMMAND $<TARGET_FILE:DeMoM>
        --menu --seed1 0x000DFD10 --seed2 0x000DFF29
        --scenario "${DEMOM_TEST_ASSETS}/test_og_stage0_newgame.hms"
        --dump-save SAVE1.GAM
    WORKING_DIRECTORY "${DEMOM_WORK_ROOT}/Pool_Poison_NewGame"
)
set_tests_properties(DeMoM_Pool_Poison_NewGame_Run PROPERTIES
    ENVIRONMENT "REMOM_DATA_DIR=${DEMOM_TEST_DATA_DIR};REMOM_POOL_POISON=1"
    FIXTURES_REQUIRED DeMoM_Pool_Poison_NewGame_Workdir
    TIMEOUT 60
    FIXTURES_SETUP DeMoM_Pool_Poison_NewGame_Ran
    LABELS "demom;integration;worldgen;poison"
)

add_test(
    NAME DeMoM_Pool_Poison_NewGame_Differences
    COMMAND $<TARGET_FILE:check_dump_differences>
        ${DEMOM_WORK_ROOT}/OG_Stage0/SAVE1.txt
        ${DEMOM_WORK_ROOT}/Pool_Poison_NewGame/SAVE1.txt
        ${CMAKE_CURRENT_SOURCE_DIR}/poison_diffs_og_stage0_newgame.txt
)
set_tests_properties(DeMoM_Pool_Poison_NewGame_Differences PROPERTIES
    FIXTURES_REQUIRED "DeMoM_OG_Stage0_Ran;DeMoM_Pool_Poison_NewGame_Ran"
    LABELS "demom;integration;worldgen;poison"
)

# WIZARDS only: Continue from the save OG-MoM wrote at Stage 0 (assets/SAVE_OG_STAGE0.GAM, staged as
# SAVE9.GAM), the way WIZARDS.EXE started on its own loads it.  With no New Game in the process, the
# memory nothing wrote is a fresh process's, which the OG has as 0 too; after MAGIC.EXE, WIZARDS.EXE
# would get whatever MAGIC.EXE left.  The scenario names the home city, patrols, ends the turn, saves.
add_test(
    NAME DeMoM_OG_Continue_Run
    COMMAND $<TARGET_FILE:DeMoM>
        --continue --seed1 0x00012345 --seed2 0x00067890
        --scenario "${DEMOM_TEST_ASSETS}/test_continue_next_turn.hms"
        --dump-save SAVE1.GAM
    WORKING_DIRECTORY "${DEMOM_WORK_ROOT}/OG_Continue"
)
set_tests_properties(DeMoM_OG_Continue_Run PROPERTIES
    ENVIRONMENT "REMOM_DATA_DIR=${DEMOM_TEST_DATA_DIR};REMOM_POOL_POISON=0"
    FIXTURES_REQUIRED DeMoM_OG_Continue_Workdir
    TIMEOUT 60
    FIXTURES_SETUP DeMoM_OG_Continue_Ran
    LABELS "demom;integration;continue;poison"
)

add_test(
    NAME DeMoM_OG_Continue_Fields
    COMMAND $<TARGET_FILE:check_save_fields>
        ${DEMOM_WORK_ROOT}/OG_Continue/SAVE1.txt
        ${CMAKE_CURRENT_SOURCE_DIR}/assert_og_continue_next_turn.txt
)
set_tests_properties(DeMoM_OG_Continue_Fields PROPERTIES
    FIXTURES_REQUIRED DeMoM_OG_Continue_Ran
    LABELS "demom;integration;continue;poison"
)

add_test(
    NAME DeMoM_Pool_Poison_Continue_Run
    COMMAND $<TARGET_FILE:DeMoM>
        --continue --seed1 0x00012345 --seed2 0x00067890
        --scenario "${DEMOM_TEST_ASSETS}/test_continue_next_turn.hms"
        --dump-save SAVE1.GAM
    WORKING_DIRECTORY "${DEMOM_WORK_ROOT}/Pool_Poison_Continue"
)
set_tests_properties(DeMoM_Pool_Poison_Continue_Run PROPERTIES
    ENVIRONMENT "REMOM_DATA_DIR=${DEMOM_TEST_DATA_DIR};REMOM_POOL_POISON=1"
    FIXTURES_REQUIRED DeMoM_Pool_Poison_Continue_Workdir
    TIMEOUT 60
    FIXTURES_SETUP DeMoM_Pool_Poison_Continue_Ran
    LABELS "demom;integration;continue;poison"
)

add_test(
    NAME DeMoM_Pool_Poison_Continue_Differences
    COMMAND $<TARGET_FILE:check_dump_differences>
        ${DEMOM_WORK_ROOT}/OG_Continue/SAVE1.txt
        ${DEMOM_WORK_ROOT}/Pool_Poison_Continue/SAVE1.txt
        ${CMAKE_CURRENT_SOURCE_DIR}/poison_diffs_og_continue_next_turn.txt
)
set_tests_properties(DeMoM_Pool_Poison_Continue_Differences PROPERTIES
    FIXTURES_REQUIRED "DeMoM_OG_Continue_Ran;DeMoM_Pool_Poison_Continue_Ran"
    LABELS "demom;integration;continue;poison"
)



# =========================================================================
#  Continue + Save Test
#
#  This test creates its own game-save (does not depend on DeMoM_WorldGen
#  because that fixture's SAVE9.GAM gets overwritten by the Quit path in
#  the scenario).  It then runs a scripted scenario that:
#    - Names the home city "Claudesville" via the popup
#    - Patrols the starting unit stack
#    - Saves to slot 1 (SAVE1.GAM) with a custom name
#    - Exits via the Quit-to-DOS path
#
#  Validation asserts specific field-level state changes caused by the
#  scenario (city name, unit status, etc.) — not a full golden comparison.
#  The assertion list is in assert_continue_save.txt.
# =========================================================================

add_test(
    NAME DeMoM_Continue_Setup
    COMMAND $<TARGET_FILE:DeMoM>
        --newgame "${DEMOM_TEST_ASSETS}/test_worldgen.ini"
        --scenario "${DEMOM_TEST_ASSETS}/test_worldgen_smoke.hms"
    WORKING_DIRECTORY "${DEMOM_WORK_ROOT}/Continue"
)
set_tests_properties(DeMoM_Continue_Setup PROPERTIES
    ENVIRONMENT "REMOM_DATA_DIR=${DEMOM_TEST_DATA_DIR}"
    FIXTURES_REQUIRED DeMoM_Continue_Workdir
    TIMEOUT 30
    FIXTURES_SETUP DeMoM_Continue
    LABELS "demom;integration;continue"
)

add_test(
    NAME DeMoM_Continue_Run
    COMMAND $<TARGET_FILE:DeMoM>
        --continue
        --scenario "${DEMOM_TEST_ASSETS}/test_continue_save.hms"
        --dump-save SAVE1.GAM
    WORKING_DIRECTORY "${DEMOM_WORK_ROOT}/Continue"
)
set_tests_properties(DeMoM_Continue_Run PROPERTIES
    ENVIRONMENT "REMOM_DATA_DIR=${DEMOM_TEST_DATA_DIR}"
    TIMEOUT 30
    TIMEOUT 60
    FIXTURES_REQUIRED "DeMoM_Continue_Workdir;DeMoM_Continue"
    FIXTURES_SETUP DeMoM_Continue_Saved
    LABELS "demom;integration;continue"
)

add_test(
    NAME DeMoM_Continue_Assertions
    COMMAND $<TARGET_FILE:check_save_fields>
        ${DEMOM_WORK_ROOT}/Continue/SAVE1.txt
        ${CMAKE_CURRENT_SOURCE_DIR}/assert_continue_save.txt
)
set_tests_properties(DeMoM_Continue_Assertions PROPERTIES
    FIXTURES_REQUIRED DeMoM_Continue_Saved
    LABELS "demom;integration;continue"
)



# =========================================================================
#  Continue + Next Turn Test
#
#  Extends the Continue + Save test with one Next Turn advancement.  Creates
#  its own game-save via --newgame (independent of DeMoM_Continue), runs a
#  scenario that names the home city, patrols the starting stack, clicks
#  Next Turn, waits for the AI to finish, then saves to slot 1 and quits.
#
#  Assertions cover the scenario-caused state changes plus the Next Turn
#  effects (game.turn advancing, AI unit movement orders).  Load-time
#  recomputation is deliberately not asserted.
# =========================================================================

add_test(
    NAME DeMoM_NextTurn_Setup
    COMMAND $<TARGET_FILE:DeMoM>
        --newgame "${DEMOM_TEST_ASSETS}/test_worldgen.ini"
    WORKING_DIRECTORY "${DEMOM_WORK_ROOT}/NextTurn"
)
set_tests_properties(DeMoM_NextTurn_Setup PROPERTIES
    ENVIRONMENT "REMOM_DATA_DIR=${DEMOM_TEST_DATA_DIR}"
    FIXTURES_REQUIRED DeMoM_NextTurn_Workdir
    TIMEOUT 30
    FIXTURES_SETUP DeMoM_NextTurn
    LABELS "demom;integration;nextturn"
)

add_test(
    NAME DeMoM_NextTurn_Run
    COMMAND $<TARGET_FILE:DeMoM>
        --continue
        --scenario "${DEMOM_TEST_ASSETS}/test_continue_next_turn.hms"
        --dump-save SAVE1.GAM
    WORKING_DIRECTORY "${DEMOM_WORK_ROOT}/NextTurn"
)
set_tests_properties(DeMoM_NextTurn_Run PROPERTIES
    ENVIRONMENT "REMOM_DATA_DIR=${DEMOM_TEST_DATA_DIR}"
    TIMEOUT 90
    FIXTURES_REQUIRED "DeMoM_NextTurn_Workdir;DeMoM_NextTurn"
    FIXTURES_SETUP DeMoM_NextTurn_Saved
    LABELS "demom;integration;nextturn"
)

add_test(
    NAME DeMoM_NextTurn_Assertions
    COMMAND $<TARGET_FILE:check_save_fields>
        ${DEMOM_WORK_ROOT}/NextTurn/SAVE1.txt
        ${CMAKE_CURRENT_SOURCE_DIR}/assert_continue_next_turn.txt
)
set_tests_properties(DeMoM_NextTurn_Assertions PROPERTIES
    FIXTURES_REQUIRED DeMoM_NextTurn_Saved
    LABELS "demom;integration;nextturn"
)



# =========================================================================
#  AI Behavior Test
#
#  Runs 5 turns windowless with --ai-metrics enabled, then evaluates the
#  resulting CSV files against behavioral assertions using check_ai_metrics.
#
#  Assertions cover:
#    - Liveness: players have units/cities, turn data exists
#    - Bounds: gold/mana/unit counts stay in sane ranges
# =========================================================================

add_executable(check_ai_metrics check_ai_metrics.c)

add_test(
    NAME DeMoM_AIBehavior_Setup
    # Debug-only: this fixture only feeds the Debug-config Run/Evaluate below, so
    # gate it too -- otherwise it runs a dangling ~1.5s newgame in every other
    # config for a fixture nothing there requires.
    CONFIGURATIONS Debug
    COMMAND $<TARGET_FILE:DeMoM>
        --newgame "${DEMOM_TEST_ASSETS}/test_worldgen.ini"
    WORKING_DIRECTORY "${DEMOM_WORK_ROOT}/AIBehavior"
)
# TIMEOUT was 10s when --newgame world-gen took ~0.26s.  A fixed ~1.5s cost was
# since added to every new game (measured ~1.4-1.75s solo, flat across land sizes
# -- NOT content-scaled, so it won't creep as worlds grow), and ~5.5s under
# parallel contention.  10s became flaky under load.  20s = a few x the realistic
# sequential worst-case, enough to
# absorb slow-CI variance while still catching a real hang promptly.
set_tests_properties(DeMoM_AIBehavior_Setup PROPERTIES
    ENVIRONMENT "REMOM_DATA_DIR=${DEMOM_TEST_DATA_DIR}"
    FIXTURES_REQUIRED DeMoM_AIBehavior_Workdir
    TIMEOUT 60
    FIXTURES_SETUP DeMoM_AIBehavior
    LABELS "demom;integration;ai"
)

# DeMoM_AIBehavior_Run + DeMoM_AIBehavior_Evaluate are Debug-config-only.
#
# Two reasons:
#   1. --ai-metrics is gated by #ifdef STU_DEBUG (DeMoM logs "ai-metrics
#      ignored (not a debug build)" under Release), so the Evaluate step
#      has nothing to assert against in Release builds.
#   2. The scenario_tail_save_and_quit.hms tail's click (62,177) on the
#      Save/Load Quit button is flaky under MSVC-release windowless --
#      ~1-of-3 runs hang because the click doesn't fire the screen
#      transition back to Main Menu, so quit_game_flag never gets set
#      and the game idles until TIMEOUT. Under Debug it always works.
#      Root cause is in windowless input dispatch, not in our metrics or
#      the scenario itself.
#
# "Debug-only" is expressed via add_test()'s CONFIGURATIONS argument, NOT a
# configure-time `if(CMAKE_BUILD_TYPE STREQUAL "Debug")`.  Under a multi-config
# generator (Ninja Multi-Config, Visual Studio) CMAKE_BUILD_TYPE is empty -- the
# config is chosen at build/test time (`ctest -C Debug`) -- so that `if()` was
# always false and these tests never registered at all (the AI-metrics coverage
# silently vanished; Setup became a dangling fixture).  CONFIGURATIONS Debug is
# honored by both single- and multi-config generators: the test registers, and
# runs only when the active config is Debug.
#
# It must be the add_test() argument.  There is no CONFIGURATIONS test property:
# set_tests_properties(... CONFIGURATIONS Debug) is silently ignored, and the
# three tests ran (and Evaluate failed) under MSVC-release.
add_test(
    NAME DeMoM_AIBehavior_Run
    CONFIGURATIONS Debug
    COMMAND $<TARGET_FILE:DeMoM>
        --continue
        --scenario "${DEMOM_TEST_ASSETS}/test_ai_5turns.hms"
        --ai-metrics
        --dump-save SAVE1.GAM
        --seed1 12345
    WORKING_DIRECTORY "${DEMOM_WORK_ROOT}/AIBehavior"
)
set_tests_properties(DeMoM_AIBehavior_Run PROPERTIES
    ENVIRONMENT "REMOM_DATA_DIR=${DEMOM_TEST_DATA_DIR}"
    TIMEOUT 120
    FIXTURES_REQUIRED "DeMoM_AIBehavior_Workdir;DeMoM_AIBehavior"
    FIXTURES_SETUP DeMoM_AIBehavior_Done
    LABELS "demom;integration;ai"
)

add_test(
    NAME DeMoM_AIBehavior_Evaluate
    CONFIGURATIONS Debug
    COMMAND $<TARGET_FILE:check_ai_metrics>
        "${DEMOM_WORK_ROOT}/AIBehavior"
        "${CMAKE_CURRENT_SOURCE_DIR}/assert_ai_5turns.txt"
)
set_tests_properties(DeMoM_AIBehavior_Evaluate PROPERTIES
    FIXTURES_REQUIRED DeMoM_AIBehavior_Done
    LABELS "demom;integration;ai"
)



# =========================================================================
#  Combat: strategic auto-resolve tracer  (PLAN-Combat-Testing.md, phase 1)
#
#  Loads the checked-in fixture save SAVECMBT.GAM (staged to the group's work
#  dir by DeMoM_Combat_Strategic_Stage), patches diplomacy to war, pins the RNG, and resolves a
#  stack-vs-stack strategic combat by invoking the combat dispatcher
#  directly: attacker player 2 (units 12,15,17) vs defender player 3
#  (stack of unit 500).  DeMoM writes DEMOM_COMBAT.txt; the assertion step
#  pins the outcome field-by-field against assert_combat_strategic.txt.
#  Characterization test: values reflect current behavior for seed 12345.
# =========================================================================

add_test(
    NAME DeMoM_Combat_Strategic_Run
    COMMAND $<TARGET_FILE:DeMoM>
        --combat 500 12,15,17
        --seed1 12345
    WORKING_DIRECTORY "${DEMOM_WORK_ROOT}/Combat_Strategic"
)
set_tests_properties(DeMoM_Combat_Strategic_Run PROPERTIES
    ENVIRONMENT "REMOM_DATA_DIR=${DEMOM_TEST_DATA_DIR}"
    FIXTURES_REQUIRED DeMoM_Combat_Strategic_Workdir
    TIMEOUT 60
    FIXTURES_SETUP DeMoM_Combat_Strategic
    LABELS "demom;integration;combat"
)

add_test(
    NAME DeMoM_Combat_Strategic_Assertions
    COMMAND $<TARGET_FILE:check_save_fields>
        ${DEMOM_WORK_ROOT}/Combat_Strategic/DEMOM_COMBAT.txt
        ${CMAKE_CURRENT_SOURCE_DIR}/assert_combat_strategic.txt
)
set_tests_properties(DeMoM_Combat_Strategic_Assertions PROPERTIES
    FIXTURES_REQUIRED DeMoM_Combat_Strategic
    LABELS "demom;integration;combat"
)



# =========================================================================
#  Production Screen right after a hero's unit window  (community crash report)
#
#  Loads SAVECMBT.GAM and, through the real input path, opens the hero's unit
#  window, then a city building a unit with 2 specials, then Change.  Production_Screen
#  did not reset uv_hero (an OGBUG, see ProdScr.c), so UV_Add_Specials_Fields read
#  past the end of prod_specials_list and crashed in FLIC_Get_Width.  Without the
#  fix the run step crashes (checked: Windows Debug and Release, Linux Release).
#  The check step proves the scenario reached the hero's unit window, the City
#  Screen and back, so a pass is not a scenario that silently went nowhere.
# =========================================================================

add_test(
    NAME DeMoM_ProdScr_After_Hero_Run
    COMMAND $<TARGET_FILE:DeMoM>
        --load SAVECMBT.GAM
        --scenario "${DEMOM_TEST_ASSETS}/test_prod_after_hero.hms"
    WORKING_DIRECTORY "${DEMOM_WORK_ROOT}/ProdScr_After_Hero"
)
set_tests_properties(DeMoM_ProdScr_After_Hero_Run PROPERTIES
    ENVIRONMENT "REMOM_DATA_DIR=${DEMOM_TEST_DATA_DIR}"
    FIXTURES_REQUIRED DeMoM_ProdScr_After_Hero_Workdir
    TIMEOUT 90
    FIXTURES_SETUP DeMoM_ProdScr_After_Hero
    LABELS "demom;integration;ui"
)

add_test(
    NAME DeMoM_ProdScr_After_Hero_Check
    COMMAND ${CMAKE_COMMAND}
        -DLOG=${DEMOM_WORK_ROOT}/ProdScr_After_Hero/remom_log_new.txt
        "-DREQUIRE=wait satisfied (type=9 target=102/0)|rect=(246,78)-(267,105)|wait satisfied (type=9 target=100/0)|Scenario complete"
        "-DFORBID=TIMEOUT on state-aware wait|[stu-brak]"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/check_log_lines.cmake"
)
set_tests_properties(DeMoM_ProdScr_After_Hero_Check PROPERTIES
    FIXTURES_REQUIRED DeMoM_ProdScr_After_Hero
    LABELS "demom;integration;ui"
)

# =========================================================================
#  Lair battle: the AI's retried attack step reads stale near-buffer words
#  (GitHub issue #29)
#
#  Auto_Move_Unit()'s loop test, after an attack on the first path square,
#  reads _cmbt_mvpth_x[-1] / _cmbt_mvpth_y[-1] as a cost-map index (OGBUG).
#  --near-buffer-fill 127 stands in for a long session's leftovers there;
#  without the guard the defenders' AI turn crashed in Auto_Move_Unit.
#  The check step proves the battle ran to its end (INFO lines, so it holds in
#  Release too): the lair square's terrain seed (34 * 18 * 6 + 10039 = 13711)
#  and an RNG call from End_Of_Combat.
# =========================================================================
add_test(
    NAME DeMoM_Lair_Retry_Attack_Stale_Near_Run
    COMMAND $<TARGET_FILE:DeMoM>
        --load SAVE_LAIR_ISSUE29.GAM
        --scenario "${DEMOM_TEST_ASSETS}/test_lair_retry_attack_stale_near.hms"
        --seed1 1
        --near-buffer-fill 127
    WORKING_DIRECTORY "${DEMOM_WORK_ROOT}/Lair_Retry_Attack_Stale_Near"
)
set_tests_properties(DeMoM_Lair_Retry_Attack_Stale_Near_Run PROPERTIES
    ENVIRONMENT "REMOM_DATA_DIR=${DEMOM_TEST_DATA_DIR}"
    FIXTURES_REQUIRED DeMoM_Lair_Retry_Attack_Stale_Near_Workdir
    TIMEOUT 180
    FIXTURES_SETUP DeMoM_Lair_Retry_Attack_Stale_Near
    LABELS "demom;integration;combat"
)

add_test(
    NAME DeMoM_Lair_Retry_Attack_Stale_Near_Check
    COMMAND ${CMAKE_COMMAND}
        -DLOG=${DEMOM_WORK_ROOT}/Lair_Retry_Attack_Stale_Near/remom_log_new.txt
        "-DREQUIRE=CLI: --near-buffer-fill 127|Set_Random_Seed(0x0000358F = 13711)|caller=End_Of_Combat|Scenario complete"
        "-DFORBID=TIMEOUT on state-aware wait|[stu-brak]"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/check_log_lines.cmake"
)
set_tests_properties(DeMoM_Lair_Retry_Attack_Stale_Near_Check PROPERTIES
    FIXTURES_REQUIRED DeMoM_Lair_Retry_Attack_Stale_Near
    LABELS "demom;integration;combat"
)



# =========================================================================
#  Lair fight on Auto Combat: AI stage point from an empty battle unit slot  (PR #37)
#
#  Auto_Do_Combat_Turn() with no melee unit on the AI's side drew its stand-in
#  battle unit index from all 36 slots, not from the battle's units.  An unused
#  slot holds leftover _screen_seg bytes (--screen-seg-fill 33 stands in for
#  them), so Combat_Move_Path_Find() got a square far off the grid and wrote
#  outside its arrays (a crash on the first lair fight of a new game).
#  The check step forbids the [INTEGRITY] line for an off-grid square and
#  proves the battle ran to its end: the lair square's terrain
#  seed (20 * 15 * 6 + 10039 = 11839) and an RNG call from End_Of_Combat.
# =========================================================================
add_test(
    NAME DeMoM_Lair_Stage_Point_Empty_Slot_Run
    COMMAND $<TARGET_FILE:DeMoM>
        --load SAVE_LAIR_STAGE_POINT.GAM
        --scenario "${DEMOM_TEST_ASSETS}/test_lair_stage_point_empty_slot.hms"
        --seed1 1
        --screen-seg-fill 33
    WORKING_DIRECTORY "${DEMOM_WORK_ROOT}/Lair_Stage_Point_Empty_Slot"
)
set_tests_properties(DeMoM_Lair_Stage_Point_Empty_Slot_Run PROPERTIES
    ENVIRONMENT "REMOM_DATA_DIR=${DEMOM_TEST_DATA_DIR}"
    FIXTURES_REQUIRED DeMoM_Lair_Stage_Point_Empty_Slot_Workdir
    TIMEOUT 180
    FIXTURES_SETUP DeMoM_Lair_Stage_Point_Empty_Slot
    LABELS "demom;integration;combat"
)

add_test(
    NAME DeMoM_Lair_Stage_Point_Empty_Slot_Check
    COMMAND ${CMAKE_COMMAND}
        -DLOG=${DEMOM_WORK_ROOT}/Lair_Stage_Point_Empty_Slot/remom_log_new.txt
        "-DREQUIRE=CLI: --screen-seg-fill 33|Set_Random_Seed(0x00002E3F = 11839)|caller=End_Of_Combat|Scenario complete"
        "-DFORBID=square off the combat grid|TIMEOUT on state-aware wait|[stu-brak]"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/check_log_lines.cmake"
)
set_tests_properties(DeMoM_Lair_Stage_Point_Empty_Slot_Check PROPERTIES
    FIXTURES_REQUIRED DeMoM_Lair_Stage_Point_Empty_Slot
    LABELS "demom;integration;combat"
)



# =========================================================================
#  Production Screen: right-click help for a unit's special  (GitHub issue #35)
#
#  Loads SAVECMBT.GAM and, through the real input path, opens New Haven's
#  Production Screen (High Men Pikemen, 2 specials) and right-clicks the first
#  special (Negate First Strike, 410), then the Melee line (383).  Production_Screen_Draw_ and
#  Production_Screen_Add_Fields did not set the help list's help_idx values (the
#  asm's stores were TODO comments), so help entry 28 (HLP_BUILDING_DESCRIPTION,
#  378) covered the specials and their help showed the building description.
#  The check step reads the [HELP] lines Check_Help_List logs.
# =========================================================================

add_test(
    NAME DeMoM_ProdScr_Specials_Help_Run
    COMMAND $<TARGET_FILE:DeMoM>
        --load SAVECMBT.GAM
        --scenario "${DEMOM_TEST_ASSETS}/test_prod_specials_help.hms"
    WORKING_DIRECTORY "${DEMOM_WORK_ROOT}/ProdScr_Specials_Help"
)
set_tests_properties(DeMoM_ProdScr_Specials_Help_Run PROPERTIES
    ENVIRONMENT "REMOM_DATA_DIR=${DEMOM_TEST_DATA_DIR}"
    FIXTURES_REQUIRED DeMoM_ProdScr_Specials_Help_Workdir
    TIMEOUT 90
    FIXTURES_SETUP DeMoM_ProdScr_Specials_Help
    LABELS "demom;integration;ui"
)

add_test(
    NAME DeMoM_ProdScr_Specials_Help_Check
    COMMAND ${CMAKE_COMMAND}
        -DLOG=${DEMOM_WORK_ROOT}/ProdScr_Specials_Help/remom_log_new.txt
        "-DREQUIRE=wait satisfied (type=9 target=102/0)|[HELP] right-click (120,115) -> help list entry 38 rect=(86,108)-(170,123) help_idx=410|[HELP] right-click (150,50) -> help list entry 33 rect=(85,46)-(237,56) help_idx=383|Scenario complete"
        "-DFORBID=TIMEOUT on state-aware wait|[stu-brak]|help_idx=378"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/check_log_lines.cmake"
)
set_tests_properties(DeMoM_ProdScr_Specials_Help_Check PROPERTIES
    FIXTURES_REQUIRED DeMoM_ProdScr_Specials_Help
    LABELS "demom;integration;ui"
)



# =========================================================================
#  Overland Summon: map focus after the human player's creature summon
#  (GitHub issue #21)
#
#  Loads SAVECMBT.GAM, kills the last two units so dead records sit past the
#  end of _UNITS[], casts Magic Spirit (201) for the human player through the
#  real Cast_Spell_Overland(), then draws the main screen.  The bug read the
#  record past the new unit and set _map_plane = -1; the draw then crashed.
#  DeMoM writes DEMOM_SUMMON.txt; see assert_cast_summon.txt.
# =========================================================================

add_test(
    NAME DeMoM_Cast_Summon_Run
    COMMAND $<TARGET_FILE:DeMoM>
        --cast-summon 201
        --seed1 12345
    WORKING_DIRECTORY "${DEMOM_WORK_ROOT}/Cast_Summon"
)
set_tests_properties(DeMoM_Cast_Summon_Run PROPERTIES
    ENVIRONMENT "REMOM_DATA_DIR=${DEMOM_TEST_DATA_DIR}"
    FIXTURES_REQUIRED DeMoM_Cast_Summon_Workdir
    TIMEOUT 60
    FIXTURES_SETUP DeMoM_Cast_Summon
    LABELS "demom;integration;spells"
)

add_test(
    NAME DeMoM_Cast_Summon_Assertions
    COMMAND $<TARGET_FILE:check_save_fields>
        ${DEMOM_WORK_ROOT}/Cast_Summon/DEMOM_SUMMON.txt
        ${CMAKE_CURRENT_SOURCE_DIR}/assert_cast_summon.txt
)
set_tests_properties(DeMoM_Cast_Summon_Assertions PROPERTIES
    FIXTURES_REQUIRED DeMoM_Cast_Summon
    LABELS "demom;integration;spells"
)



# =========================================================================
#  AI turn with dead units in _UNITS[]  (BUGS_AND_QUIRKS #137)
#
#  Loads SAVECMBT.GAM, kills units 21 (hero), 75 (human hero), 300 and 776
#  (normal; 776 on Myrror) with the real Kill_Unit() without compacting, so
#  the dead records sit in the middle of _UNITS[].  Probes the real
#  AI_Player_Calculate_Target_Values() on the Kill_Unit() state (owner -1,
#  wp -1), runs the real AI_Next_Turn() (which turns them into owner -1,
#  wp 0), and probes again.  Dead units -- heroes included -- go through
#  Effective_Unit_Strength() and its bounded _players[-1] / _HEROES2[-1]
#  reads.  DeMoM writes DEMOM_AI_DEAD_UNITS.txt; see assert_ai_dead_units.txt.
# =========================================================================

add_test(
    NAME DeMoM_AI_Dead_Units_Run
    COMMAND $<TARGET_FILE:DeMoM>
        --ai-dead-units 21,75,300,776
        --seed1 12345
    WORKING_DIRECTORY "${DEMOM_WORK_ROOT}/AI_Dead_Units"
)
# TIMEOUT: 60 like the other fixture runs (measured 0.67-0.89s).
set_tests_properties(DeMoM_AI_Dead_Units_Run PROPERTIES
    ENVIRONMENT "REMOM_DATA_DIR=${DEMOM_TEST_DATA_DIR}"
    FIXTURES_REQUIRED DeMoM_AI_Dead_Units_Workdir
    TIMEOUT 60
    FIXTURES_SETUP DeMoM_AI_Dead_Units
    LABELS "demom;integration;ai"
)

add_test(
    NAME DeMoM_AI_Dead_Units_Assertions
    COMMAND $<TARGET_FILE:check_save_fields>
        ${DEMOM_WORK_ROOT}/AI_Dead_Units/DEMOM_AI_DEAD_UNITS.txt
        ${CMAKE_CURRENT_SOURCE_DIR}/assert_ai_dead_units.txt
)
set_tests_properties(DeMoM_AI_Dead_Units_Assertions PROPERTIES
    FIXTURES_REQUIRED DeMoM_AI_Dead_Units
    LABELS "demom;integration;ai"
)



# =========================================================================
#  Spell of Return: a banished human wizard returns
#
#  SAVE_SPELL_OF_RETURN.GAM is SAVE6.GAM patched by
#  tools/save_layout.py --make-spell-of-return into the state Banish_Wizard()
#  leaves: the fortress city Banbury belongs to player 1 and its units are
#  dead, _FORTRESSES[0].active = 0, and the human casts Spell of Return with
#  1 mana left.  test_spell_of_return.hms ends the turn, picks Cantebury in
#  the Spell of Return city picker, then saves from the Main Screen.
#
#  Guards: Cast_Spell_Of_Return() setting _FORTRESSES[].active back to
#  ST_TRUE (without it Get_Winner() named an AI and the game went to the
#  Main Menu), and choosing the city in the picker.
# =========================================================================

# MAGIC_STRATEGIC_COMBAT.SET (staged as MAGIC.SET) has "Strategic Combat Only" on: the full AI turn includes an AI
# attack on a human stack, which would otherwise open the tactical battle screen and wait for orders.
demom_stage_workdir(Spell_Of_Return FILES "${DEMOM_TEST_ASSETS}/MAGIC_STRATEGIC_COMBAT.SET=MAGIC.SET" "${DEMOM_TEST_ASSETS}/SAVE_SPELL_OF_RETURN.GAM")

add_test(
    NAME DeMoM_Spell_Of_Return_Run
    COMMAND $<TARGET_FILE:DeMoM>
        --load SAVE_SPELL_OF_RETURN.GAM
        --seed1 12345
        --scenario "${DEMOM_TEST_ASSETS}/test_spell_of_return.hms"
        --dump-save SAVE1.GAM
    WORKING_DIRECTORY "${DEMOM_WORK_ROOT}/Spell_Of_Return"
)
set_tests_properties(DeMoM_Spell_Of_Return_Run PROPERTIES
    ENVIRONMENT "REMOM_DATA_DIR=${DEMOM_TEST_DATA_DIR}"
    TIMEOUT 90
    FIXTURES_REQUIRED DeMoM_Spell_Of_Return_Workdir
    FIXTURES_SETUP DeMoM_Spell_Of_Return
    LABELS "demom;integration;spells"
)

add_test(
    NAME DeMoM_Spell_Of_Return_Assertions
    COMMAND $<TARGET_FILE:check_save_fields>
        ${DEMOM_WORK_ROOT}/Spell_Of_Return/SAVE1.txt
        ${CMAKE_CURRENT_SOURCE_DIR}/assert_spell_of_return.txt
)
set_tests_properties(DeMoM_Spell_Of_Return_Assertions PROPERTIES
    FIXTURES_REQUIRED DeMoM_Spell_Of_Return
    LABELS "demom;integration;spells"
)



# =========================================================================
#  Win animation: frames of the Spell of Mastery victory
#
#  SAVETEST.GAM with --patch som_casting_ariel: the human is 90 mana short of
#  finishing Spell of Mastery, and the wizard is Ariel (wizard_id 11).
#  test_win_animation.hms ends the turn; the spell completes and
#  Win_Animation() runs.  snapshot_at_stage writes the screen as an 8-bit BMP
#  on the tick m_conquest_anim_stage reaches 20 and 50.
#
#  Guards: Win_Animation()'s hands picture by wizard (Ariel gets the female
#  hands, picture 18), the wizard portrait, the world pictures and the text.
#  The goldens are ReMoM output, checked by eye against OG-MoM.
# =========================================================================

demom_stage_workdir(Win_Animation FILES "${DEMOM_TEST_ASSETS}/MAGIC_STRATEGIC_COMBAT.SET=MAGIC.SET" "${DEMOM_TEST_ASSETS}/SAVETEST.GAM")

add_test(
    NAME DeMoM_Win_Animation_Run
    COMMAND $<TARGET_FILE:DeMoM>
        --load SAVETEST.GAM
        --patch som_casting_ariel
        --seed1 12345
        --scenario "${DEMOM_TEST_ASSETS}/test_win_animation.hms"
    WORKING_DIRECTORY "${DEMOM_WORK_ROOT}/Win_Animation"
)
set_tests_properties(DeMoM_Win_Animation_Run PROPERTIES
    ENVIRONMENT "REMOM_DATA_DIR=${DEMOM_TEST_DATA_DIR}"
    TIMEOUT 180
    FIXTURES_REQUIRED DeMoM_Win_Animation_Workdir
    FIXTURES_SETUP DeMoM_Win_Animation
    LABELS "demom;integration;animation"
)

foreach(stage 20 50)
    add_test(
        NAME DeMoM_Win_Animation_Stage${stage}
        COMMAND ${CMAKE_COMMAND} -E compare_files
            "${DEMOM_WORK_ROOT}/Win_Animation/win_animation_stage${stage}.bmp"
            "${CMAKE_CURRENT_SOURCE_DIR}/golden_win_animation_stage${stage}.bmp"
    )
    set_tests_properties(DeMoM_Win_Animation_Stage${stage} PROPERTIES
        FIXTURES_REQUIRED DeMoM_Win_Animation
        LABELS "demom;integration;animation;golden"
    )
endforeach()



# =========================================================================
#  Conquest animation: frames of a wizard's banishment
#
#  SAVETEST.GAM with --patch conquest_ready: Kali's fortress city (23,23,0)
#  has no garrison, Rjak's fortress garrison stands on (22,23,0), the two are
#  at war, and Rjak's other units are on patrol.  test_conquest_animation.hms
#  moves the stack east into the city, answers No to the raze prompt, and the
#  capture runs Change_City_Ownership() -> Resolve_Wizard_Conquest() ->
#  Conquest_Animation().  snapshot_at_stage writes the screen at stages 4
#  (the army arrives), 9 (the zap grows) and 14 (Kali is zapped).
#  Kali still has cities, so Banish_Wizard() then runs Return_Animation()
#  ("Kali begins casting the Spell Of Return."): wait_stage_below waits for
#  it to reset the stage counter, and the screen is written at its stage 20.
#
#  Guards: Conquest_Animation()'s drawing by stage, the conqueror's figure
#  and the banished wizard's figure.  The goldens are ReMoM output, checked
#  by eye against OG-MoM.
#
#  DeMoM_Conquest_Animation_Scream checks the log: the scream plays exactly
#  once, between the stage 9 and stage 14 snapshots (it is played at stage
#  11), and it is the female scream for Kali (SOUNDFX.LBX entry 34, whose
#  first VOC block is 20258 bytes; the male scream, entry 35, is 20168).
# =========================================================================

demom_stage_workdir(Conquest_Animation FILES "${DEMOM_TEST_ASSETS}/MAGIC_STRATEGIC_COMBAT.SET=MAGIC.SET" "${DEMOM_TEST_ASSETS}/SAVETEST.GAM")

add_test(
    NAME DeMoM_Conquest_Animation_Run
    COMMAND $<TARGET_FILE:DeMoM>
        --load SAVETEST.GAM
        --patch conquest_ready
        --seed1 12345
        --scenario "${DEMOM_TEST_ASSETS}/test_conquest_animation.hms"
    WORKING_DIRECTORY "${DEMOM_WORK_ROOT}/Conquest_Animation"
)
set_tests_properties(DeMoM_Conquest_Animation_Run PROPERTIES
    ENVIRONMENT "REMOM_DATA_DIR=${DEMOM_TEST_DATA_DIR}"
    TIMEOUT 90
    FIXTURES_REQUIRED DeMoM_Conquest_Animation_Workdir
    FIXTURES_SETUP DeMoM_Conquest_Animation
    LABELS "demom;integration;animation"
)

foreach(stage 04 09 14)
    add_test(
        NAME DeMoM_Conquest_Animation_Stage${stage}
        COMMAND ${CMAKE_COMMAND} -E compare_files
            "${DEMOM_WORK_ROOT}/Conquest_Animation/conquest_animation_stage${stage}.bmp"
            "${CMAKE_CURRENT_SOURCE_DIR}/golden_conquest_animation_stage${stage}.bmp"
    )
    set_tests_properties(DeMoM_Conquest_Animation_Stage${stage} PROPERTIES
        FIXTURES_REQUIRED DeMoM_Conquest_Animation
        LABELS "demom;integration;animation;golden"
    )
endforeach()

add_test(
    NAME DeMoM_Return_Animation_Stage20
    COMMAND ${CMAKE_COMMAND} -E compare_files
        "${DEMOM_WORK_ROOT}/Conquest_Animation/return_animation_stage20.bmp"
        "${CMAKE_CURRENT_SOURCE_DIR}/golden_return_animation_stage20.bmp"
)
set_tests_properties(DeMoM_Return_Animation_Stage20 PROPERTIES
    FIXTURES_REQUIRED DeMoM_Conquest_Animation
    LABELS "demom;integration;animation;golden"
)

add_test(
    NAME DeMoM_Conquest_Animation_Scream
    COMMAND ${CMAKE_COMMAND}
        -DLOG=${DEMOM_WORK_ROOT}/Conquest_Animation/remom_log_new.txt
        "-DORDERED=snapshot 'conquest_animation_stage09.bmp'|AIL: play VOC first block type 1 length 20258|snapshot 'conquest_animation_stage14.bmp'"
        "-DONCE=AIL: play VOC first block type 1 length 20258"
        "-DFORBID=AIL: play VOC first block type 1 length 20168"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/check_log_lines.cmake"
)
set_tests_properties(DeMoM_Conquest_Animation_Scream PROPERTIES
    FIXTURES_REQUIRED DeMoM_Conquest_Animation
    LABELS "demom;integration;animation;audio"
)



# =========================================================================
#  Lose animation: the human wizard falls into the void
#
#  SAVETEST.GAM with --patch som_casting_ai: Freya (player 1) has paid the
#  last of the Spell of Mastery's cost.  test_lose_animation.hms ends the
#  turn; Freya's turn casts the spell, and Spell_Of_Mastery_Lose() runs
#  Lose_Animation() for Rjak.  snapshot_at_stage writes the screen at stages
#  5 and 20 of the fall.
#
#  Guards: the falling wizard's figure, scaled and rotated by
#  limbo_fall_steps[] (its scale is int8_t), over the vortex animation.  The
#  goldens are ReMoM output, checked by eye against OG-MoM.
# =========================================================================

demom_stage_workdir(Lose_Animation FILES "${DEMOM_TEST_ASSETS}/MAGIC_STRATEGIC_COMBAT.SET=MAGIC.SET" "${DEMOM_TEST_ASSETS}/SAVETEST.GAM")

add_test(
    NAME DeMoM_Lose_Animation_Run
    COMMAND $<TARGET_FILE:DeMoM>
        --load SAVETEST.GAM
        --patch som_casting_ai
        --seed1 12345
        --scenario "${DEMOM_TEST_ASSETS}/test_lose_animation.hms"
    WORKING_DIRECTORY "${DEMOM_WORK_ROOT}/Lose_Animation"
)
set_tests_properties(DeMoM_Lose_Animation_Run PROPERTIES
    ENVIRONMENT "REMOM_DATA_DIR=${DEMOM_TEST_DATA_DIR}"
    TIMEOUT 90
    FIXTURES_REQUIRED DeMoM_Lose_Animation_Workdir
    FIXTURES_SETUP DeMoM_Lose_Animation
    LABELS "demom;integration;animation"
)

foreach(stage 05 20)
    add_test(
        NAME DeMoM_Lose_Animation_Stage${stage}
        COMMAND ${CMAKE_COMMAND} -E compare_files
            "${DEMOM_WORK_ROOT}/Lose_Animation/lose_animation_stage${stage}.bmp"
            "${CMAKE_CURRENT_SOURCE_DIR}/golden_lose_animation_stage${stage}.bmp"
    )
    set_tests_properties(DeMoM_Lose_Animation_Stage${stage} PROPERTIES
        FIXTURES_REQUIRED DeMoM_Lose_Animation
        LABELS "demom;integration;animation;golden"
    )
endforeach()



# =========================================================================
#  Draw() of a picture in EMS
#
#  --draw-ems copies a whole LBX picture into the VGAFILEH EMS handle at a
#  logical page and offset, with a 16-byte header copy that points at it, as
#  the original's EMS LBX loader leaves a picture.  Every frame is drawn
#  through Draw() from conventional memory and from EMS (Draw_EMM()); the
#  screens must match byte for byte.  The exit code is the result.
#
#    RELOAD 0, page 1 offset 256:   a 64K frame; crosses 0C000h, so
#                                   Draw_EMM_Map_Next_Pages() runs; has a palette
#    SPECFX 45, page 0 offset 8192: glass, 22 frames on pages 0-3, so
#                                   Remap_Draw_Frame_EMM()
#    SPECFX 44, page 0 offset 45056: glass; a frame start past 0C000h takes
#                                   Draw_EMM()'s "page + 3" branch
# =========================================================================

demom_stage_workdir(Draw_EMS FILES "${DEMOM_TEST_ASSETS}/MAGIC.SET")

foreach(draw_ems_case "Reload;RELOAD;0;1;256;0;0" "Specfx45;SPECFX;45;0;8192;40;0" "Specfx44;SPECFX;44;0;45056;100;80")
    list(GET draw_ems_case 0 draw_ems_name)
    list(GET draw_ems_case 1 draw_ems_lbx)
    list(GET draw_ems_case 2 draw_ems_entry)
    list(GET draw_ems_case 3 draw_ems_page)
    list(GET draw_ems_case 4 draw_ems_offset)
    list(GET draw_ems_case 5 draw_ems_x)
    list(GET draw_ems_case 6 draw_ems_y)
    add_test(
        NAME DeMoM_Draw_EMS_${draw_ems_name}
        COMMAND $<TARGET_FILE:DeMoM>
            --draw-ems ${draw_ems_lbx} ${draw_ems_entry} ${draw_ems_page} ${draw_ems_offset} ${draw_ems_x} ${draw_ems_y}
        WORKING_DIRECTORY "${DEMOM_WORK_ROOT}/Draw_EMS"
    )
    set_tests_properties(DeMoM_Draw_EMS_${draw_ems_name} PROPERTIES
        ENVIRONMENT "REMOM_DATA_DIR=${DEMOM_TEST_DATA_DIR}"
        TIMEOUT 60
        FIXTURES_REQUIRED DeMoM_Draw_EMS_Workdir
        LABELS "demom;integration;graphics"
    )
endforeach()



# =========================================================================
#  Main Menu idle: the credits scroll
#
#  Draw_Credits() returns early for the first 70 frames on the Main Menu,
#  then draws into _credits_pict_seg every frame.  DeMoM never called
#  Init_Credits(), so that picture was never allocated and the scroll
#  crashed in Create_Picture().  Sits on the menu for 10s, then quits;
#  must exit 0.
# =========================================================================

demom_stage_workdir(Main_Menu_Idle FILES "${DEMOM_TEST_ASSETS}/MAGIC.SET")

add_test(
    NAME DeMoM_Main_Menu_Idle_Run
    COMMAND $<TARGET_FILE:DeMoM>
        --menu --seed1 12345
        --scenario "${DEMOM_TEST_ASSETS}/test_main_menu_idle.hms"
    WORKING_DIRECTORY "${DEMOM_WORK_ROOT}/Main_Menu_Idle"
)
set_tests_properties(DeMoM_Main_Menu_Idle_Run PROPERTIES
    ENVIRONMENT "REMOM_DATA_DIR=${DEMOM_TEST_DATA_DIR}"
    TIMEOUT 60
    FIXTURES_REQUIRED DeMoM_Main_Menu_Idle_Workdir
    LABELS "demom;integration;menu"
)



# =========================================================================
#  L61: Second Game in One Process == First Game in a Fresh Process
#
#  The original restarted the program between games (Respawn MAGIC.EXE on the
#  way to the menu, a fresh WIZARDS.EXE on the way into a game), so every game
#  started from clean data.  ReMoM runs every game in one process.
#
#  Both runs start at the Main Menu (--menu) with the same --seed1 and create
#  their games through the New Game screens with the same choices:
#    - Fresh:  New Game -> save slot 1.
#    - Second: New Game -> Game -> Quit -> Main Menu -> the same New Game ->
#              save slot 1.
#  The second run's whole SAVE1 dump is checked against the fresh run's, every
#  field.  Any difference is state that game 1 left behind (L61, AF8, AF11).
#  The fresh run is fully repeatable (66068 of 66068 fields match run to run).
# =========================================================================

add_test(
    NAME DeMoM_L61_Fresh_Run
    COMMAND $<TARGET_FILE:DeMoM>
        --menu --seed1 12345
        --scenario "${DEMOM_TEST_ASSETS}/test_l61_fresh.hms"
        --dump-save SAVE1.GAM
    WORKING_DIRECTORY "${DEMOM_WORK_ROOT}/L61"
)
set_tests_properties(DeMoM_L61_Fresh_Run PROPERTIES
    ENVIRONMENT "REMOM_DATA_DIR=${DEMOM_TEST_DATA_DIR}"
    FIXTURES_REQUIRED DeMoM_L61_Workdir
    TIMEOUT 60
    FIXTURES_SETUP DeMoM_L61_Fresh_Ran
    LABELS "demom;integration;l61"
)

# The scripted New Game really happened (a dropped click otherwise saves an empty game and exits 0).
add_test(
    NAME DeMoM_L61_Fresh_Assertions
    COMMAND $<TARGET_FILE:check_save_fields>
        ${DEMOM_WORK_ROOT}/L61/SAVE1.txt
        ${CMAKE_CURRENT_SOURCE_DIR}/assert_l61_fresh.txt
)
set_tests_properties(DeMoM_L61_Fresh_Assertions PROPERTIES
    FIXTURES_REQUIRED DeMoM_L61_Fresh_Ran
    FIXTURES_SETUP DeMoM_L61_Fresh_Checked
    LABELS "demom;integration;l61"
)

add_test(
    NAME DeMoM_L61_Fresh_Keep
    COMMAND ${CMAKE_COMMAND} -E copy
        ${DEMOM_WORK_ROOT}/L61/SAVE1.txt
        ${DEMOM_WORK_ROOT}/L61/L61_FRESH_SAVE1.txt
)
set_tests_properties(DeMoM_L61_Fresh_Keep PROPERTIES
    FIXTURES_REQUIRED "DeMoM_L61_Fresh_Ran;DeMoM_L61_Fresh_Checked"
    FIXTURES_SETUP DeMoM_L61_Fresh
    LABELS "demom;integration;l61"
)

add_test(
    NAME DeMoM_L61_Second_Game_Run
    COMMAND $<TARGET_FILE:DeMoM>
        --menu --seed1 12345
        --scenario "${DEMOM_TEST_ASSETS}/test_l61_second_game.hms"
        --dump-save SAVE1.GAM
    WORKING_DIRECTORY "${DEMOM_WORK_ROOT}/L61"
)
set_tests_properties(DeMoM_L61_Second_Game_Run PROPERTIES
    ENVIRONMENT "REMOM_DATA_DIR=${DEMOM_TEST_DATA_DIR}"
    TIMEOUT 90
    FIXTURES_REQUIRED "DeMoM_L61_Workdir;DeMoM_L61_Fresh"
    FIXTURES_SETUP DeMoM_L61_Second_Game
    LABELS "demom;integration;l61"
)

add_test(
    NAME DeMoM_L61_Compare
    COMMAND $<TARGET_FILE:check_save_fields>
        ${DEMOM_WORK_ROOT}/L61/SAVE1.txt
        ${DEMOM_WORK_ROOT}/L61/L61_FRESH_SAVE1.txt
)
set_tests_properties(DeMoM_L61_Compare PROPERTIES
    FIXTURES_REQUIRED DeMoM_L61_Second_Game
    LABELS "demom;integration;l61"
)



# =========================================================================
#  Tactical Combat: Scenario 1  (channel 1 -- real battle screen, scripted)
#
#  4 Human Halberdiers (player 0) attack 4 Stag Beetles (player 2); resolved
#  via the in-combat Auto button.  Outcome: attackers wiped 0/4, defender 517
#  survives (10 dmg), AI summons a Fire Elemental.  See assert_combat_s1.txt.
#
#  The full scenario runs WINDOWED -- ReMoM drives the real tactical screen
#  from combat_s1.hms, which needs a display.  So the replay is gated behind
#  ENABLE_WINDOWED_COMBAT_TESTS and executed on demand.  There is no windowless
#  CI check: tactical combat is a rendering screen and cannot run under
#  Platform_Windowless (see BRA-Combat-Testing.md), so the assertions in
#  assert_combat_s1.txt can only be produced and checked through the windowed
#  replay below.
# =========================================================================

# --- On-demand windowed replay: regenerate SAVE1 through the real screen ---
# Needs a display; OFF by default.  Enable with -DENABLE_WINDOWED_COMBAT_TESTS=ON
# then run:  ctest -R Combat_S1_Replay
option(ENABLE_WINDOWED_COMBAT_TESTS "Enable windowed (display-required) tactical combat replay tests" OFF)
if(ENABLE_WINDOWED_COMBAT_TESTS)

    add_test(
        NAME Combat_S1_Replay_Stage
        COMMAND ${CMAKE_COMMAND} -E copy
            ${DEMOM_TEST_ASSETS}/SAVECMBT.GAM
            ${DEMOM_TEST_WORKDIR}/SAVE9.GAM
    )
    set_tests_properties(Combat_S1_Replay_Stage PROPERTIES
        FIXTURES_SETUP Combat_S1_Replay_Staged
        LABELS "combat;tactical;windowed"
    )

    add_test(
        NAME Combat_S1_Replay
        COMMAND $<TARGET_FILE:ReMoM>
            --continue --seed1 12345
            --scenario ${DEMOM_TEST_ASSETS}/combat_s1.hms
        WORKING_DIRECTORY "${DEMOM_TEST_WORKDIR}"
    )
    set_tests_properties(Combat_S1_Replay PROPERTIES
        TIMEOUT 180
        FIXTURES_REQUIRED Combat_S1_Replay_Staged
        FIXTURES_SETUP Combat_S1_Replayed
        LABELS "combat;tactical;windowed"
    )

    add_test(
        NAME Combat_S1_Replay_Dump
        COMMAND $<TARGET_FILE:savedump>
            ${DEMOM_TEST_WORKDIR}/SAVE1.GAM
            ${DEMOM_TEST_WORKDIR}/SAVE1.txt
    )
    set_tests_properties(Combat_S1_Replay_Dump PROPERTIES
        FIXTURES_REQUIRED Combat_S1_Replayed
        FIXTURES_SETUP Combat_S1_Replay_Dumped
        LABELS "combat;tactical;windowed"
    )

    add_test(
        NAME Combat_S1_Replay_Check
        COMMAND $<TARGET_FILE:check_save_fields>
            ${DEMOM_TEST_WORKDIR}/SAVE1.txt
            ${CMAKE_CURRENT_SOURCE_DIR}/assert_combat_s1.txt
    )
    set_tests_properties(Combat_S1_Replay_Check PROPERTIES
        FIXTURES_REQUIRED Combat_S1_Replay_Dumped
        LABELS "combat;tactical;windowed"
    )

endif()



# =========================================================================
#  Tactical Combat: Scenario 2  (channel 1 -- multi-turn city assault)
#
#  Two stacks of 8 Human Halberdiers march two turns to the Klackon city Fa-rul
#  and assault it (Auto).  MULTI-TURN: each turn-end runs the AI (Next Turn = the
#  'n' hotkey); one en-route AI combat costs the stack a unit.  Deterministic
#  under seed 12345 (single-player, synchronous, turn-based).  Outcome: Fa-rul
#  razed, one attacker survives at the city square.  See assert_combat_s2.txt.
#
#  Same structure as scenario 1: on-demand windowed replay gated by
#  ENABLE_WINDOWED_COMBAT_TESTS.  No windowless CI check -- tactical combat
#  cannot run under Platform_Windowless (see BRA-Combat-Testing.md).
# =========================================================================

# --- On-demand windowed replay (needs a display; OFF by default) ---
# The windowed replays share SAVE1.GAM/SAVE9.GAM in the work dir, so RESOURCE_LOCK
# serializes them against scenario 1's replay.
if(ENABLE_WINDOWED_COMBAT_TESTS)

    add_test(
        NAME Combat_S2_Replay_Stage
        COMMAND ${CMAKE_COMMAND} -E copy
            ${DEMOM_TEST_ASSETS}/SAVECMBT.GAM
            ${DEMOM_TEST_WORKDIR}/SAVE9.GAM
    )
    set_tests_properties(Combat_S2_Replay_Stage PROPERTIES
        FIXTURES_SETUP Combat_S2_Replay_Staged
        RESOURCE_LOCK combat_savegame
        LABELS "combat;tactical;windowed"
    )

    add_test(
        NAME Combat_S2_Replay
        COMMAND $<TARGET_FILE:ReMoM>
            --continue --seed1 12345
            --scenario ${DEMOM_TEST_ASSETS}/combat_s2.hms
        WORKING_DIRECTORY "${DEMOM_TEST_WORKDIR}"
    )
    set_tests_properties(Combat_S2_Replay PROPERTIES
        TIMEOUT 360
        FIXTURES_REQUIRED Combat_S2_Replay_Staged
        FIXTURES_SETUP Combat_S2_Replayed
        RESOURCE_LOCK combat_savegame
        LABELS "combat;tactical;windowed"
    )

    add_test(
        NAME Combat_S2_Replay_Dump
        COMMAND $<TARGET_FILE:savedump>
            ${DEMOM_TEST_WORKDIR}/SAVE1.GAM
            ${DEMOM_TEST_WORKDIR}/SAVE1_s2.txt
    )
    set_tests_properties(Combat_S2_Replay_Dump PROPERTIES
        FIXTURES_REQUIRED Combat_S2_Replayed
        FIXTURES_SETUP Combat_S2_Replay_Dumped
        RESOURCE_LOCK combat_savegame
        LABELS "combat;tactical;windowed"
    )

    add_test(
        NAME Combat_S2_Replay_Check
        COMMAND $<TARGET_FILE:check_save_fields>
            ${DEMOM_TEST_WORKDIR}/SAVE1_s2.txt
            ${CMAKE_CURRENT_SOURCE_DIR}/assert_combat_s2.txt
    )
    set_tests_properties(Combat_S2_Replay_Check PROPERTIES
        FIXTURES_REQUIRED Combat_S2_Replay_Dumped
        LABELS "combat;tactical;windowed"
    )

endif()

# --- Fail-soft: missing game data ---
# DeMoM with nothing on its search path must print the actionable message and
# exit cleanly (windowless Platform_Show_Error -> stderr), not crash.  Runs in an
# empty working dir with REMOM_DATA_DIR cleared so nothing resolves.
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/no_data")
add_test(
    NAME DeMoM_Preflight_Missing_Data
    COMMAND $<TARGET_FILE:DeMoM>
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/no_data"
)
set_tests_properties(DeMoM_Preflight_Missing_Data PROPERTIES
    PASS_REGULAR_EXPRESSION "Missing Game Data"
    ENVIRONMENT "REMOM_DATA_DIR="
    TIMEOUT 20
    LABELS "demom;integration;preflight"
)



# =========================================================================
#  Performance regression gate  (PRD/PLAN-Performance-Management.md)
#
#  Compares a .fwv zone capture against the committed reference baseline.
#  Asserts what is actually reproducible on the reference host:
#    - STRUCTURE: identical zone set and per-zone instance counts, exact.
#      No timing component, so it never flakes; catches a changed code path.
#    - CEILINGS: p50/total within 2.5x of baseline.  Deliberately loose --
#      two back-to-back captures of the same scenario measured p50 varying
#      0.46..1.66x and max 0.12..24.46x, so a tighter bound would flake.
#      See the header comment in check_perf_baseline.c for the measurements.
#
#  This test compares the two COMMITTED captures, so it needs no display and
#  no game run -- it guards the comparator and the reference data themselves.
#  Gating a FRESH capture additionally needs a windowed run driven by
#  assets/perf_modea_lategame.hms, which is display-dependent (Mode B); that
#  step is not wired yet.
# =========================================================================

add_executable(check_perf_baseline check_perf_baseline.c)

set(PERF_BASELINE_DIR "${PROJECT_SOURCE_DIR}/doc/PlatformLayer/perf-baselines")

add_test(
    NAME Perf_Baseline_Compare
    COMMAND $<TARGET_FILE:check_perf_baseline>
        "${PERF_BASELINE_DIR}/median5_2026-07-29_SDL2_release_lategame.fwv"
        "${PERF_BASELINE_DIR}/repeat_2026-07-29_SDL2_release_lategame.fwv"
        --ratio 2.0 --min-samples 12
)
set_tests_properties(Perf_Baseline_Compare PROPERTIES
    TIMEOUT 30
    LABELS "perf;regression"
)

# =========================================================================
#  AIL port oracle (PLAN-AIL-Port.md Phase 1): the C port of the AIL 2.14 XMIDI driver must write the same OPL3 registers, in the same
#  order, as OG Master of Magic 1.31 did in DOSBox-X (tests/ail_oracle/README.md).  Needs the game's MUSIC.LBX and FAT.OPL in assets/
#  (gitignored), so the tests exist only where they are present.
# =========================================================================

find_package(Python3 COMPONENTS Interpreter)
if(Python3_Interpreter_FOUND AND EXISTS "${PROJECT_SOURCE_DIR}/assets/MUSIC.LBX" AND EXISTS "${PROJECT_SOURCE_DIR}/assets/__FAT/FAT.OPL")
    set(AIL_ORACLE_DIR "${CMAKE_CURRENT_BINARY_DIR}/ail_oracle")
    file(MAKE_DIRECTORY "${AIL_ORACLE_DIR}")
    # name  MUSIC.LBX entry  seconds  oracle
    # name  MUSIC.LBX entry  seconds  oracle  [track change: entry  after service]  ("-" = none)
    # IntroToMainMenu: MAGIC.EXE leaves the intro for the main menu (Music_Release_Sequence, Sound_Play(104)) on the same driver; services
    # 8068-8074 all match the capture (no register writes fall between them), 8070 is used.
    foreach(case "Intro;112;45;oracle_intro_sbpro2.dro;-;-" "IntroStart;112;45;oracle_intro_start_sbpro2.dro;-;-" "MainMenu;104;70;oracle_mainmenu_sbpro2.dro;-;-" "IntroToMainMenu;112;240;oracle_intro_to_mainmenu_sbpro2.dro;104;8070")
        list(GET case 0 name)
        list(GET case 1 entry)
        list(GET case 2 seconds)
        list(GET case 3 oracle)
        list(GET case 4 then_entry)
        list(GET case 5 then_at)
        set(then_args "")
        if(NOT then_entry STREQUAL "-")
            set(then_args --then ${then_entry} --then-at ${then_at})
        endif()
        add_test(
            NAME AIL_Oracle_${name}_Render
            COMMAND ail_render --music "${PROJECT_SOURCE_DIR}/assets/MUSIC.LBX" --entry ${entry} --gtl "${PROJECT_SOURCE_DIR}/assets/__FAT/FAT.OPL" --seconds ${seconds} ${then_args} --reglog "${AIL_ORACLE_DIR}/${name}_reglog.txt"
        )
        set_tests_properties(AIL_Oracle_${name}_Render PROPERTIES FIXTURES_SETUP AIL_Oracle_${name} LABELS "ail;audio")
        add_test(
            NAME AIL_Oracle_${name}
            COMMAND ${Python3_EXECUTABLE} "${PROJECT_SOURCE_DIR}/tools/ail_oracle_compare.py" "${AIL_ORACLE_DIR}/${name}_reglog.txt" "${CMAKE_CURRENT_SOURCE_DIR}/ail_oracle/${oracle}"
        )
        set_tests_properties(AIL_Oracle_${name} PROPERTIES FIXTURES_REQUIRED AIL_Oracle_${name} LABELS "ail;audio")
    endforeach()
endif()
