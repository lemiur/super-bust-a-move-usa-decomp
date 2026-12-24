// option.c -- the options, the rankings and the entry of a name

#include "common.h"

// The original's own names, from the debug info
enum {
    OPT_MENU_APPER, OPT_MENU_WAIT, OPT_MENU_DISAPPER, OPT_MENU_DISAPPER2, OPT_MENU_DISAPPER3, OPT_GAME_SETTING,
    OPT_CONT_SETTING, OPT_SCORE_RANKING, OPT_BTL_RESULT, OPT_SOUND_SETTING, OPT_SCREEN_ADJUST, OPT_MEM_CARD,
    OPT_NAME_ENTRY, OPT_SCORE_RANKING2, OPT_SCORE_RANKING3
};

enum {
    OPT_LETTER_NONE, OPT_LETTER_MENU, OPT_LETTER_GA_SE, OPT_LETTER_CO_SE, OPT_LETTER_SC_RA, OPT_LETTER_BA_RE,
    OPT_LETTER_SO_SE, OPT_LETTER_SC_AD, OPT_LETTER_ME_CA, OPT_LETTER_NA_EN, OPT_LETTER_SC_R2, OPT_LETTER_SC_R3
};

static char *optMes[7][2] = {
    { "GAME", "SETTING" },
    { "CONTROLLER", "SETTING" },
    { "SCORE", "RANKING" },
    { "BATTLE", "RESULT" },
    { "SOUND", "SETTING" },
    { "SCREEN", "ADJUST" },
    { "MEMORY", "CARD (PS2)" }
};
static const sXY optMesPos[7] = {
    { 40, -88 },
    { -24, -56 },
    { 24, -24 },
    { 40, 8 },
    { 40, 40 },
    { 32, 72 },
    { -24, 104 }
};
static const sXY optTutoPos[] = {
    { 80, 192 },
    { 80, 224 },
    { 80, 256 },
    { 80, 288 },
    { 80, 320 },
    { 84, 352 },
    { 96, 384 },
    { 136, 200 },
    { 136, 264 },
    { 32, 152 },
    { 48, 192 },
    { 48, 224 },
    { 48, 256 },
    { 48, 288 },
    { 56, 328 },
    { 56, 360 },
    { 32, 400 },
    { 344, 152 },
    { 360, 192 },
    { 360, 224 },
    { 360, 256 },
    { 360, 288 },
    { 368, 328 },
    { 368, 360 },
    { 344, 400 },
    { 344, 144 },
    { 344, 192 },
    { 316, 224 },
    { 344, 272 },
    { 316, 304 },
    { 344, 352 },
    { 344, 384 },
    { 316, 416 },
    { 152, 192 },
    { 152, 256 },
    { 152, 320 }
};
static char *optConMes[8] = { "SHOT", "LEFT", "RIGHT", "UP", "SIDE", "SMALL LEFT", "SMALL RIGHT", "VIBRATION" };
static const short optConMesPosX[8][2] = {
    { -288, 24 },
    { -272, 40 },
    { -272, 40 },
    { -272, 40 },
    { -272, 40 },
    { -264, 48 },
    { -264, 48 },
    { -288, 24 }
};
static const short optConMesPosYLimit[8][2] = {
    { -128, -128 },
    { -88, -64 },
    { -56, -32 },
    { -24 },
    { 8, 32 },
    { 48, 72 },
    { 80, 104 },
    { 120, 144 }
};
static const short optConPanelPosX[3][2] = {
    { -300, 12 },
    { -272, 40 },
    { -272, 40 }
};
static const short optConPanelPosY[3][9] = {
    { -72, -96, -96, -96, -96, -96, -96, -96, -96 },
    { 58, 58, 58, 58, 58, 32, 32, 32, 32 },
    { 88, 88, 88, 88, 88, 88, 62, 62, 62 }
};
static const int optMesEndPosX[7] = { -240, -240, -240, -240, -240, -236, -224 };
static const char fromSettingTbl[16] = { 5, 6, 7, 4, 12, 14, 15, 13, 2, 0, 3, 1, 8, 9, 10, 11 };
static const char toSettingTbl[16] = { 9, 11, 8, 10, 3, 0, 1, 2, 12, 13, 14, 15, 4, 7, 5, 6 };
static char toSettingPadTbl[7] = { 6, 0, 1, 4, 5, 2, 3 };
static char fromSettingPadTbl[7] = { 1, 2, 5, 6, 3, 4 };
static const sXY btnUVTbl[] = {
    { 0, 0 },
    { 24, 0 },
    { 72, 0 },
    { 48, 0 },
    { 0, 51 },
    { 25, 51 },
    { 75, 51 },
    { 50, 51 },
    { 0, 32 },
    { 32, 32 },
    { 64, 32 },
    { 96, 32 },
    { 103, 0 },
    { 48, 21 },
    { 91, 0 }
};
static const sXY btnWHTbl[] = {
    { 19, 19 },
    { 19, 19 },
    { 19, 19 },
    { 19, 19 },
    { 25, 25 },
    { 25, 25 },
    { 25, 25 },
    { 25, 25 },
    { 32, 19 },
    { 32, 19 },
    { 32, 19 },
    { 32, 19 },
    { 23, 23 },
    { 23, 11 },
    { 11, 23 }
};
static const int charIconTbl[] = { 30, 26, 22, 21, 24, 25, 23, 27, 28, 29 };
static char *rankNum[] = { "1st", "2nd", "3rd", "4th", "5th" };
static char *resultFactor[] = {
    "MOG", "CATCH", "PINKY", "PUKADON", "MISS T", "MR.@", "WOLO", "TOM&YAM", "FUNGILA", "KATZE", "NORMAL",
    "EXPERT", "CHAIN", "REACTION"
};
static char *voiceTestName[] = {
    "MOG VOICE", "PINKY VOICE", "MR.@ VOICE", "PUKADON VOICE", "TOM VOICE", "CATCH VOICE", "WOLO VOICE",
    "MISS T VOICE", "FUNGILA VOICE", "KATZE VOICE", "YAM VOICE", "MOG SE", "PINKY SE", "MR.@ SE", "PUKADON SE",
    "TOM SE", "CATCH SE", "WOLO SE", "MISS T SE", "FUNGILA SE", "KATZE SE"
};
static const char nameEntryTable[][3] = {
    "A",
    "B",
    "C",
    "D",
    "E",
    "F",
    "G",
    "H",
    "I",
    "J",
    "K",
    "L",
    "M",
    "N",
    "O",
    "P",
    "Q",
    "R",
    "S",
    "T",
    "U",
    "V",
    "W",
    "X",
    "Y",
    "Z",
    "0",
    "1",
    "2",
    "3",
    "4",
    "5",
    "6",
    "7",
    "8",
    "9",
    ".",
    " ",
    "-",
    "!",
    "?",
    "&",
    "@",
    "%",
    "OK"
};
static const int CharChgTbl[] = {
    PLK_FUNGILA, PLK_MISST, PLK_MR_A, PLK_KATZE, PLK_MOG, PLK_PUKADON, PLK_CATCH_KUN, PLK_PINKY, PLK_WOLO, PLK_TOMYUM
};
short optStatus;
short optMode;
short optBgDisp;
short optLetterDisp;
static char posStr[5];
static sceGsLoadImage li[14];
static sceGsLoadImage subli[20];
static ttTIM2_ENV env[10];
static ttTIM2_ENV subenv[10];
static ttKSPRITE bg00[34];
static ttKSPRITE frm01;
static ttKSPRITE frm02;
static ttKSPRITE frm03;
static ttKSPRITE frm04[4];
static ttKSPRITE bub05;
static ttKRSPRITE leaf06;
static ttKSPRITE sub[51];
static SEMI_TRANS_ENV semi_env01;
static SPRITEu bubIcon;
static SPRITEu charIcon[5];
static SPRITEu padIcon[14];
static SPRITEu letter[20];
static SPRITEu tuto[2][3];
static SPRITEu tutoIcon[3];
static sXY subPos[2];
static int temp_sound_alloc_p;
static RomCtrl *cvRc[1];
static int cvType[2];
static int cv_r_code[2];
int optBgmStartFlag;

/*
================
dispBubIcon
================
*/
int dispBubIcon(ttOT *otp, SPRITEu *sp, int bx, int by, int z, int a, int xSize, int ySize)
{
    by /= 2;
    ySize /= 2;

    SetTexture(otp, &cmTexEnv[Rom_selcrom____md_tim_mdsebub0_tm2], z, 0);

    *(long *) &sp->gt0 = 0x6400000000008001L;
    ((long *) &sp->gt0)[1] = 0x535310;

    *(long *) &sp->prim = 342;
    *(long *) &sp->rgbaq0 = ((long) a << 24) | 0x808080;
    *(long *) &sp->uv0 = 0;
    *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) + ((bx - xSize / 2) << 4))
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) + ((by - ySize / 2) << 4)) << 16) | ((long) z << 32);
    *(long *) &sp->uv1 = 0x4000400;
    *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + ((xSize / 2 + bx) << 4))
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) + ((ySize / 2 + by) << 4)) << 16) | ((long) z << 32);
    OT_REF(otp, sp, 4);

    return 1;
}

/*
================
dispButtonIconCC
================
*/
int dispButtonIconCC(ttOT *otp, SPRITEu *sp, int x, int y, int z, int a, int button)
{
    return dispButtonIcon(otp, sp, x - btnWHTbl[button].x / 2, y - btnWHTbl[button].y / 2, z, a,
            button);
}

/*
================
dispButtonIcon
================
*/
int dispButtonIcon(ttOT *otp, SPRITEu *sp, int xPos, int yPos, int z, int a, int button)
{
    yPos /= 2;

    SetTexture(otp, &mdTexEnv[Rom_selmrom_tim_mdsebtn0_tm2], z, 0);

    *(long *) &sp->gt0 = 0x6400000000008001L;
    ((long *) &sp->gt0)[1] = 0x535310;

    *(long *) &sp->prim = 342;
    *(long *) &sp->rgbaq0 = ((long) a << 24) | 0x808080;
    *(long *) &sp->uv0 = (btnUVTbl[button].x << 4) | ((long) (btnUVTbl[button].y << 4) << 16);

    *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) + (xPos << 4) + 8)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) + (yPos << 4) + 4) << 16) | ((long) z << 32);
    *(long *) &sp->uv1 = ((btnUVTbl[button].x + btnWHTbl[button].x) << 4)
            | ((long) ((btnUVTbl[button].y + btnWHTbl[button].y) << 4) << 16);

    *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + ((btnWHTbl[button].x + xPos) << 4) + 8)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) + (((btnWHTbl[button].y / 2) + yPos) << 4) + 4) << 16)
            | ((long) z << 32);

    OT_REF(otp, sp, 4);

    return 1;
}

/*
================
dispCharIcon
================
*/
int dispCharIcon(ttOT *otp, SPRITEu *sp, int xPos, int yPos, int z, int a, int charNo)
{
    yPos /= 2;

    SetTexture(otp, &pcTexEnv[charIconTbl[charNo]], z, 0);

    *(long *) &sp->gt0 = 0x6400000000008001L;
    ((long *) &sp->gt0)[1] = 0x535310;

    *(long *) &sp->prim = 342;
    *(long *) &sp->rgbaq0 = ((long) a << 24) | 0x808080;
    *(long *) &sp->uv0 = 0;
    *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) + (xPos << 4))
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) + (yPos << 4)) << 16) | ((long) z << 32);
    *(long *) &sp->uv1 = 0x2000200;
    *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + ((xPos + 32) << 4))
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) + ((yPos + 16) << 4)) << 16) | ((long) z << 32);

    OT_REF(otp, sp, 4);

    return 1;
}

/*
================
padConnectCheck

Whether a pad is plugged in.
================
*/
int padConnectCheck(CONTROLLER *pCont)
{
    if (pCont->connectStatus == CCS_CONNECT) {
        return 1;
    }
    return 0;
}

/*
================
optBgmStartTask

A task, because loading the music takes a while.
================
*/
void optBgmStartTask(int bgmNo)
{
    optBgmStartFlag = 1;
    transDelayFunc = NULL;
    startBgm(bgmNo);
    transDelayFunc = nowLoading;
    ttDelayTask(5);
    optBgmStartFlag = 0;
}

/*
================
optBgmStopTask
================
*/
void optBgmStopTask(int bgmNo)
{
    optBgmStartFlag = 1;
    stopBgm(bgmNo);
    ttDelayTask(5);
    optBgmStartFlag = 0;
}

/*
================
optBgmStart2Task
================
*/
void optBgmStart2Task(int bgmNo2)
{
    int stopBgmNo = bgmNo2 & 0xFFFF;
    int startBgmNo = (bgmNo2 >> 16) & 0xFFFF;

    optBgmStartFlag = 1;
    stopBgm(stopBgmNo);
    ttDelayTask(5);

    transDelayFunc = NULL;
    startBgm(startBgmNo);
    transDelayFunc = nowLoading;
    ttDelayTask(5);
    optBgmStartFlag = 0;
}

/*
================
optCvStartTask
================
*/
void optCvStartTask(int code)
{
    int temp_sound_alloc_p = sound_alloc_p;

    sound_alloc_p = 0x1A0000;

    optBgmStartFlag = 1;
    transDelayFunc = NULL;
    loadCharSE(cvType, 0, cvRc, cv_r_code);
    transDelayFunc = nowLoading;
    sound_alloc_p = temp_sound_alloc_p;
    se_on(0, code + 1, 0, &sound[VAB_CHAR], code + 84);
    optBgmStartFlag = 0;
}

/*
================
getGameMode

Which of the rankings belongs to the last game.
================
*/
int getGameMode(void)
{
    int ret;

    if (gameStatus.mode == HITORI_DE_PUZZLE) {
        if (gameStatus.submode == SM_NORMAL) {
            if (gameStatus.umode == UM_NORMAL) {
                return 0;
            } else {
                return 2;
            }
        } else if (gameStatus.umode == UM_NORMAL) {
            return 1;
        } else {
            return 3;
        }
    } else if (gameStatus.submode == SM_NORMAL) {
        if (gameStatus.umode == UM_NORMAL) {
            return 4;
        } else {
            return 6;
        }
    } else if (gameStatus.umode == UM_NORMAL) {
        return 5;
    } else {
        return 7;
    }
    return ret;
}

/*
================
getRankingData

The table of that ranking.
================
*/
RegistedScore *getRankingData(int flag)
{
    int mode;
    RegistedScore *ret;

    if (flag) {
        mode = flag - 1;
    } else {
        mode = getGameMode();
    }
    switch (mode) {
    case 0:
        ret = gameConfig.hs_HITORI_DE_normal[0];
        break;
    case 1:
        ret = gameConfig.hs_HITORI_DE_classic[0];
        break;
    case 2:
        ret = gameConfig.hs_HITORI_DE_normal[1];
        break;
    case 3:
        ret = gameConfig.hs_HITORI_DE_classic[1];
        break;
    case 4:
        ret = gameConfig.hs_CPU_TAISEN_normal[0];
        break;
    case 5:
        ret = gameConfig.hs_CPU_TAISEN_expert[0];
        break;
    case 6:
        ret = gameConfig.hs_CPU_TAISEN_normal[1];
        break;
    case 7:
        ret = gameConfig.hs_CPU_TAISEN_expert[1];
        break;
    }
    return ret;
}

/*
================
getScore
================
*/
int getScore(void)
{
    return pl[0].score * 10 + (pl[0].continueCount < 10 ? pl[0].continueCount : 9);
}

/*
================
getRanking

The place of the last score among the best five, or 5.
================
*/
int getRanking(void)
{
    int i;
    RegistedScore *scoreData = getRankingData(0);

    if (!getScore()) {
        return 5;
    }
    for (i = 0; i < 5; i++) {
        if (getScore() >= scoreData[i].score) {
            break;
        }
    }
    return i;
}

/*
================
nameChk

Returns 1 for a name that isn't accepted.
================
*/
int nameChk(char *chk)
{
    char str[4];

    str[0] = chk[2];
    str[1] = chk[4];
    str[2] = chk[6];
    str[3] = '\0';
    if (!strcmp(str, "KKK")) {
        return 1;
    }
    if (!strcmp(str, "SEX")) {
        return 1;
    }
    return 0;
}

/*
================
optCtrlTask

All screens of the options. optMode says which one, clock how far it has come in or gone out.
================
*/
void optCtrlTask(int flag)
{
    // RULE-EXCEPTION: R35, some loops here stand on one line with the loop around them, because the original has the
    // nop that the
    // compiler puts before such a loop. And an `else { if ... }` stays where `else if` would give the r of SE_ON
    // another place on the stack
    int mcardFlag;
    int rankCount;
    int timer;
    int clock;
    int i;
    int j;
    int k;
    int prims;
    int sel;
    int subSel[2];
    int oldSel[2];
    int rasX;    // unused in the original as well
    int rasY;    // unused in the original as well
    int bgOffsetX;
    int bgOffsetY;
    int f02Y;
    int f03Y;
    int l05Y;
    int bubX;
    int bubY;
    int bubA;
    int bubSize;
    int leafDeg;
    int nameNumber;
    int optMesCurPosX[7];
    int bank_loaded;
    int bank;
    int soundTestCount;
    static int playBgmFlag;
    static int playBgmCode;
    sXY pos;
    sXY namePos;
    signed char subSel0[16];
    signed char subSel0Limit[16];
    EFFECT *pEffect;
    char entName[8];
    RegistedScore *rankData;
    int rankY[6];
    int curRankY[6];
    int myRank;
    int gameMode;    // unused in the original as well
    u_char keyRepeatCountU;
    u_char keyRepeatCountD;
    u_char keyRepeatCountL;
    u_char keyRepeatCountR;
    u_char keyRepeatOnU;
    u_char keyRepeatOnD;
    u_char keyRepeatOnL;
    u_char keyRepeatOnR;

    nameNumber = 0;

    soundTestCount = 0;

    rankData = NULL;

    pos.x = 240;
    pos.y = -176;
    clock = 0;
    sel = 0;
    bgOffsetX = bgOffsetY = 0;
    f02Y = -224;
    f03Y = 272;
    timer = 0;

    for (i = 0; i < 2; i++) {
        subSel[i] = 0;
    }
    for (i = 0; i < 16; i++) {
        subSel0[i] = 0;
        subSel0Limit[i] = 0;
    }

    if (flag) {
        if (flag >= 2) {
            myRank = 6;
            rankCount = flag != 2 ? 4 : 0;
            rankData = getRankingData(rankCount + 1);
        } else {
            myRank = getRanking();
            rankData = getRankingData(0);
        }
        f02Y = -160;
        f03Y = 204;
        l05Y = 94;
        bubX = 240;
        bubY = -176;
        bubA = 128;
        bubSize = 64;
        namePos.y = 0;
        namePos.x = 0;
        nameNumber = 0;

        if (myRank <= 4) {
            optMode = OPT_NAME_ENTRY;
            keyRepeatCountU = 0;
            keyRepeatCountD = 0;
            keyRepeatCountL = 0;
            keyRepeatCountR = 0;
            keyRepeatOnU = 0;
            keyRepeatOnD = 0;
            keyRepeatOnL = 0;
            keyRepeatOnR = 0;
            optBgDisp = 1;
            optLetterDisp = OPT_LETTER_NA_EN;

            for (i = 3; i >= myRank; i--) {
                rankData[i + 1] = rankData[i];
            }

            rankData[myRank].score = getScore();
            rankData[myRank].kind = pl[0].type;

            for (i = 0; i < 44; i++) {
                sub[i].xSize = 640;
                sub[i].ySize = 640;
                sub[i].u0 = 1280;
                sub[i].v0 = 0;
                sub[i].u1 = 1920;
                sub[i].v1 = 640;
                sub[i].prim = 64;
                sub[i].alpha = 128;
            }

            sub[44].xSize = 1024;
            sub[44].ySize = 640;
            sub[44].u0 = 896;
            sub[44].v0 = 640;
            sub[44].u1 = 1920;
            sub[44].v1 = 1280;
            sub[44].prim = 64;
            sub[44].alpha = 128;

            sub[45].xSize = 1024;
            sub[45].ySize = 640;
            sub[45].u0 = 0;
            sub[45].v0 = 0;
            sub[45].u1 = 1024;
            sub[45].v1 = 640;
            sub[45].prim = 64;
            sub[45].alpha = 128;

            sub[46].xSize = 256;
            sub[46].ySize = 640;
            sub[46].u0 = 1024;
            sub[46].v0 = 0;
            sub[46].u1 = 1280;
            sub[46].v1 = 640;
            sub[46].prim = 64;
            sub[46].alpha = 128;

            sub[47] = sub[46];
            sub[48] = sub[47];

            sub[49].xSize = 512;
            sub[49].ySize = 256;
            sub[49].u0 = 0;
            sub[49].v0 = 640;
            sub[49].u1 = 512;
            sub[49].v1 = 896;
            sub[49].prim = 64;
            sub[49].alpha = 128;

            sub[50] = sub[49];

            entName[0] = '\0';
            entName[2] = ' ';
            entName[3] = '\0';
            entName[4] = ' ';
            entName[5] = '\0';
            entName[6] = ' ';
            entName[7] = '\0';

            optLetterDisp = OPT_LETTER_NA_EN;
        } else {
            if (flag >= 2) {
                optMode = OPT_SCORE_RANKING3;
            } else {
                optMode = OPT_SCORE_RANKING2;
            }
            clock = 0;
        }
    } else {
        optMode = OPT_MENU_APPER;

        optBgDisp = 0;
        optLetterDisp = OPT_LETTER_NONE;
    }

    tutoID[1] = -1;
    tutoID[0] = -1;

    for (i = 0; i < 34; i++) {
        bg00[i].xSize = 10240;
        bg00[i].ySize = 512;
        bg00[i].u0 = 0;
        bg00[i].v0 = 0;
        bg00[i].u1 = 10240;
        bg00[i].v1 = 512;
        bg00[i].prim = 0;
        bg00[i].alpha = 128;
    }

    frm01.xSize = 10240;
    frm01.ySize = 8192;
    frm01.u0 = 0;
    frm01.v0 = 0;
    frm01.u1 = 10240;
    frm01.v1 = 8192;
    frm01.prim = 64;
    frm01.alpha = 128;

    frm02.xSize = 10240;
    frm02.ySize = 2048;
    frm02.u0 = 0;
    frm02.v0 = 0;
    frm02.u1 = 10240;
    frm02.v1 = 2048;
    frm02.prim = 64;
    frm02.alpha = 128;

    frm03.xSize = 10240;
    frm03.ySize = 1152;
    frm03.u0 = 0;
    frm03.v0 = 0;
    frm03.u1 = 10240;
    frm03.v1 = 1152;
    frm03.prim = 64;
    frm03.alpha = 128;

    for (i = 0; i < 4; i++) {
        frm04[i].xSize = 5120;
        frm04[i].ySize = 4096;
        frm04[i].u0 = 0;
        frm04[i].v0 = 0;
        frm04[i].u1 = 5120;
        frm04[i].v1 = 4096;
        frm04[i].prim = 64;
        frm04[i].alpha = 128;
    }

    bub05.xSize = 1536;
    bub05.ySize = 1536;
    bub05.u0 = 0;
    bub05.v0 = 0;
    bub05.u1 = 1536;
    bub05.v1 = 1536;
    bub05.prim = 64;
    bub05.alpha = 128;

    leaf06.xSize = 512;
    leaf06.ySize = 512;
    leaf06.u0 = 0;
    leaf06.v0 = 0;
    leaf06.u1 = 512;
    leaf06.v1 = 512;
    leaf06.prim = 64;
    leaf06.alpha = 128;
    leafDeg = 0;

    for (i = 0; i < 7; i++) {
        optMesCurPosX[i] = optMesPos[i].x;
    }
    while (optStatus != 4) {
        int qsel = sel;

        setDefaultEnv(mainOTP);
        setDefaultEnv(shadeOTP);
        ttAdd2OTZ(shadeOTZP, PRIO_TITLE_BG, 1);

        switch (optMode) {
        case OPT_MENU_APPER:
            switch (clock) {
            case 0:
                pEffect = startEffect(56, &pos);
                setEffectZ(pEffect, PRIO_OPTION_RING0);
                break;
            case 5:
                pEffect = startEffect(61, &pos);
                setEffectZ(pEffect, PRIO_OPTION_RING1);
                break;
            case 10:
                pEffect = startEffect(57, &pos);
                setEffectZ(pEffect, PRIO_OPTION_RING2);
                break;
            case 15:
                pEffect = startEffect(59, &pos);
                setEffectZ(pEffect, PRIO_OPTION_RING3);
                break;
            case 20:
                pEffect = startEffect(58, &pos);
                setEffectZ(pEffect, PRIO_OPTION_RING4);
                break;
            case 25:
                pEffect = startEffect(60, &pos);
                setEffectZ(pEffect, PRIO_OPTION_RING5);
                break;
            }
            if (clock == 39) {
                optStatus = 1;
                optBgDisp = 1;
            }

            if (clock == 89) {
                optLetterDisp = OPT_LETTER_MENU;
            }

            if (clock == 96) {
                optMode = OPT_MENU_WAIT;
            }

            if (clock < 4) {
                bubX = 240;
                bubY = -176;
                bubA = clock * 16;
                bubSize = 64;
            } else if (clock < 8) {
                bubX = 240;
                bubY = -176;
                bubA = (clock - 4) * 16;
                bubSize = (clock - 4) * 8 + 64;
            } else if (clock < 12) {
                bubX = 240;
                bubY = -176;
                bubA = 128;
                bubSize = (12 - clock) * 8 + 64;
            } else {
                bubX = 240;
                bubY = -176;
                bubA = 128;
                bubSize = 64;
            }

            if (clock >= 80 && clock <= 96) {
                f02Y = (clock - 80) * 4 - 224;
                f03Y = 268 - (clock - 80) * 4;
                l05Y = (clock - 80) * 4 + 30;
                frm04[0].alpha = frm04[1].alpha = frm04[2].alpha = frm04[3].alpha = (clock - 80) * 8;
            }

            clock++;
            break;
        case OPT_MENU_WAIT:
            bubX = 240;
            bubY = -176;
            bubA = 128;
            bubSize = 64;

            if (inkeyP[0]->just & PADdetermine) {
                SE_ON(SE_DETERMINE);
                switch (sel) {
                case 0:
                    optLetterDisp = OPT_LETTER_GA_SE;
                    optMode = OPT_GAME_SETTING;
                    clock = 0;
                    break;
                case 1:
                    optLetterDisp = OPT_LETTER_CO_SE;
                    optMode = OPT_CONT_SETTING;
                    clock = 0;
                    break;
                case 2:
                    optLetterDisp = OPT_LETTER_SC_RA;
                    optMode = OPT_SCORE_RANKING;
                    clock = 0;
                    break;
                case 3:
                    optLetterDisp = OPT_LETTER_BA_RE;
                    optMode = OPT_BTL_RESULT;
                    clock = 0;
                    break;
                case 4:
                    optLetterDisp = OPT_LETTER_SO_SE;
                    optMode = OPT_SOUND_SETTING;
                    clock = 0;
                    break;
                case 5:
                    optBgDisp = 2;
                    bgOffsetX = bgOffsetY = 0;
                    optLetterDisp = OPT_LETTER_SC_AD;
                    optMode = OPT_SCREEN_ADJUST;
                    clock = 0;
                    break;
                case 6:
                    optLetterDisp = OPT_LETTER_ME_CA;
                    optMode = OPT_MEM_CARD;
                    clock = 0;
                    break;
                case 7:
                    affectGameConfig(&gameConfig);
                    optStatus = 2;
                    optMode = OPT_MENU_DISAPPER;
                    clock = 0;
                    break;
                }
            } else if (inkeyP[0]->just & PADcancel) {
                SE_ON(SE_CANCEL);

                affectGameConfig(&gameConfig);
                optMode = OPT_MENU_DISAPPER;
                optStatus = 2;
                clock = 0;
            } else if (inkeyP[0]->just & 0x1000) {
                if (sel) {
                    sel--;
                } else {
                    // nothing under this test in the release
                }
            } else if ((inkeyP[0]->just & 0x4000) && sel != 7) {
                sel++;
            } else {
                // nothing under this test in the release
            }
            if (sel != qsel) {
                SE_ON(SE_CURSOR);
            }
            break;
        case OPT_GAME_SETTING:
            if (clock == 0) {
                subSel[0] = 0;

                subSel0[0] = gameConfig.vsRoundNum - 1;

                subSel0Limit[0] = 4;

                subSel0[1] = gameConfig.withGuideLine;

                subSel0Limit[1] = 2;
            }

            if (clock <= 10) {
                clock++;
            } else if (clock >= 20) {
                if (clock == 30) {
                    optLetterDisp = OPT_LETTER_MENU;
                    optMode = OPT_MENU_WAIT;
                }
                clock++;
            } else {
                if ((inkeyP[0]->just & PADdetermine) && subSel[0] == 2) {
                    gameConfig.vsRoundNum = subSel0[0] + 1;

                    gameConfig.withGuideLine = subSel0[1];

                    SE_ON(SE_DETERMINE);
                    clock = 20;
                } else if (inkeyP[0]->just & PADcancel) {
                    SE_ON(SE_CANCEL);
                    clock = 20;
                } else if ((inkeyP[0]->just & 0x1000) && subSel[0] - 1 >= 0) {
                    subSel[0]--;
                    SE_ON(SE_CURSOR);
                } else if ((inkeyP[0]->just & 0x4000) && subSel[0] + 1 < 3) {
                    subSel[0]++;
                    SE_ON(SE_CURSOR);
                } else if (subSel[0] < 2) {
                    if ((inkeyP[0]->just & 0x8000) && subSel0[subSel[0]] - 1 >= 0) {
                        subSel0[subSel[0]]--;
                        SE_ON(SE_CURSOR);
                    } else if ((inkeyP[0]->just & 0x2000)
                            && subSel0[subSel[0]] + 1 < subSel0Limit[subSel[0]]) {
                        subSel0[subSel[0]]++;
                        SE_ON(SE_CURSOR);
                    }
                }
            }
            break;
        case OPT_CONT_SETTING:
            if (clock == 0) {
                subSel[0] = 0;
                subSel[1] = 0;

                for (i = 0; i < 2; i++) {
                    for (j = 0; j < 7; j++) {
                        subSel0[i * 8 + j] = toSettingTbl[gameConfig.keySetting[i][toSettingPadTbl[j]]];

                        subSel0Limit[i * 8 + j] = 12;
                    }

                    oldSel[i] = subSel0[i * 8];

                    subSel0[i * 8 + 7] = gameConfig.withVibration[i];

                    subSel0Limit[i * 8 + 7] = 2;
                }

                for (i = 0; i < 2; i++) {
                    sub[i * 5].xSize = 4992;
                    sub[i * 5].ySize = 6016;
                    sub[i * 5].u0 = 0;
                    sub[i * 5].v0 = 0;
                    sub[i * 5].u1 = 4992;
                    sub[i * 5].v1 = 6016;
                    sub[i * 5].prim = 64;
                    sub[i * 5].alpha = 128;

                    sub[i * 5 + 1].xSize = 4608;
                    sub[i * 5 + 1].ySize = 3328;
                    sub[i * 5 + 1].u0 = 0;
                    sub[i * 5 + 1].v0 = 0;
                    sub[i * 5 + 1].u1 = 4608;
                    sub[i * 5 + 1].v1 = 3328;
                    sub[i * 5 + 1].prim = 64;
                    sub[i * 5 + 1].alpha = 128;

                    sub[i * 5 + 2].xSize = 3968;
                    sub[i * 5 + 2].ySize = 480;
                    sub[i * 5 + 2].u0 = 0;
                    sub[i * 5 + 2].v0 = 0;
                    sub[i * 5 + 2].u1 = 3968;
                    sub[i * 5 + 2].v1 = 480;
                    sub[i * 5 + 2].prim = 64;
                    sub[i * 5 + 2].alpha = 128;

                    sub[i * 5 + 3].xSize = 3968;
                    sub[i * 5 + 3].ySize = 768;
                    sub[i * 5 + 3].u0 = 0;
                    sub[i * 5 + 3].v0 = 0;
                    sub[i * 5 + 3].u1 = 3968;
                    sub[i * 5 + 3].v1 = 768;
                    sub[i * 5 + 3].prim = 64;
                    sub[i * 5 + 3].alpha = 128;

                    sub[i * 5 + 4].xSize = 1664;
                    sub[i * 5 + 4].ySize = 256;
                    sub[i * 5 + 4].u0 = 0;
                    sub[i * 5 + 4].v0 = i ? 256 : 0;
                    sub[i * 5 + 4].u1 = 1664;
                    sub[i * 5 + 4].v1 = i == 0 ? 256 : 512;
                    sub[i * 5 + 4].prim = 64;
                    sub[i * 5 + 4].alpha = 128;
                }
            }

            if (clock <= 10) {
                f02Y = -160 - clock * 48 / 10;
                l05Y = 94 - clock * 48 / 10;
                bubY = -176 - clock * 48 / 10;

                f03Y = clock * 24 / 10 + 204;

                for (i = 0; i < 2; i++) for (j = 0; j < 5; j++) {
                        sub[i * 5 + j].alpha = clock * 128 / 10;
                    }
                for (i = 0; i < 4; i++) {
                    frm04[i].alpha = 128 - clock * 128 / 10;
                }
                clock++;
            } else if (clock >= 20) {
                f02Y = -160 - (30 - clock) * 48 / 10;
                l05Y = 94 - (30 - clock) * 48 / 10;
                bubY = -176 - (30 - clock) * 48 / 10;

                f03Y = (30 - clock) * 24 / 10 + 204;

                for (i = 0; i < 2; i++) for (j = 0; j < 5; j++) {
                        sub[i * 5 + j].alpha = (30 - clock) * 128 / 10;
                    }
                for (i = 0; i < 4; i++) {
                    frm04[i].alpha = 128 - (30 - clock) * 128 / 10;
                }
                if (clock == 30) {
                    optLetterDisp = OPT_LETTER_MENU;
                    optMode = OPT_MENU_WAIT;
                }
                clock++;
            } else {
                for (i = 0; i < 2; i++) {
                    if ((inkeyP[i]->just & PADdetermine) && subSel[i] == 8) {
                        SE_ON(SE_DETERMINE);

                        for (k = 0; k < 2; k++) {
                            for (j = 0; j < 7; j++) {
                                gameConfig.keySetting[k][j] = fromSettingTbl[subSel0[k * 8 + fromSettingPadTbl[j]]];
                            }

                            gameConfig.withVibration[k] = subSel0[k * 8 + 7];
                        }
                        clock = 20;
                        break;
                    } else if (inkeyP[i]->just & PADcancel) {
                        tutoID[1] = -1;
                        SE_ON(SE_CANCEL);
                        clock = 20;
                        break;
                    } else {
                        if ((inkeyP[i]->just & 0x1000) && subSel[i] - 1 >= 0) {
                            subSel[i]--;
                            if (subSel[i] + 1 < 7) {
                                for (k = 0; k < 7; k++) {
                                    if (k == subSel[i] + 1) {
                                        continue;
                                    }
                                    if (subSel0[i * 8 + k] == subSel0[i * 8 + subSel[i] + 1]) {
                                        subSel0[i * 8 + k] = oldSel[i];
                                        break;
                                    }
                                }
                            }

                            oldSel[i] = subSel0[i * 8 + subSel[i]];
                            SE_ON(SE_CURSOR);
                            continue;
                        }
                        if ((inkeyP[i]->just & 0x4000) && subSel[i] + 1 <= 8) {
                            subSel[i]++;
                            if (subSel[i] - 1 < 7) {
                                for (k = 0; k < 7; k++) {
                                    if (k == subSel[i] - 1) {
                                        continue;
                                    }
                                    if (subSel0[i * 8 + k] == subSel0[i * 8 + subSel[i] - 1]) {
                                        subSel0[i * 8 + k] = oldSel[i];
                                        break;
                                    }
                                }
                            }

                            oldSel[i] = subSel0[i * 8 + subSel[i]];
                            SE_ON(SE_CURSOR);
                            continue;
                        }
                        if (subSel[i] < 8) {
                            if ((inkeyP[i]->just & 0x8000) && subSel0[i * 8 + subSel[i]] - 1 >= 0) {
                                subSel0[i * 8 + subSel[i]]--;
                                SE_ON(SE_CURSOR);
                            } else if ((inkeyP[i]->just & 0x2000)
                                    && subSel0[i * 8 + subSel[i]] + 1 < subSel0Limit[subSel[i]]) {
                                subSel0[i * 8 + subSel[i]]++;
                                SE_ON(SE_CURSOR);
                            }
                        }
                    }
                }
            }
            prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_opcontw0_tm2,
                    titleRc[Rom_titlerom_tim_opcontw0_tm2].w, subli);
            ttMakeTIM2Env(titleRc[Rom_titlerom_tim_opcontw0_tm2].w, subenv);
            subenv[0].info.tex01e1.TFX = 0;
            subenv[0].info.tex01.TFX = 0;
            prims += ttPutKSprite2(shadeOTP, sub, -4992, -2688, PRIO_TITLE_LOGO, subenv, 0);
            prims += ttPutKSprite2(shadeOTP, &sub[5], 0, -2688, PRIO_TITLE_LOGO, subenv, 1);
            ttAdd2OTZ(shadeOTZP, PRIO_TITLE_LOGO, prims);

            if (padConnectCheck(inkeyP[0]) || padConnectCheck(inkeyP[1])) {
                prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_opcontw1_tm2,
                        titleRc[Rom_titlerom_tim_opcontw1_tm2].w, &subli[2]);
                ttMakeTIM2Env(titleRc[Rom_titlerom_tim_opcontw1_tm2].w, &subenv[1]);
                subenv[1].info.tex01e1.TFX = 0;
                subenv[1].info.tex01.TFX = 0;
                if (padConnectCheck(inkeyP[0])) {
                    prims += ttPutKSprite(shadeOTP, &sub[1], -4800, optConPanelPosY[0][subSel[0]] << 4, PRIO_TITLE_BR,
                            &subenv[1]);
                }
                if (padConnectCheck(inkeyP[1])) {
                    prims += ttPutKSprite(shadeOTP, &sub[6], 192, optConPanelPosY[0][subSel[1]] << 4, PRIO_TITLE_BR,
                            &subenv[1]);
                }
                ttAdd2OTZ(shadeOTZP, PRIO_TITLE_BR, prims);

                if (subSel[0] == 5) {
                    sub[2].v1 = 896;
                    sub[2].ySize = 896;
                } else {
                    sub[2].v1 = 480;
                    sub[2].ySize = 480;
                }
                if (subSel[1] == 5) {
                    sub[7].v1 = 896;
                    sub[7].ySize = 896;
                } else {
                    sub[7].v1 = 480;
                    sub[7].ySize = 480;
                }
                prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_opcontw2_tm2,
                        titleRc[Rom_titlerom_tim_opcontw2_tm2].w, &subli[4]);
                ttMakeTIM2Env(titleRc[Rom_titlerom_tim_opcontw2_tm2].w, &subenv[2]);
                subenv[2].info.tex01e1.TFX = 0;
                subenv[2].info.tex01.TFX = 0;
                if (padConnectCheck(inkeyP[0])) {
                    prims += ttPutKSprite(shadeOTP, &sub[2], -4352, optConPanelPosY[1][subSel[0]] << 4,
                            PRIO_TITLE_PANEL1S, &subenv[2]);
                }
                if (padConnectCheck(inkeyP[1])) {
                    prims += ttPutKSprite(shadeOTP, &sub[7], 640, optConPanelPosY[1][subSel[1]] << 4,
                            PRIO_TITLE_PANEL1S, &subenv[2]);
                }
                ttAdd2OTZ(shadeOTZP, PRIO_TITLE_PANEL1S, prims);

                prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_opcontw3_tm2,
                        titleRc[Rom_titlerom_tim_opcontw3_tm2].w, &subli[6]);
                ttMakeTIM2Env(titleRc[Rom_titlerom_tim_opcontw3_tm2].w, &subenv[3]);
                subenv[3].info.tex01e1.TFX = 0;
                subenv[3].info.tex01.TFX = 0;
                if (padConnectCheck(inkeyP[0])) {
                    prims += ttPutKSprite(shadeOTP, &sub[3], -4352, optConPanelPosY[2][subSel[0]] << 4,
                            PRIO_TITLE_PANEL1, &subenv[3]);
                }
                if (padConnectCheck(inkeyP[1])) {
                    prims += ttPutKSprite(shadeOTP, &sub[8], 640, optConPanelPosY[2][subSel[1]] << 4, PRIO_TITLE_PANEL1,
                            &subenv[3]);
                }
                ttAdd2OTZ(shadeOTZP, PRIO_TITLE_PANEL1, prims);
            }

            prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_opcontm0_tm2,
                    titleRc[Rom_titlerom_tim_opcontm0_tm2].w, &subli[8]);
            ttMakeTIM2Env(titleRc[Rom_titlerom_tim_opcontm0_tm2].w, &subenv[4]);
            subenv[4].info.tex01e1.TFX = 0;
            subenv[4].info.tex01.TFX = 0;
            prims += ttPutKSprite(shadeOTP, &sub[4], -4176, -2560, PRIO_TITLE_BR, &subenv[4]);
            prims += ttPutKSprite(shadeOTP, &sub[9], 2560, -2560, PRIO_TITLE_BR, &subenv[4]);
            ttAdd2OTZ(shadeOTZP, PRIO_TITLE_BR, prims);

            for (i = 0; i < 2; i++) {
                if (padConnectCheck(inkeyP[i])) {
                    for (j = 0; j < 7; j++) {
                        dispButtonIconCC(shadeOTP, &padIcon[i * 7 + j], i == 0 ? -48 : 264,
                                optConMesPosYLimit[j][subSel[i] < j ? 1 : 0] + 12,
                                12, 128, subSel0[i * 8 + j]);
                        ttAdd2OTZ(shadeOTZP, PRIO_OPTION_LETTER, 1);
                    }
                }
            }
            break;
        case OPT_SCORE_RANKING2:
        case OPT_SCORE_RANKING3:
            if (clock == 0) {
                optLetterDisp = OPT_LETTER_SC_R2;
                if (optMode == OPT_SCORE_RANKING3) {
                    for (i = 0; i < 5; i++) {
                        rankY[i] = i * 40 + 256;
                    }
                    rankY[5] = 256;
                } else {
                    for (i = myRank - 1, j = 1; i >= 0; i--, j++) {
                        rankY[i] = -256 - j * 40;
                    }
                    rankY[5] = -256 - j * 40;

                    for (i = myRank + 1, j = 0; i < 5; i++, j++) {
                        rankY[i] = j * 40 + 256;
                    }
                    if (myRank <= 4) {
                        rankY[myRank] = -84;
                    }
                }
            }

            if (clock <= 20) {
                for (i = 0, prims = 0; i < 5; i++) {
                    curRankY[i] = rankY[i] + (i * 40 - 48 - rankY[i]) * clock / 20;
                }
                curRankY[5] = rankY[5] + (-96 - rankY[5]) * clock / 20;
            } else if (optMode == OPT_SCORE_RANKING3) {
                if (inkeyP[0]->just & PADdemobreak) {
                    playStartFg = 1;
                    gameStatus.gameExitFg = 1;
                    optStatus = 4;
                }
            } else if (inkeyP[0]->just & (PADdetermine | PADcancel)) {
                optStatus = 4;
            }

            for (i = 0, prims = 0; i < 5; i++) {
                prims += dispCharIcon(shadeOTP, &charIcon[i], -56, curRankY[i], 12, 128, rankData[i].kind);
            }
            ttAdd2OTZ(shadeOTZP, PRIO_OPTION_LETTER, prims);
            clock++;
            break;
        case OPT_SCORE_RANKING:
            if (clock == 0) {
                subSel[0] = 0;
                subSel[1] = 0;
            }

            if (clock <= 10) {
                clock++;
            } else if (clock >= 20) {
                if (clock == 30) {
                    optLetterDisp = OPT_LETTER_MENU;
                    optMode = OPT_MENU_WAIT;
                }
                clock++;
            } else if (subSel[1] == 0) {
                if ((inkeyP[0]->just & 0x1000) && subSel[0] - 1 >= 0) {
                    subSel[0]--;
                    SE_ON(SE_CURSOR);
                } else if ((inkeyP[0]->just & 0x4000) && subSel[0] + 1 <= 8) {
                    subSel[0]++;
                    SE_ON(SE_CURSOR);
                }

                if (inkeyP[0]->just & PADdetermine) {
                    SE_ON(SE_DETERMINE);
                    if (subSel[0] == 8) {
                        clock = 20;
                    } else {
                        subSel[1] = 1;
                    }
                } else if (inkeyP[0]->just & PADcancel) {
                    SE_ON(SE_CANCEL);
                    clock = 20;
                }
            } else {
                if (inkeyP[0]->just & PADcancel) {
                    SE_ON(SE_CANCEL);
                    subSel[1] = 0;
                }
            }
            if (subSel[1] == 1) {
                for (i = 0, prims = 0; i < 5; i++) {
                    switch (subSel[0]) {
                    case 0:
                        prims += dispCharIcon(shadeOTP, &charIcon[i], -56, i * 40 - 52, 12, 128,
                                gameConfig.hs_HITORI_DE_normal[0][i].kind);
                        break;
                    case 1:
                        prims += dispCharIcon(shadeOTP, &charIcon[i], -56, i * 40 - 52, 12, 128,
                                gameConfig.hs_HITORI_DE_classic[0][i].kind);
                        break;
                    case 2:
                        prims += dispCharIcon(shadeOTP, &charIcon[i], -56, i * 40 - 52, 12, 128,
                                gameConfig.hs_HITORI_DE_normal[1][i].kind);
                        break;
                    case 3:
                        prims += dispCharIcon(shadeOTP, &charIcon[i], -56, i * 40 - 52, 12, 128,
                                gameConfig.hs_HITORI_DE_classic[1][i].kind);
                        break;
                    case 4:
                        prims += dispCharIcon(shadeOTP, &charIcon[i], -56, i * 40 - 52, 12, 128,
                                gameConfig.hs_CPU_TAISEN_normal[0][i].kind);
                        break;
                    case 5:
                        prims += dispCharIcon(shadeOTP, &charIcon[i], -56, i * 40 - 52, 12, 128,
                                gameConfig.hs_CPU_TAISEN_expert[0][i].kind);
                        break;
                    case 6:
                        prims += dispCharIcon(shadeOTP, &charIcon[i], -56, i * 40 - 52, 12, 128,
                                gameConfig.hs_CPU_TAISEN_normal[1][i].kind);
                        break;
                    case 7:
                        prims += dispCharIcon(shadeOTP, &charIcon[i], -56, i * 40 - 52, 12, 128,
                                gameConfig.hs_CPU_TAISEN_expert[1][i].kind);
                        break;
                    }
                }
                prims += dispButtonIcon(shadeOTP, padIcon, 80, 163, 12, 128, 3);
                ttAdd2OTZ(shadeOTZP, PRIO_OPTION_LETTER, prims);
            }
            break;
        case OPT_BTL_RESULT:
            if (clock == 0) {
                subSel[0] = 0;
                subSel[1] = 0;
            }

            if (clock <= 10) {
                f02Y = -160 - clock * 46 / 10;
                l05Y = 94 - clock * 46 / 10;
                bubY = -176 - clock * 46 / 10;
                f03Y = clock * 2 + 204;
                for (i = 0; i < 4; i++) {
                    frm04[i].alpha = 128 - clock * 128 / 10;
                }
                clock++;
            } else {
                if (clock >= 20) {
                    f02Y = -160 - (30 - clock) * 46 / 10;
                    l05Y = 94 - (30 - clock) * 46 / 10;
                    bubY = -176 - (30 - clock) * 46 / 10;
                    f03Y = (30 - clock) * 2 + 204;
                    for (i = 0; i < 4; i++) {
                        frm04[i].alpha = 128 - (30 - clock) * 128 / 10;
                    }
                    if (clock == 30) {
                        optLetterDisp = OPT_LETTER_MENU;
                        optMode = OPT_MENU_WAIT;
                    }
                    clock++;
                } else if (inkeyP[0]->just & PADdetermine) {
                    if (subSel[1] == 1) {
                        SE_ON(SE_DETERMINE);
                        for (i = 0; i < 10; i++) for (j = 0; j < 2; j++) for (k = 0; k < 2; k++) {
                            gameConfig.vsResultByChar[i][j][k] = 0;
                        }
                        for (i = 0; i < 3; i++) for (j = 0; j < 2; j++) for (k = 0; k < 2; k++) {
                            gameConfig.vsResultByMode[i][j][k] = 0;
                        }
                    } else {
                        SE_ON(SE_DETERMINE);
                        clock = 20;
                    }
                } else if (inkeyP[0]->just & PADcancel) {
                    SE_ON(SE_CANCEL);
                    clock = 20;
                } else if ((inkeyP[0]->just & 0x8000) && subSel[1] == 1) {
                    subSel[1] = 0;
                    SE_ON(SE_CURSOR);
                } else if ((inkeyP[0]->just & 0x2000) && subSel[1] == 0) {
                    subSel[1] = 1;
                    SE_ON(SE_CURSOR);
                } else if (((inkeyP[0]->just | inkeyP[0]->repeat) & 0x1000) && subSel[0] - 1 >= 0) {
                    subSel[0]--;
                    SE_ON(SE_CURSOR);
                } else if (((inkeyP[0]->just | inkeyP[0]->repeat) & 0x4000) && subSel[0] + 1 < 8) {
                    subSel[0]++;
                    SE_ON(SE_CURSOR);
                }
            }
            prims = dispButtonIcon(shadeOTP, padIcon, -64, 160, 12, 128, 14);
            ttAdd2OTZ(shadeOTZP, PRIO_OPTION_LETTER, prims);
            break;
        case OPT_SOUND_SETTING:
            if (clock == 0) {
                sub[0].xSize = 2944;
                sub[0].ySize = 640;
                sub[0].u0 = 0;
                sub[0].v0 = 0;
                sub[0].u1 = 2944;
                sub[0].v1 = 640;
                sub[0].prim = 64;
                sub[0].alpha = 128;
                sub[1] = sub[0];
                sub[3] = sub[1];
                sub[4] = sub[3];
                sub[6] = sub[4];
                sub[7] = sub[6];

                subSel[0] = 0;

                subSel0[0] = gameConfig.isMono;
                subSel0Limit[0] = 2;

                subSel0[1] = 0;
                subSel0Limit[1] = 15;

                subSel0[2] = gameConfig.bgmVolume;
                subSel0Limit[2] = -1;

                subSel0[3] = 0;
                subSel0Limit[3] = 84;

                subSel0[4] = gameConfig.seVolume;
                subSel0Limit[4] = -1;

                subSel0[5] = 0;
                subSel0Limit[5] = 21;

                subSel0[6] = 0;
                subSel0Limit[6] = 11;

                subSel0[7] = gameConfig.voiceVolume;
                subSel0Limit[7] = -1;

                subSel0[8] = 0;
                subSel0Limit[8] = 1;

                bank = 0;
                bank_loaded = -1;

                optBgmStartFlag = 0;

                stopBgm(BGM_SELECT2);
            }

            if (clock <= 20) {
                f02Y = -160 - clock * 48 / 20;
                l05Y = 94 - clock * 48 / 20;
                bubY = -176 - clock * 48 / 20;
                f03Y = clock * 24 / 20 + 204;
                for (i = 0; i < 4; i++) {
                    frm04[i].alpha = 128 - clock * 128 / 20;
                }
                if (optBgmStartFlag == 0) {
                    clock++;
                }

                if (clock == 20) {
                    playBgmFlag = 0;
                    playBgmCode = 0;
                    playSeq[0].exit_note = 0;
                }
            } else if (clock >= 30) {
                f02Y = -160 - (40 - clock) * 48 / 10;
                l05Y = 94 - (40 - clock) * 48 / 10;
                bubY = -176 - (40 - clock) * 48 / 10;
                f03Y = (40 - clock) * 24 / 10 + 204;
                for (i = 0; i < 4; i++) {
                    frm04[i].alpha = 128 - (40 - clock) * 128 / 10;
                }
                if (clock == 40) {
                    optLetterDisp = OPT_LETTER_MENU;
                    optMode = OPT_MENU_WAIT;
                }
                if (optBgmStartFlag == 0) {
                    clock++;
                }
            } else if (optBgmStartFlag == 0) {
                if (playSeq[0].exit_note) {
                    playBgmFlag = 0;
                    playSeq[0].exit_note = 0;
                    freeBgm(playBgmCode);
                }

                subSel0Limit[6] = cvCodeName[subSel0[5]][0];
                if (subSel0[6] >= subSel0Limit[6]) {
                    subSel0[6] = subSel0Limit[6] - 1;
                }

                switch (subSel[0]) {
                case 2:
                    if (soundTestCount == 30) {
                        ttStartTask(TGROUP, optBgmStartTask, playBgmCode = subSel0[1], 8192, TPRIO);

                        optBgmStartFlag = 1;
                        playBgmFlag = 1;
                    } else if (playBgmFlag && soundTestCount == 900) {
                        seq_volume(playSeq, -4096, 150);
                    } else if (soundTestCount == 1080) {
                        playSeq[0].exit_req = 1;
                    } else if (soundTestCount == 1140) {
                        soundTestCount = 0;
                    }
                    break;
                case 4:
                    if (soundTestCount == 30) {
                        se_on(0, secodeTbl[subSel0[3]].code, 0, &sound[secodeTbl[subSel0[3]].vab], subSel0[3]);
                    } else if (soundTestCount == 110) {
                        se_off(0, -1);
                    } else if (soundTestCount == 120) {
                        soundTestCount = 0;
                    }
                    break;
                case 7:
                    if (soundTestCount == 30) {
                        if (bank_loaded != subSel0[5]) {
                            if (bank_loaded != -1) {
                                freeCharSE(cvType, cvRc, cv_r_code);
                                bank_loaded = -1;
                            }
                            cvType[0] = subSel0[5];
                            cvType[1] = -1;
                            ttStartTask(TGROUP, optCvStartTask, subSel0[6], 8192, TPRIO);
                            bank_loaded = subSel0[5];
                        } else {
                            se_on(0, subSel0[6] + 1, 0, &sound[VAB_CHAR], subSel0[6] + 84);
                        }
                    } else if (soundTestCount == 110) {
                        se_off(0, -1);
                    } else if (soundTestCount == 120) {
                        soundTestCount = 0;
                    }
                    break;
                default:
                    break;
                }
                if (subSel[0] == 1 && playBgmFlag && soundTestCount == 1800) {
                    seq_volume(playSeq, -4096, 360);
                } else if (subSel[0] == 1 && playBgmFlag && soundTestCount == 2200) {
                    playSeq[0].exit_req = 1;
                } else if (inkeyP[0]->just & PADdetermine) {
                    switch (subSel[0]) {
                    case 1:
                        if (playBgmFlag) {
                            if (playBgmCode == subSel0[1]) {
                                playSeq[0].exit_req = 1;
                                soundTestCount = 0;
                            } else {
                                ttStartTask(TGROUP, optBgmStart2Task, (subSel0[1] << 16) | playBgmCode,
                                        8192, TPRIO);
                                playBgmCode = subSel0[1];
                                soundTestCount = 0;
                            }
                        } else {
                            ttStartTask(TGROUP, optBgmStartTask, playBgmCode = subSel0[1], 8192, TPRIO);
                            playBgmFlag = 1;
                            soundTestCount = 0;
                        }
                        break;
                    case 3:
                        se_on(0, secodeTbl[subSel0[3]].code, 0, &sound[secodeTbl[subSel0[3]].vab],
                                subSel0[3]);
                        break;
                    case 5:
                    case 6:
                        if (bank_loaded != subSel0[5]) {
                            if (bank_loaded != -1) {
                                freeCharSE(cvType, cvRc, cv_r_code);
                                bank_loaded = -1;
                            }

                            cvType[0] = subSel0[5];
                            cvType[1] = -1;
                            ttStartTask(TGROUP, optCvStartTask, subSel0[6], 12288, TPRIO);
                            bank_loaded = subSel0[5];
                        } else {
                            se_on(0, subSel0[6] + 1, 0, &sound[VAB_CHAR], subSel0[6] + 84);
                        }
                        break;
                    case 8:
                        se_off(0, -1);
                        SE_ON(SE_DETERMINE);
                        clock = 30;

                        if (bank_loaded != -1) {
                            freeCharSE(cvType, cvRc, cv_r_code);
                            bank_loaded = -1;
                        }

                        if (playBgmFlag) {
                            ttStartTask(TGROUP, optBgmStart2Task, playBgmCode | 0x70000, 8192, TPRIO);
                        } else {
                            ttStartTask(TGROUP, optBgmStartTask, 7, 8192, TPRIO);
                        }
                        break;
                    default:
                        break;
                    }
                } else if (inkeyP[0]->just & PADcancel) {
                    gameConfig.isMono = subSel0[0];
                    gameConfig.bgmVolume = subSel0[2];
                    gameConfig.seVolume = subSel0[4];
                    gameConfig.voiceVolume = subSel0[7];
                    affectSoundGameConfig(&gameConfig, 1);

                    se_off(0, -1);
                    SE_ON(SE_CANCEL);
                    if (bank_loaded != -1) {
                        freeCharSE(cvType, cvRc, cv_r_code);
                        bank_loaded = -1;
                    }

                    clock = 30;

                    if (playBgmFlag) {
                        ttStartTask(TGROUP, optBgmStart2Task, playBgmCode | 0x70000, 8192, TPRIO);
                    } else {
                        ttStartTask(TGROUP, optBgmStartTask, 7, 8192, TPRIO);
                    }
                } else {
                    char qVol[4];

                    qVol[0] = gameConfig.isMono;
                    qVol[1] = gameConfig.bgmVolume;
                    qVol[2] = gameConfig.seVolume;
                    qVol[3] = gameConfig.voiceVolume;
                    switch (subSel[0]) {
                    case 1:
                    case 3:
                    case 5:
                    case 6:
                        if (inkeyP[0]->just & 0x2000) {
                            if (subSel0[subSel[0]] + 1 < subSel0Limit[subSel[0]]) {
                                se_off(0, -1);
                                SE_ON(SE_CURSOR);
                                subSel0[subSel[0]]++;
                            }
                        } else if (inkeyP[0]->just & 0x8000) {
                            if (subSel0[subSel[0]] - 1 >= 0) {
                                se_off(0, -1);
                                SE_ON(SE_CURSOR);
                                subSel0[subSel[0]]--;
                            }
                        }
                        break;
                    case 0:
                        if (inkeyP[0]->just & 0x2000) {
                            gameConfig.isMono = 1;
                        } else if (inkeyP[0]->just & 0x8000) {
                            gameConfig.isMono = 0;
                        }
                        if (qVol[0] != gameConfig.isMono) {
                            SE_ON(SE_CURSOR);
                            affectSoundGameConfig(&gameConfig, 1);
                        }
                        break;
                    case 2:
                        if ((inkeyP[0]->just | inkeyP[0]->repeat) & 0x2000) {
                            soundTestCount = 0;
                            playSeq[0].exit_req = 1;
                            gameConfig.bgmVolume = MIN(255, gameConfig.bgmVolume + 1);
                        } else if ((inkeyP[0]->just | inkeyP[0]->repeat) & 0x8000) {
                            soundTestCount = 0;
                            playSeq[0].exit_req = 1;
                            gameConfig.bgmVolume = MAX(0, gameConfig.bgmVolume - 1);
                        }
                        break;
                    case 4:
                        if ((inkeyP[0]->just | inkeyP[0]->repeat) & 0x2000) {
                            gameConfig.seVolume = MIN(255, gameConfig.seVolume + 1);
                        } else if ((inkeyP[0]->just | inkeyP[0]->repeat) & 0x8000) {
                            gameConfig.seVolume = MAX(0, gameConfig.seVolume - 1);
                        }
                        break;
                    case 7:
                        if ((inkeyP[0]->just | inkeyP[0]->repeat) & 0x2000) {
                            gameConfig.voiceVolume = MIN(255, gameConfig.voiceVolume + 1);
                        } else if ((inkeyP[0]->just | inkeyP[0]->repeat) & 0x8000) {
                            gameConfig.voiceVolume = MAX(0, gameConfig.voiceVolume - 1);
                        }
                        break;
                    }
                    if (qVol[1] != gameConfig.bgmVolume || qVol[2] != gameConfig.seVolume
                            || qVol[3] != gameConfig.voiceVolume) {
                        affectSoundGameConfig(&gameConfig, 0);
                    }
                    if ((inkeyP[0]->just & 0x1000) && subSel[0] > 0) {
                        soundTestCount = 0;
                        se_off(0, -1);
                        if (bank_loaded != -1) {
                            freeCharSE(cvType, cvRc, cv_r_code);
                            bank_loaded = -1;
                        }
                        SE_ON(SE_CURSOR);
                        playSeq[0].exit_req = 1;
                        subSel[0]--;
                    } else if ((inkeyP[0]->just & 0x4000) && subSel[0] < 8) {
                        soundTestCount = 0;
                        se_off(0, -1);
                        if (bank_loaded != -1) {
                            freeCharSE(cvType, cvRc, cv_r_code);
                            bank_loaded = -1;
                        }
                        SE_ON(SE_CURSOR);
                        playSeq[0].exit_req = 1;
                        subSel[0]++;
                    }
                }
                soundTestCount++;
            }
            prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_opsound2_tm2,
                    titleRc[Rom_titlerom_tim_opsound2_tm2].w, subli);
            ttMakeTIM2Env(titleRc[Rom_titlerom_tim_opsound2_tm2].w, subenv);
            prims += setSemiTrans(shadeOTP, &semi_env01, SEMI_CROSS);
            prims += ttPutKSprite(shadeOTP, sub, -64, -1024, PRIO_OPTION_LETTER, subenv);
            prims += ttPutKSprite(shadeOTP, &sub[3], -64, 256, PRIO_OPTION_LETTER, subenv);
            prims += ttPutKSprite(shadeOTP, &sub[6], -64, 2048, PRIO_OPTION_LETTER, subenv);
            ttAdd2OTZ(shadeOTZP, PRIO_OPTION_LETTER, prims);

            sub[1].u1 = sub[1].xSize = (gameConfig.bgmVolume * 184 / 255) << 4;
            sub[4].u1 = sub[4].xSize = (gameConfig.seVolume * 184 / 255) << 4;
            sub[7].u1 = sub[7].xSize = (gameConfig.voiceVolume * 184 / 255) << 4;
            prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_opsound1_tm2,
                    titleRc[Rom_titlerom_tim_opsound1_tm2].w, &subli[2]);
            ttMakeTIM2Env(titleRc[Rom_titlerom_tim_opsound1_tm2].w, &subenv[1]);
            prims += setSemiTrans(shadeOTP, &semi_env01, SEMI_SUB);
            prims += ttPutKSprite(shadeOTP, &sub[1], -64, -1024, PRIO_OPTION_LETTER2, &subenv[1]);
            prims += ttPutKSprite(shadeOTP, &sub[4], -64, 256, PRIO_OPTION_LETTER2, &subenv[1]);
            prims += ttPutKSprite(shadeOTP, &sub[7], -64, 2048, PRIO_OPTION_LETTER2, &subenv[1]);
            ttAdd2OTZ(shadeOTZP, PRIO_OPTION_LETTER2, prims);
            break;
        case OPT_SCREEN_ADJUST:
            if (clock == 0) {
                sub[0].xSize = 1536;
                sub[0].ySize = 1280;
                sub[0].u0 = 0;
                sub[0].v0 = 0;
                sub[0].u1 = 1536;
                sub[0].v1 = 1280;
                sub[0].prim = 64;
                sub[0].alpha = 128;
                for (i = 1; i < 5; i++) {
                    sub[i].xSize = 1280;
                    sub[i].ySize = 1280;
                    sub[i].u0 = 0;
                    sub[i].v0 = 0;
                    sub[i].u1 = 1280;
                    sub[i].v1 = 1280;
                    sub[i].prim = 64;
                    sub[i].alpha = 128;
                }
                for (i = 5; i < 7; i++) {
                    sub[i].xSize = 384;
                    sub[i].ySize = 2048;
                    sub[i].u0 = 0;
                    sub[i].v0 = 0;
                    sub[i].u1 = 384;
                    sub[i].v1 = 2048;
                    sub[i].prim = 64;
                    sub[i].alpha = 128;
                }
                for (i = 7; i < 9; i++) {
                    sub[i].xSize = 2048;
                    sub[i].ySize = 384;
                    sub[i].u0 = 0;
                    sub[i].v0 = 0;
                    sub[i].u1 = 2048;
                    sub[i].v1 = 384;
                    sub[i].prim = 64;
                    sub[i].alpha = 128;
                }
            }

            if (clock <= 10) {
                f02Y = clock * 74 / 10 - 160;
                f03Y = 204 - clock * 8;
                l05Y = clock * 74 / 10 + 94;
                bubY = clock * 74 / 10 - 176;
                for (i = 0; i < 4; i++) {
                    frm04[i].alpha = 128 - clock * 128 / 10;
                }
                for (i = 0; i < 34; i++) {
                    bg00[i].alpha = 128 - clock * 64 / 10;
                }
                frm01.alpha = 128 - clock * 64 / 10;
                clock++;
            } else if (clock >= 20) {
                f02Y = (30 - clock) * 74 / 10 - 160;
                f03Y = 204 - (30 - clock) * 8;
                l05Y = (30 - clock) * 74 / 10 + 94;
                bubY = (30 - clock) * 74 / 10 - 176;
                for (i = 0; i < 4; i++) {
                    frm04[i].alpha = 128 - (30 - clock) * 128 / 10;
                }
                for (i = 0; i < 34; i++) {
                    bg00[i].alpha = 128 - (30 - clock) * 64 / 10;
                }
                frm01.alpha = 128 - (30 - clock) * 64 / 10;
                if (clock == 30) {
                    optBgDisp = 1;
                    optLetterDisp = OPT_LETTER_MENU;
                    optMode = OPT_MENU_WAIT;
                }
                clock++;
            } else {
                if ((inkeyP[0]->just | inkeyP[0]->repeat) & 0x2000) {
                    gameConfig.screenOffsetX += 2;
                } else if ((inkeyP[0]->just | inkeyP[0]->repeat) & 0x8000) {
                    gameConfig.screenOffsetX -= 2;
                }
                if ((inkeyP[0]->just | inkeyP[0]->repeat) & 0x1000) {
                    gameConfig.screenOffsetY--;
                } else if ((inkeyP[0]->just | inkeyP[0]->repeat) & 0x4000) {
                    gameConfig.screenOffsetY++;
                }
                if (gameConfig.screenOffsetX > 64) {
                    gameConfig.screenOffsetX = 64;
                }
                if (gameConfig.screenOffsetX < -64) {
                    gameConfig.screenOffsetX = -64;
                }
                if (gameConfig.screenOffsetY > 32) {
                    gameConfig.screenOffsetY = 32;
                }
                if (gameConfig.screenOffsetY < -32) {
                    gameConfig.screenOffsetY = -32;
                }

                if (inkeyP[0]->just & PADdetermine) {
                    SE_ON(SE_DETERMINE);
                    clock = 20;
                } else if (inkeyP[0]->just & PADcancel) {
                    SE_ON(SE_CANCEL);
                    gameConfig.screenOffsetY = 0;
                    gameConfig.screenOffsetX = 0;
                    clock = 20;
                }
            }
            prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_opajst00_tm2,
                    titleRc[Rom_titlerom_tim_opajst00_tm2].w, subli);
            ttMakeTIM2Env(titleRc[Rom_titlerom_tim_opajst00_tm2].w, subenv);
            prims += ttPutKSprite(shadeOTP, sub, -(sub[0].xSize / 2), -(sub[0].ySize / 2), PRIO_OPTION_ADJUST, subenv);

            prims += transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_opajst01_tm2,
                    titleRc[Rom_titlerom_tim_opajst01_tm2].w, &subli[2]);
            ttMakeTIM2Env(titleRc[Rom_titlerom_tim_opajst01_tm2].w, &subenv[1]);
            prims += ttPutKSprite2(shadeOTP, &sub[1], -5120, -3584, PRIO_OPTION_ADJUST, &subenv[1], 0);
            prims += ttPutKSprite2(shadeOTP, &sub[2], 3840, -3584, PRIO_OPTION_ADJUST, &subenv[1], 1);
            prims += ttPutKSprite2(shadeOTP, &sub[3], -5120, 2304, PRIO_OPTION_ADJUST, &subenv[1], 2);
            prims += ttPutKSprite2(shadeOTP, &sub[4], 3840, 2304, PRIO_OPTION_ADJUST, &subenv[1], 3);

            prims += transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_opajst02_tm2,
                    titleRc[Rom_titlerom_tim_opajst02_tm2].w, &subli[4]);
            ttMakeTIM2Env(titleRc[Rom_titlerom_tim_opajst02_tm2].w, &subenv[2]);
            prims += ttPutKSprite2(shadeOTP, &sub[5], -5120, -1024, PRIO_OPTION_ADJUST, &subenv[1], 0);
            prims += ttPutKSprite2(shadeOTP, &sub[6], 0x1280, -1024, PRIO_OPTION_ADJUST, &subenv[1], 1);

            prims += transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_opajst03_tm2,
                    titleRc[Rom_titlerom_tim_opajst03_tm2].w, &subli[6]);
            ttMakeTIM2Env(titleRc[Rom_titlerom_tim_opajst03_tm2].w, &subenv[3]);
            prims += ttPutKSprite2(shadeOTP, &sub[7], -1024, -3584, PRIO_OPTION_ADJUST, &subenv[1], 0);
            prims += ttPutKSprite2(shadeOTP, &sub[8], -1024, 3200, PRIO_OPTION_ADJUST, &subenv[1], 2);

            prims += dispButtonIcon(shadeOTP, padIcon, -107, 47, 24, 128, 12);
            prims += dispButtonIcon(shadeOTP, &padIcon[1], 72, 49, 24, 128, 3);
            prims += dispButtonIcon(shadeOTP, &padIcon[2], 168, 49, 24, 128, 1);

            ttAdd2OTZ(shadeOTZP, PRIO_OPTION_ADJUST, prims);
            break;
        case OPT_MEM_CARD:
            if (clock == 0) {
                optBgmStartFlag = 0;
                subSel[0] = 0;
                subSel0[0] = gameConfig.withAutoSave;
                saveTaskFlag = 0;
                manualLoadTaskFlag = 0;
                mcardFlag = 1;
            }

            if (clock <= 10) {
                clock++;
            } else if (clock >= 20) {
                if (clock == 30) {
                    optLetterDisp = OPT_LETTER_MENU;
                    optMode = OPT_MENU_WAIT;
                }
                clock++;
            } else if (mcardFlag && optBgmStartFlag == 0) {
                if (inkeyP[0]->just & PADdetermine) {
                    if (subSel[0] == 0) {
                        SE_ON(SE_DETERMINE);

                        mcardFlag = 0;
                        manualLoad();
                    } else if (subSel[0] == 1) {
                        SE_ON(SE_DETERMINE);

                        mcardFlag = 0;
                        saveCard2();
                    } else if (subSel[0] == 3) {
                        SE_ON(SE_DETERMINE);

                        clock = 20;
                    }
                } else if (inkeyP[0]->just & PADcancel) {
                    gameConfig.withAutoSave = subSel0[0];
                    SE_ON(SE_CANCEL);
                    clock = 20;
                } else if ((inkeyP[0]->just & 0x1000) && subSel[0] - 1 >= 0) {
                    subSel[0]--;
                    SE_ON(SE_CURSOR);
                } else if ((inkeyP[0]->just & 0x4000) && subSel[0] + 1 < 4) {
                    subSel[0]++;
                    SE_ON(SE_CURSOR);
                } else if (subSel[0] == 2) {
                    if ((inkeyP[0]->just & 0x2000) && gameConfig.withAutoSave == 0) {
                        gameConfig.withAutoSave = 1;
                        SE_ON(SE_CURSOR);
                    } else if ((inkeyP[0]->just & 0x8000) && gameConfig.withAutoSave == 1) {
                        gameConfig.withAutoSave = 0;
                        SE_ON(SE_CURSOR);
                    }
                }
            }
            if (mcardFlag == 0) {
                if (manualLoadTaskFlag == -1 || saveTaskFlag == -1) {
                    mcardFlag = 1;
                    saveTaskFlag = 0;
                    manualLoadTaskFlag = 0;
                    affectGameConfig(&gameConfig);

                    optBgmStartFlag = 1;
                    ttStartTask(TGROUP, optBgmStart2Task, 458759, 8192, TPRIO);

                    subSel0[0] = gameConfig.withAutoSave;
                }
            }

            break;
        case OPT_MENU_DISAPPER:
            saveCard();
            optMode = OPT_MENU_DISAPPER2;
            // fall through
        case OPT_MENU_DISAPPER2:
            if (saveTaskFlag == -1) {
                optMode = OPT_MENU_DISAPPER3;
            }
            break;
        case OPT_MENU_DISAPPER3:
            switch (clock) {
            case 0:
                pEffect = startEffect(56, &pos);
                setEffectZ(pEffect, PRIO_OPTION_RING0);
                break;
            case 5:
                pEffect = startEffect(61, &pos);
                setEffectZ(pEffect, PRIO_OPTION_RING1);
                break;
            case 10:
                pEffect = startEffect(57, &pos);
                setEffectZ(pEffect, PRIO_OPTION_RING2);
                break;
            case 15:
                pEffect = startEffect(59, &pos);
                setEffectZ(pEffect, PRIO_OPTION_RING3);
                break;
            case 20:
                pEffect = startEffect(58, &pos);
                setEffectZ(pEffect, PRIO_OPTION_RING4);
                break;
            case 25:
                pEffect = startEffect(60, &pos);
                setEffectZ(pEffect, PRIO_OPTION_RING5);
                break;
            }
            if (clock > 70) {
                bubX = 240;
                bubY = -176;
                bubA = 128 - (clock - 70) * 8;
                bubSize = 64;
            } else {
                bubX = 240;
                bubY = -176;
                bubA = 128;
                bubSize = 64;
            }

            if (clock == 39) {
                optStatus = 3;

                optBgDisp = 0;
                optLetterDisp = OPT_LETTER_NONE;
            }

            if (clock == 86) {
                optStatus = 4;
            }
            clock++;
            break;
        case OPT_NAME_ENTRY:
            keyRepeatOnU = keyRepeatOnD = keyRepeatOnL = keyRepeatOnR = 0;

            if (inkeyP[0]->repeat & 0x1000) {
                if ((++keyRepeatCountU & 0xFF) >= 6U) {
                    keyRepeatOnU = 1;
                    keyRepeatCountU = 0;
                }
            } else if (inkeyP[0]->repeat & 0x4000) {
                if ((++keyRepeatCountD & 0xFF) >= 6U) {
                    keyRepeatOnD = 1;
                    keyRepeatCountD = 0;
                }
            } else {
                keyRepeatCountU = keyRepeatCountD = 0;
            }
            if (inkeyP[0]->repeat & 0x8000) {
                if ((++keyRepeatCountL & 0xFF) >= 6U) {
                    keyRepeatOnL = 1;
                    keyRepeatCountL = 0;
                }
            } else if (inkeyP[0]->repeat & 0x2000) {
                if ((++keyRepeatCountR & 0xFF) >= 6U) {
                    keyRepeatOnR = 1;
                    keyRepeatCountR = 0;
                }
            } else {
                keyRepeatCountL = keyRepeatCountR = 0;
            }
            if (inkeyP[0]->just & PADdetermine) {
                if (nameNumber == 44) {
                    if (nameChk(entName)) {
                        entName[6] = 'A';
                        entName[4] = 'A';
                        entName[2] = 'A';
                    }

                    SE_ON(SE_POINT3);

                    rankData[myRank].name[0] = entName[2];
                    rankData[myRank].name[1] = entName[4];
                    rankData[myRank].name[2] = entName[6];

                    optMode = OPT_SCORE_RANKING2;
                    optLetterDisp = OPT_LETTER_NONE;
                    clock = 0;
                    break;
                } else {
                    switch (entName[0]) {
                    case 3:
                        entName[6] = nameEntryTable[nameNumber][0];
                        namePos.y = 4;
                        SE_ON(SE_DETERMINE);
                        break;
                    case 2:
                        namePos.y = 4;
                        // fall through
                    case 0:
                    case 1:
                        entName[(entName[0] + 1) * 2] = nameEntryTable[nameNumber][0];
                        entName[0]++;
                        SE_ON(SE_DETERMINE);
                        break;
                    }
                }
            } else if (inkeyP[0]->just & PADcancel) {
                if (entName[0] == '\0') {
                    SE_ON(SE_PAUSE);
                } else {
                    entName[entName[0] * 2] = ' ';
                    entName[0]--;
                    SE_ON(SE_CANCEL);
                }
            } else {
                if (namePos.y != 4) {
                    if ((inkeyP[0]->just & 0x2000) || keyRepeatOnR) {
                        namePos.x = namePos.x + 1 <= 10 ? namePos.x + 1 : namePos.x - 10;
                        SE_ON(SE_CURSOR);
                    } else if ((inkeyP[0]->just & 0x8000) || keyRepeatOnL) {
                        namePos.x = namePos.x - 1 >= 0 ? namePos.x - 1 : namePos.x + 10;
                        SE_ON(SE_CURSOR);
                    }
                }
                if ((inkeyP[0]->just & 0x1000) || keyRepeatOnU) {
                    namePos.y = namePos.y - 1 >= 0 ? namePos.y - 1 : namePos.y + 4;
                    if (entName[0] > 2) {
                        entName[0] = 2;
                        entName[6] = ' ';
                    }
                    SE_ON(SE_CURSOR);
                } else if ((inkeyP[0]->just & 0x4000) || keyRepeatOnD) {
                    namePos.y = namePos.y + 1 <= 4 ? namePos.y + 1 : namePos.y - 4;
                    if (entName[0] > 2) {
                        entName[0] = 2;
                        entName[6] = ' ';
                    }
                    SE_ON(SE_CURSOR);
                }
            }
            if (namePos.y == 4) {
                nameNumber = 44;
            } else {
                nameNumber = namePos.x + namePos.y * 11;
            }

            prims = transTitleTex0(shadeOTP, titleRc, Rom_titlerom_tim_namewk00_tm2,
                    titleRc[Rom_titlerom_tim_namewk00_tm2].w, subli, 9);
            ttMakeTIM2Env(titleRc[Rom_titlerom_tim_namewk00_tm2].w, subenv);

            if (namePos.y == 4) {
                if (entName[0] <= '\0') {
                    prims += ttPutKSprite(shadeOTP, &sub[46], -2048, -1472, PRIO_OPTION_PANEL, subenv);
                }
                if (entName[0] < 2) {
                    prims += ttPutKSprite(shadeOTP, &sub[47], -1792, -1472, PRIO_OPTION_PANEL, subenv);
                }
                if (entName[0] < 3) {
                    prims += ttPutKSprite(shadeOTP, &sub[48], -1536, -1472, PRIO_OPTION_PANEL, subenv);
                }
            } else {
                if (entName[0] <= '\0') {
                    prims += ttPutKSprite(shadeOTP, &sub[47], -1792, -1472, PRIO_OPTION_PANEL, subenv);
                }
                if (entName[0] < 2) {
                    prims += ttPutKSprite(shadeOTP, &sub[48], -1536, -1472, PRIO_OPTION_PANEL, subenv);
                }
            }
            {
                int dx = entName[0] < 3 ? entName[0] * 16 : 32;

                prims += ttPutKSprite2(shadeOTP, &sub[49], (dx - 136) << 4, -1600, PRIO_OPTION_LETTER2, subenv, 2);
                prims += ttPutKSprite(shadeOTP, &sub[50], (dx - 136) << 4, -960, PRIO_OPTION_LETTER2, subenv);
            }

            for (i = 0; i < 11; i++)
                for (j = 0; j < 4; j++) {
                    if (j * 11 + i == nameNumber) {
                        continue;
                    }
                    prims += ttPutKSprite(shadeOTP, &sub[j * 11 + i], (i * 40 - 220) << 4, (j * 40 - 32) << 4,
                            PRIO_OPTION_PANEL, subenv);
                }

            if (namePos.y != 4) {
                prims += transTitleTex0(shadeOTP, titleRc, Rom_titlerom_tim_namewk00_tm2,
                        titleRc[Rom_titlerom_tim_namewk00_tm2].w, &subli[2], 8);
                prims += ttPutKSprite(shadeOTP, &sub[nameNumber], (namePos.x * 40 - 220) << 4,
                        (namePos.y * 40 - 32) << 4, PRIO_OPTION_PANEL, subenv);
            }

            prims += transTitleTex0(shadeOTP, titleRc, Rom_titlerom_tim_namewk00_tm2,
                    titleRc[Rom_titlerom_tim_namewk00_tm2].w, &subli[4], namePos.y == 4 ? 8 : 9);
            prims += ttPutKSprite(shadeOTP, &sub[44], -512, 2304, PRIO_OPTION_PANEL, subenv);

            prims += transTitleTex0(shadeOTP, titleRc, Rom_titlerom_tim_namewk00_tm2,
                    titleRc[Rom_titlerom_tim_namewk00_tm2].w, &subli[6], clock / 2 % 6 + 9);
            prims += ttPutKSprite(shadeOTP, &sub[45], -2176, -1472, PRIO_OPTION_PANEL, subenv);

            ttAdd2OTZ(shadeOTZP, PRIO_OPTION_PANEL, prims);

            prims = dispCharIcon(shadeOTP, charIcon, -56, -88, 12, 128, pl[0].type);
            ttAdd2OTZ(shadeOTZP, PRIO_OPTION_LETTER, prims);
            break;
        }

        prims = dispBubIcon(shadeOTP, &bubIcon, bubX, bubY, 23, bubA, bubSize, bubSize);
        ttAdd2OTZ(shadeOTZP, PRIO_OPTION_BUB1, prims);

        if (optBgDisp) {
            prims = setDefaultEnv(shadeOTP);
            prims += transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_optbak00_tm2,
                    titleRc[Rom_titlerom_tim_optbak00_tm2].w, li);
            prims += setSemiTrans(shadeOTP, &semi_env01, SEMI_CROSS);
            ttMakeTIM2Env(titleRc[Rom_titlerom_tim_optbak00_tm2].w, env);
            env[0].info.tex01e1.TFX = 0;
            env[0].info.tex01.TFX = 0;

            for (i = 0; i <= 16; i++) {
                prims += ttPutKSprite(shadeOTP, &bg00[i], (bgOffsetX << 4) - bg00[i].xSize / 2,
                        ((i * 32 + bgOffsetY - 272) << 4) - bg00[i].ySize / 2, PRIO_TITLE_BG, env);
            }
            for (i = 0; i <= 16; i++) {
                prims += ttPutKSprite(shadeOTP, &(&bg00[17])[i],
                        ((bgOffsetX - 640) << 4) - ((&bg00[17])[i].xSize / 2),
                        ((i * 32 + bgOffsetY - 272) << 4) - ((&bg00[17])[i].ySize / 2), PRIO_TITLE_BG, env);
            }
            ttAdd2OTZ(shadeOTZP, PRIO_TITLE_BG, prims);

            prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_optfra03_tm2,
                    titleRc[Rom_titlerom_tim_optfra03_tm2].w, &li[2]);
            ttMakeTIM2Env(titleRc[Rom_titlerom_tim_optfra03_tm2].w, &env[1]);
            env[1].info.tex01e1.TFX = 0;
            env[1].info.tex01.TFX = 0;
            prims += ttPutKSprite(shadeOTP, &frm01, -(frm01.xSize / 2), -(frm01.ySize / 2), PRIO_TITLE, &env[1]);
            ttAdd2OTZ(shadeOTZP, PRIO_TITLE, prims);

            prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_optfra01_tm2,
                    titleRc[Rom_titlerom_tim_optfra01_tm2].w, &li[4]);
            ttMakeTIM2Env(titleRc[Rom_titlerom_tim_optfra01_tm2].w, &env[2]);
            prims += ttPutKSprite(shadeOTP, &frm02, -(frm02.xSize / 2), (f02Y << 4) - frm02.ySize / 2,
                    PRIO_TITLE_BG2, &env[2]);

            prims += transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_optfra02_tm2,
                    titleRc[Rom_titlerom_tim_optfra02_tm2].w, &li[6]);
            ttMakeTIM2Env(titleRc[Rom_titlerom_tim_optfra02_tm2].w, &env[3]);
            prims += ttPutKSprite(shadeOTP, &frm03, -(frm03.xSize / 2), (f03Y << 4) - frm03.ySize / 2,
                    PRIO_TITLE_BG2, &env[3]);

            ttAdd2OTZ(shadeOTZP, PRIO_TITLE_BG2, prims);

            switch (optMode) {
            default:
                SetTexture(shadeOTP, cmTexEnv, PRIO_TITLE_LOGO, 0);
                PrintFont32(shadeOTP, letter, "OPTION", 3680, l05Y << 4, 3, 128);
                break;
            case OPT_GAME_SETTING:
                SetTexture(shadeOTP, cmTexEnv, PRIO_TITLE_LOGO, 0);
                PrintFont32(shadeOTP, letter, "GAME SETTING", 2272, l05Y << 4, 3, 128);
                break;
            case OPT_CONT_SETTING:
                useFont(&game_font);
                color(pFont->cols[COL_BLUE]);
                locate(-2160, (l05Y - 250) << 4);
                pstrZ(optMes[1][0], PRIO_TITLE_LOGO);
                i = (calcFontStrlen(optMes[1][0]) >> 4) + 8;
                locate((i - 135) << 4, (l05Y - 250) << 4);
                pstrZ(optMes[1][1], PRIO_TITLE_LOGO);
                break;
            case OPT_SCORE_RANKING:
            case OPT_SCORE_RANKING2:
            case OPT_SCORE_RANKING3:
                SetTexture(shadeOTP, cmTexEnv, PRIO_TITLE_LOGO, 0);
                PrintFont32(shadeOTP, letter, "SCORE RANKING", 2144, l05Y << 4, 3, 128);
                break;
            case OPT_BTL_RESULT:
                SetTexture(shadeOTP, cmTexEnv, PRIO_TITLE_LOGO, 0);
                PrintFont32(shadeOTP, letter, "BATTLE RESULT", 1984, l05Y << 4, 3, 128);
                break;
            case OPT_SOUND_SETTING:
                SetTexture(shadeOTP, cmTexEnv, PRIO_TITLE_LOGO, 0);
                PrintFont32(shadeOTP, letter, "SOUND SETTING", 2112, l05Y << 4, 3, 128);
                break;
            case OPT_SCREEN_ADJUST:
                SetTexture(shadeOTP, cmTexEnv, PRIO_TITLE_LOGO, 0);
                PrintFont32(shadeOTP, letter, "SCREEN ADJUST", 1984, l05Y << 4, 3, 128);
                break;
            case OPT_MEM_CARD:
                useFont(&game_font);
                color(pFont->cols[COL_BLUE]);
                locate(-2160, (l05Y - 250) << 4);
                pstrZ(optMes[6][0], PRIO_TITLE_LOGO);
                i = (calcFontStrlen(optMes[6][0]) >> 4) + 8;
                locate((i - 135) << 4, (l05Y - 250) << 4);
                pstrZ(optMes[6][1], PRIO_TITLE_LOGO);
                break;
            case OPT_NAME_ENTRY:
                SetTexture(shadeOTP, cmTexEnv, PRIO_TITLE_LOGO, 0);
                PrintFont32(shadeOTP, letter, "NAME ENTRY", 2560, l05Y << 4, 3, 128);
                break;
            }

            prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_optfra00_tm2,
                    titleRc[Rom_titlerom_tim_optfra00_tm2].w, &li[8]);
            ttMakeTIM2Env(titleRc[Rom_titlerom_tim_optfra00_tm2].w, &env[4]);
            env[4].info.tex01e1.TFX = 0;
            env[4].info.tex01.TFX = 0;
            prims += ttPutKSprite2(shadeOTP, frm04, -5120, -4096, PRIO_TITLE_LOGO, &env[4], 0);
            prims += ttPutKSprite2(shadeOTP, &frm04[1], 0, -4096, PRIO_TITLE_LOGO, &env[4], 1);
            prims += ttPutKSprite2(shadeOTP, &frm04[2], -5120, 0, PRIO_TITLE_LOGO, &env[4], 2);
            prims += ttPutKSprite2(shadeOTP, &frm04[3], 0, 0, PRIO_TITLE_LOGO, &env[4], 3);

            ttAdd2OTZ(shadeOTZP, PRIO_TITLE_LOGO, prims);

            prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_optbubp0_tm2,
                    titleRc[Rom_titlerom_tim_optbubp0_tm2].w, &li[10]);
            ttMakeTIM2Env(titleRc[Rom_titlerom_tim_optbubp0_tm2].w, &env[5]);
            prims += ttPutKSprite(shadeOTP, &bub05, 3840 - bub05.xSize / 2,
                    (bubY << 4) - bub05.ySize / 2, PRIO_OPTION_BUB0, &env[5]);

            leafDeg += 11650;
            if (leafDeg > 0x100000) {
                // nothing under this test in the release
            }
            prims += transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_optgru00_tm2,
                    titleRc[Rom_titlerom_tim_optgru00_tm2].w, &li[12]);
            ttMakeTIM2Env(titleRc[Rom_titlerom_tim_optgru00_tm2].w, &env[6]);
            prims += ttPutKRSprite(shadeOTP, &leaf06, 1408, (f02Y - 24) << 4, PRIO_OPTION_BUB0, leafDeg, 256, 256,
                    &env[6]);
            ttAdd2OTZ(shadeOTZP, PRIO_OPTION_BUB0, prims);
        }

        if (optBgDisp != 2) {
            if (++bgOffsetY > 32) {
                bgOffsetY -= 32;
            }
            if (++bgOffsetX > 640) {
                bgOffsetX -= 640;
            }
        }

        switch (optLetterDisp) {
        case OPT_LETTER_NONE:
        default:
            break;
        case OPT_LETTER_MENU:
            useFont(&game_font);

            for (i = 0; i < 7; i++) {
                int dx;

                if (sel == i) {
                    optMesCurPosX[i] = MAX(optMesCurPosX[i] - 24, optMesEndPosX[i]);
                    color(pFont->cols[COL_RED]);
                    locate(optMesCurPosX[i] << 4, optMesPos[i].y << 4);
                    pstrZ(optMes[i][0], PRIO_OPTION_LETTER);
                    dx = (calcFontStrlen(optMes[i][0]) >> 4) + 8;
                    locate((optMesCurPosX[i] + dx) << 4, optMesPos[i].y << 4);
                    pstrZ(optMes[i][1], PRIO_OPTION_LETTER);
                    DispModeTutorial(tuto[0], i + 8, optTutoPos[i].x << 4, optTutoPos[i].y << 4, 15, 128, 0);
                } else {
                    optMesCurPosX[i] = MIN(optMesCurPosX[i] + 24, optMesPos[i].x);
                    color(pFont->cols[COL_BLUE]);
                    locate(optMesCurPosX[i] << 4, optMesPos[i].y << 4);
                    pstrZ(optMes[i][0], PRIO_OPTION_LETTER);
                    dx = (calcFontStrlen(optMes[i][0]) >> 4) + 8;
                    locate((optMesCurPosX[i] + dx) << 4, optMesPos[i].y << 4);
                    pstrZ(optMes[i][1], PRIO_OPTION_LETTER);
                }
            }
            if (sel == 7) {
                color(pFont->cols[COL_RED]);
                tutoID[0] = -1;
            } else {
                color(pFont->cols[COL_BLUE]);
            }
            locate(-448, 2432);
            pstrZ("EXIT", PRIO_OPTION_LETTER);

            color(pFont->cols[COL_BLUE]);
            locate(-3840, 3072);
            pstrZ("SELECT", PRIO_OPTION_LETTER);

            locate(1280, 3072);
            pstrZ("OK", PRIO_OPTION_LETTER);

            locate(2880, 3072);
            pstrZ("BACK", PRIO_OPTION_LETTER);

            dispButtonIcon(shadeOTP, tutoIcon, -123, 192, 12, 128, 14);
            dispButtonIcon(shadeOTP, &tutoIcon[1], 121, 195, 12, 128, 1);
            dispButtonIcon(shadeOTP, &tutoIcon[2], 252, 195, 12, 128, 3);
            ttAdd2OTZ(shadeOTZP, PRIO_OPTION_LETTER, 3);
            break;
        case OPT_LETTER_GA_SE:
            useFont(&game_font);

            if (subSel[0] == 0) {
                color(pFont->cols[COL_RED]);
            } else {
                color(pFont->cols[COL_BLUE]);
            }
            locate(-2944, -1280);
            pstrZ("MATCH POINT", PRIO_OPTION_LETTER);

            locate(640, -1280);
            switch (subSel0[0]) {
            case 0:
                pstrZ("1", PRIO_OPTION_LETTER);
                break;
            case 1:
                pstrZ("3", PRIO_OPTION_LETTER);
                break;
            case 2:
                pstrZ("5", PRIO_OPTION_LETTER);
                break;
            case 3:
                pstrZ("7", PRIO_OPTION_LETTER);
                break;
            }
            if (subSel[0] == 1) {
                color(pFont->cols[COL_RED]);
            } else {
                color(pFont->cols[COL_BLUE]);
            }
            locate(-2944, -256);
            pstrZ("GUIDE LINE", PRIO_OPTION_LETTER);

            locate(640, -256);
            switch (subSel0[1]) {
            case 1:
                pstrZ("ON", PRIO_OPTION_LETTER);
                break;
            case 0:
                pstrZ("OFF", PRIO_OPTION_LETTER);
                break;
            }
            if (subSel[0] == 2) {
                color(pFont->cols[COL_RED]);
            } else {
                color(pFont->cols[COL_BLUE]);
            }
            locate(-448, 2432);
            pstrZ("EXIT", PRIO_OPTION_LETTER);

            if (subSel[0] != 2) {
                DispModeTutorial(tuto[0], subSel[0] + 15, optTutoPos[subSel[0] + 7].x << 4,
                        optTutoPos[subSel[0] + 7].y << 4, 15, 128, 0);
            } else {
                tutoID[0] = -1;
            }

            color(pFont->cols[COL_BLUE]);
            locate(-3840, 3072);
            pstrZ("SELECT", PRIO_OPTION_LETTER);

            locate(2880, 3072);
            pstrZ("BACK", PRIO_OPTION_LETTER);

            dispButtonIcon(shadeOTP, tutoIcon, -129, 192, 12, 128, 12);
            dispButtonIcon(shadeOTP, &tutoIcon[2], 252, 195, 12, 128, 3);
            ttAdd2OTZ(shadeOTZP, PRIO_OPTION_LETTER, 2);
            break;
        case OPT_LETTER_CO_SE:
            useFont(&game_font);
            for (i = 0; i < 2; i++) {
                if (padConnectCheck(inkeyP[i])) {
                    for (j = 0; j < 8; j++) {
                        if (subSel[i] == j) {
                            color(pFont->cols[COL_RED]);
                        } else {
                            color(pFont->cols[COL_BLUE]);
                        }
                        locate(optConMesPosX[j][i] << 4,
                                optConMesPosYLimit[j][subSel[i] < j ? 1 : 0] << 4);
                        pstrZ(optConMes[j], PRIO_OPTION_LETTER);
                    }
                    locate((optConMesPosX[7][i] + 206) << 4,
                            optConMesPosYLimit[7][subSel[i] < 7 ? 1 : 0] << 4);
                    if (subSel0[i * 8 + 7]) {
                        pstrZ(" ON", PRIO_OPTION_LETTER);
                    } else {
                        pstrZ("OFF", PRIO_OPTION_LETTER);
                    }

                    if (subSel[i] < 8) {
                        DispModeTutorial(tuto[i], subSel[i] + 17, optTutoPos[i * 8 + 9 + subSel[i]].x << 4,
                                optTutoPos[i * 8 + 9 + subSel[i]].y << 4, 15, 128, i);
                    } else {
                        tutoID[i] = -1;
                    }
                    continue;
                }
                color(pFont->cols[COL_BLUE]);
                locate(optConMesPosX[5][i] << 4, 0);
                pstrZ("NO CONTROLLER", PRIO_OPTION_LETTER);
            }

            if (subSel[0] == 8 || subSel[1] == 8) {
                color(pFont->cols[COL_RED]);
            } else {
                color(pFont->cols[COL_BLUE]);
            }
            locate(-448, 2800);
            pstrZ("EXIT", PRIO_OPTION_LETTER);

            color(pFont->cols[COL_BLUE]);
            locate(-3840, 3072);
            pstrZ("SELECT", PRIO_OPTION_LETTER);

            locate(1280, 3072);
            pstrZ("OK", PRIO_OPTION_LETTER);

            locate(2880, 3072);
            pstrZ("BACK", PRIO_OPTION_LETTER);

            dispButtonIcon(shadeOTP, tutoIcon, -129, 192, 12, 128, 12);
            dispButtonIcon(shadeOTP, &tutoIcon[1], 121, 195, 12, 128, 1);
            dispButtonIcon(shadeOTP, &tutoIcon[2], 252, 195, 12, 128, 3);
            ttAdd2OTZ(shadeOTZP, PRIO_OPTION_LETTER, 3);
            break;
        case OPT_LETTER_SC_RA:
            useFont(&game_font);

            if (subSel[1] == 0) {
                if (subSel[0] < 4) {
                    color(pFont->cols[COL_RED]);
                } else {
                    color(pFont->cols[COL_BLUE]);
                }
                locate(-3136, -1696);
                pstrZ("1P PUZZLE", PRIO_OPTION_LETTER);

                if (subSel[0] >= 4 && subSel[0] < 8) {
                    color(pFont->cols[COL_RED]);
                } else {
                    color(pFont->cols[COL_BLUE]);
                }
                locate(-3136, 448);
                pstrZ("CPU BATTLE", PRIO_OPTION_LETTER);

                if (subSel[0] == 0) {
                    color(pFont->cols[COL_RED]);
                } else {
                    color(pFont->cols[COL_BLUE]);
                }
                locate(-320, -1696);
                pstrZ("NORMAL", PRIO_OPTION_LETTER);

                if (subSel[0] == 1) {
                    color(pFont->cols[COL_RED]);
                } else {
                    color(pFont->cols[COL_BLUE]);
                }
                locate(-320, -1184);
                pstrZ("CLASSIC", PRIO_OPTION_LETTER);

                if (subSel[0] == 2) {
                    color(pFont->cols[COL_RED]);
                } else {
                    color(pFont->cols[COL_BLUE]);
                }
                locate(-320, -672);
                pstrZ("NORMAL ANOTHER", PRIO_OPTION_LETTER);

                if (subSel[0] == 3) {
                    color(pFont->cols[COL_RED]);
                } else {
                    color(pFont->cols[COL_BLUE]);
                }
                locate(-320, -160);
                pstrZ("CLASSIC ANOTHER", PRIO_OPTION_LETTER);

                if (subSel[0] == 4) {
                    color(pFont->cols[COL_RED]);
                } else {
                    color(pFont->cols[COL_BLUE]);
                }
                locate(-320, 448);
                pstrZ("NORMAL", PRIO_OPTION_LETTER);

                if (subSel[0] == 5) {
                    color(pFont->cols[COL_RED]);
                } else {
                    color(pFont->cols[COL_BLUE]);
                }
                locate(-320, 960);
                pstrZ("EXPERT", PRIO_OPTION_LETTER);

                if (subSel[0] == 6) {
                    color(pFont->cols[COL_RED]);
                } else {
                    color(pFont->cols[COL_BLUE]);
                }
                locate(-320, 1472);
                pstrZ("NORMAL ANOTHER", PRIO_OPTION_LETTER);

                if (subSel[0] == 7) {
                    color(pFont->cols[COL_RED]);
                } else {
                    color(pFont->cols[COL_BLUE]);
                }
                locate(-320, 1984);
                pstrZ("EXPERT ANOTHER", PRIO_OPTION_LETTER);

                if (subSel[0] == 8) {
                    color(pFont->cols[COL_RED]);
                } else {
                    color(pFont->cols[COL_BLUE]);
                }
                locate(-448, 2560);
                pstrZ("EXIT", PRIO_OPTION_LETTER);

                color(pFont->cols[COL_BLUE]);
                locate(-3840, 3072);
                pstrZ("SELECT", PRIO_OPTION_LETTER);

                locate(1280, 3072);
                pstrZ("OK", PRIO_OPTION_LETTER);

                locate(2880, 3072);
                pstrZ("BACK", PRIO_OPTION_LETTER);

                dispButtonIcon(shadeOTP, tutoIcon, -129, 192, 12, 128, 12);
                dispButtonIcon(shadeOTP, &tutoIcon[1], 121, 195, 12, 128, 1);
                dispButtonIcon(shadeOTP, &tutoIcon[2], 252, 195, 12, 128, 3);
                ttAdd2OTZ(shadeOTZP, PRIO_OPTION_LETTER, 3);
            } else {
                color(pFont->cols[COL_BLUE]);
                locate(-3200, -1536);
                switch (subSel[0]) {
                case 0:
                    pstrZ("1P PUZZLE   NORMAL", PRIO_OPTION_LETTER);
                    break;
                case 1:
                    pstrZ("1P PUZZLE   CLASSIC", PRIO_OPTION_LETTER);
                    break;
                case 2:
                    pstrZ("1P PUZZLE   NORMAL ANOTHER", PRIO_OPTION_LETTER);
                    break;
                case 3:
                    pstrZ("1P PUZZLE   CLASSIC ANOTHER", PRIO_OPTION_LETTER);
                    break;
                case 4:
                    pstrZ("CPU BATTLE  NORMAL", PRIO_OPTION_LETTER);
                    break;
                case 5:
                    pstrZ("CPU BATTLE  EXPERT", PRIO_OPTION_LETTER);
                    break;
                case 6:
                    pstrZ("CPU BATTLE  NORMAL ANOTHER", PRIO_OPTION_LETTER);
                    break;
                case 7:
                    pstrZ("CPU BATTLE  EXPERT ANOTHER", PRIO_OPTION_LETTER);
                    break;
                }
                color(pFont->cols[COL_BLUE]);
                for (i = 0; i < 5; i++) {
                    char name[4];
                    char point[10];

                    name[3] = '\0';

                    locate(-3200, (i * 40 - 48) << 4);
                    pstrZ(rankNum[i], PRIO_OPTION_LETTER);

                    locate(-2112, (i * 40 - 48) << 4);
                    switch (subSel[0]) {
                    case 0:
                        strncpy(name, (char const *) &gameConfig.hs_HITORI_DE_normal[0][i].name, 3);
                        sprintf(point, "%09d PTS", gameConfig.hs_HITORI_DE_normal[0][i].score);
                        break;
                    case 1:
                        strncpy(name, (char const *) &gameConfig.hs_HITORI_DE_classic[0][i].name, 3);
                        sprintf(point, "%09d PTS", gameConfig.hs_HITORI_DE_classic[0][i].score);
                        break;
                    case 2:
                        strncpy(name, (char const *) &gameConfig.hs_HITORI_DE_normal[1][i].name, 3);
                        sprintf(point, "%09d PTS", gameConfig.hs_HITORI_DE_normal[1][i].score);
                        break;
                    case 3:
                        strncpy(name, (char const *) &gameConfig.hs_HITORI_DE_classic[1][i].name, 3);
                        sprintf(point, "%09d PTS", gameConfig.hs_HITORI_DE_classic[1][i].score);
                        break;
                    case 4:
                        strncpy(name, (char const *) &gameConfig.hs_CPU_TAISEN_normal[0][i].name, 3);
                        sprintf(point, "%09d PTS", gameConfig.hs_CPU_TAISEN_normal[0][i].score);
                        break;
                    case 5:
                        strncpy(name, (char const *) &gameConfig.hs_CPU_TAISEN_expert[0][i].name, 3);
                        sprintf(point, "%09d PTS", gameConfig.hs_CPU_TAISEN_expert[0][i].score);
                        break;
                    case 6:
                        strncpy(name, (char const *) &gameConfig.hs_CPU_TAISEN_normal[1][i].name, 3);
                        sprintf(point, "%09d PTS", gameConfig.hs_CPU_TAISEN_normal[1][i].score);
                        break;
                    case 7:
                        strncpy(name, (char const *) &gameConfig.hs_CPU_TAISEN_expert[1][i].name, 3);
                        sprintf(point, "%09d PTS", gameConfig.hs_CPU_TAISEN_expert[1][i].score);
                        break;
                    }
                    pstrZ(name, PRIO_OPTION_LETTER);
                    locate(0, (i * 40 - 48) << 4);
                    pstrZ(point, PRIO_OPTION_LETTER);
                }

                locate(-832, 2560);
                pstrZ("GO BACK", PRIO_OPTION_LETTER);
            }
            break;
        case OPT_LETTER_BA_RE:
            {
                int won;
                int lost;
                int prob;
                char str[12];

                useFont(&game_font);
                color(pFont->cols[COL_BLUE]);
                for (j = 0, k = 0; j < 10; j++) {
                    k += gameConfig.vsResultByChar[j][0][0];
                }
                sprintf(str, "1P WIN %03d", k);
                locate(-3968, -2304);
                pstrZ(str, PRIO_OPTION_LETTER);
                locate(-4736, -1792);
                pstrZ("WIN LOSE WIN%", PRIO_OPTION_LETTER);

                for (j = 0, k = 0; j < 10; j++) {
                    k += gameConfig.vsResultByChar[j][0][1];
                }
                sprintf(str, "2P WIN %03d", k);
                locate(1408, -2304);
                pstrZ(str, PRIO_OPTION_LETTER);
                locate(1408, -1792);
                pstrZ("WIN LOSE WIN%", PRIO_OPTION_LETTER);

                for (i = 0; i < 6; i++) {
                    if (i + subSel[0] < 10) {
                        locate(-4608, (i * 32 - 64) << 4);
                        won = gameConfig.vsResultByChar[i + subSel[0]][0][0];
                        lost = gameConfig.vsResultByChar[i + subSel[0]][1][0];
                        if (won + lost == 0) {
                            prob = 0;
                        } else {
                            prob = won * 100 / (won + lost);
                        }
                        sprintf(str, "%03d %03d %03d%%", won, lost, prob);
                        pstrZ(str, PRIO_OPTION_LETTER);

                        locate(calcFontStrlen(resultFactor[i + subSel[0]]) / -2, (i * 32 - 64) << 4);
                        pstrZ(resultFactor[i + subSel[0]], PRIO_OPTION_LETTER);

                        locate(1536, (i * 32 - 64) << 4);
                        won = gameConfig.vsResultByChar[i + subSel[0]][0][1];
                        lost = gameConfig.vsResultByChar[i + subSel[0]][1][1];
                        if (won + lost == 0) {
                            prob = 0;
                        } else {
                            prob = won * 100 / (won + lost);
                        }
                        sprintf(str, "%03d %03d %03d%%", won, lost, prob);
                        pstrZ(str, PRIO_OPTION_LETTER);
                    } else {
                        locate(-4608, (i * 32 - 64) << 4);
                        won = gameConfig.vsResultByMode[i + subSel[0] - 10][0][0];
                        lost = gameConfig.vsResultByMode[i + subSel[0] - 10][1][0];
                        if (won + lost == 0) {
                            prob = 0;
                        } else {
                            prob = won * 100 / (won + lost);
                        }
                        sprintf(str, "%03d %03d %03d%%", won, lost, prob);
                        pstrZ(str, PRIO_OPTION_LETTER);

                        locate(calcFontStrlen(resultFactor[i + subSel[0]]) / -2, (i * 32 - 64) << 4);
                        pstrZ(resultFactor[i + subSel[0]], PRIO_OPTION_LETTER);
                        if (i + subSel[0] == 12) {
                            locate(calcFontStrlen(resultFactor[i + 1 + subSel[0]]) / -2, ((i + 1) * 32 - 64) << 4);
                            pstrZ(resultFactor[i + 1 + subSel[0]], PRIO_OPTION_LETTER);
                        }
                        locate(1536, (i * 32 - 64) << 4);
                        won = gameConfig.vsResultByMode[i + subSel[0] - 10][0][1];
                        lost = gameConfig.vsResultByMode[i + subSel[0] - 10][1][1];
                        if (won + lost == 0) {
                            prob = 0;
                        } else {
                            prob = won * 100 / (won + lost);
                        }
                        sprintf(str, "%03d %03d %03d%%", won, lost, prob);
                        pstrZ(str, PRIO_OPTION_LETTER);
                    }
                }
            }
            locate(-3072, 2560);
            pstrZ("UP DOWN", PRIO_OPTION_LETTER);

            if (subSel[1] == 0) {
                color(pFont->cols[COL_RED]);
            } else {
                color(pFont->cols[COL_BLUE]);
            }
            locate(-128, 2560);
            pstrZ("EXIT", PRIO_OPTION_LETTER);

            if (subSel[1] == 1) {
                color(pFont->cols[COL_RED]);
            } else {
                color(pFont->cols[COL_BLUE]);
            }
            locate(1024, 2560);
            pstrZ("RESULT CLEAR", PRIO_OPTION_LETTER);

            color(pFont->cols[COL_BLUE]);
            locate(1280, 3072);
            pstrZ("OK", PRIO_OPTION_LETTER);

            locate(2880, 3072);
            pstrZ("BACK", PRIO_OPTION_LETTER);

            dispButtonIcon(shadeOTP, &tutoIcon[1], 121, 195, 12, 128, 1);
            dispButtonIcon(shadeOTP, &tutoIcon[2], 252, 195, 12, 128, 3);
            ttAdd2OTZ(shadeOTZP, PRIO_OPTION_LETTER, 2);
            break;
        case OPT_LETTER_SO_SE:
            useFont(&game_font);

            if (subSel[0] == 0) {
                color(pFont->cols[COL_RED]);
            } else {
                color(pFont->cols[COL_BLUE]);
            }
            locate(-3456, -2176);
            pstrZ("SOUND MODE", PRIO_OPTION_LETTER);

            locate(384, -2176);
            if (gameConfig.isMono == 1) {
                pstrZ("MONO", PRIO_OPTION_LETTER);
            } else {
                pstrZ("STEREO", PRIO_OPTION_LETTER);
            }

            if (subSel[0] == 1) {
                color(pFont->cols[COL_RED]);
            } else {
                color(pFont->cols[COL_BLUE]);
            }
            locate(-3456, -1408);
            pstrZ("BGM TEST", PRIO_OPTION_LETTER);

            locate(384, -1408);
            sprintf(posStr, "%02d", subSel0[1]);
            pstrZ(posStr, PRIO_OPTION_LETTER);

            if (subSel[0] == 2) {
                color(pFont->cols[COL_RED]);
            } else {
                color(pFont->cols[COL_BLUE]);
            }
            locate(-3456, -896);
            pstrZ("BGM VOLUME", PRIO_OPTION_LETTER);

            locate(3072, -896);
            sprintf(posStr, "%3d%%", gameConfig.bgmVolume * 100 / 255);
            pstrZ(posStr, PRIO_OPTION_LETTER);

            if (subSel[0] == 3) {
                color(pFont->cols[COL_RED]);
            } else {
                color(pFont->cols[COL_BLUE]);
            }
            locate(-3456, -128);
            pstrZ("SE TEST", PRIO_OPTION_LETTER);

            locate(384, -128);
            sprintf(posStr, "%02d", subSel0[3]);
            pstrZ(posStr, PRIO_OPTION_LETTER);

            if (subSel[0] == 4) {
                color(pFont->cols[COL_RED]);
            } else {
                color(pFont->cols[COL_BLUE]);
            }
            locate(-3456, 384);
            pstrZ("SE VOLUME", PRIO_OPTION_LETTER);

            locate(3072, 384);
            sprintf(posStr, "%3d%%", gameConfig.seVolume * 100 / 255);
            pstrZ(posStr, PRIO_OPTION_LETTER);

            if (subSel[0] == 5) {
                color(pFont->cols[COL_RED]);
            } else {
                color(pFont->cols[COL_BLUE]);
            }
            locate(-3456, 1152);
            pstrZ("CHARACTER", PRIO_OPTION_LETTER);

            locate(384, 1152);
            sprintf(posStr, "%s", voiceTestName[subSel0[5]]);
            pstrZ(posStr, PRIO_OPTION_LETTER);

            if (subSel[0] == 6) {
                color(pFont->cols[COL_RED]);
            } else {
                color(pFont->cols[COL_BLUE]);
            }
            locate(-3456, 1664);
            pstrZ("VOICE TEST", PRIO_OPTION_LETTER);

            locate(384, 1664);
            sprintf(posStr, "%02d", subSel0[6]);
            pstrZ(posStr, PRIO_OPTION_LETTER);

            if (subSel[0] == 7) {
                color(pFont->cols[COL_RED]);
            } else {
                color(pFont->cols[COL_BLUE]);
            }
            locate(-3456, 2176);
            pstrZ("VOICE VOLUME", PRIO_OPTION_LETTER);

            locate(3072, 2176);
            sprintf(posStr, "%3d%%", gameConfig.voiceVolume * 100 / 255);
            pstrZ(posStr, PRIO_OPTION_LETTER);

            if (subSel[0] == 8) {
                color(pFont->cols[COL_RED]);
            } else {
                color(pFont->cols[COL_BLUE]);
            }
            locate(-448, 2944);
            pstrZ("EXIT", PRIO_OPTION_LETTER);

            if (subSel[0] < 8) {
                DispModeTutorial(tuto[0], subSel[0] + 25, optTutoPos[subSel[0] + 25].x << 4,
                        optTutoPos[subSel[0] + 25].y << 4, 15, 128, 0);
            } else {
                tutoID[0] = -1;
            }

            color(pFont->cols[COL_BLUE]);
            locate(-3840, 3072);
            pstrZ("SELECT", PRIO_OPTION_LETTER);

            locate(1280, 3072);
            pstrZ("OK", PRIO_OPTION_LETTER);

            locate(2880, 3072);
            pstrZ("BACK", PRIO_OPTION_LETTER);

            dispButtonIcon(shadeOTP, tutoIcon, -129, 192, 12, 128, 12);
            dispButtonIcon(shadeOTP, &tutoIcon[1], 121, 195, 12, 128, 1);
            dispButtonIcon(shadeOTP, &tutoIcon[2], 252, 195, 12, 128, 3);
            ttAdd2OTZ(shadeOTZP, PRIO_OPTION_LETTER, 3);
            break;
        case OPT_LETTER_SC_AD:
            useFont(&game_font);
            color(pFont->cols[COL_BLUE]);
            locate(-2816, -256);
            sprintf(posStr, "X%3d", (char) (gameConfig.screenOffsetX / 2));
            pstrZ(posStr, PRIO_OPTION_LETTER);

            locate(1792, -256);
            sprintf(posStr, "Y%3d", -gameConfig.screenOffsetY);
            pstrZ(posStr, PRIO_OPTION_LETTER);

            locate(-2944, 768);
            pstrZ("MOVE", PRIO_OPTION_LETTER);
            locate(-768, 768);
            pstrZ("DEFAULT", PRIO_OPTION_LETTER);
            locate(2048, 768);
            pstrZ("OK", PRIO_OPTION_LETTER);
            break;
        case OPT_LETTER_ME_CA:
            useFont(&game_font);
            if (subSel[0] == 0) {
                color(pFont->cols[COL_RED]);
            } else {
                color(pFont->cols[COL_BLUE]);
            }
            locate(-2688, -1408);
            pstrZ("DATA LOAD", PRIO_OPTION_LETTER);

            if (subSel[0] == 1) {
                color(pFont->cols[COL_RED]);
            } else {
                color(pFont->cols[COL_BLUE]);
            }
            locate(-2688, -384);
            pstrZ("DATA SAVE", PRIO_OPTION_LETTER);

            if (subSel[0] == 2) {
                color(pFont->cols[COL_RED]);
            } else {
                color(pFont->cols[COL_BLUE]);
            }
            locate(-2688, 640);
            pstrZ("AUTO SAVE", PRIO_OPTION_LETTER);
            locate(128, 640);
            if (gameConfig.withAutoSave == 1) {
                pstrZ("ON", PRIO_OPTION_LETTER);
            } else {
                pstrZ("OFF", PRIO_OPTION_LETTER);
            }
            if (subSel[0] == 3) {
                color(pFont->cols[COL_RED]);
            } else {
                color(pFont->cols[COL_BLUE]);
            }
            locate(-448, 2432);
            pstrZ("EXIT", PRIO_OPTION_LETTER);

            if (subSel[0] < 3) {
                DispModeTutorial(tuto[0], subSel[0] + 33, optTutoPos[subSel[0] + 33].x << 4,
                        optTutoPos[subSel[0] + 33].y << 4, 15, 128, 0);
            } else {
                tutoID[0] = -1;
            }

            color(pFont->cols[COL_BLUE]);
            locate(-3840, 3072);
            pstrZ("SELECT", PRIO_OPTION_LETTER);

            locate(1280, 3072);
            pstrZ("OK", PRIO_OPTION_LETTER);

            locate(2880, 3072);
            pstrZ("BACK", PRIO_OPTION_LETTER);

            dispButtonIcon(shadeOTP, tutoIcon, -129, 192, 12, 128, 12);
            dispButtonIcon(shadeOTP, &tutoIcon[1], 121, 195, 12, 128, 1);
            dispButtonIcon(shadeOTP, &tutoIcon[2], 252, 195, 12, 128, 3);
            ttAdd2OTZ(shadeOTZP, PRIO_OPTION_LETTER, 3);
            break;
        case OPT_LETTER_NA_EN:
            useFont(&game_font);
            color(pFont->cols[COL_BLUE]);
            locate(-3200, -1344);
            pstrZ(rankNum[myRank], PRIO_OPTION_LETTER);

            if (entName[0] > '\0') {
                locate(-2048, -1344);
                pstrZ(entName + 2, PRIO_OPTION_LETTER);
            }

            if (entName[0] >= 2) {
                locate(-1792, -1344);
                pstrZ(entName + 4, PRIO_OPTION_LETTER);
            }

            if (entName[0] > 2) {
                locate(-1536, -1344);
                pstrZ(entName + 6, PRIO_OPTION_LETTER);
            }

            if (namePos.y != 4) {
                switch (entName[0]) {
                case 0:
                    locate(-2048, -1344);
                    pstrZ((unsigned char *) &nameEntryTable[nameNumber], PRIO_OPTION_LETTER);
                    break;
                case 1:
                    locate(-1792, -1344);
                    pstrZ((unsigned char *) &nameEntryTable[nameNumber], PRIO_OPTION_LETTER);
                    break;
                case 2:
                case 3:
                    locate(-1536, -1344);
                    pstrZ((unsigned char *) &nameEntryTable[nameNumber], PRIO_OPTION_LETTER);
                    break;
                }
            }
            {
                char ptsStr[14];

                sprintf(ptsStr, "%09d pts", getScore());
                locate(-128, -1344);
                pstrZ(ptsStr, PRIO_OPTION_LETTER);
            }

            for (i = 0; i < 45; i++) {
                if (i == nameNumber) {
                    color(pFont->cols[COL_RED]);
                } else {
                    color(pFont->cols[COL_BLUE]);
                }
                if (i == 44) {
                    locate(-256, 2464);
                } else if (i == 8 || i == 36 || i == 39) {
                    locate((i % 11 * 40 - 204) << 4, (i / 11 * 40 - 24) << 4);
                } else if (i == 12 || i == 22) {
                    locate((i % 11 * 40 - 210) << 4, (i / 11 * 40 - 24) << 4);
                } else {
                    locate((i % 11 * 40 - 208) << 4, (i / 11 * 40 - 24) << 4);
                }
                pstrZ((unsigned char *) &nameEntryTable[i], PRIO_OPTION_LETTER);
            }

            break;
        case OPT_LETTER_SC_R2:
        case OPT_LETTER_SC_R3:
            useFont(&game_font);
            color(pFont->cols[COL_BLUE]);
            for (i = 0; i < 5; i++) {
                char name[4];
                char point[10];

                name[3] = '\0';

                locate(-3200, curRankY[i] << 4);
                pstrZ(rankNum[i], PRIO_OPTION_LETTER);

                locate(-2112, curRankY[i] << 4);
                strncpy(name, (char const *) &rankData[i].name, 3);
                sprintf(point, "%09d PTS", rankData[i].score);
                pstrZ(name, PRIO_OPTION_LETTER);
                locate(0, curRankY[i] << 4);
                pstrZ(point, PRIO_OPTION_LETTER);
            }
            locate(-3200, curRankY[5] << 4);

            switch (optMode == OPT_SCORE_RANKING2 ? getGameMode() : rankCount) {
            case 0:
                pstrZ("1P PUZZLE   NORMAL", PRIO_OPTION_LETTER);
                break;
            case 1:
                pstrZ("1P PUZZLE   CLASSIC", PRIO_OPTION_LETTER);
                break;
            case 2:
                pstrZ("1P PUZZLE   NORMAL ANOTHER", PRIO_OPTION_LETTER);
                break;
            case 3:
                pstrZ("1P PUZZLE   CLASSIC ANOTHER", PRIO_OPTION_LETTER);
                break;
            case 4:
                pstrZ("CPU BATTLE  NORMAL", PRIO_OPTION_LETTER);
                break;
            case 5:
                pstrZ("CPU BATTLE  EXPERT", PRIO_OPTION_LETTER);
                break;
            case 6:
                pstrZ("CPU BATTLE  NORMAL ANOTHER", PRIO_OPTION_LETTER);
                break;
            case 7:
                pstrZ("CPU BATTLE  EXPERT ANOTHER", PRIO_OPTION_LETTER);
                break;
            }
            if (clock > 300) {
                if (optMode == OPT_SCORE_RANKING3) {
                    if (rankCount & 1) {
                        optStatus = 4;
                    } else {
                        rankData = getRankingData(++rankCount + 1);
                        clock = 0;
                    }
                } else {
                    optStatus = 4;
                }
            }
            break;
        }

        ttDelayTask(1);
    }
}

/*
================
startOpt

Returns when the options are left.
================
*/
void startOpt(void)
{
    optStatus = 0;

    ttStartTask(TGROUP, optCtrlTask, 0, 8192, TPRIO);
}

/*
================
startNameEntry
================
*/
void startNameEntry(void)
{
    int i;
    int mode;

    if (gameStatus.mode == HITORI_DE_PUZZLE && gameStatus.submode == SM_TRAINING) {
        return;
    }

    if (gameStatus.mode == FUTARI_DE_TAISEN) {
        if (gameStatus.isChain) {
            mode = 2;
        } else if (gameStatus.submode == SM_EXPERT) {
            mode = 1;
        } else {
            mode = 0;
        }

        for (i = 0; i < 10; i++) {
            gameConfig.vsResultByChar[CharChgTbl[i]][0][0] += gameStatus.FUTARI_DE_TAISEN_result[0][0][i];

            gameConfig.vsResultByChar[CharChgTbl[i]][1][0] += gameStatus.FUTARI_DE_TAISEN_result[0][1][i];

            gameConfig.vsResultByChar[CharChgTbl[i]][0][1] += gameStatus.FUTARI_DE_TAISEN_result[1][0][i];

            gameConfig.vsResultByChar[CharChgTbl[i]][1][1] += gameStatus.FUTARI_DE_TAISEN_result[1][1][i];
        }

        gameConfig.vsResultByMode[mode][0][0] += gameStatus.vsTotalWin[0];

        gameConfig.vsResultByMode[mode][0][1] += gameStatus.vsTotalWin[1];

        gameConfig.vsResultByMode[mode][1][1] += gameStatus.vsTotalWin[0];

        gameConfig.vsResultByMode[mode][1][0] += gameStatus.vsTotalWin[1];
    } else {
        transDelayFunc = NULL;
        loadTitle2();
        optStatus = 0;
        optBgDisp = 1;
        optBgmStartFlag = 1;
        ttStartTask(TGROUP, optBgmStartTask, 13, 8192, TPRIO);
        while (optBgmStartFlag) {
            ttDelayTask(1);
        }
        ttStartTask(TGROUP, optCtrlTask, 1, 8192, TPRIO);
        while (optStatus != 4) {
            ttDelayTask(1);
        }
        freeTitle2();
        stopBgm(BGM_NAME);
        ttDelayTask(5);
        transDelayFunc = nowLoading;
    }
}

/*
================
startRanking
================
*/
void startRanking(int mode)
{
    transDelayFunc = NULL;
    loadTitle2();
    optStatus = 0;
    optBgDisp = 1;
    ttStartTask(TGROUP, optCtrlTask, mode + 2, 8192, TPRIO);
    while (optStatus != 4) {
        ttDelayTask(1);
    }
    freeTitle2();
    transDelayFunc = nowLoading;
}
