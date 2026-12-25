


#include "Allocate.h"
#include "EMS/EMS.h"
#include "MOX_BASE.h"
#include "MOX_TYPE.h"
#include "Util.h"



SAMB_ptr io_buffer_seg;
void * io_buffer;
int16_t io_buffer_selector;



/*
    MoO2's I/O buffer, brought over for ReMoO2; MoM v1.31 has no counterpart and nothing calls this yet.
    Its _VGAFILEH_seg store stands in for MoM's Init_EMS() and is to be settled when the MoM v1.31 frozen copy is made.
*/
void Create_IO_Buffer(void)
{

    io_buffer_seg = Allocate_Dos_Space((64 * 1024) / SZ_PARAGRAPH_B);

    // io_buffer = (io_buffer_seg * 16);
    io_buffer = (io_buffer_seg + 16);

    // ¿ DONT ?  io_buffer_selector = io_buffer_seg;

    // Set_Memory_(io_buffer, 8192, 0);
    Set_Memory((int8_t *)io_buffer, (64 * 1024), 0);

    /*
        MoM
            Init_EMS()
                _VGAFILEH_seg = Open_EMM_Handle(5, cnst_EMM_VGAH_Name, 1);
    */

    _VGAFILEH_seg = (byte_ptr)io_buffer;

}
