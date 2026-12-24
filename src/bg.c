// bg.c -- the background of each zone: a picture, and in front of it something that moves

#include "common.h"

// The original's own names, from the debug info
enum {
    BG_NORMAL, BG_SCROLL, BG_RASTER, BG_GOURAU
};

enum {
    GM_CLOUD
};

static void normalBG(void);
static void gourauBG(void);
static void scrollBG(void);
static void debugScrollGM(void);
static void rasterBG(void);
static void constellationGM(void);
static void initConstellationGM(void);
static void blueskyGM(void);
static void initBlueskyGM(void);
static void forkGM(void);
static void initForkGM(void);
static void smokeGM(void);
static void initSmokeGM(void);
static void qixGM(void);
static void initQixGM(void);
static void rippleGM(void);
static void initRippleGM(void);
static void monoGM(void);
static void initMonoGM(void);
static void fogGM(void);
static void initFogGM(void);
static void forestGM(void);
static void initForestGM(void);
static void buildGM(void);
static void initBuildGM(void);
static void rotateGM(void);
static void initRotateGM(void);
static void allstarGM(void);
static void initAllstarGM(void);
static void tripicGM(void);
static void initTripicGM(void);
static void nazcaGM(void);
static void initNazcaGM(void);
static void coinGM(void);
static void initCoinGM(void);
static void keyboardGM(void);
static void initKeyboardGM(void);
static void rocketGM(void);
static void initRocketGM(void);
static void solarGM(void);
static void initSolarGM(void);
static void gearGM(void);
static void initGearGM(void);
static void orbitGM(void);
static void initOrbitGM(void);
static void moeGM(void);
static void initMoeGM(void);
static void stampGM(void);
static void initStampGM(void);
static void flowerGM(void);
static void initFlowerGM(void);
static void heelGM(void);
static void initHeelGM(void);
static void colorGM(void);
static void initColorGM(void);
static void chakkunGM(void);
static void initChakkunGM(void);
static void polkaGM(void);
static void initPolkaGM(void);

static RomFile *bgRom = NULL;
static RomFile *bgRomOld = NULL;
static ALPHAENV gmAlphaEnv = {
    { 4, 1, 0, 0, 0, 0, 0, 1, 14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 1, 0, 1, 0, 0, 0 }, 66,
    { 0, 0 }, 74, { 0, 0, 0, 0, 0, 0 }, 59, { 0, 0 }, 73
};
static float Q = 1024.0f;
static const float shiftQ[] = { 1.0f, 2.0f, 4.0f, 8.0f, 16.0f, 32.0f, 64.0f, 128.0f, 256.0f, 512.0f, 1024.0f };
static const struct zonetbl zoneTbl[] = {
    { BG_NORMAL, 3, -1, 2, RF_bg00rom },
    { BG_SCROLL, 0, 0, 2, RF_bg01rom },
    { BG_NORMAL, 21, -1, 2, RF_bg02rom },
    { BG_GOURAU, 19, -1, 2, RF_bg03rom },
    { BG_GOURAU, 15, -1, 3, RF_bg04rom },
    { BG_NORMAL, -1, -1, 1, RF_bg05rom },
    { BG_NORMAL, -1, -1, 1, RF_bg06rom },
    { BG_NORMAL, 18, -1, 7, RF_bg07rom },
    { -1, 25, -1, 3, RF_bg08rom },
    { BG_NORMAL, 9, -1, 2, RF_bg09rom },
    { BG_NORMAL, 23, -1, 1, RF_bg10rom },
    { BG_NORMAL, 22, -1, 6, RF_bg11rom },
    { BG_GOURAU, 14, -1, 4, RF_bg12rom },
    { -1, 12, -1, 3, RF_bg13rom },
    { BG_NORMAL, 8, -1, 2, RF_bg14rom },
    { BG_NORMAL, 5, -1, 1, RF_bg15rom },
    { BG_NORMAL, 4, -1, 1, RF_bg16rom },
    { BG_NORMAL, -1, -1, 1, RF_bg17rom },
    { BG_NORMAL, 17, -1, 4, RF_bg18rom },
    { BG_NORMAL, 16, -1, 5, RF_bg19rom },
    { BG_SCROLL, 2, 1, 2, RF_bg20rom },
    { BG_GOURAU, 24, -1, 4, RF_bg21rom },
    { BG_SCROLL, 13, 2, 5, RF_bg22rom },
    { BG_GOURAU, 1, -1, 1, RF_bg23rom },
    { -1, 12, -1, 3, RF_bg24rom },
    { BG_NORMAL, 11, -1, 2, RF_bg25rom },
    { BG_GOURAU, 20, -1, 4, RF_bg26rom },
    { BG_NORMAL, 7, -1, 2, RF_bg27rom },
    { -1, 4, -1, 0, NULL },
    { -1, 10, -1, 1, RF_bg01rom }
};
static const char classicZoneTbl[] =
        { 20, 15, 23, 1, 18, 12, 25, 21, 6, 22, 16, 4, 24, 19, 14, 3, 10, 5, 17, 13, 26, 0, 9, 7, 2, 11, 27, 8 };
static const char cpuRoundTbl[] = { 3, 10, 4, 15, 23, 12, 8, 0, 1, 26 };
static const char battleZoneTbl[] = { 0, 1, 2, 3, 4, 8, 10, 11, 12, 13, 14, 15, 16, 17, 18, 20, 23, 24, 26 };
static const struct texdata texData[] = {
    { 640.0f, 1024.0f, 0, 0, 10240, 8192 },
    { 640.0f, 256.0f, 0, 0, 10240, 4096 },
    { 640.0f, 352.0f, 0, 0, 10240, 5632 }
};
static const struct bgtbl bgTbl[] = {
    { normalBG, 64 },
    { scrollBG, 256 },
    { rasterBG, 16448 },
    { gourauBG, 96 }
};
static const struct gmtbl gmTbl[] = {
    { initConstellationGM, constellationGM, 576 },
    { initBlueskyGM, blueskyGM, 832 },
    { initForkGM, forkGM, 448 },
    { initSmokeGM, smokeGM, 16384 },
    { initFlowerGM, flowerGM, 72960 },
    { initRippleGM, rippleGM, 36480 },
    { initMonoGM, monoGM, 64 },
    { initFogGM, fogGM, 128 },
    { initForestGM, forestGM, 64 },
    { initBuildGM, buildGM, 64 },
    { initRotateGM, rotateGM, 288 },
    { initAllstarGM, allstarGM, 640 },
    { initTripicGM, tripicGM, 128 },
    { initNazcaGM, nazcaGM, 512 },
    { initCoinGM, coinGM, 864 },
    { initKeyboardGM, keyboardGM, 192 },
    { initRocketGM, rocketGM, 864 },
    { initSolarGM, solarGM, 480 },
    { initGearGM, gearGM, 576 },
    { initOrbitGM, orbitGM, 576 },
    { initMoeGM, moeGM, 384 },
    { initStampGM, stampGM, 64 },
    { initHeelGM, heelGM, 320 },
    { initColorGM, colorGM, 0 },
    { initChakkunGM, chakkunGM, 1536 },
    { initPolkaGM, polkaGM, 3072 },
    { NULL, NULL, 0 },
    { NULL, NULL, 0 },
    { NULL, NULL, 0 },
    { debugScrollGM, debugScrollGM, 0 },
    { initQixGM, qixGM, 1040 }
};
static int bgPause;
static int bgID;
static BGTEXENV *pBgEnv;
static void *bgWork;
static void *bgPkt;
static sceRgba bgRgba[2];
static int bgScrlU;
static int bgScrlV;
static int bgTexMax;
static int bgTexSiz;
static BGTEXENV bgTexEnv[8];
static int gmID;
static BGTEXENV *pGmEnv;
static void *gmWork;
static void *gmPkt;
static short ripTbl[7];
static short ripCol[7];
static u_long128 gmwork[16];

/*
================
RotVectorZ

Turns n points by deg, and moves them by pos.
================
*/
void RotVectorZ(sceVu0IVECTOR *pos, sceVu0IVECTOR *vec, sceVu0IVECTOR *ofs, int deg, int n)
{
    int *v;
    int *p;
    int *o;
    int s;
    int ms;
    int c;
    int x;
    int y;

    v = (int *) vec;
    p = (int *) pos;
    o = (int *) ofs;

    s = sini(deg);
    ms = -s;
    c = sini(deg + 1024);

    while (n-- > 0) {
        x = *v;
        y = v[1];
        *p = x * c / 4096 - y * s / 2048;
        p[1] = x * s / 8192 + y * c / 4096;
        p[2] = v[2];

        if (o) {
            *p += o[0];
            p[1] += o[1];
            p[2] += o[2];
        }

        v += 4;
        p += 4;
    }
}

/*
================
GetGradation

The colour at time in a table of colours.
================
*/
unsigned int GetGradation(int time, FADETBL *tbl)
{
    FADETBL *t;
    unsigned char *c0;
    unsigned char *c1;
    unsigned char cl[4];
    int i;
    int b;
    int c;
    int r;
    int rm;

    for (t = tbl, i = time; i < t->t0 || i >= t->t1; t++) {
    }

    c0 = (unsigned char *) &t->c0;
    c1 = (unsigned char *) &t->c1;
    r = time - t->t0;
    rm = t->t1 - t->t0;

    for (i = 0; i < 4; i++) {
        b = *c0++;
        c = *c1++;
        c = (c - b) * r / rm;

        cl[i] = c + b;
    }

    return *(unsigned int *) cl;
}

/*
================
InitRaster

Sets up a picture of h lines that move one by one.
================
*/
void InitRaster(void *p, int h, int prim)
{
    RASTER_H *pH;
    unsigned long gt0;
    unsigned long gt1;
    int i;
    int ap;

    pH = p;
    ap = h * 32 + 64;

    gt0 = ((long) prim << 47) | 0x1000400000008002L;

    gt1 = h | 0x8000 | 0x4400000000000000L;

    for (i = 2; i > 0; i--) {
        *(long *) &pH->gt0 = gt0;
        ((long *) &pH->gt0)[1] = 14;

        pH->pTexFlush = 63;

        *(long *) &pH->rgbaq = 0x80808080;
        ((long *) &pH->rgbaq)[1] = 1;

        *(long *) &pH->gt1 = gt1;
        ((long *) &pH->gt1)[1] = 21331;

        pH = (RASTER_H *) ((int) pH + ap);
    }
}

/*
================
DispRasterSin

Draws a picture with waves in it.
================
*/
void DispRasterSin(void *p, int u, int v, int x, int y, int z, int w, int h, int ox, int oy, int freq, int fSize,
        int amp)
{
    RASTER_B *pB;
    int a;
    int pSize;
    int i;

    pSize = h * 32 + 64;

    if (frameNo) {
        p = (void *) ((int) p + pSize);
    }
    pB = (RASTER_B *) ((int) p + 64);

    x += ox;
    y += oy;

    for (i = 0; i < h; i++, pB++, y += 8, v += 16) {
        a = sini(i * fSize / h + freq);
        a = x + amp * a / 4096;

        *(long *) &pB->uv0 = u | ((long) v << 16);
        *(long *) &pB->xyz0 = a | ((long) y << 16) | ((long) z << 32);

        *(long *) &pB->uv1 = (u + w) | ((long) (v + 16) << 16);
        *(long *) &pB->xyz1 = (a + w) | ((long) y << 16) | ((long) z << 32);
    }

    *(long *) mainOTP->otP = ((long) (unsigned int) p << 32) | 0x30000000 | (((pSize + 15) & ~0xF) / 16);
    ((long *) mainOTP->otP)[1] = ((long) (unsigned int) ((((pSize + 15) & ~0xF) / 16) | 0x51000000) << 32) | 0x10000000;
    ((long *) mainOTP->otP)[2] = 0x70000000;
    ((long *) mainOTP->otP)[3] = 0;
    mainOTP->otP++;
}

/*
================
DispRipple

guess: rings that run outwards.
================
*/
void DispRipple(void *w, int px, int py, int pz, int max, int div, int radius, int width, short *pTbl, short *cTbl,
        unsigned int cBase, int cRange)
{
    RIPPOS *a;
    RIPPOS *b;
    u_long128 *mp;
    unsigned long *pp;
    unsigned long prim;
    unsigned long regs;
    int nreg;
    int pSize;
    int i;
    int j;
    int k;
    int l;    // unused in the original as well
    int si;
    int cs;
    int n;

    a = w;
    for (i = 0; i < max; i++) {
        j = i * 4096 / max;
        si = sini(j);
        cs = sini(j + 1024);

        for (j = 0; j < div; j++, a++) {
            k = radius - pTbl[j] * width / 4096;
            if (k < 0) {
                k = 0;
            }
            a->x = cs * k / 4096;
            a->y = si * k / 8192;

            k = radius - j * width / (div - 1);
            if (k < 0) {
                k = 0;
            }
            a->u = cs * k / 4096 + px;
            a->v = si * k / 4096 + py;
        }
    }

    pSize = div / 3 * 144 + ((((div * 5 % 15) * 8) + (div * 5 % 15 != 0 ? 31 : 15)) & 0xFFFFFFF0);

    i = ((int) a + 15) & 0xFFFFFFF0;
    mp = (u_long128 *) (frameNo ? i + pSize * max : i);

    px += (FB_CENTER_X << 4) - 5120u;
    py = (FB_CENTER_Y << 4) - 2048u + py / 2;

    pp = (unsigned long *) mp;
    for (n = 0; n < max; n++) {
        i = div * 8;
        a = (RIPPOS *) ((int) w + i * n);
        b = (RIPPOS *) ((int) w + (n + 1) % max * i);

        nreg = div * 5;

        prim = 28;

        for (i = j = 0;; j++) {
            i -= 5;

            if (i <= 0) {
                if (nreg > 0) {
                    i = MIN(15, nreg);
                    nreg -= i;
                } else {
                    break;
                }

                for (regs = 0, k = i; k > 0; k -= 5) {
                    regs <<= 20;
                    regs |= 0x52521;
                }

                if (prim) {
                    i++;
                    regs <<= 4;
                }

                pp = (unsigned long *) (((int) pp + 15) & 0xFFFFFFF0);

                k = nreg < 1;

                *pp = ((long) k << 15) | 0x400000000000001L | ((long) i << 60);
                pp[1] = regs;
                pp += 2;

                if (prim) {
                    *pp++ = prim;
                    prim = 0;
                    i--;
                }
            }

            k = cTbl[j] * cRange / 4096;
            k = ((cBase + k) & 0xFF) | (((k << 8) + cBase) & 0xFF00) | (((k << 16) + cBase) & 0xFF0000)
                    | (cBase & ~0xFFFFFF);

            *(int *) pp = k;
            ((int *) pp)[1] = *(int *) &Q;
            ((float *) pp)[2] = a->u / 16.0f;
            ((float *) pp)[3] = a->v / 8.0f;
            pp[2] = (a->x + px) | ((long) (a->y + py) << 16) | ((long) pz << 32);
            ((float *) pp)[6] = b->u / 16.0f;
            ((float *) pp)[7] = b->v / 8.0f;
            pp[4] = (b->x + px) | ((long) (b->y + py) << 16) | ((long) pz << 32);

            a++;
            b++;
            pp += 5;
        }

        *(long *) mainOTP->otP = ((long) (unsigned int) mp << 32) | 0x30000000 | (((pSize + 15) & ~0xF) / 16);
        ((long *) mainOTP->otP)[1] = ((long) (unsigned int) ((((pSize + 15) & ~0xF) / 16) | 0x51000000) << 32)
                | 0x10000000;
        ((long *) mainOTP->otP)[2] = 0x70000000;
        ((long *) mainOTP->otP)[3] = 0;
        mainOTP->otP++;

        pp = (unsigned long *) (((int) pp + 15) & 0xFFFFFFF0);
        mp = (u_long128 *) pp;
    }

    return;
}

/*
================
PauseBG
================
*/
void PauseBG(int flag)
{
    bgPause = flag;
}

/*
================
InitBG

Loads background id. bp is where the drawing hardware's memory is free.
================
*/
int InitBG(int id, unsigned int *bp)
{
    {
        static char psmTbl[] = { 2, 1, 0, 20, 19 };
        TIM2_PICTUREHEADER *pH;
        RomFile *pRm;
        BGTEXENV *pTx;
        struct bgtbl *pBg;
        struct gmtbl *pGm;
        SPRITEs *pS;
        SQUAREg *pG;
        u_long128 *pD;
        u_long128 *pR;    // unused in the original as well: the debug info lists it and the stack frame has room for it
        u_long128 gt0;    // unused as well
        u_long128 gt1;    // unused as well
        unsigned long dw0;
        unsigned long dw1;
        int bpp;
        int bpMax;
        int psmMax;
        int i;
        int j;
        int k;
        int m;
        int n;
        int w;
        int h;

        bgPause = 0;

        switch (gameStatus.mode) {
        case HITORI_DE_PUZZLE:
            if (gameStatus.submode == SM_CLASSIC) {
                id = classicZoneTbl[id];
            }
            break;
        case CPU_TAISEN:
            id = cpuRoundTbl[id];
            break;
        case FUTARI_DE_TAISEN:
        default:
            id = battleZoneTbl[(krand() & 0xFFFF) % 19];
            break;
        }

        bgID = zoneTbl[id].bgID;

        bgTexSiz = zoneTbl[id].timSiz;

        bpMax = 0;

        pRm = zoneTbl[id].timRom;
        bgRom = pRm;

        if (pRm) {
            if (pRm != bgRomOld) {
                if (bgRomOld) {
                    initRacFile(bgRomOld);
                }

                bgRomOld = pRm;
                initRacFile(pRm);
            }

            m = zoneTbl[id].timMax;
            bgTexMax = m;

            pTx = bgTexEnv;

            n = 0;
            for (i = m, j = 0; i > 0; i--, j++, n++, pTx++) {
                int psm;

                bpp = 14332;

                while (!readRacFileDirectNoWait(pRm, n, (void **) &pD, 1)) {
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

                pH = Tim2GetPictureHeader(pD, 0);
                FlushCache(0);

                *(long *) &pTx->gt0 = 0x1000000000008004L;
                ((long *) &pTx->gt0)[1] = 14;

                *(int *) &pTx->w = *(int *) &pH->ImageWidth;
                pTx->texID = n;
                *(long *) &pTx->pTexflush = 63;

                *(long *) &pTx->clamp1 = 0;
                ((long *) &pTx->clamp1)[1] = 8;

                *(long *) &pTx->tex11 = 0;
                ((long *) &pTx->tex11)[1] = 20;

                k = pH->ImageType >= 4U;

                dw0 = ((long) k << 61) | 0x400000000L;
                w = GetLog2(pH->ImageWidth);
                h = GetLog2(pH->ImageHeight);
                dw0 |= (long) w << 26;
                dw0 |= (long) h << 30;
                pTx->shiftW = 10 - w;
                pTx->shiftH = 10 - h;

                w = pH->ImageWidth;
                h = pH->ImageHeight;

                k = pH->ImageType;
                psm = psmTbl[k - 1];
                dw0 |= (long) psm << 20;

                *(long *) &pTx->gt1 = 0x1000000000000004L;
                ((long *) &pTx->gt1)[1] = 14;

                if (k >= 4) {
                    k = (w + 127) / 128 * 2;
                } else {
                    k = (w + 63) / 64;
                }
                dw0 |= bpp;
                dw0 |= (long) k << 14;

                *(long *) &pTx->bbb0 = ((long) bpp << 32) | ((long) k << 48) | ((long) psm << 56);
                ((long *) &pTx->bbb0)[1] = 80;

                *(long *) &pTx->pos0 = 0;
                ((long *) &pTx->pos0)[1] = 81;

                *(long *) &pTx->reg0 = w | ((long) h << 32);
                ((long *) &pTx->reg0)[1] = 82;

                *(long *) &pTx->dir0 = 0;
                ((long *) &pTx->dir0)[1] = 83;

                k = pH->ImageSize;

                *(long *) &pTx->gt2 = ((k + 15) / 16) | 0x8000 | 0x800000000000000L;

                pTx->pPixel = (u_long128 *) ((int) pH + pH->HeaderSize);
                pTx->sPixel = k;

                k = Tim2CalcBufSize(psm, w, h);
                if (k > bpMax) {
                    bpMax = k;
                    psmMax = psm;
                }
                bpp += k;

                k = pH->ImageType;
                if (k >= 4) {
                    if (k >= 5) {
                        w = 16;
                        h = 16;
                    } else {
                        w = 8;
                        h = 2;
                    }

                    psm = pH->ClutType < 3U ? 2 : 0;
                    dw0 |= (long) bpp << 37;
                    dw0 |= (long) psm << 51;

                    *(long *) &pTx->gt3 = 0x1000000000000003L;
                    ((long *) &pTx->gt3)[1] = 14;

                    *(long *) &pTx->bbb1 = ((long) bpp << 32) | ((long) psm << 56);
                    ((long *) &pTx->bbb1)[1] = 80;

                    *(long *) &pTx->reg1 = w | ((long) h << 32);
                    ((long *) &pTx->reg1)[1] = 82;

                    *(long *) &pTx->dir1 = 0;
                    ((long *) &pTx->dir1)[1] = 83;

                    k = pH->ClutColors * 4;

                    *(long *) &pTx->gt4 = (k / 16) | 0x8000 | 0x800000000000000L;

                    pTx->pClut = (u_long128 *) ((int) pTx->pPixel + pH->ImageSize);
                    pTx->sClut = k;

                    k = Tim2CalcBufSize(psm, w, h);
                    bpp += k;
                } else {
                    pTx->pClut = NULL;
                }

                *(long *) &pTx->tex01 = dw0;
                ((long *) &pTx->tex01)[1] = 6;
            }

            if (psmMax >= 19) {
                bpMax += psmMax >= 20 ? 1 : 4;
            }
        }

        if (bgID >= 0) {
            pBg = &bgTbl[bgID];
            bgPkt = ttMalloc(pBg->bgPktSize * 2);
        } else {
            bgPkt = NULL;
        }

        *(int *) &bgRgba[0] = 0x80808080;
        *(int *) &bgRgba[1] = 0x80808080;

        pTx = bgTexEnv;
        pBgEnv = pTx;

        switch (bgID) {
        case -1:
            pBgEnv = NULL;
            break;
        case 1:
            bgScrlV = 0;
            bgScrlU = 0;

            n = 4;
            goto setup;
        case 0:
        default:
            n = 1;

        setup:
            pS = bgPkt;

            pTx->gt0.PRIM = 22;
            pTx->gt0.PRE = 1;

            dw0 = 0x6400000000008001L;
            dw1 = 5394975;

            for (n <<= 1; n > 0; n--, pS++) {
                *(long *) &pS->gt0 = dw0;
                ((long *) &pS->gt0)[1] = dw1;
            }

            break;
        case 2:
            pTx->tex01.TFX = 1;

            InitRaster(bgPkt, 512, 273);
            break;
        case 3:
            pBgEnv = NULL;

            dw0 = 0x9400000000008001L;
            dw1 = 21828539664L;

            pG = bgPkt;

            for (n = 2; n > 0; n--, pG++) {
                *(long *) &pG->gt0 = dw0;
                ((long *) &pG->gt0)[1] = dw1;

                *(long *) &pG->prim = 268;
            }

            break;
        }
        FlushCache(0);

        i = gmID = zoneTbl[id].gmID;

        gmWork = NULL;
        gmPkt = NULL;
        pGmEnv = NULL;

        if (i >= 0) {
            pGm = &gmTbl[i];

            if ((i = pGm->gmPktSize) != 0) {
                gmPkt = ttMalloc(i * 2);
            }

            pGm->gmInitFunc();
        }

        FlushCache(0);
    }
    ttDelayTask(1);
}

/*
================
FreeBG
================
*/
void FreeBG(void)
{
    int i;    // unused in the original as well

    if (bgPkt) {
        ttFree(bgPkt);
        bgPkt = NULL;
    }

    if (gmPkt) {
        ttFree(gmPkt);
        gmPkt = NULL;
    }

    if (gmWork) {
        ttFree(gmWork);
        gmWork = NULL;
    }
}

/*
================
setTexEnvBG

Adds the texture of env to a drawing list. tr: sends its pixels, too.
================
*/
static int setTexEnvBG(ttOT *otp, BGTEXENV *env, int tr)
{
    unsigned int i;
    unsigned int j;
    unsigned int k;    // unused in the original as well
    unsigned int n = 0;

    if (tr) {
        *(long *) otp->otP = 0x10000000;
        ((long *) otp->otP)[1] = 0x11000000;
        otp->otP++;

        *(long *) otp->otP = (((long) (unsigned int) &env->gt1 << 32)) | 0x30000000
                | (unsigned int) (((((u_int) &env->gt3 - (u_int) &env->gt1) + 15) & ~0xF) / 16);
        ((long *) otp->otP)[1] =
                ((long) (unsigned int) ((((((u_int) &env->gt3 - (u_int) &env->gt1) + 15) & ~0xF) / 16) | 0x51000000)
                << 32)
                | 0x10000000;
        ((long *) otp->otP)[2] = 0x70000000;
        ((long *) otp->otP)[3] = 0;
        otp->otP++;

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

            *(long *) otp->otP = (((long) (unsigned int) &env->gt3 << 32)) | 0x30000000
                    | (unsigned int) (((((u_int) &env->pPixel - (u_int) &env->gt3) + 15) & ~0xF) / 16);
            ((long *) otp->otP)[1] =
                    ((long) (unsigned int) ((((((u_int) &env->pPixel - (u_int) &env->gt3) + 15) & ~0xF) / 16)
                    | 0x51000000) << 32) | 0x10000000;
            ((long *) otp->otP)[2] = 0x70000000;
            ((long *) otp->otP)[3] = 0;
            otp->otP++;

            j = env->sClut >> 4;
            *(long *) otp->otP = ((long) i << 32) | 0x30000000 | j;
            ((long *) otp->otP)[1] = (long) (unsigned int) (j | 0x51000000) << 32;
            otp->otP++;
            n += 3;
        }

        *(long *) otp->otP = 0x70000000;
        ((long *) otp->otP)[1] = 0;
    }

    OT_REF(otp, env, 5);

    return n + 1;
}

/*
================
DispBG

Draws the picture and what moves in front of it.
================
*/
void DispBG(void)
{
    int i;    // unused in the original as well
    int j;    // unused in the original as well
    int id;

    setDefaultEnv(mainOTP);

    if (pBgEnv) {
        setTexEnvBG(mainOTP, pBgEnv, 1);
    }

    if (bgID >= 0) {
        bgTbl[bgID].bgDispFunc();
    }

    if ((id = gmID) >= 0) {
        gmTbl[id].gmExecFunc();
    }
}

/*
================
normalBG
================
*/
static void normalBG(void)
{
    SPRITEs *pPk;
    float a;
    float b;
    int x;
    int y;
    int w;
    int h;

    pPk = (SPRITEs *) bgPkt + (frameNo ? 1 : 0);

    w = bgTexEnv[0].w;
    h = bgTexEnv[0].h;

    a = w * shiftQ[bgTexEnv[0].shiftW];
    b = h * shiftQ[bgTexEnv[0].shiftH];

    w <<= 4;
    h <<= 3;

    x = (FB_CENTER_X << 4) - w / 2;
    y = (FB_CENTER_Y << 4) - h / 2;

    *(int *) &pPk->rgbaq0 = *(int *) &bgRgba[0];
    ((int *) &pPk->rgbaq0)[1] = *(int *) &Q;
    pPk->st0.S = pPk->st0.T = 0.0f;

    *(long *) &pPk->xyz0 = x | ((long) y << 16) | 0x100000000L;
    pPk->st1.S = a;
    pPk->st1.T = b;
    *(long *) &pPk->xyz1 = (x + w) | ((long) (y + h) << 16) | 0x100000000L;

    OT_REF(mainOTP, pPk, 4);
}

/*
================
gourauBG
================
*/
static void gourauBG(void)
{
    SQUAREg *pPk;
    unsigned long r0;
    unsigned long r1;
    int x0;
    int y0;
    int x1;
    int y1;
    int z;

    pPk = bgPkt;

    r0 = *(unsigned int *) &bgRgba[0];
    r1 = *(unsigned int *) &bgRgba[1];
    x0 = (FB_CENTER_X << 4) - 5120;
    y0 = (FB_CENTER_Y << 4) - 2048;
    x1 = x0 + 10240;
    y1 = y0 + 4096;
    z = PRIO_BG;

    *(long *) &pPk->rgbaq0 = r0;
    *(long *) &pPk->xyz0 = x0 | ((long) y0 << 16) | ((long) z << 32);

    *(long *) &pPk->rgbaq1 = r0;
    *(long *) &pPk->xyz1 = x1 | ((long) y0 << 16) | ((long) z << 32);

    *(long *) &pPk->rgbaq2 = r1;
    *(long *) &pPk->xyz2 = x0 | ((long) y1 << 16) | ((long) z << 32);

    *(long *) &pPk->rgbaq3 = r1;
    *(long *) &pPk->xyz3 = x1 | ((long) y1 << 16) | ((long) z << 32);

    OT_REF(mainOTP, bgPkt, 6);
}

/*
================
scrollBG
================
*/
static void scrollBG(void)
{
    SPRITEs *pPk;
    struct texdata *t;
    float a;
    float b;
    int bx;
    int by;
    int ex;
    int ey;
    int mw;
    int mh;
    int x;
    int y;
    int u;
    int v;
    int w;
    int h;
    int i;    // unused in the original as well
    int j;    // unused in the original as well
    int n;    // unused in the original as well

    pPk = (SPRITEs *) bgPkt + (frameNo ? 4 : 0);

    t = &texData[bgTexSiz];

    mw = (unsigned int) (t->s * 16.0f);
    mh = (unsigned int) (t->t * 16.0f);

    bx = t->x0;
    by = t->y0;

    ex = t->x1 - bx;
    ey = t->y1 - by;

    bx += (FB_CENTER_X << 4) - 5120u;
    by = by / 2 + ((FB_CENTER_Y << 4) - 2048u);

    a = shiftQ[bgTexEnv[0].shiftW] / 16.0f;
    b = shiftQ[bgTexEnv[0].shiftH] / 16.0f;

    for (y = 0, v = bgScrlV; y < ey;) {
        h = mh - v;
        if (h < 0) {
            v -= mh;
            h += mh;
        }

        if (h > ey - y) {
            h = ey - y;
        }
        for (x = 0, u = bgScrlU; x < ex;) {
            w = mw - u;
            if (w < 0) {
                u -= mw;
                w += mw;
            }

            if (w > ex - x) {
                w = ex - x;
            }

            *(long *) &pPk->rgbaq0 = ((long) *(unsigned int *) &Q << 32) | 0x80808080L;
            pPk->st0.S = u * a;
            pPk->st0.T = v * b;
            *(long *) &pPk->xyz0 = (bx + x) | ((long) (y / 2 + by) << 16) | 0x100000000L;
            pPk->st1.S = (u + w) * a;
            pPk->st1.T = (v + h) * b;
            *(long *) &pPk->xyz1 = (bx + x + w) | ((long) ((y + h) / 2 + by) << 16) | 0x100000000L;

            OT_REF(mainOTP, pPk, 4);
            pPk++;

            x += w & ~1;
            u += w;
            if (u >= mw) {
                u -= mw;
            }
        }

        y += h & ~1;
        v += h;
        if (v >= mh) {
            v -= mh;
        }
    }
}

/*
================
debugScrollGM

Empty in the release.
================
*/
static void debugScrollGM(void)
{
}

/*
================
rasterBG
================
*/
static void rasterBG(void)
{
    static int px = -5120;
    static int py = -2048;
    static int pu = 0;
    static int pv = 0;
    static int pf = 0;
    static int pa = 0;
    RASTER_B *pP;    // unused in the original as well
    u_long128 *pL;    // unused in the original as well
    int i;    // unused in the original as well
    int j;    // unused in the original as well
    int k;    // unused in the original as well
    int u;    // unused in the original as well
    int v;    // unused in the original as well
    int x;    // unused in the original as well
    int y;    // unused in the original as well
    int a;    // unused in the original as well
    int c;    // unused in the original as well
    int d;    // unused in the original as well

    DispRasterSin(bgPkt, 0, 0, (FB_CENTER_X << 4) - 5120, (FB_CENTER_Y << 4) - 2048, 1, 10240, 512, 0, 0, 0, 0, 0);
}

static const struct startbl starTbl[6] = {
    { 0, 0, 3840, 3200, 5632, 7552, 0x31300100 },
    { 3840, 0, 3840, 4160, 1152, 10496, 0x31300100 },
    { 0, 3200, 3840, 2240, 2560, 1344, 0x10001303 },
    { 3840, 4160, 3200, 3520, 640, 5408, 0x31300100 },
    { 0, 5440, 1760, 2240, 7168, 2944, 0x31300100 },
    { 1760, 5440, 2080, 1920, 6400, 13824, 0x31300100 }
};

/*
================
constellationGM
================
*/
static void constellationGM(void)
{
    static short alpha = 0;
    static short acycle = 0;
    RSPRITEu *pPk;
    struct startbl *t = starTbl;
    int xy[4][2];
    int x;
    int y;
    int flg;
    int u0;
    int v0;
    int u1;
    int v1;
    int i;
    int j;
    int w;
    int h;
    int by;
    int sy;
    int n;
    int m;

    m = 0;

    OT_DATA(mainOTP, &gmAlphaEnv, 5);

    setTexEnvBG(mainOTP, &bgTexEnv[1], 1);

    pPk = (RSPRITEu *) gmPkt + (frameNo ? 6 : 0);

    by = bgScrlV;
    sy = bgTexEnv[0].h << 4;

    for (n = 6; n > 0; n--, t++) {
        w = t->w;
        h = t->h;
        x = t->x0 + ((FB_CENTER_X << 4) - 5120u) - 8;
        y = t->y0 - by;

        flg = t->flg;

        for (i = 0; i < 4; i++) {
            if (flg & 1) {
                j = flg & 2 ? h : w;
                j = flg & 4 ? -j : j;
            } else {
                j = 0;
            }
            xy[i][0] = x + j;
            flg >>= 4;
            if (flg & 1) {
                j = flg & 2 ? h : w;
                j = flg & 4 ? -j : j;
            } else {
                j = 0;
            }
            xy[i][1] = y + j;
            flg >>= 4;
        }

        i = xy[0][1];
        j = xy[3][1];

        if (i < 0) {
            i += sy;
        }
        if (j < 0) {
            j += sy;
        }

        if (i > 0x2000 && j > 8192) {
            continue;
        }

        if (i > j) {
            i -= sy;
        }
        i = i / 2 + ((FB_CENTER_Y << 4) - 2048u) - 8;
        j = j / 2 + ((FB_CENTER_Y << 4) - 2048u) - 8;

        if (t->flg & 2) {
            xy[0][1] = xy[2][1] = i;
            xy[1][1] = xy[3][1] = j;
        } else {
            xy[0][1] = xy[1][1] = i;
            xy[2][1] = xy[3][1] = j;
        }

        u0 = t->u;
        u1 = u0 + w;
        v0 = t->v;
        v1 = v0 + h;

        *(long *) &pPk->rgbaq0 = ((long) alpha << 24) | 0x808080;
        *(long *) &pPk->uv0 = u0 | ((long) v0 << 16);
        *(long *) &pPk->xyz0 = xy[0][0] | ((long) xy[0][1] << 16) | 0x100000000L;
        *(long *) &pPk->uv1 = u1 | ((long) v0 << 16);
        *(long *) &pPk->xyz1 = xy[1][0] | ((long) xy[1][1] << 16) | 0x100000000L;
        *(long *) &pPk->uv2 = u0 | ((long) v1 << 16);
        *(long *) &pPk->xyz2 = xy[2][0] | ((long) xy[2][1] << 16) | 0x100000000L;
        *(long *) &pPk->uv3 = u1 | ((long) v1 << 16);
        *(long *) &pPk->xyz3 = xy[3][0] | ((long) xy[3][1] << 16) | 0x100000000L;

        OT_REF(mainOTP, pPk, 6);
        pPk++;
    }

    if (bgPause == 0) {
        by += 4;

        if (by >= sy) {
            by -= sy;
        }
        bgScrlV = by;

        i = sini(acycle) / 32;
        alpha = MAX(0, i);
        acycle += 11;
    }

    return;
}

/*
================
initConstellationGM
================
*/
static void initConstellationGM(void)
{
    ALPHAENV *pA = &gmAlphaEnv;
    RSPRITEu *s;
    struct startbl *t;
    unsigned long dw0;
    unsigned long dw1;
    int i;

    *(long *) &pA->alpha1 = 68;
    *(long *) &pA->fba1 = 0;
    *(long *) &pA->texa = 0;
    *(long *) &pA->pabe = 0;

    dw0 = 0xA400000000008001L;
    dw1 = 0x5353535310L;

    s = gmPkt;
    t = starTbl;

    for (i = 12; i > 0; i--, s++) {
        *(long *) &s->gt0 = dw0;
        ((long *) &s->gt0)[1] = dw1;

        *(long *) &s->prim = 340;
    }
}

static const struct cloudtbl cloudTbl[] = {
    { 0x00000C80, 0x03C01400, 0x00000780, 0x000003C0 },
    { 0x5A00000, 0x0DC00960, 0x00000960, 0x00000820 },
    { 0x05A00960, 0x0DC01180, 0x00000820, 0x00000820 },
    { 0, 0x05A00C80, 0x00000C80, 0x000005A0 },
    { 0xDC00000, 0x140010E0, 0x000010E0, 0x00000640 }
};

static struct cloudpos cloudPos[13] = {
    { 0, 0, 1, 0 },
    { 0, 640, 0, 5 },
    { 4800, 2080, 0, 5 },
    { 8800, 3520, 0, 5 },
    { 2400, 4960, 0, 5 },
    { 3200, 6400, 0, 5 },
    { 4000, 1440, 3, 9 },
    { 2400, 2880, 3, 9 },
    { 7200, 4320, 3, 9 },
    { 800, 5760, 3, 9 },
    { 4800, 800, 4, 15 },
    { 1600, 3200, 4, 15 },
    { 9600, 5600, 4, 15 }
};

/*
================
blueskyGM
================
*/
static void blueskyGM(void)
{
    static FADETBL fadeTbl0[5] = {
        { 0, 512, 0x80000000, 0x80C04000 },
        { 512, 1792, 0x80C04000, 0x80C04000 },
        { 1792, 2048, 0x80C04000, 0x80C04080 },
        { 2048, 2560, 0x80C04080, 0x80000000 },
        { 2560, 4096, 0x80000000, 0x80000000 }
    };
    static FADETBL fadeTbl1[6] = {
        { 0, 256, 0x80C0C0FF, 0x80FFFFFF },
        { 256, 1792, 0x80FFFFFF, 0x80FFFFFF },
        { 1792, 2048, 0x80FFFFFF, 0x80000080 },
        { 2048, 2304, 0x80000080, 0x80000000 },
        { 2304, 3840, 0x80000000, 0x80000000 },
        { 3840, 4096, 0x80000000, 0x80C0C0FF }
    };
    static FADETBL fadeTbl2[7] = {
        { 0, 256, 0x80685870, 0x80808080 },
        { 256, 1792, 0x80808080, 0x80808080 },
        { 1792, 2048, 0x80808080, 0x80505080 },
        { 2048, 2304, 0x80505080, 0x80505050 },
        { 2304, 2816, 0x80505050, 0x80503030 },
        { 2816, 3840, 0x80503030, 0x80503030 },
        { 3840, 4096, 0x80503030, 0x80685870 }
    };
    SPRITEu *pPk;
    SQUAREg *pG;    // unused in the original as well
    struct cloudtbl *t;
    struct cloudpos *p;
    sceRgba cRgba;
    unsigned long xy0;
    unsigned long xy1;
    unsigned long x;
    unsigned long y;
    unsigned long z;
    unsigned long w;    // unused in the original as well
    unsigned long h;    // unused in the original as well
    int i;
    int j;
    int k;    // unused in the original as well
    int n;
    int nMax;

    p = cloudPos;

    pPk = (SPRITEu *) gmPkt + (frameNo ? 13 : 0);

    nMax = 13;

    p = cloudPos;

    i = (p->cnt & 0xFFF);
    *(int *) &bgRgba[0] = GetGradation(i, fadeTbl0);
    *(int *) &bgRgba[1] = GetGradation(i, fadeTbl1);
    *(int *) &cRgba = GetGradation(i, fadeTbl2);

    j = ((i & 0x800) >> 11) + 1;
    t = &cloudTbl[j];
    i &= 0x7FF;
    p->x = ((sini(i + 1024) * 390) >> 8) + 5120 - t->w / 2;
    p->y = -(sini(i) * 256 >> 8) + 4096 - t->h / 2 + 2560;
    p->id = j;

    *(long *) &pPk->rgbaq0 = 0x80808080;

    if (bgPause == 0) {
        p->cnt += 1;

        for (p++, n = nMax - 1; n > 0; n--, p++) {
            i = p->id;
            x = p->x - (i + 1) * 4;
            j = (int) x + cloudTbl[i].w;

            if (j < 0) {
                x = (krand() & 0x1FF) + 10240;
            }
            p->x = x;
        }
    }

    OT_DATA(mainOTP, &gmAlphaEnv, 5);

    setTexEnvBG(mainOTP, bgTexEnv, 1);

    for (p = cloudPos, n = nMax; n > 0; n--, pPk++, p++) {
        z = p->id;
        t = &cloudTbl[z];

        x = p->x;
        i = (int) x + t->w;

        if (i > 0 || x < 10240) {
            x += (unsigned int) ((FB_CENTER_X << 4) - 5120);
            i += (FB_CENTER_X << 4) - 5120u;
            y = (unsigned int) ((FB_CENTER_Y << 4) - 2048u + p->y / 2);
            z = (z + 1) << 32;

            xy0 = x | (y << 16);
            xy1 = i | (((t->h / 2) + y) << 16);

            if (n != nMax) {
                *(long *) &pPk->rgbaq0 = *(unsigned int *) &cRgba;
            } else {
                *(long *) &pPk->uv0 = t->uv0;
                *(long *) &pPk->uv1 = t->uv1;
            }

            *(long *) &pPk->xyz0 = xy0 | z;
            *(long *) &pPk->xyz1 = xy1 | z;

            OT_REF(mainOTP, pPk, 4);
        }
    }

    return;
}

/*
================
initBlueskyGM
================
*/
static void initBlueskyGM(void)
{
    ALPHAENV *pA = &gmAlphaEnv;
    BGTEXENV *pTx = bgTexEnv;
    SPRITEu *s;
    struct cloudtbl *t;
    struct cloudpos *p;
    unsigned long dw0;
    unsigned long dw1;
    unsigned int cp;    // unused in the original as well
    int i;
    int j;

    *(long *) &pA->alpha1 = 68;
    *(long *) &pA->fba1 = 0;
    *(long *) &pA->texa = 0;
    *(long *) &pA->pabe = 0;

    pTx->gt0.PRIM = 342;
    pTx->gt0.PRE = 1;

    dw0 = 0x6400000000008001L;
    dw1 = 5460767;

    s = gmPkt;

    for (i = 2; i > 0; i--) {
        p = cloudPos;

        for (j = 13; j > 0; j--, s++, p++) {
            *(long *) &s->gt0 = dw0;
            ((long *) &s->gt0)[1] = dw1;

            t = &cloudTbl[p->id];
            *(long *) &s->rgbaq0 = 0x80808080;
            *(long *) &s->uv0 = t->uv0;
            *(long *) &s->uv1 = t->uv1;
        }
    }

    i = 512;
    cloudPos[0].cnt = 512;

    *(int *) &bgRgba[0] = 0x80000000;
    *(int *) &bgRgba[1] = 0x80000000;
}

static const struct forktbl forkTbl[] = {
    { 0, 0x10002800, 0, 0x00000800, 0x00002800, 0x00001000 },
    { 0x00002800, 0x02802B70, 0x00002400, 0x000006C0, 0x00002770, 0x00000800 },
    { 0x02802800, 0x07802B70, 0x00001FF0, 0x00000580, 0x00002360, 0x00000800 },
    { 0x08002800, 0x10002B70, 0x00000C00, 0x00000400, 0x00000F70, 0x00000800 },
    { 0x00002B70, 0x8003000, 0x00000370, 0x00000400, 0x00000800, 0x00000800 },
    { 0x08002B70, 0xC003000, 0x00001B60, 0x00000600, 0x00001FF0, 0x00000800 },
    { 0x0C002B70, 0x10003000, 0x00000F70, 0x000005B8, 0x00001400, 0x00000800 }
};

/*
================
forkGM
================
*/
static void forkGM(void)
{
    SPRITEu *pPk;
    struct forktbl *t;
    int x;
    int y;
    int i;
    int j;    // unused in the original as well
    int k;    // unused in the original as well
    int n;
    int nMax;    // unused in the original as well

    pPk = gmPkt;

    OT_DATA(mainOTP, &gmAlphaEnv, 5);

    setTexEnvBG(mainOTP, &bgTexEnv[1], 1);

    t = forkTbl;
    x = (FB_CENTER_X << 4) - 5120;
    y = (FB_CENTER_Y << 4) - 2048;
    for (n = 7; n > 0; n--, pPk++, t++) {
        *(long *) &pPk->xyz0 = (t->x0 + x) | ((long) (t->y0 + y) << 16) | 0x100000000L;
        *(long *) &pPk->xyz1 = (t->x1 + x) | ((long) (t->y1 + y) << 16) | 0x100000000L;
        OT_REF(mainOTP, pPk, 4);
    }

    if (bgPause == 0) {
        i = bgScrlU + 4;

        if (i >= 10240) {
            i -= 10240;
        }
        bgScrlU = i;
    }

    return;
}

/*
================
initForkGM
================
*/
static void initForkGM(void)
{
    ALPHAENV *pA = &gmAlphaEnv;
    BGTEXENV *pTx = &bgTexEnv[1];
    SPRITEu *s;
    struct forktbl *t;
    float a;    // unused in the original as well
    float b;    // unused in the original as well
    unsigned long dw0;
    unsigned long dw1;
    int i;
    int j;

    *(long *) &pA->alpha1 = 68;
    *(long *) &pA->fba1 = 0;
    *(long *) &pA->texa = 0;
    *(long *) &pA->pabe = 0;

    pTx->gt0.PRIM = 342;
    pTx->gt0.PRE = 1;

    dw0 = 0x6400000000008001L;
    dw1 = 5460767;

    s = gmPkt;

    for (i = 2; i > 0; i--) {
        t = forkTbl;

        for (j = 7; j > 0; j--, s++, t++) {
            *(long *) &s->gt0 = dw0;
            ((long *) &s->gt0)[1] = dw1;

            *(long *) &s->rgbaq0 = 0x80808080;
            *(long *) &s->uv0 = t->uv0;
            *(long *) &s->uv1 = t->uv1;
        }
    }
}

static const struct smoketbl smokeTbl[] = {
    { 0, 0x06000600, 1536, 0 },
    { 1536, 0x04000A00, 1024, 0 },
    { 0x04000600, 0x06000800, 512, 0 }
};

/*
================
smokeGM
================
*/
static void smokeGM(void)
{
    SPRITEu *pPk;
    SMOKE *w;
    struct denpatbl *d;    // unused in the original as well
    struct smoketbl *t;
    int x;
    int y;
    int z;
    int xhit;
    int yhit;
    int i;
    int j;
    int n;
    int brave;
    int nn;    // unused in the original as well

    xhit = gameStatus.type < FT_NORMAL ? 2816 : 2048;

    pPk = (SPRITEu *) gmPkt + (frameNo ? 256 : 0);

    w = gmWork;

    if (!(gameStatus.roundTimer & 3)) {
        for (i = 2; i > 0; i--, w += 128) {
            for (n = 0; n < 128; n++) {
                if (w[n].life < 0) {
                    w[n].life = 600;
                    w[n].x = 0;
                    w[n].y = 3584;
                    w[n].xspd = (krand() & 0xF) + 8;
                    w[n].yspd = 0;
                    w[n].deg = krand() & 0xFFF;
                    w[n].id = (krand() % 3) & 3;
                    break;
                }
            }
        }
    }

    if ((krand() & 0xF00) == 0) {
        brave = ((krand() % 256) + 1) & 0xFFFF;
    } else {
        brave = 0;
    }

    OT_DATA(shadeOTP, &gmAlphaEnv, 5);
    n = setTexEnvBG(shadeOTP, &bgTexEnv[1], 1);

    ttAdd2OTZ(shadeOTZP, PRIO_BG, n + 1);

    OT_DATA(shadeOTP, &gmAlphaEnv, 5);
    n = setTexEnvBG(shadeOTP, &bgTexEnv[1], 1);

    ttAdd2OTZ(shadeOTZP, PRIO_BG2, n + 1);

    w = gmWork;
    for (n = 256; n > 0; n--, w++) {
        if (w->life >= 0) {
            t = &smokeTbl[w->id];

            i = w->deg;

            if (bgPause == 0) {
                w->deg -= 22;
                w->x += w->xspd;
                if (w->yspd) {
                    w->y -= w->yspd >> 8;
                } else {
                    w->y -= 8;
                }
            }
            x = w->x + sini(i + 1024) / 16;
            y = w->y + sini(i) / 16;
            z = w->z;

            if (x > 5120) {
                w->x = w->x - (x - 5120);
                x = 5120;

                if (w->xspd > 0) {
                    w->xspd = -w->xspd;
                }
            }
            if (w->yspd) {
                if (y < -5248) {
                    w->life = -1;
                }
                w->yspd += 32;

                i = z ? xhit : 0;
            } else {
                yhit = 3328;
                if (x > xhit) {
                    j = x - xhit;
                    yhit -= sini(j * 1024 / (5120 - xhit)) / 2;
                }

                if (y < yhit) {
                    w->y += yhit - y;
                    y = yhit;
                }
                i = 0;
            }

            if (x < i) {
                w->x += i - x;
                x = i;

                if (w->xspd < 0) {
                    w->xspd = -w->xspd;
                }
            }

            if (brave == n && w->yspd == 0) {
                if (x > xhit) {
                    w->xspd /= 2;
                    w->yspd = 256;

                    brave = 0;
                }
            }

            i = t->size;
            j = w->alpha;
            if (w->side) {
                x = -x - i;
            }
            x += FB_CENTER_X << 4;
            y = y / 2 + (FB_CENTER_Y << 4);
            *(long *) &pPk->rgbaq0 = j | ((long) j << 8) | ((long) j << 16) | 0x80000000L;
            *(long *) &pPk->uv0 = t->uv0;
            *(long *) &pPk->xyz0 = x | ((long) y << 16) | ((long) z << 32);

            *(long *) &pPk->uv1 = t->uv1;
            *(long *) &pPk->xyz1 = (x + i) | ((long) (i / 2 + y) << 16) | ((long) z << 32);

            OT_REF(shadeOTP, pPk, 4);
            ttAdd2OTZ(shadeOTZP, z, 1);

            pPk++;
        }
    }

    return;
}

/*
================
initSmokeGM
================
*/
static void initSmokeGM(void)
{
    ALPHAENV *pA = &gmAlphaEnv;
    BGTEXENV *pTx = &bgTexEnv[1];
    SPRITEu *s;
    SMOKE *w;
    unsigned long dw0;
    unsigned long dw1;
    int i;    // unused in the original as well
    int j;

    *(long *) &pA->alpha1 = 68;
    *(long *) &pA->fba1 = 0;
    *(long *) &pA->texa = 0;
    *(long *) &pA->pabe = 0;

    pTx->gt0.PRIM = 342;
    pTx->gt0.PRE = 1;

    w = ttMalloc(4096);
    gmWork = w;

    dw0 = 0x6400000000008001L;
    dw1 = 5460767;

    s = gmPkt;

    for (j = 0; j < 256; j++, s += 2) {
        *(long *) &s->gt0 = dw0;
        ((long *) &s->gt0)[1] = dw1;
        *(long *) &s[1].gt0 = dw0;
        ((long *) &s[1].gt0)[1] = dw1;

        w->life = -1;
        w->side = j & 1;

        if (j - 1 < 128) {
            w->z = 1;
            w->alpha = 96;
        } else {
            w->z = 27;
            w->alpha = 128;
        }
        w++;
    }
}

/*
================
qixGM
================
*/
static void qixGM(void)
{
    static short bsx[2] = { 5120, 7680 };
    static short bsy[2] = { 4096, 6144 };
    static short spx[2] = { 128, 64 };
    static short spy[2] = { 64, 128 };
    static struct qixpos qixPos[32];
    QIX_H *pH;
    QIX_B *pB;
    struct qixpos *p;
    int x0;
    int y0;
    int x1;    // unused in the original as well
    int y1;    // unused in the original as well
    int fx;    // unused in the original as well
    int fy;    // unused in the original as well
    int i;
    int j;
    int k;
    int n;
    int nMax;    // unused in the original as well

    pH = (QIX_H *) gmPkt + (frameNo ? 65 : 0);
    pB = (QIX_B *) (pH + 1);

    OT_DATA(mainOTP, &gmAlphaEnv, 5);

    if (!(frame & 3)) {
        for (i = 0; i < 2; i++) {
            j = spx[i];
            k = j + bsx[i];

            if (j > 0) {
                if (k > 10240) {
                    k = 10240;
                    j = -j;
                }
            } else if (k < 0) {
                k = 0;
                j = -j;
            }
            bsx[i] = k;
            spx[i] = j;
        }
        for (i = 0; i < 2; i++) {
            j = spy[i];
            k = j + bsy[i];

            if (j > 0) {
                if (k > 8192) {
                    k = 8192;
                    j = -j;
                }
            } else if (k < 0) {
                k = 0;
                j = -j;
            }
            bsy[i] = k;
            spy[i] = j;
        }

        for (i = 31; i > 0; i--) {
            qixPos[i] = qixPos[i - 1];
        }
        qixPos[0].x0 = bsx[0];
        qixPos[0].y0 = bsy[0];
        qixPos[0].x1 = bsx[1];
        qixPos[0].y1 = bsy[1];
    }

    p = qixPos;
    i = (int) frame >> 2;
    for (n = 0; n < 16; n++, pB += 2, p++) {
        j = i-- % 7 + 1;

        *(long *) &pB->rgbaq0 = SCE_GS_SET_RGBAQ(j & 4 ? 0x80 : 0, j & 2 ? 0x80 : 0, j & 1 ? 0x80 : 0, 0x80, 0);
        x0 = p->x0 + ((FB_CENTER_X << 4) - 5120u);
        y0 = p->y0 / 2 + ((FB_CENTER_Y << 4) - 2048u);
        *(long *) &pB->xyz0 = x0 | ((long) y0 << 16) | 0x100000000L;
        x0 = p->x1 + ((FB_CENTER_X << 4) - 5120u);
        y0 = p->y1 / 2 + ((FB_CENTER_Y << 4) - 2048u);
        *(long *) &pB->xyz1 = x0 | ((long) y0 << 16) | 0x100000000L;

        *(long *) &pB[1].rgbaq0 = SCE_GS_SET_RGBAQ(j & 4 ? 0x80 : 0, j & 2 ? 0x80 : 0, j & 1 ? 0x80 : 0, 0x80, 0);
        x0 = p->x0 + ((FB_CENTER_X << 4) - 5120u) + 16;
        y0 = p->y0 / 2 + ((FB_CENTER_Y << 4) - 2048u);
        *(long *) &pB[1].xyz0 = x0 | ((long) y0 << 16) | 0x100000000L;
        x0 = p->x1 + ((FB_CENTER_X << 4) - 5120u) + 16;
        y0 = p->y1 / 2 + ((FB_CENTER_Y << 4) - 2048u);
        *(long *) &pB[1].xyz1 = x0 | ((long) y0 << 16) | 0x100000000L;
    }
    OT_REF(mainOTP, pH, 65);
    return;
}

/*
================
initQixGM
================
*/
static void initQixGM(void)
{
    ALPHAENV *pA = &gmAlphaEnv;
    QIX_H *pH;
    QIX_B *pB;
    unsigned long dw0;
    unsigned long dw1;    // unused in the original as well
    int i;
    int j;

    *(long *) &pA->alpha1 = 68;
    *(long *) &pA->fba1 = 0;
    *(long *) &pA->texa = 0;
    *(long *) &pA->pabe = 0;

    dw0 = 0x4400000000008020L;

    pH = gmPkt;

    for (i = 2; i > 0; i--) {
        *(long *) &pH->gt0 = dw0;
        ((long *) &pH->gt0)[1] = 0x5510;

        pB = (QIX_B *) (pH + 1);
        for (j = 32; j > 0; j--, pB++) {
            *(long *) &pB->prim = 1;
        }

        pH += 65;
    }
}

/*
================
rippleGM
================
*/
static void rippleGM(void)
{
    static FADETBL fadeTbl[12] = {
        { 0, 400, 0x80808080, 0x80697373 },
        { 400, 1000, 0x80697373, 0x80697373 },
        { 1000, 1400, 0x80697373, 0x80557361 },
        { 1400, 2000, 0x80557361, 0x80557361 },
        { 2000, 2400, 0x80557361, 0x8064A351 },
        { 2400, 3000, 0x8064A351, 0x8064A351 },
        { 3000, 3400, 0x8064A351, 0x80885236 },
        { 3400, 4000, 0x80885236, 0x80885236 },
        { 4000, 4400, 0x80885236, 0x80CC7A80 },
        { 4400, 5000, 0x80CC7A80, 0x80CC7A80 },
        { 5000, 5400, 0x80CC7A80, 0x80808080 },
        { 5400, 6000, 0x80808080, 0x80808080 }
    };
    RIPPLE *w;
    void *p;
    int i;
    int j;

    w = (RIPPLE *) gmwork;

    i = w->fade;
    if (i >= 6000) {
        i = 0;
    }
    j = GetGradation(i, fadeTbl);
    *(int *) &bgRgba[0] = j;

    if (bgPause == 0) {
        w->fade = i + 1;
    }

    setTexEnvBG(mainOTP, bgTexEnv, 1);

    p = gmPkt;
    DispRipple(p, 5120, 4096, 1, 32, 7, w->r, 256, ripTbl, ripCol, *(unsigned int *) &bgRgba[0], 8);

    if (bgPause == 0) {
        w->r += w->s;

        if (w->r >= 16000) {
            w->r = 0;
        }
    }
    return;
}

/*
================
initRippleGM
================
*/
static void initRippleGM(void)
{
    BGTEXENV *pTx = bgTexEnv;
    RIPPLE *w;
    int i;
    int j;

    pTx->tex11.MMAG = 1;

    for (i = 0; i < 7; i++) {
        j = sini(i * 2048 / 6 + 1024);

        ripTbl[i] = (4096 - sini(i * 2048 / 6 + 1024)) / 2;
    }
    for (i = 0; i < 7; i++) {
        j = sini(i * 2048 / 6);
        j = j * j / 4096;
        ripCol[i] = j * j / 4096;
    }

    w = (RIPPLE *) gmwork;

    w->fade = 0;
    w->r = 0;
    w->s = 16;
}

/*
================
monoGM
================
*/
static void monoGM(void)
{
    static struct { sceGifTag gt0; sceGsTexa texa; long pTexa; } texaEnv;
    static SPRITEu sp[2];
    static SPRITEu *p;
    int i;    // unused in the original as well
    int j;    // unused in the original as well

    return;
}

/*
================
initMonoGM
================
*/
static void initMonoGM(void)
{
    BGTEXENV *pTx = bgTexEnv;
    SPRITEu *s;    // unused in the original as well
    int i;    // unused in the original as well
    int j;    // unused in the original as well
}

/*
================
fogGM
================
*/
static void fogGM(void)
{
    SPRITEu *pPk;
    int sx;
    int su;
    int sw;
    int uw;
    int i;

    pPk = (SPRITEu *) gmPkt + (frameNo ? 2 : 0);

    OT_DATA(mainOTP, &gmAlphaEnv, 5);

    setTexEnvBG(mainOTP, &bgTexEnv[1], 1);

    for (sx = 0, su = bgScrlU; sx < 10240; pPk++) {
        sw = 10240 - sx;

        uw = 10240 - su;
        if (uw <= 0) {
            uw += 10240;
            su -= 10240;
        }

        if (uw < sw / 2) {
            sw = uw * 2;
        }

        if (sw > 10240 - sx) {
            sw = 10240 - sx;
        }
        *(long *) &pPk->uv0 = su;
        *(long *) &pPk->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + sx)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | 0x100000000L;
        *(long *) &pPk->uv1 = (sw / 2 + su) | 0x20000000;
        *(long *) &pPk->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + sx + sw)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | 0x100000000L;
        OT_REF(mainOTP, pPk, 4);

        sx += sw & ~1;
        su += sw / 2;
    }

    if (bgPause == 0) {
        i = bgScrlU - 8;

        if (i < 0) {
            i += 10240;
        }
        bgScrlU = i;
    }

    return;
}

/*
================
initFogGM
================
*/
static void initFogGM(void)
{
    ALPHAENV *pA = &gmAlphaEnv;
    BGTEXENV *pTx = &bgTexEnv[1];
    SPRITEu *s;
    unsigned long dw0;
    unsigned long dw1;
    int i;

    *(long *) &pA->alpha1 = 68;
    *(long *) &pA->fba1 = 0;
    *(long *) &pA->texa = 0;
    *(long *) &pA->pabe = 0;

    pTx->gt0.PRIM = 342;
    pTx->gt0.PRE = 1;

    dw0 = 0x6400000000008001L;
    dw1 = 5460767;

    s = gmPkt;

    for (i = 4; i > 0; i--, s++) {
        *(long *) &s->gt0 = dw0;
        ((long *) &s->gt0)[1] = dw1;

        *(long *) &s->rgbaq0 = 0x80808080;
    }
}

/*
================
forestGM
================
*/
static void forestGM(void)
{
    static int time = 0;
    SPRITEu *pPk;
    int i;

    pPk = (SPRITEu *) gmPkt + (frameNo ? 1 : 0);

    OT_DATA(mainOTP, &gmAlphaEnv, 5);

    setTexEnvBG(mainOTP, &bgTexEnv[1], 1);

    i = sini(time + 1024) / 32;
    if (i < 0) {
        i = 0;
    }

    if (bgPause == 0) {
        time += 3;
    }

    *(long *) &pPk->rgbaq0 = ((long) i << 24) | 0x808080;
    *(long *) &pPk->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | 0x100000000L;
    *(long *) &pPk->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | 0x100000000L;
    OT_REF(mainOTP, pPk, 4);
    return;
}

/*
================
initForestGM
================
*/
static void initForestGM(void)
{
    ALPHAENV *pA = &gmAlphaEnv;
    BGTEXENV *pTx = &bgTexEnv[1];
    SPRITEu *s;
    unsigned long dw0;
    unsigned long dw1;
    int i;

    *(long *) &pA->alpha1 = 68;
    *(long *) &pA->fba1 = 0;
    *(long *) &pA->texa = 0;
    *(long *) &pA->pabe = 0;

    pTx->gt0.PRIM = 342;
    pTx->gt0.PRE = 1;

    dw0 = 0x6400000000008001L;
    dw1 = 5460767;

    s = gmPkt;

    for (i = 2; i > 0; i--, s++) {
        *(long *) &s->gt0 = dw0;
        ((long *) &s->gt0)[1] = dw1;

        *(long *) &s->uv0 = 0;
        *(long *) &s->uv1 = 0x20002800;
    }
}

/*
================
buildGM
================
*/
static void buildGM(void)
{
    SPRITEu *pPk;
    BUILD *w;
    int x;
    int y;    // unused in the original as well
    int i;
    int j;    // unused in the original as well

    w = (BUILD *) gmwork;

    pPk = (SPRITEu *) gmPkt + (frameNo ? 1 : 0);

    OT_DATA(mainOTP, &gmAlphaEnv, 5);

    setTexEnvBG(mainOTP, &bgTexEnv[1], 1);

    if (bgPause == 0) {
        if (w->wait > 0) {
            if (--w->wait <= 0) {
                w->deg = 2048;
            }
        } else {
            i = w->deg;
            x = sini(i);
            if (x > 240) {
                x = i >= 1024 ? 2048 - i : i;
                x = (x << 1) + (krand() & 0x700) - 1024;
            }
            w->x = w->sign * x;
            w->sign = -w->sign;

            if (i < 64 || i >= 1984) {
                i--;
            } else {
                i -= 64;
            }

            if (i <= 0) {
                i = 0;
            }
            w->deg = i;
        }
    }

    x = w->x;
    *(long *) &pPk->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | 0x100000000L;
    *(long *) &pPk->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x + 10240)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | 0x100000000L;
    OT_REF(mainOTP, pPk, 4);
    return;
}

/*
================
initBuildGM
================
*/
static void initBuildGM(void)
{
    ALPHAENV *pA = &gmAlphaEnv;
    BGTEXENV *pTx = &bgTexEnv[1];
    SPRITEu *s;
    BUILD *w;
    unsigned long dw0;
    unsigned long dw1;
    int i;

    *(long *) &pA->alpha1 = 68;
    *(long *) &pA->fba1 = 0;
    *(long *) &pA->texa = 0;
    *(long *) &pA->pabe = 0;

    pTx->gt0.PRIM = 342;
    pTx->gt0.PRE = 1;

    dw0 = 0x6400000000008001L;
    dw1 = 5460767;

    s = gmPkt;

    for (i = 2; i > 0; i--, s++) {
        *(long *) &s->gt0 = dw0;
        ((long *) &s->gt0)[1] = dw1;

        *(long *) &s->rgbaq0 = 0x80808080;
        *(long *) &s->uv0 = 0;
        *(long *) &s->uv1 = 0x20002800;
    }

    w = (BUILD *) gmwork;

    w->x = 0;
    w->sign = 1;
    w->wait = 60;
}

/*
================
rotateGM
================
*/
static void rotateGM(void)
{
    static sceVu0IVECTOR vec[4];
    static sceVu0IVECTOR pos[4];
    static int deg = 0;
    RSPRITEu *pPk;
    int *v0;
    int *v1;
    int *v2;
    int *v3;
    int x;    // unused in the original as well
    int y;    // unused in the original as well
    int bx;
    int by;
    int i;
    int j;    // unused in the original as well

    pPk = (RSPRITEu *) gmPkt + (frameNo ? 3 : 0);

    setTexEnvBG(mainOTP, bgTexEnv, 1);

    bx = FB_CENTER_X << 4;
    by = FB_CENTER_Y << 4;

    *(long *) &pPk->xyz0 = bx | ((long) by << 16) | 0x100000000L;
    *(long *) &pPk->xyz1 = (bx + 1536) | ((long) by << 16) | 0x100000000L;
    *(long *) &pPk->xyz2 = bx | ((long) (by + 768) << 16) | 0x100000000L;
    *(long *) &pPk->xyz3 = (bx + 1536) | ((long) (by + 768) << 16) | 0x100000000L;
    OT_REF(mainOTP, pPk, 6);
    pPk++;

    vec[0][0] = -768;
    vec[0][1] = -384;
    vec[1][0] = 768;
    vec[1][1] = -384;
    vec[2][0] = -768;
    vec[2][1] = 384;
    vec[3][0] = 768;
    vec[3][1] = 384;
    RotVectorZ(pos, vec, NULL, deg, 4);

    i = (deg + 512) & 0xFFF;
    if (i < 1024) {
        v0 = pos[0];
        v1 = pos[1];
        v2 = pos[2];
        v3 = pos[3];
    } else if (i < 2048) {
        v0 = pos[2];
        v1 = pos[0];
        v2 = pos[3];
        v3 = pos[1];
    } else if (i < 3072) {
        v0 = pos[3];
        v1 = pos[2];
        v2 = pos[1];
        v3 = pos[0];
    } else {
        v0 = pos[1];
        v1 = pos[3];
        v2 = pos[0];
        v3 = pos[2];
    }

    *v0 *= 2;
    *v1 /= 2;
    *v2 /= 2;
    *v3 /= 2;

    *(long *) &pPk->xyz0 = (bx + pos[0][0]) | ((long) (by + pos[0][1]) << 16) | 0x100000000L;
    *(long *) &pPk->xyz1 = (bx + pos[1][0]) | ((long) (by + pos[1][1]) << 16) | 0x100000000L;
    *(long *) &pPk->xyz2 = (bx + pos[2][0]) | ((long) (by + pos[2][1]) << 16) | 0x100000000L;
    *(long *) &pPk->xyz3 = (bx + pos[3][0]) | ((long) (by + pos[3][1]) << 16) | 0x100000000L;
    OT_REF(mainOTP, pPk, 6);
    pPk++;
    return;
}

/*
================
initRotateGM
================
*/
static void initRotateGM(void)
{
    RSPRITEu *s;
    unsigned long dw0;
    unsigned long dw1;
    int i;

    dw0 = 0xA400000000008001L;
    dw1 = 0x5353535310L;

    s = gmPkt;

    for (i = 6; i > 0; i--, s++) {
        *(long *) &s->gt0 = dw0;
        ((long *) &s->gt0)[1] = dw1;

        *(long *) &s->prim = 258;
        *(long *) &s->rgbaq0 = 0x80808080;

        *(long *) &s->uv0 = 0;
        *(long *) &s->uv1 = 1536;
        *(long *) &s->uv2 = 0x6000000;
        *(long *) &s->uv3 = 0x6000600;
    }
}

/*
================
allstarGM
================
*/
static void allstarGM(void)
{
    static struct allstartbl allstarTbl[9] = {
        { 0x10000AB0, 0x18001000, 0x00000100, 0x000004C0, 0x00000650, 0x000008C0 },
        { 0, 0x06900680, 0x00000100, 0x00000870, 0x00000780, 0x00000BB8 },
        { 0x6B00000, 0x0D200680, 0x00000200, 0x00000B90, 0x00000880, 0x00000EC8 },
        { 0x07000680, 0x0D800D00, 0x00002000, 0x00000180, 0x00002680, 0x000004C0 },
        { 0x10000000, 0x18000600, 0x00002180, 0x00000440, 0x00002780, 0x00000840 },
        { 0x10000600, 0x18000AA0, 0x00002200, 0x000007F0, 0x000026A0, 0x00000BF0 },
        { 0x00000680, 0x07000D80, 0x00001FC0, 0x00000B90, 0x000026C0, 0x00000F10 },
        { -0x7FFFF280, 0x6801000, 0x00000280, 0x00000180, 0x00000500, 0x000004C0 },
        { 0x07000D00, 0x0D800E80, 0x00000500, 0x00000180, 0x00000680, 0x000004C0 }
    };
    SPRITEu *pPk;
    ALLSTAR *w;
    struct allstartbl *t;
    int x;    // unused in the original as well
    int y;    // unused in the original as well
    int a;
    int i;
    int j;

    w = gmWork;

    pPk = (SPRITEu *) gmPkt + (frameNo ? 10 : 0);

    OT_DATA(mainOTP, &gmAlphaEnv, 5);

    setTexEnvBG(mainOTP, &bgTexEnv[1], 1);

    *(long *) &pPk->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16);
    *(long *) &pPk->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16);
    OT_REF(mainOTP, pPk, 4);
    pPk++;

    t = allstarTbl;
    for (i = 0; i < 2; i++) {
        if (w->fade > 0) {
            t = w->old;
            if (i == 0 && t) {
                a = w->fade;
            } else {
                if (!t) {
                    i++;
                }
                a = 128 - w->fade;
                t = &allstarTbl[w->id];

                if (bgPause == 0) {
                    w->fade--;
                }

                if (w->fade <= 0) {
                    w->wait = 300;
                }
            }
        } else {
            if (i == 0) {
                continue;
            }
            t = &allstarTbl[w->id];
            a = 128;

            if (bgPause == 0) {
                w->wait--;
            }

            if (w->wait <= 0) {
                w->id = ++w->id & 7;
                w->fade = 128;
                w->old = t;
            }
        }

        do {
            j = t->uv0;
            *(long *) &pPk->rgbaq0 = ((long) a << 24) | 0x808080;
            *(long *) &pPk->uv0 = j;
            *(long *) &pPk->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + t->x0)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + t->y0) << 16) | 0x100000000L;
            *(long *) &pPk->uv1 = t->uv1;
            *(long *) &pPk->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + t->x1)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + t->y1) << 16) | 0x100000000L;
            OT_REF(mainOTP, pPk, 4);
            pPk++;
            t++;
        } while (j < 0);
    }

    return;
}

/*
================
initAllstarGM
================
*/
static void initAllstarGM(void)
{
    ALPHAENV *pA = &gmAlphaEnv;
    SPRITEu *s;
    ALLSTAR *w;
    unsigned long dw0;
    unsigned long dw1;
    int i;
    int j;

    *(long *) &pA->alpha1 = 68;
    *(long *) &pA->fba1 = 0;
    *(long *) &pA->texa = 0;
    *(long *) &pA->pabe = 0;

    dw0 = 0x6400000000008001L;
    dw1 = 0x535310;

    s = gmPkt;

    for (j = 2; j > 0; j--) {
        for (i = 0; i < 10; i++, s++) {
            *(long *) &s->gt0 = dw0;
            ((long *) &s->gt0)[1] = dw1;

            if (i == 0) {
                *(long *) &s->prim = 262;
                *(long *) &s->rgbaq0 = 0x80760238;
            } else {
                *(long *) &s->prim = 342;
            }
        }
    }
    gmWork = w = ttMalloc(16);

    w->id = 7;
    w->wait = 0;
    w->fade = 128;
    w->old = NULL;
}

/*
================
tripicGM
================
*/
static void tripicGM(void)
{
    SPRITEu *pPk;
    TRIPIC *w = (TRIPIC *) gmwork;
    int x;    // unused in the original as well
    int y;    // unused in the original as well
    int a;
    int i;
    int j;

    pPk = (SPRITEu *) gmPkt + (frameNo ? 2 : 0);

    OT_DATA(mainOTP, &gmAlphaEnv, 5);

    i = w->id;
    j = w->old;
    a = w->fade;
    if (a > 0 && j >= 0) {
        setTexEnvBG(mainOTP, &bgTexEnv[j], 1);

        *(long *) &pPk->rgbaq0 = ((long) a << 24) | 0x808080;
        *(long *) &pPk->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | 0x100000000L;
        *(long *) &pPk->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | 0x100000000L;
        OT_REF(mainOTP, pPk, 4);
        pPk++;

        a = 128 - a;

        if (bgPause == 0) {
            w->fade--;
        }

        if (w->fade <= 0) {
            w->wait = 600;
        }
    } else {
        a = 128;

        if (bgPause == 0) {
            w->wait--;
        }

        if (w->wait <= 0) {
            w->old = i;
            w->id = (i + 1) % 3;
            w->fade = 128;
        }
    }

    setTexEnvBG(mainOTP, &bgTexEnv[i], 1);

    *(long *) &pPk->rgbaq0 = ((long) a << 24) | 0x808080;
    *(long *) &pPk->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | 0x100000000L;
    *(long *) &pPk->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | 0x100000000L;
    OT_REF(mainOTP, pPk, 4);
    return;
}

/*
================
initTripicGM
================
*/
static void initTripicGM(void)
{
    ALPHAENV *pA = &gmAlphaEnv;
    BGTEXENV *pTx = bgTexEnv;
    SPRITEu *s;
    TRIPIC *w;
    unsigned long dw0;
    unsigned long dw1;
    int i;
    int j;

    *(long *) &pA->alpha1 = 68;
    *(long *) &pA->fba1 = 0;
    *(long *) &pA->texa = 0;
    *(long *) &pA->pabe = 0;

    pTx->gt0.PRIM = pTx[1].gt0.PRIM = pTx[2].gt0.PRIM = 342;

    pTx->gt0.PRE = pTx[1].gt0.PRE = pTx[2].gt0.PRE = 1;

    dw0 = 0x6400000000008001L;
    dw1 = 5460767;

    s = gmPkt;

    for (j = 2; j > 0; j--) {
        for (i = 2; i > 0; i--, s++) {
            *(long *) &s->gt0 = dw0;
            ((long *) &s->gt0)[1] = dw1;

            *(long *) &s->uv0 = 0;
            *(long *) &s->uv1 = 0x20002800;
        }
    }

    w = (TRIPIC *) gmwork;
    w->id = 0;
    w->wait = 600;
    w->fade = 0;
    w->old = -1;
}

/*
================
nazcaGM
================
*/
static void nazcaGM(void)
{
    BGTEXENV *pTx = &bgTexEnv[1];
    SPRITEu *pPk;
    NAZCA *w;
    void *p;
    int x;    // unused in the original as well
    int y;    // unused in the original as well
    int a;    // unused in the original as well
    int i;
    int j;    // unused in the original as well

    pPk = (SPRITEu *) gmPkt + (frameNo ? 8 : 0);

    OT_DATA(mainOTP, &gmAlphaEnv, 5);

    setTexEnvBG(mainOTP, pTx, 1);

    i = 308;
    *(long *) &pPk->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + (i << 3)) << 16) | 0x100000000L;
    *(long *) &pPk->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | 0x100000000L;
    OT_REF(mainOTP, pPk, 4);

    setTexEnvBG(mainOTP, &pTx[1], 1);

    *(long *) &pPk[1].xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | 0x100000000L;
    *(long *) &pPk[1].xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | 0x100000000L;
    OT_REF(mainOTP, (pPk + 1), 4);
    pPk += 2;

    w = (NAZCA *) gmwork;
    p = NULL;
    for (i = 6; i > 0; i--, pPk++, w++) {
        if (w->y > 8192) {
            w->y = -8192;
        }
        if (w->pEnv != p) {
            setTexEnvBG(mainOTP, w->pEnv, 1);
        }
        p = w->pEnv;

        *(long *) &pPk->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + w->x)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + w->y / 2) << 16) | 0x100000000L;
        *(long *) &pPk->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + w->x + w->w)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + (w->y + w->h) / 2) << 16) | 0x100000000L;
        OT_REF(mainOTP, pPk, 4);

        if (bgPause == 0) {
            w->y += 8;
        }
    }

    if (bgPause == 0) {
        i = bgScrlU - 4;

        if (i < 0) {
            i += 10240;
        }
        bgScrlU = i;
    }

    return;
}

/*
================
initNazcaGM
================
*/
static void initNazcaGM(void)
{
    static struct nazcatbl nazcaTbl[6] = {
        { 0, 0, 4096, 5248, 1024, 0 },
        { 4096, 0, 8192, 4608, 5120, -2304 },
        { 0, 5248, 2432, 8192, 1024, -5120 },
        { 2432, 5248, 4832, 8192, 4096, -6144 },
        { 4864, 4608, 6912, 8192, 7680, -7168 },
        { 0, 0, 4096, 4096, 4096, -11232 }
    };
    ALPHAENV *pA;
    BGTEXENV *pTx;
    SPRITEu *s;
    NAZCA *w;
    struct nazcatbl *t;
    unsigned long dw0;
    unsigned long dw1;
    int i;
    int j;

    pA = &gmAlphaEnv;
    pTx = &bgTexEnv[1];

    *(long *) &pA->alpha1 = 68;
    *(long *) &pA->fba1 = 0;
    *(long *) &pA->texa = 0;
    *(long *) &pA->pabe = 0;

    pTx->gt0.PRIM = pTx[1].gt0.PRIM = 342;

    pTx[2].gt0.PRIM = pTx[3].gt0.PRIM = 342;

    pTx->gt0.PRE = pTx[1].gt0.PRE = pTx[2].gt0.PRE = pTx[3].gt0.PRE = 1;

    dw0 = 0x6400000000008001L;
    dw1 = 5460767;

    s = gmPkt;

    w = (NAZCA *) gmwork;

    for (j = 2; j > 0; j--) {
        *(long *) &s->gt0 = dw0;
        ((long *) &s->gt0)[1] = dw1;
        *(long *) &s->rgbaq0 = 0x80808080;
        *(long *) &s->uv0 = 0;
        *(long *) &s->uv1 = 0xCC02800;

        *(long *) &s[1].gt0 = dw0;
        ((long *) &s[1].gt0)[1] = dw1;
        *(long *) &s[1].rgbaq0 = 0x80808080;
        *(long *) &s[1].uv0 = 0;
        *(long *) &s[1].uv1 = 0x20002800;
        s += 2;

        t = nazcaTbl;
        for (i = 5; i >= 0; i--, s++, t++) {
            *(long *) &s->gt0 = dw0;
            ((long *) &s->gt0)[1] = dw1;
            *(long *) &s->rgbaq0 = 0x80808080;
            *(long *) &s->uv0 = t->u0 | ((long) t->v0 << 16);
            *(long *) &s->uv1 = t->u1 | ((long) t->v1 << 16);

            if (w) {
                w->pEnv = (void *) ((int) pTx + (i ? 544 : 816));

                w->x = t->x;
                w->y = t->y;

                w->w = t->u1 - t->u0;
                w->h = t->v1 - t->v0;
                w++;
            }
        }

        w = NULL;
    }
}

/*
================
coinGM
================
*/
static void coinGM(void)
{
    sceVu0IVECTOR pos[4];
    sceVu0IVECTOR ofs;
    BGTEXENV *pTx;
    RSPRITEu *pPk;
    COIN *w;
    void *p;
    int x;
    int y;
    int a;    // unused in the original as well
    int i;
    int j;

    pTx = bgTexEnv;

    pPk = (RSPRITEu *) gmPkt + (frameNo ? 9 : 0);

    OT_DATA(mainOTP, &gmAlphaEnv, 5);

    x = (FB_CENTER_X << 4) + 880;
    y = (FB_CENTER_Y << 4) + -256u;
    setTexEnvBG(mainOTP, pTx, 1);
    *(long *) &pPk->xyz0 = x | ((long) y << 16) | 0x100000000L;
    *(long *) &pPk->xyz1 = x | ((long) (y + 1656) << 16) | 0x100000000L;
    *(long *) &pPk->xyz2 = (x - 1520) | ((long) y << 16) | 0x100000000L;
    *(long *) &pPk->xyz3 = (x - 1520) | ((long) (y + 1656) << 16) | 0x100000000L;
    OT_REF(mainOTP, pPk, 6);

    x = (FB_CENTER_X << 4) + -1968u;
    y = (FB_CENTER_Y << 4) + 256;
    setTexEnvBG(mainOTP, &pTx[1], 1);
    *(long *) &pPk[1].xyz0 = x | ((long) y << 16) | 0x100000000L;
    *(long *) &pPk[1].xyz1 = (x + 4192) | ((long) y << 16) | 0x100000000L;
    *(long *) &pPk[1].xyz2 = x | ((long) (y + 440) << 16) | 0x100000000L;
    *(long *) &pPk[1].xyz3 = (x + 4192) | ((long) (y + 440) << 16) | 0x100000000L;
    OT_REF(mainOTP, (pPk + 1), 6);
    pPk += 2;

    setTexEnvBG(mainOTP, &pTx[2], 1);
    w = (COIN *) gmwork;
    p = NULL;
    for (i = 6; i > 0; i--, pPk++, w++) {
        pos[0][0] = -w->w / 2;
        pos[0][1] = -w->h / 4;
        pos[1][0] = (w->w / 2);
        pos[1][1] = -w->h / 4;
        pos[2][0] = -w->w / 2;
        pos[2][1] = (w->h / 4);
        pos[3][0] = (w->w / 2);
        pos[3][1] = (w->h / 4);
        ofs[0] = (FB_CENTER_X << 4) - 9u + w->x;
        ofs[1] = (FB_CENTER_Y << 4) - 2057u + w->y / 2;
        RotVectorZ(pos, pos, &ofs, w->deg, 4);

        *(long *) &pPk->xyz0 = pos[0][0] | ((long) pos[0][1] << 16) | 0x100000000L;
        *(long *) &pPk->xyz1 = pos[1][0] | ((long) pos[1][1] << 16) | 0x100000000L;
        *(long *) &pPk->xyz2 = pos[2][0] | ((long) pos[2][1] << 16) | 0x100000000L;
        *(long *) &pPk->xyz3 = pos[3][0] | ((long) pos[3][1] << 16) | 0x100000000L;
        OT_REF(mainOTP, pPk, 6);

        if (bgPause == 0) {
            w->deg += w->spd;

            w->y += 16;

            j = w->y - w->h / 2;
            if (j > 8192) {
                w->x = ((krand() & 0xFFF) % 320) << 4;
                w->y -= 11264;
            }
        }
    }

    setTexEnvBG(mainOTP, &pTx[3], 1);
    *(long *) &pPk->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | 0x100000000L;
    *(long *) &pPk->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | 0x100000000L;
    *(long *) &pPk->xyz2 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | 0x100000000L;
    *(long *) &pPk->xyz3 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | 0x100000000L;
    OT_REF(mainOTP, pPk, 6);
    return;
}

/*
================
initCoinGM
================
*/
static void initCoinGM(void)
{
    static struct cointbl coinTbl[6] = {
        { 0, 0, 2432, 2432, 800, 4800, 16 },
        { 0, 2432, 1536, 3968, 1600, 3200, 24 },
        { 1536, 2432, 2560, 3456, 3200, 1600, 48 },
        { 2560, 0, 3840, 1280, 2400, 0, 40 },
        { 2432, 1280, 3584, 2432, 1600, -1600, 40 },
        { 2560, 2432, 3968, 3840, 3200, -3200, 32 }
    };
    ALPHAENV *pA;
    BGTEXENV *pTx;
    RSPRITEu *s;
    COIN *w;
    struct cointbl *t;
    unsigned long dw0;
    unsigned long dw1;
    unsigned long p0;
    unsigned long p1;
    int i;
    int j;
    int x;    // unused in the original as well
    int y;    // unused in the original as well

    pA = &gmAlphaEnv;
    pTx = bgTexEnv;

    *(int *) &bgRgba[0] = 0x80000000;
    *(int *) &bgRgba[1] = 0x80000000;

    *(long *) &pA->alpha1 = 68;
    *(long *) &pA->fba1 = 0;
    *(long *) &pA->texa = 0;
    *(long *) &pA->pabe = 0;

    dw0 = 0xA400000000008001L;
    dw1 = 0x5353535310L;

    p0 = 276;
    p1 = 340;

    s = gmPkt;

    w = (COIN *) gmwork;

    for (j = 2; j > 0; j--) {
        *(long *) &s->gt0 = dw0;
        ((long *) &s->gt0)[1] = dw1;
        *(long *) &s->prim = p0;
        *(long *) &s->rgbaq0 = 0x80808080;
        *(long *) &s->uv0 = 0;
        *(long *) &s->uv1 = 3312;
        *(long *) &s->uv2 = 0x5F00000;
        *(long *) &s->uv3 = 0x5F00CF0;

        *(long *) &s[1].gt0 = dw0;
        ((long *) &s[1].gt0)[1] = dw1;
        *(long *) &s[1].prim = p0;
        *(long *) &s[1].rgbaq0 = 0x80808080;
        *(long *) &s[1].uv0 = 0;
        *(long *) &s[1].uv1 = 4192;
        *(long *) &s[1].uv2 = 0x3700000;
        *(long *) &s[1].uv3 = 0x3701060;
        s += 2;

        t = coinTbl;
        for (i = 5; i >= 0; i--, s++, t++) {
            *(long *) &s->gt0 = dw0;
            ((long *) &s->gt0)[1] = dw1;
            *(long *) &s->prim = p0;
            *(long *) &s->rgbaq0 = 0x80505050;
            *(long *) &s->uv0 = t->u0 | ((long) t->v0 << 16);
            *(long *) &s->uv1 = t->u1 | ((long) t->v0 << 16);
            *(long *) &s->uv2 = t->u0 | ((long) t->v1 << 16);
            *(long *) &s->uv3 = t->u1 | ((long) t->v1 << 16);

            if (w) {
                w->x = t->x;
                w->y = t->y;

                w->w = t->u1 - t->u0;
                w->h = t->v1 - t->v0;

                w->deg = 0;
                w->spd = t->spd;

                w++;
            }
        }

        w = NULL;

        *(long *) &s->gt0 = dw0;
        ((long *) &s->gt0)[1] = dw1;
        *(long *) &s->prim = p1;
        *(long *) &s->rgbaq0 = 0x80808080;
        *(long *) &s->uv0 = 0;
        *(long *) &s->uv1 = 10240;
        *(long *) &s->uv2 = 0x20000000;
        *(long *) &s->uv3 = 0x20002800;
        s++;
    }
}

/*
================
keyboardGM
================
*/
static void keyboardGM(void)
{
    static struct uvtbl uvTbl[2] = {
        { 0, 0x05000580 },
        { 1408, 0x05000B00 }
    };
    static FADETBL fadeTbl[6] = {
        { 0, 120, 0x80DBEE83, 0x80EE9683 },
        { 120, 240, 0x80EE9683, 0x80EE83B9 },
        { 240, 360, 0x80EE83B9, 0x808390EE },
        { 360, 480, 0x808390EE, 0x8083CEEE },
        { 480, 600, 0x8083CEEE, 0x8083E6BE },
        { 600, 720, 0x8083E6BE, 0x80DBEE83 }
    };
    BGTEXENV *pTx;
    SPRITEu *pPk;
    KEYBOARD *w;
    int x;    // unused in the original as well
    int y;    // unused in the original as well
    int a;    // unused in the original as well
    int i;
    int j;

    pTx = bgTexEnv;

    w = (KEYBOARD *) gmwork;

    i = w->fade;
    if (i >= 720) {
        i = 0;
    }
    j = GetGradation(i, fadeTbl);
    *(int *) &bgRgba[0] = j;
    *(int *) &bgRgba[1] = j;

    if (bgPause == 0) {
        w->fade = i + 1;
    }

    pPk = (SPRITEu *) gmPkt + (frameNo ? 3 : 0);

    setTexEnvBG(mainOTP, &pTx[1], 1);
    *(long *) &pPk->uv0 = 0;
    *(long *) &pPk->uv1 = 0x20002800;
    *(long *) &pPk->xyz0 = (unsigned int) ((FB_CENTER_X << 4) + -5112u)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | 0x100000000L;
    *(long *) &pPk->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5128)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | 0x100000000L;
    OT_REF(mainOTP, pPk, 4);
    pPk++;

    if (w->clear) {
        setTexEnvBG(mainOTP, pTx, 1);

        if (w->y < 0) {
            i = w->x;
            j = 10240;

            if (bgPause == 0) {
                i += w->spd;
            }
            if (i > 10240) {
                w->clear = 0;
            }
            w->x = i;
        } else {
            i = 0;
            j = w->x + 512;
            if (j < 0) {
                j = 0;
            }
        }
        *(long *) &pPk->uv0 = i;
        *(long *) &pPk->uv1 = j | 0x20000000;
        *(long *) &pPk->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5112u + i)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | 0x100000000L;
        *(long *) &pPk->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5112u + j)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | 0x100000000L;
        OT_REF(mainOTP, pPk, 4);
        pPk++;
    }

    if (w->y >= 0) {
        setTexEnvBG(mainOTP, &pTx[2], 1);

        i = ((w->pat >> 3) & 1);
        *(long *) &pPk->uv0 = uvTbl[i].uv0;
        *(long *) &pPk->uv1 = uvTbl[i].uv1;
        i = w->x;
        j = w->y;
        *(long *) &pPk->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + i)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + j / 2) << 16) | 0x100000000L;
        j += 1280;
        *(long *) &pPk->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + i + 1408)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + j / 2) << 16) | 0x100000000L;
        OT_REF(mainOTP, pPk, 4);

        if (bgPause == 0) {
            i += w->spd;
            w->pat++;
        }

        if (i > 10240) {
            w->x = 0;
            w->y = -1;

            w->wait = 660;
        } else {
            w->x = i;
        }
    }

    if (bgPause == 0) {
        if (w->wait > 0) {
            if (--w->wait <= 0) {
                w->x = -1408;
                w->y = (krand() & 0xF8) * 16 + 1024;

                w->clear = 1;
            }
        }
    }

    return;
}

/*
================
initKeyboardGM
================
*/
static void initKeyboardGM(void)
{
    BGTEXENV *pTx = bgTexEnv;
    SPRITEu *s;
    KEYBOARD *w;
    unsigned long dw0;
    unsigned long dw1;
    int i;    // unused in the original as well
    int j;

    *(int *) &bgRgba[0] = 0x80000000;
    *(int *) &bgRgba[1] = 0x80000000;

    pTx->gt0.PRIM = pTx[1].gt0.PRIM = pTx[2].gt0.PRIM = 342;

    pTx->gt0.PRE = pTx[1].gt0.PRE = pTx[2].gt0.PRE = 1;

    dw0 = 0x6400000000008001L;
    dw1 = 5460767;

    s = gmPkt;

    for (j = 6; j > 0; j--, s++) {
        *(long *) &s->gt0 = dw0;
        ((long *) &s->gt0)[1] = dw1;
        *(long *) &s->rgbaq0 = 0x80808080;
    }

    w = (KEYBOARD *) gmwork;
    w->wait = 300;
    w->y = -1;
    w->spd = 85;
    w->fade = 0;
    w->clear = 0;
    w->fade = 0;
}

/*
================
rocketGM
================
*/
static void rocketGM(void)
{
    sceVu0IVECTOR pos[4];
    sceVu0IVECTOR ofs[2];
    BGTEXENV *pTx;
    RSPRITEu *pPk;
    ROCKET *w;
    int x;    // unused in the original as well
    int y;
    int a;    // unused in the original as well
    int i;
    int j;

    pTx = &bgTexEnv[1];

    w = (ROCKET *) gmwork;

    pPk = (RSPRITEu *) gmPkt + (frameNo ? 9 : 0);

    if (bgPause == 0) {
        for (i = 0; i < 9; i++) {
            if ((j = w[i].spd) != 0) {
                y = w[i].y + j;

                if (j < 0) {
                    j = y + w[i].h;
                    if (j < 0) {
                        y += 32768;
                    }
                } else {
                    j = y - w[i].h;
                    if (j > 8192) {
                        y -= 32768;
                    }
                }
                w[i].y = y;
            }
        }
    }

    i = w[4].deg;
    j = w[5].deg;
    if (bgPause == 0) {
        i += 136;
        j += 22;

        w[8].deg += 13;
    }

    w[4].deg = i;
    w[3].deg = i / 60;
    w[2].deg = i / 720;
    w->deg = i / 1440;

    w[5].deg = j;
    w[1].deg = j / 10;

    setTexEnvBG(mainOTP, pTx, 1);
    pos[0][0] = -w->w / 2;
    pos[0][1] = -w->h / 4;
    pos[1][0] = (w->w / 2);
    pos[1][1] = -w->h / 4;
    pos[2][0] = -w->w / 2;
    pos[2][1] = (w->h / 4);
    pos[3][0] = (w->w / 2);
    pos[3][1] = (w->h / 4);
    ofs[0][0] = (FB_CENTER_X << 4) - 5129u + w->x;
    ofs[0][1] = (FB_CENTER_Y << 4) - 2057u + w->y / 2;
    RotVectorZ(pos, pos, ofs, w->deg, 4);
    *(long *) &pPk->xyz0 = pos[0][0] | ((long) pos[0][1] << 16) | 0x100000000L;
    *(long *) &pPk->xyz1 = pos[1][0] | ((long) pos[1][1] << 16) | 0x100000000L;
    *(long *) &pPk->xyz2 = pos[2][0] | ((long) pos[2][1] << 16) | 0x100000000L;
    *(long *) &pPk->xyz3 = pos[3][0] | ((long) pos[3][1] << 16) | 0x100000000L;
    OT_REF(mainOTP, pPk, 6);
    pPk++;
    w++;

    setTexEnvBG(mainOTP, &pTx[1], 1);
    pos[0][0] = -w->w / 2;
    pos[0][1] = -w->h / 4;
    pos[1][0] = (w->w / 2);
    pos[1][1] = -w->h / 4;
    pos[2][0] = -w->w / 2;
    pos[2][1] = (w->h / 4);
    pos[3][0] = (w->w / 2);
    pos[3][1] = (w->h / 4);
    ofs[1][0] = (FB_CENTER_X << 4) - 5129u + w->x;
    ofs[1][1] = (FB_CENTER_Y << 4) - 2057u + w->y / 2;
    RotVectorZ(pos, pos, &ofs[1], w->deg, 4);
    *(long *) &pPk->xyz0 = pos[0][0] | ((long) pos[0][1] << 16) | 0x100000000L;
    *(long *) &pPk->xyz1 = pos[1][0] | ((long) pos[1][1] << 16) | 0x100000000L;
    *(long *) &pPk->xyz2 = pos[2][0] | ((long) pos[2][1] << 16) | 0x100000000L;
    *(long *) &pPk->xyz3 = pos[3][0] | ((long) pos[3][1] << 16) | 0x100000000L;
    OT_REF(mainOTP, pPk, 6);
    pPk++;
    w++;

    setTexEnvBG(mainOTP, &pTx[2], 1);
    for (i = 3; i >= 0; i--) {
        pos[0][0] = -w->w / 2;
        pos[0][1] = -1000;
        pos[1][0] = (w->w / 2);
        pos[1][1] = -1000;
        pos[2][0] = -w->w / 2;
        pos[2][1] = 152;
        pos[3][0] = (w->w / 2);
        pos[3][1] = 152;
        j = i == 0;
        RotVectorZ(pos, pos, &ofs[j], w->deg, 4);
        *(long *) &pPk->xyz0 = pos[0][0] | ((long) pos[0][1] << 16) | 0x100000000L;
        *(long *) &pPk->xyz1 = pos[1][0] | ((long) pos[1][1] << 16) | 0x100000000L;
        *(long *) &pPk->xyz2 = pos[2][0] | ((long) pos[2][1] << 16) | 0x100000000L;
        *(long *) &pPk->xyz3 = pos[3][0] | ((long) pos[3][1] << 16) | 0x100000000L;
        OT_REF(mainOTP, pPk, 6);
        pPk++;
        w++;
    }

    setTexEnvBG(mainOTP, &pTx[3], 1);
    for (i = 3; i > 0; i--) {
        pos[0][0] = -w->w / 2;
        pos[0][1] = -w->h / 4;
        pos[1][0] = (w->w / 2);
        pos[1][1] = -w->h / 4;
        pos[2][0] = -w->w / 2;
        pos[2][1] = (w->h / 4);
        pos[3][0] = (w->w / 2);
        pos[3][1] = (w->h / 4);
        ofs[0][0] = (FB_CENTER_X << 4) - 5129u + w->x;
        ofs[0][1] = (FB_CENTER_Y << 4) - 2057u + w->y / 2;
        RotVectorZ(pos, pos, ofs, w->deg, 4);
        *(long *) &pPk->xyz0 = pos[0][0] | ((long) pos[0][1] << 16) | 0x100000000L;
        *(long *) &pPk->xyz1 = pos[1][0] | ((long) pos[1][1] << 16) | 0x100000000L;
        *(long *) &pPk->xyz2 = pos[2][0] | ((long) pos[2][1] << 16) | 0x100000000L;
        *(long *) &pPk->xyz3 = pos[3][0] | ((long) pos[3][1] << 16) | 0x100000000L;
        OT_REF(mainOTP, pPk, 6);
        pPk++;
        w++;
    }
    return;
}

/*
================
initRocketGM
================
*/
static void initRocketGM(void)
{
    static struct rockettbl rocketTbl[9] = {
        { 0, 0, 6400, 6400, 7360, 0, 8 },
        { 0, 0, 4096, 4096, 2560, 6144, 12 },
        { 1024, 0, 1536, 2304, 0, 0, 0 },
        { 512, 0, 1024, 2304, 0, 0, 0 },
        { 0, 0, 512, 2304, 0, 0, 0 },
        { 1536, 0, 2048, 2304, 0, 0, 0 },
        { 2432, 0, 3712, 3072, 1024, 4096, -48 },
        { 0, 2304, 2432, 4096, 9216, 8192, -80 },
        { 0, 0, 2432, 2304, 5120, 0, 32 }
    };
    BGTEXENV *pTx;
    RSPRITEu *s;
    ROCKET *w;
    struct rockettbl *t;
    unsigned long dw0;
    unsigned long dw1;
    unsigned long prm;
    int i;
    int j;

    pTx = &bgTexEnv[1];

    dw0 = 0xA400000000008001L;
    dw1 = 0x5353535310L;

    prm = 276;

    w = (ROCKET *) gmwork;

    s = gmPkt;

    for (j = 2; j > 0; j--) {
        t = rocketTbl;
        for (i = 0; i < 9; i++, s++, t++) {
            *(long *) &s->gt0 = dw0;
            ((long *) &s->gt0)[1] = dw1;

            *(long *) &s->prim = prm;
            *(long *) &s->rgbaq0 = 0x80808080;
            *(long *) &s->uv0 = t->u0 | ((long) t->v0 << 16);
            *(long *) &s->uv1 = t->u1 | ((long) t->v0 << 16);
            *(long *) &s->uv2 = t->u0 | ((long) t->v1 << 16);
            *(long *) &s->uv3 = t->u1 | ((long) t->v1 << 16);

            if (w) {
                w->deg = i == 7 ? 1024 : 0;
                w->w = t->u1 - t->u0;
                w->h = t->v1 - t->v0;
                w->x = t->x;
                w->y = t->y;
                w->spd = t->spd;
                w++;
            }
        }

        w = NULL;
    }
}

/*
================
solarGM
================
*/
static void solarGM(void)
{
    sceVu0IVECTOR pos[4];
    sceVu0IVECTOR ofs[2];
    BGTEXENV *pTx;
    RSPRITEu *pPk;
    SOLAR *w;
    int x;
    int y;
    int a;    // unused in the original as well
    int i;
    int j;

    pTx = &bgTexEnv[1];

    w = (SOLAR *) gmwork;

    pPk = (RSPRITEu *) gmPkt + (frameNo ? 5 : 0);

    OT_DATA(mainOTP, &gmAlphaEnv, 5);

    if (bgPause == 0) {
        for (i = 0; i < 2; i++) {
            if ((j = w[i].spd) != 0) {
                y = w[i].y + j;
                if (y > 12288) {
                    y -= 16384;
                }
                w[i].y = y;
            }
        }
    }

    setTexEnvBG(mainOTP, pTx, 1);
    pos[0][0] = -2752;
    pos[0][1] = -1392;
    pos[1][0] = 3904;
    pos[1][1] = -1392;
    pos[2][0] = -2752;
    pos[2][1] = 904;
    pos[3][0] = 3904;
    pos[3][1] = 904;
    ofs[0][0] = (FB_CENTER_X << 4) - 5129u + w->x;
    ofs[0][1] = (FB_CENTER_Y << 4) - 2057u + w->y / 2;
    RotVectorZ(pos, pos, ofs, w->deg, 4);
    *(long *) &pPk->xyz0 = pos[0][0] | ((long) pos[0][1] << 16) | 0x100000000L;
    *(long *) &pPk->xyz1 = pos[1][0] | ((long) pos[1][1] << 16) | 0x100000000L;
    *(long *) &pPk->xyz2 = pos[2][0] | ((long) pos[2][1] << 16) | 0x100000000L;
    *(long *) &pPk->xyz3 = pos[3][0] | ((long) pos[3][1] << 16) | 0x100000000L;
    OT_REF(mainOTP, pPk, 6);

    if (bgPause == 0) {
        w->deg += 13;
    }
    pPk++;
    w++;

    setTexEnvBG(mainOTP, &pTx[1], 1);
    pos[0][0] = -w->w / 2;
    pos[0][1] = -w->h / 4;
    pos[1][0] = (w->w / 2);
    pos[1][1] = -w->h / 4;
    pos[2][0] = -w->w / 2;
    pos[2][1] = (w->h / 4);
    pos[3][0] = (w->w / 2);
    pos[3][1] = (w->h / 4);
    ofs[1][0] = (FB_CENTER_X << 4) - 5129u + w->x;
    ofs[1][1] = (FB_CENTER_Y << 4) - 2057u + w->y / 2;
    RotVectorZ(pos, pos, &ofs[1], w->deg, 4);
    *(long *) &pPk->rgbaq0 = 0x80404040;
    *(long *) &pPk->xyz0 = pos[0][0] | ((long) pos[0][1] << 16) | 0x100000000L;
    *(long *) &pPk->xyz1 = pos[1][0] | ((long) pos[1][1] << 16) | 0x100000000L;
    *(long *) &pPk->xyz2 = pos[2][0] | ((long) pos[2][1] << 16) | 0x100000000L;
    *(long *) &pPk->xyz3 = pos[3][0] | ((long) pos[3][1] << 16) | 0x100000000L;
    OT_REF(mainOTP, pPk, 6);

    if (bgPause == 0) {
        w->deg += 22;
    }
    pPk++;
    w++;

    setTexEnvBG(mainOTP, &pTx[2], 1);
    for (i = 3; i > 0; i--, w++) {
        if (w->cnt > 0) {
            if (bgPause == 0) {
                w->cnt--;
            }
            if (w->cnt > 0) {
                continue;
            }

            w->x = 10240;
            w->y = (((krand() & 0x3F) + 64) << 4);

            w->spd = -48;
        }

        x = w->x;
        y = w->y;
        j = y > 4800 ? 428 - (y >> 4) : 128;

        if (j < 0) {
            w->cnt = ((krand() & 3) + 6) * 60;
        } else {
            *(long *) &pPk->rgbaq0 = ((long) j << 24) | 0x808080;
            *(long *) &pPk->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y / 2) << 16) | 0x100000000L;
            *(long *) &pPk->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x + w->w)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y / 2) << 16) | 0x100000000L;
            *(long *) &pPk->xyz2 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + (w->h + y) / 2) << 16) | 0x100000000L;
            *(long *) &pPk->xyz3 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x + w->w)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + (w->h + y) / 2) << 16) | 0x100000000L;
            OT_REF(mainOTP, pPk, 6);
            pPk++;

            if (bgPause == 0) {
                w->x -= 48;
                w->y += w->spd;

                w->spd += 1;
            }
        }
    }
    return;
}

/*
================
initSolarGM
================
*/
static void initSolarGM(void)
{
    static struct solartbl solarTbl[5] = {
        { 0, 0, 6656, 4592, 6912, 4096, 8 },
        { 0, 0, 4032, 4096, 2560, 0, 12 },
        { 0, 0, 1600, 1664, 0, 0, 300 },
        { 0, 0, 1600, 1664, 0, 0, 360 },
        { 0, 0, 1600, 1664, 0, 0, 420 }
    };
    ALPHAENV *pA;
    BGTEXENV *pTx;
    RSPRITEu *s;
    SOLAR *w;
    struct solartbl *t;
    unsigned long dw0;
    unsigned long dw1;
    unsigned long p0;
    unsigned long p1;
    int i;
    int j;

    pA = &gmAlphaEnv;
    pTx = &bgTexEnv[1];

    *(long *) &pA->alpha1 = 68;
    *(long *) &pA->fba1 = 0;
    *(long *) &pA->texa = 0;
    *(long *) &pA->pabe = 0;

    dw0 = 0xA400000000008001L;
    dw1 = 0x5353535310L;

    p0 = 276;
    p1 = 340;

    w = (SOLAR *) gmwork;

    s = gmPkt;

    for (j = 2; j > 0; j--) {
        t = solarTbl;
        for (i = 0; i < 5; i++, s++, t++) {
            *(long *) &s->gt0 = dw0;
            ((long *) &s->gt0)[1] = dw1;

            *(long *) &s->prim = i >= 2 ? p1 : p0;
            *(long *) &s->rgbaq0 = 0x80808080;
            *(long *) &s->uv0 = t->u0 | ((long) t->v0 << 16);
            *(long *) &s->uv1 = t->u1 | ((long) t->v0 << 16);
            *(long *) &s->uv2 = t->u0 | ((long) t->v1 << 16);
            *(long *) &s->uv3 = t->u1 | ((long) t->v1 << 16);

            if (w) {
                w->deg = 0;
                w->w = t->u1 - t->u0;
                w->h = t->v1 - t->v0;
                w->x = t->x;
                w->y = t->y;
                if (i < 2) {
                    w->spd = t->spd;
                } else {
                    w->cnt = t->spd;
                }
                w++;
            }
        }

        w = NULL;
    }
}

/*
================
gearGM
================
*/
static void gearGM(void)
{
    sceVu0IVECTOR pos[4];
    sceVu0IVECTOR ofs;
    BGTEXENV *pTx;
    RSPRITEu *pPk;
    GEARCTRL *g;
    GEAR *w;
    int x;
    int y;
    int a;    // unused in the original as well
    int i;
    int j;
    int n;

    pTx = &bgTexEnv[1];

    g = (GEARCTRL *) gmwork;
    w = (GEAR *) (g + 1);

    pPk = (RSPRITEu *) gmPkt + (frameNo ? 6 : 0);

    OT_DATA(mainOTP, &gmAlphaEnv, 5);

    for (i = 5, n = 5; i > 0; i--, w++) {
        setTexEnvBG(mainOTP, pTx++, 1);
        j = w->siz;
        pos[0][0] = -j / 2;
        pos[0][1] = -j / 4;
        pos[1][0] = j / 2;
        pos[1][1] = -j / 4;
        pos[2][0] = -j / 2;
        pos[2][1] = j / 4;
        pos[3][0] = j / 2;
        pos[3][1] = j / 4;
        ofs[0] = (FB_CENTER_X << 4) - 5129u + w->x;
        ofs[1] = (FB_CENTER_Y << 4) - 2057u + w->y / 2 - w->ofs / 2;
        RotVectorZ(pos, pos, &ofs, w->deg, 4);
        *(long *) &pPk->rgbaq0 = ((long) w->alpha << 24) | 0x808080;
        *(long *) &pPk->xyz0 = pos[0][0] | ((long) pos[0][1] << 16) | 0x100000000L;
        *(long *) &pPk->xyz1 = pos[1][0] | ((long) pos[1][1] << 16) | 0x100000000L;
        *(long *) &pPk->xyz2 = pos[2][0] | ((long) pos[2][1] << 16) | 0x100000000L;
        *(long *) &pPk->xyz3 = pos[3][0] | ((long) pos[3][1] << 16) | 0x100000000L;
        OT_REF(mainOTP, pPk, 6);
        pPk++;

        if (bgPause == 0) {
            switch (g->flag) {
            case 0:
                w->ofs -= 128;
                if (w->ofs <= 0) {
                    w->ofs = 0;
                    n--;
                }
                break;
            case 3:
                if (w->x > g->x) {
                    if (w->alpha) {
                        w->alpha -= 2;
                    } else {
                        n--;
                    }
                }
                break;
            case 5:
                w->ofs = (6 - i) * 2048 + 8192;
                w->alpha = 128;
                n--;
                break;
            }

            w->deg += w->spd * g->rate / 4096;
        }
    }

    if (g->degCnt > 0) {
        setTexEnvBG(mainOTP, pTx, 1);

        x = sini(g->deg + 1024) * 400 / 256 + 6144;
        y = sini(g->deg) + 8192;
        i = 2048;
        j = 1856;
        *(long *) &pPk->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x - i)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + (y - j) / 2) << 16) | 0x100000000L;
        *(long *) &pPk->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x + i)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + (y - j) / 2) << 16) | 0x100000000L;
        *(long *) &pPk->xyz2 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x - i)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + (y + j) / 2) << 16) | 0x100000000L;
        *(long *) &pPk->xyz3 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x + i)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + (y + j) / 2) << 16) | 0x100000000L;
        OT_REF(mainOTP, pPk, 6);

        g->x = x;

        if (bgPause == 0) {
            i = 7;
            g->deg -= i;
            g->degCnt -= i;
        }
    }

    if (bgPause == 0) {
        switch (g->flag) {
        case 0:
            if (n <= 0) {
                g->flag++;
            }
            break;
        case 1:
            g->rate += 13;
            if (g->rate >= 4096) {
                g->rate = 4096;
                g->cnt = 600;
                g->flag++;
            }
            break;
        case 2:
            if (--g->cnt <= 0) {
                g->deg = 0;
                g->degCnt = 2432;
                g->flag++;
            }
            break;
        case 3:
            if (n <= 0) {
                g->x = 10240;
                g->cnt = 600;
                g->flag++;
            }
            break;
        case 4:
            if (--g->cnt <= 0) {
                g->flag++;
            }
            break;
        case 5:
            if (n <= 0) {
                g->rate = 0;
                g->flag = 0;
            }
            break;
        }
    }
    return;
}

/*
================
initGearGM
================
*/
static void initGearGM(void)
{
    static struct geartbl gearTbl[5] = {
        { 3072, 1984, 5760, 16 },
        { 1408, 3008, 3584, -33 },
        { 3072, 5184, 4096, 16 },
        { 2432, 7616, 5312, -18 },
        { 2432, 8384, 2880, 18 }
    };
    ALPHAENV *pA;
    BGTEXENV *pTx;
    RSPRITEu *s;
    GEARCTRL *g;
    GEAR *w;
    struct geartbl *t;
    unsigned long dw0;
    unsigned long dw1;
    unsigned long p0;
    unsigned long p1;    // unused in the original as well
    int i;
    int j;

    pA = &gmAlphaEnv;
    pTx = bgTexEnv;

    pTx->gt0.PRIM = (int) pTx->gt0.PRIM | 0x40;

    *(long *) &pA->alpha1 = 68;
    *(long *) &pA->fba1 = 0;
    *(long *) &pA->texa = 0;
    *(long *) &pA->pabe = 0;

    dw0 = 0xA400000000008001L;
    dw1 = 0x5353535310L;

    p0 = 340;

    g = (GEARCTRL *) gmwork;
    w = (GEAR *) (g + 1);

    s = gmPkt;

    for (j = 2; j > 0; j--) {
        t = gearTbl;
        for (i = 0; i < 5; i++, s++, t++) {
            *(long *) &s->gt0 = dw0;
            ((long *) &s->gt0)[1] = dw1;

            *(long *) &s->prim = p0;
            *(long *) &s->uv0 = 0;
            *(long *) &s->uv1 = t->uv;
            *(long *) &s->uv2 = (long) t->uv << 16;
            *(long *) &s->uv3 = t->uv | ((long) t->uv << 16);

            if (w) {
                w->deg = 0;
                w->siz = t->uv;
                w->x = t->x;
                w->y = t->y;
                w->ofs = i * 2048 + 8192;
                w->spd = t->spd;

                w->alpha = 128;
                w++;
            }
        }
        w = NULL;

        *(long *) &s->gt0 = dw0;
        ((long *) &s->gt0)[1] = dw1;
        *(long *) &s->prim = p0;
        *(long *) &s->rgbaq0 = 0x80808080;
        *(long *) &s->uv0 = 0;
        *(long *) &s->uv1 = 4096;
        *(long *) &s->uv2 = 0xE800000;
        *(long *) &s->uv3 = 0xE801000;
        s++;
    }

    g->flag = 0;
    g->degCnt = 0;
    g->rate = 0;
    g->x = 10240;
}

/*
================
orbitGM
================
*/
static void orbitGM(void)
{
    static FADETBL fadeTbl[5] = {
        { 0, 300, 0x809E7E30, 0x809E8930 },
        { 300, 600, 0x809E8930, 0x8093309E },
        { 600, 900, 0x8093309E, 0x8030359E },
        { 900, 1200, 0x8030359E, 0x80309E93 },
        { 1200, 1500, 0x80309E93, 0x809E7E30 }
    };
    sceVu0IVECTOR pos[4];
    sceVu0IVECTOR ofs;
    BGTEXENV *pTx;
    RSPRITEu *pPk;
    ORBIT *w;
    int *f;
    int x;
    int y;
    int a;    // unused in the original as well
    int i;
    int j;

    pTx = bgTexEnv;

    f = (int *) gmwork;
    w = (ORBIT *) (f + 1);

    i = *f;
    if (i >= 1500) {
        i = 0;
    }
    j = GetGradation(i, fadeTbl);
    *(int *) &bgRgba[0] = j;
    *(int *) &bgRgba[1] = j;

    if (bgPause == 0) {
        *f = i + 1;
    }

    pPk = (RSPRITEu *) gmPkt + (frameNo ? 6 : 0);

    setTexEnvBG(mainOTP, pTx++, 1);
    *(long *) &pPk->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | 0x200000000L;
    *(long *) &pPk->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | 0x200000000L;
    *(long *) &pPk->xyz2 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | 0x200000000L;
    *(long *) &pPk->xyz3 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | 0x200000000L;
    OT_REF(mainOTP, pPk, 6);
    pPk++;

    setTexEnvBG(mainOTP, pTx, 1);
    for (i = 0; i < 5; i++, w++) {
        pos[0][0] = -w->w / 2;
        pos[0][1] = -w->h / 4;
        pos[1][0] = (w->w / 2);
        pos[1][1] = -w->h / 4;
        pos[2][0] = -w->w / 2;
        pos[2][1] = (w->h / 4);
        pos[3][0] = (w->w / 2);
        pos[3][1] = (w->h / 4);
        j = w->deg;
        x = sini(j + 1024) * w->range / 4096;
        y = sini(j) * w->range / 4096;
        ofs[0] = (FB_CENTER_X << 4) - 9u + x;
        ofs[1] = (FB_CENTER_Y << 4) - 1257u + y / 2;
        j = w->pitch;
        if (i >= 2) {
            j += w->deg;
        }
        RotVectorZ(pos, pos, &ofs, j, 4);
        j = 1;
        if (i > 2) {
            j++;
        }
        *(long *) &pPk->xyz0 = pos[0][0] | ((long) pos[0][1] << 16) | ((long) j << 32);
        *(long *) &pPk->xyz1 = pos[1][0] | ((long) pos[1][1] << 16) | ((long) j << 32);
        *(long *) &pPk->xyz2 = pos[2][0] | ((long) pos[2][1] << 16) | ((long) j << 32);
        *(long *) &pPk->xyz3 = pos[3][0] | ((long) pos[3][1] << 16) | ((long) j << 32);
        OT_REF(mainOTP, pPk, 6);
        pPk++;

        if (bgPause == 0) {
            w->deg += w->spd;

            if (i == 2) {
                w->pitch += 34;
            }
        }
    }
    return;
}

/*
================
initOrbitGM
================
*/
static void initOrbitGM(void)
{
    static struct orbittbl orbitTbl[6] = {
        { 0, 0, 10240, 8192, 0, 0, 0, 0 },
        { 1408, 0, 4096, 1408, 0, 3200, 2, 0 },
        { 1408, 1536, 4096, 2944, 1792, 4000, 4, 0 },
        { 3200, 2944, 4096, 4096, 3072, 4800, 6, 0 },
        { 0, 0, 1408, 2688, 2048, 5600, 8, 2048 },
        { 0, 2944, 3200, 4096, 2560, 6400, 10, 3072 }
    };
    ALPHAENV *pA;
    BGTEXENV *pTx;
    RSPRITEu *s;
    ORBIT *w;
    struct orbittbl *t;
    int *f;
    unsigned long dw0;
    unsigned long dw1;
    unsigned long p0;
    unsigned long p1;    // unused in the original as well
    int i;
    int j;

    pA = &gmAlphaEnv;
    pTx = &bgTexEnv[1];

    dw0 = 0xA400000000008001L;
    dw1 = 0x5353535310L;

    p0 = 276;

    f = (int *) gmwork;
    w = (ORBIT *) (f + 1);

    s = gmPkt;

    for (j = 2; j > 0; j--) {
        t = orbitTbl;
        for (i = 0; i < 6; i++, s++, t++) {
            *(long *) &s->gt0 = dw0;
            ((long *) &s->gt0)[1] = dw1;

            *(long *) &s->prim = p0;
            *(long *) &s->rgbaq0 = 0x80808080;
            *(long *) &s->uv0 = t->u0 | ((long) t->v0 << 16);
            *(long *) &s->uv1 = t->u1 | ((long) t->v0 << 16);
            *(long *) &s->uv2 = t->u0 | ((long) t->v1 << 16);
            *(long *) &s->uv3 = t->u1 | ((long) t->v1 << 16);

            if (i && w) {
                w->deg = t->deg;
                w->range = t->range;
                w->spd = t->spd;
                w->pitch = t->pitch;
                w->w = t->u1 - t->u0;
                w->h = t->v1 - t->v0;
                w++;
            }
        }
        w = NULL;
    }

    *f = 0;

    *(int *) &bgRgba[0] = 0x80000000;
    *(int *) &bgRgba[1] = 0x80000000;
}

/*
================
moeGM
================
*/
static void moeGM(void)
{
    sceVu0IVECTOR pos[4];
    sceVu0IVECTOR ofs;
    BGTEXENV *pTx;
    RSPRITEu *pPk;
    MOE *w;
    int x;    // unused in the original as well
    int y;    // unused in the original as well
    int a;    // unused in the original as well
    int i;
    int j;
    int k;    // unused in the original as well

    pTx = bgTexEnv;

    w = (MOE *) gmwork;

    pPk = (RSPRITEu *) gmPkt + (frameNo ? 4 : 0);

    OT_DATA(mainOTP, &gmAlphaEnv, 5);

    setTexEnvBG(mainOTP, pTx++, 1);
    *(long *) &pPk->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | 0x100000000L;
    *(long *) &pPk->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | 0x100000000L;
    *(long *) &pPk->xyz2 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | 0x100000000L;
    *(long *) &pPk->xyz3 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | 0x100000000L;
    OT_REF(mainOTP, pPk, 6);
    pPk++;

    for (i = 0; i < 3; i++, w++) {
        setTexEnvBG(mainOTP, pTx++, 1);
        pos[0][0] = -w->w / 2;
        pos[0][1] = -w->h / 4;
        pos[1][0] = (w->w / 2);
        pos[1][1] = -w->h / 4;
        pos[2][0] = -w->w / 2;
        pos[2][1] = (w->h / 4);
        pos[3][0] = (w->w / 2);
        pos[3][1] = (w->h / 4);
        ofs[0] = (FB_CENTER_X << 4) - 5129u + w->x;
        ofs[1] = (FB_CENTER_Y << 4) - 2057u + w->y / 2;
        RotVectorZ(pos, pos, &ofs, w->deg, 4);
        if (w->yspd < 0) {
            j = w->yspd + 128;
        } else {
            j = w->alpha - 120;
        }
        if (j < 0) {
            j = 0;
        }
        j = (j << 24) | (i == 0 ? 0x404040 : 0x808080);
        *(long *) &pPk->rgbaq0 = j;
        *(long *) &pPk->xyz0 = pos[0][0] | ((long) pos[0][1] << 16) | 0x100000000L;
        *(long *) &pPk->xyz1 = pos[1][0] | ((long) pos[1][1] << 16) | 0x100000000L;
        *(long *) &pPk->xyz2 = pos[2][0] | ((long) pos[2][1] << 16) | 0x100000000L;
        *(long *) &pPk->xyz3 = pos[3][0] | ((long) pos[3][1] << 16) | 0x100000000L;
        OT_REF(mainOTP, pPk, 6);
        pPk++;

        if (bgPause == 0) {
            w->x -= w->xspd;
            w->y += w->yspd;

            w->yspd += 1;

            if (w->x < w->xhit) {
                w->alpha -= 2;

                if (w->alpha <= 0) {
                    w->x = w->xbase;
                    w->y = w->ybase;
                    w->yspd = w->yspdbase;
                    w->alpha = 248;
                }
            }

            if (i == 0) {
                w->deg -= 34;
            }
        }
    }
    return;
}

/*
================
initMoeGM
================
*/
static void initMoeGM(void)
{
    static struct moetbl moeTbl[4] = {
        { 10240, 8192, 0, 0, 0, 0, 0 },
        { 4096, 4096, 12288, 4800, 64, -80, 4096 },
        { 3008, 3024, 11744, 6400, 32, -96, 6400 },
        { 2560, 2560, 11520, 8192, 72, -112, 4096 }
    };
    ALPHAENV *pA;
    BGTEXENV *pTx;
    RSPRITEu *s;
    MOE *w;
    struct moetbl *t;
    unsigned long dw0;
    unsigned long dw1;
    unsigned long p0;
    unsigned long p1;    // unused in the original as well
    int i;
    int j;

    pA = &gmAlphaEnv;
    pTx = bgTexEnv;

    i = 0x80000000;
    *(int *) &bgRgba[0] = i;
    *(int *) &bgRgba[1] = i;

    *(long *) &pA->alpha1 = 68;
    *(long *) &pA->fba1 = 0;
    *(long *) &pA->texa = 0;
    *(long *) &pA->pabe = 0;

    dw0 = 0xA400000000008001L;
    dw1 = 0x5353535310L;

    p0 = 340;

    w = (MOE *) gmwork;

    s = gmPkt;

    for (j = 2; j > 0; j--) {
        *(long *) &s->rgbaq0 = 0x80808080;

        t = moeTbl;
        for (i = 0; i < 4; i++, s++, t++) {
            *(long *) &s->gt0 = dw0;
            ((long *) &s->gt0)[1] = dw1;

            *(long *) &s->prim = p0;
            *(long *) &s->uv0 = 0;
            *(long *) &s->uv1 = t->u;
            *(long *) &s->uv2 = (long) t->v << 16;
            *(long *) &s->uv3 = t->u | ((long) t->v << 16);

            if (i && w) {
                w->xbase = t->x;
                w->ybase = t->y;
                w->w = t->u;
                w->h = t->v;
                w->xspd = t->xspd;
                w->yspdbase = t->yspd;
                w->xhit = t->xhit;
                w->alpha = 0;
                w->deg = 0;
                w++;
            }
        }
        w = NULL;
    }
}

/*
================
stampGM
================
*/
static void stampGM(void)
{
    BGTEXENV *pTx = &bgTexEnv[1];
    SPRITEu *pPk;
    short *w;
    int a;
    int i;
    int j;
    int k;    // unused in the original as well

    w = (short *) gmwork;

    pPk = (SPRITEu *) gmPkt + (frameNo ? 1 : 0);

    OT_DATA(mainOTP, &gmAlphaEnv, 5);

    i = w[0];
    switch (j = w[1]) {
        case 0:
            a = (300 - i) * 128 / 300;
            break;

        case 1:
            a = 128;
            break;

        case 2:
            a = i * 128 / 300;
            break;

        default:
            a = 0;
            break;
    }

    if (bgPause == 0) {
        if (--i <= 0) {
            i = 300;
            if (++j >= 4) {
                j = 0;
            }
        }
        w[0] = i;
        w[1] = j;
    }

    setTexEnvBG(mainOTP, pTx, 1);
    *(long *) &pPk->rgbaq0 = ((long) a << 24) | 0x808080;
    *(long *) &pPk->xyz0 = (unsigned int) ((FB_CENTER_X << 4) + -3072u)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) + -1152u) << 16) | 0x100000000L;
    *(long *) &pPk->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 3072)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 512) << 16) | 0x100000000L;
    OT_REF(mainOTP, pPk, 4);
    return;
}

/*
================
initStampGM
================
*/
static void initStampGM(void)
{
    ALPHAENV *pA = &gmAlphaEnv;
    BGTEXENV *pTx = &bgTexEnv[1];
    SPRITEu *s;
    short *w;
    unsigned long dw0;
    unsigned long dw1;
    int i;

    *(long *) &pA->alpha1 = 68;
    *(long *) &pA->fba1 = 0;
    *(long *) &pA->texa = 0;
    *(long *) &pA->pabe = 0;

    dw0 = 0x6400000000008001L;
    dw1 = 0x535310;

    w = (short *) gmwork;

    s = gmPkt;

    for (i = 2; i > 0; i--, s++) {
        *(long *) &s->gt0 = dw0;
        ((long *) &s->gt0)[1] = dw1;

        *(long *) &s->prim = 342;
        *(long *) &s->uv0 = 0;
        *(long *) &s->uv1 = 0x13401800;
    }

    w[0] = 300;
    w[1] = 0;
}

/*
================
flowerGM
================
*/
static void flowerGM(void)
{
    static FADETBL fadeTbl[6] = {
        { 0, 120, 0x80808080, 0x80506070 },
        { 120, 240, 0x80506070, 0x80508060 },
        { 240, 360, 0x80508060, 0x8070A060 },
        { 360, 480, 0x8070A060, 0x80B0A060 },
        { 480, 600, 0x80B0A060, 0x80D06070 },
        { 600, 720, 0x80D06070, 0x80808080 }
    };
    FLOWER *w;
    void *p;
    int *f;
    int i;
    int j;
    int x;
    int y;

    f = (int *) gmwork;
    w = (FLOWER *) (f + 1);

    i = *f;
    if (i >= 720) {
        i = 0;
    }
    j = GetGradation(i, fadeTbl);
    *(int *) &bgRgba[0] = j;

    if (bgPause == 0) {
        *f = i + 1;
    }

    setTexEnvBG(mainOTP, bgTexEnv, 1);

    p = gmPkt;
    for (i = 0; i < 6; i++, w++) {
        if (w->range < 11200) {
            DispRipple(p, w->x, w->y, 1, 32, 7, w->range, 256, ripTbl, ripCol, *(unsigned int *) &bgRgba[0], 4);

            if (bgPause == 0) {
                w->range += w->spd;
            }
        } else {
            if (i < 3) {
                x = 1536;
                y = 1792;
            } else {
                x = 7168;
                y = 5376;
            }
            j = krand();
            w->x = ((j & 0x7C) << 4) + x;
            w->y = ((j & 0x7C00) >> 4) + y;
            w->range = 0;
            w->spd = (krand() & 0x1F) + 8;
        }

        p = (void *) ((int) p + 24320);
    }

    return;
}

/*
================
initFlowerGM
================
*/
static void initFlowerGM(void)
{
    BGTEXENV *pTx = bgTexEnv;
    FLOWER *w;
    int *f;
    int i;
    int j;

    pTx->tex11.MMAG = 1;

    f = (int *) gmwork;
    w = (FLOWER *) (f + 1);

    for (i = 0; i < 7; i++) {
        j = sini(i * 2048 / 6 + 1024);

        ripTbl[i] = (4096 - sini(i * 2048 / 6 + 1024)) / 2;
    }
    for (i = 0; i < 7; i++) {
        j = sini(i * 2048 / 6);
        j = j * j / 4096;
        ripCol[i] = j * j / 4096;
    }

    *f = 0;

    w->range = w[1].range = w[2].range = w[3].range = w[4].range = w[5].range = 11200;
}

/*
================
heelGM
================
*/
static void heelGM(void)
{
    static struct heeltbl heelTbl[5] = {
        { 0, 0x0E000C00, 256, 256, 3328, 2048 },
        { 0, 0x0A000C00, 3200, 256, 6272, 1536 },
        { 0, 0x18000A00, 7520, 768, 10080, 3840 },
        { 0, 0x08000C00, 7168, 2816, 10240, 3840 },
        { 0, 0x0E000A00, 256, 1920, 2816, 3712 }
    };
    SPRITEu *pPk;
    HEEL *w;
    struct heeltbl *t;
    int x;    // unused in the original as well
    int y;    // unused in the original as well
    int a;
    int i;
    int j;

    w = gmWork;

    pPk = (SPRITEu *) gmPkt + (frameNo ? 5 : 0);

    OT_DATA(mainOTP, &gmAlphaEnv, 5);

    for (i = 0; i < 2; i++) {
        if (w->fade > 0) {
            j = w->old;
            if (i == 0 && j >= 0) {
                a = w->fade;
            } else {
                if (j < 0) {
                    i++;
                }
                a = 128 - w->fade;
                j = w->id;

                if (bgPause == 0) {
                    w->fade--;
                }

                if (w->fade <= 0) {
                    w->wait = 60;
                }
            }
        } else {
            if (i == 0) {
                continue;
            }
            a = 128;
            j = w->id;

            if (bgPause == 0) {
                w->wait--;
            }

            if (w->wait <= 0) {
                w->old = j;
                w->id = j + 1 <= 4 ? j + 1 : 0;
                w->fade = 128;
            }
        }

        setTexEnvBG(mainOTP, &bgTexEnv[j + 1], 1);

        t = &heelTbl[j];
        *(long *) &pPk->rgbaq0 = ((long) a << 24) | 0x808080;
        *(long *) &pPk->uv0 = t->uv0;
        *(long *) &pPk->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + t->x0)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + t->y0) << 16) | 0x100000000L;
        *(long *) &pPk->uv1 = t->uv1;
        *(long *) &pPk->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + t->x1)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + t->y1) << 16) | 0x100000000L;
        OT_REF(mainOTP, pPk, 4);
        pPk++;
    }

    return;
}

/*
================
initHeelGM
================
*/
static void initHeelGM(void)
{
    ALPHAENV *pA = &gmAlphaEnv;
    SPRITEu *s;
    HEEL *w;
    unsigned long dw0;
    unsigned long dw1;
    int i;
    int j;

    *(long *) &pA->alpha1 = 68;
    *(long *) &pA->fba1 = 0;
    *(long *) &pA->texa = 0;
    *(long *) &pA->pabe = 0;

    dw0 = 0x6400000000008001L;
    dw1 = 0x535310;

    s = gmPkt;

    for (j = 2; j > 0; j--) {
        for (i = 0; i < 5; i++, s++) {
            *(long *) &s->gt0 = dw0;
            ((long *) &s->gt0)[1] = dw1;

            *(long *) &s->prim = 342;
        }
    }

    gmWork = w = ttMalloc(16);

    w->id = 0;
    w->wait = 0;
    w->fade = 128;
    w->old = -1;
}

/*
================
colorGM
================
*/
static void colorGM(void)
{
    static FADETBL fadeTbl[6] = {
        { 0, 300, 0x809C87B1, 0x808F91CA },
        { 300, 600, 0x808F91CA, 0x8088B7CF },
        { 600, 900, 0x8088B7CF, 0x8076B69F },
        { 900, 1200, 0x8076B69F, 0x80A9B195 },
        { 1200, 1500, 0x80A9B195, 0x80BC809B },
        { 1500, 1800, 0x80BC809B, 0x809C87B1 }
    };
    void *p;    // unused in the original as well
    int *f;
    int i;
    int j;
    int x;    // unused in the original as well
    int y;    // unused in the original as well

    f = (int *) gmwork;

    i = *f;
    if (i >= 1800) {
        i = 0;
    }
    j = GetGradation(i, fadeTbl);
    *(int *) &bgRgba[0] = j;

    if (bgPause == 0) {
        *f = i + 1;
    }

    return;
}

/*
================
initColorGM
================
*/
static void initColorGM(void)
{
    int *f;
    int i;    // unused in the original as well
    int j;    // unused in the original as well

    f = (int *) gmwork;

    *f = 0;
}

/*
================
chakkunGM
================
*/
static void chakkunGM(void)
{
    static FADETBL fadeTbl[4] = {
        { 0, 120, 0x80E0A8E8, 0x80A8DBE8 },
        { 120, 240, 0x80A8DBE8, 0x80C6E8A8 },
        { 240, 360, 0x80C6E8A8, 0x80E8A8B2 },
        { 360, 480, 0x80E8A8B2, 0x80E0A8E8 }
    };
    static short posTbl[16][2] = {
        { 0 },
        { -2240, -1280 },
        { -1440, -640 },
        { -2240 },
        { -1280, 640 },
        { -1920, 1200 },
        { -3680, -960 },
        { -3520, -320 },
        { -3680, 320 },
        { -3520, 960 },
        { -4960, -560 },
        { -5120, 80 },
        { -4960, 720 },
        { -6240, -400 },
        { -6240, 320 },
        { -9600 }
    };
    sceVu0IVECTOR pos[4];
    sceVu0IVECTOR ofs;
    BGTEXENV *pTx;
    RSPRITEu *pPk;
    CHA_CTRL *c;
    CHAKKUN *w;
    short *o;
    int x;
    int y;
    int u;
    int v;
    int ox;
    int oy;
    int si;
    int cs;
    int deg;
    int rev;
    int tex;
    int i;
    int j;
    int k;

    pTx = bgTexEnv;

    pPk = (RSPRITEu *) gmPkt + (frameNo ? 16 : 0);

    c = (CHA_CTRL *) gmwork;
    w = (CHAKKUN *) (c + 1);

    i = c->fade;
    k = c->fCnt;

    if (i >= 480) {
        i = 0;
    }

    j = GetGradation(i, fadeTbl);
    *(int *) &bgRgba[0] = j;
    *(int *) &bgRgba[1] = j;

    if (bgPause == 0) {
        if (k > 0) {
            c->fCnt = k -= 1;
            c->fade = i += 1;
        }

        if (--c->wait <= 0) {
            if (c->spd) {
                c->fCnt = 120;
                c->wait = ((krand() & 3) + 10) * 60;
                c->spd = 0;
            } else {
                i = gameStatus.roundTimer;
                j = krand();
                i = (i + j) & 0x3F0;
                i = (j & 0x800) + i - 512;
                c->deg = i;
                c->x = sini(i + 1024) * -6400 / 4096;
                c->y = sini(i) * -6400 / 4096;
                c->spd = 256;
                c->wait = 93;
            }
        }
    }

    x = c->x;
    y = (c->y / 2);
    deg = c->deg;
    rev = (deg - 1024) & 0x800;

    si = sini(deg);
    cs = sini(deg + 1024);

    if (bgPause == 0) {
        c->x += c->spd * cs / 4096;
        c->y += c->spd * si / 4096;
    }

    o = posTbl[0];

    for (tex = -1, i = 0; i < 16; i++, w++, o += 2) {
        j = w->id;
        if (tex != j) {
            tex = j;
            setTexEnvBG(mainOTP, &pTx[tex], 1);
        }

        j = (w->w / 2);
        pos[0][0] = pos[2][0] = -j;
        pos[1][0] = pos[3][0] = j;

        k = (w->h / 4);
        if (rev) {
            pos[0][1] = pos[1][1] = -k;
            pos[2][1] = pos[3][1] = k;
        } else {
            pos[0][1] = pos[1][1] = k;
            pos[2][1] = pos[3][1] = -k;
        }

        j = *o;
        k = o[1];
        ox = j * cs / 4096 - k * si / 2048;
        oy = j * si / 8192 + k * cs / 4096;
        ofs[0] = (FB_CENTER_X << 4) - 9u + x + ox;
        ofs[1] = (FB_CENTER_Y << 4) - 9u + y + oy;
        RotVectorZ(pos, pos, &ofs, deg, 4);

        if (i) {
            u = 1408;
            v = 1280;
        } else {
            u = 2560;
            v = 2048;
        }
        j = w->pat & 8 & 0xFF ? u : 0;
        k = j + u;
        *(long *) &pPk->uv0 = j;
        *(long *) &pPk->uv1 = k;
        *(long *) &pPk->uv2 = j | ((long) v << 16);
        *(long *) &pPk->uv3 = k | ((long) v << 16);

        *(long *) &pPk->xyz0 = pos[0][0] | ((long) pos[0][1] << 16) | 0x100000000L;
        *(long *) &pPk->xyz1 = pos[1][0] | ((long) pos[1][1] << 16) | 0x100000000L;
        *(long *) &pPk->xyz2 = pos[2][0] | ((long) pos[2][1] << 16) | 0x100000000L;
        *(long *) &pPk->xyz3 = pos[3][0] | ((long) pos[3][1] << 16) | 0x100000000L;
        OT_REF(mainOTP, pPk, 6);
        pPk++;

        if (bgPause == 0) {
            w->pat++;
        }
    }
    return;
}

/*
================
initChakkunGM
================
*/
static void initChakkunGM(void)
{
    static struct chakkuntbl chakkunTbl[3] = {
        { 2560, 2048 },
        { 1984, 1664 },
        { 1408, 1280 }
    };
    RSPRITEu *s;
    CHA_CTRL *c;
    CHAKKUN *w;
    struct chakkuntbl *t;
    unsigned long dw0;
    unsigned long dw1;
    unsigned long p0;
    int i;
    int j;

    dw0 = 0xA400000000008001L;
    dw1 = 0x5353535310L;

    p0 = 276;

    c = (CHA_CTRL *) gmwork;
    w = (CHAKKUN *) (c + 1);

    s = gmPkt;

    for (j = 2; j > 0; j--) {
        for (i = 0; i < 16; i++, s++) {
            *(long *) &s->gt0 = dw0;
            ((long *) &s->gt0)[1] = dw1;

            *(long *) &s->prim = p0;
            *(long *) &s->rgbaq0 = 0x80808080;

            if (w) {
                if (i == 0) {
                    t = chakkunTbl;
                } else if (i < 6) {
                    t = &chakkunTbl[1];
                } else {
                    t = &chakkunTbl[2];
                }
                w->id = i ? (i - 1) % 3 + 1 : 0;
                w->pat = krand() & 0xFF;
                w->w = t->w;
                w->h = t->h;
                w++;
            }
        }
        w = NULL;
    }

    c->fCnt = c->fade = c->wait = 0;

    c->spd = 0;

    *(int *) &bgRgba[0] = 0x80000000;
    *(int *) &bgRgba[1] = 0x80000000;
}

/*
================
polkaGM
================
*/
static void polkaGM(void)
{
    BGTEXENV **w;
    SPRITEu *pPk;
    int x;
    int y;
    int i;    // unused in the original as well

    pPk = (SPRITEu *) gmPkt + (frameNo ? 48 : 0);

    w = (BGTEXENV **) gmwork;

    setTexEnvBG(mainOTP, *w, 1);
    for (y = 0; y < 4096; y += 704) {
        for (x = 0; x < 10240; x += 1408) {
            *(long *) &pPk->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y) << 16) | 0x100000000L;
            *(long *) &pPk->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x + 1408)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y + 704) << 16) | 0x100000000L;
            OT_REF(mainOTP, pPk, 4);
            pPk++;
        }
    }

    return;
}

/*
================
initPolkaGM
================
*/
static void initPolkaGM(void)
{
    BGTEXENV **w;
    BGTEXENV *pTx = bgTexEnv;
    SPRITEu *s;
    unsigned int *c;    // unused in the original as well
    unsigned long dw0;
    unsigned long dw1;
    int i;
    int x;
    int y;

    w = (BGTEXENV **) gmwork;

    *w = pTx = &pTx[gameStatus.type];

    pTx->gt0.PRIM = 278;
    pTx->gt0.PRE = 1;

    dw0 = 0x6400000000008001L;
    dw1 = 5460767;

    s = gmPkt;

    for (i = 2; i > 0; i--) {
        for (y = 0; y < 4096; y += 704) {
            for (x = 0; x < 10240; x += 1408) {
                *(long *) &s->gt0 = dw0;
                ((long *) &s->gt0)[1] = dw1;

                *(long *) &s->rgbaq0 = 0x80808080;
                *(long *) &s->uv0 = 0;
                *(long *) &s->uv1 = 0x5800580;
                s++;
            }
        }
    }
}
