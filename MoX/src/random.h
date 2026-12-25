/*
    WIZARDS.EXE
    seg001
    seg022

MoO2
    Module: random

*/
#ifndef MOX_RNG_H
#define MOX_RNG_H



#include "MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif
    /* C and Asm Function Prototypes */



/*
    WZD  seg001
*/

// WZD s001p07
int16_t Get_Weighted_Choice(int16_t * weight_array, int16_t weight_count);

// WZD s001p08
int16_t Get_Weighted_Choice_Long(int32_t * weight_array, int16_t weight_count);

// WZD s001p09
int16_t Get_Weighted_Best_Choice(uint16_t * weight_array, int16_t weight_count, int16_t random_range);

// WZD s001p10
int16_t Get_Weighted_Choice_Best_Long(int32_t * weight_array, int16_t weight_count, int16_t random_range);



/*
    WZD  seg022
*/

// WZD s022p05
void Set_Random_Seed(uint32_t n);

// WZD s022p06
uint32_t Get_Random_Seed(void);

// WZD s022p07
void Randomize(void);

// WZD s022p08
int16_t Random(int16_t n);

/* CLAUDE 2026-06-01: call-site-tracing wrapper.  Every translation
 * unit that includes random.h gets `Random(n)` macro-expanded to
 * `Random_At((n), __FILE__, __LINE__)` so the per-call [RNG-CALL]
 * log line names the actual source location where Random() was
 * invoked.  random.c itself defines RANDOM_C_NO_AUTOTRACE before
 * including this header so its own Random() definition isn't
 * accidentally rewritten to Random_At(). */
int16_t Random_At(int16_t n, const char *file, int line, const char *func);

#ifndef RANDOM_C_NO_AUTOTRACE
#define Random(n) Random_At((n), __FILE__, __LINE__, __func__)
#endif

/* CLAUDE: diagnostic — running count of calls to Random() since process start. */
extern uint64_t g_random_call_count;

/* CLAUDE: _cmd_line_seed declaration moved to MoX/src/MOX2.h.  Files that
   reference it (e.g. LoadScr.c::Pre_Init_Overland) now include MOX2.h. */

// win_CLK.C  /* Get_System_Clock_Counter() */
// uint32_t Get_System_Clock_Counter(void);
// uint32_t Read_System_Clock_Timer(void);
uint64_t Read_System_Clock_Timer(void);



#ifdef __cplusplus
}
#endif

#endif /* MOX_RNG_H */
