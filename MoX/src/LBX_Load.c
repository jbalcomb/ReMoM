/**
 * @file LBX_Load.c
 * @brief Resource loading from LBX library files (Master of Magic game archives).
 *
 * Handles loading, reloading, and management of entries from LBX (.LBX) archive files.
 * These archives contain game resources such as graphics, data structures, and sound effects.
 * Supports both full entry loading and partial data loading with record offset/count control.
 *
 * **Core Loading Functions:**
 * - Farload() - Load an entire LBX entry into freshly allocated memory
 * - Far_Reload() - Reload an entry into existing memory (first allocation)
 * - Far_Reload_Next() - Reload an entry into existing memory (next allocation)
 *
 * **Data Loading Functions (with record support):**
 * - Farload_Data() - Load specific records from an LBX entry
 * - Far_Reload_Data() - Reload records into existing memory (first allocation)
 * - Far_Reload_Next_Data() - Reload records into existing memory (next allocation)
 * - Farload_Data_Static() - Load records into a pre-allocated static buffer
 *
 * **Core Implementation:**
 * - Farload_Library() - Primary entry loading engine
 * - Farload_Library_Data() - Primary data loading engine with record support
 *
 * **Utilities:**
 * - Strip_File_Extension() - Extract base filename from path
 * - Set_Alternate_Path() - Set alternate directory for LBX files   
 * - Error_Handler() - Handle and report LBX loading errors
 *
 * **Features:**
 * - Persistent file handle caching to avoid redundant file opens
 * - Supports three allocation strategies (single, first, next)
 * - Record-based partial loading for structured data
 * - Comprehensive error reporting with detailed messages
 * - SDL-compatible buffer handling
 *
 * @note Originally from WIZARDS.EXE segment 010 (s10).
 *       Ported from MoO2 farload module with extensions for Master of Magic.
 *
 * @see Allocate.h for memory allocation interfaces
 * @see MOX_TYPE.h for SAMB_ptr and other type definitions
 */

#include "../../STU/src/STU_DBG.h"
#include "../../STU/src/STU_GRAF.h"  /* STU_GRAF_Open_Asset -- data-dir search path */
#include "../../STU/src/STU_LOG.h"
#include "../../STU/src/STU_CLOG.h"  /* CLAUDE */  /* picture catalog -- STU_CLOG_Asset_Loaded() */

#include "../../ext/stu_compat.h"

#include "Allocate.h"
#include "EMS/EMS.h"  /* Farload_EMM_Data_Static() */
#include "EXIT.h"
#include "MOM_DAT.h"
#include "MOX_BASE.h"
#include "MOX_T4.h"  /* lbx_open(), lbx_close(), lbx_seek(), lbx_read_sgmt(), lbx_read_ofst() */  /* CLAUDE */
#include "MOX_TYPE.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "LBX_Load.h"

#include "random.h"  /* g_random_call_count for CALL_TRACE */



// WZD  dseg:E5D0   BEGIN:  seg010 - Unitialized Data
// WZD  dseg:E5D0   int16_t farload_num_entries
// WZD  dseg:E5D2   int16_t farload_extended_flag
// WZD  dseg:E5D4   int16_t farload_lbx_header
// WZD  dseg:E5D6   char    farload_file_name[16]
// WZD  dseg:E5D6   END:  seg010 - Unitialized Data

int16_t lbxload_lbx_header_flag = ST_FALSE;
FILE * lbxload_fptr = NULL;  // MoO2  Module: farload  farload_fptr  ... MoO2 changed to farload_file_flag {F,T}
char lbxload_lbx_file_extension[] = ".LBX";
int16_t lbxload_num_entries;
int16_t farload_extended_flag;
SAMB_ptr lbxload_lbx_header;
char lbxload_file_name[16];  // MoO2  Module: farload  farload_file_name



/* the low-RAM message is the same text as Allocation_Error()'s, a second copy */
// WZD dseg:73CB
char str_LBX_entry_[] = ".LBX [entry ";
// WZD dseg:73D8
char str_rbracket_[] = "] ";
// WZD dseg:73DB
char str__could_not_be_found_[] = " could not be found.";
// WZD dseg:73F0
char str__has_been_corrupted_[] = " has been corrupted.";
// WZD dseg:7405
char str_Insufficient_memory__You_need_at_least___seg010[] = "Insufficient memory. You need at least ";
// WZD dseg:742D
char str_K_free__Try_removing_all_TSRs___seg010[] = "K free. Try removing all TSR's.";
// WZD dseg:744D
char str__was_not_properly_allocated_or_has_been_corrupted_[] = " was not properly allocated or has been corrupted.";
// WZD dseg:7480
char str__failed_to_reload__Allocation_too_small_by_[] = " failed to reload. Allocation too small by ";
// WZD dseg:74AC
char str__pages[] = " pages";
// WZD dseg:74B3
char str__is_not_an_LBX_file[] = " is not an LBX file";
// WZD dseg:74C7
char str__exceeds_number_of_LBX_entries[] = " exceeds number of LBX entries";
// WZD dseg:74E6
char str__has_an_incorrect_record_size[] = " has an incorrect record size";
// WZD dseg:7504
char str__exceeds_number_of_defined_records[] = " exceeds number of defined records";
// WZD dseg:7527
char str__cannot_be_reloaded_into_EMS_wo_being_first_released_[] = " cannot be reloaded into EMS w/o being first released.";
// WZD dseg:755E
char str__EMM_loading_error__Insufficient_EMM_[] = " EMM loading error. Insufficient EMM.";
// WZD dseg:7584
char str__Only_pictures_may_be_loaded_into_reserved_EMM[] = " Only pictures may be loaded into reserved EMM";
// WZD dseg:75B3
char str__Reserved_EMM_[] = " (Reserved EMM) ";
// WZD dseg:75C4
char str__LBX_to[] = " LBX to";
// WZD dseg:75CC
char str__Vga_file_animation_frames_cannot_exceed_65536_bytes[] = " Vga file animation frames cannot exceed 65536 bytes";



// WZD s010p01
SAMB_ptr Farload(char * lbx_name, int16_t entry_num)
{
    return Farload_Library(lbx_name, entry_num, ST_NULL, sa_Single, 0);
}


// WZD s010p02
SAMB_ptr Far_Reload(char * lbx_name, int16_t entry_num, SAMB_ptr SAMB_head)
{
    return Farload_Library(lbx_name, entry_num, SAMB_head, sa_First, 0);
}


// WZD s010p03
SAMB_ptr Far_Reload_Next(char * lbx_name, int16_t entry_num, SAMB_ptr SAMB_head)
{
    return Farload_Library(lbx_name, entry_num, SAMB_head, sa_Next, 0);
}


// WZD s010p04
/**
 * @brief Loads a record range from an LBX entry into newly allocated memory.
 *
 * @details
 * Wrapper around `Farload_Library_Data()` using `sa_Single` allocation.
 * Reads `num_recs` records of size `record_size` beginning at `start_rec`
 * from `entry_num` in the LBX library named by `lbx_name`.
 *
 * @param lbx_name Base LBX file name (with or without extension).
 * @param entry_num Zero-based LBX entry index to load from.
 * @param start_rec Zero-based starting record index within the entry.
 * @param num_recs Number of records to load.
 * @param record_size Expected size of each record, in bytes.
 *
 * @return SAMB_ptr Pointer to the allocated buffer containing loaded data.
 *
 * @note Allocation, range validation, and LBX-format checks are performed by
 *       `Farload_Library_Data()` and its downstream helpers.
 * @warning The loader pipeline normalizes file-name case via
 *          `Strip_File_Extension()`, which mutates the provided `lbx_name` buffer.
 */
SAMB_ptr Farload_Data(char * lbx_name, int16_t entry_num, int16_t start_rec, int16_t num_recs, int16_t record_size)
{
    SAMB_ptr SAMB_data;

    SAMB_data = Farload_Library_Data(lbx_name, entry_num, (SAMB_ptr)ST_NULL, sa_Single, start_rec, num_recs, record_size);

    return SAMB_data;
}


// WZD s010p05
SAMB_ptr Far_Reload_Data(char * lbx_name, int16_t entry_num, SAMB_ptr SAMB_head, int16_t start_rec, int16_t num_recs, int16_t record_size)
{
    SAMB_ptr SAMB_data;
    SAMB_data = Farload_Library_Data(lbx_name, entry_num, SAMB_head, sa_First, start_rec, num_recs, record_size);
    return SAMB_data;
}


// WZD s010p06
SAMB_ptr Far_Reload_Next_Data(char * lbx_name, int16_t entry_num, SAMB_ptr SAMB_head, int16_t start_rec, int16_t num_recs, int16_t record_size)
{
    SAMB_ptr SAMB_data;
    SAMB_data = Farload_Library_Data(lbx_name, entry_num, SAMB_head, sa_Next, start_rec, num_recs, record_size);
    return SAMB_data;
}


// WZD s010p07
/* OGBUG: unused -- Farload() with the entry table after a 512-byte prefix */
SAMB_ptr Farload_Alternate_Header(char * lbx_name, int16_t entry_num)
{
    return Farload_Library(lbx_name, entry_num, ST_NULL, sa_Single, 1);
}


// WZD s010p08
/* OGBUG: unused -- Far_Reload() with the entry table after a 512-byte prefix */
SAMB_ptr Far_Reload_Alternate_Header(char * lbx_name, int16_t entry_num, SAMB_ptr SAMB_head)
{
    return Farload_Library(lbx_name, entry_num, SAMB_head, sa_First, 1);
}


// WZD s010p09
/* OGBUG: unused -- Far_Reload_Next() with the entry table after a 512-byte prefix */
SAMB_ptr Far_Reload_Next_Alternate_Header(char * lbx_name, int16_t entry_num, SAMB_ptr SAMB_head)
{
    return Farload_Library(lbx_name, entry_num, SAMB_head, sa_Next, 1);
}


// WZD s010p10
SAMB_ptr Farload_Library(char * lbx_name, int16_t entry_num, SAMB_ptr SAMB_head, int16_t allocation_type, int16_t format)
{
    SAMB_ptr SAMB_data = 0;
    int16_t header_offset = 0;
    int16_t current_extended_flag = 0;
    uint16_t num_blocks = 0;
    SAMB_ptr rvr_SAMB_data = 0;
    uint16_t read_size = 0;
    int32_t foffset = 0;
    uint32_t entry_start = 0;
    uint32_t entry_end = 0;
    uint32_t entry_length = 0;
    char lbx_file_name[LEN_FILE_NAME] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    char full_file_path[LEN_FILE_PATH] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

    if(entry_num < 0) { Error_Handler(lbx_name, le_not_found, entry_num, ST_NULL); }

    if(lbxload_lbx_header_flag == ST_FALSE)
    {
        lbxload_lbx_header_flag = ST_TRUE;
        lbxload_lbx_header = (SAMB_ptr)Allocate_Space_No_Header(SZ_LBX_HDR_PR);
    }

    Strip_File_Extension(lbx_name);

    if((format == 0) || (farload_format == 2)) { current_extended_flag = ST_FALSE; }
    else { current_extended_flag = ST_TRUE; }

    SAMB_data = Farload_EMM_Library(lbx_name, entry_num, SAMB_head, allocation_type, current_extended_flag);

    if(SAMB_data == ST_NULL)
    {

        /*
            BEGIN: Current vs. Previous
        */
        if(!((NULL != lbxload_fptr) && (stu_stricmp(lbx_name, lbxload_file_name) == 0) && (farload_extended_flag == current_extended_flag)))
        {
            /*
                BEGIN: Current != Previous
            */
            farload_extended_flag = current_extended_flag;
            if(NULL != lbxload_fptr)
            {
                lbx_close(lbxload_fptr);
            }
            stu_strcpy(lbxload_file_name, lbx_name);
            stu_strcpy(lbx_file_name, lbx_name);
            stu_strcat(lbx_file_name, lbxload_lbx_file_extension);
            lbxload_fptr = lbx_open(lbx_file_name);
            if(NULL == lbxload_fptr)
            {
                if(secondary_drive_path[0] == '\0') { Error_Handler(lbx_name, le_not_found, entry_num, ST_NULL); }
                stu_strcpy(full_file_path, secondary_drive_path);
                stu_strcat(full_file_path, lbx_file_name);
                lbxload_fptr = lbx_open(full_file_path);
                if(NULL == lbxload_fptr) { Error_Handler(lbx_name, le_not_found, entry_num, ST_NULL); }
            }
            if(farload_extended_flag != ST_FALSE) { foffset = 512; }
            else { foffset = 0; }
            if(lbx_seek(foffset, lbxload_fptr) == ST_FAILURE) { Error_Handler(lbx_name, le_corrupted, entry_num, ST_NULL); }
            else { lbx_read_sgmt(lbxload_lbx_header, SZ_LBX_HDR_B, lbxload_fptr); }
            if(Far_Peek_Word(lbxload_lbx_header, LBX_HDR_POS_MAGIC_NUMBER) != LBX_MAGSIG) { Error_Handler(lbx_name, le_bad_header, entry_num, ST_NULL); }
            lbxload_num_entries = Far_Peek_Word(lbxload_lbx_header, LBX_HDR_POS_NUM_ENTRIES);
            /*
                END: Current != Previous
            */
        }
        if(entry_num >= lbxload_num_entries) { Error_Handler(lbx_name, le_entries_exceeded, entry_num, ST_NULL); }
        /*
            END: Current vs. Previous
        */

        /*
            BEGIN: Entry - Offset Start, End, Length
        */
        header_offset = (8 + (entry_num * 4));
        entry_start = Far_Peek_Long(lbxload_lbx_header, header_offset);
        entry_end = Far_Peek_Long(lbxload_lbx_header, (header_offset + 4));
        entry_length = entry_end - entry_start;
        if(lbx_seek(entry_start, lbxload_fptr) == ST_FAILURE) { Error_Handler(lbxload_file_name, le_corrupted, entry_num, ST_NULL); }
        /*
            END: Entry - Offset Start, End, Length
        */

        /*
            BEGIN: Allocation Type
        */
        num_blocks = 1 + (entry_length / SZ_PARAGRAPH_B);
        switch(allocation_type)
        {
            case sa_Single:
            {
                Pool_Note_Carve_Label(lbx_name, entry_num);  /* names this arena in static-pool guard reports */
                SAMB_data = Allocate_Space_No_Header2(num_blocks);
                if(SAMB_data == NULL) { Error_Handler(lbx_name, 3, entry_num, ST_NULL); }
            } break;
            case sa_First:
            {
                if(Block_Is_Valid(SAMB_head) == ST_FAILURE) { Error_Handler(lbx_name, 2, entry_num, ST_NULL); };
                if(num_blocks > (Far_Peek_Word(SAMB_head, SAMB_SIZE) - 1)) { Error_Handler(lbx_name, 4, entry_num, (num_blocks - Far_Peek_Word(SAMB_head, SAMB_SIZE) + 1)); }
                SAMB_data = SAMB_head + 16;
                Far_Poke_Word(SAMB_head, SAMB_USED, (num_blocks + 1));
            } break;
            case sa_Next:
            {
                if(Block_Is_Valid(SAMB_head) == ST_FAILURE) { Error_Handler(lbx_name, 2, entry_num, ST_NULL); };
                if(num_blocks > Get_Remaining_Block_Space(SAMB_head)) { Error_Handler(lbx_name, 5, entry_num, (num_blocks - Get_Remaining_Block_Space(SAMB_head))); }
                SAMB_data = SAMB_head + (Far_Peek_Word(SAMB_head, SAMB_USED) * SZ_PARAGRAPH_B);
                Far_Poke_Word(SAMB_head, SAMB_USED, (num_blocks + Far_Peek_Word(SAMB_head, SAMB_USED)));
            } break;
        }
        /*
            END: Allocation Type
        */

        /*
            BEGIN: Read Data
        */
#pragma warning(suppress : 4703)
        rvr_SAMB_data = SAMB_data;
        read_size = SZ_32K_B;
        while(entry_length >= SZ_32K_B)
        {
            entry_length -= SZ_32K_B;
            if(lbx_read_sgmt(rvr_SAMB_data, read_size, lbxload_fptr) == ST_FAILURE) { Error_Handler(lbx_name, le_corrupted, entry_num, ST_NULL); }
            rvr_SAMB_data += (2048 * SZ_PARAGRAPH_B);
        }
        if(entry_length > 0)
        {
            read_size = entry_length;
#pragma warning(suppress : 28183 6387)
            if(lbx_read_sgmt(rvr_SAMB_data, read_size, lbxload_fptr) == ST_FAILURE) { Error_Handler(lbx_name, le_corrupted, entry_num, ST_NULL); }
        }
        /*
            END: Read Data
        */

    }

#if defined(__DOS16__)
Done:
#endif
    Update_Worst_Free();

#if STU_CLOG
    STU_CLOG_Asset_Loaded(SAMB_data, lbx_name, entry_num);  /* CLAUDE */  /* picture catalog -- which LBX entry this buffer now holds */
#endif
    return SAMB_data;
}




// WZD s010p11
SAMB_ptr Farload_Library_Data(char * lbx_name, int16_t entry_num, SAMB_ptr SAMB_head, int16_t allocation_type, uint16_t start_rec, uint16_t num_recs, uint16_t record_size)
{
    char full_file_path[80] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    char lbx_file_name[LEN_FILE_NAME] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    uint32_t entry_length = 0;
    uint32_t entry_end = 0;
    uint32_t entry_start = 0;
    uint16_t rec_size = 0;
    uint16_t read_size = 0;
    SAMB_ptr rvr_SAMB_data = 0;
    uint16_t num_blocks = 0;
    uint16_t max_records = 0;
    int16_t current_extended_flag = 0;
    int16_t header_offset = 0;
    SAMB_ptr SAMB_data = 0;

    if(entry_num < 0) { Error_Handler(lbx_name, le_not_found, entry_num, ST_NULL); }

    if(lbxload_lbx_header_flag == ST_FALSE)
    {
        lbxload_lbx_header_flag = ST_TRUE;
        lbxload_lbx_header = (SAMB_ptr)Allocate_Space_No_Header(SZ_LBX_HDR_PR);
    }

    Strip_File_Extension(lbx_name);

    SAMB_data = Farload_EMM_Library_Data(lbx_name, entry_num, SAMB_head, allocation_type, start_rec, num_recs, record_size);

    current_extended_flag = ST_FALSE;

    if(SAMB_data == ST_NULL)
    {
        if(!((lbxload_fptr != NULL) && (stu_stricmp(lbx_name, lbxload_file_name) == 0) && (farload_extended_flag == current_extended_flag)))
        {
            farload_extended_flag = current_extended_flag;
            if(lbxload_fptr != NULL) { lbx_close(lbxload_fptr); }
            stu_strcpy(lbxload_file_name, lbx_name);
            stu_strcpy(lbx_file_name, lbx_name);
            stu_strcat(lbx_file_name, lbxload_lbx_file_extension);
            lbxload_fptr = lbx_open(lbx_file_name);
            if(lbxload_fptr == NULL)
            {
                if(secondary_drive_path[0] == '\0') { Error_Handler(lbx_name, le_not_found, entry_num, ST_NULL); }
                stu_strcpy(full_file_path, secondary_drive_path);
                stu_strcat(full_file_path, lbx_file_name);
                lbxload_fptr = lbx_open(full_file_path);
                if(lbxload_fptr == NULL) { Error_Handler(lbx_name, le_not_found, entry_num, ST_NULL); }
            }
            /* OGBUG: redundant -- both opens above already report a file that cannot be opened */
            if(lbxload_fptr == NULL) { Error_Handler(lbx_name, le_not_found, entry_num, ST_NULL); }
            /* the header is always read from the start of the file: unlike Farload_Library(), this one has no extended-header offset */
            if(lbx_seek(0, lbxload_fptr) == ST_FAILURE) { Error_Handler(lbx_name, le_corrupted, entry_num, ST_NULL); }
            else { lbx_read_sgmt(lbxload_lbx_header, SZ_LBX_HDR_B, lbxload_fptr); }
            if(Far_Peek_Word(lbxload_lbx_header, LBX_HDR_POS_MAGIC_NUMBER) != LBX_MAGSIG) { Error_Handler(lbx_name, le_bad_header, entry_num, ST_NULL); }
            lbxload_num_entries = Far_Peek_Word(lbxload_lbx_header, LBX_HDR_POS_NUM_ENTRIES);
        }

        if(entry_num >= lbxload_num_entries) { Error_Handler(lbx_name, le_entries_exceeded, entry_num, ST_NULL); }

        header_offset = (8 + (entry_num * 4));
        entry_start = Far_Peek_Long(lbxload_lbx_header, header_offset);
        entry_end = Far_Peek_Long(lbxload_lbx_header, (header_offset + 4));
        /* OGBUG: dead store -- entry_length is set again from num_recs * rec_size before it is read */
        entry_length = (entry_end - entry_start);
        if(lbx_seek(entry_start, lbxload_fptr) == ST_FAILURE) { Error_Handler(lbxload_file_name, le_corrupted, entry_num, ST_NULL); }

        lbx_read_ofst((byte_ptr)&max_records, 2, lbxload_fptr);
        lbx_read_ofst((byte_ptr)&rec_size, 2, lbxload_fptr);

        if((rec_size == 0) || (record_size != rec_size)) { Error_Handler(lbxload_file_name, le_recsize_mismatch, entry_num, ST_NULL); }

        if((uint16_t)(start_rec + num_recs) > max_records) { Error_Handler(lbxload_file_name, le_records_exceeded, entry_num, ST_NULL); }

        entry_start += (((uint32_t)start_rec * rec_size) + 4);
        if(lbx_seek(entry_start, lbxload_fptr) == ST_FAILURE) { Error_Handler(lbxload_file_name, le_corrupted, entry_num, ST_NULL); }

        entry_length = ((uint32_t)num_recs * rec_size);
        num_blocks = (uint16_t)(1 + ((int32_t)entry_length / SZ_PARAGRAPH_B));

        switch(allocation_type)
        {
            case sa_Single:
            {
                Pool_Note_Carve_Label(lbx_name, entry_num);  /* names this arena in static-pool guard reports */
                SAMB_data = Allocate_Space_No_Header2(num_blocks);
                if(SAMB_data == 0) { Error_Handler(lbx_name, 3, entry_num, ST_NULL); }
            } break;
            case sa_First:
            {
                if(Block_Is_Valid(SAMB_head) == ST_FAILURE) { Error_Handler(lbx_name, 2, entry_num, ST_NULL); }
                if(num_blocks > (Far_Peek_Word(SAMB_head, SAMB_SIZE) - 1)) { Error_Handler(lbx_name, 4, entry_num, (num_blocks - Far_Peek_Word(SAMB_head, SAMB_SIZE) + 1)); }
                SAMB_data = SAMB_head + 16;  /* asm: inc ax -- the paragraph after the header */
                Far_Poke_Word(SAMB_head, SAMB_USED, (num_blocks + 1));
            } break;
            case sa_Next:
            {
                if(Block_Is_Valid(SAMB_head) == ST_FAILURE) { Error_Handler(lbx_name, 2, entry_num, ST_NULL); }
                if(num_blocks > Get_Remaining_Block_Space(SAMB_head)) { Error_Handler(lbx_name, 5, entry_num, (num_blocks - Get_Remaining_Block_Space(SAMB_head))); }
                SAMB_data = SAMB_head + (SZ_PARAGRAPH_B * Far_Peek_Word(SAMB_head, SAMB_USED));
                Far_Poke_Word(SAMB_head, SAMB_USED, (num_blocks + Far_Peek_Word(SAMB_head, SAMB_USED)));
            } break;
        }

        rvr_SAMB_data = SAMB_data;
        read_size = SZ_32K_B;
        while(entry_length >= SZ_32K_B)
        {
            entry_length -= SZ_32K_B;
            if(lbx_read_sgmt(rvr_SAMB_data, read_size, lbxload_fptr) == ST_FAILURE) { Error_Handler(lbx_name, le_corrupted, entry_num, ST_NULL); }
            rvr_SAMB_data += (2048 * SZ_PARAGRAPH_B);
        }
        if(entry_length > 0)
        {
            read_size = (uint16_t)entry_length;
            if(lbx_read_sgmt(rvr_SAMB_data, read_size, lbxload_fptr) == ST_FAILURE) { Error_Handler(lbx_name, le_corrupted, entry_num, ST_NULL); }
        }
    }

    Update_Worst_Free();

    return SAMB_data;

}


// WZD s010p12
void Farload_Data_Static(char * lbx_name, int16_t entry_num, void * buffer, int16_t start_rec, int16_t num_recs, uint16_t record_size)  /* asm: cwd on start_rec and num_recs */
{
    int16_t emm_loaded = 0;
    int16_t header_offset = 0;
    int16_t current_extended_flag = 0;
    uint16_t max_records = 0;
    uint16_t read_size = 0;
    uint16_t rec_size = 0;
    int32_t foffset = 0;
    uint32_t entry_start = 0;
    uint32_t entry_end = 0;
    uint32_t entry_length = 0;
    char lbx_file_name[LEN_FILE_NAME] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    char full_file_path[80] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

    if(entry_num < 0) { Error_Handler(lbx_name, le_not_found, entry_num, ST_NULL); }

    if(lbxload_lbx_header_flag == ST_FALSE)
    {
        lbxload_lbx_header_flag = ST_TRUE;
        lbxload_lbx_header = (SAMB_ptr)Allocate_Space_No_Header(SZ_LBX_HDR_PR);
    }

    Strip_File_Extension(lbx_name);

    emm_loaded = Farload_EMM_Data_Static(lbx_name, entry_num, buffer, start_rec, num_recs, record_size);

    current_extended_flag = ST_FALSE;

    if(emm_loaded == ST_FAILURE)
    {

        /*
            BEGIN: Current vs. Previous
        */

        if(!((NULL != lbxload_fptr) && (stu_stricmp(lbx_name, lbxload_file_name) == 0) && (farload_extended_flag == current_extended_flag)))
        {
            /*
                BEGIN: Current != Previous
            */

            farload_extended_flag = current_extended_flag;

            if(NULL != lbxload_fptr)
            {
                lbx_close(lbxload_fptr);
            }

            stu_strcpy(lbxload_file_name, lbx_name);
            stu_strcpy(lbx_file_name, lbx_name);
            stu_strcat(lbx_file_name, lbxload_lbx_file_extension);

            lbxload_fptr = lbx_open(lbx_file_name);

            if(NULL == lbxload_fptr)
            {
                if(secondary_drive_path[0] == '\0') { Error_Handler(lbx_name, le_not_found, entry_num, ST_NULL); }
                stu_strcpy(full_file_path, secondary_drive_path);
                stu_strcat(full_file_path, lbx_file_name);
                lbxload_fptr = lbx_open(full_file_path);
                if(NULL == lbxload_fptr) { Error_Handler(lbx_name, le_not_found, entry_num, ST_NULL); }
            }

            /* the header is always read from the start of the file: unlike Farload_Library(), this one has no extended-header offset */
            foffset = 0;

            if(lbx_seek(foffset, lbxload_fptr) == ST_FAILURE) { Error_Handler(lbx_name, le_corrupted, entry_num, ST_NULL); }
            else { lbx_read_sgmt(lbxload_lbx_header, SZ_LBX_HDR_B, lbxload_fptr); }

            if(Far_Peek_Word(lbxload_lbx_header, LBX_HDR_POS_MAGIC_NUMBER) != LBX_MAGSIG) { Error_Handler(lbx_name, le_bad_header, entry_num, ST_NULL); }

            lbxload_num_entries = Far_Peek_Word(lbxload_lbx_header, LBX_HDR_POS_NUM_ENTRIES);

            /*
                END: Current != Previous
            */
        }
        if(entry_num >= lbxload_num_entries) { Error_Handler(lbx_name, le_entries_exceeded, entry_num, ST_NULL); }
        /*
            END: Current vs. Previous
        */

        /*
            BEGIN: Entry - Offset Start, End, Length
        */
        header_offset = (8 + (entry_num * 4));
        entry_start = Far_Peek_Long(lbxload_lbx_header, (header_offset + 0));
        entry_end = Far_Peek_Long(lbxload_lbx_header, (header_offset + 4));
        /* OGBUG: dead store -- entry_length is set again from num_recs * rec_size before it is read */
        entry_length = (entry_end - entry_start);
        if(lbx_seek(entry_start, lbxload_fptr) == ST_FAILURE) { Error_Handler(lbxload_file_name, le_corrupted, entry_num, ST_NULL); }
        lbx_read_ofst((byte_ptr)&max_records, 2, lbxload_fptr);
        lbx_read_ofst((byte_ptr)&rec_size, 2, lbxload_fptr);
        if((rec_size == 0) || (record_size != rec_size)) { Error_Handler(lbxload_file_name, le_recsize_mismatch, entry_num, ST_NULL); }
        if((uint16_t)(start_rec + num_recs) > max_records) { Error_Handler(lbxload_file_name, le_records_exceeded, entry_num, ST_NULL); }
        entry_start += ((start_rec * (int32_t)rec_size) + 4);
        if(lbx_seek(entry_start, lbxload_fptr) == ST_FAILURE) { Error_Handler(lbxload_file_name, le_corrupted, entry_num, ST_NULL); }
        entry_length = (num_recs * rec_size);
        /*
            END: Entry - Offset Start, End, Length
        */

        /*
            BEGIN: Read Data
        */
        /* a read of 60000 bytes or more wraps to its remainder */
        read_size = entry_length % 60000;
        if(lbx_read_ofst((byte_ptr)buffer, read_size, lbxload_fptr) == ST_FAILURE) { Error_Handler(lbx_name, le_corrupted, entry_num, ST_NULL); }
        /*
            END: Read Data
        */

    }

    Update_Worst_Free();

}


// WZD s010p13
FILE * Open_Farload_Entry(char * lbx_name, int16_t entry_num, int32_t * entry_start, int32_t * entry_length, int16_t format)
{
    char full_file_path[80] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    char lbx_file_name[LEN_FILE_NAME] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int32_t foffset = 0;
    int32_t entry_end = 0;
    int16_t header_offset = 0;
    int16_t current_extended_flag = 0;

    if(entry_num < 0) { Error_Handler(lbx_name, le_not_found, entry_num, ST_NULL); }

    if(lbxload_lbx_header_flag == ST_FALSE)
    {
        lbxload_lbx_header_flag = ST_TRUE;
        lbxload_lbx_header = (SAMB_ptr)Allocate_Space_No_Header(SZ_LBX_HDR_PR);
    }

    Strip_File_Extension(lbx_name);

    if((format == 0) || (farload_format == 2)) { current_extended_flag = ST_FALSE; }
    else { current_extended_flag = ST_TRUE; }

    if(!((lbxload_fptr != NULL) && (stu_stricmp(lbx_name, lbxload_file_name) == 0) && (farload_extended_flag == current_extended_flag)))
    {
        farload_extended_flag = current_extended_flag;
        if(lbxload_fptr != NULL) { lbx_close(lbxload_fptr); }
        stu_strcpy(lbxload_file_name, lbx_name);
        stu_strcpy(lbx_file_name, lbx_name);
        stu_strcat(lbx_file_name, lbxload_lbx_file_extension);
        lbxload_fptr = lbx_open(lbx_file_name);
        if(lbxload_fptr == NULL)
        {
            if(secondary_drive_path[0] == '\0') { Error_Handler(lbx_name, le_not_found, entry_num, ST_NULL); }
            stu_strcpy(full_file_path, secondary_drive_path);
            stu_strcat(full_file_path, lbx_file_name);
            lbxload_fptr = lbx_open(full_file_path);
            if(lbxload_fptr == NULL) { Error_Handler(lbx_name, le_not_found, entry_num, ST_NULL); }
        }
        if(farload_extended_flag != ST_FALSE) { foffset = 512; }
        else { foffset = 0; }
        if(lbx_seek(foffset, lbxload_fptr) == ST_FAILURE) { Error_Handler(lbx_name, le_corrupted, entry_num, ST_NULL); }
        else { lbx_read_sgmt(lbxload_lbx_header, SZ_LBX_HDR_B, lbxload_fptr); }
        if(Far_Peek_Word(lbxload_lbx_header, LBX_HDR_POS_MAGIC_NUMBER) != LBX_MAGSIG) { Error_Handler(lbx_name, le_bad_header, entry_num, ST_NULL); }
        lbxload_num_entries = Far_Peek_Word(lbxload_lbx_header, LBX_HDR_POS_NUM_ENTRIES);
    }

    if(entry_num >= lbxload_num_entries) { Error_Handler(lbx_name, le_entries_exceeded, entry_num, ST_NULL); }

    header_offset = (8 + (entry_num * 4));
    *entry_start = Far_Peek_Long(lbxload_lbx_header, header_offset);
    entry_end = Far_Peek_Long(lbxload_lbx_header, (header_offset + 4));
    *entry_length = (entry_end - *entry_start);

    return lbxload_fptr;

}


// WZD s010p14
static void Set_Alternate_Path(char * alternate)
{
    stu_strcpy(secondary_drive_path, alternate);
}


// WZD s010p15
void Error_Handler(char * file_name, int16_t error_num, int16_t entry_num, int16_t pages)
{
    char buffer[120];
    char buffer2[20];

    stu_strcpy(buffer, file_name);
#pragma warning(suppress : 4996)
    stu_itoa(entry_num, buffer2, 10);
    stu_strcat(buffer, str_LBX_entry_);
    stu_strcat(buffer, buffer2);
    stu_strcat(buffer, str_rbracket_);

    switch(error_num)
    {
        case le_not_found:
            stu_strcat(buffer, str__could_not_be_found_);
            break;
        case le_corrupted:
            stu_strcat(buffer, str__has_been_corrupted_);
            break;
        case le_low_RAM:
            stu_strcpy(buffer, str_Insufficient_memory__You_need_at_least___seg010);
#pragma warning(suppress : 4996)
            stu_itoa(RAM_MinKbytes, buffer2, 10);
            stu_strcat(buffer, buffer2);
            stu_strcat(buffer, str_K_free__Try_removing_all_TSRs___seg010);
            break;
        case le_alloc_fail:
            stu_strcat(buffer, str__was_not_properly_allocated_or_has_been_corrupted_);
            break;
        case le_reload_fail:
            stu_strcat(buffer, str__failed_to_reload__Allocation_too_small_by_);
#pragma warning(suppress : 4996)
            stu_itoa(pages, buffer2, 10);
            stu_strcat(buffer, buffer2);
            stu_strcat(buffer, str__pages);
            break;
        case 6:
            /* OGBUG  code 6 has no message: the jump table sends it straight to Exit_With_Message with only "<file>.LBX [entry N] " */
            break;
        case 7:
            stu_strcat(buffer, str__is_not_an_LBX_file);
            break;
        case 8:
            stu_strcat(buffer, str__exceeds_number_of_LBX_entries);
            break;
        case 9:
            stu_strcat(buffer, str__has_an_incorrect_record_size);
            break;
        case 10:
            // stu_strcat(buffer, str_error_handler[13]);
            stu_strcat(buffer, str__exceeds_number_of_defined_records);
            break;
        case 11:
            stu_strcpy(buffer, file_name);
            stu_strcat(buffer, lbxload_lbx_file_extension);
            stu_strcat(buffer, str__cannot_be_reloaded_into_EMS_wo_being_first_released_);
            break;
        case 12:
            stu_strcat(buffer, str__EMM_loading_error__Insufficient_EMM_);
            break;
        case 13:
            stu_strcat(buffer, str__Only_pictures_may_be_loaded_into_reserved_EMM);
            break;
        case 14:
            stu_strcat(buffer, str__EMM_loading_error__Insufficient_EMM_);
            stu_strcat(buffer, str__Reserved_EMM_);
            /* OGBUG  no break: code 14's " EMM loading error. Insufficient EMM. (Reserved EMM) " runs on into code 15's " LBX to EMM loading error. Insufficient EMM. (Reserved EMM) " */
        case 15:
            stu_strcat(buffer, str__LBX_to);
            stu_strcat(buffer, str__EMM_loading_error__Insufficient_EMM_);
            stu_strcat(buffer, str__Reserved_EMM_);
            break;
        case 16:
            stu_strcat(buffer, str__Vga_file_animation_frames_cannot_exceed_65536_bytes);
            break;
    }

    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d] Exit_With_Message(buffer): %s", __FILE__, __LINE__, buffer);

    Exit_With_Message(buffer);

}

// WZD s010p16
void Strip_File_Extension(char * file_name)
{
    int16_t itr;
    itr = 0;
    while(file_name[itr] != '\0')
    {
        if(file_name[itr] >= 'a') { file_name[itr] = (file_name[itr] - 32); }
        if(file_name[itr] == '.') { file_name[itr] = '\0'; }
        itr++;
    }
}

// WZD s010p17
void Set_RAM_Minimum(int16_t amount)
{
    TRACE_ENTER();
    RAM_MinKbytes = amount;
    TRACE_EXIT();
}
