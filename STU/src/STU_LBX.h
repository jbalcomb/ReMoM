#ifndef STU_LBX_H
#define STU_LBX_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif



/*
    Length in bytes of entry entry_num of the LBX file loaded last.
    Read from the header Farload_Library() keeps in lbxload_lbx_header, so call it right after the Farload() / Far_Reload() of that entry.
*/
uint32_t STU_LBX_Loaded_Entry_Length(int16_t entry_num);



#ifdef __cplusplus
}
#endif

#endif  /* STU_LBX_H */
