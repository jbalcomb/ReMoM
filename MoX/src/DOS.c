/*
    MAGIC.EXE
        seg004
    WIZARDS.EXE
        seg004

MoO2  Module: dos
*/
/*
    ¿ ?

    WIZARDS.EXE
        seg003
        seg004

*/

#include "../../ext/stu_compat.h"

#include "../../STU/src/STU_GRAF.h"  /* STU_GRAF_Open_Asset() */
#include "../../STU/src/STU_LOG.h"  /* CALL_TRACE */

#include "Mouse.h"
#include "MOX_BASE.h"
#include "MOX_TYPE.h"
#include "random.h"  /* g_random_call_count */

#include <stdio.h>

#include "DOS.h"

/* CLAUDE */ char str_rb__seg003[] = "rb";






/*
    WIZARDS.EXE  seg003
*/

// WZD dseg:71E6
/* the INT 24h (critical error) vector Drive_Ready() saves */
/* OGBUG: dead store -- Drive_Ready() restores the vector from the code segment, not from here */
uint32_t int24_vector = 0;

/* HACK  stands in for the DOS Disk Transfer Area's file time and date words (DTA + 16h / + 18h), which INT 21h AH=4Eh fills; there is no DTA */
static uint16_t dos_dta_file_time_date[2] = { 0, 0 };


// WZD s003p01
/*
an INT 24h (critical error) handler: AL = 0, "ignore the error"
the OG returns with IRET; Drive_Ready() installs it around its disk call
*/
uint8_t Ignore_Critical_Error(void)
{
    return 0;
}


// WZD s003p02
/*
asks DOS for the free space on drive_num (0 and 3 and up mean A:) with critical errors ignored
returns -1 when DOS reports an invalid drive, else 0
OGBUG: dead code -- no caller
*/
int16_t Drive_Ready(int16_t drive_num)
{
    int16_t dos_result = 0;

    /* HACK */ int24_vector = 0;  /* asm: mov al, 24h / mov ah, 35h / int 21h -- get the INT 24h vector into ES:BX; there are no interrupt vectors */

    /* HACK */  /* asm: mov ax, cs / mov ds, ax / mov dx, offset Ignore_Critical_Error / mov al, 24h / mov ah, 25h / int 21h -- install Ignore_Critical_Error() as the INT 24h handler */

    if(drive_num >= 3)
    {
        drive_num = 1;
    }
    else if(drive_num == 0)
    {
        drive_num = 1;
    }

    /* HACK */ dos_result = 0;  /* asm: mov ah, 36h / int 21h -- get disk free space on drive DL; AX = FFFFh when the drive is invalid; there are no drives to ask */

    /* OGBUG: DS is still the code segment here, so the vector it puts back is two words of code at offset 71E6h, not int24_vector */
    /* HACK */  /* asm: mov dx, [ds:71E6h] / mov ds, [ds:71E8h] / mov al, 24h / mov ah, 25h / int 21h -- restore the INT 24h vector */

    if(dos_result != -1)
    {
        dos_result = 0;
    }

    return dos_result;
}


// WZD s003p03
/*
returns the current drive, 0 = A:
OGBUG: dead code -- no caller
*/
int16_t Current_Drive(void)
{
    int16_t drive = 0;

    /* HACK */ drive = 2;  /* asm: mov ah, 19h / int 21h / xor ah, ah -- get the current drive; there are no drives, C: stands in */

    return drive;
}


// WZD s003p04
/*
deletes the file; returns AL from DOS
OGBUG: dead code -- no caller
*/
int16_t Delete_File(char * file_name)
{
    int16_t dos_result = 0;

    /* HACK */ dos_result = ((remove(file_name) == 0) ? 0 : 2);  /* asm: mov dx, [bp+file_name] / mov ah, 41h / int 21h / xor ah, ah -- delete file; on failure AL = the DOS error code, 2 = file not found stands in */

    return dos_result;
}


// WZD s003p05
/*
Length Of File
MoO2
Module: dos
    function (0 bytes) LOF
    Address: 01:00111610
        Num params: 1
        Return type: signed integer (4 bytes) 
        pointer (4 bytes) 
        Locals:
            pointer (4 bytes) file_name
            unsigned integer (4 bytes) rc
*/
int32_t LOF(char * file_name)
{
    FILE * file_pointer = 0;
    signed int long position = 0;
    uint32_t size = 0;

    TRACE_ENTER();

    Save_Mouse_State();
    /* HACK */ file_pointer = STU_GRAF_Open_Asset(file_name, "rb");  /* DOS looks in the current directory, the game's; ReMoM looks the name up on the data-directory search path, as lbx_open() does; a name that is already a path opens as is */
    if((file_pointer != NULL) && (fseek(file_pointer, 0, SEEK_END) == 0) && ((position = ftell(file_pointer)) != -1L))
    {
        size = (uint32_t)position;
    }
    else
    {
        size = 0;  // AKA ST_FAILURE, not -1 for ST_SUCCESS
    }
    if(file_pointer != NULL) { fclose(file_pointer); }
    Restore_Mouse_State();

    TRACE_EXIT();

    return size;
}


// WZD s003p06
/*
returns the file's DOS time (low word) and date (high word), as find first puts them in the Disk Transfer Area
OGBUG: dead code -- no caller
*/
uint32_t Time_Stamp(char * file_name)
{
    uint16_t * dta_file_time = 0;
    uint16_t file_time = 0;
    uint16_t file_date = 0;

    Save_Mouse_State();

    /* HACK */ dta_file_time = &dos_dta_file_time_date[0];  /* asm: mov ah, 2Fh / int 21h / add bx, 16h -- get the DTA address in ES:BX, + 16h = its file time word */

    /* HACK */  /* asm: mov ah, 4Eh / mov cx, 0 / mov dx, [bp+file_name] / int 21h -- find first matching file, which fills the DTA; there is no DTA, so the time and date stay 0 */

    file_time = dta_file_time[0];

    file_date = dta_file_time[1];

    Restore_Mouse_State();

    return (((uint32_t)file_date << 16) | file_time);
}


// WZD s003p07
/*
selects drive_num (0 = A:), reads back the current drive, then selects the old one again
returns ST_SUCCESS (-1) when drive_num could be selected (the drive exists), else ST_FAILURE (0)
OGBUG: dead code -- no caller
*/
int16_t Drive_Test(int16_t drive_num)
{
    uint8_t old_drive = 0;
    uint8_t current_drive = 0;
    int16_t drive_exists = 0;

    /* HACK */ old_drive = 2;  /* asm: mov ah, 19h / int 21h -- get the current drive; there are no drives, C: stands in */

    /* HACK */  /* asm: mov al, dl / mov ah, 0Eh / int 21h -- select drive drive_num */

    /* HACK */ current_drive = 2;  /* asm: mov ah, 19h / int 21h -- get the current drive; C: is the only drive, so selecting any other leaves it current */

    if(current_drive == (uint8_t)drive_num)
    {
        drive_exists = ST_SUCCESS;
    }
    else
    {
        drive_exists = ST_FAILURE;
    }

    /* HACK */ (void)old_drive;  /* asm: mov ah, 0Eh / int 21h -- select drive old_drive (DL) again */

    return drive_exists;
}


// WZD s003p08
/*
writes "X:\" then the current directory of the current drive into dest; returns AL from DOS
OGBUG: dead code -- no caller
*/
int16_t Current_Dir(char * dest)
{
    int16_t drive = 0;
    int16_t dos_result = 0;

    /* HACK */ drive = 2;  /* asm: mov ah, 19h / int 21h -- get the current drive; there are no drives, C: stands in */

    dest[0] = (char)('A' + drive);

    dest[1] = ':';

    dest[2] = '\\';

    /* HACK */ dest[3] = '\0'; dos_result = 0;  /* asm: mov dx, 0 / mov ah, 47h / int 21h / xor ah, ah -- write the current directory of the current drive at DS:SI; ReMoM has no DOS current directory, the root stands in */

    return dos_result;
}


/*
    WIZARDS.EXE  seg004
*/

// WZD s004p01
/*
    returns ST_SUCCESS(-1), ST_FAILURE(1)
OG-MoM MS-DOS version uses 'Find First' and 'Find Next'
*/
int16_t DIR(char * match_string, char * found_file)
{
    int16_t st_status = 0;
    FILE * file_pointer = 0;

    TRACE_ENTER();
    
    Save_Mouse_State();
    // file_pointer = stu_fopen_ci(match_string, "rb");
    /* CLAUDE */ file_pointer = stu_fopen_ci(match_string, str_rb__seg003);
    if(file_pointer == NULL)
    {
        found_file[0] = '\0';
        st_status = ST_FAILURE;
    }
    else
    {
        fclose(file_pointer);
        while(*match_string) { *(found_file++) = *(match_string++); }
        *found_file = '\0';
        st_status = ST_SUCCESS;
    }
    Restore_Mouse_State();

    TRACE_EXIT();

    return st_status;
}


// WZD s004p02
/*
returns the free space on the default drive in bytes (sectors per cluster * bytes per sector * available clusters), or -1 when DOS reports an invalid drive
OGBUG: dead code -- no caller
*/
int32_t Disk_Free(void)
{
    uint16_t sectors_per_cluster = 0;
    uint16_t available_clusters = 0;
    uint16_t bytes_per_sector = 0;
    int32_t free_bytes = 0;

    /* HACK */ sectors_per_cluster = 65535;  /* asm: mov dx, 0 / mov ah, 36h / int 21h -- get disk free space on the default drive: AX = sectors per cluster (FFFFh = invalid drive), BX = available clusters, CX = bytes per sector; there is no drive to ask, so it reports an invalid drive */

    if(sectors_per_cluster != 65535)
    {
        free_bytes = (int32_t)((uint32_t)(uint16_t)(sectors_per_cluster * bytes_per_sector) * available_clusters);
    }
    else
    {
        free_bytes = -1;
    }

    return free_bytes;
}
