// next.c -- between two zones: the result, the map on which the next zone is chosen, and the next opponent

#include "common.h"

static TEXDEFENV nxTexDefEnv = {
    { 7, 1, 0, 0, 0, 0, 0, 1, 14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 1, 7, 0, 0, 0, 0, 1, 2, 0 }, 71,
    { 0, 0, 0, 0, 0, 0, 0 }, 8, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, 20, { 0, 1, 0, 1, 0, 0, 0 }, 66, { 0, 0 }, 74,
    { 0, 0, 0, 0, 0, 0 }, 59, { 0, 0 }, 73
};
static TEXENV refugeEnv = {
    { 2, 1, 0, 0, 0, 0, 0, 1, 14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 0 }, 63,
    { 12220, 10, 0, 10, 8, 1, 0, 0, 0, 0, 0, 0 }, 6
};
static TRSENV refugeTrs[2] = {
    {
        { 4, 1, 0, 0, 0, 0, 0, 1, 14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 10, 0, 0, 0, 12220, 0, 10, 0, 0, 0 }, 80, { 0, 0, 0, 0, 0, 0, 0, 0, 0 }, 81, { 640, 0, 224, 0 },
        82, { 2, 0 }, 83
    },
    {
        { 4, 1, 0, 0, 0, 0, 0, 1, 14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 10, 0, 0, 0, 12220, 0, 10, 0, 0, 0 }, 80, { 0, 0, 0, 0, 0, 0, 0, 0, 0 }, 81, { 640, 0, 224, 0 },
        82, { 2, 0 }, 83
    }
};
static float Q = 1024.0f;
static const float shiftQ[] = { 1.0f, 2.0f, 4.0f, 8.0f, 16.0f, 32.0f, 64.0f, 128.0f, 256.0f, 512.0f, 1024.0f };
static const unsigned long tex1Reg[][4] __attribute__((aligned(16))) = { { 0x1000000000008001L, 14, 32, 20 } };
static const unsigned long testReg[][4] __attribute__((aligned(16))) = {
    { 0x1000000000008001L, 0xE, 0x5000F, 0x47 },
    { 0x1000000000008001L, 0xE, 0x3200F, 0x47 }
};
static unsigned char pl2dmTbl[] = { 9, 5, 1, 0, 3, 4, 2, 6, 7, 8 };
static unsigned char dm2plTbl[] = { 3, 2, 6, 4, 5, 1, 7, 8, 9, 0 };
static unsigned int enemyCol[] = {
    0x80FF8CC8, 0x80FFC800, 0x80C896FF, 0x80FF9600, 0x80FF64FF, 0x80C8DC00, 0x8000B4FF, 0x8000E600, 0x808C8C8C,
    0x800000FF
};
int nextStatus;
int nextLoadStatus;
int divide;
int divideSpd;
TEXTRENV texZone[17] __attribute__((aligned(16)));
ZONE zoneData[28];
static int p1ClearFlag;
static int zoneFlag;
static int cpuFlag;
static int p1WinFlag;
static int nextRound;
static int clearBgmFlag;
static PL *plp;
static int player;
static int enemy;
static CONTROLLER *key;
static u_long128 pTexNext[283872];
static TEXTRENV texWall[10];
static TEXTRENV texClear[3];
static TEXTRENV texCpu[21];
static u_long128 *transBuf;
static u_long128 *circleBuf;
static int circleRange;
static int xMap;
static int yMap;
static int xRkt;
static int yRkt;
static int nowZone;
static short lightWay[2];
static short lightHouse[2];

/*
================
DispCircle

A ring of div parts around (x, y); ab says how it mixes with the picture.
================
*/
int DispCircle(ttOT *ot, u_long128 *buf, int div, int x, int y, int z, int r, unsigned int c, int ab, int otz)
{
    unsigned long *pkt;
    unsigned long *p;
    unsigned long gt;    // unused in the original as well
    unsigned long regs;
    int d;
    int dm;
    int eop;
    int nreg;
    int i;
    int j;
    int k;

    p = (unsigned long *) (frameNo ? (int) buf + ((((div + 18) & ~0xF) + (div + 3) * 8 + 15) & 0xFFFFFFF0) : (int) buf);

    d = dm = div;

    div++;

    if (div >= 14) {
        regs = 0x5555555555555510L;
        nreg = 13;
        eop = 0;
    } else {
        for (i = div; i > 0; i--) {
            regs <<= 4;
            regs |= 5;
        }
        regs <<= 12;
        regs |= 1296;
        nreg = div;
        eop = 1;
    }

    pkt = p;

    *p = ((long) eop << 15) | 0x400000000000001L | ((long) (nreg + 3) << 60);
    p[1] = regs;

    p[2] = ((long) ab << 6) | 0x85;

    p[3] = c;

    p[4] = x | ((long) y << 16) | ((long) z << 32);
    p += 5;
    k = 40;

    while (div > 0) {
        div -= nreg;

        while (nreg-- > 0) {
            j = d * 4096 / dm;
            i = sini(j + 1024) * r / 4096 + x;
            j = sini(j) * r / 8192 + y;

            *p = i | ((long) j << 16) | ((long) z << 32);
            p++;
            d--;
            k += 8;
        }

        *(long *) ot->otP = ((long) (unsigned int) pkt << 32) | 0x30000000 | (((k + 15) & ~0xF) / 16);
        ((long *) ot->otP)[1] = ((long) (unsigned int) ((((k + 15) & ~0xF) / 16) | 0x51000000) << 32) | 0x10000000;
        ((long *) ot->otP)[2] = 0x70000000;
        ((long *) ot->otP)[3] = 0;
        ot->otP++;
        if (otz >= 0) {
            ttAdd2OTZ(shadeOTZP, otz, 1);
        }

        if (div > 0) {
            if (div > 16) {
                regs = 0x5555555555555555L;
                nreg = 16;
                eop = 0;
            } else {
                for (i = div; i > 0; i--) {
                    regs <<= 4;
                    regs |= 5;
                }
                nreg = div;
                eop = 1;
            }

            pkt = (unsigned long *) (((int) p + 15) & 0xFFFFFFF0);

            pkt[0] = ((long) eop << 15) | 0x400000000000001L | ((long) nreg << 60);
            pkt[1] = regs;

            p = &pkt[2];
            k = 16;
        }
    }

    return otz;
}

/*
================
LoadTexture

Loads n textures of a collection, and sets up the packets that send them.
================
*/
int LoadTexture(TEXTRENV *tt, RomFile *pr, int n, char **buf)
{
    static char psmTbl[] = { 2, 1, 0, 20, 19 };
    TIM2_PICTUREHEADER *pH;
    u_long128 *pD;
    unsigned long dw0;
    unsigned long dw1;    // unused in the original as well
    int psm;
    int i;
    int j;
    int k;    // unused in the original as well
    int w;
    int h;

    while (!readRacFileDirectNoWait(pr, n, (void **) &pD, 1)) {
        if (transDelayFunc) {
            transDelayFunc();
        }
        ttDelayTask(1);
    }
    while (!(chkNoWaitFileAccess() & 0x80)) {
        if (transDelayFunc) {
            transDelayFunc();
        }
        ttDelayTask(1);
    }

    if (buf) {
        i = pr->romList[n].size;
        memcpy(*buf, pD, i);
        FlushCache(0);

        pD = (u_long128 *) *buf;

        freeRacFile(pr, n);
        *buf = &(*buf)[i];
    }

    pH = Tim2GetPictureHeader(pD, 0);
    FlushCache(0);

    *(long *) &tt->gt0 = 0x1000000000008002L;
    ((long *) &tt->gt0)[1] = 14;

    *(long *) &tt->pTexflush = 63;

    i = pH->ImageType;
    j = i >= 4;
    psm = psmTbl[i - 1];

    dw0 = ((long) psm << 20) | 0x400000000L | ((long) j << 61);
    w = pH->ImageWidth;
    h = pH->ImageHeight;
    dw0 |= (long) GetLog2(w) << 26;
    dw0 |= (long) GetLog2(h) << 30;

    *(long *) &tt->gt1 = 0x1000000000000004L;
    ((long *) &tt->gt1)[1] = 14;

    if (i >= 4) {
        j = (w + 127) / 128 * 2;
    } else {
        j = (w + 63) / 64;
    }
    dw0 |= (long) j << 14;

    *(long *) &tt->bbb0 = ((long) j << 48) | ((long) psm << 56);
    ((long *) &tt->bbb0)[1] = 80;

    *(long *) &tt->pos0 = 0;
    ((long *) &tt->pos0)[1] = 81;

    *(long *) &tt->reg0 = w | ((long) h << 32);
    ((long *) &tt->reg0)[1] = 82;

    *(long *) &tt->dir0 = 0;
    ((long *) &tt->dir0)[1] = 83;

    j = pH->ImageSize;

    *(long *) &tt->gt2 = ((j + 15) / 16) | 0x8000 | 0x800000000000000L;

    tt->pPixel = (u_long128 *) ((int) pH + pH->HeaderSize);
    tt->sPixel = j;

    tt->pBlock = Tim2CalcBufSize(psm, w, h);

    if (i >= 4) {
        if (i > 4) {
            w = 16;
            h = 16;
        } else {
            w = 8;
            h = 2;
        }

        *(long *) &tt->gt3 = 0x1000000000000003L;
        ((long *) &tt->gt3)[1] = 14;

        *(long *) &tt->bbb1 = 0;
        ((long *) &tt->bbb1)[1] = 80;

        *(long *) &tt->reg1 = w | ((long) h << 32);
        ((long *) &tt->reg1)[1] = 82;

        *(long *) &tt->dir1 = 0;
        ((long *) &tt->dir1)[1] = 83;

        j = i > 4 ? 1024 : 64;

        *(long *) &tt->gt4 = (j / 16) | 0x8000 | 0x800000000000000L;

        tt->pClut = (u_long128 *) ((int) tt->pPixel + pH->ImageSize);
        tt->sClut = j;

        tt->cBlock = Tim2CalcBufSize(0, w, h);
    } else {
        tt->cBlock = 0;
        tt->pClut = NULL;
    }

    *(long *) &tt->tex01 = dw0;
    ((long *) &tt->tex01)[1] = 6;

    return tt->pBlock + tt->cBlock;
}

/*
================
SetTexture

Adds a texture to a drawing list. tr: sends its pixels, too.
================
*/
int SetTexture(ttOT *otp, TEXTRENV *env, int otz, int tr)
{
    unsigned int i;
    unsigned int j;
    unsigned int k;    // unused in the original as well
    unsigned int n = 0;

    if (tr <= 0) {
        *(long *) otp->otP = 0x10000000;
        ((long *) otp->otP)[1] = 0x11000000;
        otp->otP++;

        OT_REF(otp, &env->gt1, 6);

        i = (unsigned int) env->pPixel;
        j = env->sPixel >> 4;
        *(long *) otp->otP = ((long) i << 32) | 0x30000000 | j;
        ((long *) otp->otP)[1] = (long) (unsigned int) (j | 0x51000000) << 32;
        otp->otP++;

        n += 3;

        if ((i = (unsigned int) env->pClut) != 0) {
            *(long *) otp->otP = 0x10000000;
            ((long *) otp->otP)[1] = 0x11000000;
            otp->otP++;

            OT_REF(otp, &env->gt3, 5);

            j = env->sClut >> 4;
            *(long *) otp->otP = ((long) i << 32) | 0x30000000 | j;
            ((long *) otp->otP)[1] = (long) (unsigned int) (j | 0x51000000) << 32;
            otp->otP++;

            n += 3;
        }

        *(long *) otp->otP = 0x70000000;
        ((long *) otp->otP)[1] = 0;
    }

    if (tr >= 0) {
        OT_REF(otp, env, 3);
        n++;
    }

    if (otz >= 0) {
        ttAdd2OTZ(shadeOTZP, otz, n);
    }
    return otz;
}

/*
================
PutRSPRITE

A sprite of the size w x h, turned by deg around (ox, oy).
================
*/
int PutRSPRITE(ttOT *otp, RSPRITEu *p, int x, int y, int z, int a, int deg, int ox, int oy, int w, int h)
{
    sceVu0IVECTOR pos[4];
    sceVu0IVECTOR ofs;

    pos[0][0] = pos[2][0] = -ox;
    pos[1][0] = pos[3][0] = w - ox;
    pos[0][1] = pos[1][1] = -oy / 2;
    pos[2][1] = pos[3][1] = (h - oy) / 2;
    ofs[0] = (FB_CENTER_X << 4) - 5120u + x;
    ofs[1] = (FB_CENTER_Y << 4) - 2048u + y / 2;
    RotVectorZ(pos, pos, &ofs, deg, 4);

    p->rgbaq0.A = a;

    *(long *) &p->xyz0 = pos[0][0] | ((long) pos[0][1] << 16) | ((long) z << 32);
    *(long *) &p->xyz1 = pos[1][0] | ((long) pos[1][1] << 16) | ((long) z << 32);
    *(long *) &p->xyz2 = pos[2][0] | ((long) pos[2][1] << 16) | ((long) z << 32);
    *(long *) &p->xyz3 = pos[3][0] | ((long) pos[3][1] << 16) | ((long) z << 32);
    OT_REF(otp, p, 6);

    return 1;
}

/*
================
PutFont32

A letter of the font with 32 pixels. Returns its width.
================
*/
int PutFont32(ttOT *otp, SPRITEu *sp, int code, int x, int y, int z, int a)
{
    static FONTTEX font32Data[37] = {
        { 0, 0, 512, 512 },
        { 512, 0, 512, 512 },
        { 1024, 0, 512, 512 },
        { 1536, 0, 512, 512 },
        { 2048, 0, 512, 512 },
        { 2560, 0, 512, 512 },
        { 3072, 0, 512, 512 },
        { 3584, 0, 512, 512 },
        { 1280, 2048, 304, 512 },
        { 0, 512, 512, 512 },
        { 512, 512, 512, 512 },
        { 1024, 512, 512, 512 },
        { 0, 2048, 640, 512 },
        { 1536, 512, 512, 512 },
        { 2048, 512, 512, 512 },
        { 2560, 512, 512, 512 },
        { 2048, 2048, 512, 592 },
        { 3072, 512, 512, 512 },
        { 3584, 512, 512, 512 },
        { 0, 1024, 512, 512 },
        { 512, 1024, 512, 512 },
        { 1024, 1024, 512, 512 },
        { 640, 2048, 640, 512 },
        { 1536, 1024, 512, 512 },
        { 2048, 1024, 512, 512 },
        { 2560, 1024, 512, 512 },
        { 3584, 1536, 368, 512 },
        { 3584, 1024, 512, 512 },
        { 0, 1536, 512, 512 },
        { 512, 1536, 496, 512 },
        { 1024, 1536, 512, 512 },
        { 1536, 1536, 512, 512 },
        { 2048, 1536, 512, 512 },
        { 2560, 1536, 512, 512 },
        { 3072, 1536, 512, 512 },
        { 1664, 2048, 256, 512 },
        { 3072, 1024, 512, 512 }
    };
    static char font32Tbl[64] = {
        -1, 35, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 14, 26, 27, 28, 29, 30, 31, 32, 33, 34, -1,
        -1, -1, -1, -1, 36, -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22,
        23, 24, 25, -1, -1, -1, -1, -1
    };
    FONTTEX *tx;
    int w;
    int h;
    int i;
    int j;

    i = code - 32;
    if (i < 0 || i >= 96) {
        return 0;
    }

    i = font32Tbl[i];
    if (i < 0) {
        return 256;
    }

    tx = &font32Data[i];

    i = tx->u;
    j = tx->v;
    w = tx->w;
    h = tx->h;

    x += (FB_CENTER_X << 4) - 5120u;
    y = y / 2 + ((FB_CENTER_Y << 4) - 2048u);

    *(long *) &sp->gt0 = 0x6400000000008001L;
    ((long *) &sp->gt0)[1] = 0x535310;

    *(long *) &sp->prim = 342;
    *(long *) &sp->rgbaq0 = ((long) a << 24) | 0x808080;
    *(long *) &sp->uv0 = i | ((long) j << 16);
    *(long *) &sp->xyz0 = x | ((long) y << 16) | ((long) z << 32);
    *(long *) &sp->uv1 = (i + w) | ((long) (j + h) << 16);
    h = y + h / 2;
    *(long *) &sp->xyz1 = (x + w) | ((long) h << 16) | ((long) z << 32);
    OT_REF(otp, sp, 4);

    if (otp == shadeOTP) {
        ttAdd2OTZ(shadeOTZP, z, 1);
    }
    return w;
}

/*
================
PrintFont32
================
*/
int PrintFont32(ttOT *otp, SPRITEu *sp, unsigned char *str, int x, int y, int z, int a)
{
    unsigned int c;
    int n = 0;

    while ((c = *str++) != 0) {
        x += PutFont32(otp, sp, c, x, y, z, a);
        sp++;
        n++;
    }

    return n;
}

/*
================
RefugeFrame

Copies the picture on the screen to memory for textures.
================
*/
void RefugeFrame(ttOT *otp)
{
    TRSENV *tr;
    unsigned long dw0;    // unused in the original as well
    unsigned long dw1;    // unused in the original as well
    int x0;
    int y0;
    int x1;
    int y1;
    int i;
    int j;
    int k;

    i = frame & 1;
    j = i ? 2240 : 0;

    tr = &refugeTrs[i];

    tr->bbb0.SBP = j;

    x0 = 0;
    y0 = 0;
    x1 = 640;
    y1 = 224;

    k = gameConfig.screenOffsetX;
    i = x0 += k;
    if (x0 < 0) {
        x0 = 0;
    }
    if (x0 > 640) {
        x0 = 640;
    }
    x1 += k;
    if (x1 < 0) {
        x1 = 0;
    }
    if (x1 > 640) {
        x1 = 640;
    }
    k = gameConfig.screenOffsetY;
    j = y0 += k;
    if (y0 < 0) {
        y0 = 0;
    }
    if (y0 > 224) {
        y0 = 224;
    }
    y1 += k;
    if (y1 < 0) {
        y1 = 0;
    }
    if (y1 > 224) {
        y1 = 224;
    }
    i = i < 0 ? -i : 0;
    j = j < 0 ? -j : 0;

    *(long *) &tr->pos0 = x0 | ((long) y0 << 16) | ((long) i << 32) | ((long) j << 48);
    ((long *) &tr->pos0)[1] = 81;

    *(long *) &tr->reg0 = (x1 - x0) | ((long) (y1 - y0) << 32);
    ((long *) &tr->reg0)[1] = 82;

    *(long *) otp->otP = 0x10000000;
    ((long *) otp->otP)[1] = 0x11000000;
    otp->otP++;
    OT_REF(otp, tr, 5);
    ttAdd2OTZ(shadeOTZP, PRIO_REFUGE, 2);
}

/*
================
DivideScreen

Cuts the picture that RefugeFrame saved into four pieces that move apart.
================
*/
int DivideScreen(void)
{
    static TEXENV divEnv[2];
    static TRSENV divTrans[2];
    static SPRITEu divPkt[2][4];
    TEXENV *ev;
    TRSENV *tr;
    SPRITEu *s;
    unsigned long gt;
    unsigned long pr;
    int sx0;
    int sy0;
    int sx1;
    int sy1;
    int x0;
    int y0;
    int x1;
    int y1;
    int bx;
    int w;
    int prio;
    int fb;
    int i;
    int j;

    w = divide;
    if (w > 5120) {
        w = 5120;
    }

    if (w == 0) {
        goto skip;
    }

    fb = frame & 1 ? 2240 : 0;

    ev = divEnv;
    tr = divTrans;
    s = divPkt[frameNo];

    gt = 0x6400000000008001L;

    pr = 278;

    y0 = 256;

    y1 = (FB_CENTER_Y << 4) + 1544 + y0;
    y0 = (FB_CENTER_Y << 4) - 2048u + y0;

    prio = PRIO_NX_DIV0;

    setDefaultEnv(shadeOTP);
    ttAdd2OTZ(shadeOTZP, prio, 1);

    OT_DATA(shadeOTP, &nxTexDefEnv, 8);
    ttAdd2OTZ(shadeOTZP, prio, 1);

    for (bx = 0; bx < 640; bx += 320, ev++, tr++, prio++) {
        *(long *) &tr->gt0 = 0x1000000000000004L;
        ((long *) &tr->gt0)[1] = 14;

        *(long *) &tr->bbb0 = fb | 0xA0000 | 0x5387C00000000L;
        ((long *) &tr->bbb0)[1] = 80;

        i = sx0 = gameConfig.screenOffsetX + bx;

        if (sx0 < 0) {
            sx0 = 0;
        }
        if (sx0 > 640) {
            sx0 = 640;
        }
        sx1 = gameConfig.screenOffsetX + bx + 320;
        if (sx1 < 0) {
            sx1 = 0;
        }
        if (sx1 > 640) {
            sx1 = 640;
        }
        j = sy0 = gameConfig.screenOffsetY;

        if (sy0 < 0) {
            sy0 = 0;
        }
        if (sy0 > 224) {
            sy0 = 224;
        }
        sy1 = gameConfig.screenOffsetY + 224;
        if (sy1 < 0) {
            sy1 = 0;
        }
        if (sy1 > 224) {
            sy1 = 224;
        }
        i = i < 0 ? -i : 0;
        j = j < 0 ? -j : 0;

        *(long *) &tr->pos0 = sx0 | ((long) sy0 << 16) | ((long) i << 32) | ((long) j << 48);
        ((long *) &tr->pos0)[1] = 81;

        *(long *) &tr->reg0 = (sx1 - sx0) | ((long) (sy1 - sy0) << 32);
        ((long *) &tr->reg0)[1] = 82;
        *(long *) &tr->dir0 = 2;
        ((long *) &tr->dir0)[1] = 83;

        *(long *) shadeOTP->otP = 0x10000000;
        ((long *) shadeOTP->otP)[1] = 0x11000000;
        shadeOTP->otP++;
        OT_REF(shadeOTP, tr, 5);

        *(long *) &ev->gt0 = 0x1000000000008002L;
        ((long *) &ev->gt0)[1] = 14;

        ((long *) &ev->texflush)[1] = 63;

        *(long *) &ev->tex01 = 0x62401787CL;
        ((long *) &ev->tex01)[1] = 6;

        OT_DATA(shadeOTP, &refugeEnv, 3);

        *(long *) &s->gt0 = gt;
        ((long *) &s->gt0)[1] = 0x535310;

        *(long *) &s->prim = pr;
        *(long *) &s->rgbaq0 = 0x80808080;
        if (bx == 0) {
            x0 = 0;
            x1 = 5120;
        } else {
            x0 = 5120;
            x1 = 10240;
        }
        *(long *) &s->uv0 = x0 & 0xFFFF;

        *(long *) &s->uv1 = (x1 & 0xFFFF) | 0xE100000;

        *(long *) &s->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x0 - 8) | ((long) y0 << 16)
                | 0x21500000000L;
        *(long *) &s->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x1 - 8) | ((long) y1 << 16)
                | 0x21500000000L;
        OT_REF(shadeOTP, s, 4);
        s++;

        OT_REF(shadeOTP, ev, 3);

        *(long *) &s->gt0 = gt;
        ((long *) &s->gt0)[1] = 0x535310;

        *(long *) &s->prim = pr;
        *(long *) &s->rgbaq0 = 0x80808080;
        *(long *) &s->uv0 = 0;

        *(long *) &s->uv1 = 0xE101400;

        x0 = (FB_CENTER_X << 4) - 5120u + (bx << 4);
        x1 = (FB_CENTER_X << 4) - 5120u + ((bx + 320) << 4);
        if (bx == 0) {
            x0 -= w;
            x1 -= w;
        } else {
            x0 += w;
            x1 += w;
        }
        *(long *) &s->xyz0 = x0 | ((long) y0 << 16) | 0x21500000000L;
        *(long *) &s->xyz1 = x1 | ((long) y1 << 16) | 0x21500000000L;
        OT_REF(shadeOTP, s, 4);
        s++;
        ttAdd2OTZ(shadeOTZP, prio, 6);
    }

skip:
    if ((i = divideSpd) != 0) {
        if (nextLoadStatus > 0) {
            w += i;
        }

        if (w >= 5120) {
            nextStatus = 10;
        }
        divide = w;
    }
}

/*
================
InitZone

Puts the zones on the map.
================
*/
void InitZone(void)
{
    int i;
    int j;
    int x;
    int y;
    int n;
    int zn;

    transBuf = ttMalloc(20512);

    circleBuf = ttMalloc(960);
    FlushCache(0);

    circleRange = 0;

    zn = gameStatus.zone + 1;
    n = 0;
    for (j = y = 0; j < 7; j++, y += 2176) {
        for (x = j * -1088, i = j + 1; i > 0; i--, n++, x += 2176) {
            if (zn == n) {
                if (x < -3072) {
                    x = -3072;
                }
                if (x > 3072) {
                    x = 3072;
                }
                if (y < 0) {
                    y = 0;
                }
                if (y > 8192) {
                    y = 8192;
                }
                xMap = x;
                yMap = y;
                goto setZone;
            }
        }
    }

setZone:
    yRkt = 0;
    xRkt = 0;

    zoneData[zn].way = 0;

    *(int *) lightWay = 0;
    *(int *) lightHouse = 0;

    nowZone = zn;
}

/*
================
InitZonemap
================
*/
void InitZonemap(void)
{
    ZONE *z;
    int i;
    int j;
    int k;
    int id;
    int n;

    gameStatus.zone = -1;

    z = zoneData;

    id = -1;
    n = 0;

    for (j = 0; j < 7; j++) {
        n += j + 1;

        k = n;
        for (i = j + 1; i > 0; i--, z++) {
            if (id < 20) {
                z->id = id++;
            }
            z->way = -1;
            if (j < 6) {
                z->next[0] = k;
                z->next[1] = k + 1;
            } else {
                z->next[0] = z->next[1] = 255;
            }

            k++;
        }
    }

    zoneData[21].id = id;
    zoneData[22].id = id + 1;
    zoneData[23].id = id + 2;
    zoneData[24].id = id + 6;
    zoneData[25].id = id + 3;
    zoneData[26].id = id + 4;
    zoneData[27].id = id + 5;
}

/*
================
MaskZone

A round window onto the map.
================
*/
int MaskZone(void)
{
    int i;
    int nn;

    OT_DATA(shadeOTP, &testReg[1], 2);
    nn = 221;
    ttAdd2OTZ(shadeOTZP, nn++, 1);

    i = circleRange;
    nn = DispCircle(shadeOTP, circleBuf, 48, FB_CENTER_X << 4, FB_CENTER_Y << 4, 0, i, 0, 0, nn);

    OT_DATA(shadeOTP, testReg, 2);
    ttAdd2OTZ(shadeOTZP, nn, 1);

    i += 213;
    if (i < 6400) {
        circleRange = i;
        i = 0;
    } else {
        i = 1;
    }
    return i;
}

/*
================
PutZone

Draws the map with its zones and ways.
================
*/
void PutZone(void)
{
    static SPRITEu zonePkt[2][120];
    TEXTRENV *tp;
    SPRITEu *sp;
    ZONE *zp;
    ZONE *z;
    u_long128 *tr;
    unsigned long dw0;
    unsigned long prim;
    int mx;
    int my;
    int bx;
    int by;
    int x;
    int y;
    int zn;
    int i;
    int j;
    int k;
    int l;
    int n;
    int a;
    int nn;

    tp = texZone;

    setDefaultEnv(shadeOTP);
    ttAdd2OTZ(shadeOTZP, PRIO_ZN_MAP0, 1);

    OT_DATA(shadeOTP, &nxTexDefEnv, 8);
    ttAdd2OTZ(shadeOTZP, PRIO_ZN_MAP0, 1);

    sp = zonePkt[frameNo];

    dw0 = 0x6400000000008001L;

    prim = 342;

    tr = transBuf + (frameNo ? 641 : 0);

    *(long *) shadeOTP->otP = 0x10000000;
    ((long *) shadeOTP->otP)[1] = 0x11000000;
    shadeOTP->otP++;
    ttAdd2OTZ(shadeOTZP, PRIO_ZN_MAP1, 1);

    OT_REF(shadeOTP, &tp->gt1, 6);
    ttAdd2OTZ(shadeOTZP, PRIO_ZN_MAP2, 1);

    x = xMap;
    if (x < -3072) {
        x = -3072;
    } else if (x > 3072) {
        x = 3072;
    }
    xMap = x;
    x += 3072;
    i = (x >> 4) & 0x180;
    x &= 0x7FF;

    y = yMap;
    if (y < 0) {
        y = 0;
    } else if (y > 8192) {
        y = 8192;
    }
    yMap = y;
    y = 8192 - y;
    j = ((y >> 4) & 0xFF80) * 1024;
    y = (y & 0x7FF) / 2;

    i = (int) tp->pPixel + i + j;
    n = (int) tr;
    for (j = 640; j > 0; j--) {
        *(long *) n = ((long) (unsigned int) i << 32) | 0x30000030;
        ((long *) n)[1] = 0x5100003000000000L;
        i += 1024;
        n += 16;
    }
    *(long *) n = 0x60000000;
    ((long *) n)[1] = 0;

    *(long *) shadeOTP->otP = ((long) (unsigned int) tr << 32) | 0x50000000;
    ((long *) shadeOTP->otP)[1] = 0;
    shadeOTP->otP++;
    ttAdd2OTZ(shadeOTZP, PRIO_ZN_MAP3, 1);

    *(long *) shadeOTP->otP = 0x10000000;
    ((long *) shadeOTP->otP)[1] = 0x11000000;
    shadeOTP->otP++;
    ttAdd2OTZ(shadeOTZP, PRIO_ZN_MAP4, 1);

    OT_REF(shadeOTP, &tp->gt3, 5);
    ttAdd2OTZ(shadeOTZP, PRIO_ZN_MAP5, 1);

    i = (int) tp->pClut;
    j = tp->sClut >> 4;
    *(long *) shadeOTP->otP = ((long) (unsigned int) i << 32) | 0x30000000 | j;
    ((long *) shadeOTP->otP)[1] = (long) (unsigned int) (j | 0x51000000) << 32;
    shadeOTP->otP++;
    ttAdd2OTZ(shadeOTZP, PRIO_ZN_MAP6, 1);

    OT_REF(shadeOTP, tp, 3);
    ttAdd2OTZ(shadeOTZP, PRIO_ZN_MAP7, 1);

    *(long *) &sp->gt0 = dw0;
    ((long *) &sp->gt0)[1] = 0x535310;

    *(long *) &sp->prim = prim;
    *(long *) &sp->rgbaq0 = 0x80808080;
    *(long *) &sp->uv0 = 0;
    *(long *) &sp->uv1 = 0x28003000;
    *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120 - x)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048 - y) << 16) | 0x8500000000L;
    *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120 - x + 12288)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048 - y + 5120) << 16) | 0x8500000000L;
    OT_REF(shadeOTP, sp, 4);
    sp++;
    ttAdd2OTZ(shadeOTZP, PRIO_ZN_MAP8, 1);

    nn = 250;
    for (i = 1; i <= 16; i++) {
        nn = SetTexture(shadeOTP, &tp[i], nn, -1);
    }

    OT_REF(shadeOTP, (tp + 1), 3);
    ttAdd2OTZ(shadeOTZP, PRIO_ZN_HOUSE, 1);
    OT_REF(shadeOTP, (tp + 2), 3);
    ttAdd2OTZ(shadeOTZP, PRIO_ZN_ROAD, 1);
    OT_REF(shadeOTP, (tp + 3), 3);
    ttAdd2OTZ(shadeOTZP, PRIO_ZN_LIGHT1, 1);
    OT_REF(shadeOTP, (tp + 4), 3);
    ttAdd2OTZ(shadeOTZP, PRIO_ZN_LIGHT0, 1);
    OT_REF(shadeOTP, (tp + 5), 3);
    ttAdd2OTZ(shadeOTZP, PRIO_ZN_ROCKET, 1);
    OT_REF(shadeOTP, (tp + 6), 3);
    ttAdd2OTZ(shadeOTZP, PRIO_ZN_NAME, 1);
    i = player + 7;
    OT_REF(shadeOTP, &tp[i], 3);
    ttAdd2OTZ(shadeOTZP, PRIO_ZN_CHAR, 1);

    mx = (FB_CENTER_X << 4) + 6528 - xMap;
    my = (FB_CENTER_Y << 4) - 2048u + (yMap - 5776) / 2;
    n = 27;
    z = &zoneData[nowZone];
    zn = z->next[z->way];

    zp = &zoneData[n];
    for (by = my, j = 7; j > 0; by += 1088, j--) {
        for (bx = mx, i = j; i > 0; bx -= 2176, i--) {
            if (j < 7) {
                for (k = 0; k < 2; k++) {
                    *(long *) &sp->gt0 = dw0;
                    ((long *) &sp->gt0)[1] = 0x535310;

                    l = zp->way != k ? 64 : 128;
                    *(long *) &sp->prim = prim;
                    *(long *) &sp->rgbaq0 = l | ((long) l << 8) | ((long) l << 16) | 0x80000000L;
                    *(long *) &sp->uv0 = 0;
                    *(long *) &sp->uv1 = 0x5000400;

                    x = k ? 512 : -512;
                    y = by - 576;

                    *(long *) &sp->xyz0 = (bx + x + x) | ((long) (y - 640) << 16) | 0x8600000000L;
                    *(long *) &sp->xyz1 = (bx - x + x) | ((long) y << 16) | 0x8600000000L;
                    OT_REF(shadeOTP, sp, 4);
                    sp++;
                    ttAdd2OTZ(shadeOTZP, PRIO_ZN_ROAD + 1, 1);
                }

                if (zp->way >= 0) {
                    l = zn == zp->next[zp->way];

                    for (k = 0; k < 2; k++) {
                        if (l) {
                            a = lightWay[k];
                        } else {
                            a = 128;
                        }
                        *(long *) &sp->gt0 = dw0;
                        ((long *) &sp->gt0)[1] = 0x535310;
                        *(long *) &sp->prim = prim;
                        *(long *) &sp->rgbaq0 = ((long) a << 24) | 0x808080;
                        *(long *) &sp->uv0 = 0;
                        *(long *) &sp->uv1 = 0x4000400;

                        if (k == 0) {
                            x = zp->way ? 384 : -384;
                            y = by - 576;
                        } else {
                            x = zp->way ? 640 : -640;
                            y = by - 832;
                        }

                        *(long *) &sp->xyz0 = (bx + x - 512) | ((long) (y - 512) << 16) | 0x8700000000L;
                        *(long *) &sp->xyz1 = (bx + x + 512) | ((long) y << 16) | 0x8700000000L;
                        OT_REF(shadeOTP, sp, 4);
                        sp++;
                        ttAdd2OTZ(shadeOTZP, PRIO_ZN_LIGHT0 + 1, 1);
                    }
                }
            }

            l = zp->way >= 0 || zp == &zoneData[z->next[z->way]];

            *(long *) &sp->gt0 = dw0;
            ((long *) &sp->gt0)[1] = 0x535310;
            *(long *) &sp->prim = prim;
            a = l ? 128 : 64;
            *(long *) &sp->rgbaq0 = a | ((long) a << 8) | ((long) a << 16) | 0x80000000L;
            *(long *) &sp->uv0 = 0;
            *(long *) &sp->uv1 = 0x6000600;
            *(long *) &sp->xyz0 = (bx - 768) | ((long) (by - 768) << 16) | 0x8800000000L;
            *(long *) &sp->xyz1 = (bx + 768) | ((long) by << 16) | 0x8800000000L;
            OT_REF(shadeOTP, sp, 4);
            sp++;
            ttAdd2OTZ(shadeOTZP, PRIO_ZN_HOUSE + 1, 1);

            if (l) {
                *(long *) &sp->gt0 = dw0;
                ((long *) &sp->gt0)[1] = 0x535310;
                *(long *) &sp->prim = prim;
                a = zp->way < 0 ? lightHouse[z->way] : 128;
                *(long *) &sp->rgbaq0 = ((long) a << 24) | 0x808080;
                *(long *) &sp->uv0 = 0x1000180;
                *(long *) &sp->uv1 = 0x7000680;

                *(long *) &sp->xyz0 = (bx - 640) | ((long) (by - 896) << 16) | 0x8900000000L;
                *(long *) &sp->xyz1 = (bx + 640) | ((long) (by - 128) << 16) | 0x8900000000L;
                OT_REF(shadeOTP, sp, 4);
                sp++;
                ttAdd2OTZ(shadeOTZP, PRIO_ZN_LIGHT1 + 1, 1);
            }

            k = zp->id;
            if (k >= 0) {
                x = k % 6 * 640;
                y = k / 6 * 640;

                *(long *) &sp->gt0 = dw0;
                ((long *) &sp->gt0)[1] = 0x535310;
                *(long *) &sp->prim = prim;
                *(long *) &sp->rgbaq0 = 0x80808080;
                *(long *) &sp->uv0 = x | ((long) y << 16);
                *(long *) &sp->uv1 = (x + 640) | ((long) (y + 640) << 16);
                *(long *) &sp->xyz0 = (bx - 320) | ((long) (by - 320) << 16) | 0x8A00000000L;
                *(long *) &sp->xyz1 = (bx + 320) | ((long) by << 16) | 0x8A00000000L;
                OT_REF(shadeOTP, sp, 4);
                sp++;
                ttAdd2OTZ(shadeOTZP, PRIO_ZN_NAME + 1, 1);
            }

            if (zp == z) {
                x = bx + xRkt;
                y = by + yRkt / 2;

                *(long *) &sp->gt0 = dw0;
                ((long *) &sp->gt0)[1] = 0x535310;
                *(long *) &sp->prim = prim;
                *(long *) &sp->rgbaq0 = 0x80808080;
                *(long *) &sp->uv0 = 0;
                *(long *) &sp->uv1 = 0x8000800;
                *(long *) &sp->xyz0 = (x - 1024) | ((long) (y - 1088) << 16) | 0x8B00000000L;
                *(long *) &sp->xyz1 = (x + 1024) | ((long) (y - 64) << 16) | 0x8B00000000L;
                OT_REF(shadeOTP, sp, 4);
                sp++;
                ttAdd2OTZ(shadeOTZP, PRIO_ZN_ROCKET + 1, 1);

                *(long *) &sp->gt0 = dw0;
                ((long *) &sp->gt0)[1] = 0x535310;
                *(long *) &sp->prim = prim;
                *(long *) &sp->rgbaq0 = 0x80808080;
                *(long *) &sp->uv0 = 0;
                *(long *) &sp->uv1 = 0x3000300;
                *(long *) &sp->xyz0 = (x - 384) | ((long) (y - 800) << 16) | 0x8C00000000L;
                *(long *) &sp->xyz1 = (x + 384) | ((long) (y - 416) << 16) | 0x8C00000000L;
                OT_REF(shadeOTP, sp, 4);
                sp++;
                ttAdd2OTZ(shadeOTZP, PRIO_NX_BG, 1);
            }

            zp--;
            n--;
        }
        mx -= 1088;
    }

    for (i = 0; i < 2; i++) {
        a = lightHouse[i];
        if (z->way == i) {
            a += 8;
            if (a > 160) {
                a = 160;
            }
        } else {
            a -= 16;
            if (a < 0) {
                a = 0;
            }
        }
        lightHouse[i] = a;

        for (j = 0; j < 2; j++) {
            k = (frame << 6) - j * 512;
            a = sini(k & 0x7FF) / 16;
            if (a >= 256) {
                a = 255;
            }
            if (a < 0) {
                a = 0;
            }
            lightWay[j] = a;
        }
    }

    sp = &sp[DispPadTutorial(shadeOTP, sp, 4, 392, 2880, 140, 463, 128)];
}

/*
================
putResult
================
*/
static SPRITEu *putResult(ttOT *otp, SPRITEu *sp, STRING *str, int z, int hit)
{
    unsigned char *ap;
    unsigned char *cp;
    int i;
    int j;
    int n;
    int x;
    int y;
    int a;

    n = str->n;
    x = str->x;
    y = str->y;

    ap = str->a;
    cp = str->str;

    hit -= 512;

    for (i = 0; i < n;) {
        j = *cp++;
        if (j < 32) {
            continue;
        }

        a = *ap;

        if (x < hit) {
            a = 0;
        } else {
            a += 8;
            if (a > 128) {
                a = 128;
            }
        }
        x += PutFont32(otp, sp, j, x, y, z, a);

        if (j != 32) {
            *ap++ = a;
            sp++;
            i++;
        }
    }
    return sp;
}

/*
================
InitTextureZoneSelect
================
*/
int InitTextureZoneSelect(int bp, char **buf)
{
    TEXTRENV *tp;
    int i;
    int j;
    int k;

    k = 0;

    tp = texZone;

    for (i = 0; i <= 16; i++, tp++) {
        j = LoadTexture(tp, RF_nextrom, i + 34, buf);

        tp->tex01.TBP0 = tp->bbb0.DBP = bp;

        tp->tex01.CBP = tp->bbb1.DBP = tp->pBlock + bp;

        if (i) {
            bp += tp->pBlock + tp->cBlock;
        } else {
            *(long *) &tp->reg0 = 0x28000000300L;

            tp->gt2.NLOOP = 30720;

            tp->pBlock = Tim2CalcBufSize(19, 768, 640);

            tp->tex01.TBW = tp->bbb0.DBW = 12;

            tp->tex01.CBP = tp->bbb1.DBP = tp->pBlock + bp;
        }
    }

    return bp;
}

/*
================
InitTextureNextDemo
================
*/
int InitTextureNextDemo(int bp, char **buf)
{
    TEXTRENV *tp;
    int i;
    int j;
    int k;

    k = 0;

    tp = texCpu;

    j = LoadTexture(tp, RF_nextrom, 13, buf);
    if (j > k) {
        k = j;
    }
    tp->tex01.TBP0 = tp->bbb0.DBP = bp;

    tp->tex01.CBP = tp->bbb1.DBP = tp->pBlock + bp;

    tp++;

    for (i = 0; i < 20; i++, tp++) {
        j = LoadTexture(tp, RF_nextrom, i + 14, buf);
        if (j > k) {
            k = j;
        }

        tp->tex01.TBP0 = tp->bbb0.DBP = bp;

        tp->tex01.CBP = tp->bbb1.DBP = tp->pBlock + bp;
    }

    return bp;
}

/*
================
InitNextEnemy
================
*/
void InitNextEnemy(void)
{
    nextRound = 0;

    plp = pl;

    enemy = pl2dmTbl[roundCpuPlayer[nextRound]];
}

/*
================
InitNextTexture
================
*/
void InitNextTexture(void)
{
    static int next1stFlag = 0;
    TEXTRENV *tp;
    char *buf;
    int bp;
    int b;    // unused in the original as well
    int max;    // unused in the original as well
    int i;
    int j;
    int k;

    k = 0;

    if (next1stFlag) {
        return;
    }
    next1stFlag = 1;

    initRacFile(RF_nextrom);

    buf = (char *) pTexNext;

    bp = 14460;

    InitTextureZoneSelect(bp, &buf);

    InitTextureNextDemo(bp, &buf);

    tp = texClear;
    for (i = 0; i < 3; i++, tp++) {
        j = LoadTexture(tp, RF_nextrom, i, &buf);
        if (j > k) {
            k = j;
        }

        tp->tex01.TBP0 = tp->bbb0.DBP = bp;

        tp->tex01.CBP = tp->bbb1.DBP = tp->pBlock + bp;
    }

    tp = texWall;
    for (i = 0; i < 10; i++, tp++) {
        j = LoadTexture(tp, RF_nextrom, i + 3, &buf);
        if (j > k) {
            k = j;
        }
        tp->tex01.TBP0 = tp->bbb0.DBP = bp;

        tp->tex01.CBP = tp->bbb1.DBP = tp->pBlock + bp;
    }

    initRacFile(RF_nextrom);
}

/*
================
clearBgmLoadTask
================
*/
static void clearBgmLoadTask(void)
{
    ttDelayTask(10);
    loadBgm(BGM_CPU, 2);
    clearBgmFlag = -1;
}

/*
================
clearDemo

The result of a zone: the time, the bonus for it, and the score.
================
*/
static void clearDemo(void)
{
    static STRING strTbl[5] = {
        { 5, 4608, 1600, { 0 }, "SCORE" },
        { 11, 2304, 3072, { 0 }, "TIME BONUS IS" },
        { 10, -256, 3840, { 0 }, "0123456789" },
        { 11, 2560, 4736, { 0 }, "PASSAGE TIME" },
        { 10, 2816, 5504, { 0 }, "12 MIN 34 SEC" }
    };
    TEXTRENV *tp;
    TEXTRENV *tb;
    SPRITEu *sp;
    SPRITEu *s;
    RSPRITEu *rp;
    RSPRITEu *r;
    unsigned long dw0;
    unsigned long dw1;
    unsigned long dw2;
    int bonus;
    int min;
    int sec;
    int ptn;    // unused in the original as well
    int frCnt;
    int wait;
    int bgmCnt;
    int closeFlag;
    int zoneBgmCnt;
    int x;
    int y;
    int i;
    int j;
    int k;
    int l;
    int n;
    int nn;

    frCnt = 0;
    wait = 300;

    if ((p1ClearFlag | p1WinFlag) != 0) {
        i = 1;
        ttStartTask(TGROUP, clearBgmLoadTask, 0, 4096, TPRIO);

        transDelayFunc = NULL;
    } else {
        i = 0;
    }
    clearBgmFlag = i;

    i = gameStatus.roundTimer;
    if (i > 359940) {
        i = 359940;
    }
    min = i / 3600;
    sec = i % 3600 / 60;

    i -= 300;

    bonus = 500000 - (i >= 0 ? i * 200 : 0);

    if (bonus < 0) {
        bonus = 0;
    }

    if (bonus > 0) {
        i = sprintf((char *) strTbl[2].str, "%d", bonus);
        for (j = n = 0; j < i; j++) {
            k = strTbl[2].str[j];
            if (k == 49) {
                n += 368;
            } else if (k == 52) {
                n += 496;
            } else {
                n += 512;
            }
        }
    } else {
        i = sprintf((char *) strTbl[2].str, "NO BONUS") - 1;
        n = 3840;
    }
    strTbl[2].n = i;
    strTbl[2].x = 7680 - n;

    i = sprintf((char *) strTbl[4].str, "%d MIN %d SE", min, sec);
    strTbl[4].str[i + 1] = 67;
    i++;
    for (j = n = 0, l = 0; j < i; j++) {
        k = strTbl[4].str[j];
        if (k == 32) {
            n += 256;
            l++;
        } else if (k == 49) {
            n += 368;
        } else if (k == 52) {
            n += 496;
        } else if (k == 73) {
            n += 304;
        } else if (k == 77) {
            n += 640;
        } else {
            n += 512;
        }
    }
    strTbl[4].n = i - l;
    strTbl[4].x = 8192 - n;

    tb = &texWall[player];
    tp = texClear;

    sp = ttMalloc(8192);
    FlushCache(0);

    dw0 = 0x6400000000008001L;

    dw1 = ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | 0x8D00000000L;
    dw2 = ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | 0x8D00000000L;

    s = sp;
    for (i = 2; i > 0; i--) {
        *(long *) &s->gt0 = dw0;
        ((long *) &s->gt0)[1] = 0x535310;

        *(long *) &s->prim = 342;
        *(long *) &s->rgbaq0 = 0x80808080;
        *(long *) &s->uv0 = 0;
        *(long *) &s->uv1 = 0x20001400;

        *(long *) &s[1].gt0 = dw0;
        ((long *) &s[1].gt0)[1] = 0x535310;

        *(long *) &s[1].prim = 342;
        *(long *) &s[1].rgbaq0 = 0x80808080;
        *(long *) &s[1].uv0 = 5120;
        *(long *) &s[1].xyz0 = dw1;
        *(long *) &s[1].uv1 = 0x20002800;
        *(long *) &s[1].xyz1 = dw2;

        s += 2;
    }

    closeFlag = 1;
    for (i = 5120; i > 0 || clearBgmFlag > 0; i -= 384) {
        setDefaultEnv(shadeOTP);
        ttAdd2OTZ(shadeOTZP, PRIO_CL_BG, 1);

        OT_DATA(shadeOTP, &nxTexDefEnv, 8);
        ttAdd2OTZ(shadeOTZP, PRIO_CL_BG, 1);

        nn = SetTexture(shadeOTP, tb, PRIO_CL_BG + 1, 0);

        s = sp + (frameNo ? 2 : 0);

        x = (FB_CENTER_X << 4) - 5120;
        y = (FB_CENTER_Y << 4) - 2048;

        if (i <= 0) {
            i = 0;

            if (closeFlag) {
                SE_ON(SE_CPU_DOOR_CLOSE);
                closeFlag = 0;
            }
        }

        k = x - i;
        *(long *) &s->xyz0 = k | ((long) y << 16) | 0x8D00000000L;
        *(long *) &s->xyz1 = (k + 5120) | ((long) (y + 4096) << 16) | 0x8D00000000L;
        OT_REF(shadeOTP, s, 4);
        s++;

        k = x + i + 5120;
        *(long *) &s->xyz0 = k | ((long) y << 16) | 0x8D00000000L;
        *(long *) &s->xyz1 = (k + 5120) | ((long) (y + 4096) << 16) | 0x8D00000000L;
        OT_REF(shadeOTP, s, 4);

        ttAdd2OTZ(shadeOTZP, nn, 2);

        ttDelayTask(1);
    }

    if (closeFlag) {
        SE_ON(SE_CPU_DOOR_CLOSE);
    }

    nextStatus++;

    bgmCnt = 300;
    if (clearBgmFlag < 0) {
        seq_on(SEQ_CPU, 1, playSeq, sequence);
    }

    if (zoneFlag == 0) {
        if (clearBgmFlag == 0) {
            nextLoadStatus = 0;
        }

        transDelayFunc = NULL;
    }

    zoneBgmCnt = 15;

    switch (gameStatus.mode) {
    case CPU_TAISEN:
        ChangeEnemyColor();

        if (p1WinFlag) {
            if (cpuFlag) {
                InitNext();
            }
            goto score;
    case HITORI_DE_PUZZLE:
            if (p1ClearFlag) {
            score:
                addScore(plp, bonus / 10);
                break;
            }
        }
        // fall through
    case FUTARI_DE_TAISEN:
    default:
        divideSpd = 384;
        nextLoadStatus = 0;

        transDelayFunc = nowLoading;

        StopSelBgm();
        break;
    }

    rp = ttMalloc(5952);
    FlushCache(0);

    dw1 = 0xA400000000008001L;

    s = sp;
    r = rp;
    for (i = 2; i > 0; i--) {
        for (j = 0; j < 64; j++, s++) {
            *(long *) &s->gt0 = dw0;
            ((long *) &s->gt0)[1] = 0x535310;

            *(long *) &s->prim = 342;
            *(long *) &s->rgbaq0 = 0x80808080;

            if (j < 2) {
                *(long *) &s->uv0 = 0;
                *(long *) &s->uv1 = 0x20002800;
            }
        }

        for (j = 0; j < 31; j++, r++) {
            *(long *) &r->gt0 = dw1;
            ((long *) &r->gt0)[1] = 0x5353535310L;

            *(long *) &r->prim = 340;
            *(long *) &r->rgbaq0 = 0x80808080;

            if (j == 0) {
                *(long *) &r->uv0 = 0;
                *(long *) &r->uv1 = 3072;
                *(long *) &r->uv2 = 0xA000000;
                *(long *) &r->uv3 = 0xA000C00;
            } else {
                *(long *) &r->uv0 = 3072;
                *(long *) &r->uv1 = 4096;
                *(long *) &r->uv2 = 0x4000C00;
                *(long *) &r->uv3 = 0x4001000;
            }
        }
    }
    {
        static const short beadsTbl[5][2] = {
            { 1856, 10 },
            { 3328, 15 },
            { 4096, 20 },
            { 4992, 25 },
            { 5760, 30 }
        };
        BEADS *bb;
        BEADS *b;

        bb = ttMalloc(240);
        FlushCache(0);

        for (b = bb, i = 0; i < 30; i++, b++) {
            j = i % 6;
            k = i / 6;

            b->x = 10752;
            b->y = beadsTbl[k][0];
            b->z = 5 - j;
            b->a = -128 - j * 24;
            b->wait = beadsTbl[k][1] + j * 2;
        }

        do {
            if (clearBgmFlag) {
                if (bgmCnt > 0) {
                    if (--bgmCnt <= 0) {
                        stopBgm(BGM_CPU);
                        clearBgmFlag = 0;
                        if (zoneFlag == 0) {
                            nextLoadStatus = 0;
                        }
                    }
                }
            }
            RefugeFrame(shadeOTP);

            setDefaultEnv(shadeOTP);
            ttAdd2OTZ(shadeOTZP, PRIO_CL_BG, 1);

            OT_DATA(shadeOTP, &nxTexDefEnv, 8);
            ttAdd2OTZ(shadeOTZP, PRIO_CL_BG, 1);

            nn = SetTexture(shadeOTP, tb, PRIO_CL_BG + 1, 0);

            s = sp + (frameNo ? 64 : 0);

            *(long *) &s->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | 0x8D00000000L;
            *(long *) &s->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | 0x8D00000000L;
            OT_REF(shadeOTP, s, 4);
            s++;
            ttAdd2OTZ(shadeOTZP, nn, 1);

            switch (gameStatus.mode) {
            case HITORI_DE_PUZZLE:
                if (p1ClearFlag) {
                    break;
                }
                goto divide;
            case CPU_TAISEN:
                if (p1WinFlag) {
                    break;
                }
                // fall through
            case FUTARI_DE_TAISEN:
                goto divide;
            default:
                break;
            }

            nn = SetTexture(shadeOTP, &tp[2], PRIO_CL_FRAME, 0);
            s->rgbaq0.A = frCnt;
            *(long *) &s->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | 0x8D00000000L;
            *(long *) &s->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | 0x8D00000000L;
            OT_REF(shadeOTP, s, 4);
            s++;
            ttAdd2OTZ(shadeOTZP, nn, 1);
            if (frCnt > 0) {
                frCnt += 4;
                if (frCnt > 128) {
                    frCnt = 128;
                }
            }

            nn = SetTexture(shadeOTP, tp, PRIO_CL_RESULT, 0);
            for (b = bb, i = 0; i < 5; i++, b += 6) {
                s = putResult(shadeOTP, s, &strTbl[i], nn, b->x);
            }

            nn = SetTexture(shadeOTP, &tp[1], PRIO_CL_BEADS, 0);

            r = rp + (frameNo ? 31 : 0);

            i = nextStatus;
            if (i < 2) {
                r++;
                nn++;

                n = 30;
                for (b = bb, i = n; i > 0; i--, r++, b++) {
                    if (b->wait > 0) {
                        b->wait--;
                    } else {
                        j = b->z + nn;
                        PutRSPRITE(shadeOTP, r, b->x, b->y, j, b->a, 0, 512, 512, 1024, 1024);
                        ttAdd2OTZ(shadeOTZP, j, 1);

                        b->x -= 320;
                        if (b->x < 1536) {
                            b->x = 1536;
                        }
                        if (b->x <= 1536) {
                            b->y -= 320;
                            if (b->y < 1856) {
                                b->y = 1856;
                                n--;
                            }
                        }
                    }
                }
                if (n <= 24) {
                    if (frCnt == 0) {
                        frCnt++;
                    }
                }

                if (n <= 0) {
                    *(short *) &bb->z = 0;
                    bb->y = 1024;
                    nextStatus++;
                }
            } else if (i < 3) {
                int si;
                int cs;
                int x;
                int y;

                if (*(short *) &bb->z >= 4096) {
                    PutRSPRITE(shadeOTP, r, 1536, 1856, nn, 128, 0, 1536, 1280, 3072, 2560);
                    ttAdd2OTZ(shadeOTZP, nn, 1);
                }
                r++;
                nn++;

                for (i = 0; i < 6; i++) {
                    k = i * 4096 / 6;
                    si = sini(k);
                    cs = sini(k + 1024);
                    n = *(short *) &bb->z * 960 / 4096;

                    for (j = 0; j < 5; j++, r++) {
                        x = cs * n / 4096;
                        y = si * n / 4096;
                        x = x * j / 4 + 1536;
                        y = y * j / 4 + 1856;
                        PutRSPRITE(shadeOTP, r, x, y, nn, 128, k, 512, (bb->y / 2), 1024, bb->y);
                        ttAdd2OTZ(shadeOTZP, nn, 1);
                    }
                }

                j = *(short *) &bb->z;
                if (j < 4096) {
                    *(short *) &bb->z = j + 256;
                } else if (bb->y > 0) {
                    bb->y -= 64;
                } else {
                    *(short *) &bb->z = 0;
                    bb->y = 0;
                    nextStatus++;
                }
            } else if (i <= 4) {
                j = *(short *) &bb->z;
                PutRSPRITE(shadeOTP, r, 1536, 1856, nn, 128, j, 1536, 1280, 3072, 2560);
                ttAdd2OTZ(shadeOTZP, nn, 1);
                *(short *) &bb->z = j + bb->y;

                if (bb->y < 68) {
                    bb->y += 2;
                }
                if (i < 4) {
                    if (wait-- <= 0) {
                        bb->wait = 0;

                        j = (cpuFlag | zoneFlag) != 0 ? 2 : 1;
                        nextStatus += j;

                        if (zoneFlag) {
                            InitZone();

                            StartSelBgm(BGM_SELECT2);

                            transDelayFunc = NULL;
                        }
                    }
                } else {
                    divideSpd = 384;
                }
            } else if (i < 6) {
                int x;
                int y;
                int w;
                int h;

                OT_DATA(shadeOTP, tex1Reg, 2);
                ttAdd2OTZ(shadeOTZP, nn++, 1);

                i = bb->wait;
                if (i > 4096) {
                    i = 4096;
                }
                x = i * 3584 / 4096 + 1536;
                y = i * 2240 / 4096 + 1856;
                w = i * 6 + 3072;
                h = i * 5 + 2560;
                j = *(short *) &bb->z;
                PutRSPRITE(shadeOTP, r, x, y, nn, 128, j, w / 2, h / 2, w, h);
                r++;
                ttAdd2OTZ(shadeOTZP, nn++, 1);
                *(short *) &bb->z = j + bb->y;

                if (bb->y < 136) {
                    bb->y += 4;
                }

                j = i / 32;
                r->prim.TME = 0;
                *(long *) &r->rgbaq0 = ((long) j << 24) | 0xC764FD;
                *(long *) &r->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                        | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | ((long) nn << 32);
                *(long *) &r->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
                        | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | ((long) nn << 32);
                *(long *) &r->xyz2 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                        | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | ((long) nn << 32);
                *(long *) &r->xyz3 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
                        | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | ((long) nn << 32);
                OT_REF(shadeOTP, r, 6);
                ttAdd2OTZ(shadeOTZP, nn, 1);

                if (bb->wait < 4096) {
                    bb->wait += 136;
                }

                if (zoneFlag && i >= 2048) {
                    MaskZone();
                    PutZone();
                }

                if (i >= 4096) {
                    nextStatus = 6;
                }
            }

        divide:
            DivideScreen();

            ttDelayTask(1);
        } while (nextStatus < 6);

        ttFree(bb);
    }

    ttFree(sp);
    ttFree(rp);
}

/*
================
ZoneSelect

Lets the player choose the way.
================
*/
void ZoneSelect(void)
{

    SPRITEu pkt[2];    // unused in the original as well
    SPRITEu *sp;
    ZONE *zp;
    int bgm;
    int x;
    int y;    // unused in the original as well
    int i;
    int j;
    int k;
    int wait;

    bgm = 30;

    zp = &zoneData[nowZone];

    do {
        RefugeFrame(shadeOTP);

        i = nextStatus;
        if (i < 7) {
            setDefaultEnv(shadeOTP);
            ttAdd2OTZ(shadeOTZP, PRIO_CL_BG, 1);

            sp = &pkt[frameNo];

            *(long *) &sp->gt0 = 0x6400000000008001L;
            ((long *) &sp->gt0)[1] = 0x535310;

            *(long *) &sp->prim = 262;
            *(long *) &sp->rgbaq0 = 0x80C764FD;
            *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | 0x8D00000000L;
            *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | 0x8D00000000L;
            OT_REF(shadeOTP, sp, 4);
            ttAdd2OTZ(shadeOTZP, PRIO_CL_BG, 1);

            i = MaskZone();
            PutZone();

            if (i) {
                nextStatus++;
            }
        } else if (i < 8) {
            PutZone();

            i = key->rawData;
            j = key->just;

            if (bgmStatus != BGM_SELECT2) {
                i = j = 0;
            }
            if (i & 0xA000) {
                if (i & 0x8000) {
                    k = zp->way != 0;
                    zp->way = 0;
                } else {
                    k = zp->way == 0;
                    zp->way = 1;
                }

                // RULE-EXCEPTION: R35, no braces: with them the r of SE_ON shares its place on the stack with another
                // one
                if (k)
                    SE_ON(SE_CURSOR);
            }

            k = gameStatus.secretCharFg ? 10 : 8;

            if (j & 0x5000) {
                SE_ON(SE_CURSOR);

                if (j & 0x1000) {
                    player--;
                    if (player < 0) {
                        player = k - 1;
                    }
                } else {
                    player++;
                    if (k - 1 < player) {
                        player = 0;
                    }
                }
            }

            if ((PADdetermine | 0x800) & i) {
                SE_ON(SE_DETERMINE);

                x = zp->way ? 1088 : -1088;
                j = 60;

                wait = 120;

                plp->type = dm2plTbl[player];
                plp->color = (i >> 11) & 1;

                i = zp->next[zp->way];
                gameStatus.zone = zoneData[i].id;

                nextStatus++;
            }
        } else if (i <= 8) {
            PutZone();

            if (j > 0) {
                j--;
                i = 60 - j;

                xRkt = x * i / 60;
                yRkt = i * -2176 / 60;
            } else if (wait-- <= 0) {
                divideSpd = 384;
            }

            if (bgm > 0) {
                if (--bgm <= 0) {
                    nextLoadStatus = 0;

                    transDelayFunc = nowLoading;

                    StopSelBgm();
                }
            }
        }

        DivideScreen();

        ttDelayTask(1);
    } while (nextStatus < 10);

    ttFree(transBuf);
    ttFree(circleBuf);
}

/*
================
NextEnemy

Shows the next opponent.
================
*/
void NextEnemy(void)
{

    static const int nameWidth[10] = { 1280, 2048, 1920, 2176, 1664, 1408, 1664, 2176, 1920, 1664 };
    static const int nameVoice[10] = { SE_EV1_MOG, SE_EV1_CATCH_KUN, SE_EV1_PINKY, SE_EV1_PUKADON, SE_EV1_MISST,
            SE_EV1_MR_A, SE_EV1_WOLO, SE_EV1_TOM, SE_EV1_FUNGILA, SE_EV1_KATZE };
    static SPRITEu pkt[3];
    TEXTRENV *tp;
    TEXTRENV *tc;
    TEXTRENV *tn;
    SPRITEu *sp;
    u_long128 *cp;
    unsigned long dw0;
    int rx;
    int wait;
    int seCnt;
    int seVoice;
    int tomyumWait;
    int x;
    int y;
    int a;
    int w;
    int r0;
    int r1;
    int i;
    int j;
    int k;
    int nn;
    int n;
    int nMax;

    tp = texCpu;

    nMax = 0;

    i = enemy + 1 + pl[1].color * 10;

    tc = &tp[i];

    tn = &pcTexEnv[enemy + 47];

    r0 = 10240;
    r1 = 1024;

    rx = 8544;

    seCnt = 90;

    seVoice = nameVoice[enemy];

    if (enemy != 7) {
        tomyumWait = 0;
    } else {
        tomyumWait = 50;
    }

    do {
        if (seCnt > 0) {
            // RULE-EXCEPTION: R35, no braces: with them the r of SE_ON shares its place on the stack with another one
            if (--seCnt <= 0)
                SE_ON(SE_CPU_VS_DISP);
        }

        RefugeFrame(shadeOTP);

        setDefaultEnv(shadeOTP);
        ttAdd2OTZ(shadeOTZP, PRIO_NX_BG, 1);
        n = 0;

        OT_DATA(shadeOTP, &nxTexDefEnv, 8);
        nn = 463;
        ttAdd2OTZ(shadeOTZP, nn++, 1);

        i = nextStatus;

        dw0 = 0x6400000000008001L;
        sp = pkt;
        cp = circleBuf;

        if (i < 8) {
            *(long *) &sp->gt0 = dw0;
            ((long *) &sp->gt0)[1] = 0x535310;

            *(long *) &sp->prim = 262;
            *(long *) &sp->rgbaq0 = 0x8000FFFF;
            *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | ((long) nn << 32);
            *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | ((long) nn << 32);
            OT_REF(shadeOTP, sp, 4);
            sp++;
            n++;
            ttAdd2OTZ(shadeOTZP, nn++, 1);
        }
        if (i > 6) {
            j = enemyCol[enemy];
            DispCircle(shadeOTP, cp, 48, (FB_CENTER_X << 4) + 2400, (FB_CENTER_Y << 4) + 592, nn, r0, j, 0, nn);
            cp += 60;
        }

        nn = SetTexture(shadeOTP, tp, PRIO_NX_TITLE, 0);
        *(long *) &sp->gt0 = dw0;
        ((long *) &sp->gt0)[1] = 0x535310;

        *(long *) &sp->prim = 342;
        *(long *) &sp->rgbaq0 = 0x80808080;
        *(long *) &sp->uv0 = 0;
        *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + -1280u) << 16) | ((long) nn << 32);
        *(long *) &sp->uv1 = 0x8001540;
        *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 320)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + -256u) << 16) | ((long) nn << 32);
        OT_REF(shadeOTP, sp, 4);
        sp++;
        n++;
        ttAdd2OTZ(shadeOTZP, nn, 1);

        nn = 503;
        for (j = 0; j < 5; j++) {
            if (j) {
                k = j - 1;
                x = k * 800 + 800;

                if (x > 7520 - rx) {
                    continue;
                }
                y = k & 1 ? 5760 : 4800;
                k = 320;
            } else {
                x = 7520 - rx;
                y = 5280;
                k = r1;
            }

            nn = DispCircle(shadeOTP, cp, 48, (FB_CENTER_X << 4) - 5120u + x, (FB_CENTER_Y << 4) - 2048u + y / 2, nn,
                    k, 0x80FFFFFF, 0, nn);
            cp += 60;
        }

        if (i < 7) {
            DispCircle(shadeOTP, cp, 48, (FB_CENTER_X << 4) + 2400, (FB_CENTER_Y << 4) + 592, 493, r0, 0x80C764FD, 0,
                    PRIO_NX_BG2);

            rx -= 284;
            if (rx < 0) {
                rx = 0;
            }

            if (rx <= 0) {
                r0 -= 341;
                if (r0 < 0) {
                    nextStatus++;
                }
            }
        } else if (i < 8) {
            r1 += 34;
            if (r1 > 2048) {
                r1 = 2048;
            }

            if (r1 >= 2048) {
                r0 += 341;
                if (r0 >= 10240) {
                    a = 0;
                    wait = 60;

                    nextStatus++;
                }
            }
        } else if (i <= 8) {
            a++;
            if (a > 128) {
                a = 128;
            }

            if (a < 32) {
                x = (krand() & 0x30) - 32;
                y = 0;
            } else {
                x = y = 0;
            }
            x = (FB_CENTER_X << 4) + 352 + x;
            y = (FB_CENTER_Y << 4) - 2048u + (y + 3232) / 2;

            if (a >= 64 && seVoice >= 0) {
                SE_ON(seVoice);
                seVoice = -1;
            }

            if (seVoice < 0) {
                if (tomyumWait > 0) {
                    if (--tomyumWait <= 0) {
                        SE_ON(SE_EV1_YUM);
                    }
                }
            }

            nn = SetTexture(shadeOTP, tc, PRIO_NX_CHAR, 0);
            *(long *) &sp->gt0 = dw0;
            ((long *) &sp->gt0)[1] = 0x535310;

            *(long *) &sp->prim = 342;
            *(long *) &sp->rgbaq0 = ((long) a << 24) | 0x808080;
            *(long *) &sp->uv0 = 0;
            *(long *) &sp->xyz0 = x | ((long) y << 16) | 0x20B00000000L;
            *(long *) &sp->uv1 = 0x10001000;
            *(long *) &sp->xyz1 = (x + 4096) | ((long) (y + 2048) << 16) | 0x20B00000000L;
            OT_REF(shadeOTP, sp, 4);
            ttAdd2OTZ(shadeOTZP, nn, 1);
            sp++;
            n++;

            w = nameWidth[enemy];
            nn = SetTexture(shadeOTP, tn, PRIO_NX_CHAR, 0);
            *(long *) &sp->gt0 = dw0;
            ((long *) &sp->gt0)[1] = 0x535310;

            *(long *) &sp->prim = 342;
            *(long *) &sp->rgbaq0 = ((long) a << 24) | 0x808080;
            *(long *) &sp->uv0 = 0;
            *(long *) &sp->uv1 = w | 0x2000000;
            *(long *) &sp->xyz0 = (x + 512 - w) | ((long) (y + 1536) << 16) | 0x20B00000000L;
            *(long *) &sp->xyz1 = (x + 512) | ((long) (y + 1792) << 16) | 0x20B00000000L;
            OT_REF(shadeOTP, sp, 4);
            ttAdd2OTZ(shadeOTZP, nn, 1);
            n++;

            if (a >= 128) {
                if (wait-- <= 0) {
                    divideSpd = 384;
                }
            }
        }

        DivideScreen();

        ttDelayTask(1);
    } while (nextStatus < 10);

    ttFree(circleBuf);
}

/*
================
ChangeEnemyColor

A computer that plays the player's character gets the other colour.
================
*/
void ChangeEnemyColor(void)
{
    PL *ep;

    if (gameStatus.mode == CPU_TAISEN) {
        ep = &pl[(plp->side + 1) & 1];
        ep->color = plp->type == roundCpuPlayer[nextRound] ? (plp->color + 1) & 1 : 0;
    }
}

/*
================
InitNext
================
*/
void InitNext(void)
{
    circleBuf = ttMalloc(5760);
    FlushCache(0);

    ChangeEnemyColor();
}

/*
================
nextDemoCtrlTask
================
*/
static void nextDemoCtrlTask(void)
{
    clearDemo();

    if (cpuFlag) {
        NextEnemy();
    } else if (zoneFlag) {
        ZoneSelect();
    }

    transDelayFunc = nowLoading;
}

/*
================
InitNextDemo
================
*/
void InitNextDemo(PL *p)
{
    nextStatus = 0;

    nextLoadStatus = -1;

    p1WinFlag = !(gameStatus.mode != CPU_TAISEN || p->side == gameStatus.loser);
    cpuFlag = p1WinFlag ? nextRound < 10 : 0;

    zoneFlag = gameStatus.mode == HITORI_DE_PUZZLE
            ? !(nextRound <= 4 || gameStatus.zone >= 20 || gameStatus.submode == SM_TRAINING) : 0;

    p1ClearFlag = !(gameStatus.mode || gameStatus.roundClearFg == 0);

    plp = p;
    key = inkeyP[p->side];
    player = p->type;

    player = pl2dmTbl[player];

    enemy = pl2dmTbl[roundCpuPlayer[nextRound]];

    divide = 0;
    divideSpd = 0;
}

/*
================
StartNextDemo
================
*/
void StartNextDemo(PL *p)
{
    nextRound = gameStatus.round + 1;

    InitNextDemo(p);

    ttStartTask(TGROUP, nextDemoCtrlTask, 0, 8192, TPRIO);
}
