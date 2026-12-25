/*
    MAGIC.EXE
        seg011
    WIZARDS.EXE
        seg011

*/

#include "../../ext/stu_compat.h"

#include "GFILE.h"

#include "MOX_TYPE.h"

#include <stdio.h>      /* FILE; fclose(), fopen(), fread(), frite(), fseek(); */



// WZD dseg:7602                                                 BEGIN:  seg011 - Initialized Data
// WZD dseg:7602 72 00                                           str_r__WZD_seg011 db 'r',0              ; DATA XREF: fopen_global_file+7^o
// WZD dseg:7604 72 62 00                                        str_rb__WZD_seg011 db 'rb',0            ; DATA XREF: fopen_global_file+17^o
// WZD dseg:7607 77 00                                           str_w__WZD_seg011 db 'w',0              ; DATA XREF: fopen_global_file:loc_169D5^o
// WZD dseg:7609 77 62 00                                        str_wb__WZD_seg011 db 'wb',0            ; DATA XREF: fopen_global_file+44^o
// WZD dseg:7609                                                 END:  seg011 - Initialized Data

// WZD dseg:E5E6                                                 BEGIN:  seg011 - Unitialized Data
// WZD dseg:E5E6
int16_t _gf_bsize;
// WZD dseg:E5E8
FILE * _gf_fhandle;
// WZD dseg:E5E8                                                 END:  seg011 - Unitialized Data




/*
    MGC  seg011
    WZD  seg011
*/

/* CLAUDE */  /* not needed so far: nothing rewinds a file */
// TODO  #define GFile_Rewind(_fhandle_)  fseek_global_file(_fhandle_, 0L, SEEK_SET)

// WZD s011p01
FILE * fopen_global_file(const char * filename, const char * mode)
{
    // TODO  if if if if read, write, read & write
    /* CLAUDE */  /* the mode string goes straight to stu_fopen_ci(), so every read / write mode already works */
    _gf_fhandle = stu_fopen_ci(filename, mode);
    return _gf_fhandle;
}

// WZD s011p02
void fread_global_file(void * ptr, int size, int nitems, FILE * fhandle)
{
    _gf_bsize = (size * nitems);
    fread(ptr, _gf_bsize, 1, _gf_fhandle);
}

// WZD s011p03
void fwrite_global_file(void * ptr, int size, int nitems, FILE * fhandle)
{
    _gf_bsize = (size * nitems);
    fwrite(ptr, _gf_bsize, 1, _gf_fhandle);
}

// WZD s011p04
void fseek_global_file(FILE * fhandle, int offset, int whence)
{
    fseek(_gf_fhandle, offset, whence);
}

// WZD s011p05
void fclose_global_file(FILE * fhandle)
{
    fclose(_gf_fhandle);
}

