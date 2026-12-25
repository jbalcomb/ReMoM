/*
    WIZARDS.EXE

DNE
WZD just fread()'s 18 bytes in _main()

MoO2
    Module: FILEDEF
    Module: INITGAME

SEEALSO: MoX-CONFIG_MOM.md
*/

#include "../../ext/stu_compat.h"

#include <stdio.h>

#include "CFG.h"



uint8_t _config_mom[sizeof(struct s_CONFIG_MOM)];

struct s_CONFIG_MOM config_mom;

/* CLAUDE */ char str_CONFIG_MOM__CFG[] = "CONFIG.MOM";
/* CLAUDE */ char str_rb__CFG[] = "rb";
/* CLAUDE */ char str_wb__CFG[] = "wb";



/// @brief 
/// @param  
/**
 * @brief Loads the configuration for MOM (Master Of Magic).
 * 
 * This function reads and initializes the MOM configuration settings
 * from the configuration file or default values.
 * 
 * @return void
 * 
 * @note Ensure that necessary resources are initialized before calling this function.
 */
void Load_CONFIG_MOM(void)
{
    FILE * file_pointer;

    // file_pointer = stu_fopen_ci("CONFIG.MOM", "rb");
    /* CLAUDE */ file_pointer = stu_fopen_ci(str_CONFIG_MOM__CFG, str_rb__CFG);
    
    fread(&config_mom, 18, 1, file_pointer);

    fclose(file_pointer);

}


void Read_CONFIG_MOM(void)
{
    FILE * file_pointer;
    // file_pointer = stu_fopen_ci("CONFIG.MOM", "rb");
    /* CLAUDE */ file_pointer = stu_fopen_ci(str_CONFIG_MOM__CFG, str_rb__CFG);
    fread(&_config_mom, 20, 1, file_pointer);
    fclose(file_pointer);
}


void Write_CONFIG_MOM(void)
{
    FILE * file_pointer;
    // file_pointer = stu_fopen_ci("CONFIG.MOM", "wb");
    /* CLAUDE */ file_pointer = stu_fopen_ci(str_CONFIG_MOM__CFG, str_wb__CFG);
    fwrite(&_config_mom, 20, 1, file_pointer);
    fclose(file_pointer);
}
