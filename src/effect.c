// effect.c -- the effects: explosions, sparks, rain. EffectInitDataTable has the two functions of each: start and run

#include "common.h"
#include "const.h"

static const int exp01Tbl[11] = { 0, 640, 1265, 1859, 2407, 2896, 3313, 3649, 3895, 4045, 4096 };
static const signed char exp01Idx[41][2] = {
    { 0, 10 },
    { 1, 9 },
    { 2, 8 },
    { 3, 7 },
    { 4, 6 },
    { 5, 5 },
    { 6, 4 },
    { 7, 3 },
    { 8, 2 },
    { 9, 1 },
    "\n",
    { 9, -1 },
    { 8, -2 },
    { 7, -3 },
    { 6, -4 },
    { 5, -5 },
    { 4, -6 },
    { 3, -7 },
    { 2, -8 },
    { 1, -9 },
    { 0, -10 },
    { -1, -9 },
    { -2, -8 },
    { -3, -7 },
    { -4, -6 },
    { -5, -5 },
    { -6, -4 },
    { -7, -3 },
    { -8, -2 },
    { -9, -1 },
    "\366",
    { -9, 1 },
    { -8, 2 },
    { -7, 3 },
    { -6, 4 },
    { -5, 5 },
    { -4, 6 },
    { -3, 7 },
    { -2, 8 },
    { -1, 9 },
    { 0, 10 }
};
static const unsigned char RGBA[8][4] = {
    { 128, 0, 0, 128 },
    { 0, 0, 128, 128 },
    { 128, 128, 0, 128 },
    { 0, 128, 0, 128 },
    { 128, 64, 0, 128 },
    { 128, 0, 128, 128 },
    { 128, 128, 128, 128 },
    { 128, 128, 128, 128 }
};
static const unsigned char RGBA2[8][4] = {
    { 255, 0, 0, 128 },
    { 0, 0, 255, 128 },
    { 255, 255, 0, 128 },
    { 0, 255, 0, 128 },
    { 255, 128, 0, 128 },
    { 255, 0, 255, 128 },
    { 255, 255, 255, 128 },
    { 128, 128, 128, 128 }
};
static EFFECT EffectWork[512];
RomCtrl *effRc;
unsigned int *effectBasePointer;
int effPause;
int effKey;
char str[256];

/*
================
loadEffectRom
================
*/
void loadEffectRom(int id, unsigned int *bp)
{
    int i;    // unused in the original as well

    initRomCtrl(RF_effrom, &effRc);

    initRacFile(RF_effrom);

    loadRomFile(RF_effrom, bp, effRc);

    closeRacFile(RF_effrom);
}

/*
================
initEffect
================
*/
void initEffect(void)
{
    EFFECT *pEffect;
    int i;

    for (i = 0, pEffect = EffectWork; i < 512; i++, pEffect++) {
        pEffect->iEffNo = 0;
    }

    effKey = 0;

    effPause = 0;

    ttStartTask(TGROUP_SEQUENCE, effectTask, 0, 8192, TPRIO);
}

/*
================
setEffectWork

Takes a free entry of the list.
================
*/
EFFECT *setEffectWork(int effectNo)
{
    EFFECT *pEffect;
    int i;

    pEffect = EffectWork;
    for (i = 0; i < 512; i++, pEffect++) {
        if (pEffect->iEffNo == 0) {
            pEffect->iEffNo = effectNo;
            pEffect->iWorkNo = i;
            pEffect->iKeyNo = effKey++;
            pEffect->pos.x = pEffect->pos.y = 0;

            pEffect->pause = 0;
            pEffect->z = 117;
            return pEffect;
        }
    }

    return NULL;
}

/*
================
startEffect

Returns NULL when the list is full.
================
*/
EFFECT *startEffect(int effectNo, sXY *pos)
{
    EFFECT *pEffect;
    EFFECTINITDATA *pEffIni;
    int i;    // unused in the original as well

    pEffect = setEffectWork(effectNo);
    if (pEffect) {
        pEffect->pos.x = pos->x;
        pEffect->pos.y = pos->y;

        pEffect->lTimer = 0;

        pEffect->Other = NULL;

        pEffIni = &EffectInitDataTable[effectNo];

        pEffect->func = pEffIni->func;

        return pEffIni->init(pEffect);
    }
    return NULL;
}

/*
================
effectTask

Runs all effects, and frees the memory of those that ended.
================
*/
void effectTask(void)
{
    int i;
    int j;
    EFFECT *pEffect;

    while (1) {
        pEffect = EffectWork;

        for (i = 0, j = 0; i < 512; i++, pEffect++) {
            if (pEffect->iEffNo == 255) {
                pEffect->iEffNo = 0;

                if (pEffect->Other) {
                    ttFree(pEffect->Other);

                    pEffect->Other = NULL;
                }
                continue;
            }
            if (pEffect->iEffNo) {
                j++;
                pEffect->func(pEffect);

                if (effPause == 0 && pEffect->pause == 0) {
                    pEffect->lTimer++;
                }
            }
        }

        ttDelayTask(1);
    }
}

/*
================
effectAllEnd
================
*/
void effectAllEnd(void)
{
    int i;
    EFFECT *pEffect = EffectWork;

    for (i = 0; i < 512; i++, pEffect++) {
        if (pEffect->iEffNo) {
            pEffect->iEffNo = 255;
        }
    }
    effPause = 0;
    ttDelayTask(1);
}

/*
================
getEffectZ
================
*/
int getEffectZ(EFFECT *pEffect)
{
    return pEffect->z;
}

/*
================
setEffectZ
================
*/
int setEffectZ(EFFECT *pEffect, unsigned int z)
{
    pEffect->z = z;
    return pEffect->z;
}

/*
================
offsetEffectZ
================
*/
int offsetEffectZ(EFFECT *pEffect, int OffZ)
{
    pEffect->z += OffZ;
    return pEffect->z;
}

/*
================
offsetEffectPos
================
*/
int offsetEffectPos(EFFECT *pEffect, sXY *offSet)
{
    pEffect->pos.x += offSet->x;
    pEffect->pos.y += offSet->y;
    return pEffect->z;
}

/*
================
effectTest
================
*/
void effectTest(void)
{
}

/*
================
CS40

A cosine by table, 40 steps to the full circle.
================
*/
static int CS40(int i)
{
    if (exp01Idx[i][0] < 0) {
        return -exp01Tbl[-exp01Idx[i][0]];
    } else {
        return exp01Tbl[exp01Idx[i][0]];
    }
}

/*
================
SN40

The sine for it.
================
*/
static int SN40(int i)
{
    if (exp01Idx[i][1] < 0) {
        return -exp01Tbl[-exp01Idx[i][1]];
    } else {
        return exp01Tbl[exp01Idx[i][1]];
    }
}

static u_long giftagexp00[2] = { 0x1400000000000000L };

static u_long giftagexp01[2] = { 0x2400000000008000L, 81 };

static short linenum[10] = { 0, 3, 5, 7, 10, 10, 10, 10, 10, 10 };

static short expColTbl[8] = { 6, 2, 8, 3, 4, 5, 7, 1 };

/*
================
initEffExp01
================
*/
EFFECT *initEffExp01(EFFECT *pThis)
{
    int i;
    EXPDATA *expData;

    pThis->Other = ttMalloc(21008);
    if (!pThis->Other) {
        return NULL;
    }

    expData = pThis->Other;

    for (i = 0; i < 4; i++) {
        expData->wavePrim[i].u0 = 0;
        expData->wavePrim[i].v0 = 0;
        expData->wavePrim[i].u1 = 1024;
        expData->wavePrim[i].v1 = 1024;
        expData->wavePrim[i].xSize = 1024;
        expData->wavePrim[i].ySize = 1024;
        expData->wavePrim[i].prim = 64;
        expData->wavePrim[i].alpha = 128;
    }

    for (i = 0; i < 10; i++) {
        int length = (krand() % 10) + 20;

        expData->linePrim[i].u0 = 0;
        expData->linePrim[i].v0 = 0;
        expData->linePrim[i].u1 = 2048;
        expData->linePrim[i].v1 = 512;
        expData->linePrim[i].xSize = ((length * 128) << 4) / 10;
        expData->linePrim[i].ySize = 256;
        expData->linePrim[i].prim = 64;
        expData->linePrim[i].alpha = 128;

        expData->lineAng[i] = krand() * 30 % 0x100000;
    }

    for (i = 0; i < 40; i++) {
        expData->bubblePrim[i].u0 = 0;
        expData->bubblePrim[i].v0 = 0;
        expData->bubblePrim[i].u1 = 1536;
        expData->bubblePrim[i].v1 = 1536;
        expData->bubblePrim[i].xSize = 512;
        expData->bubblePrim[i].ySize = 512;
        expData->bubblePrim[i].prim = 64;
        expData->bubblePrim[i].alpha = 90;
    }

    for (i = 0; i < 2; i++) {
        ttMakeTIM2Env(effRc[Rom_effrom_tim_bdefx01_tm2].w, &expData->tim2Env[0][i]);

        ttMakeTIM2Env(effRc[Rom_effrom_tim_bdefx00_tm2].w, &expData->tim2Env[1][i]);

        ttMakeTIM2Env(effRc[Rom_effrom_tim_bdekaa00_tm2].w, &expData->tim2Env[2][i]);

        expData->tim2Env[0][i].info.tex01.TFX = expData->tim2Env[0][i].info.tex01e1.TFX =
                expData->tim2Env[1][i].info.tex01.TFX = expData->tim2Env[1][i].info.tex01e1.TFX =
                expData->tim2Env[2][i].info.tex01.TFX = expData->tim2Env[2][i].info.tex01e1.TFX = 0;
    }

    return pThis;
}

/*
================
effExp01
================
*/
int effExp01(EFFECT *pThis)
{
    int i;
    int alpha;
    int prims;
    sceVif1Packet packet;
    unsigned int *dp;
    float fog;
    EXPDATA *expData;
    EXPPRIM *expPrim;

    prims = 0;

    fog = 1.0f;
    expData = pThis->Other;
    expPrim = &((EXPDATA *) pThis->Other)->expPrim[frameNo];

    alpha = pThis->lTimer >= 40 ? pThis->lTimer < 60 ? 128 - (pThis->lTimer - 40) * 128 / 20 : 0 : 128;

    prims += setDefaultEnv(shadeOTP);

    if (pThis->lTimer > 10 && pThis->lTimer < 64) {
        int t = pThis->lTimer - 10;

        prims += setSemiTrans(shadeOTP, ((EXPDATA *) pThis->Other)->semi_env,
                pThis->iEffNo != 8 ? pThis->iEffNo <= 8 : SEMI_SUB);

        dp = (unsigned int *) expPrim;
        sceVif1PkInit(&packet, (u_long128 *) dp);
        sceVif1PkReset(&packet);
        sceVif1PkCnt(&packet, 0);
        sceVif1PkOpenDirectCode(&packet, 0);

        sceVif1PkOpenGifTag(&packet, *(u_long128 *) giftagAD);
        sceVif1PkAddGsData(&packet, 0);
        sceVif1PkAddGsData(&packet, 63);
        sceVif1PkCloseGifTag(&packet);

        sceVif1PkOpenGifTag(&packet, *(u_long128 *) giftagexp00);
        sceVif1PkAddGsData(&packet, 76);
        sceVif1PkCloseGifTag(&packet);

        sceVif1PkOpenGifTag(&packet, *(u_long128 *) giftagexp01);
        for (i = 0; i < 41; i++) {
            if (pThis->iEffNo >= 56) {
                sceVif1PkAddGsData(&packet,
                        RGBA2[pThis->iEffNo - 56][0] | ((long) RGBA2[pThis->iEffNo - 56][1] << 8)
                        | ((long) RGBA2[pThis->iEffNo - 56][2] << 16) | ((long) alpha << 24)
                        | ((long) *(unsigned int *) &fog << 32));
                sceVif1PkAddGsData(&packet,
                        (unsigned int) ((FB_CENTER_X << 4) + (pThis->pos.x << 4) + ((CS40(i) * (t * 8)) >> 8))
                        | ((long) (unsigned int) ((FB_CENTER_Y << 4) + (pThis->pos.y << 3)
                        + ((SN40(i) * (t * 4)) >> 8)) << 16) | ((long) pThis->z << 32));
                sceVif1PkAddGsData(&packet,
                        RGBA2[pThis->iEffNo - 56][0] | ((long) RGBA2[pThis->iEffNo - 56][1] << 8)
                        | ((long) RGBA2[pThis->iEffNo - 56][2] << 16) | ((long) alpha << 24)
                        | ((long) *(unsigned int *) &fog << 32));
                sceVif1PkAddGsData(&packet,
                        (unsigned int) ((FB_CENTER_X << 4) + (pThis->pos.x << 4) + ((t * 24 * CS40(i)) >> 8))
                        | ((long) (unsigned int) ((FB_CENTER_Y << 4) + (pThis->pos.y << 3)
                        + ((t * 12 * SN40(i)) >> 8)) << 16) | ((long) pThis->z << 32));
            } else {
                sceVif1PkAddGsData(&packet, ((long) *(unsigned int *) &fog << 32) | 0x80000000L);
                sceVif1PkAddGsData(&packet,
                        (unsigned int) ((FB_CENTER_X << 4) + (pThis->pos.x << 4) + ((t * 12 * CS40(i)) >> 8))
                        | ((long) (unsigned int) ((FB_CENTER_Y << 4) + (pThis->pos.y << 3)
                        + ((t * 6 * SN40(i)) >> 8)) << 16) | ((long) pThis->z << 32));
                sceVif1PkAddGsData(&packet,
                        RGBA[pThis->iEffNo - 1][0] | ((long) RGBA[pThis->iEffNo - 1][1] << 8)
                        | ((long) RGBA[pThis->iEffNo - 1][2] << 16) | ((long) RGBA[pThis->iEffNo - 1][3] << 24)
                        | ((long) *(unsigned int *) &fog << 32));
                sceVif1PkAddGsData(&packet,
                        (unsigned int) ((FB_CENTER_X << 4) + (pThis->pos.x << 4) + ((t * 24 * CS40(i)) >> 8))
                        | ((long) (unsigned int) ((FB_CENTER_Y << 4) + (pThis->pos.y << 3)
                        + ((t * 12 * SN40(i)) >> 8)) << 16) | ((long) pThis->z << 32));
            }
        }
        sceVif1PkCloseGifTag(&packet);

        sceVif1PkCloseDirectCode(&packet);
        sceVif1PkTerminate(&packet);

        ttAdd2OT(shadeOTP, (unsigned int *) expPrim, 88);
        prims++;
    }
    if (pThis->iEffNo <= 8) {
        if (pThis->lTimer < 12) {
            prims += setSemiTrans(shadeOTP, &((EXPDATA *) pThis->Other)->semi_env[1], SEMI_CROSS);

            for (i = 0; i < 4; i++) {
                if (pThis->lTimer < 7) {
                    expData->wavePrim[i].xSize = expData->wavePrim[i].ySize =
                            ((pThis->lTimer * 80 / 7 + 40) * 64 / 100) << 4;
                } else {
                    expData->wavePrim[i].xSize = expData->wavePrim[i].ySize =
                            (((pThis->lTimer - 7) * 124 + 120) * 64 / 100) << 4;
                }
            }

            prims += ttPutKSprite(shadeOTP, expData->wavePrim, (pThis->pos.x << 4) - expData->wavePrim[0].xSize + 1,
                    (pThis->pos.y << 4) - expData->wavePrim[0].xSize + 1, pThis->z, &expData->tim2Env[0][frameNo]);

            prims += ttPutKSprite2(shadeOTP, &expData->wavePrim[1], pThis->pos.x << 4,
                    (pThis->pos.y << 4) - expData->wavePrim[1].xSize + 1, pThis->z, &expData->tim2Env[0][frameNo], 1);

            prims += ttPutKSprite2(shadeOTP, &expData->wavePrim[2],
                    (pThis->pos.x << 4) - expData->wavePrim[2].xSize + 1, pThis->pos.y << 4, pThis->z,
                    &expData->tim2Env[0][frameNo], 2);

            prims += ttPutKSprite2(shadeOTP, &expData->wavePrim[3], pThis->pos.x << 4, pThis->pos.y << 4, pThis->z,
                    &expData->tim2Env[0][frameNo], 3);

            for (i = 0; linenum[pThis->lTimer] > i; i++) {
                if (effPause == 0 && pThis->pause == 0) {
                    expData->lineAng[i] += 11650 / (i + 1);
                }
                prims += ttPutKRSprite(shadeOTP, &expData->linePrim[i], pThis->pos.x << 4, pThis->pos.y << 4, pThis->z,
                        expData->lineAng[i], 0, 128, &expData->tim2Env[1][frameNo]);
            }
        } else if (pThis->lTimer >= 14) {
            int t = pThis->lTimer - 14;
            int dx;
            int dy;

            prims += setSemiTrans(shadeOTP, &((EXPDATA *) pThis->Other)->semi_env[1], SEMI_CROSS);

            for (i = 0; i < (t / 2 + 1) * 4 && i < 40; i++) {
                expData->bubblePrim[i].xSize = expData->bubblePrim[i].ySize = (((t - i / 4 * 2) * 6 + 16) << 4);

                dx = ((t - i / 4 * 2) * 16 * sini(i % 4 * 1024 + i / 4 * 204 + 1024)) >> 12;
                dy = ((t - i / 4 * 2) * 16 * sini(i % 4 * 1024 + i / 4 * 204)) >> 12;
                prims += setPluralClut(shadeOTP, &expData->plural[frameNo],
                        ((ttTIM2_INFO *) effRc[Rom_effrom_tim_bdekaa00_tm2].w)->tex01.CBP,
                        ((ttTIM2_INFO *) effRc[Rom_effrom_tim_bdekaa00_tm2].w)->tex01.CBP,
                        expColTbl[pThis->iEffNo - 1]);

                prims += ttPutKSprite(shadeOTP, &expData->bubblePrim[i],
                        ((pThis->pos.x + dx) << 4) - ((&expData->bubblePrim[i])->xSize / 2),
                        ((pThis->pos.y + dy) << 4) - ((&expData->bubblePrim[i])->ySize / 2), pThis->z,
                        &expData->tim2Env[2][frameNo]);
            }
        }
    }

    ttAdd2OTZ(shadeOTZP, pThis->z, prims);

    if (pThis->lTimer > 96) {
        pThis->iEffNo = 255;
    }
    return 0;
}

static u_long giftagshade01[2] __attribute__((aligned(16))) = { 0x3400000000008000L, 1361 };

/*
================
startShade

A shade over the rectangle between two points.
================
*/
EFFECT *startShade(sXY *pos1, sXY *pos2)
{
    EFFECT *pEffect = startEffect(14, pos1);

    if (!pEffect) {
        return NULL;
    }
    initEffShad02(pEffect, pos1, pos2);
    return pEffect;
}

/*
================
initEffShad01
================
*/
EFFECT *initEffShad01(EFFECT *pThis)
{
    pThis->Other = ttMalloc(1952);
    if (!pThis->Other) {
        return NULL;
    }
    return pThis;
}

/*
================
initEffShad02
================
*/
void initEffShad02(EFFECT *pThis, sXY *pos1, sXY *pos2)
{
    SHADEDATA *shadeData = pThis->Other;
    int i;

    shadeData->pTopPos[0] = pos1;
    shadeData->pTopPos[1] = pos2;

    for (i = 0; i < 25; i++) {
        shadeData->pos[i][0].x = pos1->x;
        shadeData->pos[i][0].y = pos1->y;
        shadeData->pos[i][1].x = pos2->x;
        shadeData->pos[i][1].y = pos2->y;
    }
    shadeData->r0 = shadeData->g0 = shadeData->b0 = 255;
}

/*
================
setShadCol
================
*/
void setShadCol(EFFECT *pEffect, int rgb0)
{
    ((SHADEDATA *) pEffect->Other)->r0 = rgb0 & 0xFF;
    ((SHADEDATA *) pEffect->Other)->g0 = (rgb0 >> 8) & 0xFF;
    ((SHADEDATA *) pEffect->Other)->b0 = (rgb0 >> 16) & 0xFF;
}

/*
================
effShad01
================
*/
int effShad01(EFFECT *pThis)
{
    sceVif1Packet packet;
    u_int *dp;
    int i;
    int j;
    int prims;
    SHADEDATA *shadeData;
    float fog;
    SHAPRIM *shadePrim;

    prims = 0;
    shadeData = pThis->Other;
    fog = 1.0f;
    shadePrim = &((SHADEDATA *) pThis->Other)->shaPrim[frameNo];

    prims += setSemiTrans(shadeOTP, &((SHADEDATA *) pThis->Other)->semi_env[frameNo], SEMI_ADD);

    dp = (u_int *) shadePrim;
    sceVif1PkInit(&packet, (u_long128 *) dp);
    sceVif1PkReset(&packet);
    sceVif1PkCnt(&packet, 0);
    sceVif1PkOpenDirectCode(&packet, 0);

    sceVif1PkOpenGifTag(&packet, *(u_long128 *) giftagAD);
    sceVif1PkAddGsData(&packet, 0);
    sceVif1PkAddGsData(&packet, 63);
    sceVif1PkCloseGifTag(&packet);

    sceVif1PkOpenGifTag(&packet, *(u_long128 *) giftagexp00);
    sceVif1PkAddGsData(&packet, 76);
    sceVif1PkCloseGifTag(&packet);

    sceVif1PkOpenGifTag(&packet, *(u_long128 *) giftagshade01);

    for (i = 0; i < 25; i++) {
        sceVif1PkAddGsData(&packet, shadeData->r0 | ((long) shadeData->g0 << 8) | ((long) shadeData->b0 << 16)
                | ((long) (128 - i * 128 / 25) << 24) | ((long) *(unsigned int *) &fog << 32));

        for (j = 0; j < 2; j++) {
            sceVif1PkAddGsData(&packet,
                    (unsigned int) ((FB_CENTER_X << 4) + (((SHADEDATA *) pThis->Other)->pos[i][j].x << 4))
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4)
                    + (((SHADEDATA *) pThis->Other)->pos[i][j].y << 3)) << 16) | ((long) pThis->z << 32));
        }
    }

    sceVif1PkCloseGifTag(&packet);

    sceVif1PkCloseDirectCode(&packet);
    sceVif1PkTerminate(&packet);

    ttAdd2OT(shadeOTP, (unsigned int *) shadePrim, 44);
    prims++;

    prims += setDefaultEnv(shadeOTP);
    ttAdd2OTZ(shadeOTZP, pThis->z, prims);

    if (effPause == 0 && pThis->pause == 0) {
        for (i = 24; i > 0; i--) {
            ((SHADEDATA *) pThis->Other)->pos[i][0].x = ((SHADEDATA *) pThis->Other)->pos[i - 1][0].x;
            ((SHADEDATA *) pThis->Other)->pos[i][0].y = ((SHADEDATA *) pThis->Other)->pos[i - 1][0].y;
            ((SHADEDATA *) pThis->Other)->pos[i][1].x = ((SHADEDATA *) pThis->Other)->pos[i - 1][1].x;
            ((SHADEDATA *) pThis->Other)->pos[i][1].y = ((SHADEDATA *) pThis->Other)->pos[i - 1][1].y;
        }
        ((SHADEDATA *) pThis->Other)->pos[0][0].x = ((SHADEDATA *) pThis->Other)->pTopPos[0]->x;
        ((SHADEDATA *) pThis->Other)->pos[0][0].y = ((SHADEDATA *) pThis->Other)->pTopPos[0]->y;
        ((SHADEDATA *) pThis->Other)->pos[0][1].x = ((SHADEDATA *) pThis->Other)->pTopPos[1]->x;
        ((SHADEDATA *) pThis->Other)->pos[0][1].y = ((SHADEDATA *) pThis->Other)->pTopPos[1]->y;
    }
}

/*
================
initEffDeth01
================
*/
EFFECT *initEffDeth01(EFFECT *pThis)
{
    int i;
    DETHDATA *dethData;
    ttTIM2_ENV *env;
    ttKRSPRITE *rspr;

    pThis->Other = ttMalloc(848);
    if (!pThis->Other) {
        return NULL;
    }
    dethData = pThis->Other;
    dethData->curPos.x = dethData->curPos.y = 0;

    dethData->vect.x = krand() % 7 - 3;
    dethData->vect.y = (krand() % 11 + 9) * -1;

    rspr = &dethData->dethPrim;
    rspr->prim = 0;
    if (pThis->iEffNo == 64) {
        rspr->xSize = 640;
        rspr->ySize = 256;
        rspr->u0 = 1024;
        rspr->v0 = 1024;
        rspr->u1 = 1664;
        rspr->v1 = 1280;
        for (i = 0; i < 2; i++) {
            env = &dethData->tim2Env[i];
            ttMakeTIM2Env(ballRc[10].w, env);
        }
    } else {
        rspr->xSize = 512;
        rspr->ySize = 512;
        rspr->u0 = (((pThis->iEffNo - 15) & 3) * 32 << 4);
        rspr->v0 = (((pThis->iEffNo - 15) >> 2) * 32 << 4);
        rspr->u1 = ((((pThis->iEffNo - 15) & 3) * 32 + 32) << 4);
        rspr->v1 = ((((pThis->iEffNo - 15) >> 2) * 32 + 32) << 4);
        for (i = 0; i < 2; i++) {
            env = &dethData->tim2Env[i];
            ttMakeTIM2Env(effRc->w, env);
        }
    }
    return pThis;
}

/*
================
effDeth01
================
*/
int effDeth01(EFFECT *pThis)
{
    ttKRSPRITE *rspr;
    ttTIM2_ENV *env;
    DETHDATA *dethData = pThis->Other;

    env = &dethData->tim2Env[frameNo];
    rspr = &dethData->dethPrim;

    setDefaultEnv(mainOTP);
    ttPutKRSprite(mainOTP, rspr, (pThis->pos.x + dethData->curPos.x) << 4, (pThis->pos.y + dethData->curPos.y) << 4,
            pThis->z, pThis->lTimer * 0x10000, 256, 256, env);

    if (effPause == 0 && pThis->pause == 0) {
        dethData->curPos.x += dethData->vect.x;
        dethData->curPos.y += dethData->vect.y >> 2;
        dethData->vect.y++;
    }
    if (pThis->lTimer > 80) {
        pThis->iEffNo = 255;
    }
}

/*
================
initEffTenP01
================
*/
EFFECT *initEffTenP01(EFFECT *pThis)
{
    TENPDATA *tenPData;
    ttKSPRITE *spr;
    ttTIM2_ENV *env;
    int i;
    int u;

    pThis->Other = ttMalloc(1392);
    if (!pThis->Other) {
        return NULL;
    }

    tenPData = pThis->Other;
    tenPData->curPos.x = tenPData->curPos.y = 0;

    pThis->pos.x <<= 4;
    pThis->pos.y <<= 4;

    for (i = 0; i < 2; i++) {
        env = &tenPData->tim2Env[i];
        ttMakeTIM2Env(effRc[Rom_effrom_tim_bwfont00_tm2].w, env);
        env->info.tex01.TFX = env->info.tex01e1.TFX = 0;
    }

    spr = &tenPData->tenPPrim0;
    spr->xSize = 192;
    spr->ySize = 256;
    spr->u0 = 0;
    spr->v0 = 768;
    spr->u1 = 192;
    spr->v1 = 1024;
    spr->prim = 0;
    spr->alpha = 128;

    spr = &tenPData->tenPPrim1;
    spr->xSize = 208;
    spr->ySize = 256;
    spr->v0 = 768;
    spr->v1 = 1024;
    spr->prim = 0;
    u = pThis->iEffNo - 22;
    spr->u0 = (u * 13 << 4);
    spr->u1 = ((u + 1) * 13 << 4);
    spr->alpha = 128;

    return pThis;
}

/*
================
effTenP01
================
*/
int effTenP01(EFFECT *pThis)
{
    int prims = 0;
    ttKSPRITE *spr0;
    ttKSPRITE *spr1;
    ttTIM2_ENV *env;
    TENPDATA *tenPData;

    tenPData = pThis->Other;

    env = &tenPData->tim2Env[frameNo];
    spr0 = &tenPData->tenPPrim0;
    spr1 = &tenPData->tenPPrim1;

    prims += setDefaultEnv(shadeOTP);

    prims += setSemiTrans(shadeOTP, &tenPData->semi_env[frameNo], SEMI_CROSS);

    prims += ttPutKSprite(shadeOTP, spr0, pThis->pos.x + ((tenPData->curPos.x + 7) << 4) - spr0->xSize / 2,
            pThis->pos.y + (tenPData->curPos.y << 4) - spr0->ySize / 2, pThis->z, env);

    prims += ttPutKSprite(shadeOTP, spr1, pThis->pos.x + ((tenPData->curPos.x - 7) << 4) - spr1->xSize / 2,
            pThis->pos.y + (tenPData->curPos.y << 4) - spr1->ySize / 2, pThis->z, env);

    if (effPause == 0 && pThis->pause == 0) {
        pThis->pos.y = (pThis->pos.y + (pThis->lTimer * 48 / 50 - 48));
    }
    if (pThis->lTimer >= 30) {
        spr0->alpha = spr1->alpha = (int) (128 - (pThis->lTimer - 30) * 128 / 20);
    }

    ttAdd2OTZ(shadeOTZP, pThis->z, prims);

    if (pThis->lTimer > 50) {
        pThis->iEffNo = 255;
    }
}

/*
================
initEffPint01
================
*/
EFFECT *initEffPint01(EFFECT *pThis)
{
    PINTDATA *pintData;
    ttTIM2_ENV *env;    // unused in the original as well
    int i;
    int j;
    int k;    // unused in the original as well
    int point;

    pThis->Other = ttMalloc(2864);
    if (!pThis->Other) {
        return NULL;
    }
    pintData = pThis->Other;

    if (pThis->pos.y >= 24) {
        pThis->pos.y = 23;
    }
    for (i = 0, point = 10; pThis->pos.y > i; i++) {
        point *= 2;
    }
    pintData->number = 8;

    for (i = 0; i < 8; i++) {
        pintData->curPos[i].x = pThis->pos.x >> 4;
        j = point % 10;
        point /= 10;
        pintData->curPos[i].y = 160;
        pintData->up[i] = 0;
        pintData->pintPrim[i].xSize = 256;
        pintData->pintPrim[i].ySize = 384;
        pintData->pintPrim[i].u0 = (((j % 5) << 4) << 4);
        pintData->pintPrim[i].v0 = (j / 5 * 24 << 4);
        pintData->pintPrim[i].u1 = ((((j % 5) << 4) + 16) << 4);
        pintData->pintPrim[i].v1 = ((j / 5 * 24 + 24) << 4);
        pintData->pintPrim[i].prim = 64;
        pintData->pintPrim[i].alpha = 128;

        if (point == 0) {
            pintData->number = i + 1;
            break;
        }
    }

    for (i = 0; i < pintData->number; i++) {
        pintData->curPos[i].x += (pintData->number - 2) * 8;
    }
    return pThis;
}

/*
================
effPint01
================
*/
int effPint01(EFFECT *pThis)
{
    int prims = 0;
    int i;
    int j;
    PINTDATA *pintData;
    ttTIM2_ENV *env;

    pintData = pThis->Other;

    if (effPause == 0 && pThis->pause == 0) {
        for (i = pintData->number - 1; i >= 0; i--) {
            j = pintData->number - i - 1;
            if (j * 4 == pThis->lTimer) {
                pintData->up[i] = 16;
            }
            if (pThis->lTimer >= j * 4 && pThis->lTimer < j * 4 + 16) {
                pintData->up[i]--;
            }
        }
    }
    env = pintData->tim2Env;

    setDefaultEnv(mainOTP);
    for (i = 0; i < pintData->number; i++) {
        ttMakeTIM2Env(effRc[Rom_effrom_tim_bwfont00_tm2].w, env);
        ttPutKSprite(mainOTP, &pintData->pintPrim[i], (pintData->curPos[i].x - i * 16) << 4, pintData->curPos[i].y << 4,
                pThis->z, env);

        if (effPause == 0 && pThis->pause == 0) {
            pintData->curPos[i].y -= pintData->up[i];
        }
    }
    if (pThis->lTimer > 50) {
        pThis->iEffNo = 255;
    }
}

/*
================
initEffBExp01
================
*/
EFFECT *initEffBExp01(EFFECT *pThis)
{
    int i;
    BEXPDATA *bexpData;
    ttTIM2_ENV *env;
    ttKSPRITE *spr;

    pThis->Other = ttMalloc(960);
    if (!pThis->Other) {
        return NULL;
    }
    bexpData = pThis->Other;
    for (i = 0; i < 2; i++) {
        env = &bexpData->tim2Env[i];
        ttMakeTIM2Env(effRc[Rom_effrom_tim_bwarea_tm2].w, env);
    }
    spr = &bexpData->bexpPrim;
    spr->xSize = 912;
    spr->ySize = 912;
    spr->u0 = 0;
    spr->v0 = 0;
    spr->u1 = 912;
    spr->v1 = 912;
    spr->prim = 0;

    return pThis;
}

/*
================
effBExp01

The burst of a bubble.
================
*/
int effBExp01(EFFECT *pThis)
{
    ttKSPRITE *spr;
    ttTIM2_ENV *env;
    int pattarn = pThis->lTimer / 3;
    BEXPDATA *bexpData;

    bexpData = pThis->Other;

    spr = &bexpData->bexpPrim;
    env = &bexpData->tim2Env[frameNo];

    spr->u0 = (((pattarn % 3) << 6) << 4);
    spr->v0 = (((pattarn / 3) << 6) << 4);
    spr->u1 = ((((pattarn % 3) << 6) + 57) << 4);
    spr->v1 = ((((pattarn / 3) << 6) + 57) << 4);
    setPluralClut(mainOTP, &bexpData->plural[frameNo], ((ttTIM2_INFO *) effRc[Rom_effrom_tim_bwarea_tm2].w)->tex01.CBP,
            ((ttTIM2_INFO *) effRc[Rom_effrom_tim_bwarea_tm2].w)->tex01.CBP, pThis->iEffNo - 28);

    setDefaultEnv(mainOTP);
    ttPutKSprite(mainOTP, spr, (pThis->pos.x << 4) - spr->xSize / 2,
            (pThis->pos.y << 4) - spr->ySize / 2, pThis->z, env);

    if (pThis->lTimer > 16) {
        pThis->iEffNo = 255;
    }
}

static u_long giftagbpt01[2] = { 0x5400000000008000L, 0x53531 };

/*
================
initEffBPrt01
================
*/
EFFECT *initEffBPrt01(EFFECT *pThis)
{
    u_long gt0;    // unused in the original as well
    u_long gt1;    // unused in the original as well
    ttKSPRITE *spr;
    BPRTDATA *bprtData;
    int i;
    int j;    // unused in the original as well
    int r;
    int angle;
    int prim;    // unused in the original as well
    ttTIM2_ENV *env;

    pThis->Other = ttMalloc(4096);
    if (!pThis->Other) {
        return NULL;
    }
    bprtData = pThis->Other;

    spr = &bprtData->bprtPrim00;
    spr->xSize = 128;
    spr->ySize = 128;
    spr->prim = 64;

    for (i = 0; i < 5; i++) {
        angle = (krand() % 21) + 10;
        r = (krand() & 0xF);
        bprtData->curPos[i].x = (CS40(angle) * r) >> 8;
        bprtData->curPos[i].y = (SN40(angle) * r) >> 8;
        bprtData->vect[i].x = bprtData->curPos[i].x;
        bprtData->vect[i].y = bprtData->curPos[i].y;
    }

    for (i = 0; i < 3; i++) {
        bprtData->bprtPrim01[i].xSize = 512;
        bprtData->bprtPrim01[i].ySize = 512;
        bprtData->bprtPrim01[i].prim = 64;
        bprtData->bprtPrim01[i].alpha = 128;
        bprtData->midSts[i] = 0;
    }

    for (i = 0; i < 2; i++) {
        env = &bprtData->tim2Env[0][i];
        ttMakeTIM2Env(effRc[Rom_effrom_tim_bwarea_tm2].w, env);
        env->info.tex01.TFX = env->info.tex01e1.TFX = 0;
    }

    return pThis;
}

/*
================
effBPrtSub
================
*/
int effBPrtSub(EFFECT *pThis, ttOT *otP)
{
    int i;
    unsigned short u0;
    unsigned short v0;
    unsigned short u1;
    unsigned short v1;
    unsigned int alpha;
    BPRTDATA *bprtData;
    unsigned int *dp;
    sceVif1Packet packet;

    bprtData = pThis->Other;
    dp = (unsigned int *) &bprtData->bprtPrim02[frameNo];

    sceVif1PkInit(&packet, (u_long128 *) dp);
    sceVif1PkReset(&packet);
    sceVif1PkCnt(&packet, 0);
    sceVif1PkOpenDirectCode(&packet, 0);

    sceVif1PkOpenGifTag(&packet, *(u_long128 *) giftagAD);
    sceVif1PkAddGsData(&packet, 0);
    sceVif1PkAddGsData(&packet, 63);
    sceVif1PkCloseGifTag(&packet);

    sceVif1PkOpenGifTag(&packet, *(u_long128 *) giftagbpt01);

    for (i = 1; i < 5; i++) {
        if ((krand() % 10) != 0 || effPause) {
            alpha = (int) (255 - (pThis->lTimer - 10) * 255 / 40);
            u0 = 3072;
            v0 = 512;
            u1 = 3200;
            v1 = 640;
        } else {
            alpha = 128;
            u0 = 3200;
            v0 = 512;
            u1 = 3328;
            v1 = 640;
        }
        sceVif1PkAddGsData(&packet, ((long) alpha << 24) | 0x808080);

        sceVif1PkAddGsData(&packet, u0 | ((long) v0 << 16));
        sceVif1PkAddGsData(&packet, (unsigned int) ((FB_CENTER_X << 4) + bprtData->curPos[i].x + (pThis->pos.x << 4))
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + bprtData->curPos[i].y + (pThis->pos.y << 3)) << 16)
                | ((long) pThis->z << 32));

        sceVif1PkAddGsData(&packet, u1 | ((long) v1 << 16));
        sceVif1PkAddGsData(&packet, (unsigned int) ((FB_CENTER_X << 4) + bprtData->curPos[i].x
                + ((pThis->pos.x + 8) << 4))
                | ((long) (unsigned int) ((FB_CENTER_Y << 4) + bprtData->curPos[i].y + ((pThis->pos.y + 8) << 3)) << 16)
                | ((long) pThis->z << 32));
    }

    sceVif1PkCloseGifTag(&packet);

    sceVif1PkCloseDirectCode(&packet);
    sceVif1PkTerminate(&packet);

    ttAdd2OT(otP, (unsigned int *) &bprtData->bprtPrim02[frameNo], 14);

    return 1;
}

/*
================
effBPrt01
================
*/
int effBPrt01(EFFECT *pThis)
{
    int prims = 0;
    int i;
    ttKSPRITE *spr;
    ttKSPRITE *spr1;
    ttTIM2_ENV *env;
    ttTIM2_ENV *env1;
    BPRTDATA *bprtData;

    bprtData = pThis->Other;
    spr1 = bprtData->bprtPrim01;
    env = &bprtData->tim2Env[0][frameNo];

    prims += setDefaultEnv(shadeOTP);

    prims += setPluralClut(shadeOTP, &bprtData->plural[frameNo],
            ((ttTIM2_INFO *) effRc[Rom_effrom_tim_bwarea_tm2].w)->tex01.CBP,
            ((ttTIM2_INFO *) effRc[Rom_effrom_tim_bwarea_tm2].w)->tex01.CBP, pThis->iEffNo - 36);

    prims += setSemiTrans(shadeOTP, &bprtData->semi_env[frameNo], SEMI_CROSS);

    if (effPause == 0 && pThis->pause == 0) {
        for (i = 0; i < 3; i++) {
            if (pThis->lTimer < 10 || (pThis->lTimer > 24 && pThis->lTimer < 50)) {
                if (bprtData->midSts[i] == 0 && (krand() % 16) < 4) {
                    bprtData->midSts[i] = 1;
                    bprtData->midPos[i].x = krand() % 41 - 20;
                    bprtData->midPos[i].y = krand() % 41 - 20;
                    break;
                }
            }
        }
    }

    for (i = 0; i < 3; i++) {
        env1 = &bprtData->tim2Env[i + 1][frameNo];
        spr1 = &bprtData->bprtPrim01[i];
        switch (bprtData->midSts[i]) {
        case 0:
            break;
        case 1:
        case 2:
        case 3:
            ttMakeTIM2Env(effRc[Rom_effrom_tim_bwarea_tm2].w, env1);
            env1->info.tex01.TFX = env1->info.tex01e1.TFX = 0;

            spr1->u0 = 3072;
            spr1->v0 = 0;
            spr1->u1 = 3584;
            spr1->v1 = 512;
            break;
        case 4:
        case 5:
        case 6:
            ttMakeTIM2Env(effRc[Rom_effrom_tim_bkiraa01_tm2].w, env1);
            env1->info.tex01.TFX = env1->info.tex01e1.TFX = 0;

            spr1->u0 = 0;
            spr1->v0 = 0;
            spr1->u1 = 512;
            spr1->v1 = 512;
            break;
        case 7:
        case 8:
        case 9:
            ttMakeTIM2Env(effRc[Rom_effrom_tim_bkiraa02_tm2].w, env1);
            env1->info.tex01.TFX = env1->info.tex01e1.TFX = 0;

            spr1->u0 = 0;
            spr1->v0 = 0;
            spr1->u1 = 512;
            spr1->v1 = 512;
            break;
        case 10:
            bprtData->midSts[i] = 0;
            break;
        }

        if (bprtData->midSts[i]) {
            prims += ttPutKSprite(shadeOTP, spr1,
                    ((pThis->pos.x + bprtData->midPos[i].x) << 4) - spr1->xSize / 2,
                    ((pThis->pos.y + bprtData->midPos[i].y) << 4) - spr1->ySize / 2, pThis->z, env1);

            if (effPause == 0 && pThis->pause == 0) {
                bprtData->midSts[i]++;
            }
        }
    }
    if (pThis->lTimer >= 10 && pThis->lTimer < 50) {
        spr = &bprtData->bprtPrim00;
        spr->alpha = (int) (255 - (pThis->lTimer - 10) * 255 / 40);
        spr->u0 = 3072;
        spr->v0 = 512;
        spr->u1 = 3200;
        spr->v1 = 640;

        prims += ttPutKSprite(shadeOTP, spr, (pThis->pos.x << 4) + bprtData->curPos[0].x - spr->xSize / 2,
                (pThis->pos.y << 4) + bprtData->curPos[0].y - spr->ySize / 2, pThis->z, env);

        prims += effBPrtSub(pThis, shadeOTP);

        if (effPause == 0 && pThis->pause == 0) {
            for (i = 0; i < 5; i++) {
                bprtData->curPos[i].x += bprtData->vect[i].x >> 3;
                bprtData->curPos[i].y += bprtData->vect[i].y >> 3;
                bprtData->vect[i].y += 8;
            }
        }
    }

    ttAdd2OTZ(shadeOTZP, pThis->z, prims);

    if (pThis->lTimer > 60) {
        pThis->iEffNo = 255;
    }
}

/*
================
chkBritDown

Moves a sparkle down with the ceiling.
================
*/
int chkBritDown(EFFECT *pThis)
{
    BRT1DATA *britData = pThis->Other;
    sXY down;

    down.x = 0;
    down.y = britData->pField->dlevel - britData->dlevel;

    if (down.y) {
        down.y *= 27;
        offsetEffectPos(pThis, &down);
        britData->dlevel = britData->pField->dlevel;
        return 1;
    }
    return 0;
}

/*
================
startBright
================
*/
EFFECT *startBright(int effNo, sXY *pos, FIELD *pField)
{
    EFFECT *pEffect = startEffect(effNo, pos);
    BRT1DATA *britData;

    if (!pEffect) {
        return NULL;
    }
    britData = pEffect->Other;

    britData->pField = pField;

    britData->dlevel = pField->dlevel;

    return pEffect;
}

/*
================
initEffBrit01
================
*/
EFFECT *initEffBrit01(EFFECT *pThis)
{
    BRT1DATA *britData;
    ttTIM2_ENV *env;
    ttKRSPRITE *spr;
    int i;

    pThis->Other = ttMalloc(1168);
    if (!pThis->Other) {
        return NULL;
    }

    britData = pThis->Other;

    britData->pField = field;

    spr = &britData->prim;
    spr->xSize = 640;
    spr->ySize = 640;
    spr->alpha = 128;
    spr->prim = 64;

    for (i = 0; i < 2; i++) {
        env = &britData->tim2Env[i];
        ttMakeTIM2Env(effRc[Rom_effrom_tim_bektkr00_tm2].w, env);
    }
    return pThis;
}

static const sXY brit01UVTbl[10][2] = {
    {
        { 0, 0 },
        { 40, 40 }
    },
    {
        { 40, 0 },
        { 80, 40 }
    },
    {
        { 80, 0 },
        { 120, 40 }
    },
    {
        { 0, 40 },
        { 40, 80 }
    },
    {
        { 40, 40 },
        { 80, 80 }
    },
    {
        { 80, 40 },
        { 120, 80 }
    },
    {
        { 0, 80 },
        { 40, 120 }
    },
    {
        { 40, 80 },
        { 80, 120 }
    },
    {
        { 40, 80 },
        { 80, 120 }
    },
    {
        { 40, 80 },
        { 80, 120 }
    }
};

static const short britAngle[19] = { 0, 0, 0, 0, 0, 0, 0, 0, 5, 10, 15, 20, 25, 30, 64, 98, 132, 166, 200 };

/*
================
effBrit01
================
*/
int effBrit01(EFFECT *pThis)
{
    int prims = 0;
    BRT1DATA *britData = pThis->Other;
    ttKRSPRITE *rspr = &britData->prim;
    ttTIM2_ENV *env = &britData->tim2Env[frameNo];

    rspr->u0 = brit01UVTbl[(int) (pThis->lTimer >> 1)][0].x << 4;
    rspr->v0 = brit01UVTbl[(int) (pThis->lTimer >> 1)][0].y << 4;
    rspr->u1 = brit01UVTbl[(int) (pThis->lTimer >> 1)][1].x << 4;
    rspr->v1 = brit01UVTbl[(int) (pThis->lTimer >> 1)][1].y << 4;

    prims += setDefaultEnv(shadeOTP);

    prims += setSemiTrans(shadeOTP, britData->semi_env, SEMI_CROSS);
    prims += ttPutKRSprite(shadeOTP, rspr, pThis->pos.x << 4, pThis->pos.y << 4, pThis->z,
            britAngle[pThis->lTimer] * 0x100000 / 360, 320, 320, env);

    ttAdd2OTZ(shadeOTZP, pThis->z, prims);

    chkBritDown(pThis);

    if (pThis->lTimer >= 18) {
        pThis->iEffNo = 255;
    }
}

static const sXY brit02UVTbl[17][2] = {
    {
        { 0, 0 },
        { 24, 24 }
    },
    {
        { 0, 24 },
        { 40, 64 }
    },
    {
        { 0, 0 },
        { 48, 48 }
    },
    {
        { 48, 0 },
        { 96, 48 }
    },
    {
        { 0, 48 },
        { 48, 96 }
    },
    {
        { 48, 48 },
        { 96, 96 }
    },
    {
        { 40, 24 },
        { 80, 64 }
    },
    {
        { -1, -1 },
        { -1, -1 }
    },
    {
        { 40, 24 },
        { 80, 64 }
    },
    {
        { -1, -1 },
        { -1, -1 }
    },
    {
        { 40, 24 },
        { 80, 64 }
    },
    {
        { -1, -1 },
        { -1, -1 }
    },
    {
        { 40, 24 },
        { 80, 64 }
    },
    {
        { -1, -1 },
        { -1, -1 }
    },
    {
        { 40, 24 },
        { 80, 64 }
    },
    {
        { -1, -1 },
        { -1, -1 }
    },
    {
        { 40, 24 },
        { 80, 64 }
    }
};

static const short brit02SizeTbl[17] = { 24, 40, 48, 48, 48, 48, 40, 0, 40, 0, 40, 0, 40, 0, 40, 0, 40 };

static const int brit02RomTbl[17] = {
    Rom_effrom_tim_beyokok0_tm2, Rom_effrom_tim_beyokok0_tm2, Rom_effrom_tim_beyokok1_tm2, Rom_effrom_tim_beyokok1_tm2,
    Rom_effrom_tim_beyokok1_tm2, Rom_effrom_tim_beyokok1_tm2, Rom_effrom_tim_beyokok0_tm2, Rom_effrom_tim_beyokok0_tm2,
    Rom_effrom_tim_beyokok0_tm2, Rom_effrom_tim_beyokok0_tm2, Rom_effrom_tim_beyokok0_tm2, Rom_effrom_tim_beyokok0_tm2,
    Rom_effrom_tim_beyokok0_tm2, Rom_effrom_tim_beyokok0_tm2, Rom_effrom_tim_beyokok0_tm2, Rom_effrom_tim_beyokok0_tm2,
    Rom_effrom_tim_beyokok0_tm2
};

/*
================
initEffBrit02
================
*/
EFFECT *initEffBrit02(EFFECT *pThis)
{
    BRT2DATA *britData;
    ttTIM2_ENV *env00;    // unused in the original as well
    ttTIM2_ENV *env01;
    ttKSPRITE *spr00;
    ttKRSPRITE *spr01;
    int i;

    pThis->Other = ttMalloc(1936);
    if (!pThis->Other) {
        return NULL;
    }

    britData = pThis->Other;

    britData->pField = field;

    spr00 = &britData->prim0;
    spr00->prim = 64;

    spr01 = &britData->prim1;
    spr01->xSize = 512;
    spr01->ySize = 512;
    spr01->u0 = 0;
    spr01->v0 = 0;
    spr01->u1 = 512;
    spr01->v1 = 512;
    spr01->prim = 64;
    spr01->alpha = 128;

    for (i = 0; i < 2; i++) {
        env01 = &britData->tim2Env01[i];
        ttMakeTIM2Env(effRc[Rom_effrom_tim_becross1_tm2].w, env01);
    }
    return pThis;
}

/*
================
effBrit02
================
*/
int effBrit02(EFFECT *pThis)
{
    int prims = 0;
    BRT2DATA *britData = pThis->Other;
    ttKSPRITE *spr00 = &britData->prim0;
    ttKRSPRITE *spr01 = &britData->prim1;
    ttTIM2_ENV *env00 = &britData->tim2Env00[frameNo];
    ttTIM2_ENV *env01 = &britData->tim2Env01[frameNo];

    prims += setDefaultEnv(shadeOTP);

    prims += setSemiTrans(shadeOTP, &britData->semi_env[frameNo], SEMI_CROSS);

    if (brit02SizeTbl[(int) (pThis->lTimer >> 1)]) {
        spr00->xSize = brit02SizeTbl[(int) (pThis->lTimer >> 1)] << 4;
        spr00->ySize = brit02SizeTbl[(int) (pThis->lTimer >> 1)] << 4;
        spr00->u0 = brit02UVTbl[(int) (pThis->lTimer >> 1)][0].x << 4;
        spr00->v0 = brit02UVTbl[(int) (pThis->lTimer >> 1)][0].y << 4;
        spr00->u1 = brit02UVTbl[(int) (pThis->lTimer >> 1)][1].x << 4;
        spr00->v1 = brit02UVTbl[(int) (pThis->lTimer >> 1)][1].y << 4;

        env00 = &britData->tim2Env00[frameNo];
        ttMakeTIM2Env(effRc[brit02RomTbl[(int) (pThis->lTimer >> 1)]].w, env00);

        prims += ttPutKSprite(shadeOTP, spr00, (pThis->pos.x << 4) - spr00->xSize / 2,
                (pThis->pos.y << 4) - spr00->ySize / 2, pThis->z, env00);
    }
    if (pThis->lTimer >= 12) {
        prims += ttPutKRSprite(shadeOTP, spr01, (pThis->pos.x - 6) << 4, (pThis->pos.y - 6) << 4, pThis->z,
                (pThis->lTimer - 12) * 0x100000 / 44, 256, 256, env01);
    }

    ttAdd2OTZ(shadeOTZP, pThis->z, prims);

    chkBritDown(pThis);

    if (pThis->lTimer >= 34) {
        pThis->iEffNo = 255;
    }
}

static const sXY fire01UVTbl[3][2] = {
    {
        { 0, 0 },
        { 16, 16 }
    },
    {
        { 16, 0 },
        { 24, 8 }
    },
    {
        { 16, 0 },
        { 24, 8 }
    }
};

/*
================
initEffFire01
================
*/
EFFECT *initEffFire01(EFFECT *pThis)
{
    int i;
    int j;    // unused in the original as well
    int ho;    // unused in the original as well
    FIREDATA *fireData;
    ttKSPRITE *spr;
    ttTIM2_ENV *env;

    pThis->Other = ttMalloc(1696);

    if (!pThis->Other) {
        return NULL;
    }
    fireData = pThis->Other;
    for (i = 0; i < 3; i++) {
        spr = &fireData->prim[i];
        fireData->curPos[i].x = fireData->curPos[i].y = 0;

        switch (pThis->iEffNo) {
        case 47:
            fireData->angle[i] = (krand() % 10) + 20;
            break;
        case 48:
            fireData->angle[i] = (krand() % 10) + 15;
            break;
        case 49:
            fireData->angle[i] = (krand() % 10) + 5;
            break;
        }
        spr->u0 = fire01UVTbl[i][0].x << 4;
        spr->v0 = fire01UVTbl[i][0].y << 4;
        spr->u1 = fire01UVTbl[i][1].x << 4;
        spr->v1 = spr->xSize = spr->ySize = fire01UVTbl[i][1].y << 4;

        spr->prim = 64;
    }
    for (i = 0; i < 2; i++) {
        env = &fireData->tim2Env[i];
        ttMakeTIM2Env(effRc[Rom_effrom_tim_beawa000_tm2].w, env);
        env->info.tex01.TFX = env->info.tex01e1.TFX = 0;
    }

    return pThis;
}

/*
================
effFire01
================
*/
int effFire01(EFFECT *pThis)
{
    int i;
    int ho;    // unused in the original as well
    int prims = 0;
    FIREDATA *fireData = pThis->Other;
    ttKSPRITE *spr;
    ttTIM2_ENV *env;

    env = &fireData->tim2Env[frameNo];

    prims += setDefaultEnv(shadeOTP);

    prims += setSemiTrans(shadeOTP, &fireData->semi_env[frameNo], SEMI_CROSS);
    for (i = 0; i < 3; i++) {
        spr = &fireData->prim[i];
        spr->alpha = (int) (127 - pThis->lTimer * 127 / 90);

        prims += ttPutKSprite(shadeOTP, spr, (pThis->pos.x << 4) + fireData->curPos[i].x - spr->xSize / 2,
                (pThis->pos.y << 4) + fireData->curPos[i].y - spr->ySize / 2, pThis->z, env);
    }
    if (effPause == 0 && pThis->pause == 0) {
        for (i = 0; i < 3; i++) {
            if (pThis->lTimer < 4) {
                fireData->curPos[i].x += CS40(fireData->angle[i]) >> 6;
                fireData->curPos[i].y += SN40(fireData->angle[i]) >> 6;
            } else {
                fireData->curPos[i].x += CS40(fireData->angle[i]) >> 8;
                fireData->curPos[i].y += SN40(fireData->angle[i]) >> 8;
            }

            fireData->angle[i] = fireData->angle[i] + ((krand() % 3) - 1);
            if (fireData->angle[i] < 0) {
                fireData->angle[i] += 40;
            }
            if (fireData->angle[i] >= 40) {
                fireData->angle[i] -= 40;
            }
        }
    }
    ttAdd2OTZ(shadeOTZP, pThis->z, prims);
    if (pThis->lTimer >= 90) {
        pThis->iEffNo = 255;
    }
}

static u_long giftagray01[2] = { 0xA400000000008000L, 0x5353535310L };

/*
================
brayAngle

The angle between two points. 0x100000 is the full circle.
================
*/
int brayAngle(sXY pos1, sXY pos2)
{
    int dx = pos1.x - pos2.x;
    int dy = pos1.y - pos2.y;

    if (dy == 0) {
        if (dx >= 0) {
            return 0x40000;
        } else {
            return -0x40000;
        }
    }

    if (dy >= 0) {
        return (int) (524288.0 - atan((float) dx / dy) * 524288.0 / 3.1415927f);
    } else {
        return (int) (0.0 - atan((float) dx / dy) * 524288.0 / 3.1415927f);
    }
}

/*
================
startBRay

A beam from one point to another.
================
*/
EFFECT *startBRay(sXY *startPos, sXY *endPos)
{
    EFFECT *pEffect;
    BRAYDATA *brayData;

    pEffect = startEffect(50, startPos);
    brayData = pEffect->Other;
    brayData->endPos.x = endPos->x;
    brayData->endPos.y = endPos->y;
    brayData->vect.x = ((endPos->x - startPos->x) << 4) / 20;
    brayData->vect.y = ((endPos->y - startPos->y) << 4) / 20;
    return pEffect;
}

/*
================
initEffBRay01
================
*/
EFFECT *initEffBRay01(EFFECT *pThis)
{
    int i;
    int j;    // unused in the original as well
    BRAYDATA *brayData;
    BRAYPRIM *pPrim;    // unused in the original as well
    ttKSPRITE *spr;
    ttKRSPRITE *rspr;
    ttTIM2_ENV *env;

    pThis->Other = ttMalloc(6752);

    if (!pThis->Other) {
        return NULL;
    }
    brayData = pThis->Other;
    brayData->angle = (krand() % 4);
    spr = &brayData->endPrim;
    spr->prim = 64;
    spr->u0 = 768;
    spr->v0 = 768;
    spr->u1 = 1536;
    spr->v1 = 1536;
    spr->alpha = 128;

    for (i = 0; i < 2; i++) {
        env = &brayData->tim2Env[0][i];
        ttMakeTIM2Env(effRc[Rom_effrom_tim_beyokok1_tm2].w, env);
        rspr = &brayData->crossPrim[i];
        rspr->u0 = rspr->v0 = 0;

        rspr->u1 = rspr->v1 = 1024;

        rspr->prim = 64;

        env = &brayData->tim2Env[1][i];
        ttMakeTIM2Env(effRc[Rom_effrom_tim_becross0_tm2].w, env);

        env = &brayData->tim2Env[2][i];

        ttMakeTIM2Env(effRc[Rom_effrom_tim_beyokok1_tm2].w, env);
        env->info.tex01.TFX = env->info.tex01e1.TFX = 0;
    }

    rspr = &brayData->rayPrim00;
    rspr->u0 = 0;
    rspr->v0 = 0;

    rspr->u1 = rspr->v1 = 768;

    rspr->prim = 64;
    rspr->alpha = 63;

    for (i = 0; i < 4; i++) {
        brayData->curPos[i].x = brayData->curPos[i].y = 0;
    }

    for (i = 0; i < 14; i++) {
        brayData->pos0[i].x = brayData->pos0[i].y = brayData->pos1[i].x = brayData->pos1[i].y = brayData->pos2[i].x =
                brayData->pos2[i].y = brayData->pos3[i].x = brayData->pos3[i].y = 0;
    }

    return pThis;
}

static unsigned char rayCol[5][4] = {
    "`\200`",
    "`\200\200",
    "``\200",
    "\200`\200",
    "|h4"
};

/*
================
effBRaySub
================
*/
int effBRaySub(EFFECT *pThis, ttOT *otP, int alpha)
{
    int i;
    int rayTime = pThis->lTimer - 13;
    int clid;
    int alflag;
    BRAYDATA *brayData = pThis->Other;
    unsigned int *dp = (unsigned int *) &brayData->rayPrim01[frameNo];
    sceVif1Packet packet;

    sceVif1PkInit(&packet, (u_long128 *) dp);
    sceVif1PkReset(&packet);
    sceVif1PkCnt(&packet, 0);
    sceVif1PkOpenDirectCode(&packet, 0);
    sceVif1PkOpenGifTag(&packet, *(u_long128 *) giftagAD);
    sceVif1PkAddGsData(&packet, 0);
    sceVif1PkAddGsData(&packet, 63);
    sceVif1PkCloseGifTag(&packet);
    sceVif1PkOpenGifTag(&packet, *(u_long128 *) giftagray01);
    for (i = 0; i < 14; i++) {
        clid = (i + 1) / 3;
        if (rayTime > 20 && i <= rayTime - 20) {
            alflag = 0;
        } else {
            alflag = 1;
        }
        sceVif1PkAddGsData(&packet, 340);
        sceVif1PkAddGsData(&packet, rayCol[clid][0] | ((long) rayCol[clid][1] << 8) | ((long) rayCol[clid][2] << 16)
                | ((long) (alpha * alflag) << 24));

        sceVif1PkAddGsData(&packet, 0);
        sceVif1PkAddGsData(&packet, brayData->pos0[i].x | ((long) brayData->pos0[i].y << 16) | ((long) pThis->z << 32));

        sceVif1PkAddGsData(&packet, 768);

        sceVif1PkAddGsData(&packet, brayData->pos1[i].x | ((long) brayData->pos1[i].y << 16) | ((long) pThis->z << 32));

        sceVif1PkAddGsData(&packet, 0x3000000);

        sceVif1PkAddGsData(&packet, brayData->pos2[i].x | ((long) brayData->pos2[i].y << 16) | ((long) pThis->z << 32));

        sceVif1PkAddGsData(&packet, 0x3000300);

        sceVif1PkAddGsData(&packet, brayData->pos3[i].x | ((long) brayData->pos3[i].y << 16) | ((long) pThis->z << 32));
    }

    sceVif1PkCloseGifTag(&packet);

    sceVif1PkCloseDirectCode(&packet);
    sceVif1PkTerminate(&packet);

    ttAdd2OT(otP, (unsigned int *) &brayData->rayPrim01[frameNo], 74);

    return 1;
}

/*
================
effBRay01
================
*/
int effBRay01(EFFECT *pThis)
{
    int yure1;
    int yure2;
    int i;
    int j;    // unused in the original as well
    int k;
    int l;
    int prims;
    int dx;
    int dy;
    int rayTime;
    BRAYDATA *brayData;
    ttKSPRITE *endSpr;
    ttKRSPRITE *crossSpr;
    ttKRSPRITE *raySpr;
    ttTIM2_ENV *endEnv;
    ttTIM2_ENV *crossEnv;
    ttTIM2_ENV *rayEnv;
    sXY *endPos;

    k = 1;
    l = 2;
    prims = 0;

    brayData = pThis->Other;
    endSpr = &brayData->endPrim;

    endEnv = &brayData->tim2Env[0][frameNo];
    crossEnv = &brayData->tim2Env[1][frameNo];
    rayEnv = &brayData->tim2Env[2][frameNo];
    endPos = &brayData->endPos;

    if (brayData->angle & 2) {
        k = -1;
    }
    if (brayData->angle & 1) {
        l = -2;
    }
    prims += setSemiTrans(shadeOTP, &brayData->semi_env[frameNo], SEMI_CROSS);

    if (pThis->lTimer < 6) {
        endSpr->xSize = endSpr->ySize = (200 - pThis->lTimer * 26) * 768 / 100;

        prims += ttPutKSprite(shadeOTP, endSpr, (endPos->x << 4) - endSpr->xSize / 2,
                (endPos->y << 4) - endSpr->ySize / 2, pThis->z, endEnv);
    } else if (pThis->lTimer < 28) {
        if ((pThis->lTimer - 6) % 5 >= 2) {
            endSpr->u0 = 640;
            endSpr->v0 = 384;
            endSpr->u1 = 1280;
            endSpr->v1 = 1024;
            endSpr->xSize = endSpr->ySize = 640;

            endEnv = &brayData->tim2Env[0][frameNo];
            ttMakeTIM2Env(effRc[Rom_effrom_tim_beyokok0_tm2].w, endEnv);

            prims += ttPutKSprite(shadeOTP, endSpr, (endPos->x << 4) - endSpr->xSize / 2,
                    (endPos->y << 4) - endSpr->ySize / 2, pThis->z, endEnv);
        }
    } else if (pThis->lTimer < 38) {
        endSpr->u0 = 0;
        endSpr->v0 = 0;
        endSpr->u1 = 768;
        endSpr->v1 = 768;
        endSpr->xSize = endSpr->ySize = 768;

        endEnv = &brayData->tim2Env[0][frameNo];
        ttMakeTIM2Env(effRc[Rom_effrom_tim_beyokok1_tm2].w, endEnv);

        prims += ttPutKSprite(shadeOTP, endSpr, (endPos->x << 4) - endSpr->xSize / 2,
                (endPos->y << 4) - endSpr->ySize / 2, pThis->z, endEnv);
    }
    dx = pThis->pos.x - brayData->endPos.x;
    dy = pThis->pos.y - brayData->endPos.y;
    if (dx * dx + dy * dy < 4096) {
        yure1 = sini((pThis->lTimer - 9) * 4096 / 21);
    } else {
        yure1 = sini((pThis->lTimer - 9) * 2048 / 21);
    }
    yure2 = sini((pThis->lTimer - 9) * 2048 / 21);

    if (pThis->lTimer > 8 && pThis->lTimer < 19) {
        crossSpr = brayData->crossPrim;
        crossSpr->xSize = crossSpr->ySize = ((pThis->lTimer - 9) * 20 + 100) * 1024 / 100;

        prims += ttPutKRSprite(shadeOTP, crossSpr, (pThis->pos.x << 4) + brayData->curPos[0].x + ((k * yure1) >> 3),
                (pThis->pos.y << 4) + brayData->curPos[0].y + ((l * yure2) >> 2), pThis->z,
                k * (pThis->lTimer - 9) * 0x100000 / 30, (crossSpr->xSize >> 1), (crossSpr->ySize >> 1),
                crossEnv);
    } else if (pThis->lTimer > 18 && pThis->lTimer <= 30) {
        crossSpr = brayData->crossPrim;
        crossSpr->xSize = crossSpr->ySize = (300 - (pThis->lTimer - 19) * 25) * 1024 / 100;

        prims += ttPutKRSprite(shadeOTP, crossSpr, (pThis->pos.x << 4) + brayData->curPos[0].x + ((k * yure1) >> 3),
                (pThis->pos.y << 4) + brayData->curPos[0].y + ((l * yure2) >> 2), pThis->z, k * 0x100000 / 3,
                (crossSpr->xSize >> 1), (crossSpr->ySize >> 1), crossEnv);
    }

    if (pThis->lTimer > 10 && pThis->lTimer <= 20) {
        crossSpr = &brayData->crossPrim[1];
        crossSpr->xSize = crossSpr->ySize = ((pThis->lTimer - 11) * 20 + 100) * 1024 / 100;

        prims += ttPutKRSprite(shadeOTP, crossSpr, brayData->curPos[2].x, brayData->curPos[2].y, pThis->z,
                k * (pThis->lTimer - 11) * 0x100000 / 30, (crossSpr->xSize >> 1),
                (crossSpr->ySize >> 1), crossEnv);
    } else if (pThis->lTimer > 20 && pThis->lTimer <= 32) {
        crossSpr = &brayData->crossPrim[1];
        crossSpr->xSize = crossSpr->ySize = (300 - (pThis->lTimer - 21) * 25) * 1024 / 100;

        prims += ttPutKRSprite(shadeOTP, crossSpr, brayData->curPos[2].x, brayData->curPos[2].y, pThis->z,
                k * 0x100000 / 3, (crossSpr->xSize >> 1), (crossSpr->ySize >> 1), crossEnv);
    }

    rayTime = pThis->lTimer - 13;
    raySpr = &brayData->rayPrim00;
    raySpr->alpha = 63 - rayTime * 63 / 34;

    if (rayTime < 10) {
        raySpr->xSize = (rayTime * 10 + 50) * 256 / 100;

        raySpr->ySize = 640;
    } else {
        raySpr->xSize = (150 - (rayTime - 10) * 10) * 256 / 100;

        raySpr->ySize = 640;
    }

    if (rayTime >= 0 && rayTime < 34) {
        prims += ttPutKRSprite(shadeOTP, raySpr, brayData->curPos[3].x, brayData->curPos[3].y, pThis->z,
                brayData->degree[0], (raySpr->xSize >> 1), (raySpr->ySize >> 1), rayEnv);
    }

    if (rayTime > 0 && rayTime < 34) {
        prims += effBRaySub(pThis, shadeOTP, raySpr->alpha);
    }

    if (effPause == 0 && pThis->pause == 0) {
        if (pThis->lTimer > 8 && pThis->lTimer <= 30) {
            for (i = 3; i >= 2; i--) {
                brayData->curPos[i].x = brayData->curPos[i - 1].x;
                brayData->curPos[i].y = brayData->curPos[i - 1].y;
            }
            brayData->curPos[1].x = (pThis->pos.x << 4) + brayData->curPos[0].x + ((k * yure1) >> 3);

            brayData->curPos[1].y = (pThis->pos.y << 4) + brayData->curPos[0].y + ((l * yure2) >> 2);

            brayData->curPos[0].x += brayData->vect.x;
            brayData->curPos[0].y += brayData->vect.y;
            brayData->degree[0] = brayAngle(brayData->curPos[2], brayData->curPos[3]);
        }

        if (pThis->lTimer > 12) {
            for (i = 13; i > 0; i--) {
                brayData->pos0[i].x = brayData->pos0[i - 1].x;
                brayData->pos0[i].y = brayData->pos0[i - 1].y;
                brayData->pos1[i].x = brayData->pos1[i - 1].x;
                brayData->pos1[i].y = brayData->pos1[i - 1].y;
                brayData->pos2[i].x = brayData->pos2[i - 1].x;
                brayData->pos2[i].y = brayData->pos2[i - 1].y;
                brayData->pos3[i].x = brayData->pos3[i - 1].x;
                brayData->pos3[i].y = brayData->pos3[i - 1].y;
            }
            brayData->pos0[0].x = brayData->rayPrim00.plane[frameNo].uv0;
            brayData->pos0[0].y = brayData->rayPrim00.plane[frameNo].uv0 >> 16;
            brayData->pos1[0].x = brayData->rayPrim00.plane[frameNo].uv1;
            brayData->pos1[0].y = brayData->rayPrim00.plane[frameNo].uv1 >> 16;
            brayData->pos2[0].x = brayData->rayPrim00.plane[frameNo].uv2;
            brayData->pos2[0].y = brayData->rayPrim00.plane[frameNo].uv2 >> 16;
            brayData->pos3[0].x = brayData->rayPrim00.plane[frameNo].uv3;
            brayData->pos3[0].y = brayData->rayPrim00.plane[frameNo].uv3 >> 16;
        }
    }
    ttAdd2OTZ(shadeOTZP, pThis->z, prims);
    if (pThis->lTimer > 48) {
        pThis->iEffNo = 255;
    }
}

/*
================
initEffBRay02
================
*/
EFFECT *initEffBRay02(EFFECT *pThis)
{
    int i;
    BRY2DATA *bry2Data;
    ttKSPRITE *spr;
    ttTIM2_ENV *env;

    pThis->Other = ttMalloc(1088);

    if (!pThis->Other) {
        return NULL;
    }
    bry2Data = pThis->Other;
    spr = &bry2Data->prim;

    spr->u0 = spr->v0 = 0;
    spr->u1 = spr->v1 = 512;
    spr->xSize = spr->ySize = 1536;
    spr->prim = 64;
    spr->alpha = 128;

    for (i = 0; i < 2; i++) {
        env = &bry2Data->tim2Env[i];
        ttMakeTIM2Env(effRc[Rom_effrom_tim_becross1_tm2].w, env);
    }

    return pThis;
}

/*
================
effBRay02
================
*/
int effBRay02(EFFECT *pThis)
{
    int i;    // unused in the original as well
    int prims = 0;
    BRY2DATA *bry2Data = pThis->Other;
    ttKSPRITE *spr = &bry2Data->prim;
    ttTIM2_ENV *env = &bry2Data->tim2Env[frameNo];

    spr->xSize = spr->ySize = (300 - pThis->lTimer * 15) * 512 / 100;

    prims += setSemiTrans(shadeOTP, &bry2Data->semi_env[frameNo], SEMI_ADD);

    prims += ttPutKSprite(shadeOTP, spr, (pThis->pos.x << 4) - spr->xSize / 2,
            (pThis->pos.y << 4) - spr->ySize / 2, pThis->z, env);

    ttAdd2OTZ(shadeOTZP, pThis->z, prims);
    if (pThis->lTimer >= 10) {
        pThis->iEffNo = 255;
    }
}

/*
================
initEffRain01
================
*/
EFFECT *initEffRain01(EFFECT *pThis)
{
    int i;
    RAINDATA *rainData;
    ttKSPRITE *spr;
    ttTIM2_ENV *env;

    pThis->Other = ttMalloc(2624);

    if (!pThis->Other) {
        return NULL;
    }
    rainData = pThis->Other;
    spr = rainData->prim;
    spr->u0 = 1280;
    spr->v0 = 0;
    spr->u1 = 1920;
    spr->v1 = 640;
    spr->xSize = spr->ySize = 640;
    spr->prim = 64;
    spr->alpha = 128;

    spr = &rainData->prim[1];
    spr->u0 = spr->v0 = 0;
    spr->u1 = spr->v1 = 512;

    spr->xSize = 256;
    spr->ySize = 352;
    spr->prim = 64;
    spr->alpha = 128;

    spr = &rainData->prim[2];
    spr->u0 = 0;
    spr->v0 = 0;
    spr->u1 = 1024;
    spr->v1 = 512;
    spr->xSize = 1024;
    spr->ySize = 512;
    spr->prim = 64;
    spr->alpha = 128;

    for (i = 0; i < 2; i++) {
        env = &rainData->tim2Env[0][i];
        ttMakeTIM2Env(effRc[Rom_effrom_tim_bektkr00_tm2].w, env);

        env = &rainData->tim2Env[1][i];
        ttMakeTIM2Env(effRc[Rom_effrom_tim_beraina0_tm2].w, env);
        env->info.tex01.TFX = env->info.tex01e1.TFX = 0;
    }

    return pThis;
}

static int rain01tbl[5] = { 8, 7, 6, 7, 8 };

/*
================
effRain01
================
*/
int effRain01(EFFECT *pThis)
{
    int i;
    int dx = 0;
    int prims = 0;
    RAINDATA *rainData = pThis->Other;
    ttKSPRITE *spr;    // unused in the original as well
    ttTIM2_ENV *env;

    prims += setSemiTrans(shadeOTP, &rainData->semi_env[frameNo], SEMI_CROSS);
    if (effPause == 0 && pThis->pause == 0) {
        if (pThis->lTimer == 2) {
            rainData->prim[0] = rainData->prim[1];
            for (i = 0; i < 2; i++) {
                env = &rainData->tim2Env[0][i];
                ttMakeTIM2Env(effRc[Rom_effrom_tim_beraina0_tm2].w, env);
                env->info.tex01.TFX = env->info.tex01e1.TFX = 0;
            }

            pThis->pos.x -= 2;
        } else if (pThis->lTimer > 2 && pThis->lTimer < 7) {
            pThis->pos.y -= 2;
        } else {
            pThis->pos.y += 1;
        }
    }
    if (pThis->lTimer == 2) {
        dx = 8;
    } else if (pThis->lTimer > 2 && pThis->lTimer < 7) {
        rainData->prim[0].xSize = rainData->prim[1].xSize = (((pThis->lTimer - 2) * 4 + 16)) << 4;

        rainData->prim[0].ySize = rainData->prim[1].ySize = (((pThis->lTimer - 2) * 5 + 44)) << 3;

        dx = (pThis->lTimer - 2) * 2 + 8;
    } else if (pThis->lTimer > 6) {
        rainData->prim[0].alpha = rainData->prim[1].alpha = (int) (128 - (pThis->lTimer - 7) * 8);

        dx = 16;
    }
    if (pThis->lTimer > 8) {
        env = &rainData->tim2Env[2][frameNo];
        ttMakeTIM2Env(effRc[rain01tbl[(int) ((pThis->lTimer - 9) / 3)]].w, env);
        env->info.tex01.TFX = env->info.tex01e1.TFX = 1;

        prims += ttPutKSprite(shadeOTP, &rainData->prim[2], (pThis->pos.x << 4) - (rainData->prim + 2)->xSize / 2,
                (pThis->pos.y << 4) - (rainData->prim + 2)->ySize / 2, pThis->z, &rainData->tim2Env[2][frameNo]);
    }

    prims += ttPutKSprite(shadeOTP, rainData->prim, ((pThis->pos.x - dx) << 4) - (rainData->prim + 0)->xSize / 2,
            (pThis->pos.y << 4) - (rainData->prim + 0)->ySize / 2, pThis->z, &rainData->tim2Env[0][frameNo]);

    if (pThis->lTimer >= 2) {
        prims += ttPutKSprite2(shadeOTP, &rainData->prim[1],
                ((pThis->pos.x + dx) << 4) - (rainData->prim + 1)->xSize / 2,
                (pThis->pos.y << 4) - (rainData->prim + 1)->ySize / 2, pThis->z, &rainData->tim2Env[1][frameNo],
                1);
    }

    ttAdd2OTZ(shadeOTZP, pThis->z, prims);

    if (pThis->lTimer > 22) {
        pThis->iEffNo = 255;
    }
}

/*
================
startKrkg

damage says how high it goes, up to 264 lines.
================
*/
EFFECT *startKrkg(sXY *pos, int damage)
{
    EFFECT *pEffect;
    int damageHight;

    damageHight = damage / 7 * 24 + ((damage % 7) * 16);
    pEffect = startEffect(53, pos);

    if (pEffect) {
        ((KRKGDATA *) pEffect->Other)->damageHight = MIN(264, damageHight);
    }

    return pEffect;
}

/*
================
initEffKrkg01
================
*/
EFFECT *initEffKrkg01(EFFECT *pThis)
{
    int i;
    KRKGDATA *krkgData;
    ttKRSPRITE *mainPrim;
    ttKSPRITE *subPrim;

    pThis->Other = ttMalloc(6000);
    if (!pThis->Other) {
        return NULL;
    }
    krkgData = pThis->Other;
    mainPrim = krkgData->mainPrim;
    subPrim = krkgData->subPrim;

    mainPrim->u0 = 512;
    mainPrim->v0 = 0;
    mainPrim->u1 = 1024;
    mainPrim->v1 = 512;
    mainPrim->xSize = mainPrim->ySize = 384;

    mainPrim->prim = 64;
    mainPrim->alpha = 128;

    subPrim->u0 = subPrim->v0 = 0;
    subPrim->u1 = subPrim->v1 = subPrim->xSize = subPrim->ySize = 512;

    subPrim->prim = 64;
    subPrim->alpha = 128;

    for (i = 1; i < 8; i++) {
        mainPrim[i] = *mainPrim;
        subPrim[i] = *subPrim;
    }
    for (i = 0; i < 2; i++) {
        ttMakeTIM2Env(effRc[Rom_effrom_tim_bkogekk0_tm2].w, &krkgData->tim2Env[i]);

        krkgData->tim2Env[i].info.tex01.TFX = krkgData->tim2Env[i].info.tex01e1.TFX = 0;
    }

    for (i = 0; i < 8; i++) {
        krkgData->oldPos[i].x = 640;
        krkgData->oldPos[i].y = pThis->pos.y;
    }

    return pThis;
}

/*
================
effKrkg01
================
*/
int effKrkg01(EFFECT *pThis)
{
    int i;
    int prims = 0;
    int xPos;
    int yPos;
    KRKGDATA *krkgData;
    ttKRSPRITE *mainPrim;
    ttKSPRITE *subPrim;
    int t;
    int x3;

    krkgData = pThis->Other;
    mainPrim = krkgData->mainPrim;
    subPrim = krkgData->subPrim;
    t = pThis->lTimer;
    x3 = pThis->pos.x >= 0 ? -16 : 16;

    prims += setSemiTrans(shadeOTP, &krkgData->semi_env[frameNo], SEMI_CROSS);

    if (pThis->lTimer <= 20) {
        xPos = (t * t - (t * 40 - 400) + (t * 40 - t * 2 * t)) * pThis->pos.x + t * t * x3;
        yPos = (t * t - (t * 40 - 400)) * pThis->pos.y + (t * 40 - t * 2 * t) * 96 + t * t * 96;
        xPos /= 400;
        yPos /= 400;

        prims += ttPutKRSprite(shadeOTP, mainPrim, xPos << 4, yPos << 4, pThis->z, pThis->lTimer * 0x100000 / 20,
                (mainPrim->xSize >> 1), (mainPrim->xSize >> 1), &krkgData->tim2Env[frameNo]);
    }

    if (effPause == 0 && pThis->pause == 0) {
        if (pThis->lTimer <= 20) {
            krkgData->oldPos[(int) ((pThis->lTimer + 1) % 8)].x = xPos - krand() % 5;
            krkgData->oldPos[(int) ((pThis->lTimer + 1) % 8)].y = yPos - krand() % 5;
        } else {
            krkgData->oldPos[(int) ((pThis->lTimer + 1) % 8)].x = 640;
            krkgData->oldPos[(int) ((pThis->lTimer + 1) % 8)].y = 448;
        }
    }

    for (i = 0; i < 8; i++) {
        if (pThis->lTimer < 28) {
            if (effPause == 0 && pThis->pause == 0) {
                krkgData->oldPos[i].x += pThis->pos.x >= 0 ? 2 : -2;
                krkgData->oldPos[i].y -= 2;
            }
            subPrim[i].alpha = (int) (128 - ((pThis->lTimer - i) % 8 + 1) * 16);

            prims += ttPutKSprite(shadeOTP, &subPrim[i], (krkgData->oldPos[i].x << 4) - subPrim[i].xSize / 2,
                    (krkgData->oldPos[i].y << 4) - subPrim[i].ySize / 2, pThis->z,
                    &krkgData->tim2Env[frameNo]);
        }
    }
    ttAdd2OTZ(shadeOTZP, pThis->z, prims);

    if (pThis->lTimer > 44) {
        pThis->iEffNo = 255;
    }
}

/*
================
initEffSmok01
================
*/
EFFECT *initEffSmok01(EFFECT *pThis)
{
    int i;
    SMOKDATA *smokData;

    pThis->Other = ttMalloc(1680);
    if (!pThis->Other) {
        return NULL;
    }
    smokData = pThis->Other;

    smokData->prim[0].u0 = 0;
    smokData->prim[0].v0 = 0;
    smokData->prim[0].u1 = 256;
    smokData->prim[0].v1 = 384;

    smokData->prim[1].u0 = 256;
    smokData->prim[1].v0 = 0;
    smokData->prim[1].u1 = 512;
    smokData->prim[1].v1 = 384;

    smokData->prim[2].u0 = 512;
    smokData->prim[2].v0 = 0;
    smokData->prim[2].u1 = 768;
    smokData->prim[2].v1 = 384;

    smokData->prim[0].xSize = smokData->prim[1].xSize = smokData->prim[2].xSize = 256;

    smokData->prim[0].ySize = smokData->prim[1].ySize = smokData->prim[2].ySize = 384;

    smokData->prim[0].prim = smokData->prim[1].prim = smokData->prim[2].prim = 64;

    smokData->prim[0].alpha = smokData->prim[1].alpha = smokData->prim[2].alpha = 128;

    for (i = 0; i < 2; i++) {
        ttMakeTIM2Env(effRc[Rom_effrom_tim_h_smoke0_tm2].w, &smokData->tim2Env[i]);

        smokData->tim2Env[i].info.tex01.TFX = smokData->tim2Env[i].info.tex01e1.TFX = 0;
    }

    smokData->pos[0].x = 0;
    smokData->pos[0].y = 0;
    smokData->pos[1].x = -32;
    smokData->pos[1].y = 0;
    smokData->pos[2].x = 32;
    smokData->pos[2].y = 0;

    return pThis;
}

/*
================
effSmok01
================
*/
int effSmok01(EFFECT *pThis)
{
    int i;
    int prims = 0;
    SMOKDATA *smokData = pThis->Other;

    prims += setSemiTrans(shadeOTP, &smokData->semi_env[frameNo], SEMI_CROSS);

    for (i = 0; i < 3; i++) {
        prims += ttPutKSprite(shadeOTP, &smokData->prim[i],
                (pThis->pos.x << 4) + (smokData->pos[i].x << 2) - ((&smokData->prim[i])->xSize / 2),
                (pThis->pos.y << 4) + (smokData->pos[i].y << 2) - ((&smokData->prim[i])->ySize / 2), pThis->z,
                &smokData->tim2Env[frameNo]);
        if (pThis->lTimer > 4) {
            smokData->prim[i].alpha = (int) (128 - (pThis->lTimer - 4) * 128 / 5);
        }
    }
    if (effPause == 0 && pThis->pause == 0) {
        smokData->pos[0].y = (smokData->pos[0].y + ((pThis->lTimer << 1) - 20));
        smokData->pos[1].x -= 2;
        smokData->pos[1].y = (smokData->pos[1].y + ((pThis->lTimer << 1) - 15));
        smokData->pos[2].x += 2;
        smokData->pos[2].y = (smokData->pos[2].y + ((pThis->lTimer << 1) - 14));
    }
    ttAdd2OTZ(shadeOTZP, pThis->z, prims);

    if (pThis->lTimer >= 10) {
        pThis->iEffNo = 255;
    }
}

/*
================
dispCross
================
*/
void dispCross(EFFECT *pThis, sXY *pos)
{
    CROSDATA *crosData = pThis->Other;

    pThis->pos.x = pos->x;
    pThis->pos.y = pos->y;
    crosData->contFlag = 1;
}

/*
================
initEffCros01
================
*/
EFFECT *initEffCros01(EFFECT *pThis)
{
    int i;
    CROSDATA *crosData;

    pThis->Other = ttMalloc(1888);
    if (!pThis->Other) {
        return NULL;
    }
    crosData = pThis->Other;

    crosData->angRate[0] = 1;

    for (i = 0; i < 2; i++) {
        ttMakeTIM2Env(effRc[Rom_effrom_tim_becross0_tm2].w, &crosData->tim2Env[i]);

        crosData->tim2Env[i].info.tex01.TFX = crosData->tim2Env[i].info.tex01e1.TFX = 0;
    }

    for (i = 0; i < 3; i++) {
        crosData->prim[i].u0 = 0;
        crosData->prim[i].v0 = 0;
        crosData->prim[i].u1 = 1024;
        crosData->prim[i].v1 = 1024;
        crosData->prim[i].xSize = 1024;
        crosData->prim[i].ySize = 1024;
        crosData->prim[i].prim = 64;
        crosData->prim[i].alpha = 64;

        crosData->angle[i] = krand() & 0xFFFFF;

        do {
            crosData->angRate[i] = ((krand() % 4) * 2 - 3) * 512;
        } while (i > 0 && crosData->angRate[i] == crosData->angRate[i - 1]);
    }

    return pThis;
}

/*
================
effCros01
================
*/
int effCros01(EFFECT *pThis)
{
    int i;
    int prims = 0;
    CROSDATA *crosData = pThis->Other;

    if (crosData->contFlag == 0) {
        pThis->iEffNo = 255;
        return 0;
    }

    prims += setSemiTrans(shadeOTP, &crosData->semi_env[frameNo], SEMI_CROSS);

    for (i = 0; i < 3; i++) {
        prims += ttPutKRSprite(shadeOTP, &crosData->prim[i], pThis->pos.x << 4, pThis->pos.y << 4, pThis->z,
                crosData->angle[i], 512, 512, &crosData->tim2Env[frameNo]);

        crosData->angle[i] += crosData->angRate[i];
        if ((krand() & 0xFF) == 0) {
            crosData->angRate[i] += ((krand() % 4) * 2 - 3) * 512;
            if (crosData->angRate[i] == 0) {
                crosData->angRate[i] = 512;
            }
            if (crosData->angRate[i] > 1536) {
                crosData->angRate[i] = 1536;
            }
            if (crosData->angRate[i] < -1536) {
                crosData->angRate[i] = -1536;
            }
        }
    }

    ttAdd2OTZ(shadeOTZP, pThis->z, prims);

    crosData->contFlag = 0;
}

/*
================
initEffBrit03
================
*/
EFFECT *initEffBrit03(EFFECT *pThis)
{
    BRT1DATA *britData;
    ttTIM2_ENV *env;
    ttKRSPRITE *spr;
    int i;

    pThis->Other = ttMalloc(1168);
    if (!pThis->Other) {
        return NULL;
    }

    britData = pThis->Other;

    britData->pField = field;

    spr = &britData->prim;
    spr->xSize = 768;
    spr->ySize = 768;
    spr->u0 = 768;
    spr->v0 = 0;
    spr->u1 = 1536;
    spr->v1 = 768;

    spr->prim = 64;
    spr->alpha = 128;

    for (i = 0; i < 2; i++) {
        env = &britData->tim2Env[i];
        ttMakeTIM2Env(ballRc[15].w, env);
    }
    return pThis;
}

/*
================
effBrit03
================
*/
int effBrit03(EFFECT *pThis)
{
    int prims = 0;
    BRT1DATA *britData = pThis->Other;
    ttKRSPRITE *spr = &britData->prim;
    ttTIM2_ENV *env = &britData->tim2Env[frameNo];

    spr->xSize = spr->ySize = ((48 - pThis->lTimer * 28 / 5)) << 4;

    prims += setDefaultEnv(shadeOTP);

    prims += setSemiTrans(shadeOTP, britData->semi_env, SEMI_CROSS);
    prims += ttPutKRSprite(shadeOTP, spr, pThis->pos.x << 4, pThis->pos.y << 4, pThis->z, 0, (spr->xSize / 2),
            (spr->ySize / 2), env);

    ttAdd2OTZ(shadeOTZP, pThis->z, prims);

    chkBritDown(pThis);

    if (pThis->lTimer >= 6) {
        pThis->iEffNo = 255;
    }
}
