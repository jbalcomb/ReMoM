/*
    STU LBX
    Helpers for tools and extractors that load LBX entries through the engine's Farload().
*/

#include "STU_LBX.h"
#include "../../MoX/src/MOX_BITS.h"
#include "../../MoX/src/LBX_Load.h"



uint32_t STU_LBX_Loaded_Entry_Length(int16_t entry_num)
{
    return (LBX_GET_ENTRY_END(lbxload_lbx_header, entry_num) - LBX_GET_ENTRY_START(lbxload_lbx_header, entry_num));
}
