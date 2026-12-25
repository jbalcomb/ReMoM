#ifndef MOX_LBX_H
#define MOX_LBX_H

#include "MOX_TYPE.h"

#include <stdio.h>



enum e_LBX_ERROR
{
    le_not_found          =  1,
    le_corrupted          =  2,
    le_low_RAM            =  3,
    le_alloc_fail         =  4,
    le_reload_fail        =  5,
    le_bad_header         =  7,
    le_entries_exceeded   =  8,
    le_recsize_mismatch   =  9,
    le_records_exceeded   = 10,
    le_load_reg_first     = 11,
    le_low_emm            = 12,
    le_cantload_reserved  = 13,
    le_low_resv_emm       = 14,
    le_emm_swap_fail      = 15,
    le_anim_over_64k      = 16
};



#define SZ_LBX_HDR_B          512
#define SZ_LBX_HDR_PR          32  // 32 paragraphs * 16 bytes per paragaph = 512 bytes

#define LBX_MAGSIG              0xFEAD

// #define LBX_FILE_TYPE_PICTURES   0

#define LBX_HDR_POS_NUM_ENTRIES                 0x00
#define LBX_HDR_POS_MAGIC_NUMBER                0x02
// #define LBX_HDR_POS_FILE_TYPE                   0x04
// #define LBX_HDR_POS_DUMMY                       0x06
// #define LBX_HDR_POS_OFFSETS                     0x08

#define LBX_GET_NUM_ENTRIES(_ptr_)   ( GET_2B_OFS( (_ptr_), LBX_HDR_POS_NUM_ENTRIES  ) )
#define LBX_GET_MAGIC_NUMBER(_ptr_)  ( GET_2B_OFS( (_ptr_), LBX_HDR_POS_MAGIC_NUMBER ) )
// #define LBX_GET_FILETYPE(_ptr_)          ( GET_2B_OFS( (_ptr_), LBX_HDR_POS_FILE_TYPE    ) )
// #define LBX_GET_DUMMY(_ptr_)             ( GET_2B_OFS( (_ptr_), LBX_HDR_POS_DUMMY        ) )
// #define LBX_GET_OFFSETS(_ptr_)           ( GET_2B_OFS( (_ptr_), LBX_HDR_POS_OFFSETS      ) )

#define LBX_GET_ENTRY_START(_lbx_header_,_entry_num_)  ( GET_4B_OFS( (_lbx_header_), ( 8 + ((_entry_num_) * 4)    ) ) )
#define LBX_GET_ENTRY_END(_lbx_header_,_entry_num_)    ( GET_4B_OFS( (_lbx_header_), ( 8 + ((_entry_num_) * 4) + 4) ) )
// #define LBX_GET_ENTRY_LENGTH(_lbx_header_,_entry_num_) ( LBX_GET_ENTRY_END( (_lbx_header_), (_entry_num_) ) - LBX_GET_ENTRY_START( (_lbx_header_), (_entry_num_) ) )


extern int16_t lbxload_lbx_header_flag;
extern FILE * lbxload_fptr;
extern char lbxload_lbx_file_extension[];
extern int16_t lbxload_num_entries;
extern SAMB_ptr lbxload_lbx_header;
extern char lbxload_file_name[];



#ifdef __cplusplus
extern "C" {
#endif
    /* C and Asm Function Prototypes */


/*
    WZD  seg010
    MGC  seg010
*/

// WZD s010p01
SAMB_ptr Farload(char * lbx_name, int16_t entry_num);

// WZD s010p02
SAMB_ptr Far_Reload(char * lbx_name, int16_t entry_num, SAMB_ptr SAMB_head);

// WZD s010p03
SAMB_ptr Far_Reload_Next(char * lbx_name, int16_t entry_num, SAMB_ptr SAMB_head);

// WZD s010p04
SAMB_ptr Farload_Data(char * lbx_name, int16_t entry_num, int16_t start_rec, int16_t num_recs, int16_t record_size);

// WZD s010p05
SAMB_ptr Far_Reload_Data(char * lbx_name, int16_t entry_num, SAMB_ptr SAMB_head, int16_t start_rec, int16_t num_recs, int16_t record_size);

// WZD s010p06
SAMB_ptr Far_Reload_Next_Data(char * lbx_name, int16_t entry_num, SAMB_ptr SAMB_head, int16_t start_rec, int16_t num_recs, int16_t record_size);

// WZD s010p07
SAMB_ptr Farload_Alternate_Header(char * lbx_name, int16_t entry_num);

// WZD s010p08
SAMB_ptr Far_Reload_Alternate_Header(char * lbx_name, int16_t entry_num, SAMB_ptr SAMB_head);

// WZD s010p09
SAMB_ptr Far_Reload_Next_Alternate_Header(char * lbx_name, int16_t entry_num, SAMB_ptr SAMB_head);

// WZD s010p10
SAMB_ptr Farload_Library(char * lbx_name, int16_t entry_num, SAMB_ptr SAMB_head, int16_t allocation_type, int16_t format);

// WZD s010p11
SAMB_ptr Farload_Library_Data(char * lbx_name, int16_t entry_num, SAMB_ptr SAMB_head, int16_t allocation_type, uint16_t start_rec, uint16_t num_recs, uint16_t record_size);

// WZD s010p12
void Farload_Data_Static(char * lbx_name, int16_t entry_num, void * buffer, int16_t start_rec, int16_t num_recs, uint16_t record_size);

// WZD s010p13
FILE * Open_Farload_Entry(char * lbx_name, int16_t entry_num, int32_t * entry_start, int32_t * entry_length, int16_t format);

// WZD s010p14
// static void Set_Alternate_Path(char * alternate);

// WZD s010p15
void Error_Handler(char * file_name, int16_t error_num, int16_t entry_num, int16_t pages);

// WZD s010p16
void Strip_File_Extension(char * file_name);

// WZD s010p17
void Set_RAM_Minimum(int16_t amount);


#ifdef __cplusplus
}
#endif

#endif /* MOX_LBX_H */
