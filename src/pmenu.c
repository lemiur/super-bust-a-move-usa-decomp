// pmenu.c -- the pause menu

#include "common.h"

static ttKSPRITE pmenuSpr;
static ttTIM2_ENV pmenuEnv;
static sceGsLoadImage pmenuLi[2];
static SEMI_TRANS_ENV pmenuSemiEnv;
static SPRITEu padIcon[3];
static SPRITEu tutoPkt[4];
static int pmenuFlag;
static int pmenuFlag2;
static ContinueShade fade;
static short fadeMode;
static short fadeValue;
static unsigned char sureFg;

/*
================
initPauseMenu
================
*/
void initPauseMenu(void)
{
    pmenuFlag = 2;
    pmenuFlag2 = 0;

    pmenuSpr.u0 = 0;
    pmenuSpr.v0 = 0;
    pmenuSpr.u1 = 3200;
    pmenuSpr.v1 = 2560;
    pmenuSpr.xSize = 3200;
    pmenuSpr.ySize = 2560;
    pmenuSpr.alpha = 128;
    pmenuSpr.prim = 64;

    fadeMode = 0;
    fadeValue = 128;

    sureFg = 0;
}

/*
================
dispPauseMenu

cause: 0 for the start button, 1 for a pad that was pulled out. That one has no menu.
================
*/
void dispPauseMenu(int cause)
{
    int prims = 0;

    switch (fadeMode) {
    case 0:
        fadeValue -= 4;
        if (fadeValue < 64) {
            fadeValue = 64;
            fadeMode = 1;
        }
        break;
    case 1:
        break;
    case 2:
        fadeValue += 4;
        if (fadeValue > 128) {
            fadeValue = 128;
            fadeMode = 3;
        }
        break;
    case 3:
        break;
    }
    fade.alpha = fadeValue;
    fade.prio = 2;
    dispContinueShade(&fade);

    if (fadeMode < 2) {
        prims += setDefaultEnv(shadeOTP);
        prims += setSemiTrans(shadeOTP, &pmenuSemiEnv, SEMI_CROSS);
        ttMakeTIM2Env(baseRc[Rom_rxrom_tim_pausepn0_tm2].w, &pmenuEnv);
        prims += ttPutKSprite(shadeOTP, &pmenuSpr, -(pmenuSpr.xSize / 2), -128 - pmenuSpr.ySize / 2,
                PRIO_NOWLOADING, &pmenuEnv);
        ttAdd2OTZ(shadeOTZP, PRIO_PAUSE_MENU, prims);

        if (cause == 0) {
            useFont(&game_font);
            color(pFont->cols[COL_BLUE]);
            locate(-640, -1024);
            pstrZ("PAUSE", PRIO_PAUSE_MENU_LETTER);

            useFont(&title_font);

            if (sureFg == 0) {
                if (pmenuFlag == 1) {
                    color(pFont->cols[COL_WHITE]);
                } else {
                    color(pFont->cols[COL_GREEN]);
                }
                locate(-1312, -192);
                pstrZ("RETURN TITLE", PRIO_PAUSE_MENU_LETTER);

                if (pmenuFlag == 2) {
                    color(pFont->cols[COL_WHITE]);
                } else {
                    color(pFont->cols[COL_GREEN]);
                }
                locate(-416, 640);
                pstrZ("EXIT", PRIO_PAUSE_MENU_LETTER);

                DispPadTutorial(shadeOTP, tutoPkt, 5, 392, 2880, 65281, 65283, 128);
            } else {
                color(pFont->cols[COL_GREEN]);
                locate(-1280, -544);
                pstrZ("RETURN TITLE", PRIO_PAUSE_MENU_LETTER);
                color(pFont->cols[COL_RED]);
                locate(-1376, -192);
                pstrZ("ARE#YOU#SURE?", PRIO_PAUSE_MENU_LETTER);
                color(pFont->cols[pmenuFlag2 == 0 ? COL_WHITE : COL_GREEN]);
                locate(-640, 384);
                pstrZ("YES", PRIO_PAUSE_MENU_LETTER);
                color(pFont->cols[pmenuFlag2 == 1 ? COL_WHITE : COL_GREEN]);
                pstrZ(" NO", PRIO_PAUSE_MENU_LETTER);

                DispPadTutorial(shadeOTP, tutoPkt, 6, 392, 2880, 65281, 65283, 128);
            }
        } else {
            useFont(&game_font);
            color(pFont->cols[COL_BLUE]);
            locate(-640, -288);
            pstrZ("PAUSE", PRIO_PAUSE_MENU_LETTER);
        }
    }
}

/*
================
pmenuTask
================
*/
void pmenuTask(int cause)
{
    long padj;
    int i;

    initPauseMenu();
    while (pmenuFlag) {
        if (cause == 0) {
            padj = inkeyP[pauseID]->just;

            if (PADpause & padj) {
                SE_ON(SE_DETERMINE);
                fadeMode = 2;
                for (i = 0; i < 10; i++) {
                    dispPauseMenu(cause);
                    ttDelayTask(1);
                }
                break;
            } else if (sureFg == 0) {
                if (padj & 0x1000) {
                    if (pmenuFlag == 2) {
                        SE_ON(SE_CURSOR);
                        pmenuFlag = 1;
                    }
                } else if (padj & 0x4000) {
                    if (pmenuFlag == 1) {
                        SE_ON(SE_CURSOR);
                        pmenuFlag = 2;
                    }
                } else if (PADdetermine & padj) {
                    switch (pmenuFlag) {
                    case 0:
                        break;
                    case 1:
                        SE_ON(SE_DETERMINE);
                        sureFg = 1;
                        pmenuFlag2 = 1;
                        break;
                    case 2:
                        SE_ON(SE_DETERMINE);
                        fadeMode = 2;
                        for (i = 0; i < 10; i++) {
                            dispPauseMenu(cause);
                            ttDelayTask(1);
                        }

                        pmenuFlag = 0;
                        break;
                    }
                } else if (PADcancel & padj) {
                    SE_ON(SE_CANCEL);
                    fadeMode = 2;
                    for (i = 0; i < 10; i++) {
                        dispPauseMenu(cause);
                        ttDelayTask(1);
                    }
                    break;
                }
            } else if (padj & 0x2000) {
                if (pmenuFlag2 == 0) {
                    SE_ON(SE_CURSOR);
                    pmenuFlag2 = 1;
                }
            } else if (padj & 0x8000) {
                if (pmenuFlag2 == 1) {
                    SE_ON(SE_CURSOR);
                    pmenuFlag2 = 0;
                }
            } else if (padj & 0x10) {
                SE_ON(SE_CANCEL);
                sureFg = 0;
            } else if (PADdetermine & padj) {
                switch (pmenuFlag2) {
                case 0:
                    SE_ON(SE_DETERMINE);
                    gameStatus.gameExitFg = 1;
                    pmenuFlag = 0;
                    for (i = 0; i < 20; i++) {
                        dispPauseMenu(cause);
                        ttDelayTask(1);
                    }
                    break;
                case 1:
                    SE_ON(SE_CANCEL);
                    sureFg = 0;
                    break;
                }
            }
        }
        dispPauseMenu(cause);
        ttDelayTask(1);
    }
    pauseRelease_fg = 1;
    pmenuFlag = 0;
}
