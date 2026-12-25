# ail: the Audio Interface Library 2.14 XMIDI driver (XMIDI.ASM + YAMAHA.INC / MT32.INC) ported to C -- doc/@AI_Plans/PLAN-AIL-Port.md
# and the OPL3 chip emulator it drives (ext/Nuked-OPL3-fast, LGPL-2.1+, vetting record in ext/Nuked-OPL3-fast/VETTING.md)

add_library(nuked_opl3 STATIC
    ${PROJECT_SOURCE_DIR}/ext/Nuked-OPL3-fast/opl3.c
)
target_include_directories(nuked_opl3 PUBLIC ${PROJECT_SOURCE_DIR}/ext/Nuked-OPL3-fast)

# The Roland MT-32 emulator the MT-32 driver drives (ext/munt-mt32emu, Munt's libmt32emu 2.8.6, LGPL-2.1+, vetting record in
# ext/munt-mt32emu/VETTING.md).  Built from Munt's own source list for a static library with the C API and its internal resampler;
# config/config.h stands in for the header Munt's CMake generates.
set(MT32EMU_DIR ${PROJECT_SOURCE_DIR}/ext/munt-mt32emu)
add_library(mt32emu STATIC
    ${MT32EMU_DIR}/src/Analog.cpp
    ${MT32EMU_DIR}/src/BReverbModel.cpp
    ${MT32EMU_DIR}/src/Display.cpp
    ${MT32EMU_DIR}/src/File.cpp
    ${MT32EMU_DIR}/src/FileStream.cpp
    ${MT32EMU_DIR}/src/LA32FloatWaveGenerator.cpp
    ${MT32EMU_DIR}/src/LA32Ramp.cpp
    ${MT32EMU_DIR}/src/LA32WaveGenerator.cpp
    ${MT32EMU_DIR}/src/MidiStreamParser.cpp
    ${MT32EMU_DIR}/src/Part.cpp
    ${MT32EMU_DIR}/src/Partial.cpp
    ${MT32EMU_DIR}/src/PartialManager.cpp
    ${MT32EMU_DIR}/src/Poly.cpp
    ${MT32EMU_DIR}/src/ROMInfo.cpp
    ${MT32EMU_DIR}/src/Synth.cpp
    ${MT32EMU_DIR}/src/Tables.cpp
    ${MT32EMU_DIR}/src/TVA.cpp
    ${MT32EMU_DIR}/src/TVF.cpp
    ${MT32EMU_DIR}/src/TVP.cpp
    ${MT32EMU_DIR}/src/sha1/sha1.cpp
    ${MT32EMU_DIR}/src/SampleRateConverter.cpp
    ${MT32EMU_DIR}/src/c_interface/c_interface.cpp
    ${MT32EMU_DIR}/src/srchelper/srctools/src/FIRResampler.cpp
    ${MT32EMU_DIR}/src/srchelper/srctools/src/SincResampler.cpp
    ${MT32EMU_DIR}/src/srchelper/srctools/src/IIR2xResampler.cpp
    ${MT32EMU_DIR}/src/srchelper/srctools/src/LinearResampler.cpp
    ${MT32EMU_DIR}/src/srchelper/srctools/src/ResamplerModel.cpp
    ${MT32EMU_DIR}/src/srchelper/InternalResampler.cpp
)
target_include_directories(mt32emu PUBLIC ${MT32EMU_DIR}/config ${MT32EMU_DIR}/src)
target_compile_definitions(mt32emu PRIVATE MT32EMU_WITH_INTERNAL_RESAMPLER)
if(MSVC)
    target_compile_definitions(mt32emu PRIVATE _CRT_SECURE_CPP_OVERLOAD_STANDARD_NAMES=1)
endif()

add_library(ail STATIC
    src/XMIDI.c
    src/YAMAHA.c
    src/MT32.c
    src/SPKR.c
    src/AIL_Synth.c
    src/DMASOUND.c
)
target_include_directories(ail PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(ail PUBLIC nuked_opl3 mt32emu)

# MT32.c's MIDI bytes against Roland's DT1 format (no ROMs needed: the bytes are captured, not played)
add_executable(test_MT32 tests/test_MT32.cpp)
target_link_libraries(test_MT32 PRIVATE ail GTest::gtest GTest::gtest_main)
gtest_discover_tests(test_MT32)
