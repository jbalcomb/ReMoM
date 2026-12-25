/*
    WIZARDS.EXE
        seg008
*/

/*
    "SPACE ALLOC" - STARLORD.EXE
*/


#include "Allocate.h"
/* Allocate.h wraps these two in call-site-tagging macros for the static pool's guard mode; the definitions below need the bare names. */
#undef Allocate_Space
#undef Allocate_Space_No_Header

#include "Allocate_Pool.h"  /* Pool_Carve() - static-pool backing for Allocate_Space (PLAN-Static-Pool-Allocator Phase 2b) */
#include "capture.h"  /* Check_Release_Version() */
#include "EXIT.h"
#include "MOM_DAT.h"  /* RAM_MinKbytes */
#include "MOX_BASE.h"
#include "MOX_TYPE.h"
#include "capture.h"

#include <stdlib.h>
#include <string.h>     /* memset(), stu_strcat(), stu_strcpy(); */

#include "../../ext/stu_compat.h"

// #include "../MOM.h"

uint16_t _SA_MEMSIG1 = 0x12FA;
uint16_t _SA_MEMSIG2 = 0x4ECF;

uint16_t _AAAA = 0xAAAA;  // 43690
uint16_t _BBBB = 0xBBBB;  // 48059
uint16_t _CCCC = 0xCCCC;  // 52428





// WZD dseg:727C                                                     BEGIN:  seg008 - Initialized Data

// WZD dseg:727C
int16_t near_buffer_used = 256;

// WZD dseg:727E 4E 65 61 72 20 41 6C 6C 6F 63 61 74 69 6F 6E 20+    msg_near_allocation_error_1of2 db 'Near Allocation too large by ',0
// WZD dseg:729C 20 62 79 74 65 73 00                                msg_near_allocation_error_2of2 db ' bytes',0
// WZD dseg:72A3 49 6E 73 75 66 66 69 63 69 65 6E 74 20 6D 65 6D+    cnst_Alloc_Error51 db 'Insufficient memory. You need at least ',0
// WZD dseg:72CB 4B 20 66 72 65 65 2E 20 54 72 79 20 72 65 6D 6F+    cnst_Alloc_Error52 db 'K free. Try removing all TSR',27h,'s.',0
// WZD dseg:72EB 44 79 6E 61 6D 69 63 20 61 6C 6C 6F 63 61 74 69+    cnst_Alloc_Error11 db 'Dynamic allocation too small for Allocate_Space()',0
// WZD dseg:731D 20 6F 66 20 00                                      cnst_Alloc_Error12 db ' of ',0
// WZD dseg:7322 20 62 6C 6F 63 6B 73 00                             cnst_Alloc_Error13 db ' blocks',0
// WZD dseg:732A 46 61 69 6C 65 64 20 74 6F 20 72 65 6C 6F 61 64+    cnst_Alloc_Error21 db 'Failed to reload',0
// WZD dseg:733B 20 41 6C 6C 6F 63 61 74 65 5F 4E 65 78 74 5F 42+    cnst_Alloc_Error22 db ' Allocate_Next_Block()',0
// WZD dseg:7352 3A 20 53 68 6F 72 74 20 62 79 20 00                 cnst_Alloc_Error23 db ': Short by ',0
// WZD dseg:735E 41 6C 6C 6F 63 61 74 69 6F 6E 20 73 70 61 63 65+    cnst_Alloc_Error3 db 'Allocation space has been corrupted for',0
// WZD dseg:7386 20 28 45 4D 4D 29 20 00                             cnst_Alloc_Error4 db ' (EMM) ',0

// WZD dseg:727E
char msg_near_allocation_error_1of2[] = "Near Allocation too large by ";
// WZD dseg:729C
char msg_near_allocation_error_2of2[] = " bytes";
// WZD dseg:72A3
char str_Insufficient_memory__You_need_at_least___seg008[] = "Insufficient memory. You need at least ";
// WZD dseg:72CB
char str_K_free__Try_removing_all_TSRs___seg008[] = "K free. Try removing all TSR's.";
// WZD dseg:72EB
char str_Dynamic_allocation_too_small_for_Allocate_Space[] = "Dynamic allocation too small for Allocate_Space()";
// WZD dseg:731D
char str__of___seg008[] = " of ";
// WZD dseg:7322
char str__blocks__seg008[] = " blocks";
// WZD dseg:732A
char str_Failed_to_reload[] = "Failed to reload";
// WZD dseg:733B
char str__Allocate_Next_Block[] = " Allocate_Next_Block()";
// WZD dseg:7352
char str__Short_by_[] = ": Short by ";
// WZD dseg:735E
char str_Allocation_space_has_been_corrupted_for[] = "Allocation space has been corrupted for";
// WZD dseg:7386
char str__EMM_[] = " (EMM) ";

// WZD dseg:7386                                                     END:  seg008 - Initialized Data



// WZD dseg:738E                                                     BEGIN:  seg010 - Initialized Data

// WZD dseg:738E 00 00                                           farload_lbx_header_flag dw 0            ; DATA XREF: Farload_Library:loc_15981^r ...
// WZD dseg:7390 FF FF                                           farload_fptr dw 0FFFFh                  ; DATA XREF: Farload_Library:loc_159DA^r ...
// WZD dseg:7392
/* OGBUG: never set -- always 0, so the == 2 override in Farload_Library() and Open_Farload_Entry() never applies */
int16_t farload_format = 0;

// WZD dseg:7394
char secondary_drive_path[] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };



// WZD dseg:D494                                                 ovr159
// WZD dseg:D494
struct s_HELP_DATA * help_data_near_buffer;

// WZD dseg:D496                                                 ; unsigned int save_active
// WZD dseg:D496 00 00                                           save_active dw 0                        ; DATA XREF: Load_Screen+D1vw ...

//                                          ¿ BEGIN: Allocate.C - Uninitialized Data ?

// WZD dseg:D498
int16_t near_buffer_mark;

// WZD dseg:D49A
char near_buffer[4400];
// #define NEAR_BUFFER_SIZE 4400
/* NEAR_BUFFER_SIZE moved to Allocate.h, with NEAR_BUFFER_DSEG_OFFSET */
#define NEAR_BUFFER_RESERVED 256
#define NEAR_BUFFER_UNRESERVED 4144

// WZD dseg:E5CA 00 00 00 00                                     fp_tmpSAMB dd 0                         ; DATA XREF: Allocate_Space+28^w ...
// WZD dseg:E5CE 00 00                                           RAM_MinKbytes dw 0                      ; DATA XREF: Allocation_Error+2C^r ...
//                                          ¿ END: Allocate.C - Uninitialized Data ? ; set to 583 in _main
// WZD dseg:E5D0 00 00                                           LBX_LastLoadECount dw 0                 ; DATA XREF: Farload_Library+1C6^w ...

/*
Notes from MGC Dasm

// MGC dseg:948A
    GUI_Help_NearAlloc dw 0

// MGC dseg:948C
    _credits_pict_seg dw 0
        ; MGC_DEF.H C35h LBX_Alloc_First paragraphs in the sandbox, now formatted for a 280x122 image

// MGC dseg:948E
    g_NearHeap_Mark dw 0

// MGC dseg:9490
    g_Temp_String db 100 dup(  0)
        ; 100 bytes ~= char TempString[100]

// MGC dseg:94F4
    Tmp_Conv_Str_1 db 20 dup(0)
        ; 20 bytes ~= char Tmp_Conv_Str_1[20]

// MGC dseg:9508
    Tmp_Conv_Str_2 db 30 dup(0)
        ; 30 bytes ~= char Tmp_Conv_Str_2[30]

// MGC dseg:9526
    Tmp_Conv_Str_3 db 106 dup(0)
        ; 106 bytes ~= char Tmp_Conv_Str_3[106]
        ; ...maybe sizeof/max set at compile-time?
        ; ...Nein! 2021118
        ; 256 - (100 + 20 + 30)
        ; probably not actually (specifically) 106
        ; just left-over or some unseeable other

// MGC dseg:9590
    SA_NearHeap_Buffer db 4144 dup(0)
        ; 4144 B (?4K + 48B?) (4.046875 KB)
        ;
        ; elsewhere/later...
        ; there is a check for 4400 (256 + 4144)
        ; and a read of 4000
        ;
*/


SAMB_ptr tmp_SAMB_head;  // rename - ?pTmpSAMB?, g_header, tmp_header_ptr, _header_ptr, ?!?



/*
    MAGIC.EXE   seg007
    WIZARDS.EXE seg007
*/

// WZD s007p01
/*
asks DOS for size + 1 paragraphs and writes an allocation header at the start of the block: MemSig1, MemSig2, size + 1, used = 1
returns the block, or 0 when DOS has no block that large
the header words are at offsets 0, 2, 4, 6, not where Allocate_Space() puts them (SAMB_MEMSIG1 = 4), so Block_Is_Valid() would reject the block
OGBUG: dead code -- no caller
*/
SAMB_ptr Allocate_Dos_Block(uint16_t size)
{
    SAMB_ptr block = 0;
    /* HACK */ block = (SAMB_ptr)malloc(((size_t)size + 1) * 16);  /* asm: mov bx, [bp+size] / inc bx / mov ah, 48h / int 21h -- allocate BX paragraphs of DOS memory; CF set and no block when there is not enough */
    if(block == NULL)
    {
        return 0;
    }
    SET_2B_OFS(block, 0, _SA_MEMSIG1);
    SET_2B_OFS(block, 2, _SA_MEMSIG2);
    SET_2B_OFS(block, 4, (size + 1));
    SET_2B_OFS(block, 6, 1);
    return block;
}


// WZD s007p02
/*
asks DOS for size paragraphs; returns the block, or 0 when DOS has no block that large
OGBUG: dead code -- no caller
*/
SAMB_ptr Allocate_Dos_Block_No_Header(uint16_t size)
{
    SAMB_ptr block = 0;
    /* HACK */ block = (SAMB_ptr)malloc((size_t)size * 16);  /* asm: mov bx, [bp+size] / mov ah, 48h / int 21h -- allocate BX paragraphs of DOS memory; CF set and no block when there is not enough */
    if(block == NULL)
    {
        return 0;
    }
    return block;
}


// WZD s007p03
/*
clears the first word of the block's memory control block (the paragraph before it), then asks DOS to release memory
OGBUG: dead code -- no caller
OGBUG: hands DOS the memory control block's segment (sgmt - 1) instead of the block's, and has just zeroed that control block's type byte
*/
void Release_Dos_Block(SAMB_ptr sgmt)
{
    /* HACK */  /* asm: mov bx, [bp+sgmt] / dec bx / mov es, bx / mov bx, 0 / mov [word ptr es:bx], 0 -- clear the first word of the memory control block; ReMoM's blocks have none */
    /* HACK */ free(sgmt);  /* asm: mov ah, 49h / int 21h -- release the DOS memory block at ES */
}


// WZD s007p04
int16_t Block_Is_Valid(SAMB_ptr SAMB_head)
{
    int16_t is_valid;
    if(SA_GET_MEMSIG1(SAMB_head) != _SA_MEMSIG1 || SA_GET_MEMSIG2(SAMB_head) != _SA_MEMSIG2) { is_valid = ST_FAILURE; }
    else { is_valid = ST_SUCCESS; }
    return is_valid;
}


/*
    s007p05 - s007p10: byte, word and dword access to far memory by segment and offset; hand-written assembly in the OG.
    DOMSDOS  the asm takes a segment; ReMoM passes a pointer to the start of the block.
*/

// WZD s007p05
uint16_t Far_Peek_Byte(SAMB_ptr segment, uint16_t offset)
{
    return (uint16_t)GET_1B_OFS(segment, offset);
}

// WZD s007p06
uint16_t Far_Peek_Word(SAMB_ptr segment, uint16_t offset)
{
    return (uint16_t)GET_2B_OFS(segment, offset);
}

// WZD s007p07
int32_t Far_Peek_Long(SAMB_ptr segment, uint16_t offset)
{
    return (int32_t)GET_4B_OFS(segment, offset);
}

// WZD s007p08
void Far_Poke_Byte(SAMB_ptr segment, uint16_t offset, int16_t value)
{
    SET_1B_OFS(segment, offset, value);
}

// WZD s007p09
void Far_Poke_Word(SAMB_ptr segment, uint16_t offset, uint16_t value)
{
    SET_2B_OFS(segment, offset, value);
}

// WZD s007p10
/* OGBUG: dead code -- no caller; stores the two words of a far pointer (offset, then segment) */
void Far_Poke_Long(SAMB_ptr segment, uint16_t offset, uint16_t low_word, uint16_t high_word)
{
    SET_2B_OFS(segment, offset, low_word);
    SET_2B_OFS(segment, (offset + 2), high_word);
}


/*
    MAGIC.EXE   seg008
    WIZARDS.EXE seg008
*/

// WZD s008p01
void Mark_Block_Near(void)
{
    near_buffer_mark = near_buffer_used;
}

// WZD s008p02
void Release_Block_Near(void)
{
    near_buffer_used = near_buffer_mark;
}

// WZD s008p03
void Reset_Block_Near(void)
{
    near_buffer_used = NEAR_BUFFER_RESERVED;
    near_buffer_mark = NEAR_BUFFER_RESERVED;
}

// WZD s008p04
byte_ptr Allocate_First_Block_Near(int16_t size)
{
    if(size > NEAR_BUFFER_UNRESERVED) /* ¿ 4400 - 256 ? */
    {
        Allocation_Error_Near(size - NEAR_BUFFER_SIZE + NEAR_BUFFER_RESERVED);
    }
    near_buffer_used = size + NEAR_BUFFER_RESERVED;
    near_buffer_mark = size + NEAR_BUFFER_RESERVED;
    return (byte_ptr)&near_buffer[NEAR_BUFFER_RESERVED];
}

// WZD s008p05
byte_ptr Allocate_Next_Block_Near(int16_t size)
{
    int16_t tmp_near_buffer_used = 0;
    if((NEAR_BUFFER_SIZE - near_buffer_used) < size) { Allocation_Error_Near(size - NEAR_BUFFER_SIZE + near_buffer_used); }
    tmp_near_buffer_used = near_buffer_used;
    near_buffer_used += size;
    return (byte_ptr)&near_buffer[tmp_near_buffer_used];
}

// WZD s008p06
void Allocation_Error_Near(int16_t size)
{
    stu_strcpy(near_buffer, msg_near_allocation_error_1of2);
    stu_itoa(size, &near_buffer[100], 10);
    stu_strcat(near_buffer, &near_buffer[100]);
    // stu_strcat(near_buffer, msg_near_allocation_error_2of2);
    /* OGBUG  calls strcat with ONE argument (asm seg008 Allocation_Error_Near: `push offset msg_near_allocation_error_2of2; call strcat; pop cx`): the literal " bytes" is the destination and
       the word above it on the stack (the saved BP) is the source, so stack bytes are appended to the literal in DGROUP and the message never gets " bytes" */
    /* HACK  ReMoM skips that write into the string literal; near_buffer is left without " bytes", as in the OG */
    Exit_With_Message((char *)&near_buffer[0]);
}


/*
    Poison mode only (see Allocate_Pool.h): fill a new header with fill_word before its fields are written, so the header words nothing writes read as a
    pattern that says which allocator made the header (0xAAAA Allocate_Space(), 0xBBBB Allocate_First_Block(), 0xCCCC Allocate_Next_Block()). The original
    has no fill, so with poison mode off this does nothing and those words keep what the pool holds there, 0, as OG's do.
*/
static void Poison_SAMB_Header(SAMB_ptr header, uint16_t fill_word)
{
    if(Pool_Poison_Enabled() == 0) { return; }
    SET_2B_OFS(header,  0, fill_word);
    SET_2B_OFS(header,  2, fill_word);
    SET_2B_OFS(header,  4, fill_word);
    SET_2B_OFS(header,  6, fill_word);
    SET_2B_OFS(header,  8, fill_word);
    SET_2B_OFS(header, 10, fill_word);
    SET_2B_OFS(header, 12, fill_word);
    SET_2B_OFS(header, 14, fill_word);
}

// WZD s008p07
/* TODO  make Allocate_Space() return a void pointer */
/* CLAUDE */  /* the TODO line: an open platform task */
/* CLAUDE */  /* never-written memory looks the same in Release and Debug: 0, or POOL_SENTINEL_BYTE in both with poison mode on (Allocate_Pool.h) */
SAMB_ptr Allocate_Space(uint16_t size)
{
    int32_t lsize;
    SAMB_ptr SAMB_head;
    lsize = (size + 1) * 16;
    tmp_SAMB_head = (SAMB_ptr) Pool_Carve(lsize);  /* pool-backed (Phase 2b); Pool_Carve is fatal-on-exhaustion, so the NULL guard below is now defensive/unreachable */
    if(tmp_SAMB_head == NULL) { Allocation_Error(1, size); return NULL; }
    SAMB_head = tmp_SAMB_head;
    Poison_SAMB_Header(SAMB_head, _AAAA);  /* poison mode only (Allocate_Pool.h) */
    Far_Poke_Word(SAMB_head, SAMB_MEMSIG1, _SA_MEMSIG1);
    Far_Poke_Word(SAMB_head, SAMB_MEMSIG2, _SA_MEMSIG2);
    Far_Poke_Word(SAMB_head, SAMB_SIZE, size);
    Far_Poke_Word(SAMB_head, SAMB_USED, 1);
    Update_Worst_Free();
    return SAMB_head;
}

// WZD s008p08
SAMB_ptr Allocate_Space_No_Header(uint16_t size)
{
    int32_t lsize;
    SAMB_ptr SAMB_data;
    lsize = (size + 1) * 16;
    tmp_SAMB_head = (SAMB_ptr) Pool_Carve(lsize);  /* pool-backed (Phase 2b); Pool_Carve is fatal-on-exhaustion, so the NULL guard below is now defensive/unreachable */
    if(tmp_SAMB_head == NULL) { return 0; }
    SAMB_data = tmp_SAMB_head + 12;  // 16-byte paragraph - 4-byte malloc header
    Update_Worst_Free();
    return SAMB_data;
}


// WZD s008p09
/*
the same code as Allocate_Space_No_Header(); the LBX loaders call this copy where they allocate by entry size
returns the allocation, past its first paragraph, or 0 when there is no memory
*/
SAMB_ptr Allocate_Space_No_Header2(uint16_t size)
{
    SAMB_ptr data_start = 0;
    /* HACK */ tmp_SAMB_head = (SAMB_ptr)Pool_Carve((((uint32_t)size << 4) + 16));  /* asm: call _farmalloc -- the static pool stands in, as in Allocate_Space_No_Header() */
    if(tmp_SAMB_head == NULL)
    {
        return 0;
    }
    /* HACK */ data_start = (tmp_SAMB_head + 12);  /* asm: segment + 1 -- the next paragraph; farmalloc returns segment:0004, so 12 bytes on, as in Allocate_Space_No_Header() */
    Update_Worst_Free();
    return data_start;
}


// WZD s008p10
void Mark_Block(SAMB_ptr block)
{
    int16_t used;
    used = Far_Peek_Word(block, SAMB_USED);
    Far_Poke_Word(block, SAMB_MARK, used);
}


// WZD s008p11
void Release_Block(SAMB_ptr block)
{
    int16_t mark;
    mark = Far_Peek_Word(block, SAMB_MARK);
    Far_Poke_Word(block, SAMB_USED, mark);
}


// WZD s008p12
/*

pass in a pointer to the 'memory block' and the requested sub-allocation size
set the 'used' for the 'block' to the requested size, +1 for the sub-allocation header
sets the pointer to the 'header' to be the paragraph after the block
returns a pointer to the paragraph after the 'header'

¿ ~ block, header, data ?
*/
SAMB_ptr Allocate_First_Block(SAMB_ptr SAMB_head, uint16_t size)
{
    SAMB_ptr sub_SAMB_head;
    SAMB_ptr sub_SAMB_data;
    uint16_t block_size;
    block_size = Far_Peek_Word(SAMB_head, SAMB_SIZE);
    if(Block_Is_Valid(SAMB_head) == ST_FAILURE) { Allocation_Error(3, size+1); }
    if(block_size < (size + 1)) { Allocation_Error(2, ((size + 1) - block_size)); }
    // block header + sub block header + sub block size
    Far_Poke_Word(SAMB_head, SAMB_USED, 1+(1+size));
    sub_SAMB_head = SAMB_head + 16;  // ~== &SAMB_head[16]
    Poison_SAMB_Header(sub_SAMB_head, _BBBB);  /* poison mode only (Allocate_Pool.h) */
    Far_Poke_Word(sub_SAMB_head, SAMB_MEMSIG1, _SA_MEMSIG1);
    Far_Poke_Word(sub_SAMB_head, SAMB_MEMSIG2, _SA_MEMSIG2);
    Far_Poke_Word(sub_SAMB_head, SAMB_SIZE, size);
    Far_Poke_Word(sub_SAMB_head, SAMB_USED, 1);
    Far_Poke_Word(sub_SAMB_head, SAMB_MARK, 1);
    sub_SAMB_data = sub_SAMB_head + SZ_PARAGRAPH_B;  // ~== &sub_SAMB_head[16]
    return sub_SAMB_data;
}

// WZD s008p13
void Reset_First_Block(SAMB_ptr block)
{
    SAMB_ptr header;
    uint16_t size;
    header = block + SZ_PARAGRAPH_B;  /* OGBUG: dead store -- header is never read */
    size = Far_Peek_Word(block, SAMB_SIZE);  /* OGBUG: dead store -- size is never read */
    Far_Poke_Word(block, SAMB_USED, 1);
}

// WZD s008p14
SAMB_ptr Allocate_Next_Block(SAMB_ptr SAMB_head, uint16_t size)
{
    uint16_t lsize = 0;
    SAMB_ptr sub_SAMB_head = 0;
    SAMB_ptr sub_SAMB_data = 0;
    uint16_t old_used = 0;
    uint16_t new_used = 0;
    lsize = (size + 1);
    if(Block_Is_Valid(SAMB_head) == ST_FAILURE) { Allocation_Error(0x03, lsize); }
    if(Get_Remaining_Block_Space(SAMB_head) < lsize) { Allocation_Error(0x02, (lsize - Get_Remaining_Block_Space(SAMB_head))); }
    old_used = Far_Peek_Word(SAMB_head, SAMB_USED);
    new_used = (Far_Peek_Word(SAMB_head, SAMB_USED) + lsize);
    Far_Poke_Word(SAMB_head, SAMB_USED, new_used);
    sub_SAMB_head = SAMB_head + (old_used * SZ_PARAGRAPH_B);
    Poison_SAMB_Header(sub_SAMB_head, _CCCC);  /* poison mode only (Allocate_Pool.h) */
    Far_Poke_Word(sub_SAMB_head, SAMB_MEMSIG1, _SA_MEMSIG1);
    Far_Poke_Word(sub_SAMB_head, SAMB_MEMSIG2, _SA_MEMSIG2);
    Far_Poke_Word(sub_SAMB_head, SAMB_SIZE, (lsize - 1));
    Far_Poke_Word(sub_SAMB_head, SAMB_USED, 1);
    sub_SAMB_data = sub_SAMB_head + 16;  // ~== &sub_SAMB_head[16]
    return sub_SAMB_data;
}


// WZD s008p15
uint16_t Get_Remaining_Block_Space(SAMB_ptr SAMB_head)
{
    return Far_Peek_Word(SAMB_head, SAMB_SIZE) - Far_Peek_Word(SAMB_head, SAMB_USED);
}

// WZD s008p16
/*
returns the far pointer segment:0000
ReMoM's segments are already pointers, so the pointer is returned as it is
*/
SAMB_ptr Segment_To_Far_Pointer(SAMB_ptr sgmt)
{
    SAMB_ptr far_pointer = 0;
    /* HACK */ far_pointer = sgmt;  /* asm: fp_sgmt = sgmt, fp_ofst = 0 */
    return far_pointer;
}


// WZD s008p17
/*
returns (high_word << 16) + low_word
OGBUG: dead code -- no caller
*/
uint32_t Make_Far_Pointer(uint16_t high_word, uint16_t low_word)
{
    uint16_t low_16_bits = 0;
    uint16_t high_16_bits = 0;
    uint32_t result_32 = 0;
    high_16_bits = high_word;
    low_16_bits = low_word;
    result_32 = (((uint32_t)high_16_bits << 16) + low_16_bits);
    return result_32;
}


// WZD s008p18
/*
frees an allocation from Allocate_Space_No_Header(): segment - 1, offset 4, is the pointer farmalloc returned
OGBUG: dead code -- no caller
*/
void Release_Space(SAMB_ptr block)
{
    /* HACK */ tmp_SAMB_head = (block - 12);  /* asm: fp_tmpSAMB = (block - 1):0004 -- 12 bytes back, as Allocate_Space_No_Header() put it */
    /* HACK */  /* asm: call _farfree -- the static pool has no per-block free, so the space stays carved */
}


// WZD s008p19
void Allocation_Error(uint16_t error_num, uint16_t blocks)
{
    char buffer[120] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    char buffer2[20] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    if(Check_Release_Version() == ST_TRUE)
    {
        stu_strcpy(buffer, str_Insufficient_memory__You_need_at_least___seg008);
        stu_itoa(RAM_MinKbytes, buffer2, 10);
        stu_strcat(buffer, buffer2);
        stu_strcat(buffer, str_K_free__Try_removing_all_TSRs___seg008);
        Exit_With_Message(buffer);
    }
    switch(error_num)
    {
        case 1:
            stu_strcpy(buffer, str_Dynamic_allocation_too_small_for_Allocate_Space);
            stu_itoa(blocks, buffer2, 10);
            stu_strcat(buffer, str__of___seg008);
            stu_strcat(buffer, buffer2);
            stu_strcat(buffer, str__blocks__seg008);
            break;
        case 2:
            stu_strcpy(buffer, str_Failed_to_reload);
            stu_strcat(buffer, str__Allocate_Next_Block);
            stu_strcat(buffer, str__Short_by_);
            stu_itoa(blocks, buffer2, 10);
            stu_strcat(buffer, buffer2);
            stu_strcat(buffer, str__blocks__seg008);
            break;
        case 3:
            stu_strcpy(buffer, str_Allocation_space_has_been_corrupted_for);
            stu_itoa(blocks, buffer2, 10);
            stu_strcat(buffer, str__Allocate_Next_Block);
            stu_strcat(buffer, str__of___seg008);
            stu_strcat(buffer, buffer2);
            stu_strcat(buffer, str__blocks__seg008);
            break;
        case 4:
            stu_strcpy(buffer, str_Failed_to_reload);
            stu_strcat(buffer, str__EMM_);
            stu_strcat(buffer, str__Allocate_Next_Block);
            stu_strcat(buffer, str__Short_by_);
            stu_itoa(blocks, buffer2, 10);
            stu_strcat(buffer, buffer2);
            stu_strcat(buffer, str__blocks__seg008);
            break;
    }
    Exit_With_Message(buffer);
}




/*
    size, in paragraphs
*/
SAMB_ptr Allocate_Dos_Space(int32_t size)
{
    void * pointer;
    SAMB_ptr header;
    int32_t lsize;
    SAMB_ptr SAMB_head;

    lsize = size;

    if((lsize & 0x3) != 0)
    {
        lsize = (lsize >> 2);
        lsize = (lsize << 2);
        lsize = (lsize + 4);
    }

    pointer = Allocate_Dos_Data_Space((lsize + 12));

    /* CLAUDE 2026-06-24: NULL check now actually bails.  Previously the body
       was empty (just a commented-out Allocation_Error) and control fell
       through to write SAMB header bytes at offset 12 from NULL.  Mirrors
       Allocate_Space's pattern at line 488.  GCC -Wstringop-overflow caught
       the fall-through correctly. */
    if(pointer == ST_NULL) { Allocation_Error(1, size); return NULL; }

    header = (SAMB_ptr)pointer;

    // header[0] = 0;  // s_SAMB.used
    // header[4] = size;  // s_SAMB.size
    // header[8] = 0;  // s_SAMB.field_8

    SAMB_head = (header + 12);

    // SA_SET_MEMSIG1(SAMB_head);  // DNE in MoO2 Dasm
    // SA_SET_MEMSIG2(SAMB_head);  // DNE in MoO2 Dasm
    _SA_SET_MEMSIG1(SAMB_head);  // DNE in MoO2 Dasm
    _SA_SET_MEMSIG2(SAMB_head);  // DNE in MoO2 Dasm
    SA_SET_SIZE(SAMB_head, size);
    SA_SET_USED(SAMB_head, 1);  // MoO2 Dasm shows 0
    // ¿ DONT ?  SA_SET_MARK(SAMB_head, 1);  // MoO2 Dasm shows 0

    return SAMB_head;
}

SAMB_ptr Allocate_Dos_Data_Space(int32_t size)
{
    int32_t var_48 = 0;
    int32_t var_44 = 0;
    int32_t var_2C = 0;
    int32_t var_14 = 0;
    void * name = 0;
    SAMB_ptr return_value = 0;

    // 16-byte aligned
    if((size & 0xF) != 0) { size = ((size / 16) + 1); }
    else { size = (size / 16); }

    if(size > 65535)
    {
        /*
            https://open-watcom.github.io/open-watcom-v2-wikidocs/cpguide.html
            DOS/4GW provides a DPMI interface through interrupt 0x31.
            int386x( DPMI_INT, &regs, &regs, &sregs );
            union REGS regs;
            struct SREGS sregs;
            regs.x.eax = 0x00000500;
            memset( &sregs, 0, sizeof(sregs) );
            sregs.es = FP_SEG( &MemInfo );
            regs.x.edi = FP_OFF( &MemInfo );

            https://open-watcom.github.io/open-watcom-v2-wikidocs/cpguide.html#DOSD4GW__Interrupt_31H_DPMI_Functions
            DOS/4GW:  DOS Memory Management Services
            Function 0100H
            This function allocates memory from the DOS free memory pool.  This function returns both the real-mode segment and one or more descriptors that can be used by protected-mode applications.  Pass the following information:
            BX = the number of paragraphs (16-byte blocks) requested

            https://github.com/videogamepreservation/descent2/blob/master/SOURCE/BIOS/DPMI.C

        */
        // var_48 = 0x0100;
        // var_44 = size;
        // int386_(0x31, &var_48, &var_2C);
        // if(var_14 == 0)
        // {
        //     var_08__name = (var_2C * 16);
        // }
        // else
        // {
        //     var_08__name = 0;
        // }
        // return_value = var_08__name;
        name = malloc(size);
    }
    else
    {
        return_value = NULL;
    }

    return return_value;

}
