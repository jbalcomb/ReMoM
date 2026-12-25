/*
    MAGIC.EXE
        seg012
        seg013
    WIZARDS.EXE
        seg012
        seg013

NOTE(JimBalcomb,20260409): Last night, I started a new effort with Codex+GPT54 to build an EMS emulator. The new EMS folder is so I can give it access.
*/

#include "../../../ext/stu_compat.h"

#include "../Allocate.h"
#include "../DOS.h"  /* LOF(), DIR() */
#include "../EXIT.h"
#include "../FLIC_Draw.h"  /* FLIC_HDR_POS_EMM_* */
#include "../LBX_Load.h"  /* Error_Handler() */
#include "../MOX_BASE.h"
#include "../MOX_T4.h"  /* lbx_seek(), lbx_read_sgmt() */
#include "../MOX_TYPE.h"
#include "../random.h"   /* g_random_call_count for CALL_TRACE */

#include "../../../STU/src/STU_LOG.h"  /* CALL_TRACE */

#include <ctype.h>
#include <stdio.h>  /* FILE */
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

#include "EMS.h"




/* BEGIN:   CLAUDE */  /* the strings are writable arrays under their dseg addresses, as the rule has them */
// static const char cnst_EMMErr_ResOut1[] = "EMM reserved exceeded by ";
// static const char cnst_EMMErr_ResOut2[] = " blocks [";
// static const char cnst_EMMErr_ResOut3[] = ".LBX]";
// static const char cnst_EMMErr_Reload1[] = " reloaded into EMM, diff size =";
// static const char cnst_EMMErr_Space[]   = "  ";
// WZD dseg:7655
char cnst_EMMErr_ResOut1[] = "EMM reserved exceeded by ";
// WZD dseg:766F
char cnst_EMMErr_ResOut2[] = " blocks [";
// WZD dseg:7679
char cnst_EMMErr_ResOut3[] = ".LBX]";
// WZD dseg:767F
char cnst_EMMErr_Reload1[] = " reloaded into EMM, diff size =";
// WZD dseg:769F
char cnst_EMMErr_Space[] = "  ";
/* END:     CLAUDE */


// WZD dseg:760C                                                 BEGIN:  seg012 - Initialized Data


// WZD dseg:7628
int16_t EMM_Pages_Reserved = 40;

// WZD dseg:762A
int16_t EMM_Open_Handles = 0;

// WZD dseg:762C
/* CLAUDE */ char str_YO_MOMA[] = "YO MOMA";
// WZD dseg:7634
/* CLAUDE */ char str_YO_MOMA_2[] = "YO MOMA";
// WZD dseg:763E
/* CLAUDE */ char str_VGAFILEH[] = "VGAFILEH";
// WZD dseg:7647
/* CLAUDE */ char str_EMMDATAH[] = "EMMDATAH";

// WZD dseg:76AC
char cnst_EMMErr_TooLow1[] = "You must have at least ";
// WZD dseg:76C4
char cnst_EMMErr_TooLow2[] = "K of expanded memory.";
/* CLAUDE */ char str_LBX__seg013[] = ".LBX";
/* CLAUDE */ char str_EMM_2long__seg013[] = "EMM 2long";

// WZD dseg:763D                                                 END:  seg012 - Initialized Data


// WZD dseg:E5EA                                                 BEGIN:  seg013 - Uninitialized Data

static int16_t EMM_Data_Prev_Level = 0;

SAMB_ptr g_EmmHndl_OVERXYZ = 0;
int16_t EMM_Data_Level = 0;
SAMB_ptr _EMMDATAH_seg = 0;
byte_ptr _VGAFILEH_seg = 0;
int16_t EMM_Handle_Reserved = 0;
/* CLAUDE */ int16_t EmmHndlNbr_YOMOMA = 0;  /* a handle number, as in the asm (dw); the other handles are ReMoM EMM handles, the address of their pages */
int16_t EMM_OK = 0;

struct s_EMM_RECORD EMM_Table[40];
int16_t EMM_MinKB = 0;

// WZD dseg:E7DC                                                 END:  seg013 - Uninitialized Data


static int EMS_StrICmp(const char *a, const char *b)
{
    unsigned char ca;
    unsigned char cb;

    if(a == NULL && b == NULL) {
        return 0;
    }
    if(a == NULL) {
        return -1;
    }
    if(b == NULL) {
        return 1;
    }

    while(*a != '\0' || *b != '\0') {
        ca = (unsigned char)*a++;
        cb = (unsigned char)*b++;
        ca = (unsigned char)tolower(ca);
        cb = (unsigned char)tolower(cb);
        if(ca != cb) {
            return (int)ca - (int)cb;
        }
    }
    return 0;
}


/*
    WIZARDS.EXE seg012

    the LIM EMS manager: s012p01 - s012p12 call int 67h, so the platform emulates them (platform/ems/PFL_EMS.c, Platform.h)
*/



/*
    WIZARDS.EXE seg013
*/

// WZD s013p01
/*
    finds the EMM driver, opens the game's "YO MOMA" handle (or takes over the one an earlier run left open), registers the other named handles that are open,
    checks there are EMM_Pages_Reserved free pages, and opens the reserved VGAFILEH (5 pages) and EMMDATAH (4 pages) handles
    exits with the low-EMM message if there is no EMM driver, no "YO MOMA" handle, or too few free pages
*/
/* CLAUDE */  /* rebuilt from the asm; it replaces the EMS emulator's stand-in (a handle-table reset and a 1024-page EMMDATAH) and the platform's Init_EMS(), which only malloc'd VGAFILEH */
void Init_EMS(void)
{
    char dest[100] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };  /* asm: the frame holds 100 bytes for it, below handle_count */
    int16_t handle_count = 0;
    int16_t itr = 0;

    if(Test_For_EMM() != 0)
    {
        handle_count = Get_Open_EMM_Handle_Count();

        EmmHndlNbr_YOMOMA = 0;

        for(itr = 1; ((itr < handle_count) && (EmmHndlNbr_YOMOMA == 0)); itr++)
        {
            // if((Get_EMM_Handle_Name(dest, itr) != 0) && (stu_stricmp("YO MOMA", dest) == 0))
            /* CLAUDE */ if((Get_EMM_Handle_Name(dest, itr) != 0) && (stu_stricmp(str_YO_MOMA, dest) == 0))
            {
                EmmHndlNbr_YOMOMA = itr;
            }
        }

        EMM_Open_Handles = 0;

        if(EmmHndlNbr_YOMOMA == 0)
        {
            // /* HACK */ EmmHndlNbr_YOMOMA = Platform_EMM_Handle_Number(Open_EMM_Handle(1, "YO MOMA", 0));  /* asm: EmmHndlNbr_YOMOMA = Open_EMM_Handle(1, "YO MOMA", 0) -- a ReMoM EMM handle is the address of its pages */
            /* HACK */ /* CLAUDE */ EmmHndlNbr_YOMOMA = Platform_EMM_Handle_Number(Open_EMM_Handle(1, str_YO_MOMA_2, 0));  /* asm: EmmHndlNbr_YOMOMA = Open_EMM_Handle(1, "YO MOMA", 0) -- a ReMoM EMM handle is the address of its pages */
        }
        else
        {
            // stu_strcpy(EMM_Table[EMM_Open_Handles].name, "YO MOMA");
            /* CLAUDE */ stu_strcpy(EMM_Table[EMM_Open_Handles].name, str_YO_MOMA);
            EMM_Table[EMM_Open_Handles].reserved = 0;
            /* HACK */ EMM_Table[EMM_Open_Handles].handle = Platform_EMM_Handle_Address(EmmHndlNbr_YOMOMA);  /* asm: EMM_Table[EMM_Open_Handles].handle = EmmHndlNbr_YOMOMA */
            EMM_Open_Handles = 1;
        }

        if(EmmHndlNbr_YOMOMA <= 0)
        {
            EMM_Minimum_Message(dest);
            Exit_With_Message(dest);
        }

        EMM_OK = ST_TRUE;

        for(itr = (EmmHndlNbr_YOMOMA + 1); ((itr < 50) && (EMM_Open_Handles < 40)); itr++)
        {
            if((Get_EMM_Handle_Name(dest, itr) != 0) && (dest[0] != '\0'))
            {
                EMM_Table[EMM_Open_Handles].reserved = 0;
                stu_strcpy(EMM_Table[EMM_Open_Handles].name, dest);
                /* HACK */ EMM_Table[EMM_Open_Handles].handle = Platform_EMM_Handle_Address(itr);  /* asm: EMM_Table[EMM_Open_Handles].handle = itr */
                EMM_Open_Handles++;
            }
        }

        if(Get_Remaining_EMM_Blocks() < EMM_Pages_Reserved)
        {
            EMM_Minimum_Message(dest);
            Exit_With_Message(dest);
        }

        _VGAFILEH_seg = Open_EMM_Handle(5, str_VGAFILEH, 1);

        _EMMDATAH_seg = Open_EMM_Handle(4, str_EMMDATAH, 1);

        EMM_Data_Level = 0;
    }
    else
    {
        EMM_Minimum_Message(dest);
        Exit_With_Message(dest);
    }
}


// WZD s013p02
/*
    loads the LBX file file_name into an EMM handle of its own, not reserved (Load_LBX_Into_EMM())
*/
/* OGBUG: dead code -- no caller */
SAMB_ptr Cache_Load_LBX(char * file_name)
{
    return Load_LBX_Into_EMM(file_name, ST_FALSE);
}


// WZD s013p03
/*
    loads the LBX file file_name into an EMM handle of its own, reserved (Load_LBX_Into_EMM())
*/
SAMB_ptr Load_LBX_Into_Reserved_EMM(char * file_name)
{
    return Load_LBX_Into_EMM(file_name, ST_TRUE);
}


// WZD s013p04
/*
    loads the whole LBX file file_name into an EMM handle named after it (the file name upper case, without its extension), reserved if reserved_flag is ST_TRUE
    a handle that is not reserved is opened only if EMM_Pages_Reserved free pages are left beside it
    returns the EMM handle, or 0 if a handle that is not reserved can't be opened
    Strip_File_Extension() rewrites file_name in place
    exits with an error if the handle is already open, or if a reserved handle can't be opened
*/
SAMB_ptr Load_LBX_Into_EMM(char * file_name, int16_t reserved_flag)
{
    char handle_name[20] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    char lbx_file_name[20] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int32_t bytes_copied = 0;
    int32_t bytes_left = 0;
    int16_t logical_page = 0;
    uint16_t read_size = 0;
    SAMB_ptr page_frame = 0;
    int16_t page_count = 0;
    int16_t handle_exists = 0;
    SAMB_ptr emm_handle = 0;
    FILE * lbx_fptr = 0;
    int16_t itr = 0;
    int16_t pad_itr = 0;

    Strip_File_Extension(file_name);

    stu_strcpy(handle_name, file_name);

    for(itr = 0; handle_name[itr] != '\0'; itr++) { }

    for(pad_itr = itr; pad_itr < 9; pad_itr++) { handle_name[pad_itr] = '\0'; }

    handle_exists = ST_FALSE;

    for(itr = 0; itr < EMM_Open_Handles; itr++)
    {
        if(stu_stricmp(EMM_Table[itr].name, handle_name) == 0) { handle_exists = ST_TRUE; }
    }

    if(handle_exists != ST_FALSE) { Error_Handler(handle_name, le_load_reg_first, 0, ST_NULL); }

    /* OGBUG: when EMM is off, the handle table is full, or the file is empty or missing, emm_handle is returned without ever being set (stack garbage); the zero initializer stands in for it */
    if((EMM_OK != ST_FALSE) && (EMM_Open_Handles < 40))
    {
        stu_strcpy(lbx_file_name, handle_name);

        // stu_strcat(lbx_file_name, ".LBX");
        /* CLAUDE */ stu_strcat(lbx_file_name, str_LBX__seg013);

        bytes_left = LOF(lbx_file_name);

        if(bytes_left != 0)
        {
            page_count = (int16_t)(bytes_left / SZ_EMM_LOGICAL_PAGE);

            if((bytes_left % SZ_EMM_LOGICAL_PAGE) != 0) { page_count++; }

            if((reserved_flag == ST_FALSE) && ((uint16_t)Get_Remaining_EMM_Blocks() < (uint16_t)(EMM_Pages_Reserved + page_count))) { return ST_NULL; }

            emm_handle = Open_EMM_Handle(page_count, handle_name, reserved_flag);

            if(emm_handle != ST_NULL)
            {
                page_frame = Get_EMM_Frame_Seg();

                logical_page = 0;

                if(page_frame != ST_NULL)
                {
                    lbx_fptr = lbx_open(lbx_file_name);

                    if(lbx_fptr != NULL)
                    {
                        /* OGBUG: dead store -- bytes_copied is counted and never read */
                        bytes_copied = 0;

                        read_size = SZ_EMM_LOGICAL_PAGE;

                        while(bytes_left >= SZ_EMM_LOGICAL_PAGE)
                        {
                            bytes_left -= SZ_EMM_LOGICAL_PAGE;
                            Map_EMM_Frame(emm_handle, logical_page);
                            lbx_read_sgmt(page_frame, read_size, lbx_fptr);
                            logical_page++;
                            bytes_copied += SZ_EMM_LOGICAL_PAGE;
                        }

                        if(bytes_left > 0)
                        {
                            read_size = (uint16_t)bytes_left;
                            Map_EMM_Frame(emm_handle, logical_page);
                            lbx_read_sgmt(page_frame, read_size, lbx_fptr);
                        }

                        lbx_close(lbx_fptr);
                    }
                }
            }
            else
            {
                if(reserved_flag == ST_TRUE) { Error_Handler(file_name, le_emm_swap_fail, 0, ST_NULL); }
            }
        }
    }

    return emm_handle;
}


// WZD s013p05
/*
    loads entry entry_num of the LBX file file_name into an EMM handle named handle_name (Load_LBX_Record_Into_EMM())
*/
/* OGBUG: dead code -- no caller */
void Load_Record_Into_EMM(char * file_name, int16_t entry_num, char * handle_name)
{
    Load_LBX_Record_Into_EMM(file_name, entry_num, 0, handle_name);
}


// WZD s013p06
/*
    loads entry entry_num of the LBX file file_name, whose entry table follows a 512-byte prefix, into an EMM handle named handle_name (Load_LBX_Record_Into_EMM())
*/
/* OGBUG: dead code -- no caller */
void Load_Record_Into_EMM_2(char * file_name, int16_t entry_num, char * handle_name)
{
    Load_LBX_Record_Into_EMM(file_name, entry_num, 1, handle_name);
}


// WZD s013p07
/*
    loads entry entry_num of the LBX file file_name into an EMM handle named emm_handle_name, not reserved
    format is passed to Open_Farload_Entry(): 1 says the entry table follows a 512-byte prefix
    Strip_File_Extension() rewrites file_name in place
    exits with an error if the handle is already open, the entry can't be read, or the handle can't be opened
*/
/* OGBUG: dead code -- its only callers, Load_Record_Into_EMM() and Load_Record_Into_EMM_2(), have no caller */
void Load_LBX_Record_Into_EMM(char * file_name, int16_t entry_num, int16_t format, char * emm_handle_name)
{
    char handle_name[20] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    char lbx_file_name[20] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int32_t entry_start = 0;
    int32_t entry_length = 0;
    int32_t bytes_left = 0;
    uint16_t read_size = 0;
    SAMB_ptr page_frame = 0;
    int16_t page_count = 0;
    int16_t logical_page = 0;
    int16_t handle_exists = 0;
    SAMB_ptr emm_handle = 0;
    FILE * lbx_fptr = 0;
    int16_t itr = 0;
    int16_t pad_itr = 0;

    Strip_File_Extension(file_name);

    stu_strcpy(lbx_file_name, file_name);

    stu_strcpy(handle_name, emm_handle_name);

    for(itr = 0; handle_name[itr] != '\0'; itr++) { }

    for(pad_itr = itr; pad_itr < 9; pad_itr++) { handle_name[pad_itr] = '\0'; }

    handle_exists = ST_FALSE;

    for(itr = 0; itr < EMM_Open_Handles; itr++)
    {
        if(stu_stricmp(EMM_Table[itr].name, handle_name) == 0) { handle_exists = ST_TRUE; }
    }

    if(handle_exists != ST_FALSE) { Error_Handler(lbx_file_name, le_load_reg_first, 0, ST_NULL); }

    if((EMM_OK != ST_FALSE) && (EMM_Open_Handles < 40))
    {
        lbx_fptr = Open_Farload_Entry(lbx_file_name, entry_num, &entry_start, &entry_length, format);

        if(lbx_seek(entry_start, lbx_fptr) == 0) { Error_Handler(lbx_file_name, le_corrupted, entry_num, ST_NULL); }

        page_count = (int16_t)(entry_length / SZ_EMM_LOGICAL_PAGE);

        if((entry_length % SZ_EMM_LOGICAL_PAGE) != 0) { page_count++; }

        emm_handle = Open_EMM_Handle(page_count, handle_name, ST_FALSE);

        if(emm_handle == ST_NULL) { Error_Handler(lbx_file_name, le_low_emm, 0, ST_NULL); }

        page_frame = Get_EMM_Frame_Seg();

        logical_page = 0;

        bytes_left = entry_length;

        read_size = SZ_EMM_LOGICAL_PAGE;

        while(bytes_left >= SZ_EMM_LOGICAL_PAGE)
        {
            bytes_left -= SZ_EMM_LOGICAL_PAGE;
            Map_EMM_Frame(emm_handle, logical_page);
            lbx_read_sgmt(page_frame, read_size, lbx_fptr);
            logical_page++;
        }

        if(bytes_left > 0)
        {
            /* OGBUG: reads only bytes_left % 16 bytes of the last part page, not bytes_left -- up to 16383 bytes at the end of the entry are never loaded */
            read_size = (uint16_t)(bytes_left % 16);
            Map_EMM_Frame(emm_handle, logical_page);
            lbx_read_sgmt(page_frame, read_size, lbx_fptr);
        }
    }
}


// WZD s013p08
/*
    loads size bytes, from offset, of entry entry_num of the LBX file file_name into an EMM handle named handle_name (Load_Partial_LBX_Record_Into_EMM())
*/
/* OGBUG: dead code -- no caller */
void Load_Partial_Record_Into_EMM(char * file_name, int16_t entry_num, char * handle_name, int32_t offset, int32_t size)
{
    Load_Partial_LBX_Record_Into_EMM(file_name, entry_num, 0, handle_name, offset, size);
}


// WZD s013p09
/*
    loads size bytes, from offset, of entry entry_num of the LBX file file_name, whose entry table follows a 512-byte prefix, into an EMM handle named handle_name (Load_Partial_LBX_Record_Into_EMM())
*/
/* OGBUG: dead code -- no caller */
void Load_Partial_Record_Into_EMM_2(char * file_name, int16_t entry_num, char * handle_name, int32_t offset, int32_t size)
{
    Load_Partial_LBX_Record_Into_EMM(file_name, entry_num, 1, handle_name, offset, size);
}


// WZD s013p10
/*
    loads at most size bytes, from offset, of entry entry_num of the LBX file file_name into an EMM handle named emm_handle_name
    format is passed to Open_Farload_Entry(): 1 says the entry table follows a 512-byte prefix
    Strip_File_Extension() rewrites file_name in place
    exits with an error if the handle is already open, offset is past the entry's end, the entry can't be read, or the handle can't be opened
*/
/* OGBUG: dead code -- its only callers, Load_Partial_Record_Into_EMM() and Load_Partial_Record_Into_EMM_2(), have no caller */
void Load_Partial_LBX_Record_Into_EMM(char * file_name, int16_t entry_num, int16_t format, char * emm_handle_name, int32_t offset, int32_t size)
{
    char handle_name[20] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    char lbx_file_name[20] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int32_t entry_start = 0;
    int32_t entry_length = 0;
    int32_t bytes_left = 0;
    uint16_t read_size = 0;
    SAMB_ptr page_frame = 0;
    int16_t page_count = 0;
    int16_t logical_page = 0;
    int16_t handle_exists = 0;
    SAMB_ptr emm_handle = 0;
    FILE * lbx_fptr = 0;
    int16_t itr = 0;
    int16_t pad_itr = 0;

    Strip_File_Extension(file_name);

    stu_strcpy(lbx_file_name, file_name);

    stu_strcpy(handle_name, emm_handle_name);

    for(itr = 0; handle_name[itr] != '\0'; itr++) { }

    for(pad_itr = itr; pad_itr < 9; pad_itr++) { handle_name[pad_itr] = '\0'; }

    handle_exists = ST_FALSE;

    for(itr = 0; itr < EMM_Open_Handles; itr++)
    {
        if(stu_stricmp(EMM_Table[itr].name, handle_name) == 0) { handle_exists = ST_TRUE; }
    }

    if(handle_exists != ST_FALSE) { Error_Handler(lbx_file_name, le_load_reg_first, 0, ST_NULL); }

    if((EMM_OK != ST_FALSE) && (EMM_Open_Handles < 40))
    {
        lbx_fptr = Open_Farload_Entry(lbx_file_name, entry_num, &entry_start, &entry_length, format);

        entry_start += offset;

        entry_length -= offset;

        if(entry_length <= 0) { Error_Handler(lbx_file_name, le_corrupted, entry_num, ST_NULL); }

        if(size < entry_length) { entry_length = size; }

        if(lbx_seek(entry_start, lbx_fptr) == 0) { Error_Handler(lbx_file_name, le_corrupted, entry_num, ST_NULL); }

        page_count = (int16_t)(entry_length / SZ_EMM_LOGICAL_PAGE);

        if((entry_length % SZ_EMM_LOGICAL_PAGE) != 0) { page_count++; }

        /* OGBUG: Open_EMM_Handle() is passed only page_count and handle_name -- its reserved_flag is whatever word is on the stack above them (this function's saved DI) */
        /* HACK */ emm_handle = Open_EMM_Handle(page_count, handle_name, ST_FALSE);  /* asm: Open_EMM_Handle(page_count, handle_name) */

        if(emm_handle == ST_NULL) { Error_Handler(lbx_file_name, le_low_emm, 0, ST_NULL); }

        page_frame = Get_EMM_Frame_Seg();

        logical_page = 0;

        bytes_left = entry_length;

        read_size = SZ_EMM_LOGICAL_PAGE;

        while(bytes_left >= SZ_EMM_LOGICAL_PAGE)
        {
            bytes_left -= SZ_EMM_LOGICAL_PAGE;
            Map_EMM_Frame(emm_handle, logical_page);
            lbx_read_sgmt(page_frame, read_size, lbx_fptr);
            logical_page++;
        }

        if(bytes_left > 0)
        {
            read_size = (uint16_t)bytes_left;
            Map_EMM_Frame(emm_handle, logical_page);
            lbx_read_sgmt(page_frame, read_size, lbx_fptr);
        }
    }
}


// WZD s013p11
/*
    loads entry entry_num of the LBX file cached in EMM under the handle named lbx_name, into memory allocated as allocation_type says, as Farload_Library() does from the file
    extended_flag says the entry table follows a 512-byte prefix
    from a reserved handle it loads only the entry's picture header (Load_Picture_Header_From_EMM()), and only from an LBX of pictures
    returns the loaded data, or 0 if there is no such handle, entry_num is past the entry count, the entry is empty, or the allocation fails
    ReMoM never opens an EMM handle under an LBX name, so Is_EMM_Handle_Open() returns 0 and this returns 0
*/
SAMB_ptr Farload_EMM_Library(char * lbx_name, int16_t entry_num, SAMB_ptr SAMB_head, int16_t allocation_type, int16_t extended_flag)
{
    SAMB_ptr emm_handle = 0;
    int16_t num_entries = 0;
    int16_t lbx_file_type = 0;
    uint16_t read_size = 0;
    SAMB_ptr rvr_SAMB_data = 0;
    uint16_t num_blocks = 0;
    int32_t entry_start = 0;
    int32_t entry_length = 0;
    int32_t header_offset = 0;
    SAMB_ptr SAMB_data = 0;

    SAMB_data = ST_NULL;

    emm_handle = Is_EMM_Handle_Open(lbx_name);

    if(emm_handle != ST_NULL)
    {
        if(EMM_Handle_Reserved == ST_TRUE)
        {
            Copy_EMM_To_Far(0, (SAMB_ptr)&lbx_file_type, 6, 2, emm_handle);

            if(lbx_file_type != 0) { Error_Handler(lbx_name, le_cantload_reserved, entry_num, ST_NULL); }
            else { SAMB_data = Load_Picture_Header_From_EMM(emm_handle, lbx_name, entry_num, SAMB_head, allocation_type, extended_flag); }
        }
        else
        {
            Copy_EMM_To_Far(0, (SAMB_ptr)&num_entries, 0, 2, emm_handle);

            if(entry_num >= num_entries) { return ST_NULL; }

            header_offset = ((extended_flag == ST_FALSE) ? (((int32_t)entry_num * 4) + 8) : (((int32_t)entry_num * 4) + 520));

            Copy_EMM_To_Far(0, (SAMB_ptr)&entry_start, header_offset, 4, emm_handle);

            Copy_EMM_To_Far(0, (SAMB_ptr)&entry_length, (header_offset + 4), 4, emm_handle);

            entry_length -= entry_start;

            if(entry_length > 0)
            {
                num_blocks = (uint16_t)(entry_length / 16);

                /* OGBUG: rounds up on the paragraph count instead of the byte remainder -- an entry of 256 * n bytes plus 1 to 15 gets one paragraph too few, and its last bytes are read past the allocation */
                if((num_blocks % 16) != 0) { num_blocks++; }

                switch(allocation_type)
                {
                    case sa_Single:
                    {
                        SAMB_data = Allocate_Space_No_Header2(num_blocks);
                        if(SAMB_data == ST_NULL) { return ST_NULL; }
                    } break;
                    case sa_First:
                    {
                        if(Block_Is_Valid(SAMB_head) == ST_FAILURE) { return ST_NULL; }
                        if((Far_Peek_Word(SAMB_head, SAMB_SIZE) - 1) < num_blocks) { return ST_NULL; }
                        SAMB_data = (SAMB_head + SZ_PARAGRAPH_B);
                        Far_Poke_Word(SAMB_head, SAMB_USED, (num_blocks + 1));
                    } break;
                    case sa_Next:
                    {
                        /* OGBUG: passes !SAMB_head, 1 or 0, instead of SAMB_head, and fails when that 'allocation' checks out -- in DOS it reads segment 0 or 1, so the test never fails and SAMB_head is never checked */
                        /* HACK */ if(ST_FAILURE != ST_FAILURE) { return ST_NULL; }  /* asm: Block_Is_Valid(!SAMB_head) -- in DOS that reads segment 0 or 1, the interrupt table, which never has the allocation signatures, so it fails and this never fires; ReMoM can't read address 0 or 1 */
                        if(Get_Remaining_Block_Space(SAMB_head) < num_blocks) { return ST_NULL; }
                        SAMB_data = (SAMB_head + (Far_Peek_Word(SAMB_head, SAMB_USED) * SZ_PARAGRAPH_B));
                        Far_Poke_Word(SAMB_head, SAMB_USED, (num_blocks + Far_Peek_Word(SAMB_head, SAMB_USED)));
                    } break;
                }

                if(SAMB_data != ST_NULL)
                {
                    rvr_SAMB_data = SAMB_data;
                    read_size = 32768;
                    while(entry_length > 32768)
                    {
                        entry_length -= 32768;
                        Copy_EMM_To_Far(0, rvr_SAMB_data, entry_start, read_size, emm_handle);
                        entry_start += 32768;
                        rvr_SAMB_data += (2048 * SZ_PARAGRAPH_B);
                    }
                    if(entry_length > 0)
                    {
                        /* OGBUG: an entry of exactly 32768 * n bytes leaves 32768 here, which wraps to 0, so its last 32768 bytes are never read */
                        read_size = (uint16_t)(entry_length % 32768);
                        Copy_EMM_To_Far(0, rvr_SAMB_data, entry_start, read_size, emm_handle);
                    }
                }
            }
        }
    }

    return SAMB_data;
}


// WZD s013p12
/*
    for a reserved EMM handle: loads only the 16-byte picture header of entry entry_num, and points it at the picture in EMM (handle, logical page, offset in that page)
    extended_flag is not read: the entry table is always read at offset 8
*/
SAMB_ptr Load_Picture_Header_From_EMM(SAMB_ptr emm_handle, char * lbx_name, int16_t entry_num, SAMB_ptr SAMB_head, int16_t allocation_type, int16_t extended_flag)
{
    int16_t num_entries = 0;
    uint16_t num_blocks = 0;
    uint16_t page_offset = 0;
    uint16_t logical_page = 0;
    int32_t entry_start = 0;
    int32_t header_offset = 0;
    SAMB_ptr SAMB_data = 0;

    SAMB_data = ST_NULL;

    Copy_EMM_To_Far(0, (SAMB_ptr)&num_entries, 0, 2, emm_handle);

    if(entry_num >= num_entries) { Error_Handler(lbx_name, le_entries_exceeded, entry_num, ST_NULL); }

    header_offset = (((int32_t)entry_num * 4) + 8);

    Copy_EMM_To_Far(0, (SAMB_ptr)&entry_start, header_offset, 4, emm_handle);

    num_blocks = 1;

    switch(allocation_type)
    {
        case sa_Single:
        {
            SAMB_data = Allocate_Space_No_Header2(num_blocks);
            if(SAMB_data == ST_NULL) { Error_Handler(lbx_name, le_low_RAM, entry_num, ST_NULL); }
        } break;
        case sa_First:
        {
            if(Block_Is_Valid(SAMB_head) == ST_FAILURE) { Error_Handler(lbx_name, le_alloc_fail, entry_num, ST_NULL); }
            if((Far_Peek_Word(SAMB_head, SAMB_SIZE) - 1) < num_blocks) { Error_Handler(lbx_name, le_reload_fail, entry_num, 1); }
            SAMB_data = (SAMB_head + SZ_PARAGRAPH_B);
            Far_Poke_Word(SAMB_head, SAMB_USED, (num_blocks + 1));
        } break;
        case sa_Next:
        {
            /* OGBUG: passes !SAMB_head, as Farload_EMM_Library() does */
            /* HACK */ if(ST_FAILURE != ST_FAILURE) { Error_Handler(lbx_name, le_alloc_fail, entry_num, ST_NULL); }  /* asm: Block_Is_Valid(!SAMB_head) -- in DOS that reads segment 0 or 1, the interrupt table, which never has the allocation signatures, so it fails and this never fires; ReMoM can't read address 0 or 1 */
            if(Get_Remaining_Block_Space(SAMB_head) < num_blocks) { Error_Handler(lbx_name, le_reload_fail, entry_num, 1); }
            SAMB_data = (SAMB_head + (Far_Peek_Word(SAMB_head, SAMB_USED) * SZ_PARAGRAPH_B));
            Far_Poke_Word(SAMB_head, SAMB_USED, (num_blocks + Far_Peek_Word(SAMB_head, SAMB_USED)));
        } break;
    }

    logical_page = (uint16_t)(entry_start / SZ_EMM_LOGICAL_PAGE);

    page_offset = (uint16_t)(entry_start % SZ_EMM_LOGICAL_PAGE);

    Copy_EMM_To_Far(0, SAMB_data, entry_start, 16, emm_handle);

    /* HACK */ Far_Poke_Byte(SAMB_data, FLIC_HDR_POS_EMM_HANDLE_NUMBER, Platform_EMM_Handle_Number(emm_handle));  /* asm: farpokeb(SAMB_data, 0Ah, emm_handle) -- a ReMoM handle is the address of its pages; the header gets its number */

    Far_Poke_Byte(SAMB_data, FLIC_HDR_POS_EMM_LOGICAL_PAGE_NUMBER, logical_page);

    Far_Poke_Word(SAMB_data, FLIC_HDR_POS_EMM_LOGICAL_PAGE_OFFSET, page_offset);

    return SAMB_data;
}


// WZD s013p13
/*
    loads num_recs records of record_size bytes, from start_rec, of entry entry_num of the LBX file cached in EMM under the handle named lbx_name,
    into memory allocated as allocation_type says, as Farload_Library_Data() does from the file
    returns the loaded data, or 0 if there is no such handle, entry_num is past the entry count, the entry is empty, the records don't fit the entry, or the allocation fails
*/
SAMB_ptr Farload_EMM_Library_Data(char * lbx_name, int16_t entry_num, SAMB_ptr SAMB_head, int16_t allocation_type, int16_t start_rec, int16_t num_recs, int16_t record_size)
{
    int32_t header_offset = 0;
    int32_t entry_length = 0;
    int32_t entry_start = 0;
    uint16_t max_records = 0;
    uint16_t rec_size = 0;
    uint16_t num_blocks = 0;
    SAMB_ptr rvr_SAMB_data = 0;
    uint16_t read_size = 0;
    int16_t num_entries = 0;
    SAMB_ptr SAMB_data = 0;
    SAMB_ptr emm_handle = 0;

    SAMB_data = ST_NULL;

    emm_handle = Is_EMM_Handle_Open(lbx_name);

    if(emm_handle != ST_NULL)
    {
        Copy_EMM_To_Far(0, (SAMB_ptr)&num_entries, 0, 2, emm_handle);

        if(entry_num >= num_entries) { return ST_NULL; }

        header_offset = (((int32_t)entry_num * 4) + 8);

        Copy_EMM_To_Far(0, (SAMB_ptr)&entry_start, header_offset, 4, emm_handle);

        Copy_EMM_To_Far(0, (SAMB_ptr)&entry_length, (header_offset + 4), 4, emm_handle);

        entry_length -= entry_start;

        if(entry_length > 0)
        {
            header_offset = entry_start;

            Copy_EMM_To_Far(0, (SAMB_ptr)&max_records, header_offset, 2, emm_handle);

            Copy_EMM_To_Far(0, (SAMB_ptr)&rec_size, (header_offset + 2), 2, emm_handle);

            if((rec_size == 0) || (record_size != rec_size)) { return ST_NULL; }

            if((uint16_t)(start_rec + num_recs) > max_records) { return ST_NULL; }

            entry_start += (((int32_t)start_rec * rec_size) + 4);

            entry_length = ((int32_t)num_recs * rec_size);

            num_blocks = (uint16_t)((entry_length / 16) + 1);

            switch(allocation_type)
            {
                case sa_Single:
                {
                    SAMB_data = Allocate_Space_No_Header2(num_blocks);
                    if(SAMB_data == ST_NULL) { return ST_NULL; }
                } break;
                case sa_First:
                {
                    if(Block_Is_Valid(SAMB_head) == ST_FAILURE) { return ST_NULL; }
                    if((Far_Peek_Word(SAMB_head, SAMB_SIZE) - 1) < num_blocks) { return ST_NULL; }
                    SAMB_data = (SAMB_head + SZ_PARAGRAPH_B);
                    Far_Poke_Word(SAMB_head, SAMB_USED, (num_blocks + 1));
                } break;
                case sa_Next:
                {
                    /* OGBUG: passes !SAMB_head, as Farload_EMM_Library() does */
                    /* HACK */ if(ST_FAILURE != ST_FAILURE) { return ST_NULL; }  /* asm: Block_Is_Valid(!SAMB_head) -- in DOS that reads segment 0 or 1, the interrupt table, which never has the allocation signatures, so it fails and this never fires; ReMoM can't read address 0 or 1 */
                    if(Get_Remaining_Block_Space(SAMB_head) < num_blocks) { return ST_NULL; }
                    SAMB_data = (SAMB_head + (Far_Peek_Word(SAMB_head, SAMB_USED) * SZ_PARAGRAPH_B));
                    Far_Poke_Word(SAMB_head, SAMB_USED, (num_blocks + Far_Peek_Word(SAMB_head, SAMB_USED)));
                } break;
            }

            if(SAMB_data != ST_NULL)
            {
                rvr_SAMB_data = SAMB_data;
                read_size = 32768;
                while(entry_length > 32768)
                {
                    entry_length -= 32768;
                    Copy_EMM_To_Far(0, rvr_SAMB_data, entry_start, read_size, emm_handle);
                    entry_start += 32768;
                    rvr_SAMB_data += (2048 * SZ_PARAGRAPH_B);
                }
                if(entry_length > 0)
                {
                    /* OGBUG: as in Farload_EMM_Library(), a load of exactly 32768 * n bytes leaves 32768 here, which wraps to 0, so its last 32768 bytes are never read */
                    read_size = (uint16_t)(entry_length % 32768);
                    Copy_EMM_To_Far(0, rvr_SAMB_data, entry_start, read_size, emm_handle);
                }
            }
        }
    }

    return SAMB_data;
}


// WZD s013p14
/*
    loads num_recs records of record_size bytes, from start_rec, of entry entry_num of the LBX file cached in EMM under the handle named lbx_name, into target
    returns ST_FAILURE if there is no such handle, entry_num is past the entry count, or the records don't fit the entry; otherwise ST_SUCCESS, also when the entry is empty and nothing is loaded
*/
int16_t Farload_EMM_Data_Static(char * lbx_name, int16_t entry_num, void * target, int16_t start_rec, int16_t num_recs, int16_t record_size)
{
    int16_t loaded_flag = 0;
    int16_t num_entries = 0;
    int16_t read_size = 0;
    int16_t num_paragraphs = 0;
    uint16_t rec_size = 0;
    uint16_t max_records = 0;
    int32_t entry_start = 0;
    int32_t entry_length = 0;
    int32_t emm_offset = 0;
    SAMB_ptr emm_handle = 0;

    /* OGBUG: dead store -- loaded_flag is set and never read */
    loaded_flag = 0;

    emm_handle = Is_EMM_Handle_Open(lbx_name);

    if(emm_handle != ST_NULL)
    {
        Copy_EMM_To_Far(0, (SAMB_ptr)&num_entries, 0, 2, emm_handle);

        if(entry_num >= num_entries) { return ST_FAILURE; }

        emm_offset = (8 + ((int32_t)entry_num * 4));

        Copy_EMM_To_Far(0, (SAMB_ptr)&entry_start, emm_offset, 4, emm_handle);

        Copy_EMM_To_Far(0, (SAMB_ptr)&entry_length, (emm_offset + 4), 4, emm_handle);

        entry_length -= entry_start;

        if(entry_length > 0)
        {
            emm_offset = entry_start;

            Copy_EMM_To_Far(0, (SAMB_ptr)&max_records, emm_offset, 2, emm_handle);

            Copy_EMM_To_Far(0, (SAMB_ptr)&rec_size, (emm_offset + 2), 2, emm_handle);

            if((rec_size == 0) || (record_size != rec_size)) { return ST_FAILURE; }

            if((uint16_t)(start_rec + num_recs) > max_records) { return ST_FAILURE; }

            entry_start += ((start_rec * (int32_t)rec_size) + 4);

            entry_length = (num_recs * (int32_t)rec_size);

            /* OGBUG: dead store -- num_paragraphs is set and never read */
            num_paragraphs = (int16_t)((entry_length / 16) + 1);

            /* OGBUG  a load of 32768 bytes or more wraps to its remainder here, while Farload_Data_Static() reads up to 59999 bytes from the file */
            read_size = (int16_t)(entry_length % 32768);

            Copy_EMM_To_Far(0, (SAMB_ptr)target, entry_start, read_size, emm_handle);
        }
    }
    else
    {
        return ST_FAILURE;
    }

    return ST_SUCCESS;
}


// WZD s013p15
/*
    returns the EMM handle of the open handle named handle_name, or 0 if there is none, and sets EMM_Handle_Reserved to that handle's reserved flag
*/
SAMB_ptr Is_EMM_Handle_Open(char * handle_name)
{
    SAMB_ptr emm_handle = 0;
    int16_t itr = 0;

    emm_handle = 0;

    for(itr = 0; ((itr < EMM_Open_Handles) && (emm_handle == 0)); itr++)
    {
        if(stu_stricmp(EMM_Table[itr].name, handle_name) == 0)
        {
            emm_handle = EMM_Table[itr].handle;
            EMM_Handle_Reserved = EMM_Table[itr].reserved;
        }
    }

    return emm_handle;
}


// WZD s013p16
void Release_All_EMM_Handles(void)
{
    int16_t itr = 0;
    for (itr = 0; itr < EMM_Open_Handles; itr++)
    {
        Release_EMM_Handle(EMM_Table[itr].handle);
    }
    if(g_EmmHndl_OVERXYZ != 0) { Release_EMM_Handle(g_EmmHndl_OVERXYZ); }
}


// WZD s013p17
/*
    releases every reserved EMM handle; they stay in EMM_Table
*/
void Release_Reserved_EMM(void)
{
    int16_t itr = 0;

    for(itr = 0; itr < EMM_Open_Handles; itr++)
    {
        if(EMM_Table[itr].reserved == ST_TRUE) { Release_EMM_Handle(EMM_Table[itr].handle); }
    }
}


// WZD s013p18
/*
    releases the EMM handle named after the LBX file lbx_name (Load_LBX_Into_EMM()), if it is open and the file is there, gives its pages back to EMM_Pages_Reserved if it was reserved,
    and takes it out of EMM_Table
*/
/* OGBUG: dead code -- no caller */
void Release_LBX_From_EMM(char * lbx_name)
{
    char handle_name[30] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    char file_name[20] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t handle_number = 0;
    SAMB_ptr emm_handle = 0;
    int16_t itr = 0;

    stu_strcpy(handle_name, lbx_name);

    Strip_File_Extension(handle_name);

    emm_handle = Is_EMM_Handle_Open(handle_name);

    stu_strcpy(file_name, handle_name);

    // stu_strcat(file_name, ".LBX");
    /* CLAUDE */ stu_strcat(file_name, str_LBX__seg013);

    if(emm_handle != ST_NULL)
    {
        if(DIR(file_name, handle_name) != ST_FAILURE)
        {
            if(EMM_Handle_Reserved == ST_TRUE) { EMM_Pages_Reserved += Get_EMM_Handle_Blocks(emm_handle); }

            /* HACK */ handle_number = Platform_EMM_Handle_Number(emm_handle);  /* the asm's EMM handle is its handle number; ReMoM's is the address of its pages, so the number is taken while the handle is still open */

            Release_EMM_Handle(emm_handle);

            /* OGBUG: the table is closed up from the handle number, not from the handle's place in EMM_Table -- unless the two are the same, the entry dropped is the one at that number, and the released handle's entry stays */
            /* HACK */ for(itr = handle_number; itr < (EMM_Open_Handles - 1); itr++)  /* asm: itr = emm_handle */
            {
                stu_strcpy(EMM_Table[itr].name, EMM_Table[(itr + 1)].name);
                EMM_Table[itr].handle = EMM_Table[(itr + 1)].handle;
                EMM_Table[itr].reserved = EMM_Table[(itr + 1)].reserved;
            }

            EMM_Open_Handles--;
        }
    }
}


// WZD s013p19
/* OGBUG: dead code -- no caller */
int16_t EMM_Active(void)
{
    return EMM_OK;
}


// WZD s013p20
SAMB_ptr Open_EMM_Handle(int16_t page_count, const char *handle_name, int16_t reserved_flag)
{
    char buffer[20];
    int handle_idx;
    int itr;
    SAMB_ptr emm_handle;

    if(handle_name == NULL || handle_name[0] == '\0') {
        return NULL;
    }

    handle_idx = ST_UNDEFINED;

    for (itr = 0; itr < EMM_Open_Handles; itr++) {
        if(EMS_StrICmp(handle_name, EMM_Table[itr].name) == 0) {
            handle_idx = itr;
        }
    }

    if(handle_idx == ST_UNDEFINED) {
        if(EMM_Open_Handles >= 40) {
            Exit_With_Message("EMM handle table overflow");
            return NULL;
        }

        strncpy(EMM_Table[EMM_Open_Handles].name, handle_name, 8);
        EMM_Table[EMM_Open_Handles].name[8] = '\0';

        if(reserved_flag == ST_TRUE && EMM_Table[EMM_Open_Handles].name[0] != '\0') {
            EMM_Table[EMM_Open_Handles].name[0] = (char)(-(signed char)EMM_Table[EMM_Open_Handles].name[0]);
        }

        emm_handle = Allocate_EMM_Space(page_count, EMM_Table[EMM_Open_Handles].name);
        if(emm_handle == NULL) {
            return NULL;
        }

        strncpy(EMM_Table[EMM_Open_Handles].name, handle_name, 8);
        EMM_Table[EMM_Open_Handles].name[8] = '\0';
        EMM_Table[EMM_Open_Handles].reserved = (char)reserved_flag;
        EMM_Table[EMM_Open_Handles].handle = emm_handle;
        EMM_Open_Handles++;

        if(reserved_flag == ST_TRUE) {
            EMM_Pages_Reserved -= page_count;
        }

        if(EMM_Pages_Reserved < 0) {
            stu_itoa(-EMM_Pages_Reserved, buffer, 10);
            stu_strcpy(near_buffer, cnst_EMMErr_ResOut1);
            stu_strcat(near_buffer, buffer);
            stu_strcat(near_buffer, cnst_EMMErr_ResOut2);
            stu_strcat(near_buffer, handle_name);
            stu_strcat(near_buffer, cnst_EMMErr_ResOut3);
            Exit_With_Message(near_buffer);
        }

        return emm_handle;
    }

    emm_handle = EMM_Table[handle_idx].handle;

    if(Get_EMM_Handle_Blocks(emm_handle) < page_count) {
        stu_itoa(page_count, buffer, 10);
        stu_strcpy(near_buffer, handle_name);
        stu_strcat(near_buffer, cnst_EMMErr_Reload1);
        stu_strcat(near_buffer, cnst_EMMErr_Space);
        stu_strcat(near_buffer, buffer);
        Exit_With_Message(near_buffer);
    }

    return emm_handle;
}


// WZD s013p21
/*
    copies 16384 bytes from source into VGAFILEH's logical page 4, its last
*/
/* OGBUG: dead code -- no caller */
void Save_Block_To_EMM(SAMB_ptr source)
{
    Copy_Far_To_EMM(0, source, 65536, SZ_EMM_LOGICAL_PAGE, _VGAFILEH_seg);
}


// WZD s013p22
/*
    copies VGAFILEH's logical page 4, its last, into the 16384 bytes at target
*/
/* OGBUG: dead code -- no caller */
void Restore_Block_From_EMM(SAMB_ptr target)
{
    Copy_EMM_To_Far(0, target, 65536, SZ_EMM_LOGICAL_PAGE, _VGAFILEH_seg);
}


// WZD s013p23
/*
    copies byte_count bytes from the near buffer source into VGAFILEH, from the start of its logical page 4
*/
/* OGBUG: dead code -- no caller */
void Save_Near_Block_To_EMM(byte_ptr source, uint16_t byte_count)
{
    byte_ptr data_segment = 0;

    /* HACK */ data_segment = source;  /* asm: data_segment = _DS -- the segment of the near buffer; ReMoM's buffer is one whole address */

    /* HACK */ Copy_Far_To_EMM(0, data_segment, 65536, byte_count, _VGAFILEH_seg);  /* asm: Copy_Far_To_EMM(source, data_segment, 65536, byte_count, _VGAFILEH_seg) */
}


// WZD s013p24
/*
    copies byte_count bytes from VGAFILEH, from the start of its logical page 4, into the near buffer target
*/
/* OGBUG: dead code -- no caller */
void Restore_Near_Block_From_EMM(byte_ptr target, uint16_t byte_count)
{
    byte_ptr data_segment = 0;

    /* HACK */ data_segment = target;  /* asm: data_segment = _DS -- the segment of the near buffer; ReMoM's buffer is one whole address */

    /* HACK */ Copy_EMM_To_Far(0, data_segment, 65536, byte_count, _VGAFILEH_seg);  /* asm: Copy_EMM_To_Far(target, data_segment, 65536, byte_count, _VGAFILEH_seg) */
}


// WZD s013p25
SAMB_ptr Map_EMM_Data(void)
{
    TRACE_ENTER();
    if(_EMMDATAH_seg == NULL)
    {
        TRACE_EXIT_NOTE("(NULL early)");
        return NULL;
    }
    Map_EMM_Frame(_EMMDATAH_seg, 0);
    TRACE_EXIT();
    return EMS_PFBA;
}


// WZD s013p26
SAMB_ptr Allocate_First_EMM_Data_Block(uint16_t nparas)
{
    uint16_t nparas_total = (uint16_t)(nparas + 1);
    uint16_t free_paras;
    SAMB_ptr header;
    EMM_Data_Level = 0;
    if(Map_EMM_Data() == NULL) {
        return NULL;
    }
    free_paras = (uint16_t)(4090 - EMM_Data_Level);
    if(free_paras < nparas_total) {
        Allocation_Error(4, (uint16_t)(nparas_total - free_paras));
    }
    header = EMS_PFBA + ((size_t)EMM_Data_Level * SZ_PARAGRAPH_B);
    Far_Poke_Word(header, SAMB_MEMSIG1, _SA_MEMSIG1);
    Far_Poke_Word(header, SAMB_MEMSIG2, _SA_MEMSIG2);
    Far_Poke_Word(header, SAMB_SIZE, (uint16_t)(nparas_total - 1));
    Far_Poke_Word(header, SAMB_USED, 1);
    Far_Poke_Word(header, SAMB_MARK, 1);
    EMM_Data_Level = (int16_t)(EMM_Data_Level + nparas_total + 1);
    return header + SZ_PARAGRAPH_B;
}

// WZD s013p27
SAMB_ptr Allocate_Next_EMM_Data_Block(uint16_t nparas)
{
    uint16_t nparas_total = (uint16_t)(nparas + 1);
    uint16_t free_paras;
    SAMB_ptr header;
    if(Map_EMM_Data() == NULL)
    {
        return NULL;
    }
    Map_EMM_Data();
    free_paras = (uint16_t)(4090 - EMM_Data_Level);
    if(free_paras < nparas_total)
    {
        Allocation_Error(4, (uint16_t)(nparas_total - free_paras));
    }
    header = EMS_PFBA + ((size_t)EMM_Data_Level * SZ_PARAGRAPH_B);
    Far_Poke_Word(header, SAMB_MEMSIG1, _SA_MEMSIG1);
    Far_Poke_Word(header, SAMB_MEMSIG2, _SA_MEMSIG2);
    Far_Poke_Word(header, SAMB_SIZE, (uint16_t)(nparas_total - 1));
    Far_Poke_Word(header, SAMB_USED, 1);
    Far_Poke_Word(header, SAMB_MARK, 1);
    EMM_Data_Level = (int16_t)(EMM_Data_Level + nparas_total + 1);
    return header + SZ_PARAGRAPH_B;
}


// WZD s013p28
/* OGBUG: dead code -- no caller */
void Mark_EMM_Data_Block(void)
{
    EMM_Data_Prev_Level = EMM_Data_Level;
}


// WZD s013p29
/* OGBUG: dead code -- no caller */
void Release_EMM_Data_Block(void)
{
    EMM_Data_Level = EMM_Data_Prev_Level;
}


// WZD s013p30
/*
    loads the whole LBX file file_name into the open EMM handle emm_handle, from its logical page 0
    the size is taken from file_name with its extension replaced by ".LBX", but the file opened is file_name as given; nothing is loaded if that can't be opened
    exits with an error if the file is empty or missing, or is longer than the handle
*/
/* OGBUG: dead code -- no caller */
void Load_LBX_Into_EMM_Handle(char * file_name, SAMB_ptr emm_handle)
{
    char base_file_name[14] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    uint16_t handle_page_count = 0;
    int32_t emm_offset = 0;
    int32_t file_length = 0;
    int16_t logical_page = 0;
    uint16_t read_size = 0;
    SAMB_ptr page_frame = 0;
    uint16_t needed_pages = 0;
    FILE * lbx_fptr = 0;
    int16_t itr = 0;

    stu_strcpy(base_file_name, file_name);

    for(itr = 0; itr < 13; itr++)
    {
        if(base_file_name[itr] == '.') { base_file_name[itr] = '\0'; }
    }

    // stu_strcat(base_file_name, ".LBX");
    /* CLAUDE */ stu_strcat(base_file_name, str_LBX__seg013);

    file_length = LOF(base_file_name);

    if(file_length == 0) { Error_Handler(file_name, le_emm_swap_fail, 0, ST_NULL); }

    needed_pages = (uint16_t)(file_length / SZ_EMM_LOGICAL_PAGE);

    if((file_length % SZ_EMM_LOGICAL_PAGE) != 0) { needed_pages++; }

    /* HACK */ handle_page_count = (uint16_t)Get_EMM_Handle_Blocks(emm_handle);  /* asm: int 67h, AH=4Ch (get handle pages) with DX = emm_handle, handle_page_count = BX */

    // if(needed_pages > handle_page_count) { Exit_With_Message("EMM 2long"); }
    /* CLAUDE */ if(needed_pages > handle_page_count) { Exit_With_Message(str_EMM_2long__seg013); }

    page_frame = Get_EMM_Frame_Seg();

    logical_page = 0;

    if(page_frame != ST_NULL)
    {
        lbx_fptr = lbx_open(file_name);

        if(lbx_fptr != NULL)
        {
            /* OGBUG: dead store -- emm_offset is counted and never read */
            emm_offset = 0;

            read_size = SZ_EMM_LOGICAL_PAGE;

            while(file_length >= SZ_EMM_LOGICAL_PAGE)
            {
                file_length -= SZ_EMM_LOGICAL_PAGE;
                Map_EMM_Frame(emm_handle, logical_page);
                lbx_read_sgmt(page_frame, read_size, lbx_fptr);
                logical_page++;
                emm_offset += SZ_EMM_LOGICAL_PAGE;
            }

            if(file_length > 0)
            {
                read_size = (uint16_t)file_length;
                Map_EMM_Frame(emm_handle, logical_page);
                lbx_read_sgmt(page_frame, read_size, lbx_fptr);
            }

            lbx_close(lbx_fptr);
        }
    }
}


// WZD s013p31
void Set_EMM_Minimum(int amount)
{
    TRACE_ENTER();
    EMM_MinKB = amount;
    TRACE_EXIT();
}


// WZD s013p32
void EMM_Minimum_Message(char *string)
{
    char temp[20];
    stu_itoa(EMM_MinKB, temp, 10);
    stu_strcpy(string, cnst_EMMErr_TooLow1);
    stu_strcat(string, temp);
    stu_strcat(string, cnst_EMMErr_TooLow2);
}

