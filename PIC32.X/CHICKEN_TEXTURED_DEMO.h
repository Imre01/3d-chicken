#ifndef __CHICKEN_TEXTURED_DEMO_H__
#define __CHICKEN_TEXTURED_DEMO_H__

#include <stdint.h>
#include "BROWSER_UI.h"
#include "CHICKEN_TEXTURED_MODEL.h"
#include "CHICKEN_TEXTURE_565.h"

#define CHK_SCREEN_W            UI_LCD_W
#define CHK_SCREEN_H            UI_LCD_H
#define CHK_CENTER_X            160
#define CHK_CENTER_Y            167
#define CHK_FOCAL               270
#define CHK_Z_BASE              660
#define CHK_Y_LIFT              58
#define CHK_TILT_COS_Q12        4056
#define CHK_TILT_SIN_Q12        (-570)

#define CHK_MODEL_SCALE_Q8      360
#define CHK_LIGHT_X_Q12         819
#define CHK_LIGHT_Y_Q12         3482
#define CHK_LIGHT_Z_Q12         1843

#define CHK_PHASE_FRAMES        256u
#define CHK_WALK_STEP_RATE      7u
#define CHK_WALK_WORLD_RX       46
#define CHK_WALK_WORLD_RZ       24
#define CHK_WALK_SCREEN_RX      66
#define CHK_WALK_SCREEN_RY      30
#define CHK_WALK_BOB_AMPL       10
#define CHK_WALK_SWAY_AMPL      5
#define CHK_WALK_STRIDE_Z       22
#define CHK_WALK_FOOT_LIFT      24
#define CHK_WALK_BODY_LEAN      4
#define CHK_WALK_LEG_Y_LIMIT    (-58)
#define CHK_BG_COLOR            0x0000u
#define CHK_SHADOW_COLOR        0x0000u
#define CHK_BOUND_MARGIN        24
#define CHK_FIX_SHIFT          12
#define CHK_FIX_ONE            (1 << CHK_FIX_SHIFT)

static const int16_t g_chk_sin_q12[256] = {
    0, 101, 201, 301, 401, 501, 601, 700, 799, 897, 995, 1092, 1189, 1285, 1380, 1474,
    1567, 1660, 1751, 1842, 1931, 2019, 2106, 2191, 2276, 2359, 2440, 2520, 2598, 2675, 2751, 2824,
    2896, 2967, 3035, 3102, 3166, 3229, 3290, 3349, 3406, 3461, 3513, 3564, 3612, 3659, 3703, 3745,
    3784, 3822, 3857, 3889, 3920, 3948, 3973, 3996, 4017, 4036, 4052, 4065, 4076, 4085, 4091, 4095,
    4096, 4095, 4091, 4085, 4076, 4065, 4052, 4036, 4017, 3996, 3973, 3948, 3920, 3889, 3857, 3822,
    3784, 3745, 3703, 3659, 3612, 3564, 3513, 3461, 3406, 3349, 3290, 3229, 3166, 3102, 3035, 2967,
    2896, 2824, 2751, 2675, 2598, 2520, 2440, 2359, 2276, 2191, 2106, 2019, 1931, 1842, 1751, 1660,
    1567, 1474, 1380, 1285, 1189, 1092, 995, 897, 799, 700, 601, 501, 401, 301, 201, 101,
    0, -101, -201, -301, -401, -501, -601, -700, -799, -897, -995, -1092, -1189, -1285, -1380, -1474,
    -1567, -1660, -1751, -1842, -1931, -2019, -2106, -2191, -2276, -2359, -2440, -2520, -2598, -2675, -2751, -2824,
    -2896, -2967, -3035, -3102, -3166, -3229, -3290, -3349, -3406, -3461, -3513, -3564, -3612, -3659, -3703, -3745,
    -3784, -3822, -3857, -3889, -3920, -3948, -3973, -3996, -4017, -4036, -4052, -4065, -4076, -4085, -4091, -4095,
    -4096, -4095, -4091, -4085, -4076, -4065, -4052, -4036, -4017, -3996, -3973, -3948, -3920, -3889, -3857, -3822,
    -3784, -3745, -3703, -3659, -3612, -3564, -3513, -3461, -3406, -3349, -3290, -3229, -3166, -3102, -3035, -2967,
    -2896, -2824, -2751, -2675, -2598, -2520, -2440, -2359, -2276, -2191, -2106, -2019, -1931, -1842, -1751, -1660,
    -1567, -1474, -1380, -1285, -1189, -1092, -995, -897, -799, -700, -601, -501, -401, -301, -201, -101
};

static uint16_t __attribute__((aligned(16))) g_chk_frame[CHK_SCREEN_W * CHK_SCREEN_H];
static uint16_t __attribute__((aligned(16))) g_chk_zbuf[CHK_SCREEN_W * CHK_SCREEN_H];
static uint8_t g_chk_render_walk_mode;
static int16_t g_chk_sx[CHK_VERT_COUNT];
static int16_t g_chk_sy[CHK_VERT_COUNT];
static uint16_t g_chk_sz[CHK_VERT_COUNT];

static uint16_t CHK_Shade565(uint16_t c, unsigned int shade)
{
    unsigned int r;
    unsigned int g;
    unsigned int b;
    if(shade > 255u) shade = 255u;
    r = ((((unsigned int)c >> 11) & 31u) * shade) >> 8;
    g = ((((unsigned int)c >> 5) & 63u) * shade) >> 8;
    b = (((unsigned int)c & 31u) * shade) >> 8;
    if(r > 31u) r = 31u;
    if(g > 63u) g = 63u;
    if(b > 31u) b = 31u;
    return (uint16_t)((r << 11) | (g << 5) | b);
}

static int CHK_AbsInt(int v)
{
    return (v < 0) ? -v : v;
}

static void CHK_ClearFull(void)
{
    unsigned long i;
    for(i = 0ul; i < (unsigned long)(CHK_SCREEN_W * CHK_SCREEN_H); i++)
    {
        g_chk_frame[i] = CHK_BG_COLOR;
        g_chk_zbuf[i] = 0xFFFFu;
    }
}

static void CHK_ClearRect(int minx, int miny, int maxx, int maxy)
{
    int x;
    int y;
    unsigned int idx;

    if(minx < 0) minx = 0;
    if(miny < 0) miny = 0;
    if(maxx >= (int)CHK_SCREEN_W) maxx = (int)CHK_SCREEN_W - 1;
    if(maxy >= (int)CHK_SCREEN_H) maxy = (int)CHK_SCREEN_H - 1;
    if((minx > maxx) || (miny > maxy))
    {
        return;
    }

    for(y = miny; y <= maxy; y++)
    {
        idx = ((unsigned int)y * CHK_SCREEN_W) + (unsigned int)minx;
        for(x = minx; x <= maxx; x++)
        {
            g_chk_frame[idx] = CHK_BG_COLOR;
            g_chk_zbuf[idx] = 0xFFFFu;
            idx++;
        }
    }
}

static void CHK_DrawShadow(int cx, int cy, int rx, int ry)
{
    int y;
    int x;
    int xr;
    int dy;
    unsigned int idx;
    if(rx < 8) rx = 8;
    if(ry < 4) ry = 4;

    for(y = -ry; y <= ry; y++)
    {
        dy = y;
        xr = rx - ((dy * dy * rx) / ((ry * ry) + 1));
        if(xr < 0) xr = 0;
        for(x = -xr; x <= xr; x++)
        {
            int px;
            int py;
            px = cx + x;
            py = cy + y;
            if((px >= 0) && (px < (int)CHK_SCREEN_W) && (py >= 0) && (py < (int)CHK_SCREEN_H))
            {
                idx = ((unsigned int)py * CHK_SCREEN_W) + (unsigned int)px;
                g_chk_frame[idx] = CHK_SHADOW_COLOR;
            }
        }
    }
}

static int32_t CHK_Clamp32(int32_t v, int32_t lo, int32_t hi)
{
    if(v < lo) return lo;
    if(v > hi) return hi;
    return v;
}

static void CHK_RotateXY_Q12(int32_t *x, int32_t *y, int32_t px, int32_t py, int32_t s, int32_t c)
{
    int32_t dx;
    int32_t dy;
    int32_t nx;
    int32_t ny;

    dx = *x - px;
    dy = *y - py;
    nx = px + ((dx * c - dy * s) >> 12);
    ny = py + ((dx * s + dy * c) >> 12);
    *x = nx;
    *y = ny;
}

static void CHK_RotateYZ_Q12(int32_t *y, int32_t *z, int32_t py, int32_t pz, int32_t s, int32_t c)
{
    int32_t dy;
    int32_t dz;
    int32_t ny;
    int32_t nz;

    dy = *y - py;
    dz = *z - pz;
    ny = py + ((dy * c - dz * s) >> 12);
    nz = pz + ((dy * s + dz * c) >> 12);
    *y = ny;
    *z = nz;
}

static void CHK_RotateXZ_Q12(int32_t *x, int32_t *z, int32_t px, int32_t pz, int32_t s, int32_t c)
{
    int32_t dx;
    int32_t dz;
    int32_t nx;
    int32_t nz;

    dx = *x - px;
    dz = *z - pz;
    nx = px + ((dx * c - dz * s) >> 12);
    nz = pz + ((dx * s + dz * c) >> 12);
    *x = nx;
    *z = nz;
}

static int32_t CHK_PosPart(int32_t v)
{
    return (v > 0) ? v : 0;
}

static int32_t CHK_NegPart(int32_t v)
{
    return (v < 0) ? (-v) : 0;
}


static int32_t CHK_WeightLinearQ12(int32_t v, int32_t a, int32_t b)
{
    if(v <= a) return 0;
    if(v >= b) return 4096;
    return ((v - a) << 12) / (b - a);
}

static int32_t CHK_WeightSmoothQ12(int32_t v, int32_t a, int32_t b)
{
    int32_t t;
    int32_t t2;

    t = CHK_WeightLinearQ12(v, a, b);
    t2 = (t * t) >> 12;
    return (t2 * ((3 * 4096) - (t << 1))) >> 12;
}





static void CHK_GetAnimatedVertex(unsigned int i, uint8_t do_walk, uint8_t step_ang, int32_t *xo, int32_t *yo, int32_t *zo)
{
    int32_t x0;
    int32_t y0;
    int32_t z0;

    x0 = (((int32_t)g_chk_vertices[i].x) * CHK_MODEL_SCALE_Q8) >> 8;
    y0 = (((int32_t)g_chk_vertices[i].y) * CHK_MODEL_SCALE_Q8) >> 8;
    z0 = (((int32_t)g_chk_vertices[i].z) * CHK_MODEL_SCALE_Q8) >> 8;

    if(do_walk != 0u)
    {
        int32_t src_x;
        int32_t src_y;
        int32_t src_z;
        int32_t phase_s;
        int32_t phase_c;
        int32_t phase_s2;
        int32_t bob;
        int32_t sway;
        int32_t body_roll_idx;
        int32_t body_pitch_idx;
        int32_t body_roll_s;
        int32_t body_roll_c;
        int32_t body_pitch_s;
        int32_t body_pitch_c;
        uint8_t is_left_leg;
        uint8_t is_right_leg;

        src_x = x0;
        src_y = y0;
        src_z = z0;

        phase_s = g_chk_sin_q12[step_ang];
        phase_c = g_chk_sin_q12[(uint8_t)(step_ang + 64u)];
        phase_s2 = g_chk_sin_q12[(uint8_t)(step_ang << 1)];

        bob = ((4096 - CHK_AbsInt(phase_s)) * (CHK_WALK_BOB_AMPL + 2)) >> 12;
        sway = (phase_c * (CHK_WALK_SWAY_AMPL + 1)) >> 12;

        y0 += bob;
        z0 += sway;

        body_roll_idx = (phase_c * 2) >> 12;
        body_roll_s = g_chk_sin_q12[(uint8_t)body_roll_idx];
        body_roll_c = g_chk_sin_q12[(uint8_t)(body_roll_idx + 64u)];
        CHK_RotateYZ_Q12(&y0, &z0, (-18 * CHK_MODEL_SCALE_Q8) >> 8, 0, body_roll_s, body_roll_c);

        body_pitch_idx = ((-phase_s * 2) >> 12) + ((phase_s2 * 1) >> 12);
        body_pitch_s = g_chk_sin_q12[(uint8_t)body_pitch_idx];
        body_pitch_c = g_chk_sin_q12[(uint8_t)(body_pitch_idx + 64u)];
        CHK_RotateXY_Q12(&x0, &y0, (-14 * CHK_MODEL_SCALE_Q8) >> 8, (-28 * CHK_MODEL_SCALE_Q8) >> 8, body_pitch_s, body_pitch_c);

        if(src_x < ((-88 * CHK_MODEL_SCALE_Q8) >> 8))
        {
            y0 += (phase_s2 * 2) >> 12;
        }

        is_left_leg  = ((src_y < ((-52 * CHK_MODEL_SCALE_Q8) >> 8)) &&
                        (src_z < ((-8 * CHK_MODEL_SCALE_Q8) >> 8)) &&
                        (src_z > ((-76 * CHK_MODEL_SCALE_Q8) >> 8)) &&
                        (src_x > ((-92 * CHK_MODEL_SCALE_Q8) >> 8)) &&
                        (src_x < ((78 * CHK_MODEL_SCALE_Q8) >> 8))) ? 1u : 0u;
        is_right_leg = ((src_y < ((-52 * CHK_MODEL_SCALE_Q8) >> 8)) &&
                        (src_z > ((8 * CHK_MODEL_SCALE_Q8) >> 8)) &&
                        (src_z < ((76 * CHK_MODEL_SCALE_Q8) >> 8)) &&
                        (src_x > ((-92 * CHK_MODEL_SCALE_Q8) >> 8)) &&
                        (src_x < ((78 * CHK_MODEL_SCALE_Q8) >> 8))) ? 1u : 0u;

        if((is_left_leg != 0u) || (is_right_leg != 0u))
        {
            int32_t side;
            uint8_t leg_ang;
            int32_t leg_s;
            int32_t leg_c;
            int32_t leg_s2;
            int32_t swing;
            int32_t stance;
            int32_t lift;
            int32_t hip_idx;
            int32_t spread_idx;
            int32_t twist_idx;
            int32_t knee_idx;
            int32_t ankle_idx;
            int32_t toe_idx;
            int32_t hip_s;
            int32_t hip_c;
            int32_t spread_s;
            int32_t spread_c;
            int32_t twist_s;
            int32_t twist_c;
            int32_t knee_s;
            int32_t knee_c;
            int32_t ankle_s;
            int32_t ankle_c;
            int32_t toe_s;
            int32_t toe_c;
            int32_t hip_x;
            int32_t hip_y;
            int32_t hip_z;
            int32_t knee_x;
            int32_t knee_y;
            int32_t knee_z;
            int32_t ankle_x;
            int32_t ankle_y;
            int32_t ankle_z;
            int32_t toe_x;
            int32_t toe_y;
            int32_t toe_z;
            int segment;
            int32_t stride_x;
            int32_t lift_y;
            int32_t drop_y;
            int32_t side_z;

            side = (is_left_leg != 0u) ? -1 : 1;
            leg_ang = (uint8_t)(step_ang + ((side > 0) ? 128u : 0u));
            leg_s = g_chk_sin_q12[leg_ang];
            leg_c = g_chk_sin_q12[(uint8_t)(leg_ang + 64u)];
            leg_s2 = g_chk_sin_q12[(uint8_t)(leg_ang << 1)];

            swing = leg_s;
            stance = CHK_NegPart(leg_s);
            lift = CHK_PosPart(leg_s);

            if(side < 0)
            {
                hip_x = (-10 * CHK_MODEL_SCALE_Q8) >> 8;
                hip_y = (-82 * CHK_MODEL_SCALE_Q8) >> 8;
                hip_z = (-39 * CHK_MODEL_SCALE_Q8) >> 8;
                knee_x = (-31 * CHK_MODEL_SCALE_Q8) >> 8;
                knee_y = (-113 * CHK_MODEL_SCALE_Q8) >> 8;
                knee_z = (-41 * CHK_MODEL_SCALE_Q8) >> 8;
                ankle_x = (-24 * CHK_MODEL_SCALE_Q8) >> 8;
                ankle_y = (-146 * CHK_MODEL_SCALE_Q8) >> 8;
                ankle_z = (-42 * CHK_MODEL_SCALE_Q8) >> 8;
                toe_x = (-4 * CHK_MODEL_SCALE_Q8) >> 8;
                toe_y = (-154 * CHK_MODEL_SCALE_Q8) >> 8;
                toe_z = (-44 * CHK_MODEL_SCALE_Q8) >> 8;
            }
            else
            {
                hip_x = (8 * CHK_MODEL_SCALE_Q8) >> 8;
                hip_y = (-82 * CHK_MODEL_SCALE_Q8) >> 8;
                hip_z = (37 * CHK_MODEL_SCALE_Q8) >> 8;
                knee_x = (13 * CHK_MODEL_SCALE_Q8) >> 8;
                knee_y = (-113 * CHK_MODEL_SCALE_Q8) >> 8;
                knee_z = (34 * CHK_MODEL_SCALE_Q8) >> 8;
                ankle_x = (26 * CHK_MODEL_SCALE_Q8) >> 8;
                ankle_y = (-146 * CHK_MODEL_SCALE_Q8) >> 8;
                ankle_z = (37 * CHK_MODEL_SCALE_Q8) >> 8;
                toe_x = (43 * CHK_MODEL_SCALE_Q8) >> 8;
                toe_y = (-154 * CHK_MODEL_SCALE_Q8) >> 8;
                toe_z = (39 * CHK_MODEL_SCALE_Q8) >> 8;
            }

            segment = 0;
            if(src_y < ((-106 * CHK_MODEL_SCALE_Q8) >> 8))
            {
                segment = 1;
            }
            if(src_y < ((-143 * CHK_MODEL_SCALE_Q8) >> 8))
            {
                segment = 2;
            }
            if((segment == 2) &&
               (((side < 0) && (src_x < ((0 * CHK_MODEL_SCALE_Q8) >> 8))) ||
                ((side > 0) && (src_x > ((16 * CHK_MODEL_SCALE_Q8) >> 8)))))
            {
                segment = 3;
            }

            spread_idx = side * (2 + ((leg_c * 2) >> 12));
            twist_idx = side * ((leg_s * 1) >> 12);
            hip_idx = ((swing * 12) >> 12) + ((leg_s2 * 2) >> 12) - ((stance * 2) >> 12);

            spread_s = g_chk_sin_q12[(uint8_t)spread_idx];
            spread_c = g_chk_sin_q12[(uint8_t)(spread_idx + 64u)];
            twist_s = g_chk_sin_q12[(uint8_t)twist_idx];
            twist_c = g_chk_sin_q12[(uint8_t)(twist_idx + 64u)];
            hip_s = g_chk_sin_q12[(uint8_t)hip_idx];
            hip_c = g_chk_sin_q12[(uint8_t)(hip_idx + 64u)];

            CHK_RotateYZ_Q12(&y0, &z0, hip_y, hip_z, spread_s, spread_c);
            CHK_RotateXZ_Q12(&x0, &z0, hip_x, hip_z, twist_s, twist_c);
            CHK_RotateXY_Q12(&x0, &y0, hip_x, hip_y, hip_s, hip_c);

            if(segment >= 1)
            {
                knee_idx = ((lift * 24) >> 12) + ((stance * 4) >> 12) + ((CHK_PosPart(leg_c) * 2) >> 12);
                knee_s = g_chk_sin_q12[(uint8_t)knee_idx];
                knee_c = g_chk_sin_q12[(uint8_t)(knee_idx + 64u)];
                CHK_RotateXY_Q12(&x0, &y0, knee_x, knee_y, knee_s, knee_c);
            }

            if(segment >= 2)
            {
                ankle_idx = ((stance * 16) >> 12) - ((lift * 12) >> 12) - ((leg_s2 * 2) >> 12);
                ankle_s = g_chk_sin_q12[(uint8_t)ankle_idx];
                ankle_c = g_chk_sin_q12[(uint8_t)(ankle_idx + 64u)];
                CHK_RotateXY_Q12(&x0, &y0, ankle_x, ankle_y, ankle_s, ankle_c);
            }

            if(segment >= 3)
            {
                toe_idx = ((stance * 12) >> 12) - ((lift * 4) >> 12);
                toe_s = g_chk_sin_q12[(uint8_t)toe_idx];
                toe_c = g_chk_sin_q12[(uint8_t)(toe_idx + 64u)];
                CHK_RotateXY_Q12(&x0, &y0, toe_x, toe_y, toe_s, toe_c);
            }

            stride_x = (swing * (CHK_WALK_STRIDE_Z + 6)) >> 12;
            lift_y = (lift * (CHK_WALK_FOOT_LIFT + 6)) >> 12;
            drop_y = -((stance * 3) >> 12);
            side_z = side * ((CHK_PosPart(leg_c) * 4) >> 12);

            if(segment == 0)
            {
                x0 += stride_x >> 2;
            }
            else if(segment == 1)
            {
                x0 += (stride_x * 3) >> 2;
                y0 += (lift_y >> 1) + (drop_y >> 2);
                z0 += side_z >> 1;
            }
            else
            {
                x0 += stride_x;
                y0 += lift_y + drop_y;
                z0 += side_z;
            }

            if(segment >= 3)
            {
                x0 += (stance * 2) >> 12;
            }
        }
    }

    *xo = x0;
    *yo = y0;
    *zo = z0;
}

static void CHK_TransformProject(uint8_t ang, uint8_t do_walk, uint8_t step_ang, int32_t orbit_x, int32_t orbit_z,
                                 int32_t screen_dx, int32_t screen_dy,
                                 int *bbox_minx, int *bbox_miny, int *bbox_maxx, int *bbox_maxy)
{
    unsigned int i;
    int32_t s;
    int32_t c;
    int32_t x0;
    int32_t y0;
    int32_t z0;
    int32_t x1;
    int32_t y1;
    int32_t z1;
    int32_t y2;
    int32_t z2;
    int32_t sx;
    int32_t sy;
    uint16_t zf;
    int minx;
    int miny;
    int maxx;
    int maxy;

    s = g_chk_sin_q12[ang];
    c = g_chk_sin_q12[(uint8_t)(ang + 64u)];
    minx = 32767;
    miny = 32767;
    maxx = -32768;
    maxy = -32768;

    for(i = 0u; i < CHK_VERT_COUNT; i++)
    {
        CHK_GetAnimatedVertex(i, do_walk, step_ang, &x0, &y0, &z0);

        x1 = ((x0 * c) + (z0 * s)) >> 12;
        z1 = (((-x0) * s) + (z0 * c)) >> 12;
        y1 = y0;

        x1 += orbit_x;
        z1 += orbit_z;

        y2 = ((y1 * CHK_TILT_COS_Q12) - (z1 * CHK_TILT_SIN_Q12)) >> 12;
        z2 = ((y1 * CHK_TILT_SIN_Q12) + (z1 * CHK_TILT_COS_Q12)) >> 12;

        zf = (uint16_t)(z2 + CHK_Z_BASE);
        if(zf == 0u) zf = 1u;
        g_chk_sz[i] = zf;

        sx = CHK_CENTER_X + screen_dx + ((x1 * CHK_FOCAL) / (int32_t)zf);
        sy = CHK_CENTER_Y + screen_dy - ((((int32_t)y2 + ((((int32_t)CHK_Y_LIFT) * CHK_MODEL_SCALE_Q8) >> 8)) * CHK_FOCAL) / (int32_t)zf);

        if(sx < -32768l) sx = -32768l;
        if(sx > 32767l) sx = 32767l;
        if(sy < -32768l) sy = -32768l;
        if(sy > 32767l) sy = 32767l;

        g_chk_sx[i] = (int16_t)sx;
        g_chk_sy[i] = (int16_t)sy;

        if((int)sx < minx) minx = (int)sx;
        if((int)sx > maxx) maxx = (int)sx;
        if((int)sy < miny) miny = (int)sy;
        if((int)sy > maxy) maxy = (int)sy;
    }

    *bbox_minx = minx - CHK_BOUND_MARGIN;
    *bbox_miny = miny - CHK_BOUND_MARGIN;
    *bbox_maxx = maxx + CHK_BOUND_MARGIN;
    *bbox_maxy = maxy + CHK_BOUND_MARGIN;
}

static unsigned int CHK_TriShade(const CHK_TRI *t, int32_t s, int32_t c)
{
    int32_t nx1;
    int32_t ny1;
    int32_t nz1;
    int32_t ny2;
    int32_t nz2;
    int32_t dot;

    nx1 = ((((int32_t)t->nx) * c) + (((int32_t)t->nz) * s)) >> 12;
    nz1 = (((-(int32_t)t->nx) * s) + (((int32_t)t->nz) * c)) >> 12;
    ny1 = (int32_t)t->ny;

    ny2 = ((ny1 * CHK_TILT_COS_Q12) - (nz1 * CHK_TILT_SIN_Q12)) >> 12;
    nz2 = ((ny1 * CHK_TILT_SIN_Q12) + (nz1 * CHK_TILT_COS_Q12)) >> 12;

    dot = (nx1 * CHK_LIGHT_X_Q12) + (ny2 * CHK_LIGHT_Y_Q12) + (nz2 * CHK_LIGHT_Z_Q12);
    if(dot < 0) dot = 0;

    return 72u + (unsigned int)((dot * 183l) / (127l * 4096l));
}

static void CHK_Plot(int x, int y, uint16_t color)
{
    if((x >= 0) && (x < (int)CHK_SCREEN_W) && (y >= 0) && (y < (int)CHK_SCREEN_H))
    {
        g_chk_frame[((unsigned int)y * CHK_SCREEN_W) + (unsigned int)x] = color;
    }
}

static void CHK_DrawLine(int x0, int y0, int x1, int y1, uint16_t color)
{
    int dx;
    int dy;
    int sx;
    int sy;
    int err;
    int e2;

    dx = CHK_AbsInt(x1 - x0);
    sx = (x0 < x1) ? 1 : -1;
    dy = -CHK_AbsInt(y1 - y0);
    sy = (y0 < y1) ? 1 : -1;
    err = dx + dy;

    while(1)
    {
        CHK_Plot(x0, y0, color);
        if((x0 == x1) && (y0 == y1))
        {
            break;
        }
        e2 = err << 1;
        if(e2 >= dy)
        {
            err += dy;
            x0 += sx;
        }
        if(e2 <= dx)
        {
            err += dx;
            y0 += sy;
        }
    }
}


static void CHK_RasterizeTri(const CHK_TRI *t, int32_t s, int32_t c)
{
    int x0, y0, x1, y1, x2, y2;
    int minx, miny, maxx, maxy;
    int area2, signv;
    int x, y;
    int A01, B01, A12, B12, A20, B20;
    int w0_row, w1_row, w2_row;
    int inv_area_q16;
    int z0, z1, z2;
    int u0, u1, u2, v0, v1, v2;
    unsigned int idx;
    unsigned int shade;

    x0 = (int)g_chk_sx[t->i0]; y0 = (int)g_chk_sy[t->i0];
    x1 = (int)g_chk_sx[t->i1]; y1 = (int)g_chk_sy[t->i1];
    x2 = (int)g_chk_sx[t->i2]; y2 = (int)g_chk_sy[t->i2];

    area2 = ((x1 - x0) * (y2 - y0)) - ((y1 - y0) * (x2 - x0));
    if(area2 == 0) return;
    if((area2 > -2) && (area2 < 2)) return;


    minx = x0; if(x1 < minx) minx = x1; if(x2 < minx) minx = x2;
    maxx = x0; if(x1 > maxx) maxx = x1; if(x2 > maxx) maxx = x2;
    miny = y0; if(y1 < miny) miny = y1; if(y2 < miny) miny = y2;
    maxy = y0; if(y1 > maxy) maxy = y1; if(y2 > maxy) maxy = y2;

    if((maxx < 0) || (maxy < 0) || (minx >= (int)CHK_SCREEN_W) || (miny >= (int)CHK_SCREEN_H)) return;
    if(minx < 0) minx = 0;
    if(miny < 0) miny = 0;
    if(maxx >= (int)CHK_SCREEN_W) maxx = (int)CHK_SCREEN_W - 1;
    if(maxy >= (int)CHK_SCREEN_H) maxy = (int)CHK_SCREEN_H - 1;

    shade = CHK_TriShade(t, s, c);
    if(shade > 255u) shade = 255u;

    signv = (area2 < 0) ? -1 : 1;
    inv_area_q16 = (1 << 16) / ((area2 < 0) ? -area2 : area2);

    A12 = y1 - y2; B12 = x2 - x1;
    A20 = y2 - y0; B20 = x0 - x2;
    A01 = y0 - y1; B01 = x1 - x0;

    w0_row = (A12 * (minx - x2) + B12 * (miny - y2)) * signv;
    w1_row = (A20 * (minx - x0) + B20 * (miny - y0)) * signv;
    w2_row = (A01 * (minx - x1) + B01 * (miny - y1)) * signv;

    z0 = (int)g_chk_sz[t->i0];
    z1 = (int)g_chk_sz[t->i1];
    z2 = (int)g_chk_sz[t->i2];
    u0 = (int)g_chk_vertices[t->i0].u;
    u1 = (int)g_chk_vertices[t->i1].u;
    u2 = (int)g_chk_vertices[t->i2].u;
    v0 = (int)g_chk_vertices[t->i0].v;
    v1 = (int)g_chk_vertices[t->i1].v;
    v2 = (int)g_chk_vertices[t->i2].v;

    for(y = miny; y <= maxy; y++)
    {
        int w0 = w0_row;
        int w1 = w1_row;
        int w2 = w2_row;
        idx = (unsigned int)y * CHK_SCREEN_W + (unsigned int)minx;

        for(x = minx; x <= maxx; x++)
        {
            if((w0 >= 0) && (w1 >= 0) && (w2 >= 0))
            {
                int l0 = w0 * inv_area_q16;
                int l1 = w1 * inv_area_q16;
                int l2 = (1 << 16) - l0 - l1;
                uint16_t zq = (uint16_t)((l0 * z0 + l1 * z1 + l2 * z2) >> 16);
                if(zq < g_chk_zbuf[idx])
                {
                    int tu = (l0 * u0 + l1 * u1 + l2 * u2) >> 16;
                    int tv = (l0 * v0 + l1 * v1 + l2 * v2) >> 16;
                    uint16_t texel;
                    if(tu < 0) tu = 0; if(tv < 0) tv = 0;
                    if(tu >= (int)CHK_TEX_W) tu = (int)CHK_TEX_W - 1;
                    if(tv >= (int)CHK_TEX_H) tv = (int)CHK_TEX_H - 1;
                    texel = g_chk_texture565[((unsigned int)tv * CHK_TEX_W) + (unsigned int)tu];
                    g_chk_frame[idx] = CHK_Shade565(texel, shade);
                    g_chk_zbuf[idx] = zq;
                }
            }
            idx++;
            w0 += A12 * signv;
            w1 += A20 * signv;
            w2 += A01 * signv;
        }
        w0_row += B12 * signv;
        w1_row += B20 * signv;
        w2_row += B01 * signv;
    }
}

static void CHK_RenderTextured(uint8_t ang, uint8_t walk_mode)
{
    unsigned int i;
    int32_t s;
    int32_t c;

    g_chk_render_walk_mode = walk_mode;
    s = g_chk_sin_q12[ang];
    c = g_chk_sin_q12[(uint8_t)(ang + 64u)];

    for(i = 0u; i < CHK_TRI_COUNT; i++)
    {
        CHK_RasterizeTri(&g_chk_tris[i], s, c);
    }
}

static void CHK_RenderWireframe(uint8_t ang)
{
    unsigned int i;
    int32_t s;
    int32_t c;
    uint16_t color;

    s = g_chk_sin_q12[ang];
    c = g_chk_sin_q12[(uint8_t)(ang + 64u)];

    for(i = 0u; i < CHK_TRI_COUNT; i++)
    {
        const CHK_TRI *t;
        int x0;
        int y0;
        int x1;
        int y1;
        int x2;
        int y2;
        int area2;
        unsigned int shade;

        t = &g_chk_tris[i];
        x0 = (int)g_chk_sx[t->i0];
        y0 = (int)g_chk_sy[t->i0];
        x1 = (int)g_chk_sx[t->i1];
        y1 = (int)g_chk_sy[t->i1];
        x2 = (int)g_chk_sx[t->i2];
        y2 = (int)g_chk_sy[t->i2];

        area2 = ((x1 - x0) * (y2 - y0)) - ((y1 - y0) * (x2 - x0));
        if(area2 >= 0)
        {
            continue;
        }

        shade = CHK_TriShade(t, s, c);
        color = CHK_Shade565(0xFFFFu, 48u + (shade >> 1));

        CHK_DrawLine(x0, y0, x1, y1, color);
        CHK_DrawLine(x1, y1, x2, y2, color);
        CHK_DrawLine(x2, y2, x0, y0, color);
    }
}

static void CHK_PresentRect(int minx, int miny, int maxx, int maxy)
{
    int x;
    int y;
    unsigned int idx;

    if(minx < 0) minx = 0;
    if(miny < 0) miny = 0;
    if(maxx >= (int)CHK_SCREEN_W) maxx = (int)CHK_SCREEN_W - 1;
    if(maxy >= (int)CHK_SCREEN_H) maxy = (int)CHK_SCREEN_H - 1;
    if((minx > maxx) || (miny > maxy))
    {
        return;
    }

    UI_SetWindow((unsigned int)minx, (unsigned int)miny, (unsigned int)maxx, (unsigned int)maxy);
    for(y = miny; y <= maxy; y++)
    {
        idx = ((unsigned int)y * CHK_SCREEN_W) + (unsigned int)minx;
        for(x = minx; x <= maxx; x++)
        {
            Write_Data(g_chk_frame[idx]);
            idx++;
        }
    }
}

static void ChickenDemo_Run(void)
{
    uint16_t frame;
    uint8_t prev_valid;
    int prev_minx;
    int prev_miny;
    int prev_maxx;
    int prev_maxy;

    UI_FillScreen(Black);
    UI_DrawCenteredMessage((const unsigned char *)"CHICKEN DEMO", 70u, Black, White);
    UI_DrawCenteredMessage((const unsigned char *)"1: WIREFRAME ROTATION", 96u, Black, White);
    UI_DrawCenteredMessage((const unsigned char *)"2: TEXTURED ROTATION", 122u, Black, White);
    UI_DrawCenteredMessage((const unsigned char *)"3: WALKING IN CIRCLES", 148u, Black, White);
    UI_DrawCenteredMessage((const unsigned char *)"LOADING...", 182u, Black, White);
    Delay_ms(800);

    CHK_ClearFull();
    UI_FillScreen(Black);

    frame = 0u;
    prev_valid = 0u;
    prev_minx = 0;
    prev_miny = 0;
    prev_maxx = 0;
    prev_maxy = 0;

    while(1)
    {
        uint8_t draw_ang;
        uint8_t step_ang;
        int32_t orbit_x;
        int32_t orbit_z;
        int32_t screen_dx;
        int32_t screen_dy;
        uint8_t walk_mode;
        int cur_minx;
        int cur_miny;
        int cur_maxx;
        int cur_maxy;
        int dirty_minx;
        int dirty_miny;
        int dirty_maxx;
        int dirty_maxy;

        draw_ang = (uint8_t)frame;
        step_ang = (uint8_t)(frame * CHK_WALK_STEP_RATE);
        orbit_x = 0;
        orbit_z = 0;
        screen_dx = 0;
        screen_dy = 0;
        walk_mode = 0u;

        if(frame < CHK_PHASE_FRAMES)
        {
            draw_ang = (uint8_t)frame;
        }
        else if(frame < (uint16_t)(CHK_PHASE_FRAMES * 2u))
        {
            draw_ang = (uint8_t)(frame - CHK_PHASE_FRAMES);
        }
        else
        {
            uint8_t orbit_ang;
            int32_t sx;
            int32_t sz;
            int32_t scrx;
            int32_t scry;

            orbit_ang = (uint8_t)(frame - (uint16_t)(CHK_PHASE_FRAMES * 2u));
            draw_ang = (uint8_t)(orbit_ang + 64u);
            step_ang = (uint8_t)(orbit_ang * (CHK_WALK_STEP_RATE - 1u));
            walk_mode = 1u;

            sx = g_chk_sin_q12[(uint8_t)(orbit_ang + 64u)];
            sz = g_chk_sin_q12[orbit_ang];
            scrx = g_chk_sin_q12[(uint8_t)(orbit_ang + 64u)];
            scry = g_chk_sin_q12[orbit_ang];

            orbit_x = (sx * CHK_WALK_WORLD_RX) >> 12;
            orbit_z = (sz * CHK_WALK_WORLD_RZ) >> 12;
            screen_dx = (scrx * CHK_WALK_SCREEN_RX) >> 12;
            screen_dy = (scry * CHK_WALK_SCREEN_RY) >> 12;

        }

        CHK_TransformProject(draw_ang, walk_mode, step_ang, orbit_x, orbit_z, screen_dx, screen_dy,
                             &cur_minx, &cur_miny, &cur_maxx, &cur_maxy);
        if(walk_mode != 0u)
        {
            CHK_ClearFull();
            dirty_minx = 0;
            dirty_miny = 0;
            dirty_maxx = (int)CHK_SCREEN_W - 1;
            dirty_maxy = (int)CHK_SCREEN_H - 1;
        }
        else
        {
            dirty_minx = cur_minx;
            dirty_miny = cur_miny;
            dirty_maxx = cur_maxx;
            dirty_maxy = cur_maxy;

            if(prev_valid != 0u)
            {
                if(prev_minx < dirty_minx) dirty_minx = prev_minx;
                if(prev_miny < dirty_miny) dirty_miny = prev_miny;
                if(prev_maxx > dirty_maxx) dirty_maxx = prev_maxx;
                if(prev_maxy > dirty_maxy) dirty_maxy = prev_maxy;
            }

            CHK_ClearRect(dirty_minx, dirty_miny, dirty_maxx, dirty_maxy);
        }
        /* shadow disabled for speed */

        if(frame < CHK_PHASE_FRAMES)
        {
            CHK_RenderWireframe(draw_ang);
        }
        else
        {
            CHK_RenderTextured(draw_ang, walk_mode);
        }

        CHK_PresentRect(dirty_minx, dirty_miny, dirty_maxx, dirty_maxy);

        prev_minx = cur_minx;
        prev_miny = cur_miny;
        prev_maxx = cur_maxx;
        prev_maxy = cur_maxy;
        prev_valid = 1u;

        frame++;
        if(frame == 0u)
        {
            frame = (uint16_t)(CHK_PHASE_FRAMES * 2u);
        }
    }
}

#endif
