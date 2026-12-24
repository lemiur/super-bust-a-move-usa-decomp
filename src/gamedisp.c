// gamedisp.c -- the board of a match between two, with the wins of both

#include "common.h"

static void initVsBoard(GameDisp *gd);
static void goVsBoard(GameDisp *gd);
static void initVsCount(GameDisp *gd);
static void goVsCount(GameDisp *gd);

static GameDispTbl gameDispTbl[] = {
    { initVsBoard, goVsBoard },
    { initVsCount, goVsCount }
};
GameDisp gamedisp;
RomCtrl *dispRc;
static char c[256];
int kiraTransBuf[2][16];

/*
================
initGameDisp
================
*/
void initGameDisp(void)
{
    int bp;

    bp = basePointer;

    initRomCtrl(RF_disprom, &dispRc);
    loadRomFile(RF_disprom, &basePointer, dispRc);
    {
        int i;

        for (i = 2; i--;) {
            gamedisp.stat[i] = GDS_NOP;
        }
    }
    ttStartTask(TGROUP_GAMEDISP, gameDispTask, 0, 4096, TPRIO_GAMEDISP);
}

/*
================
exitGameDisp
================
*/
void exitGameDisp(void)
{
    ttStopTask(TGROUP_GAMEDISP, 0);
    ttDelayTask(2);
    freeRomCtrl(RF_disprom, &dispRc);
}

/*
================
gameDispTask
================
*/
void gameDispTask(void)
{
    while (1) {
        int i;

        for (i = 0; i < 2; i++) {
            switch (gamedisp.stat[i]) {
            case GDS_NOP:
                break;
            case GDS_UNINITIALIZED:
                gameDispTbl[i].init(&gamedisp);
                gamedisp.stat[i] = GDS_RUNNING;
                break;
            case GDS_RUNNING:
                gameDispTbl[i].go(&gamedisp);
                break;
            case GDS_EXITTING:
                gamedisp.stat[i] = GDS_NOP;
                break;
            }
        }
        ttDelayTask(1);
    }
}

/*
================
setGameDispStat

GDS_GO asks for the board or the lamps to come, GDS_EXIT to go.
================
*/
void setGameDispStat(int id, int stat)
{
    GameDisp *gd = &gamedisp;

    if (stat == GDS_GO) {
        switch (gd->stat[id]) {
        case GDS_NOP:
            gd->stat[id] = GDS_UNINITIALIZED;
            break;
        case GDS_EXITTING:
            gd->stat[id] = GDS_RUNNING;
            break;
        }
    } else if (stat == GDS_EXIT) {
        switch (gd->stat[id]) {
        case GDS_UNINITIALIZED:
            gd->stat[id] = GDS_NOP;
            break;
        case GDS_RUNNING:
            gd->stat[id] = GDS_EXITTING;
            break;
        }
    }
}

/*
================
initVsBoard
================
*/
static void initVsBoard(GameDisp *gd)
{
}

/*
================
goVsBoard

The board that the wins stand on.
================
*/
static void goVsBoard(GameDisp *gd)
{
    int prims;
    unsigned int win;
    ttKSPRITE *spr = gd->spr;
    ttTIM2_ENV *env = gd->env;
    SEMI_TRANS_ENV *senv = gd->senv;

    spr->xSize = 2368;
    spr->ySize = 768;
    spr->prim = 0;
    spr->alpha = 128;
    spr->u0 = spr->v0 = 0;
    spr->u1 = spr->xSize;
    spr->v1 = spr->ySize;

    ttMakeTIM2Env(dispRc->w, env);
    env->info.tex01.TFX = env->info.tex01e1.TFX = 0;
    prims = setDefaultEnv(shadeOTP);
    prims += setSemiTrans(shadeOTP, senv, SEMI_CROSS);
    prims += ttPutKSprite(shadeOTP, spr, -(spr->xSize / 2), 3329 - spr->ySize, PRIO_GD_VSBOARD, env);
    ttAdd2OTZ(shadeOTZP, PRIO_GD_VSBOARD, prims);

    useFont(&game_font);
    color(pFont->cols[COL_BLUE]);
    win = gameStatus.vsTotalWin[0];
    if (win >= 100) {
        win = 99;
    }
    locate(-640, 2816);
    sprintf(c, "%2d", win);
    pstrZ(c, PRIO_GD_VSBOARD_NUM);
    win = gameStatus.vsTotalWin[1];
    if (win >= 100) {
        win = 99;
    }
    locate(160, 2816);
    sprintf(c, "%d", win);
    pstrZ(c, PRIO_GD_VSBOARD_NUM);
}

static const UVXYZ glayDt4[2][10] = {
    {
        { 0, 16, 8, 8, 0, 16, 0 },
        { 8, 0, 16, 32, 8, 0, 0 },
        { 40, 16, 8, 16, 12, 12, 1 },
        { 8, 0, 16, 32, 24, 0, 0 },
        { 40, 0, 8, 16, 28, 12, 1 },
        { 8, 0, 16, 32, 40, 0, 0 },
        { 48, 16, 8, 16, 44, 12, 1 },
        { 8, 0, 16, 32, 56, 0, 0 },
        { 48, 0, 8, 16, 60, 12, 1 },
        { 0, 24, 8, 8, 72, 16, 0 }
    },
    {
        { 0, 24, 8, 8, 72, 16, 0 },
        { 8, 0, 16, 32, 56, 0, 0 },
        { 40, 16, 8, 16, 60, 12, 1 },
        { 8, 0, 16, 32, 40, 0, 0 },
        { 40, 0, 8, 16, 44, 12, 1 },
        { 8, 0, 16, 32, 24, 0, 0 },
        { 48, 16, 8, 16, 28, 12, 1 },
        { 8, 0, 16, 32, 8, 0, 0 },
        { 48, 0, 8, 16, 12, 12, 1 },
        { 0, 16, 8, 8, 0, 16, 0 }
    }
};

static const UVXYZ glayDt3[2][8] = {
    {
        { 0, 16, 8, 8, 0, 16, 0 },
        { 8, 0, 16, 32, 8, 0, 0 },
        { 40, 0, 8, 16, 12, 12, 1 },
        { 8, 0, 16, 32, 24, 0, 0 },
        { 48, 16, 8, 16, 28, 12, 1 },
        { 8, 0, 16, 32, 40, 0, 0 },
        { 48, 0, 8, 16, 44, 12, 1 },
        { 0, 24, 8, 8, 56, 16, 0 }
    },
    {
        { 0, 24, 8, 8, 56, 16, 0 },
        { 8, 0, 16, 32, 40, 0, 0 },
        { 40, 0, 8, 16, 44, 12, 1 },
        { 8, 0, 16, 32, 24, 0, 0 },
        { 48, 16, 8, 16, 28, 12, 1 },
        { 8, 0, 16, 32, 8, 0, 0 },
        { 48, 0, 8, 16, 12, 12, 1 },
        { 0, 16, 8, 8, 0, 16, 0 }
    }
};

static const UVXYZ glayDt2[2][6] = {
    {
        { 0, 16, 8, 8, 0, 16, 0 },
        { 8, 0, 16, 32, 8, 0, 0 },
        { 48, 16, 8, 16, 12, 12, 1 },
        { 8, 0, 16, 32, 24, 0, 0 },
        { 48, 0, 8, 16, 28, 12, 1 },
        { 0, 24, 8, 8, 40, 16, 0 }
    },
    {
        { 0, 24, 8, 8, 40, 16, 0 },
        { 8, 0, 16, 32, 24, 0, 0 },
        { 48, 16, 8, 16, 28, 12, 1 },
        { 8, 0, 16, 32, 8, 0, 0 },
        { 48, 0, 8, 16, 12, 12, 1 },
        { 0, 16, 8, 8, 0, 16, 0 }
    }
};

static const UVXYZ glayDt1[2][4] = {
    {
        { 0, 16, 8, 8, 0, 16, 0 },
        { 8, 0, 16, 32, 8, 0, 0 },
        { 48, 0, 8, 16, 12, 12, 1 },
        { 0, 24, 8, 8, 24, 16, 0 }
    },
    {
        { 0, 24, 8, 8, 24, 16, 0 },
        { 8, 0, 16, 32, 8, 0, 0 },
        { 48, 0, 8, 16, 12, 12, 1 },
        { 0, 16, 8, 8, 0, 16, 0 }
    }
};

static const UVXYZ colDt4[2][10] = {
    {
        { 0, 8, 8, 8, 72, 16, 0 },
        { 24, 0, 16, 32, 56, 0, 0 },
        { 48, 0, 8, 16, 60, 12, 1 },
        { 24, 0, 16, 32, 40, 0, 0 },
        { 48, 16, 8, 16, 44, 12, 1 },
        { 24, 0, 16, 32, 24, 0, 0 },
        { 40, 0, 8, 16, 28, 12, 1 },
        { 24, 0, 16, 32, 8, 0, 0 },
        { 40, 16, 8, 16, 12, 12, 1 },
        { 0, 0, 8, 8, 0, 16, 0 }
    },
    {
        { 0, 0, 8, 8, 0, 16, 0 },
        { 24, 0, 16, 32, 8, 0, 0 },
        { 48, 0, 8, 16, 12, 12, 1 },
        { 24, 0, 16, 32, 24, 0, 0 },
        { 48, 16, 8, 16, 28, 12, 1 },
        { 24, 0, 16, 32, 40, 0, 0 },
        { 40, 0, 8, 16, 44, 12, 1 },
        { 24, 0, 16, 32, 56, 0, 0 },
        { 40, 16, 8, 16, 60, 12, 1 },
        { 0, 8, 8, 8, 72, 16, 0 }
    }
};

static const UVXYZ colDt3[2][8] = {
    {
        { 0, 8, 8, 8, 56, 16, 0 },
        { 24, 0, 16, 32, 40, 0, 0 },
        { 48, 0, 8, 16, 44, 12, 1 },
        { 24, 0, 16, 32, 24, 0, 0 },
        { 48, 16, 8, 16, 28, 12, 1 },
        { 24, 0, 16, 32, 8, 0, 0 },
        { 40, 0, 8, 16, 12, 12, 1 },
        { 0, 0, 8, 8, 0, 16, 0 }
    },
    {
        { 0, 0, 8, 8, 0, 16, 0 },
        { 24, 0, 16, 32, 8, 0, 0 },
        { 48, 0, 8, 16, 12, 12, 1 },
        { 24, 0, 16, 32, 24, 0, 0 },
        { 48, 16, 8, 16, 28, 12, 1 },
        { 24, 0, 16, 32, 40, 0, 0 },
        { 40, 0, 8, 16, 44, 12, 1 },
        { 0, 8, 8, 8, 56, 16, 0 }
    }
};

static const UVXYZ colDt2[2][6] = {
    {
        { 0, 8, 8, 8, 40, 16, 0 },
        { 24, 0, 16, 32, 24, 0, 0 },
        { 48, 0, 8, 16, 28, 12, 1 },
        { 24, 0, 16, 32, 8, 0, 0 },
        { 48, 16, 8, 16, 12, 12, 1 },
        { 0, 0, 8, 8, 0, 16, 0 }
    },
    {
        { 0, 0, 8, 8, 0, 16, 0 },
        { 24, 0, 16, 32, 8, 0, 0 },
        { 48, 0, 8, 16, 12, 12, 1 },
        { 24, 0, 16, 32, 24, 0, 0 },
        { 48, 16, 8, 16, 28, 12, 1 },
        { 0, 8, 8, 8, 40, 16, 0 }
    }
};

static const UVXYZ colDt1[2][4] = {
    {
        { 0, 8, 8, 8, 24, 16, 0 },
        { 24, 0, 16, 32, 8, 0, 0 },
        { 48, 0, 8, 16, 12, 12, 1 },
        { 0, 0, 8, 8, 0, 16, 0 }
    },
    {
        { 0, 0, 8, 8, 0, 16, 0 },
        { 24, 0, 16, 32, 8, 0, 0 },
        { 48, 0, 8, 16, 12, 12, 1 },
        { 0, 8, 8, 8, 24, 16, 0 }
    }
};

static const UVXYZ kiraDt4[2][6] = {
    {
        { 16, 16, 8, 8, 72, 16, 2 },
        { 0, 0, 16, 32, 56, 0, 2 },
        { 0, 0, 16, 32, 40, 0, 2 },
        { 0, 0, 16, 32, 24, 0, 2 },
        { 0, 0, 16, 32, 8, 0, 2 },
        { 16, 0, 8, 8, 0, 16, 2 }
    },
    {
        { 16, 0, 8, 8, 0, 16, 2 },
        { 0, 0, 16, 32, 8, 0, 2 },
        { 0, 0, 16, 32, 24, 0, 2 },
        { 0, 0, 16, 32, 40, 0, 2 },
        { 0, 0, 16, 32, 56, 0, 2 },
        { 16, 16, 8, 8, 72, 16, 2 }
    }
};

static const UVXYZ kiraDt3[2][5] = {
    {
        { 16, 16, 8, 8, 56, 16, 2 },
        { 0, 0, 16, 32, 40, 0, 2 },
        { 0, 0, 16, 32, 24, 0, 2 },
        { 0, 0, 16, 32, 8, 0, 2 },
        { 16, 0, 8, 8, 0, 16, 2 }
    },
    {
        { 16, 0, 8, 8, 0, 16, 2 },
        { 0, 0, 16, 32, 8, 0, 2 },
        { 0, 0, 16, 32, 24, 0, 2 },
        { 0, 0, 16, 32, 40, 0, 2 },
        { 16, 16, 8, 8, 56, 16, 2 }
    }
};

static const UVXYZ kiraDt2[2][4] = {
    {
        { 16, 16, 8, 8, 40, 16, 2 },
        { 0, 0, 16, 32, 24, 0, 2 },
        { 0, 0, 16, 32, 8, 0, 2 },
        { 16, 0, 8, 8, 0, 16, 2 }
    },
    {
        { 16, 0, 8, 8, 0, 16, 2 },
        { 0, 0, 16, 32, 8, 0, 2 },
        { 0, 0, 16, 32, 24, 0, 2 },
        { 16, 16, 8, 8, 40, 16, 2 }
    }
};

static const UVXYZ kiraDt1[2][3] = {
    {
        { 16, 16, 8, 8, 24, 16, 2 },
        { 0, 0, 16, 32, 8, 0, 2 },
        { 16, 0, 8, 8, 0, 16, 2 }
    },
    {
        { 16, 0, 8, 8, 0, 16, 2 },
        { 0, 0, 16, 32, 8, 0, 2 },
        { 16, 16, 8, 8, 24, 16, 2 }
    }
};

static const short vsDispQ4[][3] = {
    { 10 },
    { 7, 3, 2 },
    { 5, 5, 3 },
    { 3, 7, 4 },
    { 0, 10, 6 }
};

static const short vsDispQ3[][3] = {
    { 8 },
    { 5, 3, 2 },
    { 3, 5, 3 },
    { 0, 8, 5 }
};

static const short vsDispQ2[][3] = {
    { 6 },
    { 3, 3, 2 },
    { 0, 6, 4 }
};

static const short vsDispQ1[][3] = {
    { 4 },
    { 0, 4, 3 }
};

static const short vsDispPos4[][2] = {
    { -1536, -3584 },
    { 256, -3584 }
};

static const short vsDispPos3[][2] = {
    { -1280, -3584 },
    { 256, -3584 }
};

static const short vsDispPos2[][2] = {
    { -1024, -3584 },
    { 256, -3584 }
};

static const short vsDispPos1[][2] = {
    { -768, -3584 },
    { 256, -3584 }
};

/*
================
initVsCount
================
*/
static void initVsCount(GameDisp *gd)
{
}

static const int kiraColDt[] = {
    0, 0x8079A6F8, 0x8081B7E8, 0x808AC9D7, 0x8093DBC6, 0x809CEDB5, 0x80A5FFA4, 0x80B5EEA0, 0x80C6DC9B,
    0x80D6CB97, 0x80E7B992, 0x80F8A78D, 0x80DFA7A2, 0x80C6A7B7, 0x80ACA7CD, 0x8093A7E2, 0x8079A6F8,
    0x8081B7E8, 0x808AC9D7, 0x8093DBC6, 0x809CEDB5, 0x80A5FFA4, 0x80B5EEA0, 0x80C6DC9B, 0x80D6CB97,
    0x80E7B992, 0x80F8A78D, 0x80DFA7A2, 0x80C6A7B7, 0x80ACA7CD
};

/*
================
goVsCount

The wins of both players, as lamps.
================
*/
static void goVsCount(GameDisp *gd)
{
    int i;
    int side;
    ttKSPRITE *spr;
    ttTIM2_ENV *env;
    sceGsLoadImage *li;

    spr = &gd->spr[1];
    env = &gd->env[1];
    li = gd->li;

    setDefaultEnv(mainOTP);

    ttMakeTIM2Env(dispRc[Rom_disprom_tim_vmark000_tm2].w, env);
    ttMakeTIM2Env(dispRc[Rom_disprom_tim_vmark001_tm2].w, &env[1]);
    ttMakeTIM2Env(dispRc[Rom_disprom_tim_vmark002_tm2].w, &env[2]);

    for (side = 0; side < 2; side++) {
        unsigned int n;
        UVXYZ *p;

        n = gameStatus.vsWin[side];
        if (gameConfig.vsRoundNum < n) {
            n = gameConfig.vsRoundNum;
        }
        switch (gameConfig.vsRoundNum) {
        case 1:
            for (i = 0, p = glayDt1[side]; vsDispQ1[n][0] > i; i++, p++, spr++) {
                SPRITE_PART(spr, p);

                if (p->z == 0) {
                    PLURAL_CLUT(mainOTP, env, side + 1);
                } else {
                    PLURAL_CLUT(mainOTP, env, 3);
                }
                ttPutKSprite(mainOTP, spr, vsDispPos1[side][0] + (p->x << 4), vsDispPos1[side][1] + (p->y << 4),
                        p->z + 103, env);
            }

            PLURAL_CLUT(mainOTP, env, side + 1);

            for (i = 0, p = colDt1[side]; vsDispQ1[n][1] > i; i++, p++, spr++) {
                SPRITE_PART(spr, p);
                ttPutKSprite(mainOTP, spr, vsDispPos1[side][0] + (p->x << 4), vsDispPos1[side][1] + (p->y << 4),
                        p->z + 103, env);
            }

            if (vsDispQ1[n][2]) {
                for (i = 0; i < 16; i++) {
                    if (i == 0) {
                        kiraTransBuf[side][i] = 0;
                    } else {
                        kiraTransBuf[side][i] =
                                kiraColDt[side == 0 ? (i - 1 + frame) % 15 + 1 : 16 - (i + 14 - frame % 15) % 15];
                    }
                }
                ttLoadImage(mainOTP, li, &kiraTransBuf[side], 64, env[side + 1].info.tex01e0.CBP, 1,
                        env[side + 1].info.tex01.CPSM, 0, 0, 8, 2);
                li++;

                for (i = 0, p = kiraDt1[side]; vsDispQ1[n][2] > i; i++, p++, spr++) {
                    SPRITE_PART(spr, p);
                    ttPutKSprite(mainOTP, spr, vsDispPos1[side][0] + (p->x << 4), vsDispPos1[side][1] + (p->y << 4),
                            p->z + 103, &env[side + 1]);
                }
            }

            break;
        case 2:
            for (i = 0, p = glayDt2[side]; vsDispQ2[n][0] > i; i++, p++, spr++) {
                SPRITE_PART(spr, p);

                if (p->z == 0) {
                    PLURAL_CLUT(mainOTP, env, side + 1);
                } else {
                    PLURAL_CLUT(mainOTP, env, 3);
                }
                ttPutKSprite(mainOTP, spr, vsDispPos2[side][0] + (p->x << 4), vsDispPos2[side][1] + (p->y << 4),
                        p->z + 103, env);
            }

            PLURAL_CLUT(mainOTP, env, side + 1);

            for (i = 0, p = colDt2[side]; vsDispQ2[n][1] > i; i++, p++, spr++) {
                SPRITE_PART(spr, p);
                ttPutKSprite(mainOTP, spr, vsDispPos2[side][0] + (p->x << 4), vsDispPos2[side][1] + (p->y << 4),
                        p->z + 103, env);
            }

            if (vsDispQ2[n][2]) {
                for (i = 0; i < 16; i++) {
                    if (i == 0) {
                        kiraTransBuf[side][i] = 0;
                    } else {
                        kiraTransBuf[side][i] =
                                kiraColDt[side == 0 ? (i - 1 + frame) % 15 + 1 : 16 - (i + 14 - frame % 15) % 15];
                    }
                }
                ttLoadImage(mainOTP, li, &kiraTransBuf[side], 64, env[side + 1].info.tex01e0.CBP, 1,
                        env[side + 1].info.tex01.CPSM, 0, 0, 8, 2);
                li++;

                for (i = 0, p = kiraDt2[side]; vsDispQ2[n][2] > i; i++, p++, spr++) {
                    SPRITE_PART(spr, p);
                    ttPutKSprite(mainOTP, spr, vsDispPos2[side][0] + (p->x << 4), vsDispPos2[side][1] + (p->y << 4),
                            p->z + 103, &env[side + 1]);
                }
            }

            break;
        case 3:
            for (i = 0, p = glayDt3[side]; vsDispQ3[n][0] > i; i++, p++, spr++) {
                SPRITE_PART(spr, p);

                if (p->z == 0) {
                    PLURAL_CLUT(mainOTP, env, side + 1);
                } else {
                    PLURAL_CLUT(mainOTP, env, 3);
                }
                ttPutKSprite(mainOTP, spr, vsDispPos3[side][0] + (p->x << 4), vsDispPos3[side][1] + (p->y << 4),
                        p->z + 103, env);
            }

            PLURAL_CLUT(mainOTP, env, side + 1);

            for (i = 0, p = colDt3[side]; vsDispQ3[n][1] > i; i++, p++, spr++) {
                SPRITE_PART(spr, p);
                ttPutKSprite(mainOTP, spr, vsDispPos3[side][0] + (p->x << 4), vsDispPos3[side][1] + (p->y << 4),
                        p->z + 103, env);
            }

            if (vsDispQ3[n][2]) {
                for (i = 0; i < 16; i++) {
                    if (i == 0) {
                        kiraTransBuf[side][i] = 0;
                    } else {
                        kiraTransBuf[side][i] =
                                kiraColDt[side == 0 ? (i - 1 + frame) % 15 + 1 : 16 - (i + 14 - frame % 15) % 15];
                    }
                }
                ttLoadImage(mainOTP, li, &kiraTransBuf[side], 64, env[side + 1].info.tex01e0.CBP, 1,
                        env[side + 1].info.tex01.CPSM, 0, 0, 8, 2);
                li++;

                for (i = 0, p = kiraDt3[side]; vsDispQ3[n][2] > i; i++, p++, spr++) {
                    SPRITE_PART(spr, p);
                    ttPutKSprite(mainOTP, spr, vsDispPos3[side][0] + (p->x << 4), vsDispPos3[side][1] + (p->y << 4),
                            p->z + 103, &env[side + 1]);
                }
            }

            break;
        case 4:
            for (i = 0, p = glayDt4[side]; vsDispQ4[n][0] > i; i++, p++, spr++) {
                SPRITE_PART(spr, p);

                if (p->z == 0) {
                    PLURAL_CLUT(mainOTP, env, side + 1);
                } else {
                    PLURAL_CLUT(mainOTP, env, 3);
                }
                ttPutKSprite(mainOTP, spr, vsDispPos4[side][0] + (p->x << 4), vsDispPos4[side][1] + (p->y << 4),
                        p->z + 103, env);
            }

            PLURAL_CLUT(mainOTP, env, side + 1);

            for (i = 0, p = colDt4[side]; vsDispQ4[n][1] > i; i++, p++, spr++) {
                SPRITE_PART(spr, p);
                ttPutKSprite(mainOTP, spr, vsDispPos4[side][0] + (p->x << 4), vsDispPos4[side][1] + (p->y << 4),
                        p->z + 103, env);
            }

            if (vsDispQ4[n][2]) {
                for (i = 0; i < 16; i++) {
                    if (i == 0) {
                        kiraTransBuf[side][i] = 0;
                    } else {
                        kiraTransBuf[side][i] =
                                kiraColDt[side == 0 ? (i - 1 + frame) % 15 + 1 : 16 - (i + 14 - frame % 15) % 15];
                    }
                }
                ttLoadImage(mainOTP, li, &kiraTransBuf[side], 64, env[side + 1].info.tex01e0.CBP, 1,
                        env[side + 1].info.tex01.CPSM, 0, 0, 8, 2);
                li++;

                for (i = 0, p = kiraDt4[side]; vsDispQ4[n][2] > i; i++, p++, spr++) {
                    SPRITE_PART(spr, p);
                    ttPutKSprite(mainOTP, spr, vsDispPos4[side][0] + (p->x << 4), vsDispPos4[side][1] + (p->y << 4),
                            p->z + 103, &env[side + 1]);
                }
            }

            break;
        }
    }
    useFont(&game_font);
    color(pFont->cols[COL_RED]);
    locate(-256, -3456);
    pstrZ("VS", PRIO_GD_VSCOUNT);
}
