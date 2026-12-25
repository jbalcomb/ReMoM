#ifndef ALLOC_H
#define ALLOC_H

#include "../../MoX/src/MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif


void Allocate_Data_Space(int16_t gfx_buff_nparas);

/* CLAUDE: HACK -- writes 0 to the words past _world_maps that the OG never writes (see ALLOC.c); called at the start of every New Game */
void Clear_World_Maps_Overrun(void);


#ifdef __cplusplus
}
#endif

#endif  /* ALLOC_H */
