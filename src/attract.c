// attract.c -- the film before the title: the characters one by one, then the rocket

#include "common.h"

static TEXDEFENV atTexDefEnv = {
    { 7, 1, 0, 0, 0, 0, 0, 1, 14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 1, 7, 0, 0, 0, 0, 1, 2, 0 }, 71,
    { 0, 0, 0, 0, 0, 0, 0 }, 8, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, 20, { 0, 1, 0, 1, 0, 0, 0 }, 66, { 0, 0 }, 74,
    { 0, 0, 0, 0, 0, 0 }, 59, { 0, 0 }, 73
};
static const unsigned long tex1Reg[][4] __attribute__((aligned(16))) = {
    { 0x1000000000008001L, 14, 0, 20 },
    { 0x1000000000008001L, 14, 32, 20 }
};
static const unsigned long testReg[][4] __attribute__((aligned(16))) = {
    { 0x1000000000008001L, 0xE, 0x5000F, 0x47 },
    { 0x1000000000008001L, 0xE, 0x3200F, 0x47 },
    { 0x1000000000008001L, 0xE, 0x3000F, 0x47 }
};
int attractFlag;
static int atrReadFlag;
static int atrAbort;
static TEXTRENV *atTexEnv;
static int univX;
static int univY;
static unsigned int fungilaBgCol;

/*
================
readAttractTextureTask

Loads the textures while the film already runs.
================
*/
static void readAttractTextureTask(void)
{
    TEXTRENV *tp;
    int b;    // unused in the original as well
    int bp;
    int max;
    int i;
    int j;
    int k;

    tp = atTexEnv;

    max = RF_atrrom[0].fileNum - 1;
    bp = 14460;
    k = 0;
    for (i = 0; i < max; i++, tp++) {
        j = LoadTexture(tp, RF_atrrom, i, NULL);
        if (j > k) {
            k = j;
        }

        if (atrAbort) {
            break;
        }

        j = bp + tp->cBlock;
        tp->tex01.CBP = tp->bbb1.DBP = bp;
        tp->tex01.TBP0 = tp->bbb0.DBP = j;

        tp->pad[0] = 1;
    }

    atrReadFlag = 0;
}

/*
================
checkStandbyTexture

Whether a texture has been loaded.
================
*/
static int checkStandbyTexture(TEXTRENV *tp)
{
    return tp->pad[0];
}

/*
================
moveAnm

Goes on with an animation; its commands jump and repeat.
================
*/
static PLANM *moveAnm(PLANM *an, int *pat, int *cnt, int *loop)
{
    int i;
    int j;
    int k;

    i = *pat;
    j = *cnt;
    if (--j <= 0) {
        if (i >= 0) {
            k = *loop;

            j = an[i].flag;
            switch (j & 0xC0) {
            case 0xC0:
                if (--k > 0) {
                case 64:
                    i -= j & 0x3F;
                    break;
                case 128:
                    if (k <= 0) {
                        k = (j & 0x3F) + 1;
                    }
                }
                // fall through
            case 0:
                i++;
                break;
            }
        } else {
            i = 0;
        }
        j = an[i].cnt;
        if (j < 0) {
            j = -j;
        }
        *pat = i;
        *loop = k;
    }
    *cnt = j;
    an = &an[i];

    return an;
}

/*
================
putUniverse

The sky behind the scenes, at univX and univY.
================
*/
static int putUniverse(ttOT *otp, SPRITEu *sp, u_long128 *tb, unsigned long gt, unsigned long pr, int z)
{
    TEXTRENV *tp = texZone;
    int x;
    int y;
    int i;
    int j;
    int k;

    *(long *) otp->otP = 0x10000000;
    ((long *) otp->otP)[1] = 0x11000000;
    otp->otP++;

    OT_REF(otp, &tp->gt1, 6);

    x = univX;
    if (x < -3072) {
        x = -3072;
    } else if (x > 3072) {
        x = 3072;
    }
    univX = x;
    x += 3072;
    i = (x >> 4) & 0x180;
    x &= 0x7FF;

    y = univY;
    if (y < 0) {
        y = 0;
    } else if (y > 8192) {
        y = 8192;
    }
    univY = y;
    y = 8192 - y;
    j = ((y >> 4) & 0xFF80) * 1024;
    y = (y & 0x7FF) / 2;

    i = (int) tp->pPixel + i + j;
    k = (int) tb;
    for (j = 640; j > 0; j--) {
        *(long *) k = ((long) (unsigned int) i << 32) | 0x30000030;
        ((long *) k)[1] = 0x5100003000000000L;
        i += 1024;
        k += 16;
    }
    *(long *) k = 0x60000000;
    ((long *) k)[1] = 0;

    *(long *) otp->otP = ((long) (unsigned int) tb << 32) | 0x50000000;
    ((long *) otp->otP)[1] = 0;
    otp->otP++;

    *(long *) otp->otP = 0x10000000;
    ((long *) otp->otP)[1] = 0x11000000;
    otp->otP++;

    OT_REF(otp, &tp->gt3, 5);

    i = (int) tp->pClut;
    j = tp->sClut >> 4;
    *(long *) otp->otP = ((long) (unsigned int) i << 32) | 0x30000000 | j;
    ((long *) otp->otP)[1] = (long) (unsigned int) (j | 0x51000000) << 32;
    otp->otP++;

    OT_REF(otp, tp, 3);

    *(long *) &sp->gt0 = gt;
    ((long *) &sp->gt0)[1] = 0x535310;
    *(long *) &sp->prim = pr;
    *(long *) &sp->rgbaq0 = 0x80808080;
    *(long *) &sp->uv0 = 0;
    *(long *) &sp->uv1 = 0x28003000;
    *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120 - x)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048 - y) << 16) | ((long) z << 32);
    *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120 - x + 12288)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048 - y + 5120) << 16) | ((long) z << 32);
    OT_REF(otp, sp, 4);

    return 1;
}

/*
================
dispSignature
================
*/
static int dispSignature(ttOT *otp, TEXTRENV *tpTop, SPRITEu *spTop, unsigned long gt, unsigned long pr)
{
    TEXTRENV *tp = tpTop;
    SPRITEu *sp;
    int fade;
    int phase;
    int cnt;
    int wait;
    int bilinear;
    int x0;
    int y0;
    int x1;
    int y1;
    int u0;
    int v0;
    int u1;
    int v1;
    int z;
    int w;
    int h;
    int i;
    int j;
    int spn;
    int spMax;

    spMax = 0;

    for (i = 0; !checkStandbyTexture(tpTop); i++) {
        if (atrAbort < 0) {
            return 1;
        }
        ttDelayTask(1);
    }

    seq_on(SEQ_DEMO, 1, playSeq, sequence);

    fungilaBgCol = *(unsigned int *) tp->pClut;

    fade = 32;

    cnt = 8;

    phase = 0;

    wait = 80;

    bilinear = 0;

    z = 1;

    do {
        spn = 0;

        if (atrAbort < 0) {
            return 1;
        }

        setDefaultEnv(otp);
        OT_DATA(otp, &atTexDefEnv, 8);
        sp = spTop;

        if (fade > 0) {
            i = --fade;
            i = (32 - i) * 4;
        } else {
            i = 128;
        }
        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;

        *(long *) &sp->prim = 326;
        *(long *) &sp->rgbaq0 = ((long) i << 24) | 0xFFFFFF;
        *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        spn++;

        if (fade > 0) {
            goto next;
        }

        u0 = 0;
        v0 = 64;
        u1 = 4096;
        v1 = 4928;

        if (phase < 3) {
            if (phase <= 0) {
                i = 8 - cnt--;
                w = h = i * 512;

                if (cnt <= 0) {
                    cnt = 20;
                    w = h = 4096;
                    phase++;
                }
            } else if (phase < 2) {
                if (cnt >= 16) {
                    h += 76;
                } else {
                    h -= 76;
                    if (h < 4096) {
                        h = 4096;
                    }
                }
                if (cnt <= 12) {
                    w -= 76;
                    if (w < 4096) {
                        w = 4096;
                    }
                } else if (cnt < 18) {
                    w += 76;
                }

                if (--cnt <= 0) {
                    phase++;
                }
            } else {
                w = h = 4096;

                if (--wait <= 0) {
                    cnt = 60;
                    bilinear = 1;
                    phase++;
                }
            }

            i = w;
            j = h * 2496 / 4096;

            x0 = 5120 - i / 2;
            x1 = x0 + i;
            y0 = 2048 - j / 2;
            y1 = y0 + j;
        } else if (phase < 4) {
            i = w;
            j = w * 2496 / 4096;

            if (w > 18432) {
                x0 = 1504;
                i /= 2;
                j /= 2;
                u0 = 2048;
                v1 = 2496;
            } else {
                x0 = 3552;
            }
            x0 = 6624 - x0 * w / 4096;
            x1 = x0 + i;
            y0 = 1088 - w * 320 / 4096;
            y1 = y0 + j;

            if (--cnt <= 0) {
                phase++;
            } else {
                w += 1297;
            }
        }

        SetTexture(otp, tp, -1, 0);

        if (bilinear) {
            OT_DATA(otp, &tex1Reg[1], 2);
        }
        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;
        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = 0x80808080;
        *(long *) &sp->uv0 = u0 | ((long) v0 << 16);
        *(long *) &sp->uv1 = u1 | ((long) v1 << 16);
        *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x0)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y0) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x1)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y1) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        spn++;

        if (bilinear) {
            OT_DATA(otp, tex1Reg, 2);
        }

    next:
        ttDelayTask(1);
    } while (phase < 4);

    return 0;
}

/*
================
dispFungila
================
*/
static int dispFungila(ttOT *otp, TEXTRENV *tpTop, SPRITEu *spTop, unsigned long gt, unsigned long pr)
{
    static const PLANM fungilaAnmTbl[9] = {
        { 3, 80, 40, 0, 0, 16, 0 },
        { 2, 80, 40, 0, 0, 3, 0 },
        { 1, 80, 40, 0, 0, 6, 0 },
        { 2, 80, 40, 0, 0, 4, 0 },
        { 3, 80, 40, 0, 0, 4, 0 },
        { 4, 80, 40, 0, 0, 3, 0 },
        { 3, 80, 40, 0, 0, 2, 0 },
        { 2, 80, 40, 0, 0, 2, 0 },
        { 1, 80, 40, 0, 0, 6, 64 }
    };
    TEXTRENV *tp;
    SPRITEu *sp;
    PLANM *an;
    int anmPat;
    int anmCnt;
    int anmLoop;
    int phase;
    int cnt;
    int wait;    // unused in the original as well
    int bilinear;    // unused in the original as well
    int y;
    int z;
    int s;
    int oy;
    int os;
    int i;
    int j;
    int k;
    int spn;
    int spMax;

    tp = tpTop;

    spMax = 0;

    for (i = 0; !checkStandbyTexture(&tpTop[Rom_atrrom_tim_demob0_tm2]); i++) {
        if (atrAbort < 0) {
            return 1;
        }
        ttDelayTask(1);
    }

    phase = 0;
    cnt = 52;

    anmPat = anmCnt = -1;

    y = 10400;
    s = 8192;

    oy = -3920;
    os = 2048;

    z = 1;

    do {
        spn = 0;

        if (atrAbort < 0) {
            return 1;
        }

        setDefaultEnv(otp);
        OT_DATA(otp, &atTexDefEnv, 8);
        sp = spTop;

        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;

        *(long *) &sp->prim = 326;
        *(long *) &sp->rgbaq0 = fungilaBgCol;
        *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        spn++;

        if (phase <= 0) {
            y -= 160;
            if (y < 7840) {
                y = 7840;
            }

            if (--cnt <= 0) {
                cnt = 98;
                phase++;
            }
        } else if (phase < 2) {
            y -= 80;
            if (y < 0) {
                y = 0;
            }

            if (cnt < 8) {
                s -= 512;
                if (s < 4096) {
                    s = 4096;
                }
            }

            if (--cnt <= 0) {
                cnt = 10;
                phase++;
            }
        } else if (--cnt <= 0) {
            phase++;
        }

        an = moveAnm(fungilaAnmTbl, &anmPat, &anmCnt, &anmLoop);
        SetTexture(otp, &tp[an->rom], -1, 0);
        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;
        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = 0x80808080;
        *(long *) &sp->uv0 = 0;
        *(long *) &sp->uv1 = 0x14002800;
        k = os * s / 4096;
        i = k * 5120 / 4096;
        j = k * 2560 / 4096;
        k = oy * s / 4096;
        *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - i)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048 + y + k - j) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + i)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048 + y + k) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        spn++;

        SetTexture(otp, &tp[5], -1, 0);
        OT_DATA(otp, &tex1Reg[1], 2);
        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;
        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = 0x80808080;
        *(long *) &sp->uv0 = 0x200000;
        *(long *) &sp->uv1 = 0x28002800;
        i = s * 5120 / 4096;
        j = s * 5104 / 4096;
        *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - i)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048 + y - j) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + i)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048 + y) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        OT_DATA(otp, tex1Reg, 2);
        sp++;
        spn++;

        ttDelayTask(1);
    } while (phase < 3);

    return 0;
}

/*
================
dispPinky
================
*/
static int dispPinky(ttOT *otp, TEXTRENV *tpTop, SPRITEu *spTop, unsigned long gt, unsigned long pr)
{
    TEXTRENV *tp = &tpTop[Rom_atrrom_tim_democ0_tm2];
    SPRITEu *sp;
    int phase;
    int cnt;
    int deg;
    int z;
    int s;
    int w;
    int i;
    int j;
    int k;
    int spn;
    int spMax;

    spMax = 0;

    for (i = 0; !checkStandbyTexture(&tpTop[Rom_atrrom_tim_democ2_tm2]); i++) {
        if (atrAbort < 0) {
            return 1;
        }
        ttDelayTask(1);
    }

    phase = 0;
    cnt = 30;

    s = 3495;
    w = 4096 - s;

    deg = 0;

    z = 1;

    do {
        spn = 0;

        if (atrAbort < 0) {
            return 1;
        }

        setDefaultEnv(otp);
        OT_DATA(otp, &atTexDefEnv, 8);
        sp = spTop;

        SetTexture(otp, &tp[1], -1, 0);
        OT_DATA(otp, &tex1Reg[1], 2);
        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;
        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = 0x80808080;
        *(long *) &sp->uv0 = 0;
        *(long *) &sp->uv1 = 0x20002800;
        k = sini(deg & 0x7FF) + 4096;
        i = k * 10240 / 8192;
        j = k / 2;
        deg += 68;
        *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - i)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - j) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + i)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + j) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        OT_DATA(otp, tex1Reg, 2);
        sp++;
        spn++;

        s += w / 30;
        if (s > 4096) {
            s = 4096;
        }

        if (--cnt <= 0) {
            phase++;
        }

        SetTexture(otp, tp, -1, 0);
        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;
        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = 0x80808080;
        *(long *) &sp->uv0 = 0;
        *(long *) &sp->uv1 = 0x25802EE0;
        i = s * 12000 / 8192;
        j = s * 4800 / 8192;
        *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - i)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - j) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + i)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + j) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        spn++;

        ttDelayTask(1);
    } while (phase <= 0);

    return 0;
}

/*
================
dispScroll
================
*/
static int dispScroll(ttOT *otp, TEXTRENV *tp, SPRITEu *spTop, unsigned long gt, unsigned long pr, int spd, int wait)
{
    SPRITEu *sp;
    int x;
    int z;
    int scrl;
    int i;    // unused in the original as well
    int j;    // unused in the original as well
    int k;    // unused in the original as well
    int spn;
    int spMax;

    spMax = 0;

    scrl = 0;

    z = 1;

    do {
        spn = 0;

        if (atrAbort < 0) {
            return 1;
        }

        setDefaultEnv(otp);
        OT_DATA(otp, &atTexDefEnv, 8);
        sp = spTop;

        SetTexture(otp, tp, -1, 0);

        for (x = scrl - 10240; x < 10240; x += 10240) {
            *(long *) &sp->gt0 = gt;
            ((long *) &sp->gt0)[1] = 0x535310;
            *(long *) &sp->prim = pr;
            *(long *) &sp->rgbaq0 = 0x80808080;
            *(long *) &sp->uv0 = 0;
            *(long *) &sp->uv1 = 0x20002800;
            *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | ((long) z << 32);
            *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x + 10240)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | ((long) z << 32);
            OT_REF(otp, sp, 4);
            sp++;
            spn++;
        }

        scrl += spd;
        if (scrl < 0) {
            scrl += 10240;
        }
        scrl %= 10240;

        ttDelayTask(1);
    } while (--wait > 0);

    return 0;
}

/*
================
dispPukadon
================
*/
static int dispPukadon(ttOT *otp, TEXTRENV *tpTop, SPRITEu *spTop, unsigned long gt, unsigned long pr)
{
    static const PLANM pukadonAnmTbl[2][6] = {
        {
            { 9, 80, 64, 0, 0, 10, 0 },
            { 9, 80, 64, 0, 0, 30, 0 },
            { 9, 80, 64, 0, 0, 20, 0 },
            { 11, 80, 64, 0, 0, 80, 0 },
            { 12, 80, 64, 0, 0, 6, 0 },
            { 13, 80, 64, 0, 0, 1, 64 }
        },
        {
            { -1, 32, 64, 0, 0, 10, 0 },
            { 10, 32, 64, 0, 0, 5, 130 },
            { -1, 32, 64, 0, 0, 5, 193 },
            { -1, 32, 64, 0, 0, 1, 64 }
        }
    };
    TEXTRENV *tp;
    SPRITEu *sp;
    PLANM *an;
    int anmPat[2];
    int anmCnt[2];
    int anmLoop[2];
    int cnt;
    int z;
    int i;
    int j;
    int k;    // unused in the original as well
    int spn;
    int spMax;

    tp = tpTop;

    spMax = 0;

    for (i = 0; !checkStandbyTexture(&tpTop[Rom_atrrom_tim_demod4_tm2]); i++) {
        if (atrAbort < 0) {
            return 1;
        }
        ttDelayTask(1);
    }

    anmLoop[1] = -1;
    anmCnt[1] = anmLoop[0] = -1;
    anmPat[1] = anmCnt[0] = -1;
    anmPat[0] = -1;

    cnt = 190;

    z = 1;

    do {
        spn = 0;

        if (atrAbort < 0) {
            return 1;
        }

        setDefaultEnv(otp);
        OT_DATA(otp, &atTexDefEnv, 8);
        sp = spTop;

        for (i = 0; i < 2; i++) {
            an = moveAnm(pukadonAnmTbl[i], &anmPat[i], &anmCnt[i], &anmLoop[i]);

            j = an->rom;
            if (j >= 0) {
                SetTexture(otp, &tp[j], -1, 0);
                *(long *) &sp->gt0 = gt;
                ((long *) &sp->gt0)[1] = 0x535310;
                *(long *) &sp->prim = pr;
                *(long *) &sp->rgbaq0 = 0x80808080;
                *(long *) &sp->uv0 = 0;
                j = i ? 0x20001000 : 0x20002800;

                *(long *) &sp->uv1 = j;
                *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                        | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | ((long) z << 32);
                j = i ? 4096 : 10240;
                *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + j)
                        | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | ((long) z << 32);
                OT_REF(otp, sp, 4);
                sp++;
                spn++;
            }
        }

        ttDelayTask(1);
    } while (--cnt > 0);

    return 0;
}

/*
================
dispWolo
================
*/
static int dispWolo(ttOT *otp, TEXTRENV *tpTop, SPRITEu *spTop, RSPRITEu *rpTop, unsigned long gt, unsigned long pr)
{
    static const PLANM woloAnmTbl[2][2] = {
        {
            { 17, 12, 12, 0, 0, 6, 0 },
            { 18, 12, 12, 0, 0, 6, 65 }
        },
        {
            { 15, 24, 24, 0, 0, 8, 0 },
            { 16, 24, 24, 0, 0, 8, 65 }
        }
    };
    TEXTRENV *tp;
    SPRITEu *sp;
    RSPRITEu *rp;
    PLANM *an;
    int anmPat[2];
    int anmCnt[2];
    int anmLoop[2];
    int cnt;
    int x;
    int y;
    int z;
    int by;
    int deg;
    int range;
    int i;
    int j;
    int k;    // unused in the original as well
    int spn;
    int spMax;
    int rpn;
    int rpMax;

    tp = tpTop;

    spMax = 0;
    rpMax = 0;

    for (i = 0; !checkStandbyTexture(&tpTop[Rom_atrrom_tim_demoe4_tm2]); i++) {
        if (atrAbort < 0) {
            return 1;
        }
        ttDelayTask(1);
    }

    anmLoop[1] = -1;
    anmCnt[1] = anmLoop[0] = -1;
    anmPat[1] = anmCnt[0] = -1;
    anmPat[0] = -1;

    cnt = 40;

    z = 1;

    by = 16384;
    deg = 3456;
    range = 10496;

    do {
        spn = rpn = 0;

        if (atrAbort < 0) {
            return 1;
        }

        setDefaultEnv(otp);
        OT_DATA(otp, &atTexDefEnv, 8);
        sp = spTop;
        rp = rpTop;

        SetTexture(otp, &tp[14], -1, 0);
        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;
        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = 0x80808080;
        *(long *) &sp->uv0 = 0;
        *(long *) &sp->uv1 = 0x20002800;
        *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        spn++;

        x = sini(deg + 1024) * range / 4096 + 5120;
        y = sini(deg) * range / 4096 + by;
        deg -= 11;

        an = moveAnm(woloAnmTbl[0], anmPat, anmCnt, anmLoop);
        SetTexture(otp, &tp[an->rom], -1, 0);

        *(long *) &rp->gt0 = 0xA400000000008001L;
        ((long *) &rp->gt0)[1] = 0x5353535310L;

        *(long *) &rp->prim = 340;
        *(long *) &rp->rgbaq0 = 0x80808080;
        *(long *) &rp->uv0 = 0;
        *(long *) &rp->uv1 = 1536;
        *(long *) &rp->uv2 = 0x6000000;
        *(long *) &rp->uv3 = 0x6000600;
        PutRSPRITE(otp, rp, x, y, z, 128, deg + 1024, 768, 1536, 1536, 1536);
        rp++;
        rpn++;

        an = moveAnm(woloAnmTbl[1], &anmPat[1], &anmCnt[1], &anmLoop[1]);
        SetTexture(otp, &tp[an->rom], -1, 0);
        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;
        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = 0x80808080;
        *(long *) &sp->uv0 = 0;
        *(long *) &sp->uv1 = 0xC000C00;
        i = (FB_CENTER_X << 4) + 384;
        j = (FB_CENTER_Y << 4) + -64u;
        *(long *) &sp->xyz0 = i | ((long) j << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (i + 3072) | ((long) (j + 1536) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        spn++;

        ttDelayTask(1);
    } while (--cnt > 0);

    return 0;
}

/*
================
dispMissT
================
*/
static int dispMissT(ttOT *otp, TEXTRENV *tpTop, SPRITEu *spTop, unsigned long gt, unsigned long pr)
{
    TEXTRENV *tp = &tpTop[Rom_atrrom_tim_demof0_tm2];
    SPRITEu *sp;
    int cnt;
    int x;
    int z;
    int spd;
    int scrl;
    int i;
    int j;    // unused in the original as well
    int k;    // unused in the original as well
    int spn;
    int spMax;

    spMax = 0;

    for (i = 0; !checkStandbyTexture(&tpTop[Rom_atrrom_tim_demof1_tm2]); i++) {
        if (atrAbort < 0) {
            return 1;
        }
        ttDelayTask(1);
    }

start:
    cnt = 45;

    scrl = 0;

    spd = 128;

    x = 1600;

    z = 1;

    do {
        spn = 0;

        if (atrAbort < 0) {
            return 1;
        }

        setDefaultEnv(otp);
        OT_DATA(otp, &atTexDefEnv, 8);
        sp = spTop;

        SetTexture(otp, tp, -1, 0);
        for (i = -scrl % 10240; i < 10240; i += 10240) {
            *(long *) &sp->gt0 = gt;
            ((long *) &sp->gt0)[1] = 0x535310;
            *(long *) &sp->prim = pr;
            *(long *) &sp->rgbaq0 = 0x80808080;
            *(long *) &sp->uv0 = 0;
            *(long *) &sp->uv1 = 0x20002800;
            *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + i)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | ((long) z << 32);
            *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + i + 10240)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | ((long) z << 32);
            OT_REF(otp, sp, 4);
            sp++;
            spn++;
        }
        scrl += 930;
        if (scrl >= 10240) {
            scrl -= 10240;
        }

        SetTexture(otp, &tp[1], -1, 0);
        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;
        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = 0x80808080;
        *(long *) &sp->uv0 = 0;
        *(long *) &sp->uv1 = 0x20002800;
        *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x + 10240)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        spn++;

        x -= spd;
        if (x < -1600) {
            x = -1600;
        }
        spd -= 4;
        if (spd < 0) {
            spd = 0;
        }

        ttDelayTask(1);
    } while (--cnt > 0);

    return 0;
}

/*
================
dispMogEar
================
*/
static int dispMogEar(ttOT *otp, TEXTRENV *tpTop, SPRITEu *spTop, RSPRITEu *rpTop, unsigned long gt, unsigned long pr)
{
    TEXTRENV *tp = &tpTop[Rom_atrrom_tim_demog0_tm2];
    SPRITEu *sp;
    int phase;
    int cnt;
    int y;
    int z;
    int spd;    // unused in the original as well
    int wait;
    int scrl;
    int i;
    int j;    // unused in the original as well
    int k;    // unused in the original as well
    int spn;
    int spMax;

    spMax = 0;

    for (i = 0; !checkStandbyTexture(&tpTop[Rom_atrrom_tim_demoh2_tm2]); i++) {
        if (atrAbort < 0) {
            return 1;
        }
        ttDelayTask(1);
    }

start:
    phase = 0;

    cnt = 60;

    scrl = 4096;

    cnt = 20;

    z = 1;

    do {
        spn = 0;

        if (atrAbort < 0) {
            return 1;
        }

        setDefaultEnv(otp);
        OT_DATA(otp, &atTexDefEnv, 8);
        sp = spTop;

        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;

        *(long *) &sp->prim = 326;
        *(long *) &sp->rgbaq0 = 0x80F8885E;
        i = MAX(0, scrl);
        *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + i) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + i + 4096) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        spn++;

        if (scrl > 0) {
            SetTexture(otp, tp, -1, 0);
            *(long *) &sp->gt0 = gt;
            ((long *) &sp->gt0)[1] = 0x535310;
            *(long *) &sp->prim = pr;
            *(long *) &sp->rgbaq0 = 0x80808080;
            *(long *) &sp->uv0 = 0;
            *(long *) &sp->uv1 = 0x20002800;
            i = MIN(4096, scrl);
            *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + i - 4096) << 16) | ((long) z << 32);
            *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + i) << 16) | ((long) z << 32);
            OT_REF(otp, sp, 4);
            sp++;
            spn++;

            if (scrl > 4096) {
                scrl--;
            } else {
                scrl -= 68;
            }
        }

        if (phase <= 0) {
            if (--cnt <= 0) {
                y = 2048;
                cnt = 54;
                wait = 10;
                phase++;
            }
        } else if (phase < 2) {
            if (cnt < 40) {
                i = ((cnt & 4) >> 2) + 1;
            } else {
                i = 1;
            }
            SetTexture(otp, &tp[i], -1, 0);
            *(long *) &sp->gt0 = gt;
            ((long *) &sp->gt0)[1] = 0x535310;
            *(long *) &sp->prim = pr;
            *(long *) &sp->rgbaq0 = 0x80808080;
            *(long *) &sp->uv0 = 0;
            *(long *) &sp->uv1 = 0x10002800;
            *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y + 2048) << 16) | ((long) z << 32);
            *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y + 4096) << 16) | ((long) z << 32);
            OT_REF(otp, sp, 4);
            sp++;
            spn++;

            if (y > 0) {
                y -= 102;
                if (y <= 0) {
                    y = 0;
                }
            } else if (cnt > 0) {
                if (--cnt <= 0) {
                    cnt = 0;
                }
            }

            if (cnt <= 0) {
                if (--wait < 0) {
                    y = 2048;
                    cnt = 20;
                    phase++;
                }
            }
        } else {
            SetTexture(otp, &tp[3], -1, 0);
            *(long *) &sp->gt0 = gt;
            ((long *) &sp->gt0)[1] = 0x535310;
            *(long *) &sp->prim = pr;
            *(long *) &sp->rgbaq0 = 0x80808080;
            *(long *) &sp->uv0 = 0;
            *(long *) &sp->uv1 = 0x20002800;
            *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y) << 16) | ((long) z << 32);
            *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y + 4096) << 16) | ((long) z << 32);
            OT_REF(otp, sp, 4);
            sp++;
            spn++;

            if (y > 0) {
                y -= 204;
                if (y < 0) {
                    y = 0;
                }
            } else if (--cnt <= 0) {
                phase++;
            }
        }

        ttDelayTask(1);
    } while (phase < 3);

    return 0;
}

/*
================
dispMogRun
================
*/
static int dispMogRun(ttOT *otp, TEXTRENV *tpTop, RSPRITEu *rpTop, unsigned long gt, unsigned long pr)
{
    TEXTRENV *tp = &tpTop[Rom_atrrom_tim_demoi0_tm2];
    RSPRITEu *rp;
    int wait0;
    int wait1;
    int cnt;
    int ox;
    int oy;
    int z;
    int w;
    int h;
    int i;
    int j;
    int k;    // unused in the original as well
    int rpn;
    int rpMax;

    rpMax = 0;

    for (i = 0; !checkStandbyTexture(&tpTop[Rom_atrrom_tim_demoi0_tm2]); i++) {
        if (atrAbort < 0) {
            return 1;
        }
        ttDelayTask(1);
    }

start:
    wait0 = 0;
    wait1 = 0;

    cnt = 70;

    z = 1;

    do {
        rpn = 0;

        if (atrAbort < 0) {
            return 1;
        }

        setDefaultEnv(otp);
        OT_DATA(otp, &atTexDefEnv, 8);
        rp = rpTop;

        *(long *) &rp->gt0 = 0xA400000000008001L;
        ((long *) &rp->gt0)[1] = 0x5353535310L;

        *(long *) &rp->prim = 4;
        *(long *) &rp->rgbaq0 = 0x80C1AEFE;
        PutRSPRITE(otp, rp, 5120, 4096, z, 128, 0, 5120, 4096, 10240, 8192);
        rp++;
        rpn++;

        SetTexture(otp, tp, -1, 0);

        *(long *) &rp->gt0 = 0xA400000000008001L;
        ((long *) &rp->gt0)[1] = 0x5353535310L;

        *(long *) &rp->prim = 340;
        *(long *) &rp->rgbaq0 = 0x80808080;
        *(long *) &rp->uv0 = 0;
        *(long *) &rp->uv1 = 10240;
        *(long *) &rp->uv2 = 0x20000000;
        *(long *) &rp->uv3 = 0x20002800;
        i = 4096 - sini(1024 - cnt * 1024 / 70);
        i = i * i / 4096;
        i = i * i / 4096;
        j = i + 4096;
        w = j * 10240 / 4096;
        h = j * 2;
        ox = i * 3072 / 4096;
        oy = i * -1536 / 4096;
        j = i * -455 / 4096;
        OT_DATA(otp, &tex1Reg[1], 2);
        PutRSPRITE(otp, rp, 5120, 4096, z, 128, j, w / 2 + ox, h / 2 + oy, w, h);
        OT_DATA(otp, tex1Reg, 2);
        rp++;
        rpn++;

        if (wait0 > 0) {
            wait0--;
        } else if (cnt > 0) {
            if (--cnt <= 0) {
                cnt = 0;
            }
        } else if (wait1 > 0) {
            wait1--;
        }

        ttDelayTask(1);

        i = cnt + wait0 + wait1;
    } while (i > 0);

    return 0;
}

/*
================
dispStandbyRocket
================
*/
static int dispStandbyRocket(ttOT *otp, TEXTRENV *tpTop, SPRITEu *spTop, RSPRITEu *rpTop, unsigned long gt,
        unsigned long pr)
{
    TEXTRENV *tp = &tpTop[Rom_atrrom_tim_demoi1_tm2];
    TEXTRENV *tc;
    SPRITEu *sp;
    RSPRITEu *rp;
    unsigned long rgt;
    unsigned long rpr;
    int phase;
    int cnt;
    int deg;
    int x;
    int y;
    int z;
    int i;
    int j;
    int k;
    int spn;
    int spMax;
    int rpn;
    int rpMax;

    spMax = 0;
    rpMax = 0;

    for (i = 0; !checkStandbyTexture(&tpTop[Rom_atrrom____p3_tim_ch3c07_tm2]); i++) {
        if (atrAbort < 0) {
            return 1;
        }
        ttDelayTask(1);
    }

start:
    phase = 0;

    cnt = 60;

    x = 5120;
    y = 5888;
    z = 1;

    rgt = 0xA400000000008001L;

    rpr = 340;

    do {
        spn = rpn = 0;

        if (atrAbort < 0) {
            return 1;
        }

        setDefaultEnv(otp);
        OT_DATA(otp, &atTexDefEnv, 8);
        sp = spTop;
        rp = rpTop;

        SetTexture(otp, tp, -1, 0);
        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;
        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = 0x80808080;
        *(long *) &sp->uv0 = 0;
        *(long *) &sp->uv1 = 0x20002800;
        *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        spn++;

        deg = cnt * 256 / 60 + 3584;

        SetTexture(otp, &tp[3], -1, 0);
        *(long *) &rp->gt0 = rgt;
        ((long *) &rp->gt0)[1] = 0x5353535310L;
        *(long *) &rp->prim = rpr;
        *(long *) &rp->rgbaq0 = 0x80808080;

        *(long *) &rp->uv0 = 0x100010;
        *(long *) &rp->uv1 = 0x100EF0;
        *(long *) &rp->uv2 = 0xAF00010;
        *(long *) &rp->uv3 = 0xAF00EF0;
        OT_DATA(otp, &tex1Reg[1], 2);
        PutRSPRITE(otp, rp, x, y + 64, z, 128, deg, 256, 1376, 3776, 2752);
        OT_DATA(otp, tex1Reg, 2);
        rp++;
        rpn++;

        SetTexture(otp, &tp[2], -1, 0);

        *(long *) &rp->gt0 = rgt;
        ((long *) &rp->gt0)[1] = 0x5353535310L;
        *(long *) &rp->prim = rpr;
        *(long *) &rp->rgbaq0 = 0x80808080;

        *(long *) &rp->uv0 = 0x4100010;
        *(long *) &rp->uv1 = 0x41007F0;
        *(long *) &rp->uv2 = 0xBF00010;
        *(long *) &rp->uv3 = 0xBF007F0;
        OT_DATA(otp, &tex1Reg[1], 2);
        PutRSPRITE(otp, rp, x, y + 64, z, 128, deg, 1024, 1024, 2048, 2048);
        OT_DATA(otp, tex1Reg, 2);
        rp++;
        rpn++;

        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;
        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = 0x80808080;
        *(long *) &sp->uv0 = 0x5000800;
        *(long *) &sp->uv1 = 0xC000E00;
        *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x - 768)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y / 2 - 640) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x + 768)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y / 2) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        spn++;

        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;
        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = 0x80808080;
        i = (deg & 0x30) << 5;
        *(long *) &sp->uv0 = i + 2048;
        *(long *) &sp->uv1 = (i + 2560) | 0x5000000;
        *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x - 768)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y / 2 - 384) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x - 256)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y / 2 + 256) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        spn++;

        *(long *) &rp->gt0 = rgt;
        ((long *) &rp->gt0)[1] = 0x5353535310L;
        *(long *) &rp->prim = rpr;
        *(long *) &rp->rgbaq0 = 0x80808080;

        *(long *) &rp->uv0 = 0x100010;
        *(long *) &rp->uv1 = 0x1002F0;
        *(long *) &rp->uv2 = 0x2F00010;
        *(long *) &rp->uv3 = 0x2F002F0;
        OT_DATA(otp, &tex1Reg[1], 2);
        k = (deg << 6) & 0xE00;
        i = x - 1024;
        j = y - 384;
        PutRSPRITE(otp, rp, i, j, z, 128, k, 384, 384, 768, 768);
        OT_DATA(otp, tex1Reg, 2);
        rp++;
        rpn++;

        k = ((-k >> 9) - 1) & 7;
        tc = &tpTop[k + 30];
        tc->pClut = NULL;
        SetTexture(otp, tc, -1, -1);

        *(long *) otp->otP = 0x10000000;
        ((long *) otp->otP)[1] = 0x11000000;
        otp->otP++;

        OT_REF(otp, &tc->gt3, 5);

        k = (int) &plColTbl[3];
        *(long *) otp->otP = ((long) (unsigned int) k << 32) | 0x30000004;
        ((long *) otp->otP)[1] = 0x5100000400000000L;
        otp->otP++;

        OT_REF(otp, tc, 3);

        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;
        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = 0x80808080;
        *(long *) &sp->uv0 = 0;
        *(long *) &sp->uv1 = 0x8000800;
        *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + i - 1152)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + j / 2 - 640) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + i + 896)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + j / 2 + 384) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        spn++;

        SetTexture(otp, &tp[1], -1, 0);
        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;
        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = 0x80808080;
        *(long *) &sp->uv0 = 0;
        *(long *) &sp->uv1 = 0xC802800;
        *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 448) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        spn++;

        ttDelayTask(1);
    } while (--cnt > 0);

    return 0;
}

/*
================
dispStandbyOk
================
*/
static int dispStandbyOk(ttOT *otp, TEXTRENV *tpTop, SPRITEu *spTop, unsigned long gt, unsigned long pr)
{
    TEXTRENV *tp = &tpTop[Rom_atrrom_tim_demoj0_tm2];
    TEXTRENV *tc;    // unused in the original as well
    SPRITEu *sp;
    int cnt;
    int z;
    int i;
    int j;
    int k;    // unused in the original as well
    int spn;
    int spMax;

    spMax = 0;

    for (i = 0; !checkStandbyTexture(&tpTop[Rom_atrrom_tim_demoj0_tm2]); i++) {
        if (atrAbort < 0) {
            return 1;
        }
        ttDelayTask(1);
    }

    cnt = 45;

    z = 1;

    do {
        spn = 0;

        if (atrAbort < 0) {
            return 1;
        }

        setDefaultEnv(otp);
        OT_DATA(otp, &atTexDefEnv, 8);
        sp = spTop;

        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;

        *(long *) &sp->prim = 326;
        *(long *) &sp->rgbaq0 = 0x80FFFFFF;
        *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        spn++;

        i = (krand() & 0x70) - 48;
        j = (krand() & 0x30) - 16;

        SetTexture(otp, tp, -1, 0);
        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;
        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = 0x80808080;
        *(long *) &sp->uv0 = 0;
        *(long *) &sp->uv1 = 0x20002000;
        *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + i + 1024)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + j) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + i + 9216)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + j + 4096) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        spn++;

        ttDelayTask(1);
    } while (--cnt > 0);

    return 0;
}

/*
================
dispLiftupRocket
================
*/
static int dispLiftupRocket(ttOT *otp, TEXTRENV *tpTop, SPRITEu *spTop, RSPRITEu *rpTop, unsigned long gt,
        unsigned long pr)
{
    static unsigned short cloudUvTbl[3][4] = {
        { 2560, 0, 4224, 4736 },
        { 0, 0, 2432, 2816 },
        { 512, 2848, 1920, 1856 }
    };
    RKTFOG fogTbl[64];
    RKTFOG *fp;
    TEXTRENV *tp;
    SPRITEu *sp;
    RSPRITEu *rp;
    int cnt;
    int wait;
    int fogCnt;
    int fogDeg;
    int fogMax;
    int deg;
    int x;
    int y;
    int z;
    int w;
    int h;
    int i;
    int j;
    int k;
    int spn;
    int spMax;
    int rpn;
    int rpMax;

    tp = &tpTop[Rom_atrrom_tim_demoj1_tm2];

    spMax = 0;
    rpMax = 0;

    for (i = 0; !checkStandbyTexture(&tpTop[Rom_atrrom_tim_demoj3_tm2]); i++) {
        if (atrAbort < 0) {
            return 1;
        }
        ttDelayTask(1);
    }

start:
    wait = 120;
    cnt = 120;

    x = 3200;
    y = 6400;
    z = 1;

    for (i = 0; i < 64; i++) {
        fogTbl[i].scale = 0;
    }
    fogCnt = 0;
    fogDeg = 0;
    fogMax = 64;

    do {
        spn = rpn = 0;

        if (atrAbort < 0) {
            return 1;
        }

        setDefaultEnv(otp);
        OT_DATA(otp, &atTexDefEnv, 8);
        sp = spTop;
        rp = rpTop;

        SetTexture(otp, tp, -1, 0);
        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;
        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = 0x80808080;
        *(long *) &sp->uv0 = 0;
        *(long *) &sp->uv1 = 0x20002800;
        *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        spn++;

        SetTexture(otp, &tp[2], -1, 0);
        fp = fogTbl;
        for (i = 64; i > 0; i--, fp++) {
            if (fp->scale) {
                *(long *) &sp->gt0 = gt;
                ((long *) &sp->gt0)[1] = 0x535310;
                *(long *) &sp->prim = pr;
                j = fp->a;
                if (j > 128) {
                    j = 128;
                }
                *(long *) &sp->rgbaq0 = ((long) j << 24) | 0x808080;
                j = cloudUvTbl[fp->id][0];
                k = cloudUvTbl[fp->id][1];
                *(long *) &sp->uv0 = j | ((long) k << 16);
                w = cloudUvTbl[fp->id][2];
                h = cloudUvTbl[fp->id][3];
                *(long *) &sp->uv1 = (j + w) | ((long) (k + h) << 16);
                j = fp->scale << 4;
                w = w * j / 8192;
                h = h * j / 16384;
                j = (FB_CENTER_X << 4) - 5120u + fp->x;
                k = (FB_CENTER_Y << 4) - 2048u + ((fp->y >> 1) & 0xFFFF);
                *(long *) &sp->xyz0 = (j - w) | ((long) (k - h) << 16) | ((long) z << 32);
                *(long *) &sp->xyz1 = (j + w) | ((long) (k + h) << 16) | ((long) z << 32);
                OT_REF(otp, sp, 4);
                sp++;
                spn++;

                j = fp->deg << 4;
                k = sini(j) / 512;
                j = sini(j + 1024) / 256;
                fp->x += j;
                fp->y += k;

                j = fp->scale + 8;
                if (j >= 256) {
                    j = 255;
                }
                fp->scale = j;

                if (j > 240) {
                    if ((j = fp->a) != 0) {
                        if (!--j) {
                            fp->scale = 0;
                        }
                        fp->a = j;
                    }
                }
            }
        }

        SetTexture(otp, &tp[1], -1, 0);

        *(long *) &rp->gt0 = 0xA400000000008001L;
        ((long *) &rp->gt0)[1] = 0x5353535310L;

        *(long *) &rp->prim = 340;
        *(long *) &rp->rgbaq0 = 0x80808080;

        *(long *) &rp->uv0 = 0x100010;
        *(long *) &rp->uv1 = 0x101FF0;
        *(long *) &rp->uv2 = 0x29300010;
        *(long *) &rp->uv3 = 0x29301FF0;
        OT_DATA(otp, &tex1Reg[1], 2);
        k = 4096 - cnt * 3072 / 120;
        w = k * 2;
        h = k * 10560 / 4096;
        k = k * 960 / 4096;

        j = (120 - cnt) * 1024 / 120;
        deg = j * 640 / 1024;
        j = sini(j);
        j = j * j / 4096;
        x = j + 3200;
        y = 6400 - j * 8704 / 4096;
        PutRSPRITE(otp, rp, x, y, z, 128, deg, w / 2, h - k, w, h);
        OT_DATA(otp, tex1Reg, 2);
        rp++;
        rpn++;

        if (wait > 0) {
            wait--;
        } else if (cnt > 0) {
            if (--cnt <= 0) {
                cnt = 0;
            }
        }

        if (++fogCnt >= 4 && fogMax > 0) {
            fogCnt = 0;

            fp = &fogTbl[64 - fogMax--];
            fp->x = x;
            fp->y = y;
            fp->a = 255;
            fp->scale = 1;
            fp->deg = krand() & 0xFF;
            fp->id = (krand() & 0xFFFF) % 3;
            fogDeg += 85;
        }

        ttDelayTask(1);
    } while (cnt > 0);

    return 0;
}

/*
================
dispEscapeEarth
================
*/
static int dispEscapeEarth(ttOT *otp, TEXTRENV *tpTop, SPRITEu *spTop, RSPRITEu *rpTop, unsigned long gt,
        unsigned long pr)
{
    TEXTRENV *tp = &tpTop[Rom_atrrom_tim_demoi4_tm2];
    SPRITEu *sp;
    RSPRITEu *rp;
    u_long128 *tb;
    int cnt;
    int x;
    int y;
    int z;
    int i;
    int j;    // unused in the original as well
    int k;    // unused in the original as well
    int spn;
    int spMax;
    int rpn;
    int rpMax;

    spMax = 0;
    rpMax = 0;

    for (i = 0; !checkStandbyTexture(&tpTop[Rom_atrrom____p1_tim_ch1k05_tm2]); i++) {
        if (atrAbort < 0) {
            i = 1;
            goto end;
        }

        ttDelayTask(1);
    }

    tb = ttMalloc(10256);

    univX = -3072;
    univY = 0;

    cnt = 30;

    z = 1;

    do {
        spn = rpn = 0;

        if (atrAbort < 0) {
            i = 1;
            goto end;
        }

        setDefaultEnv(otp);
        OT_DATA(otp, &atTexDefEnv, 8);
        sp = spTop;
        rp = rpTop;

        i = putUniverse(otp, sp, tb, gt, pr, z);
        sp = &sp[i];
        spn += i;
        if (cnt > 0) {
            univX += 2;
            univY += 4;
        }

        SetTexture(otp, tp, -1, 0);

        *(long *) &rp->gt0 = 0xA400000000008001L;
        ((long *) &rp->gt0)[1] = 0x5353535310L;

        *(long *) &rp->prim = 340;
        *(long *) &rp->rgbaq0 = 0x80808080;

        *(long *) &rp->uv0 = 0x100010;
        *(long *) &rp->uv1 = 0x100EF0;
        *(long *) &rp->uv2 = 0xAF00010;
        *(long *) &rp->uv3 = 0xAF00EF0;
        OT_DATA(otp, &tex1Reg[1], 2);
        i = 30 - cnt;
        x = i * 256 / 30 + 4480;
        y = 5440 - i * 1024 / 30;
        PutRSPRITE(otp, rp, x, y, z, 128, 3840, 1920, 1408, 3840, 2816);
        OT_DATA(otp, tex1Reg, 2);
        rp++;
        rpn++;

        ttDelayTask(1);
    } while (--cnt > 0);

    i = 0;

end:
    ttFree(tb);

    return i;
}

/*
================
dispMr_A
================
*/
static int dispMr_A(ttOT *otp, TEXTRENV *tpTop, SPRITEu *spTop, unsigned long gt, unsigned long pr)
{
    TEXTRENV *tp = &tpTop[Rom_atrrom_tim_demol0_tm2];
    TEXTRENV *tc;
    SPRITEu *sp;
    int cnt;
    int x;
    int z;
    int scrl;
    int i;
    int j;    // unused in the original as well
    int k;
    int spn;
    int spMax;

    spMax = 0;

    for (i = 0; !checkStandbyTexture(&tpTop[Rom_atrrom____p1_tim_ch1k05_tm2]); i++) {
        if (atrAbort < 0) {
            return 1;
        }
        ttDelayTask(1);
    }

start:
    cnt = 30;

    scrl = 0;

    z = 1;

    do {
        spn = 0;

        if (atrAbort < 0) {
            return 1;
        }

        setDefaultEnv(otp);
        OT_DATA(otp, &atTexDefEnv, 8);
        sp = spTop;

        SetTexture(otp, tp, -1, 0);
        for (x = scrl - 10240; x < 10240; x += 10240) {
            *(long *) &sp->gt0 = gt;
            ((long *) &sp->gt0)[1] = 0x535310;
            *(long *) &sp->prim = pr;
            *(long *) &sp->rgbaq0 = 0x80808080;
            *(long *) &sp->uv0 = 0;
            *(long *) &sp->uv1 = 0x20002800;
            *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | ((long) z << 32);
            *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x + 10240)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | ((long) z << 32);
            OT_REF(otp, sp, 4);
            sp++;
            spn++;
        }
        scrl += 930;
        if (scrl < 0) {
            scrl += 10240;
        }
        scrl %= 10240;

        tc = &tp[1];
        tc->pClut = NULL;
        SetTexture(otp, tc, -1, -1);

        *(long *) otp->otP = 0x10000000;
        ((long *) otp->otP)[1] = 0x11000000;
        otp->otP++;

        OT_REF(otp, &tc->gt3, 5);

        k = (int) &plColTbl[1];
        *(long *) otp->otP = ((long) (unsigned int) k << 32) | 0x30000004;
        ((long *) otp->otP)[1] = 0x5100000400000000L;
        otp->otP++;

        OT_REF(otp, tc, 3);

        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;
        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = 0x80808080;
        *(long *) &sp->uv0 = 0;
        *(long *) &sp->uv1 = 0x10002000;
        i = cnt * 2048 / 30;
        *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + i + 8192)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + -1024u) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + i)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 1040) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        spn++;

        ttDelayTask(1);
    } while (--cnt > 0);

    return 0;
}

/*
================
dispClush
================
*/
static int dispClush(ttOT *otp, TEXTRENV *tpTop, SPRITEu *spTop, RSPRITEu *rpTop, unsigned long gt, unsigned long pr)
{
    TEXTRENV *tp = &tpTop[Rom_atrrom_tim_demom0_tm2];
    TEXTRENV *tc = &tpTop[Rom_atrrom_tim_demoi4_tm2];
    SPRITEu *sp;
    RSPRITEu *rp;
    u_long128 *tb;
    int phase;
    int cnt;
    int acnt;
    int wait;
    int deg;
    int bx;
    int by;
    int x;
    int y;
    int z;
    int w;
    int h;
    int i;
    int j;
    int k;    // unused in the original as well
    int spn;
    int spMax;
    int rpn;
    int rpMax;

    spMax = 0;
    rpMax = 0;

    for (i = 0; !checkStandbyTexture(&tpTop[Rom_atrrom_tim_demon0_tm2]); i++) {
        if (atrAbort < 0) {
            i = 1;
            goto end;
        }

        ttDelayTask(1);
    }

    tb = ttMalloc(10256);

    univX = 0;
    univY = 2048;

    phase = 0;
    cnt = 30;

    acnt = 45;

    deg = 3840;
    z = 1;

    do {
        spn = rpn = 0;

        if (atrAbort < 0) {
            i = 1;
            goto end;
        }

        setDefaultEnv(otp);
        OT_DATA(otp, &atTexDefEnv, 8);
        sp = spTop;
        rp = rpTop;

        i = putUniverse(otp, sp, tb, gt, pr, z);
        sp = &sp[i];
        spn += i;
        if (phase < 2) {
            univX += 2;
            univY += 4;
        } else if (phase < 3) {
            univX -= 2;
            univY += 4;
        }

        if (acnt > 0) {
            SetTexture(otp, tp, -1, 0);
            *(long *) &sp->gt0 = gt;
            ((long *) &sp->gt0)[1] = 0x535310;
            *(long *) &sp->prim = pr;
            *(long *) &sp->rgbaq0 = 0x80808080;

            *(long *) &sp->uv0 = 0;
            *(long *) &sp->uv1 = 0x10001000;
            OT_DATA(otp, &tex1Reg[1], 2);
            if (phase != 1) {
                i = (45 - acnt) * 4096 / 45;
                i = i * i / 4096;
                i = i * i / 4096;
                w = i;
                h = w / 2;
                x = 6400 - i * 5120 / 4096;
                y = i * 5120 / 4096 + 800;
                acnt--;
            }
            *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x - w)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y - h) << 16) | ((long) z << 32);
            *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x + w)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y + h) << 16) | ((long) z << 32);
            OT_REF(otp, sp, 4);
            OT_DATA(otp, tex1Reg, 2);
            sp++;
            spn++;
        }

        if (phase < 3) {
            SetTexture(otp, tc, -1, 0);

            *(long *) &rp->gt0 = 0xA400000000008001L;
            ((long *) &rp->gt0)[1] = 0x5353535310L;

            *(long *) &rp->prim = 340;
            *(long *) &rp->rgbaq0 = 0x80808080;

            *(long *) &rp->uv0 = 0x100010;
            *(long *) &rp->uv1 = 0x100EF0;
            *(long *) &rp->uv2 = 0xAF00010;
            *(long *) &rp->uv3 = 0xAF00EF0;
            OT_DATA(otp, &tex1Reg[1], 2);
            if (phase < 2) {
                i = 30 - cnt;
                w = 3840;
                h = 2816;
                x = i * 256 / 30 + 4480;
                y = 6080 - i * 1024 / 30;

                bx = x;
                by = y;
            } else {
                i = 60 - cnt;
                w = cnt * 64;
                h = cnt * 2816 / 60;
                x = bx + (1600 - bx) * i / 60;
                y = by + (1600 - by) * i / 60;
                j = cnt * 2048 / 60;
                y -= sini(j) / 2;
            }
            PutRSPRITE(otp, rp, x, y, z, 128, deg, w / 2, h / 2, w, h);
            OT_DATA(otp, tex1Reg, 2);
            rp++;
            rpn++;
        }

        if (phase <= 0) {
            if (--cnt <= 0) {
                wait = 2;
                cnt = 0;
                phase++;
            }
        } else if (phase < 2) {
            SetTexture(otp, &tp[1], -1, 0);
            *(long *) &sp->gt0 = gt;
            ((long *) &sp->gt0)[1] = 0x535310;
            *(long *) &sp->prim = pr;
            *(long *) &sp->rgbaq0 = 0x80808080;
            *(long *) &sp->uv0 = 0;
            *(long *) &sp->uv1 = 0x20002800;
            *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | ((long) z << 32);
            *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | ((long) z << 32);
            OT_REF(otp, sp, 4);
            sp++;
            spn++;

            if (--wait <= 0) {
                cnt = 60;
                phase++;
            }
        } else if (phase < 3) {
            deg -= 204;

            if (--cnt <= 0) {
                cnt = 30;
                wait = cnt;
                phase++;
            }
        } else {
            SetTexture(otp, &tp[2], -1, 0);

            *(long *) &rp->gt0 = 0xA400000000008001L;
            ((long *) &rp->gt0)[1] = 0x5353535310L;

            *(long *) &rp->prim = 340;
            *(long *) &rp->rgbaq0 = 0x80808080;
            *(long *) &rp->uv0 = 0;
            *(long *) &rp->uv1 = 1024;
            *(long *) &rp->uv2 = 0x4000000;
            *(long *) &rp->uv3 = 0x4000400;
            i = cnt * 2048 / 30;
            w = sini(i) / 4;
            PutRSPRITE(otp, rp, 1600, 1600, z, 128, deg, w / 2, w / 2, w, w);
            rp++;
            rpn++;
            deg += 136;
            if (--cnt <= 0) {
                cnt = 0;
            }
            if (--wait <= 0) {
                phase++;
            }
        }

        ttDelayTask(1);
    } while (phase < 4);

    i = 0;

end:
    ttFree(tb);

    return i;
}

/*
================
dispTomYum
================
*/
static int dispTomYum(ttOT *otp, TEXTRENV *tpTop, SPRITEu *spTop, unsigned long gt, unsigned long pr)
{
    TEXTRENV *tp = &tpTop[Rom_atrrom_tim_demoo0_tm2];
    SPRITEu *sp;
    int phase;
    int cnt;
    int pat;
    int bcnt;
    int deg;
    int fade;
    int y;
    int z;
    int w;
    int h;
    int i;
    int j;
    int k;
    int spn;
    int spMax;

    spMax = 0;

    for (i = 0; !checkStandbyTexture(&tpTop[Rom_atrrom_tim_demop0_tm2]); i++) {
        if (atrAbort < 0) {
            return 1;
        }
        ttDelayTask(1);
    }

start:
    phase = 0;

    cnt = 30;
    bcnt = 45;

    pat = 0;

    fade = 128;

    z = 1;

    do {
        spn = 0;

        if (atrAbort < 0) {
            return 1;
        }

        setDefaultEnv(otp);
        OT_DATA(otp, &atTexDefEnv, 8);
        sp = spTop;

        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;

        *(long *) &sp->prim = 326;
        *(long *) &sp->rgbaq0 = 0x80FFFFFF;
        *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        spn++;

        if (fade > 0) {
            SetTexture(otp, tp, -1, 0);
            *(long *) &sp->gt0 = gt;
            ((long *) &sp->gt0)[1] = 0x535310;
            *(long *) &sp->prim = pr;
            *(long *) &sp->rgbaq0 = ((long) fade << 24) | 0x808080;
            *(long *) &sp->uv0 = 0;
            *(long *) &sp->uv1 = 0x20002800;
            *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | ((long) z << 32);
            *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | ((long) z << 32);
            OT_REF(otp, sp, 4);
            sp++;
            spn++;

            SetTexture(otp, &tp[pat + 1], -1, 0);
            *(long *) &sp->gt0 = gt;
            ((long *) &sp->gt0)[1] = 0x535310;
            *(long *) &sp->prim = pr;
            *(long *) &sp->rgbaq0 = ((long) fade << 24) | 0x808080;
            *(long *) &sp->uv0 = 0;
            *(long *) &sp->uv1 = 0x8000600;
            *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) + -2048u)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) + -128u) << 16) | ((long) z << 32);
            *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + -512u)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 896) << 16) | ((long) z << 32);
            OT_REF(otp, sp, 4);
            sp++;
            spn++;

            SetTexture(otp, &tp[pat + 3], -1, 0);
            *(long *) &sp->gt0 = gt;
            ((long *) &sp->gt0)[1] = 0x535310;
            *(long *) &sp->prim = pr;
            *(long *) &sp->rgbaq0 = ((long) fade << 24) | 0x808080;
            *(long *) &sp->uv0 = 0;
            *(long *) &sp->uv1 = 0x6000600;
            *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) + 1152)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 256) << 16) | ((long) z << 32);
            *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 2688)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 1024) << 16) | ((long) z << 32);
            OT_REF(otp, sp, 4);
            sp++;
            spn++;

            if (pat == 0) {
                if (--cnt <= 0) {
                    pat = 1;
                }
            }
        }

        if (phase <= 0) {
            if (--bcnt <= 0) {
                bcnt = 60;
                deg = 4096;
                y = 4096;
                phase++;
            }
        } else {
            y -= 136;
            if (y <= 0) {
                y = 0;
                deg -= 102;
                if (deg < 0) {
                    deg = 0;
                    phase++;
                }
            }

            if (deg > 4096) {
                w = 3072;
                h = 1024;
            } else {
                h = deg / 4;
                w = 4096 - h;

                fade -= 4;
                if (fade < 0) {
                    fade = 0;
                }
            }
            k = deg & 0x7FF;
            i = sini(k);
            if (i < 0) {
                i = -i;
            }
            i = w + h * i / 4096;
            j = sini(k + 1024);
            if (j < 0) {
                j = -j;
            }
            j = w + h * j / 4096;

            SetTexture(otp, &tp[5], -1, 0);
            *(long *) &sp->gt0 = gt;
            ((long *) &sp->gt0)[1] = 0x535310;
            *(long *) &sp->prim = pr;
            *(long *) &sp->rgbaq0 = 0x80808080;
            *(long *) &sp->uv0 = 0;
            *(long *) &sp->uv1 = 0x20002800;
            i = i * 10240 / 8192;

            *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - i)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y + 4096 - j) << 16) | ((long) z << 32);
            *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + i)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y + 4096) << 16) | ((long) z << 32);
            OT_REF(otp, sp, 4);
            sp++;
            spn++;
        }

        ttDelayTask(1);
    } while (phase < 2);

    return 0;
}

/*
================
dispBubTitle
================
*/
static int dispBubTitle(ttOT *otp, TEXTRENV *tpTop, SPRITEu *spTop, unsigned long gt, unsigned long pr)
{
    static BUB bubTbl[64];
    TEXTRENV *tc;
    TEXTRENV *tp;
    TEXTRENV *tt;
    SPRITEu *sp;
    BUB *bb;
    u_long128 *cp;
    int phase;
    int cnt;
    int wait;
    int bubCnt;
    int deg;
    int dw;
    int dh;
    int fade;
    int lastFade;
    int x;
    int y;
    int z;
    int w;
    int h;
    int bw;
    int bcnt;
    int i;
    int j;
    int k;
    int spn;
    int spMax;

    tc = &tpTop[Rom_atrrom_tim_demop0_tm2];
    tp = &tpTop[Rom_atrrom_tim_demoq2_tm2];
    tt = &tpTop[Rom_atrrom_tim_demoq0_tm2];

    spMax = 0;

    for (i = 0; !checkStandbyTexture(&tpTop[Rom_atrrom_tim_demoq3_tm2]); i++) {
        if (atrAbort < 0) {
            return 1;
        }
        ttDelayTask(1);
    }

start:
    phase = 0;

    cnt = 60;
    bcnt = 30;
    bw = 2048;

    deg = 0;

    fade = 128;
    lastFade = 128;

    bubCnt = 4;

    bb = bubTbl;
    for (i = 64; i > 0; i--, bb++) {
        bb->col = 0;
    }
    FlushCache(0);

    tp->pClut = NULL;
    cp = tp[1].pPixel;

    z = 1;

    do {
        spn = 0;

        if (atrAbort < 0) {
            return 1;
        }

        setDefaultEnv(otp);
        OT_DATA(otp, &atTexDefEnv, 8);
        sp = spTop;

        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;

        *(long *) &sp->prim = 326;
        *(long *) &sp->rgbaq0 = ((long) lastFade << 24) | 0xFFFFFF;
        *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        spn++;

        if (phase >= 2) {
            fade -= 4;
            if (fade <= 0) {
                fade = 0;
            }
        }

        if (fade > 0) {
            i = bcnt < 1;
            SetTexture(otp, &tc[i], -1, 0);
            *(long *) &sp->gt0 = gt;
            ((long *) &sp->gt0)[1] = 0x535310;
            *(long *) &sp->prim = pr;
            *(long *) &sp->rgbaq0 = ((long) fade << 24) | 0x808080;
            *(long *) &sp->uv0 = 0;
            *(long *) &sp->uv1 = 0x20002800;
            *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | ((long) z << 32);
            *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | ((long) z << 32);
            OT_REF(otp, sp, 4);
            sp++;
            spn++;
        }

        if (phase >= 2) {
            if (phase < 3) {
                deg = 0;
                dw = 0;
                dh = -512;

                if (--cnt <= 0) {
                    phase++;
                }
            } else {
                deg += 68;

                dw += 68;
                if (dw > 4096) {
                    dw = 4096;
                }
                dh += 68;
                if (dh > 4096) {
                    dh = 4096;
                }

                if (wait > 0) {
                    wait--;
                    if (wait <= 0) {
                        stopBgm(BGM_DEMO);

                        atrAbort = 1;
                    }
                } else {
                    lastFade -= 4;
                    if (lastFade <= 0) {
                        lastFade = 0;
                        phase++;
                    }
                }
            }

            SetTexture(shadeOTP, &tt[1], z + 8192, 0);
            *(long *) &sp->gt0 = gt;
            ((long *) &sp->gt0)[1] = 0x535310;
            *(long *) &sp->prim = pr;
            j = fade ? 128 - fade : lastFade;
            *(long *) &sp->rgbaq0 = ((long) j << 24) | 0x808080;
            *(long *) &sp->uv0 = 0;
            *(long *) &sp->uv1 = 0x12801F40;
            k = (180 - cnt) * 2048 / 180 + 2048;
            w = k * 8000 / 4096;
            h = k * 2368 / 4096;

            i = sini(deg + 1024);
            if (i < 0) {
                i = -i;
            }
            i = i / 8 + 3584;
            j = deg - 512;
            if (j < 0) {
                j = 0;
            }
            j = sini(j);
            if (j < 0) {
                j = -j;
            }
            j = j / 8 + 3584;
            w = w * i / 8192;
            h = h * j / 8192;

            *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - w)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 576 - h) << 16) | ((long) (z + 8192) << 32);
            *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + w)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 576u + h) << 16) | ((long) (z + 8192) << 32);
            OT_REF(shadeOTP, sp, 4);
            sp++;
            spn++;
            ttAdd2OTZ(shadeOTZP, z + 8192, 1);

            SetTexture(shadeOTP, tt, z + 8192, 0);
            *(long *) &sp->gt0 = gt;
            ((long *) &sp->gt0)[1] = 0x535310;
            *(long *) &sp->prim = pr;
            j = fade ? 128 - fade : lastFade;
            *(long *) &sp->rgbaq0 = ((long) j << 24) | 0x808080;
            *(long *) &sp->uv0 = 0;
            *(long *) &sp->uv1 = 0x12801F40;
            k = (180 - cnt) * 2048 / 180 + 2048;
            w = k * 8000 / 4096;
            h = k * 2368 / 4096;

            i = sini(dw + 1024);
            if (i < 0) {
                i = -i;
            }
            i = i / 8 + 3584;
            j = MAX(0, dh);
            j = sini(dh);
            if (j < 0) {
                j = -j;
            }
            j = j / 8 + 3584;
            w = w * i / 8192;
            h = h * j / 8192;
            *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - w)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 576 - h) << 16) | ((long) (z + 8192) << 32);
            *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + w)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 576u + h) << 16) | ((long) (z + 8192) << 32);
            OT_REF(shadeOTP, sp, 4);
            sp++;
            spn++;
            ttAdd2OTZ(shadeOTZP, z + 8192, 1);
        }

        SetTexture(shadeOTP, tp, z, -1);
        bb = bubTbl;
        for (i = 64; i > 0; i--, bb++) {
            if ((j = bb->col) != 0) {
                w = bb->size;

                *(long *) shadeOTP->otP = 0x10000000;
                ((long *) shadeOTP->otP)[1] = 0x11000000;
                shadeOTP->otP++;

                OT_REF(shadeOTP, &tp->gt3, 5);

                j = (int) &cp[j * 4];
                *(long *) shadeOTP->otP = ((long) (unsigned int) j << 32) | 0x30000004;
                ((long *) shadeOTP->otP)[1] = 0x5100000400000000L;
                shadeOTP->otP++;

                OT_REF(shadeOTP, tp, 3);

                *(long *) &sp->gt0 = gt;
                ((long *) &sp->gt0)[1] = 0x535310;
                *(long *) &sp->prim = pr;
                if (w < 3072) {
                    j = 96;
                } else {
                    j = (5120 - w) * 96 / 2048;
                    if (j < 0) {
                        j = 0;
                        bb->col = 0;
                    }
                }
                *(long *) &sp->rgbaq0 = ((long) j << 24) | 0x808080;
                *(long *) &sp->uv0 = 0;
                *(long *) &sp->uv1 = 0x20002000;
                j = w;
                k = j / 2;
                x = (FB_CENTER_X << 4) - 5120u + bb->x;
                y = (FB_CENTER_Y << 4) - 2048u + bb->y;
                *(long *) &sp->xyz0 = (x - j) | ((long) (y - k) << 16) | ((long) w << 32);
                *(long *) &sp->xyz1 = (x + j) | ((long) (y + k) << 16) | ((long) w << 32);
                OT_DATA(shadeOTP, &tex1Reg[1], 2);
                OT_REF(shadeOTP, sp, 4);
                OT_DATA(shadeOTP, tex1Reg, 2);
                sp++;
                spn++;
                ttAdd2OTZ(shadeOTZP, w, 7);

                j = bb->deg;
                k = bb->spd;
                bb->x += sini(j + 1024) * k / 4096;
                bb->y += sini(j) * k / 4096;

                bb->size += bb->zSpd;
            }
        }

        if (bcnt > 0) {
            bcnt--;
        } else if (bw < 6144) {
            *(long *) shadeOTP->otP = 0x10000000;
            ((long *) shadeOTP->otP)[1] = 0x11000000;
            shadeOTP->otP++;

            OT_REF(shadeOTP, &tp->gt3, 5);

            k = (int) (cp + 4);
            *(long *) shadeOTP->otP = ((long) (unsigned int) k << 32) | 0x30000004;
            ((long *) shadeOTP->otP)[1] = 0x5100000400000000L;
            shadeOTP->otP++;

            OT_REF(shadeOTP, tp, 3);

            *(long *) &sp->gt0 = gt;
            ((long *) &sp->gt0)[1] = 0x535310;
            *(long *) &sp->prim = pr;
            i = (6144 - bw) / 16;
            if (i > 128) {
                i = 128;
            }
            *(long *) &sp->rgbaq0 = ((long) i << 24) | 0x808080;
            *(long *) &sp->uv0 = 0;
            *(long *) &sp->uv1 = 0x20002000;
            i = bw;
            j = i / 2;
            *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - i)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - j) << 16) | ((long) z << 32);
            *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + i)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) + j) << 16) | ((long) z << 32);
            OT_DATA(shadeOTP, &tex1Reg[1], 2);
            OT_REF(shadeOTP, sp, 4);
            OT_DATA(shadeOTP, tex1Reg, 2);
            sp++;
            spn++;
            ttAdd2OTZ(shadeOTZP, z, 7);

            bw += 34;
        }

        if (phase <= 0) {
            if (--cnt <= 0) {
                cnt = 60;
                wait = 50;
                phase++;
            }
        } else if (phase < 3) {
            if (cnt > 0) {
                cnt--;
                if (++bubCnt > 4) {
                    bubCnt = 0;
                    bb = bubTbl;
                    for (i = 64; i > 0; i--, bb++) {
                        if (bb->col == 0) {
                            bb->x = 5120;
                            bb->y = 2304;
                            bb->deg = krand() & 0xFF0;
                            bb->spd = (krand() & 0x1F) + 48;
                            bb->size = 1024;
                            bb->zSpd = 25;
                            bb->col = (krand() & 0xFFFF) % 6 + 1;
                            break;
                        }
                    }
                }
            }

            if (phase < 2 && wait > 0) {
                if (--wait <= 0) {
                    cnt = 180;
                    wait = 180;
                    phase++;
                }
            }
        }

        ttDelayTask(1);
    } while (lastFade > 0);

    return 0;
}

/*
================
attractDemo

One scene after the other. Any button ends it.
================
*/
static void attractDemo(void)
{
    RSPRITEu rpTop[8];    // unused in the original as well
    SPRITEu spTop[128];
    TEXTRENV *tpTop;
    TEXTRENV *tp;    // unused in the original as well
    unsigned long gt;
    unsigned long pr;
    int x;    // unused in the original as well
    int y;    // unused in the original as well
    int z;
    int i;
    int j;    // unused in the original as well
    int k;    // unused in the original as well

    tpTop = atTexEnv;

    FlushCache(0);

    gt = 0x6400000000008001L;

    pr = 342;

    z = 1;

    if (dispSignature(mainOTP, tpTop, spTop, gt, pr)) {
        goto end;
    }

    freeRacFile(RF_atrrom, Rom_atrrom_tim_taito_tm2);

    if (dispFungila(mainOTP, tpTop, spTop, gt, pr)) {
        goto end;
    }

    for (i = 0; i < 5; i++) {
        freeRacFile(RF_atrrom, i + 1);
    }

    if (dispPinky(mainOTP, tpTop, spTop, gt, pr)) {
        goto end;
    }

    for (i = 0; i < 2; i++) {
        freeRacFile(RF_atrrom, i + 6);
    }

    if (dispScroll(mainOTP, &tpTop[Rom_atrrom_tim_democ2_tm2], spTop, gt, pr, 930, 30)) {
        goto end;
    }

    freeRacFile(RF_atrrom, i + 8);

    if (dispPukadon(mainOTP, tpTop, spTop, gt, pr)) {
        goto end;
    }

    for (i = 0; i < 5; i++) {
        freeRacFile(RF_atrrom, i + 9);
    }

    if (dispWolo(mainOTP, tpTop, spTop, rpTop, gt, pr)) {
        goto end;
    }

    for (i = 0; i < 5; i++) {
        freeRacFile(RF_atrrom, i + 14);
    }

    if (dispMissT(mainOTP, tpTop, spTop, gt, pr)) {
        goto end;
    }

    for (i = 0; i < 2; i++) {
        freeRacFile(RF_atrrom, i + 19);
    }

    if (dispMogEar(mainOTP, tpTop, spTop, rpTop, gt, pr)) {
        goto end;
    }

    for (i = 0; i < 4; i++) {
        freeRacFile(RF_atrrom, i + 21);
    }

    if (dispMogRun(mainOTP, tpTop, rpTop, gt, pr)) {
        goto end;
    }

    freeRacFile(RF_atrrom, Rom_atrrom_tim_demoi0_tm2);

    if (dispStandbyRocket(mainOTP, tpTop, spTop, rpTop, gt, pr)) {
        goto end;
    }

    for (i = 0; i < 3; i++) {
        freeRacFile(RF_atrrom, Rom_atrrom_tim_demoi1_tm2);
    }
    for (i = 0; i < 8; i++) {
        freeRacFile(RF_atrrom, Rom_atrrom____p3_tim_ch3c00_tm2);
    }

    if (dispStandbyOk(mainOTP, tpTop, spTop, gt, pr)) {
        goto end;
    }

    freeRacFile(RF_atrrom, Rom_atrrom_tim_demoj0_tm2);

    if (dispLiftupRocket(mainOTP, tpTop, spTop, rpTop, gt, pr)) {
        goto end;
    }

    for (i = 0; i < 3; i++) {
        freeRacFile(RF_atrrom, i + 39);
    }

    if (dispEscapeEarth(mainOTP, tpTop, spTop, rpTop, gt, pr)) {
        goto end;
    }
    if (dispMr_A(mainOTP, tpTop, spTop, gt, pr)) {
        goto end;
    }

    for (i = 0; i < 2; i++) {
        freeRacFile(RF_atrrom, i + 42);
    }

    if (dispClush(mainOTP, tpTop, spTop, rpTop, gt, pr)) {
        goto end;
    }

    for (i = 0; i < 3; i++) {
        freeRacFile(RF_atrrom, i + 44);
    }

    if (dispTomYum(mainOTP, tpTop, spTop, gt, pr)) {
        goto end;
    }

    for (i = 0; i < 5; i++) {
        freeRacFile(RF_atrrom, i + 47);
    }

    if (!dispBubTitle(mainOTP, tpTop, spTop, gt, pr)) {
        goto done;
    }

    for (i = 0; i < 6; i++) {
        freeRacFile(RF_atrrom, i + 52);
    }

end:
    if (atrAbort < 0) {
        stopBgm(BGM_DEMO);

        ttDelayTask(10);
    }

done:
    ;
}

/*
================
attractCtrlTask
================
*/
static void attractCtrlTask(void)
{
    TEXTRENV *tp;
    int i;

    i = RF_atrrom[0].fileNum - 1;

    tp = ttMalloc(i * 240);
    FlushCache(0);

    if ((atTexEnv = tp) != NULL) {
        attractFlag = 1;

        atrReadFlag = 1;

        ttDelayTask(10);
        loadBgm(BGM_DEMO, 2);

        do {
            tp++->pad[0] = 0;
        } while (--i > 0);
        FlushCache(0);

        if (ttStartTask(TGROUP, readAttractTextureTask, 0, 4096, TPRIO) < 0) {
            atrAbort = -1;
            atrReadFlag = 0;
            return;
        }
        attractDemo();

        if (atrAbort < 0) {
            for (i = 0; atrReadFlag; i++) {
                ttDelayTask(1);
            }
        }

        ttFree(atTexEnv);
        initRacFile(RF_atrrom);

        attractFlag = 0;
    } else {
        atrAbort = -1;
    }
}

/*
================
StartAttract

Returns when the film is over.
================
*/
void StartAttract(void)
{
    int i;

    initRacFile(RF_atrrom);

    attractFlag = 0;

    atrReadFlag = 0;

    atrAbort = 0;

    if (ttStartTask(TGROUP, attractCtrlTask, 0, 16384, TPRIO) < 0) {
        return;
    }

    transDelayFunc = NULL;

    do {
        ttDelayTask(1);

        i = inkeyP[0]->rawData | inkeyP[1]->rawData;

        if (i & PADdemobreak) {
            if (atrAbort == 0) {
                atrAbort = -1;
            }
            break;
        }
    } while (atrAbort == 0);

    if (atrAbort < 0) {
        for (i = 0; attractFlag; i++) {
            ttDelayTask(1);
        }
    }

    transDelayFunc = nowLoading;
}
