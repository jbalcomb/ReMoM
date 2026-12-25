/*
    MAGIC.EXE
        seg011
    WIZARDS.EXE
        seg011

*/
#ifndef GFILE_H
#define GFILE_H

#include <stdio.h>      /* FILE; fclose(), fopen(), fread(), frite(), fseek(); */



#ifdef __cplusplus
extern "C" {
#endif

// WZD s011p01
FILE * fopen_global_file(const char * filename, const char * mode);

// WZD s011p02
void fread_global_file(void * ptr, int size, int nitems, FILE * fhandle);

// WZD s011p03
void fwrite_global_file(void * ptr, int size, int nitems, FILE * fhandle);

// WZD s011p04
void fseek_global_file(FILE * fhandle, int offset, int whence);

// WZD s011p05
void fclose_global_file(FILE * fhandle);


#ifdef __cplusplus
}
#endif

#endif  /* GFILE_H */
