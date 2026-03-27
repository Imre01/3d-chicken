#ifndef __CHICKEN_DEMO_H__
#define __CHICKEN_DEMO_H__

#define CHD_SCREEN_W            UI_LCD_W
#define CHD_SCREEN_H            UI_LCD_H

#define CHD_VIEW_H              196u
#define CHD_BTN_BAR_Y           198u
#define CHD_BTN_H               34u
#define CHD_BTN_W               92u
#define CHD_BTN_GAP             14u
#define CHD_LEFT_X              8u
#define CHD_RIGHT_X             (CHD_LEFT_X + CHD_BTN_W + CHD_BTN_GAP)
#define CHD_MODE_X              (CHD_RIGHT_X + CHD_BTN_W + CHD_BTN_GAP)

#define CHD_BG_FOOT             0x0000u
#define CHD_BLUE_DARK           0x0211u
#define CHD_BLUE                0x041Fu
#define CHD_BLUE_MID            0x04DFu
#define CHD_BLUE_BRT            0x7DFFu
#define CHD_BLUE_GLOW           0x2C9Fu
#define CHD_SHADOW              0x1082u
#define CHD_Z_CLEAR             0xFFFFu

#define CHD_MAX_VERTS           3600u
#define CHD_MAX_TRIS            5200u

#define CHD_FOCAL               430
#define CHD_Z_BASE              500
#define CHD_CENTER_X            160
#define CHD_CENTER_Y            118

#define CHD_TILT_COS_Q10        994
#define CHD_TILT_SIN_Q10        (-180)

#define CHD_COL_BODY            0xFD75u
#define CHD_COL_CHEST           0xFE99u
#define CHD_COL_WING            0xCC2Au
#define CHD_COL_NECK            0xCB84u
#define CHD_COL_HEAD            0xE46Au
#define CHD_COL_COMB            0xD8C6u
#define CHD_COL_BEAK            0xF6C8u
#define CHD_COL_LEG             0xDE34u
#define CHD_COL_TAIL            0x5A09u
#define CHD_COL_EYE             0x0000u
#define CHD_MAT_BODY            1u
#define CHD_MAT_CHEST           2u
#define CHD_MAT_WING            3u
#define CHD_MAT_NECK            4u
#define CHD_MAT_HEAD            5u
#define CHD_MAT_COMB            6u
#define CHD_MAT_BEAK            7u
#define CHD_MAT_LEG             8u
#define CHD_MAT_TAIL            9u
#define CHD_MAT_EYE             10u

typedef struct
{
    short x;
    short y;
    short z;
} CHD_VERTEX;

typedef struct
{
    unsigned short i0;
    unsigned short i1;
    unsigned short i2;
    unsigned short color;
} CHD_TRI;

static const short g_chd_sin_q10[256] = {
    0, 25, 50, 75, 100, 125, 150, 175, 200, 224, 249, 273, 297, 321, 345, 369,
    392, 415, 438, 460, 483, 505, 526, 548, 569, 590, 610, 630, 650, 669, 688, 706,
    724, 742, 759, 775, 792, 807, 822, 837, 851, 865, 878, 891, 903, 915, 926, 936,
    946, 955, 964, 972, 980, 987, 993, 999, 1004, 1009, 1013, 1016, 1019, 1021, 1023, 1024,
    1024, 1024, 1023, 1021, 1019, 1016, 1013, 1009, 1004, 999, 993, 987, 980, 972, 964, 955,
    946, 936, 926, 915, 903, 891, 878, 865, 851, 837, 822, 807, 792, 775, 759, 742,
    724, 706, 688, 669, 650, 630, 610, 590, 569, 548, 526, 505, 483, 460, 438, 415,
    392, 369, 345, 321, 297, 273, 249, 224, 200, 175, 150, 125, 100, 75, 50, 25,
    0, -25, -50, -75, -100, -125, -150, -175, -200, -224, -249, -273, -297, -321, -345, -369,
    -392, -415, -438, -460, -483, -505, -526, -548, -569, -590, -610, -630, -650, -669, -688, -706,
    -724, -742, -759, -775, -792, -807, -822, -837, -851, -865, -878, -891, -903, -915, -926, -936,
    -946, -955, -964, -972, -980, -987, -993, -999, -1004, -1009, -1013, -1016, -1019, -1021, -1023, -1024,
    -1024, -1024, -1023, -1021, -1019, -1016, -1013, -1009, -1004, -999, -993, -987, -980, -972, -964, -955,
    -946, -936, -926, -915, -903, -891, -878, -865, -851, -837, -822, -807, -792, -775, -759, -742,
    -724, -706, -688, -669, -650, -630, -610, -590, -569, -548, -526, -505, -483, -460, -438, -415,
    -392, -369, -345, -321, -297, -273, -249, -224, -200, -175, -150, -125, -100, -75, -50, -25,
};

static CHD_VERTEX g_chd_vertices[CHD_MAX_VERTS];
static CHD_TRI g_chd_tris[CHD_MAX_TRIS];
static short g_chd_sx[CHD_MAX_VERTS];
static short g_chd_sy[CHD_MAX_VERTS];
static short g_chd_rx[CHD_MAX_VERTS];
static short g_chd_ry[CHD_MAX_VERTS];
static short g_chd_rz[CHD_MAX_VERTS];
static unsigned short g_chd_vert_count = 0u;
static unsigned short g_chd_tri_count = 0u;
static unsigned char g_chd_ready = 0u;

static unsigned short __attribute__((aligned(16))) g_chd_backbuf[CHD_SCREEN_W * CHD_SCREEN_H];
static unsigned short __attribute__((aligned(16))) g_chd_zbuf[CHD_SCREEN_W * CHD_VIEW_H];

static int CHD_AbsI(int v)
{
    return (v < 0) ? -v : v;
}

static unsigned int CHD_TextWidth(const unsigned char *txt)
{
    unsigned int w = 0u;
    while(*txt != 0u)
    {
        if((*txt >= 32u) && (*txt <= 126u))
        {
            w += (unsigned int)UI_CharWidth((unsigned int)(*txt - 32u), Times_New_Roman16x16) + 1u;
        }
        txt++;
    }
    return w;
}

static unsigned short CHD_Shade565(unsigned short c,unsigned int shade_q8)
{
    unsigned int r;
    unsigned int g;
    unsigned int b;
    r = ((((unsigned int)c >> 11) & 31u) * shade_q8) >> 8;
    g = ((((unsigned int)c >> 5) & 63u) * shade_q8) >> 8;
    b = (((unsigned int)c & 31u) * shade_q8) >> 8;
    if(r > 31u) r = 31u;
    if(g > 63u) g = 63u;
    if(b > 31u) b = 31u;
    return (unsigned short)((r << 11) | (g << 5) | b);
}

static unsigned short CHD_Blend565(unsigned short a,unsigned short b,unsigned int t_q8)
{
    unsigned int ar;
    unsigned int ag;
    unsigned int ab;
    unsigned int br;
    unsigned int bg;
    unsigned int bb;
    unsigned int r;
    unsigned int g;
    unsigned int bl;

    if(t_q8 > 255u) t_q8 = 255u;
    ar = ((unsigned int)a >> 11) & 31u;
    ag = ((unsigned int)a >> 5) & 63u;
    ab = (unsigned int)a & 31u;
    br = ((unsigned int)b >> 11) & 31u;
    bg = ((unsigned int)b >> 5) & 63u;
    bb = (unsigned int)b & 31u;

    r = ((ar * (256u - t_q8)) + (br * t_q8)) >> 8;
    g = ((ag * (256u - t_q8)) + (bg * t_q8)) >> 8;
    bl = ((ab * (256u - t_q8)) + (bb * t_q8)) >> 8;
    if(r > 31u) r = 31u;
    if(g > 63u) g = 63u;
    if(bl > 31u) bl = 31u;
    return (unsigned short)((r << 11) | (g << 5) | bl);
}

static unsigned short CHD_SampleMaterial(unsigned char mat,int ox,int oy,int oz)
{
    unsigned short c;
    unsigned int u;
    unsigned int v;
    unsigned int f;

    switch(mat)
    {
        default:
        case CHD_MAT_BODY:
            c = CHD_COL_BODY;
            if(oy > 28) c = CHD_Blend565(c, 0xE2C8u, 56u);
            if(ox > 24) c = CHD_Blend565(c, CHD_COL_CHEST, 34u);
            u = (unsigned int)(((ox * 3 + oz * 5 + 4096) >> 2));
            v = (unsigned int)(((oy * 5 - oz * 2 + 4096) >> 2));
            f = u & 15u;
            if(f > 7u) f = 15u - f;
            if((v & 15u) < (2u + (f >> 1))) c = CHD_Blend565(c, White, 70u);
            else if((((u >> 2) + v) & 7u) == 0u) c = CHD_Shade565(c, 210u);
            break;

        case CHD_MAT_CHEST:
            c = CHD_COL_CHEST;
            u = (unsigned int)(((ox * 2 - oy + oz * 3 + 4096) >> 2));
            v = (unsigned int)(((oy * 4 + 4096) >> 2));
            if((u & 15u) < 3u) c = CHD_Blend565(c, White, 56u);
            if((v & 31u) > 21u) c = CHD_Shade565(c, 228u);
            if(ox > 50) c = CHD_Blend565(c, White, 26u);
            break;

        case CHD_MAT_WING:
            c = CHD_COL_WING;
            u = (unsigned int)(((ox * 5 + oy + 4096) >> 2));
            v = (unsigned int)(((oz * 6 + 4096) >> 2));
            if((((u + (v >> 1)) & 15u) < 3u) || ((v & 31u) > 25u)) c = CHD_Shade565(c, 188u);
            if(((u + v) & 31u) < 4u) c = CHD_Blend565(c, CHD_COL_BODY, 48u);
            break;

        case CHD_MAT_NECK:
            c = CHD_COL_NECK;
            u = (unsigned int)(((oy * 7 + oz * 3 + 4096) >> 2));
            if((u & 15u) < 4u) c = CHD_Blend565(c, White, 40u);
            if((((unsigned int)(ox + oy + 4096) >> 2) & 7u) == 0u) c = CHD_Shade565(c, 218u);
            break;

        case CHD_MAT_HEAD:
            c = CHD_COL_HEAD;
            u = (unsigned int)(((ox * 3 + oy * 2 + oz * 2 + 4096) >> 2));
            if((u & 31u) < 4u) c = CHD_Blend565(c, White, 28u);
            if(oy > 110) c = CHD_Blend565(c, CHD_COL_COMB, 24u);
            break;

        case CHD_MAT_COMB:
            c = CHD_COL_COMB;
            u = (unsigned int)(((ox * 5 + oy * 7 + oz * 3 + 4096) >> 2));
            if((u & 15u) < 3u) c = CHD_Blend565(c, White, 38u);
            else if((u & 15u) > 11u) c = CHD_Shade565(c, 210u);
            break;

        case CHD_MAT_BEAK:
            c = CHD_COL_BEAK;
            if(ox > 132) c = CHD_Blend565(c, White, 42u);
            if(oy < 96) c = CHD_Shade565(c, 224u);
            if(oz > 0) c = CHD_Blend565(c, 0xE5A0u, 18u);
            break;

        case CHD_MAT_LEG:
            c = CHD_COL_LEG;
            u = (unsigned int)(((oy * 9 + 4096) >> 1));
            if((u & 31u) < 4u) c = CHD_Shade565(c, 188u);
            if((u & 31u) > 25u) c = CHD_Blend565(c, White, 22u);
            break;

        case CHD_MAT_TAIL:
            c = CHD_COL_TAIL;
            u = (unsigned int)(((ox * 2 - oy * 4 + oz * 5 + 4096) >> 2));
            if((u & 31u) < 4u) c = CHD_Blend565(c, CHD_BLUE_BRT, 32u);
            if((u & 15u) > 11u) c = CHD_Shade565(c, 176u);
            break;

        case CHD_MAT_EYE:
            c = Black;
            if((oz > -1) && (oz < 2)) c = CHD_Blend565(c, White, 48u);
            break;
    }

    return c;
}

static void CHD_ClearFrame(unsigned short color)
{
    unsigned long i;
    for(i = 0ul; i < (unsigned long)(CHD_SCREEN_W * CHD_SCREEN_H); i++)
    {
        g_chd_backbuf[i] = color;
    }
}

static void CHD_ClearZ(void)
{
    unsigned long i;
    for(i = 0ul; i < (unsigned long)(CHD_SCREEN_W * CHD_VIEW_H); i++)
    {
        g_chd_zbuf[i] = CHD_Z_CLEAR;
    }
}

static void CHD_Pixel(int x,int y,unsigned short color)
{
    if((x < 0) || (y < 0) || (x >= (int)CHD_SCREEN_W) || (y >= (int)CHD_SCREEN_H))
    {
        return;
    }
    g_chd_backbuf[(unsigned int)y * CHD_SCREEN_W + (unsigned int)x] = color;
}

static void CHD_HLineI(int x,int y,int w,unsigned short color)
{
    int i;
    if((y < 0) || (y >= (int)CHD_SCREEN_H) || (w <= 0)) return;
    if(x < 0)
    {
        w += x;
        x = 0;
    }
    if((x + w) > (int)CHD_SCREEN_W) w = (int)CHD_SCREEN_W - x;
    if(w <= 0) return;

    for(i = 0; i < w; i++)
    {
        g_chd_backbuf[(unsigned int)y * CHD_SCREEN_W + (unsigned int)(x + i)] = color;
    }
}

static void CHD_FillRectI(int x,int y,int w,int h,unsigned short color)
{
    int yy;
    if((w <= 0) || (h <= 0)) return;
    if((x >= (int)CHD_SCREEN_W) || (y >= (int)CHD_SCREEN_H)) return;
    if((x + w) <= 0 || (y + h) <= 0) return;
    if(x < 0) { w += x; x = 0; }
    if(y < 0) { h += y; y = 0; }
    if((x + w) > (int)CHD_SCREEN_W) w = (int)CHD_SCREEN_W - x;
    if((y + h) > (int)CHD_SCREEN_H) h = (int)CHD_SCREEN_H - y;
    for(yy = 0; yy < h; yy++)
    {
        CHD_HLineI(x, y + yy, w, color);
    }
}

static void CHD_DrawLine(int x0,int y0,int x1,int y1,unsigned short color)
{
    int dx;
    int sx;
    int dy;
    int sy;
    int err;
    int e2;

    dx = (x1 >= x0) ? (x1 - x0) : (x0 - x1);
    sx = (x0 < x1) ? 1 : -1;
    dy = (y1 >= y0) ? (y0 - y1) : (y1 - y0);
    sy = (y0 < y1) ? 1 : -1;
    err = dx + dy;

    while(1)
    {
        CHD_Pixel(x0, y0, color);
        if((x0 == x1) && (y0 == y1)) break;
        e2 = err << 1;
        if(e2 >= dy) { err += dy; x0 += sx; }
        if(e2 <= dx) { err += dx; y0 += sy; }
    }
}

static void CHD_DrawFrameI(int x,int y,int w,int h,unsigned short color)
{
    CHD_HLineI(x, y, w, color);
    CHD_HLineI(x, y + h - 1, w, color);
    CHD_FillRectI(x, y, 1, h, color);
    CHD_FillRectI(x + w - 1, y, 1, h, color);
}

static void CHD_DrawCharBuf(unsigned int character,unsigned int x,unsigned int y,unsigned int bg,unsigned int fg,unsigned int spacing,const unsigned short *font)
{
    unsigned int counter;
    unsigned int bit;
    unsigned int ii;
    unsigned int row;
    unsigned int start;
    unsigned int char_height;
    unsigned int char_width;
    unsigned int data;
    unsigned int lowbyte;
    unsigned int highbyte;
    unsigned int low1;
    unsigned int high1;
    unsigned int bytewidth;
    unsigned int sp;

    low1 = 0u;
    high1 = 0u;
    char_height = font[6u];
    char_width = font[8u + (character * 4u)];
    bytewidth = (char_width / 8u);
    if((char_width % 8u) != 0u)
    {
        bytewidth++;
    }

    lowbyte = font[9u + (character * 4u)];
    highbyte = font[10u + (character * 4u)];
    high1 = ((highbyte << 8u) & 0xFF00u);
    low1 = (lowbyte & 0x00FFu);
    start = (low1 | high1);

    for(row = 0u; row < char_height; row++)
    {
        counter = 0u;
        for(ii = 0u; ii < bytewidth; ii++)
        {
            data = font[start++];
            for(bit = 0u; bit < 8u; bit++)
            {
                if(counter >= char_width) break;
                if(((data >> bit) & 0x01u) == 0u) CHD_Pixel((int)(x + counter), (int)(y + row), (unsigned short)bg);
                else CHD_Pixel((int)(x + counter), (int)(y + row), (unsigned short)fg);
                counter++;
            }
        }
        for(sp = 0u; sp < spacing; sp++)
        {
            CHD_Pixel((int)(x + counter + sp), (int)(y + row), (unsigned short)bg);
        }
    }
}

static void CHD_TextBuf(const unsigned char *txt,unsigned int x,unsigned int y,unsigned int spacing,unsigned int bg,unsigned int fg)
{
    unsigned int pos = 0u;
    unsigned char width;

    while(*txt != 0u)
    {
        if((*txt >= 32u) && (*txt <= 126u))
        {
            CHD_DrawCharBuf((unsigned int)(*txt - 32u), x + pos, y, bg, fg, 1u, Times_New_Roman16x16);
            width = UI_CharWidth((unsigned int)(*txt - 32u), Times_New_Roman16x16);
            pos = pos + (unsigned int)width + spacing;
        }
        txt++;
    }
}

static void CHD_FlushFrame(void)
{
    unsigned int y;
    int x;
    UI_SetWindow(0u, 0u, CHD_SCREEN_W - 1u, CHD_SCREEN_H - 1u);
    for(y = 0u; y < CHD_SCREEN_H; y++)
    {
        for(x = (int)CHD_SCREEN_W - 1; x >= 0; x--)
        {
            Write_Data(g_chd_backbuf[y * CHD_SCREEN_W + (unsigned int)x]);
        }
    }
}

static unsigned short CHD_AddVertex(int x,int y,int z)
{
    if(g_chd_vert_count >= CHD_MAX_VERTS)
    {
        return 0xFFFFu;
    }
    g_chd_vertices[g_chd_vert_count].x = (short)x;
    g_chd_vertices[g_chd_vert_count].y = (short)y;
    g_chd_vertices[g_chd_vert_count].z = (short)z;
    g_chd_vert_count++;
    return (unsigned short)(g_chd_vert_count - 1u);
}

static void CHD_AddTri(unsigned short i0,unsigned short i1,unsigned short i2,unsigned char material)
{
    int ox;
    int oy;
    int oz;
    if((i0 == 0xFFFFu) || (i1 == 0xFFFFu) || (i2 == 0xFFFFu)) return;
    if(g_chd_tri_count >= CHD_MAX_TRIS) return;
    ox = ((int)g_chd_vertices[i0].x + (int)g_chd_vertices[i1].x + (int)g_chd_vertices[i2].x) / 3;
    oy = ((int)g_chd_vertices[i0].y + (int)g_chd_vertices[i1].y + (int)g_chd_vertices[i2].y) / 3;
    oz = ((int)g_chd_vertices[i0].z + (int)g_chd_vertices[i1].z + (int)g_chd_vertices[i2].z) / 3;
    g_chd_tris[g_chd_tri_count].i0 = i0;
    g_chd_tris[g_chd_tri_count].i1 = i1;
    g_chd_tris[g_chd_tri_count].i2 = i2;
    g_chd_tris[g_chd_tri_count].color = CHD_SampleMaterial(material, ox, oy, oz);
    g_chd_tri_count++;
}

static void CHD_LocalRotate(int x,int y,int z,unsigned char yaw,unsigned char pitch,unsigned char roll,int *xo,int *yo,int *zo)
{
    int sy;
    int cy;
    int sp;
    int cp;
    int sr;
    int cr;
    int x1;
    int y1;
    int z1;
    int x2;
    int y2;
    int z2;

    sy = g_chd_sin_q10[yaw];
    cy = g_chd_sin_q10[(unsigned char)(yaw + 64u)];
    sp = g_chd_sin_q10[pitch];
    cp = g_chd_sin_q10[(unsigned char)(pitch + 64u)];
    sr = g_chd_sin_q10[roll];
    cr = g_chd_sin_q10[(unsigned char)(roll + 64u)];

    x1 = (int)(((long)x * (long)cy + (long)z * (long)sy) >> 10);
    z1 = (int)(((long)z * (long)cy - (long)x * (long)sy) >> 10);
    y1 = y;

    x2 = (int)(((long)x1 * (long)cp - (long)y1 * (long)sp) >> 10);
    y2 = (int)(((long)y1 * (long)cp + (long)x1 * (long)sp) >> 10);
    z2 = z1;

    *xo = x2;
    *yo = (int)(((long)y2 * (long)cr - (long)z2 * (long)sr) >> 10);
    *zo = (int)(((long)z2 * (long)cr + (long)y2 * (long)sr) >> 10);
}

static void CHD_AddEllipsoidRot(int cx,int cy,int cz,int rx,int ry,int rz,unsigned int stacks,unsigned int slices,unsigned char material,unsigned char yaw,unsigned char pitch,unsigned char roll)
{
    unsigned int i;
    unsigned int j;
    unsigned short base;
    int lat;
    int sv;
    int cv;
    int lon;
    int cs;
    int ss;
    int lx;
    int ly;
    int lz;
    int ox;
    int oy;
    int oz;
    unsigned short v0;
    unsigned short v1;
    unsigned short v2;
    unsigned short v3;
    unsigned int j2;

    base = g_chd_vert_count;
    for(i = 0u; i <= stacks; i++)
    {
        lat = -64 + (int)((i * 128u) / stacks);
        sv = g_chd_sin_q10[(unsigned char)lat];
        cv = g_chd_sin_q10[(unsigned char)(lat + 64)];
        for(j = 0u; j < slices; j++)
        {
            lon = (int)((j * 256u) / slices);
            cs = g_chd_sin_q10[(unsigned char)(lon + 64)];
            ss = g_chd_sin_q10[(unsigned char)lon];
            lx = (int)(((long)rx * (long)cv * (long)cs) >> 20);
            ly = (int)(((long)ry * (long)sv) >> 10);
            lz = (int)(((long)rz * (long)cv * (long)ss) >> 20);
            CHD_LocalRotate(lx, ly, lz, yaw, pitch, roll, &ox, &oy, &oz);
            CHD_AddVertex(cx + ox, cy + oy, cz + oz);
        }
    }

    for(i = 0u; i < stacks; i++)
    {
        for(j = 0u; j < slices; j++)
        {
            j2 = (j + 1u) % slices;
            v0 = (unsigned short)(base + i * slices + j);
            v1 = (unsigned short)(base + (i + 1u) * slices + j);
            v2 = (unsigned short)(base + (i + 1u) * slices + j2);
            v3 = (unsigned short)(base + i * slices + j2);
            CHD_AddTri(v0, v1, v2, material);
            CHD_AddTri(v0, v2, v3, material);
        }
    }
}

static void CHD_AddCylinderRot(int cx,int cy,int cz,int length,int r0y,int r0z,int r1y,int r1z,unsigned int slices,unsigned char material,unsigned char yaw,unsigned char pitch,unsigned char roll)
{
    unsigned int ring;
    unsigned int j;
    unsigned short base;
    int lon;
    int cs;
    int ss;
    int ly;
    int lz;
    int lx;
    int ox;
    int oy;
    int oz;
    unsigned short v0;
    unsigned short v1;
    unsigned short v2;
    unsigned short v3;
    unsigned int j2;
    int ry;
    int rz;

    base = g_chd_vert_count;
    for(ring = 0u; ring < 2u; ring++)
    {
        lx = (ring == 0u) ? 0 : length;
        ry = (ring == 0u) ? r0y : r1y;
        rz = (ring == 0u) ? r0z : r1z;
        for(j = 0u; j < slices; j++)
        {
            lon = (int)((j * 256u) / slices);
            cs = g_chd_sin_q10[(unsigned char)(lon + 64)];
            ss = g_chd_sin_q10[(unsigned char)lon];
            ly = (int)(((long)ry * (long)cs) >> 10);
            lz = (int)(((long)rz * (long)ss) >> 10);
            CHD_LocalRotate(lx, ly, lz, yaw, pitch, roll, &ox, &oy, &oz);
            CHD_AddVertex(cx + ox, cy + oy, cz + oz);
        }
    }

    for(j = 0u; j < slices; j++)
    {
        j2 = (j + 1u) % slices;
        v0 = (unsigned short)(base + j);
        v1 = (unsigned short)(base + slices + j);
        v2 = (unsigned short)(base + slices + j2);
        v3 = (unsigned short)(base + j2);
        CHD_AddTri(v0, v1, v2, material);
        CHD_AddTri(v0, v2, v3, material);
    }
}

static void CHD_AddConeRot(int cx,int cy,int cz,int length,int ry,int rz,unsigned int slices,unsigned char material,unsigned char yaw,unsigned char pitch,unsigned char roll)
{
    unsigned int j;
    unsigned short base;
    unsigned short tip;
    unsigned short center;
    int lon;
    int cs;
    int ss;
    int ly;
    int lz;
    int ox;
    int oy;
    int oz;
    unsigned int j2;

    base = g_chd_vert_count;
    for(j = 0u; j < slices; j++)
    {
        lon = (int)((j * 256u) / slices);
        cs = g_chd_sin_q10[(unsigned char)(lon + 64)];
        ss = g_chd_sin_q10[(unsigned char)lon];
        ly = (int)(((long)ry * (long)cs) >> 10);
        lz = (int)(((long)rz * (long)ss) >> 10);
        CHD_LocalRotate(0, ly, lz, yaw, pitch, roll, &ox, &oy, &oz);
        CHD_AddVertex(cx + ox, cy + oy, cz + oz);
    }
    CHD_LocalRotate(length, 0, 0, yaw, pitch, roll, &ox, &oy, &oz);
    tip = CHD_AddVertex(cx + ox, cy + oy, cz + oz);
    CHD_LocalRotate(0, 0, 0, yaw, pitch, roll, &ox, &oy, &oz);
    center = CHD_AddVertex(cx + ox, cy + oy, cz + oz);

    for(j = 0u; j < slices; j++)
    {
        j2 = (j + 1u) % slices;
        CHD_AddTri((unsigned short)(base + j), (unsigned short)(base + j2), tip, material);
        CHD_AddTri((unsigned short)(base + j2), (unsigned short)(base + j), center, material);
    }
}

static void CHD_BuildMesh(void)
{
    if(g_chd_ready != 0u) return;

    g_chd_vert_count = 0u;
    g_chd_tri_count = 0u;

    CHD_AddEllipsoidRot(0,   18,  0, 94, 66, 62, 12u, 20u, CHD_MAT_BODY,  0u,   0u,   0u);
    CHD_AddEllipsoidRot(44,  20,  0, 60, 54, 50, 10u, 18u, CHD_MAT_CHEST, 0u,   0u,   0u);
    CHD_AddEllipsoidRot(-58, 28,  0, 50, 42, 44,  8u, 16u, CHD_MAT_BODY,  0u,   0u,   0u);
    CHD_AddEllipsoidRot(-10, -8,  0, 74, 38, 46,  8u, 16u, CHD_MAT_CHEST, 0u,   0u,   0u);

    CHD_AddEllipsoidRot(-12, 20, -56, 58, 34, 16,  8u, 16u, CHD_MAT_WING, 0u,  16u,   8u);
    CHD_AddEllipsoidRot(-12, 20,  56, 58, 34, 16,  8u, 16u, CHD_MAT_WING, 0u, 240u, 248u);
    CHD_AddEllipsoidRot(-30, 28, -72, 36, 20, 10,  6u, 12u, CHD_MAT_WING, 0u,  18u,  14u);
    CHD_AddEllipsoidRot(-30, 28,  72, 36, 20, 10,  6u, 12u, CHD_MAT_WING, 0u, 238u, 242u);

    CHD_AddCylinderRot(18,  44, 0, 30, 18, 16, 16, 14, 12u, CHD_MAT_NECK, 0u,  24u,   0u);
    CHD_AddCylinderRot(48,  70, 0, 26, 15, 13, 13, 12, 12u, CHD_MAT_NECK, 0u,  20u,   0u);
    CHD_AddCylinderRot(72,  90, 0, 20, 13, 12, 12, 11, 12u, CHD_MAT_NECK, 0u,  10u,   0u);
    CHD_AddEllipsoidRot(92, 100, 0, 20, 18, 17,  6u, 12u, CHD_MAT_NECK, 0u, 0u, 0u);

    CHD_AddEllipsoidRot(116, 106, 0, 36, 30, 28, 10u, 18u, CHD_MAT_HEAD, 0u, 0u, 0u);
    CHD_AddEllipsoidRot(124, 102,-14, 11, 12,  8,  5u, 10u, CHD_MAT_HEAD, 0u, 0u, 0u);
    CHD_AddEllipsoidRot(124, 102, 14, 11, 12,  8,  5u, 10u, CHD_MAT_HEAD, 0u, 0u, 0u);

    CHD_AddConeRot(146, 100, 0, 28, 10, 8, 12u, CHD_MAT_BEAK, 0u, 0u, 0u);
    CHD_AddConeRot(140,  94, 0, 18,  6, 6, 10u, CHD_MAT_BEAK, 0u, 246u, 0u);

    CHD_AddEllipsoidRot(104, 130,-10, 10, 12, 7, 4u, 8u, CHD_MAT_COMB, 0u, 0u, 0u);
    CHD_AddEllipsoidRot(116, 140, -4, 12, 14, 8, 4u, 8u, CHD_MAT_COMB, 0u, 0u, 0u);
    CHD_AddEllipsoidRot(130, 144,  0, 12, 15, 8, 4u, 8u, CHD_MAT_COMB, 0u, 0u, 0u);
    CHD_AddEllipsoidRot(143, 138,  4, 10, 13, 7, 4u, 8u, CHD_MAT_COMB, 0u, 0u, 0u);
    CHD_AddEllipsoidRot(151, 126, 10,  8, 10, 6, 4u, 8u, CHD_MAT_COMB, 0u, 0u, 0u);

    CHD_AddEllipsoidRot(132, 74,-10, 12, 20, 8, 4u, 8u, CHD_MAT_COMB, 0u, 0u, 0u);
    CHD_AddEllipsoidRot(132, 74, 10, 12, 20, 8, 4u, 8u, CHD_MAT_COMB, 0u, 0u, 0u);

    CHD_AddEllipsoidRot(-108, 90,-32, 60, 12,  8,  6u, 12u, CHD_MAT_TAIL, 132u, 34u, 0u);
    CHD_AddEllipsoidRot(-114,102,-18, 68, 12,  8,  6u, 12u, CHD_MAT_TAIL, 128u, 42u, 0u);
    CHD_AddEllipsoidRot(-118,110, -4, 74, 12,  8,  6u, 12u, CHD_MAT_TAIL, 126u, 48u, 0u);
    CHD_AddEllipsoidRot(-118,112, 10, 74, 12,  8,  6u, 12u, CHD_MAT_TAIL, 130u, 44u, 0u);
    CHD_AddEllipsoidRot(-112,100, 24, 66, 12,  8,  6u, 12u, CHD_MAT_TAIL, 134u, 36u, 0u);
    CHD_AddEllipsoidRot(-98,  84,  0, 56, 10,  8,  5u, 10u, CHD_MAT_TAIL, 128u, 24u, 0u);
    CHD_AddEllipsoidRot(-92,  72,  0, 44,  9,  7,  5u, 10u, CHD_MAT_TAIL, 128u, 12u, 0u);

    CHD_AddCylinderRot(18, -42,-18, 76, 6, 5, 5, 4, 10u, CHD_MAT_LEG, 0u, 192u, 0u);
    CHD_AddCylinderRot(46, -44, 18, 76, 6, 5, 5, 4, 10u, CHD_MAT_LEG, 0u, 192u, 0u);

    CHD_AddConeRot(18, -118,-18, 26, 3, 2, 8u, CHD_MAT_LEG, 224u, 192u, 0u);
    CHD_AddConeRot(18, -118,-18, 22, 3, 2, 8u, CHD_MAT_LEG, 192u, 208u, 0u);
    CHD_AddConeRot(18, -118,-18, 22, 3, 2, 8u, CHD_MAT_LEG,  32u, 208u, 0u);
    CHD_AddConeRot(46, -120, 18, 26, 3, 2, 8u, CHD_MAT_LEG, 224u, 192u, 0u);
    CHD_AddConeRot(46, -120, 18, 22, 3, 2, 8u, CHD_MAT_LEG, 192u, 208u, 0u);
    CHD_AddConeRot(46, -120, 18, 22, 3, 2, 8u, CHD_MAT_LEG,  32u, 208u, 0u);

    CHD_AddEllipsoidRot(126, 108,-12, 4, 4, 4, 3u, 6u, CHD_MAT_EYE, 0u, 0u, 0u);
    CHD_AddEllipsoidRot(126, 108, 12, 4, 4, 4, 3u, 6u, CHD_MAT_EYE, 0u, 0u, 0u);

    g_chd_ready = 1u;
}


static void CHD_DrawBackground(void)
{
    unsigned int x;
    unsigned int y;
    unsigned int g;
    unsigned int b;
    unsigned short c;

    for(y = 0u; y < CHD_VIEW_H; y++)
    {
        g = 5u + ((y * 18u) / CHD_VIEW_H);
        b = 10u + ((y * 18u) / CHD_VIEW_H);
        if(g > 63u) g = 63u;
        if(b > 31u) b = 31u;
        c = (unsigned short)((g << 5) | b);
        for(x = 0u; x < CHD_SCREEN_W; x++)
        {
            g_chd_backbuf[y * CHD_SCREEN_W + x] = c;
        }
    }

    CHD_HLineI(0, 0, CHD_SCREEN_W, CHD_BLUE_DARK);
    CHD_HLineI(0, CHD_VIEW_H - 1u, CHD_SCREEN_W, Dark_Grey);
}

static void CHD_DrawShadow(unsigned int cx,unsigned int cy,unsigned int rx,unsigned int ry)
{
    unsigned int y;
    int yy;
    int half;
    int x0;
    int w;

    if((rx == 0u) || (ry == 0u)) return;

    for(y = 0u; y < (ry << 1); y++)
    {
        yy = (int)y - (int)ry;
        half = (int)rx - (((yy < 0 ? -yy : yy) * (int)rx) / (int)ry);
        if(half < 1) half = 1;
        x0 = (int)cx - half;
        w = (half << 1) + 1;
        CHD_HLineI(x0, (int)cy + yy, w, CHD_SHADOW);
    }
}

static void CHD_PrepareVerts(unsigned char angle)
{
    unsigned int i;
    int sin_q10;
    int cos_q10;
    int xr;
    int zr;
    int yr;
    int zt;

    sin_q10 = g_chd_sin_q10[angle];
    cos_q10 = g_chd_sin_q10[(unsigned char)(angle + 64u)];

    for(i = 0u; i < g_chd_vert_count; i++)
    {
        xr = (int)(((long)g_chd_vertices[i].x * (long)cos_q10 + (long)g_chd_vertices[i].z * (long)sin_q10) >> 10);
        zr = (int)(((long)g_chd_vertices[i].z * (long)cos_q10 - (long)g_chd_vertices[i].x * (long)sin_q10) >> 10);

        yr = (int)(((long)g_chd_vertices[i].y * CHD_TILT_COS_Q10 - (long)zr * CHD_TILT_SIN_Q10) >> 10);
        zt = (int)(((long)zr * CHD_TILT_COS_Q10 + (long)g_chd_vertices[i].y * CHD_TILT_SIN_Q10) >> 10) + CHD_Z_BASE;

        if(zt < 24) zt = 24;

        g_chd_rx[i] = (short)xr;
        g_chd_ry[i] = (short)yr;
        g_chd_rz[i] = (short)zt;
        g_chd_sx[i] = (short)(CHD_CENTER_X + ((xr * CHD_FOCAL) / zt));
        g_chd_sy[i] = (short)(CHD_CENTER_Y - ((yr * CHD_FOCAL) / zt));
    }
}

static unsigned char CHD_TriVisible(const CHD_TRI *t,unsigned char *shade_out)
{
    long area;
    int ax;
    int ay;
    int az;
    int bx;
    int by;
    int bz;
    long nx;
    long ny;
    long nz;
    long dot;
    long amag;
    unsigned int shade;

    area = ((long)(g_chd_sx[t->i1] - g_chd_sx[t->i0]) * (long)(g_chd_sy[t->i2] - g_chd_sy[t->i0])) -
           ((long)(g_chd_sy[t->i1] - g_chd_sy[t->i0]) * (long)(g_chd_sx[t->i2] - g_chd_sx[t->i0]));
    if(area >= 0l) return 0u;

    ax = g_chd_rx[t->i1] - g_chd_rx[t->i0];
    ay = g_chd_ry[t->i1] - g_chd_ry[t->i0];
    az = g_chd_rz[t->i1] - g_chd_rz[t->i0];

    bx = g_chd_rx[t->i2] - g_chd_rx[t->i0];
    by = g_chd_ry[t->i2] - g_chd_ry[t->i0];
    bz = g_chd_rz[t->i2] - g_chd_rz[t->i0];

    nx = (long)ay * (long)bz - (long)az * (long)by;
    ny = (long)az * (long)bx - (long)ax * (long)bz;
    nz = (long)ax * (long)by - (long)ay * (long)bx;

    dot = (nx * 88l) + (ny * 40l) + (nz * 132l);
    amag = (long)CHD_AbsI((int)nx) + (long)CHD_AbsI((int)ny) + (long)CHD_AbsI((int)nz);
    if(amag < 1l) amag = 1l;
    if(dot < 0l) dot = 0l;

    shade = 56u + (unsigned int)((dot * 196l) / amag);
    if(shade > 255u) shade = 255u;
    *shade_out = (unsigned char)shade;
    return 1u;
}

static void CHD_DrawSolidTri(const CHD_TRI *t,unsigned char shade_q8)
{
    int x0;
    int y0;
    int x1;
    int y1;
    int x2;
    int y2;
    int minx;
    int miny;
    int maxx;
    int maxy;
    long denom;
    long w0;
    long w1;
    long w2;
    int x;
    int y;
    long zz;
    unsigned short color;
    unsigned long idx;

    x0 = g_chd_sx[t->i0];
    y0 = g_chd_sy[t->i0];
    x1 = g_chd_sx[t->i1];
    y1 = g_chd_sy[t->i1];
    x2 = g_chd_sx[t->i2];
    y2 = g_chd_sy[t->i2];

    minx = x0; if(x1 < minx) minx = x1; if(x2 < minx) minx = x2;
    maxx = x0; if(x1 > maxx) maxx = x1; if(x2 > maxx) maxx = x2;
    miny = y0; if(y1 < miny) miny = y1; if(y2 < miny) miny = y2;
    maxy = y0; if(y1 > maxy) maxy = y1; if(y2 > maxy) maxy = y2;

    if(minx < 0) minx = 0;
    if(miny < 0) miny = 0;
    if(maxx >= (int)CHD_SCREEN_W) maxx = (int)CHD_SCREEN_W - 1;
    if(maxy >= (int)CHD_VIEW_H) maxy = (int)CHD_VIEW_H - 1;
    if((minx > maxx) || (miny > maxy)) return;

    denom = ((long)(y1 - y2) * (long)(x0 - x2)) + ((long)(x2 - x1) * (long)(y0 - y2));
    if(denom == 0l) return;

    color = CHD_Shade565(t->color, shade_q8);

    for(y = miny; y <= maxy; y++)
    {
        for(x = minx; x <= maxx; x++)
        {
            w0 = ((long)(y1 - y2) * (long)(x - x2)) + ((long)(x2 - x1) * (long)(y - y2));
            w1 = ((long)(y2 - y0) * (long)(x - x2)) + ((long)(x0 - x2) * (long)(y - y2));
            w2 = denom - w0 - w1;

            if((denom < 0l) ? ((w0 <= 0l) && (w1 <= 0l) && (w2 <= 0l))
                            : ((w0 >= 0l) && (w1 >= 0l) && (w2 >= 0l)))
            {
                zz = ((w0 * (long)g_chd_rz[t->i0]) + (w1 * (long)g_chd_rz[t->i1]) + (w2 * (long)g_chd_rz[t->i2])) / denom;
                if(zz < 1l) zz = 1l;

                idx = (unsigned long)y * CHD_SCREEN_W + (unsigned long)x;
                if((unsigned short)zz >= g_chd_zbuf[idx]) continue;
                g_chd_zbuf[idx] = (unsigned short)zz;
                g_chd_backbuf[idx] = color;
            }
        }
    }
}

static void CHD_DrawWireTri(const CHD_TRI *t,unsigned short color0,unsigned short color1)
{
    CHD_DrawLine(g_chd_sx[t->i0], g_chd_sy[t->i0], g_chd_sx[t->i1], g_chd_sy[t->i1], color0);
    CHD_DrawLine(g_chd_sx[t->i1], g_chd_sy[t->i1], g_chd_sx[t->i2], g_chd_sy[t->i2], color1);
    CHD_DrawLine(g_chd_sx[t->i2], g_chd_sy[t->i2], g_chd_sx[t->i0], g_chd_sy[t->i0], color0);
}

static void CHD_DrawArrowIcon(unsigned int cx,unsigned int cy,unsigned char dir,unsigned short color)
{
    int i;
    if(dir == 0u)
    {
        for(i = 0; i < 8; i++)
        {
            CHD_DrawLine((int)cx + i, (int)cy - 8 + i, (int)cx + i, (int)cy + 8 - i, color);
        }
    }
    else
    {
        for(i = 0; i < 8; i++)
        {
            CHD_DrawLine((int)cx - i, (int)cy - 8 + i, (int)cx - i, (int)cy + 8 - i, color);
        }
    }
}

static void CHD_DrawModeIcon(unsigned int cx,unsigned int cy,unsigned char wire,unsigned short color)
{
    if(wire != 0u)
    {
        CHD_DrawFrameI((int)cx - 10, (int)cy - 10, 20, 20, color);
        CHD_DrawLine((int)cx - 10, (int)cy - 10, (int)cx + 10, (int)cy + 10, color);
        CHD_DrawLine((int)cx + 10, (int)cy - 10, (int)cx - 10, (int)cy + 10, color);
    }
    else
    {
        CHD_FillRectI((int)cx - 10, (int)cy - 10, 20, 20, color);
        CHD_FillRectI((int)cx - 7, (int)cy - 7, 14, 14, CHD_BLUE_DARK);
        CHD_FillRectI((int)cx - 4, (int)cy - 4, 8, 8, color);
    }
}

static void CHD_DrawButton(unsigned int x,unsigned int y,unsigned int w,unsigned int h,const unsigned char *txt,unsigned char active,unsigned char pressed,unsigned char icon_kind)
{
    unsigned short fill;
    unsigned short frame;
    unsigned short hi;
    unsigned int tw;
    unsigned int tx;
    unsigned int ty;

    fill = active ? CHD_BLUE : Black;
    frame = active ? CHD_BLUE_BRT : Grey_Blue;
    hi = active ? CHD_BLUE_BRT : Dark_Grey;

    if(pressed != 0u)
    {
        x += 1u;
        y += 1u;
    }

    if((active != 0u) || (pressed != 0u))
    {
        CHD_FillRectI((int)x - 2, (int)y - 2, (int)w + 4, (int)h + 4, CHD_BLUE_GLOW);
    }

    CHD_FillRectI((int)x, (int)y, (int)w, (int)h, fill);
    CHD_DrawFrameI((int)x, (int)y, (int)w, (int)h, frame);
    CHD_HLineI((int)x + 1, (int)y + 1, (int)w - 2, pressed ? White : hi);
    CHD_HLineI((int)x + 1, (int)(y + h - 2u), (int)w - 2, hi);

    if(icon_kind == 1u) CHD_DrawArrowIcon(x + 22u, y + (h >> 1), 0u, White);
    else if(icon_kind == 2u) CHD_DrawArrowIcon(x + 22u, y + (h >> 1), 1u, White);
    else if(icon_kind == 3u) CHD_DrawModeIcon(x + 18u, y + (h >> 1), active, White);

    tw = CHD_TextWidth(txt);
    tx = x + ((w - tw) >> 1);
    if(icon_kind != 0u) tx = x + 34u;
    ty = y + 9u;
    CHD_TextBuf(txt, tx, ty, 1u, fill, White);
}

static void CHD_DrawButtons(unsigned char rot_dir,unsigned char wire,unsigned char pressed_btn,unsigned char held_btn)
{
    unsigned char l_pressed;
    unsigned char r_pressed;
    unsigned char m_pressed;

    l_pressed = (unsigned char)((pressed_btn == 1u) && (held_btn == 1u));
    r_pressed = (unsigned char)((pressed_btn == 2u) && (held_btn == 2u));
    m_pressed = (unsigned char)((pressed_btn == 3u) && (held_btn == 3u));

    CHD_FillRectI(0, CHD_BTN_BAR_Y - 1, CHD_SCREEN_W, CHD_SCREEN_H - CHD_BTN_BAR_Y + 1, CHD_BG_FOOT);
    CHD_HLineI(0, CHD_BTN_BAR_Y - 1, CHD_SCREEN_W, Dark_Grey);

    CHD_DrawButton(CHD_LEFT_X, CHD_BTN_BAR_Y + 4u, CHD_BTN_W, CHD_BTN_H, (const unsigned char *)"LEFT",  rot_dir == 1u, l_pressed, 1u);
    CHD_DrawButton(CHD_RIGHT_X, CHD_BTN_BAR_Y + 4u, CHD_BTN_W, CHD_BTN_H, (const unsigned char *)"RIGHT", rot_dir == 2u, r_pressed, 2u);
    CHD_DrawButton(CHD_MODE_X, CHD_BTN_BAR_Y + 4u, CHD_BTN_W, CHD_BTN_H, wire ? (const unsigned char *)"WIRE" : (const unsigned char *)"TEX", wire, m_pressed, 3u);
}

static unsigned char CHD_ButtonHit(unsigned int tx,unsigned int ty)
{
    if((ty >= (CHD_BTN_BAR_Y + 4u)) && (ty < (CHD_BTN_BAR_Y + 4u + CHD_BTN_H)))
    {
        if((tx >= CHD_LEFT_X) && (tx < (CHD_LEFT_X + CHD_BTN_W))) return 1u;
        if((tx >= CHD_RIGHT_X) && (tx < (CHD_RIGHT_X + CHD_BTN_W))) return 2u;
        if((tx >= CHD_MODE_X) && (tx < (CHD_MODE_X + CHD_BTN_W))) return 3u;
    }
    return 0u;
}

static void CHD_RenderScene(unsigned char angle,unsigned char wire)
{
    unsigned int i;
    unsigned char shade;
    unsigned int shw;

    CHD_DrawBackground();
    CHD_ClearZ();

    shw = 68u + (unsigned int)((g_chd_sin_q10[angle] < 0 ? -g_chd_sin_q10[angle] : g_chd_sin_q10[angle]) >> 5);
    CHD_DrawShadow(160u, 180u, shw, 11u);

    CHD_PrepareVerts(angle);

    if(wire != 0u)
    {
        for(i = 0u; i < g_chd_tri_count; i++)
        {
            if(CHD_TriVisible(&g_chd_tris[i], &shade) != 0u)
            {
                CHD_DrawWireTri(&g_chd_tris[i], CHD_BLUE_BRT, CHD_BLUE_MID);
            }
        }
    }
    else
    {
        for(i = 0u; i < g_chd_tri_count; i++)
        {
            if(CHD_TriVisible(&g_chd_tris[i], &shade) != 0u)
            {
                CHD_DrawSolidTri(&g_chd_tris[i], shade);
            }
        }
    }
}

static void ChickenDemo_DrawBoot(void)
{
    CHD_ClearFrame(Black);
    CHD_TextBuf((const unsigned char *)"TEXTURED CHICKEN", 74u, 90u, 1u, Black, White);
    CHD_TextBuf((const unsigned char *)"MESH DEMO", 108u, 116u, 1u, Black, CHD_BLUE_BRT);
    CHD_FlushFrame();
}

static void ChickenDemo_Run(void)
{
    unsigned int tx;
    unsigned int ty;
    unsigned char angle;
    unsigned char wire;
    unsigned char touch_down;
    unsigned char pressed_btn;
    unsigned char held_btn;
    unsigned char rot_dir;
    unsigned char release_btn;

    ChickenDemo_DrawBoot();
    Delay_ms(220);

    CHD_BuildMesh();

    angle = 28u;
    wire = 0u;
    touch_down = 0u;
    pressed_btn = 0u;
    held_btn = 0u;
    rot_dir = 0u;
    release_btn = 0u;

    while(1)
    {
        if(Touch_ReadPoint(&tx, &ty) != 0u)
        {
            if(touch_down == 0u)
            {
                touch_down = 1u;
                pressed_btn = CHD_ButtonHit(tx, ty);
                held_btn = pressed_btn;
            }
            else
            {
                held_btn = CHD_ButtonHit(tx, ty);
            }
        }
        else
        {
            if(touch_down != 0u)
            {
                release_btn = (unsigned char)(((pressed_btn != 0u) && (pressed_btn == held_btn)) ? pressed_btn : 0u);
                if(release_btn == 1u)
                {
                    rot_dir = (rot_dir == 1u) ? 0u : 1u;
                }
                else if(release_btn == 2u)
                {
                    rot_dir = (rot_dir == 2u) ? 0u : 2u;
                }
                else if(release_btn == 3u)
                {
                    wire ^= 1u;
                }
            }
            touch_down = 0u;
            pressed_btn = 0u;
            held_btn = 0u;
        }

        if(rot_dir == 1u) angle -= 2u;
        else if(rot_dir == 2u) angle += 2u;

        CHD_RenderScene(angle, wire);
        CHD_DrawButtons(rot_dir, wire, pressed_btn, held_btn);
        CHD_FlushFrame();
        Delay_ms(16);
    }
}

#endif
