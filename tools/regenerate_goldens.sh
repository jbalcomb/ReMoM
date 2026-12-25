#!/usr/bin/env bash
#
# regenerate_goldens.sh — Regenerate the world-gen reference dump from the
# current source tree and place it under tests/.
#
# The dump is a reference for writing and reviewing assertion files
# (tests/assert_worldgen.txt and friends); no test compares against it
# directly.  A whole-file comparison of a save cannot work: the save format
# reserves slots and padding that are never written, and those bytes vary
# from run to run.
#
# When to run:
#   You believe the current world-gen / save-format output is correct and want
#   the reference dump to match it.  E.g. after an intentional change to world gen,
#   hero ability assignment, or save layout.
#
# What it does:
#   1. Builds DeMoM and savedump under MSVC-release.
#   2. Runs DeMoM in --newgame mode with the deterministic seed=12345 config
#      (assets/test_worldgen.ini + assets/test_worldgen_smoke.hms).
#   3. Dumps the resulting SAVE9.GAM to text via savedump.
#   4. Copies the dump into tests/ as the new reference.
#   5. Prints a summary suitable for use in a commit message.
#
# After running:
#   - Inspect the diff with `git diff -- tests/golden_worldgen_seed12345.txt`.
#   - Update any assertion file whose values changed on purpose.
#   - If you accept the new reference, commit it with the printed summary.
#
# Usage:
#   cd c:/STU/devel/ReMoM
#   ./tools/regenerate_goldens.sh

set -euo pipefail

REPO_ROOT="c:/STU/devel/ReMoM"
# Built under Release: MSVC's Debug allocator fills unwritten memory with 0xCD,
# which makes the never-written regions of the save look deterministic when
# they are not.
DEMOM_BUILD="${REPO_ROOT}/out/build/MSVC-release"
DEMOM_DIR="${DEMOM_BUILD}/bin/Release"
ASSETS="${REPO_ROOT}/assets"
TESTS_DIR="${REPO_ROOT}/tests"

NEWGAME_CONFIG="${ASSETS}/test_worldgen.ini"
NEWGAME_SCENARIO="${ASSETS}/test_worldgen_smoke.hms"

GOLDEN_TXT="${TESTS_DIR}/golden_worldgen_seed12345.txt"

echo "=== Step 1/4: Build DeMoM and savedump (MSVC-release) ==="
cmake --build "${DEMOM_BUILD}" --config Release --target DeMoM    >/dev/null
cmake --build "${DEMOM_BUILD}" --config Release --target savedump >/dev/null
echo "  built: DeMoM, savedump"

echo
echo "=== Step 2/4: Generate SAVE9.GAM from --newgame (seed=12345) ==="
if [ ! -x "${DEMOM_DIR}/DeMoM.exe" ]; then
    echo "FAIL: DeMoM.exe not found at ${DEMOM_DIR}"
    exit 1
fi
cd "${DEMOM_DIR}"
rm -f SAVE9.GAM SAVE9.txt
./DeMoM.exe --newgame "${NEWGAME_CONFIG}" --scenario "${NEWGAME_SCENARIO}" > /dev/null 2>&1
if [ ! -f SAVE9.GAM ]; then
    echo "FAIL: DeMoM did not produce SAVE9.GAM"
    exit 1
fi
echo "  generated: ${DEMOM_DIR}/SAVE9.GAM"

echo
echo "=== Step 3/4: Dump SAVE9.GAM to text ==="
./savedump.exe SAVE9.GAM SAVE9.txt > /dev/null
if [ ! -f SAVE9.txt ]; then
    echo "FAIL: savedump did not produce SAVE9.txt"
    exit 1
fi
echo "  dumped: ${DEMOM_DIR}/SAVE9.txt"

echo
echo "=== Step 4/4: Copy the dump into tests/ as the new reference ==="
cp "${DEMOM_DIR}/SAVE9.txt" "${GOLDEN_TXT}"
echo "  wrote: ${GOLDEN_TXT}"

# === Summary for the commit message ============================================
SOURCE_COMMIT=$(cd "${REPO_ROOT}" && git rev-parse --short HEAD)
SOURCE_BRANCH=$(cd "${REPO_ROOT}" && git rev-parse --abbrev-ref HEAD)
TXT_BYTES=$(wc -c < "${GOLDEN_TXT}")

echo
echo "=== Done ==="
echo
echo "Suggested commit message:"
echo
echo "  refresh world-gen reference dump"
echo
echo "  Regenerated via tools/regenerate_goldens.sh from ${SOURCE_BRANCH} @ ${SOURCE_COMMIT}."
echo "  Inputs: ${NEWGAME_CONFIG##*/} + ${NEWGAME_SCENARIO##*/}."
echo
echo "    tests/golden_worldgen_seed12345.txt (${TXT_BYTES} bytes)"
echo
echo "Review with:"
echo "  git diff -- tests/golden_worldgen_seed12345.txt"
echo
