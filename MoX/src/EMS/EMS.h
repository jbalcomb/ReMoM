
#ifndef EMM_H
#define EMM_H

#include "../MOX_TYPE.h"
#include "../MOX_BASE.h"

#include "../../../platform/include/Platform.h"  /* the LIM EMS manager: seg012, EMS_PFBA */



// ; (sizeof=0xC)
struct s_EMM_RECORD
{
    /* 0x00 */ char name[9];  // 8 characters + null-terminator
    /* 0x09 */ char reserved;
    /* 0x0A */ SAMB_ptr handle;
    /* 0x0C */ 
};



// WZD dseg:760C                                                 BEGIN:  seg012 - Initialized Data

// WZD dseg:760C - dseg:7627  EMS_PFBA, EMM_DevName, EMM_Log2Phys_Map: the platform's LIM EMS manager (platform/ems/PFL_EMS.c)

// WZD dseg:7627 00                                              db    0

// WZD dseg:7628
extern int16_t EMM_Pages_Reserved;

// WZD dseg:762A
extern int16_t EMM_Open_Handles;

// WZD dseg:762C 59 4F 20 4D 4F 4D 41 00                         cnst_EMM_Hnd1 db 'YO MOMA',0            ; DATA XREF: Init_EMS+3A^o ...
// WZD dseg:7634 59 4F 20 4D 4F 4D 41 00                         cnst_EMM_Hnd12 db 'YO MOMA',0           ; DATA XREF: Init_EMS+6A^o
// WZD dseg:7634                                                                                         ; should use dseg:762c
// WZD dseg:763C 00                                              db    0
// WZD dseg:763D 00                                              db    0
// WZD dseg:763D
// WZD dseg:763D                                                 END:  seg012 - Initialized Data



// WZD dseg:763E                                                 BEGIN:  seg013 - Initialized Data

// WZD dseg:763E 56 47 41 46 49 4C 45 48 00                      str_VGAFILEH__seg013 db 'VGAFILEH',0    ; DATA XREF: Init_EMS+164^o
// WZD dseg:7647 45 4D 4D 44 41 54 41 48 00                      str_EMMDATAH__seg013 db 'EMMDATAH',0    ; DATA XREF: Init_EMS+17B^o
// WZD dseg:7650 2E 4C 42 58 00                                  str_LBX_extension__seg013 db '.LBX',0   ; DATA XREF: Load_LBX_Into_EMM+A3^o ...
// WZD dseg:7655 45 4D 4D 20 72 65 73 65 72 76 65 64 20 65 78 63+cnst_EMMErr_ResOut1 db 'EMM reserved exceeded by ',0
// WZD dseg:766F 20 62 6C 6F 63 6B 73 20 5B 00                   cnst_EMMErr_ResOut2 db ' blocks [',0    ; DATA XREF: Open_EMM_Handle+12C^o
// WZD dseg:7679 2E 4C 42 58 5D 00                               cnst_EMMErr_ResOut3 db '.LBX]',0        ; DATA XREF: Open_EMM_Handle+147^o
// WZD dseg:767F 20 72 65 6C 6F 61 64 65 64 20 69 6E 74 6F 20 45+cnst_EMMErr_Reload1 db ' reloaded into EMM, diff size =',0
// WZD dseg:769F 20 20 00                                        cnst_EMMErr_Space db '  ',0             ; DATA XREF: Open_EMM_Handle+1EC^o ...
// WZD dseg:76A2 45 4D 4D 20 32 6C 6F 6E 67 00                   UU_cnst_EMMErr_2long db 'EMM 2long',0   ; DATA XREF: Load_LBX_Into_EMM_Handle+A3^o
// WZD dseg:76AC 59 6F 75 20 6D 75 73 74 20 68 61 76 65 20 61 74+cnst_EMMErr_TooLow1 db 'You must have at least ',0
// WZD dseg:76C4 4B 20 6F 66 20 65 78 70 61 6E 64 65 64 20 6D 65+cnst_EMMErr_TooLow2 db 'K of expanded memory.',0

// WZD dseg:76C4                                                 END:  seg013 - Initialized Data



// WZD dseg:E5EA                                                 BEGIN:  seg013 - Unitialized Data

// WZD dseg:E5EA 00 00                                           EMM_Data_Prev_Level dw 0                 ; DATA XREF: Mark_EMM_Data_Block+6^w ...

// WZD dseg:E5EC
extern SAMB_ptr g_EmmHndl_OVERXYZ;

// WZD dseg:E5EE
extern int16_t EMM_Data_Level;

// WZD dseg:E5F0
extern SAMB_ptr _EMMDATAH_seg;

// WZD dseg:E5F2 00 00                                           dw 0

// WZD dseg:E5F4
extern byte_ptr _VGAFILEH_seg;

// WZD dseg:E5F6
extern int16_t EMM_Handle_Reserved;

// WZD dseg:E5F8
extern int16_t EmmHndlNbr_YOMOMA;

// WZD dseg:E5FA
extern int16_t EMM_OK;

// WZD dseg:E5FC
extern struct s_EMM_RECORD EMM_Table[40];

// WZD dseg:E7DC
/* private */ // extern int16_t EMM_MinKB;

// WZD dseg:E7DC                                                 END:  seg013 - Unitialized Data





#ifdef __cplusplus
extern "C" {
#endif



/* WIZARDS.EXE seg012 */

// WZD s012p01 - s012p12  the LIM EMS manager, declared in Platform.h



/* WIZARDS.EXE seg013 */

// WZD s013p01
void Init_EMS(void);

// WZD s013p02
SAMB_ptr Cache_Load_LBX(char * file_name);

// WZD s013p03
SAMB_ptr Load_LBX_Into_Reserved_EMM(char * file_name);

// WZD s013p04
SAMB_ptr Load_LBX_Into_EMM(char * file_name, int16_t reserved_flag);

// WZD s013p05
void Load_Record_Into_EMM(char * file_name, int16_t entry_num, char * handle_name);

// WZD s013p06
void Load_Record_Into_EMM_2(char * file_name, int16_t entry_num, char * handle_name);

// WZD s013p07
void Load_LBX_Record_Into_EMM(char * file_name, int16_t entry_num, int16_t format, char * emm_handle_name);

// WZD s013p08
void Load_Partial_Record_Into_EMM(char * file_name, int16_t entry_num, char * handle_name, int32_t offset, int32_t size);

// WZD s013p09
void Load_Partial_Record_Into_EMM_2(char * file_name, int16_t entry_num, char * handle_name, int32_t offset, int32_t size);

// WZD s013p10
void Load_Partial_LBX_Record_Into_EMM(char * file_name, int16_t entry_num, int16_t format, char * emm_handle_name, int32_t offset, int32_t size);

// WZD s013p11
SAMB_ptr Farload_EMM_Library(char * lbx_name, int16_t entry_num, SAMB_ptr SAMB_head, int16_t allocation_type, int16_t extended_flag);

// WZD s013p12
SAMB_ptr Load_Picture_Header_From_EMM(SAMB_ptr emm_handle, char * lbx_name, int16_t entry_num, SAMB_ptr SAMB_head, int16_t allocation_type, int16_t extended_flag);

// WZD s013p13
SAMB_ptr Farload_EMM_Library_Data(char * lbx_name, int16_t entry_num, SAMB_ptr SAMB_head, int16_t allocation_type, int16_t start_rec, int16_t num_recs, int16_t record_size);

// WZD s013p14
int16_t Farload_EMM_Data_Static(char * lbx_name, int16_t entry_num, void * target, int16_t start_rec, int16_t num_recs, int16_t record_size);

// WZD s013p15
SAMB_ptr Is_EMM_Handle_Open(char * handle_name);

// WZD s013p16
void Release_All_EMM_Handles(void);

// WZD s013p17
void Release_Reserved_EMM(void);

// WZD s013p18
void Release_LBX_From_EMM(char * lbx_name);

// WZD s013p19
int16_t EMM_Active(void);

// WZD s013p20
SAMB_ptr Open_EMM_Handle(int16_t page_count, const char *handle_name, int16_t reserved_flag);

// WZD s013p21
void Save_Block_To_EMM(SAMB_ptr source);

// WZD s013p22
void Restore_Block_From_EMM(SAMB_ptr target);

// WZD s013p23
void Save_Near_Block_To_EMM(byte_ptr source, uint16_t byte_count);

// WZD s013p24
void Restore_Near_Block_From_EMM(byte_ptr target, uint16_t byte_count);

// WZD s013p25
SAMB_ptr Map_EMM_Data(void);

// WZD s013p26
SAMB_ptr Allocate_First_EMM_Data_Block(uint16_t nparas);

// WZD s013p27
SAMB_ptr Allocate_Next_EMM_Data_Block(uint16_t nparas);

// WZD s013p28
void Mark_EMM_Data_Block(void);

// WZD s013p29
void Release_EMM_Data_Block(void);

// WZD s013p30
void Load_LBX_Into_EMM_Handle(char * file_name, SAMB_ptr emm_handle);

// WZD s013p31
void Set_EMM_Minimum(int amount);

// WZD s013p32
void EMM_Minimum_Message(char * string);



#ifdef __cplusplus
}
#endif

#endif  /* EMM_H */
