/**
 * @file special.c
 * @brief Geometry, distance, and wrapped path-plotting utilities.
 *
 * Provides low-level helper routines used by map and movement systems,
 * including range/distance estimation, wrapped X-axis distance handling,
 * and Bresenham-style square-path generation with wrap correction.
 *
 * Key routine `Path_Wrap()` generates a square-by-square route between two map
 * coordinates, writes the route into X/Y output buffers, and returns the
 * number of generated steps.
 *
 * @note This module preserves behavior inherited from legacy WIZARDS.EXE /
 *       MoO2-era implementations.
 */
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

#include "../../MoX/src/MOX_DEF.h"
#include "../../MoX/src/MOX_TYPE.h"

#include <stdlib.h>

#include "angle.h"  /* Get_Angle(), Cos(), Sin() */

#include "special.h"



/*
    WIZARDS.EXE seg023
*/

// WZD s23p01
/*
The early exit is `xor ax, ax; jmp`: `return 0;`. BCC 3.1 emits the same code for it in a void function (with a warning) as in an int one,
so the bytes do not give the declared type; MoO2's debug info declares Interpolate_Line() void (doc/@Devel/Devel-Borland-Codegen-Test.md).
*/
/**
 * @brief Moves the point (*x, *y) up to step_size units toward (end_x, end_y), without passing it.
 *
 * @details
 * The direction comes from Get_Angle(); a delta larger than 255 on either axis is halved first (both axes).
 * Each axis moves by Cos() / Sin() of that angle and is clamped at the end point, so the point never overshoots.
 * Does nothing when step_size <= 0 or the point is already at the end point.
 */
/* OGBUG: dead code -- no caller */
void Interpolate_Line(int16_t * x, int16_t * y, int16_t end_x, int16_t end_y, int16_t step_size)
{
    int16_t delta_x = 0;
    int16_t delta_y = 0;
    int16_t angle = 0;

    if((step_size <= 0) || ((*x == end_x) && (*y == end_y)))
    {
        // return 0;
        /* HACK */ return;  /* asm: xor ax, ax -- `return 0;` in a void function; BCC warns and emits it, MSVC rejects it */
    }

    delta_x = (end_x - *x);
    delta_y = (end_y - *y);

    if((abs(delta_x) > 255) || (abs(delta_y) > 255))
    {
        angle = Get_Angle((delta_x / 2), (delta_y / 2));
    }
    else
    {
        angle = Get_Angle(delta_x, delta_y);
    }

    if(*x < end_x)
    {
        *x += Cos(angle, step_size);
        if(*x > end_x) { *x = end_x; }
    }
    else
    {
        *x += Cos(angle, step_size);
        if(*x < end_x) { *x = end_x; }
    }

    if(*y < end_y)
    {
        *y += Sin(angle, step_size);
        if(*y > end_y) { *y = end_y; }
    }
    else
    {
        *y += Sin(angle, step_size);
        if(*y < end_y) { *y = end_y; }
    }
}


// WZD s23p02
/**
 * @brief Estimates the distance between two points using an octagonal approximation.
 *
 * @details
 * Computes an approximation of the Euclidean distance between `(x1, y1)` and
 * `(x2, y2)` without map wrapping, using the formula:
 *
 * - If `abs(dx) > abs(dy)`: `range = abs(dx) + abs(dy) / 2`
 * - Otherwise:              `range = abs(dy) + abs(dx) / 2`
 *
 * This is the standard octagonal distance approximation (sometimes called
 * "MoM distance" or "hex-style range"), which over-estimates the true Euclidean
 * distance by at most ~12% but is cheap to compute with integer arithmetic only.
 * It matches the range used by the original WIZARDS.EXE for spell-range and
 * movement calculations.
 *
 * @param x1 Source X coordinate.
 * @param y1 Source Y coordinate.
 * @param x2 Destination X coordinate.
 * @param y2 Destination Y coordinate.
 *
 * @return int16_t Octagonal distance approximation between the two points.
 *
 * @note No map-wrapping is applied; for wrapped-map distance, use
 *       Delta_XY_With_Wrap() instead.
 * @note The result is always non-negative.
 */
int16_t Range(int16_t x1, int16_t y1, int16_t x2, int16_t y2)
{
    int16_t delta_x = 0;
    int16_t delta_y = 0;
    int16_t range = 0;
    delta_x = (x2 - x1);
    delta_y = (y2 - y1);
    SETABS(delta_x);
    SETABS(delta_y);
    if(delta_x > delta_y)
    {
        range = delta_x;
        range += (delta_y / 2);
    }
    else
    {
        range = delta_y;
        range += (delta_x / 2);
    }
    return range;
}


// WZD s23p03
/**
 * @brief Computes wrapped-grid delta distance between two points.
 *
 * @details
 * Calculates the larger of:
 * - the absolute Y difference, and
 * - the minimal absolute X difference when horizontal wrapping is allowed.
 *
 * Two X deltas are evaluated:
 * - direct delta: `abs(x2 - x1)`
 * - wrapped delta: crossing the wrap boundary by `wrap_x`
 *
 * The smaller X delta is selected, then compared against `abs(y2 - y1)`.
 * The function returns the larger of those two values, effectively producing a
 * Chebyshev-like step distance on a map with wrapped X coordinates.
 *
 * @param x1 Source X coordinate.
 * @param y1 Source Y coordinate.
 * @param x2 Destination X coordinate.
 * @param y2 Destination Y coordinate.
 * @param wrap_x Horizontal map width used for wrap-around calculations.
 *
 * @return int16_t Maximum of wrapped X delta and absolute Y delta.
 *
 * @note Only X-axis wrapping is considered; Y is treated as non-wrapping.
 */
int16_t Delta_XY_With_Wrap(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t wrap_x)
{
    int16_t delta_x1 = 0;
    int16_t delta_x2 = 0;
    int16_t delta_y = 0;
    int16_t range = 0;
    delta_x1 = x2 - x1;
    delta_y = y2 - y1;
    SETABS(delta_x1);
    SETABS(delta_y);
    if(x2 < x1)
        delta_x2 = x2 + wrap_x - x1;
    else
        delta_x2 = x2 - wrap_x - x1;
    SETABS(delta_x2);
    if(delta_x1 > delta_x2)
        delta_x1 = delta_x2;
    if(delta_x1 > delta_y)
        range = delta_x1;
    else
        range = delta_y;
    return range;
}


// WZD s23p04
// drake178: UU_Tile_PlotLine()
// 1oom  util_math.c  util_math_line_plot()
/*
Unused in MoM

essentially, MoO1 ~== to Path_Wrap()

*/
static int Path(int x1, int y1, int x2, int y2, int *tblx, int *tbly)
{
    int16_t distance;



    distance = 0;



    return distance;

}

static int util_math_line_plot(int x1, int y1, int x2, int y2, int *tblx, int *tbly)
{
    int len = 0, delta_x, delta_y, dirx, diry, delta_add, zerr = 0x8000;

    delta_x = x2 - x1;
    if(delta_x < 0) {
        delta_x = -delta_x;
        dirx = -1;
    } else {
        dirx = 1;
    }
    delta_y = y2 - y1;
    if(delta_y < 0) {
        delta_y = -delta_y;
        diry = -1;
    } else {
        diry = 1;
    }
    if(delta_x < delta_y) {
        delta_add = (delta_x << 16) / delta_y;
        while(len < delta_y) {
            y1 += diry;
            zerr += delta_add;
            if(zerr >= 0x10000) {
                x1 += dirx;
            }
            zerr &= 0xffff;
            tblx[len] = x1;
            tbly[len] = y1;
            ++len;
        }
    } else if(delta_y < delta_x) {
        delta_add = (delta_y << 16) / delta_x;
        while(len < delta_x) {
            x1 += dirx;
            zerr += delta_add;
            if(zerr >= 0x10000) {
                y1 += diry;
            }
            zerr &= 0xffff;
            tblx[len] = x1;
            tbly[len] = y1;
            ++len;
        }
    } else {
        while(len < delta_y) {
            x1 += dirx;
            y1 += diry;
            tblx[len] = x1;
            tbly[len] = y1;
            ++len;
        }
    }
    return len;
}

// WZD s23p05
// drake178: TILE_PlotMapLine()
// 1oom util_math_get_route_len()
/*
MoO2
Module: special
    function (0 bytes) Path_Wrap
    Address: 01:0013498E
        Num params: 4
        Return type: signed integer (2 bytes) 
        signed integer (2 bytes) 
        signed integer (2 bytes) 
        signed integer (2 bytes) 
        signed integer (2 bytes) 
        pointer (4 bytes) 
        pointer (4 bytes) 
        signed integer (2 bytes) 
        Locals:
            signed integer (2 bytes) x1
            signed integer (2 bytes) y1
            signed integer (2 bytes) x2
            signed integer (2 bytes) y2
            pointer (4 bytes) path_string_x
            pointer (4 bytes) path_string_y
            signed integer (2 bytes) MAP_X
            signed integer (4 bytes) length
            signed integer (4 bytes) delta_x
            signed integer (4 bytes) delta_y
            signed integer (4 bytes) sptr
            signed integer (4 bytes) sign_x
            signed integer (4 bytes) sign_y
            signed integer (4 bytes) cur_x
            signed integer (4 bytes) cur_y
            unsigned integer (4 bytes) remainder
            unsigned integer (4 bytes) delta_add
            signed integer (4 bytes) i
            signed integer (4 bytes) base_delta_x

*/
/*
IDGI

mov     ax, [bp+error_term]
add     ax, [bp+delta_add]
jnb     short loc_1E3CA  
dec     [bp+cur_y]
loc_1E3CA:
mov     [bp+error_term], ax

1oom
    remainder += delta_add;
    if(remainder >= 0x10000) {
        y0 += sign_y;
    }
    remainder &= 0xffff;

*/
/*
; plots a "line" between two square coordinates using
; Bresenham's line-drawing algorithm, putting the X and
; Y coordinates of the resulting array of squares into
; two separate return (byte) arrays
; returns the length of the array (square distance)
*/
/*

TODO  double check MoO2 if "MAP_X" was what should have been used here instead of "length"

*/
/**
 * @brief Plots a wrapped square path between two map coordinates.
 *
 * @details
 * Generates a stepwise line from `(x1, y1)` to `(x2, y2)` using a
 * Bresenham-style integer rasterization. The X axis supports wrap-around via
 * `length`; before plotting, the target X is adjusted to the shorter wrapped
 * direction when appropriate.
 *
 * Generated path coordinates are written in order to `path_string_x` and
 * `path_string_y`, one entry per step, excluding the start square and including
 * each traversed intermediate/endpoint step.
 *
 * @param x1 Start X coordinate.
 * @param y1 Start Y coordinate.
 * @param x2 Destination X coordinate.
 * @param y2 Destination Y coordinate.
 * @param path_string_x Output array receiving X coordinates for each path step.
 * @param path_string_y Output array receiving Y coordinates for each path step.
 * @param length Map width used for X-axis wrapping.
 *
 * @return int16_t Number of plotted path steps written to the output arrays.
 *
 * @note X coordinates in the output are normalized to `[0, length)` after
 *       plotting.
 * @warning Caller must provide output buffers large enough to hold the
 *          returned path length.
 */
int16_t Path_Wrap(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int8_t * path_string_x, int8_t * path_string_y, int16_t length)
{
    int32_t remainder;  // int16_t in Dasm  (can't match JNB / `test Carry Flag`)
    int32_t delta_add;  // int16_t in Dasm  (can't match JNB / `test Carry Flag`)
    int16_t cur_y;
    int16_t cur_x;
    int16_t sign_y;
    int16_t sign_x;
    int16_t delta_y;
    int16_t delta_x;
    int16_t distance;  // _SI_
    int16_t itr;  // _DI_

    if(abs(length - x2 + x1) < abs(x2 - x1))
    {
        x2 -= length;
    }

    if(abs(length - x1 + x2) < abs(x2 - x1))
    {
        x2 += length;
    }

    delta_x = (x2 - x1);
    delta_y = (y2 - y1);

    if(delta_x < 0)
    {
        delta_x = -(delta_x);
        sign_x = -1;
    }
    else
    {
        sign_x = 1;
    }

    if(delta_y < 0)
    {
        delta_y = -(delta_y);
        sign_y = -1;
    }
    else
    {
        sign_y = 1;
    }

    distance = 0;

    cur_x = x1;
    cur_y = y1;

    if(delta_x < delta_y)
    {
        remainder = 0x8000;
        delta_add = (delta_x << 16) / delta_y;
        if(sign_x == 1)
        {
            // process octants 1 & 6 (delta_x < delta_y; sign_x = 1)
            while(distance < delta_y)
            {
                cur_y += sign_y;
                remainder += delta_add;
                if(remainder >= 0x10000)
                {
                    cur_x++;  // move right
                }
                remainder &= 0xFFFF;
                path_string_x[distance] = (int8_t)cur_x;
                path_string_y[distance] = (int8_t)cur_y;
                distance++;
            }
        }
        else
        {
            // process octants 2 & 5 (delta_x < delta_y; sign_x = -1)
            while(distance < delta_y)
            {
                cur_y += sign_y;
                remainder += delta_add;
                if(remainder >= 0x10000)
                {
                    cur_x--;  // move left
                }
                remainder &= 0xFFFF;
                path_string_x[distance] = (int8_t)cur_x;
                path_string_y[distance] = (int8_t)cur_y;
                distance++;
            }
        }
    }
    else if(delta_y < delta_x)
    {
        remainder = 0x8000;
        delta_add = (delta_y << 16) / delta_x;
        if(sign_y == 1)
        {
            // process octants 0 & 7 (delta_x > delta_y; sign_y = 1)
            while(distance < delta_x)
            {
                cur_x += sign_x;
                remainder += delta_add;
                if(remainder >= 0x10000)
                {
                    cur_y++;  // move down
                }
                remainder &= 0xFFFF;
                path_string_x[distance] = (int8_t)cur_x;
                path_string_y[distance] = (int8_t)cur_y;
                distance++;
            }
        }
        else
        {
            // process octants 3 & 4 (delta_x > delta_y; sign_y = -1)
            while(distance < delta_x)
            {
                cur_x += sign_x;
                remainder += delta_add;
                if(remainder >= 0x10000)
                {
                    cur_y--;  // move up
                }
                remainder &= 0xFFFF;
                path_string_x[distance] = (int8_t)cur_x;
                path_string_y[distance] = (int8_t)cur_y;
                distance++;
            }
        }
    }
    else
    {
        // process diagonals (delta_x = delta_y)
        while(distance < delta_y)
        {
            cur_y += sign_y;
            cur_x += sign_x;
            path_string_x[distance] = (int8_t)cur_x;
            path_string_y[distance] = (int8_t)cur_y;
            distance++;
        }
    }

    for(itr = 0; itr < distance; itr++)
    {
        if(path_string_x[itr] < 0)
        {
            path_string_x[itr] += length;
        }
    }

    for(itr = 0; itr < distance; itr++)
    {
        if(path_string_x[itr] >= length)
        {
            path_string_x[itr] -= length;
        }
    }

    return distance;
}

// __forceinline static int util_math_route_step_len(int adx, int ady)
static int util_math_route_step_len(int adx, int ady)
{
    int v = adx + ady;
    return v ? (v + 1) : 3;
}

static int util_math_get_route_len(int x0, int y0, const int *tblx, const int *tbly, int len)
{
    int l = util_math_route_step_len(abs(x0 - tblx[0]), abs(y0 - tbly[0])), i;
    for (i = 1; i < len; ++i) {
        l += util_math_route_step_len(abs(tblx[i - 1] - tblx[i]), abs(tbly[i - 1] - tbly[i]));
    }
    return l;
}
