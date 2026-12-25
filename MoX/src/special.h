/*
    WIZARDS.EXE
        seg023

    Moo2
        Module: special
            Interpolate_Line()
            Absolute_Interpolate_Line()
            Range()
            Delta_XY_With_Wrap()
            Path()
            Path_Wrap()
            isqrt()

*/

#ifndef SPECIAL_H
#define SPECIAL_H

#include "../../MoX/src/MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



/*
    WIZARDS.EXE seg023
*/

// WZD s023p01
void Interpolate_Line(int16_t * x, int16_t * y, int16_t end_x, int16_t end_y, int16_t step_size);

// WZD s023p02
int16_t Range(int16_t x1, int16_t y1, int16_t x2, int16_t y2);

// WZD s023p03
int16_t Delta_XY_With_Wrap(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t wrap_x);

// WZD s023p04
int16_t Path(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int8_t * path_string_x, int8_t * path_string_y);

// WZD s023p05
int16_t Path_Wrap(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int8_t * path_string_x, int8_t * path_string_y, int16_t wrap_x);



#ifdef __cplusplus
}
#endif

#endif  /* SPECIAL_H */
