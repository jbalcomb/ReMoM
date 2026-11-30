# ail: the Audio Interface Library 2.14 XMIDI driver (XMIDI.ASM + YAMAHA.INC) ported to C -- doc/@AI_Plans/PLAN-AIL-Port.md
# and the OPL3 chip emulator it drives (ext/Nuked-OPL3-fast, LGPL-2.1+, vetting record in ext/Nuked-OPL3-fast/VETTING.md)

add_library(nuked_opl3 STATIC
    ${PROJECT_SOURCE_DIR}/ext/Nuked-OPL3-fast/opl3.c
)
target_include_directories(nuked_opl3 PUBLIC ${PROJECT_SOURCE_DIR}/ext/Nuked-OPL3-fast)

add_library(ail STATIC
    src/XMIDI.c
    src/YAMAHA.c
    src/AIL_Synth.c
    src/DMASOUND.c
)
target_include_directories(ail PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(ail PUBLIC nuked_opl3)
