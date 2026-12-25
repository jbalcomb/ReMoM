    /*
    WIZARDS.EXE
        ovr104


HELP.LBX
HLPENTRY.LBX

MoO2
    Module: GENDRAW
    Module: EVANHELP
    ...
    ¿ Per-Screen Modules ?

*/

#include "../../MoX/src/Help.h"

#include "../../MoX/src/MOM_DAT.h"
#include "../../MoX/src/MOX_TYPE.h"
#include "../../MoX/src/Input.h"
#include "../../MoX/src/LBX_Load.h"

#include "../../MoM/src/UnitView.h"



/*
    WIZARDS.EXE  ovr104
*/

// WZD o104p01
// HLPENTRY.LBX, 1  "main scrn Help"
void Set_Main_Screen_Help_List(void)
{
    /* CLAUDE */  /* the two TODO lines: open style task -- 10 and 25 are written as literals at the call */
    // TODO  add manifest-constant for help entry record size
    // TODO  add manifest-constant for help list count
    Farload_Data_Static(hlpentry_lbx_file, 1, _help_entries, 0, 25, 10);
    Set_Help_List((char *)&_help_entries[0], 25);
}


// WZD o104p02
// HLPENTRY.LBX  ""
void Set_Army_List_Screen_Help_List(void)
{
    Farload_Data_Static(hlpentry_lbx_file, 2, _help_entries, 0, 16, 10);
    Set_Help_List((char *)&_help_entries[0], 16);
}


// WZD o104p03
// HLPENTRY.LBX  ""
void Set_Items_Screen_Help_List(void)
{
    Farload_Data_Static(hlpentry_lbx_file, 3, _help_entries, 0, 23, 10);
    Set_Help_List((char *)&_help_entries[0], 23);
}


// WZD o104p04
// HLPENTRY.LBX  ""
void Set_City_List_Screen_Help_List(void)
{
    Farload_Data_Static(hlpentry_lbx_file, 4, _help_entries, 0, 10, 10);
    Set_Help_List((char*)&_help_entries[0], 10);
}


// WZD o104p05
// HLPENTRY.LBX  ""
void Set_Magic_Screen_Help_List(void)
{
    Farload_Data_Static(hlpentry_lbx_file, 5, _help_entries, 0, 47, 10);
    Set_Help_List((char *)&_help_entries[0], 47);
}


// WZD o104p06
// HLPENTRY.LBX, 6  "city scrn Help"
void Set_City_Screen_Help_List(void)
{
    Farload_Data_Static(hlpentry_lbx_file, 6, _help_entries, 0, 22, 10);
    Set_Help_List(&_help_entries[0], 22);
}

// WZD o104p07
// HLPENTRY.LBX  "wizview scrn Help"
void Set_Mirror_Screen_Help_List(void)
{
    Farload_Data_Static(hlpentry_lbx_file, 6, _help_entries, 0, 18, 10);
    Set_Help_List((char *)&_help_entries[0], 18);
}

// WZD o104p08
// HLPENTRY.LBX  "cartographer scrn Help"
void Set_Cartographer_Screen_Help_List(void)
{
    Farload_Data_Static(hlpentry_lbx_file, 8, _help_entries, 0, 5, 10);
    Set_Help_List((char *)&_help_entries[0], 5);
}

// WZD o104p09
// HLPENTRY.LBX  "powergraph scrn Help"
void Set_Powergraph_Screen_Help_List(void)
{
    Farload_Data_Static(hlpentry_lbx_file, 9, _help_entries, 0, 1, 10);
    Set_Help_List((char *)&_help_entries[0], 1);
}

// WZD o104p10
// HLPENTRY.LBX  "status scrn Help"
void Set_Status_Screen_Help_List(void)
{
    Farload_Data_Static(hlpentry_lbx_file, 10, _help_entries, 0, 1, 10);
    Set_Help_List((char *)&_help_entries[0], 1);
}


// WZD o104p11
// HLPENTRY.LBX  "alchemy scrn Help"
void Set_Alchemy_Screen_Help_List(void)
{
    Farload_Data_Static(hlpentry_lbx_file, 11, _help_entries, 0, 6, 10);
    Set_Help_List((char *)&_help_entries[0], 6);
}


// WZD o104p12
// HLPENTRY.LBX  "build Help"
void Set_Production_Screen_Help_List(void)
{
    Farload_Data_Static(hlpentry_lbx_file, 12, _help_entries, 0, 43, 10);
    Set_Help_List((char *)&_help_entries[0], 43);
}


// WZD o104p13
// HLPENTRY.LBX, 13  "view Help"
// HLPENTRY.LBX, 22  "combat view Help"
void Set_Unit_View_Help_List(int16_t uv_type)
{
    if(uv_type == uvt_Cmbt) { Farload_Data_Static(hlpentry_lbx_file, 22, _help_entries, 0, 23, 10); }
    else { Farload_Data_Static(hlpentry_lbx_file, 13, _help_entries, 0, 23, 10); }
    Set_Help_List((char *)&_help_entries[0], 23);
}


// WZD o104p14
// HLPENTRY.LBX, 14  "enemy city Help"
void Set_Enemy_City_Screen_Help_List(void)
{
    Farload_Data_Static(hlpentry_lbx_file, 14, _help_entries, 0, 11, 10);
    Set_Help_List((char *)&_help_entries[0], 11);
}

// WZD o104p15
// HLPENTRY.LBX  ""
void Set_Level_Screen_Help_List(void)
{
    Farload_Data_Static(hlpentry_lbx_file, 15, _help_entries, 0, 8, 10);
    Set_Help_List((char *)&_help_entries[0], 8);
}

// WZD o104p16
/*
; a wrapper for GUI_SetHelp that passes it the offset
; of the global help table, along with its maximum
; entry count of 50 (but does not actually load any)
*/
// HLPENTRY.LBX  N/A
void Set_Full_Help_List(void)
{
    Set_Help_List((char *)&_help_entries[0], 50);
}

// WZD o104p17
// HLPENTRY.LBX  ""
void Set_Outpost_Screen_Help_List(void)
{
    Farload_Data_Static(hlpentry_lbx_file, 17, _help_entries, 0, 4, 10);
    Set_Help_List((char *)&_help_entries[0], 4);
}

// WZD o104p18
// HLPENTRY.LBX  "casting Help"
void Set_Spell_Cast_Screen_Help_List(void)
{
    Farload_Data_Static(hlpentry_lbx_file, 18, _help_entries, 0, 12, 10);
    Set_Help_List((char *)&_help_entries[0], 12);
}

// WZD o104p19
// HLPENTRY.LBX  "road Help"
void Set_Road_Build_Screen_Help_List(void)
{
    Farload_Data_Static(hlpentry_lbx_file, 19, _help_entries, 0, 13, 10);
    Set_Help_List((char *)&_help_entries[0], 13);
}

// WZD o104p20
// HLPENTRY.LBX  "survey Help"
void Set_Surveyor_Screen_Help_List(void)
{
    Farload_Data_Static(hlpentry_lbx_file, 20, _help_entries, 0, 12, 10);
    Set_Help_List((char*)&_help_entries[0], 12);
}

// WZD o104p21
// HLPENTRY.LBX  "combat Help"
void Set_Combat_Screen_Help_List(void)
{
    Farload_Data_Static(hlpentry_lbx_file, 21, _help_entries, 0, 17, 10);
    Set_Help_List((char*)&_help_entries[0], 17);
}

// WZD o104p22
// HLPENTRY.LBX, 38  "Tax Help"
void Set_Tax_Collector_Help_List(void)
{
    Farload_Data_Static(hlpentry_lbx_file, 38, _help_entries, 0, 1, 10);
    Set_Help_List((char *)&_help_entries[0], 1);
}


// WZD o104p23
// HLPENTRY.LBX, 39  "advisor Help"
void Set_Advisor_Screen_Help_List(void)
{
    Farload_Data_Static(hlpentry_lbx_file, 39, _help_entries, 0, 1, 10);
    Set_Help_List((char *)&_help_entries[0], 1);
}


// WZD o104p24
// HLPENTRY.LBX, 40  "score Help"
void Set_Score_Screen_Help_List(void)
{
    Farload_Data_Static(hlpentry_lbx_file, 40, _help_entries, 0, 7, 10);
    Set_Help_List((char *)&_help_entries[0], 7);
}
