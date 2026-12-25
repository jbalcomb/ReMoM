/**
 * PFL_EMS.c — the LIM EMS manager: WIZARDS.EXE seg012, the routines that call int 67h (and int 21h, to find the EMM device driver).
 *
 * There is no EMM driver to call, so the expanded memory is emulated: an EMM handle is the address of a calloc'd buffer of its pages,
 * and a handle number is its place in the handle table, plus 1 (LIM handle 0 is the operating system's).
 * The page frame is a fixed 64 KB block, as in DOS: EMS_PFBA never moves. Mapping a logical page into one of its four 16 KB physical pages
 * writes back the page that was there (EMS memory is read-write) and copies the new one in; mapping the page that is already there does nothing.
 * Shared by every backend. The game's EMS code that is plain C, starting with Init_EMS(), is in MoX/src/EMS/EMS.c.
 */

#include "../include/Platform.h"
#include "../../STU/src/STU_DEF.h"  /* ST_SUCCESS */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>  /* calloc(), free() */
#include <string.h>  /* memcpy(), memset(), strncpy() */



#define EMS_EMU_MAX_HANDLES     128
#define EMS_EMU_TOTAL_PAGES     2048  /* 32 MB */
#define EMS_EMU_PAGE_SIZE       16384  /* bytes in a logical page */



// WZD dseg:760C                                                 BEGIN:  seg012 - Initialized Data

/* contains the segment address of the EMS page frame */
// WZD dseg:760C
static uint8_t g_ems_page_frame[(4 * EMS_EMU_PAGE_SIZE)];
uint8_t * EMS_PFBA = g_ems_page_frame;

// WZD dseg:760E 45 4D 4D 58 58 58 58 30 00                      EMM_DevName db 'EMMXXXX0',0

//  ; (sizeof=0x4, standard type)
struct s_EMM_L2P_MAP_RECORD
{
    /* 0x00 */ uint16_t Logical_Page;
    /* 0x02 */ uint16_t Physical_Page;
    /* 0x04 */
};

// WZD dseg:7617
struct s_EMM_L2P_MAP_RECORD EMM_Log2Phys_Map[4] =
{
               { 0, 0 },
               { 0, 1 },
               { 0, 2 },
               { 0, 3 }
};

// WZD dseg:763D                                                 END:  seg012 - Initialized Data



typedef struct s_EMS_HOST_HANDLE
{
    int in_use;
    uint8_t * base;
    int16_t pages;
    char name[9];
} s_EMS_HOST_HANDLE;

static s_EMS_HOST_HANDLE g_ems_handles[EMS_EMU_MAX_HANDLES];

/* what each physical page of the page frame holds: the handle's buffer (NULL: nothing) and the logical page */
static uint8_t * g_physical_page_handle[4];
static uint16_t g_physical_page_logical[4];


static s_EMS_HOST_HANDLE * EMS_FindHandle(uint8_t * base)
{
    int idx;

    if(base == NULL) { return NULL; }

    for(idx = 0; idx < EMS_EMU_MAX_HANDLES; ++idx)
    {
        if(g_ems_handles[idx].in_use && g_ems_handles[idx].base == base) { return &g_ems_handles[idx]; }
    }

    return NULL;
}


static uint8_t * EMS_AllocHandle(int16_t pages, const char * name)
{
    int idx;
    size_t alloc_size;
    uint8_t * base;

    if(pages <= 0) { return NULL; }

    alloc_size = (size_t)pages * EMS_EMU_PAGE_SIZE;
    base = (uint8_t *)calloc(1u, alloc_size);
    if(base == NULL) { return NULL; }

    for(idx = 0; idx < EMS_EMU_MAX_HANDLES; ++idx)
    {
        if(!g_ems_handles[idx].in_use)
        {
            g_ems_handles[idx].in_use = 1;
            g_ems_handles[idx].base = base;
            g_ems_handles[idx].pages = pages;
            g_ems_handles[idx].name[0] = '\0';
            if(name != NULL)
            {
                strncpy(g_ems_handles[idx].name, name, 8);
                g_ems_handles[idx].name[8] = '\0';
            }
            return base;
        }
    }

    free(base);
    return NULL;
}


static void EMS_FreeHandle(uint8_t * base)
{
    s_EMS_HOST_HANDLE * handle = EMS_FindHandle(base);
    if(handle == NULL) { return; }
    if(handle->base != NULL) { free(handle->base); }
    memset(handle, 0, sizeof(*handle));
}


/* writes every mapped physical page back to its handle: a page mapped in two physical pages, or mapped and also about to be copied in, must not be copied stale */
static void EMS_Write_Back_Physical_Pages(void)
{
    s_EMS_HOST_HANDLE * handle = NULL;
    int16_t physical_page;
    for(physical_page = 0; physical_page < 4; physical_page++)
    {
        handle = EMS_FindHandle(g_physical_page_handle[physical_page]);
        if(handle != NULL) { memcpy((handle->base + ((size_t)g_physical_page_logical[physical_page] * EMS_EMU_PAGE_SIZE)), (g_ems_page_frame + ((size_t)physical_page * EMS_EMU_PAGE_SIZE)), EMS_EMU_PAGE_SIZE); }
    }
}


/* maps the four logical pages from first_logical_page of the handle emm_handle into physical pages 0 to 3, as int 67h 4400h-4403h or 5000h do; mapping what
   is already mapped does nothing; a logical page past the handle's end leaves its physical page unmapped (LIM reports an error and maps nothing) */
static void EMS_Map_Four_Physical_Pages(uint8_t * emm_handle, uint16_t first_logical_page)
{
    s_EMS_HOST_HANDLE * handle = EMS_FindHandle(emm_handle);
    uint16_t logical_page = 0;
    int16_t physical_page = 0;
    int16_t changed = 0;
    for(physical_page = 0; physical_page < 4; physical_page++)
    {
        if((g_physical_page_handle[physical_page] != emm_handle) || (g_physical_page_logical[physical_page] != (uint16_t)(first_logical_page + physical_page))) { changed = 1; }
    }
    if(changed == 0) { return; }
    EMS_Write_Back_Physical_Pages();
    for(physical_page = 0; physical_page < 4; physical_page++)
    {
        logical_page = (uint16_t)(first_logical_page + physical_page);

        if((g_physical_page_handle[physical_page] == emm_handle) && (g_physical_page_logical[physical_page] == logical_page)) { continue; }

        g_physical_page_handle[physical_page] = NULL;
        g_physical_page_logical[physical_page] = 0;

        if((handle == NULL) || (logical_page >= (uint16_t)handle->pages)) { continue; }

        memcpy((g_ems_page_frame + ((size_t)physical_page * EMS_EMU_PAGE_SIZE)), (handle->base + ((size_t)logical_page * EMS_EMU_PAGE_SIZE)), EMS_EMU_PAGE_SIZE);
        g_physical_page_handle[physical_page] = emm_handle;
        g_physical_page_logical[physical_page] = logical_page;
    }
}


uint8_t * Platform_EMM_Handle_Address(int16_t handle_number)
{
    if((handle_number < 1) || (handle_number > EMS_EMU_MAX_HANDLES)) { return NULL; }
    if(!g_ems_handles[(handle_number - 1)].in_use) { return NULL; }
    return g_ems_handles[(handle_number - 1)].base;
}


int16_t Platform_EMM_Handle_Number(uint8_t * emm_handle)
{
    s_EMS_HOST_HANDLE * handle = EMS_FindHandle(emm_handle);
    if(handle == NULL) { return 0; }
    return (int16_t)((handle - &g_ems_handles[0]) + 1);
}



/*
    WIZARDS.EXE seg012
*/


// WZD s012p01
int16_t Test_For_EMM(void)
{
    return ST_SUCCESS;
}


// WZD s012p02
/* counts handle 0, the operating system's, as LIM function 4Bh does */
int16_t Get_Open_EMM_Handle_Count(void)
{
    int idx;
    int count = 1;
    for(idx = 0; idx < EMS_EMU_MAX_HANDLES; ++idx)
    {
        if(g_ems_handles[idx].in_use) { ++count; }
    }
    return (int16_t)count;
}


// WZD s012p03
int16_t Get_Remaining_EMM_Blocks(void)
{
    int idx;
    int32_t used = 0;

    for(idx = 0; idx < EMS_EMU_MAX_HANDLES; ++idx)
    {
        if(g_ems_handles[idx].in_use) { used += g_ems_handles[idx].pages; }
    }

    if(used >= EMS_EMU_TOTAL_PAGES) { return 0; }

    return (int16_t)(EMS_EMU_TOTAL_PAGES - used);
}


// WZD s012p04
int16_t Get_EMM_Handle_Blocks(uint8_t * emm_handle)
{
    s_EMS_HOST_HANDLE * handle = EMS_FindHandle(emm_handle);

    if(handle == NULL) { return 0; }

    return handle->pages;
}


// WZD s012p05
uint8_t * Allocate_EMM_Space(int16_t pages, const char * name)
{
    return EMS_AllocHandle(pages, name);
}


// WZD s012p06
/* copies the name of handle number handle_number into dest, 8 characters and a terminator; returns -1, or 0 if there is no such handle */
int16_t Get_EMM_Handle_Name(char * dest, int16_t handle_number)
{
    if((handle_number < 1) || (handle_number > EMS_EMU_MAX_HANDLES)) { return 0; }
    if(!g_ems_handles[(handle_number - 1)].in_use) { return 0; }

    strncpy(dest, g_ems_handles[(handle_number - 1)].name, 8);
    dest[8] = '\0';
    return -1;  /* asm: mov ax, 0FFFFh */
}


// WZD s012p07
void Release_EMM_Handle(uint8_t * handle)
{
    // DOMSDOS  mov ah, 45h / mov dx, [handle] / int 67h  -- EMS: release the handle's pages; the host frees its buffer
    if(handle != NULL)
    {
        int16_t physical_page;
        for(physical_page = 0; physical_page < 4; physical_page++)
        {
            if(g_physical_page_handle[physical_page] == handle) { g_physical_page_handle[physical_page] = NULL; g_physical_page_logical[physical_page] = 0; }
        }
        EMS_FreeHandle(handle);
    }
}


// WZD s012p08
/* maps the four logical pages from emm_data_offset's into the page frame (int 67h 4400h-4403h), then copies byte_count bytes from there to target_seg:target_offset;
   the pages stay mapped */
void Copy_EMM_To_Far(uint16_t target_offset, uint8_t * target_seg, uint32_t emm_data_offset, uint16_t byte_count, uint8_t * emm_handle)
{
    if(target_seg == NULL) { return; }  /* asm: a target segment of 0 means DS */

    EMS_Map_Four_Physical_Pages(emm_handle, (uint16_t)(emm_data_offset / EMS_EMU_PAGE_SIZE));

    memcpy((target_seg + target_offset), (EMS_PFBA + (emm_data_offset % EMS_EMU_PAGE_SIZE)), byte_count);
}


// WZD s012p09
/* maps the four logical pages from emm_data_offset's into the page frame (int 67h 4400h-4403h), then copies byte_count bytes there from target_seg:target_offset;
   the pages stay mapped */
void Copy_Far_To_EMM(uint16_t target_offset, uint8_t * target_seg, uint32_t emm_data_offset, uint16_t byte_count, uint8_t * emm_handle)
{
    if(target_seg == NULL) { return; }  /* asm: a target segment of 0 means DS */

    EMS_Map_Four_Physical_Pages(emm_handle, (uint16_t)(emm_data_offset / EMS_EMU_PAGE_SIZE));

    memcpy((EMS_PFBA + (emm_data_offset % EMS_EMU_PAGE_SIZE)), (target_seg + target_offset), byte_count);
}


// WZD s012p10
uint8_t * Get_EMM_Frame_Seg(void)
{
    return EMS_PFBA;
}


// WZD s012p11
void Map_EMM_Frame(uint8_t * emm_handle, uint16_t emm_first)
{
    EMS_Map_Four_Physical_Pages(emm_handle, emm_first);
    EMM_Log2Phys_Map[0].Logical_Page = emm_first;
    EMM_Log2Phys_Map[0].Physical_Page = 0;
    EMM_Log2Phys_Map[1].Logical_Page = emm_first + 1;
    EMM_Log2Phys_Map[1].Physical_Page = 1;
    EMM_Log2Phys_Map[2].Logical_Page = emm_first + 2;
    EMM_Log2Phys_Map[2].Physical_Page = 2;
    EMM_Log2Phys_Map[3].Logical_Page = emm_first + 3;
    EMM_Log2Phys_Map[3].Physical_Page = 3;
}


// WZD s012p12
void Fast_Map_EMM_Frame(int16_t emm_first, uint8_t * emm_handle)
{
/*
16A9:0299 8B 5E 06                                            mov bx, [bp+emm_first]
16A9:029C 8B 56 08                                            mov dx, [bp+emm_handle]
16A9:029F B8 AA 36                                            mov ax, seg dseg
16A9:02A2 8E D8                                               mov ds, ax
16A9:02A4 89 1E 17 76                                         mov [ems_mapping_array.logical_page], bx
16A9:02A8 43                                                  inc bx
16A9:02A9 89 1E 1B 76                                         mov [ems_mapping_array.logical_page+4], bx
16A9:02AD 43                                                  inc bx
16A9:02AE 89 1E 1F 76                                         mov [ems_mapping_array.logical_page+8], bx
16A9:02B2 43                                                  inc bx
16A9:02B3 89 1E 23 76                                         mov [ems_mapping_array.logical_page+0Ch], bx
16A9:02B7 43                                                  inc bx                              ; ¿ trailing increment in a for-loop ?
16A9:02B8 B9 04 00                                            mov cx, 4                           ; number of entries in array
16A9:02BB BE 17 76                                            mov si, offset ems_mapping_array
16A9:02BE B8 00 50                                            mov ax, 5000h
16A9:02C1 CD 67                                               int 67h                             ;  - LIM EMS 4.0 - MAP/UNMAP MULTIPLE HANDLE PAGES
16A9:02C1                                                                                         ; AL = 00h / 01h, DX = handle, CX = number of entries in array
16A9:02C1                                                                                         ; DS:SI -> mapping array
16A9:02C1                                                                                         ; Return: AH = status
*/
    Map_EMM_Frame(emm_handle, (uint16_t)emm_first);
}
