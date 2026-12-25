#ifndef MAINMENU_H
#define MAINMENU_H

#include "../../MoX/src/MOX_TYPE.h"



extern char mainscrn_lbx_file[];
extern char vortex_lbx_file[];

extern SAMB_ptr mainmenu_top;
extern SAMB_ptr mainmenu_bot;
extern SAMB_ptr mainmenu_c;
extern SAMB_ptr mainmenu_l;
extern SAMB_ptr mainmenu_n;
extern SAMB_ptr mainmenu_h;
extern SAMB_ptr mainmenu_q;



#ifdef __cplusplus
extern "C" {
#endif
    /* C and Asm Function Prototypes */


/*
    WZD  DNE
    MGC  seg001
*/

// MGC s001p03
void Main_Menu_Screen_Control(void);

// ~== MGC s001p04  Load_Magic_Pictures()
/* HACK */  void Main_Menu_Load_Pictures(void);

// MGC s001p05
int16_t Main_Menu_Screen(void);

void Main_Menu_Add_Fields(void);

// MGC s001p06
void Draw_Main_Menu_Screen(void);

void Main_Menu_Screen_Draw_Debug();

// /* CLAUDE */  MGC s001p07  (not an id tag: Load_Terrain_Stats() is defined in LOADER.c, declared in LOADER.h)
// Load_Terrain_Stats

// /* CLAUDE */  MGC s001p08  (not an id tag: Load_Spell_Data() is defined in LOADER.c, declared in LOADER.h)
// Load_Spell_Data


#ifdef __cplusplus
}
#endif


#endif  /* MAINMENU_H */
