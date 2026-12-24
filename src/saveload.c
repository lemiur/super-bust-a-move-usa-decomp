// saveload.c -- the save files, and the messages on the screen around them

#include "common.h"

static sceVu0IVECTOR bgcolor[4] = {
    { 128 },
    { 0, 128 },
    { 0, 0, 128 },
    { 128, 128, 128 }
};
static sceVu0FVECTOR lightdir[3] = {
    { 0.5f, 0.5f, 0.5f },
    { 0.0f, -0.4f, -0.1f },
    { -0.5f, -0.5f, 0.5f }
};
static sceVu0FVECTOR lightcolor[3] = {
    { 0.48f, 0.48f, 0.03f },
    { 0.5f, 0.33f, 0.2f },
    { 0.14f, 0.14f, 0.38f }
};
static sceVu0FVECTOR ambient = { 0.5f, 0.5f, 0.5f };
static char *MCardName[64] = {
    "BASLUS-20115SPB", "BASLUS-20115SPB/BASLUS-20115SPB", "BASLUS-20115SPB/icon.sys", "BASLUS-20115SPB/bub01.ico",
    "BASLUS-20115SPB/bur01.ico", "BASLUS-20115SPB/bur01.ico"
};
static char *MCardChkName[] = { "BASLUS-20115SPB", "icon.sys", "bub01.ico", "bur01.ico", "bur01.ico" };
static const int MCardChkSize[] = { 914, 964, 70276, 54724 };
static char *pDataPtr;
static int iDataSize;
ttKMONOPLANE fadebg;
static sceMcTblGetDir getDirTbl[18];
static ttKSPRITE mesPrim[7];
static ttTIM2_ENV mesEnv[2];
static sceGsLoadImage mesLi[4];
static SEMI_TRANS_ENV semi_env;
static SEMI_TRANS_ENV semi_env2;
static GameConfig loadBuffer;
static sceMcIconSys iconSys;
static TTMCardCardData *cardSts;
RomCtrl *mcardRc;
int mesID;
static int getPadYesNoFlag;
static int getPadCancelTaskFlag;
static int getPadButtonTaskFlag;
static int cardFree;
static int autoLoadTaskFlag;
int manualLoadTaskFlag;
int saveTaskFlag;

/*
================
MCardTest
================
*/
TTMCardCardData *MCardTest(void)
{
    TTMCardCardData *pCardData;

    while (!ttMCardChkCardData(0, 0)) {
        ttDelayTask(1);
    }

    while (!ttMCardSync()) {
        ttDelayTask(1);
    }
    pCardData = ttMCardGetCardData(0, 0);
    return pCardData;
}

/*
================
MCardExistDir
================
*/
int MCardExistDir(char *name)
{
    int rt;

    while (!ttMCardGetDir(0, 0, name, getDirTbl, 0, 18)) {
        ttDelayTask(1);
    }

    while (1) {
        ttDelayTask(1);

        rt = ttMCardSync();

        if (rt == 1) {
            if (ttMCardGetResultParam() > 0) {
                return 1;
            } else {
                return 0;
            }
        } else if (rt == 2) {
            return -1;
        }
    }
}

/*
================
MCardExistFile

Which of the four files of a save exist: a bit for each, or -1 after an error.
================
*/
int MCardExistFile(char *name)
{
    int i;
    int j;
    int rt;
    int fileNum;
    int existFlag = 0;
    char path[256];

    strcpy(path, name);
    strcat(path, "/*");

    rt = MCardExistDir(path);

    if (rt == 0) {
        return 0;
    }
    if (rt == -1) {
        return -1;
    }

    fileNum = ttMCardGetResultParam();

    for (i = 0; i < fileNum; i++) {
        for (j = 0; j < 4; j++) {
            if ((getDirTbl + i)->FileSizeByte != MCardChkSize[j]) {
                continue;
            }
            if (!strcmp((char const *) &getDirTbl[i].EntryName, MCardChkName[j])) {
                existFlag |= 1 << j;
            }
        }
    }

    return existFlag;
}

/*
================
MCardMkdir
================
*/
int MCardMkdir(char *dirName)
{
    int rt;

    while (!ttMCardMkdir(0, 0, dirName)) {
        ttDelayTask(1);
    }

    while (1) {
        ttDelayTask(1);
        rt = ttMCardSync();
        if (rt == 1) {
            return 0;
        } else if (rt == 2) {
            return 1;
        }
    }
}

/*
================
setDataBuffer
================
*/
void setDataBuffer(char *ptr, int size)
{
    pDataPtr = ptr;
    iDataSize = size;
    return;
}

/*
================
clearDataBuffer
================
*/
void clearDataBuffer(int coid)
{
    pDataPtr = NULL;
    iDataSize = 0;
    return;
}

/*
================
MCardWriteWS

Writes a file with checksums.
================
*/
int MCardWriteWS(int status)
{
    int rt;

    if (!pDataPtr) {
        return 1;
    }

    while (!ttMCardSumWriteFile(0, 0, MCardName[1], pDataPtr, iDataSize, status)) {
        ttDelayTask(1);
    }

    while (1) {
        ttDelayTask(1);
        rt = ttMCardSync();
        if (rt == 1) {
            return 0;
        } else if (rt == 2) {
            return 1;
        }
    }
}

/*
================
MCardReadWS
================
*/
int MCardReadWS(void)
{
    int rt;

    if (!pDataPtr) {
        return 1;
    }

    while (!ttMCardSumReadFile(0, 0, MCardName[1], pDataPtr, iDataSize)) {
        ttDelayTask(1);
    }

    while (1) {
        ttDelayTask(1);
        rt = ttMCardSync();
        if (rt == 1) {
            return 0;
        } else if (rt == 2) {
            return 1;
        }
    }
}

/*
================
MCardWriteNS

Writes a file without checksums.
================
*/
int MCardWriteNS(char *name)
{
    int rt;

    if (!pDataPtr) {
        return 1;
    }
    while (!ttMCardCreateFile(0, 0, name, pDataPtr, iDataSize)) {
        ttDelayTask(1);
    }
    while (1) {
        ttDelayTask(1);
        rt = ttMCardSync();
        if (rt == 1) {
            return 0;
        } else if (rt == 2) {
            return 1;
        }
    }
}

/*
================
MCformat
================
*/
int MCformat(void)
{
    int rt;

    while (!ttMCardFormat(0, 0)) {
        ttDelayTask(1);
    }
    while (1) {
        ttDelayTask(1);
        rt = ttMCardSync();
        if (rt == 1) {
            return 0;
        } else if (rt == 2) {
            return 1;
        }
    }
}

/*
================
MCardSave

The save without any messages.
================
*/
int MCardSave(void)
{
    int rt;

    setDataBuffer((char *) &gameConfig, 452);

    cardSts = MCardTest();

    if (cardSts->type != 2) {
        return 1;
    }

    if (cardSts->free < iDataSize * 2 + 10) {
        return 1;
    }

    if (cardSts->format == 0) {
        return 1;
    }

    rt = MCardExistDir(MCardName[0]);

    if (rt == 0) {
        MCardMkdir(MCardName[0]);
    } else if (rt == -1) {
        return 1;
    } else {
        rt = MCardExistFile(MCardName[0]);

        if (rt == 15) {
            MCardWriteWS(0);
            return 0;
        } else if (rt == -1) {
            return 1;
        }
    }
    initRomCtrl(RF_mcardrom, &mcardRc);
    loadRomFile(RF_mcardrom, NULL, mcardRc);

    MCardWriteWS(1);

    ttMCardSetMcIcon(&iconSys, 96, bgcolor[0], lightdir[0], lightcolor[0], ambient,
            "Ｓｕｐｅｒ　　　　　　　　　　　　　　　　Ｂｕｓｔ－Ａ－Ｍｏｖｅ", 32,
            &MCardChkName[2]);

    setDataBuffer((char *) &iconSys, 964);
    MCardWriteNS(MCardName[2]);

    setDataBuffer((char *) mcardRc->param[0], 70276);
    MCardWriteNS(MCardName[3]);

    setDataBuffer((char *) mcardRc[Rom_mcardrom_ico_bur01_ico].param[0], 54724);
    MCardWriteNS(MCardName[4]);

    freeRomFile(RF_mcardrom);

    freeRomCtrl(RF_mcardrom, &mcardRc);

    return 0;
}

static const sXY dispMesTbl[] = {
    { 0, 0 },
    { 576, 192 },
    { 576, 128 },
    { 416, 128 },
    { 352, 64 },
    { 576, 224 },
    { 576, 256 },
    { 576, 416 },
    { 544, 160 },
    { 576, 192 },
    { 416, 96 },
    { 480, 96 },
    { 288, 64 },
    { 384, 128 },
    { 544, 160 },
    { 544, 160 },
    { 576, 128 },
    { 544, 128 },
    { 352, 96 },
    { 576, 160 },
    { 480, 160 },
    { 384, 128 },
    { 416, 64 },
    { 576, 160 },
    { 576, 384 },
    { 576, 128 },
    { 576, 160 },
    { 288, 64 },
    { 576, 256 }
};

static const int dispMesFile[] = {
    -1, Rom_mcardrom_tim_memmes01_tm2, Rom_mcardrom_tim_memmes02_tm2, Rom_mcardrom_tim_memmes03_tm2,
    Rom_mcardrom_tim_memmes04_tm2, Rom_mcardrom_tim_memmes05_tm2, Rom_mcardrom_tim_memmes06_tm2,
    Rom_mcardrom_tim_memmes07_tm2, Rom_mcardrom_tim_memmes08_tm2, Rom_mcardrom_tim_memmes09_tm2,
    Rom_mcardrom_tim_memmes10_tm2, Rom_mcardrom_tim_memmes11_tm2, Rom_mcardrom_tim_memmes12_tm2,
    Rom_mcardrom_tim_memmes13_tm2, Rom_mcardrom_tim_memmes14_tm2, Rom_mcardrom_tim_memmes15_tm2,
    Rom_mcardrom_tim_memmes16_tm2, Rom_mcardrom_tim_memmes17_tm2, Rom_mcardrom_tim_memmes18_tm2,
    Rom_mcardrom_tim_memmes19_tm2, Rom_mcardrom_tim_memmes20_tm2, Rom_mcardrom_tim_memmes21_tm2,
    Rom_mcardrom_tim_memmes22_tm2, Rom_mcardrom_tim_memmes23_tm2, Rom_mcardrom_tim_memmes24_tm2,
    Rom_mcardrom_tim_memmes25_tm2, Rom_mcardrom_tim_memmes26_tm2, Rom_mcardrom_tim_memmes27_tm2,
    Rom_mcardrom_tim_memmes28_tm2
};

/*
================
getPadYesNoTask

Lets the player choose yes or no while a message is shown.
================
*/
void getPadYesNoTask(int pad)
{
    while (getPadYesNoFlag < 2) {
        if (inkeyP[pad]->just & PADdetermine) {
            SE_ON(SE_DETERMINE);
            getPadYesNoFlag += 2;
            break;
        } else if (inkeyP[pad]->just & 0x8000) {
            if (getPadYesNoFlag == 0) {
                SE_ON(SE_CURSOR);
                getPadYesNoFlag = 1;
            }
        } else if (inkeyP[pad]->just & 0x2000) {
            if (getPadYesNoFlag == 1) {
                SE_ON(SE_CURSOR);
                getPadYesNoFlag = 0;
            }
        }
        ttDelayTask(1);
    }
}

/*
================
startPadYesNo
================
*/
void startPadYesNo(int pad, int defdir)
{
    getPadYesNoFlag = defdir;
    ttStartTask(TGROUP, getPadYesNoTask, pad, 0x1000, TPRIO);
}

/*
================
getPadCancelTask
================
*/
void getPadCancelTask(int pad)
{
    while (getPadCancelTaskFlag) {
        if (inkeyP[pad]->just & PADcancel) {
            SE_ON(SE_CANCEL);
            break;
        }
        ttDelayTask(1);
    }
    getPadCancelTaskFlag = 0;
}

/*
================
startGetPadCancel
================
*/
void startGetPadCancel(int pad)
{
    getPadCancelTaskFlag = 1;
    ttStartTask(TGROUP, getPadCancelTask, pad, 0x1000, TPRIO);
}

/*
================
stopGetPadCancel
================
*/
void stopGetPadCancel(void)
{
    getPadCancelTaskFlag = 0;
}

/*
================
getPadButtonTask
================
*/
void getPadButtonTask(int pad)
{
    while (getPadButtonTaskFlag) {
        if (inkeyP[pad]->just & (PADdetermine | PADcancel)) {
            SE_ON(SE_DETERMINE);
            break;
        }
        ttDelayTask(1);
    }
    getPadButtonTaskFlag = 0;
}

/*
================
startGetPadButton
================
*/
void startGetPadButton(int pad)
{
    getPadButtonTaskFlag = 1;
    ttStartTask(TGROUP, getPadButtonTask, pad, 0x1000, TPRIO);
}

/*
================
stopGetPadButton
================
*/
void stopGetPadButton(void)
{
    getPadButtonTaskFlag = 0;
}

/*
================
dispYesNo
================
*/
void dispYesNo(int x, int y, int w)
{
    int prims = 0;

    mesPrim[1].xSize = 896;
    mesPrim[1].ySize = 384;
    mesPrim[1].u0 = 2560;
    mesPrim[1].v0 = 0;
    mesPrim[1].u1 = 3456;
    mesPrim[1].v1 = 384;
    mesPrim[1].alpha = getPadYesNoFlag & 1 ? 128 : 64;
    mesPrim[1].prim = 64;

    mesPrim[2].xSize = 640;
    mesPrim[2].ySize = 384;
    mesPrim[2].u0 = 3456;
    mesPrim[2].v0 = 0;
    mesPrim[2].u1 = 4096;
    mesPrim[2].v1 = 384;
    mesPrim[2].alpha = getPadYesNoFlag & 1 ? 64 : 128;
    mesPrim[2].prim = 64;

    prims = transTitleTex(shadeOTP, mcardRc, Rom_mcardrom_tim_memmes_a_tm2, mcardRc[Rom_mcardrom_tim_memmes_a_tm2].w,
            &mesLi[2]);
    ttMakeTIM2Env(mcardRc[Rom_mcardrom_tim_memmes_a_tm2].w, &mesEnv[1]);
    mesEnv[1].info.tex01e1.TFX = 0;
    mesEnv[1].info.tex01.TFX = 0;
    prims += ttPutKSprite(shadeOTP, &mesPrim[1], x << 4, y << 4, 65286, &mesEnv[1]);
    prims += ttPutKSprite(shadeOTP, &mesPrim[2], (x + w) << 4, y << 4, 65286, &mesEnv[1]);
    ttAdd2OTZ(shadeOTZP, 65286, prims);
}

/*
================
dispNum
================
*/
void dispNum(int x, int y, int num, int buf)
{
    int prims = 0;
    int num0[3];
    int i;

    num0[0] = num / 100;
    num0[1] = num % 100 / 10;
    num0[2] = num % 10;

    for (i = 0; i < 3; i++) {
        mesPrim[i + 1 + buf * 3].xSize = 256;
        mesPrim[i + 1 + buf * 3].ySize = 384;
        mesPrim[i + 1 + buf * 3].u0 = ((((num0[i] + 9) % 10) << 4) << 4);
        mesPrim[i + 1 + buf * 3].v0 = 0;
        mesPrim[i + 1 + buf * 3].u1 = (((((num0[i] + 9) % 10) << 4) + 16) << 4);
        mesPrim[i + 1 + buf * 3].v1 = 384;
        mesPrim[i + 1 + buf * 3].alpha = 128;
        mesPrim[i + 1 + buf * 3].prim = 64;
    }
    prims = transTitleTex(shadeOTP, mcardRc, Rom_mcardrom_tim_memmes_a_tm2, mcardRc[Rom_mcardrom_tim_memmes_a_tm2].w,
            &mesLi[2]);
    ttMakeTIM2Env(mcardRc[Rom_mcardrom_tim_memmes_a_tm2].w, &mesEnv[1]);
    mesEnv[1].info.tex01e1.TFX = 0;
    mesEnv[1].info.tex01.TFX = 0;
    if (num0[0]) {
        prims += ttPutKSprite(shadeOTP, &mesPrim[buf * 3 + 1], x << 4, y << 4, 65286, &mesEnv[1]);
    }
    if ((num0[0] | num0[1]) != 0) {
        prims += ttPutKSprite(shadeOTP, &mesPrim[buf * 3 + 2], (x + 16) << 4, y << 4, 65286, &mesEnv[1]);
    }
    prims += ttPutKSprite(shadeOTP, &mesPrim[buf * 3 + 3], (x + 32) << 4, y << 4, 65286, &mesEnv[1]);
    ttAdd2OTZ(shadeOTZP, 65286, prims);
}

/*
================
dispMessageTask

Shows message mes until stopMessage.
================
*/
void dispMessageTask(int mes)
{
    int prims;

    mesID = mes;
    while (mesID) {
        mesPrim[0].xSize = dispMesTbl[mesID].x << 4;
        mesPrim[0].ySize = dispMesTbl[mesID].y << 4;
        mesPrim[0].u0 = 0;
        mesPrim[0].v0 = 0;
        mesPrim[0].u1 = dispMesTbl[mesID].x << 4;
        mesPrim[0].v1 = dispMesTbl[mesID].y << 4;
        mesPrim[0].alpha = 128;
        mesPrim[0].prim = 64;

        prims = transTitleTex(shadeOTP, mcardRc, dispMesFile[mesID], mcardRc[dispMesFile[mesID]].w, mesLi);
        ttMakeTIM2Env(mcardRc[dispMesFile[mesID]].w, mesEnv);
        mesEnv[0].info.tex01e1.TFX = 0;
        mesEnv[0].info.tex01.TFX = 0;
        prims += setSemiTrans(shadeOTP, &semi_env, SEMI_CROSS);
        prims += ttPutKSprite(shadeOTP, mesPrim, -(mesPrim[0].xSize / 2), -(mesPrim[0].ySize / 2),
                65285, mesEnv);
        ttAdd2OTZ(shadeOTZP, 65285, prims);

        switch (mesID) {
        case 15:
            dispYesNo(-144, 36, 224);
            break;
        case 20:
            dispYesNo(-144, 36, 224);
            break;
        case 24:
            dispNum(-144, 146, 129 - cardFree, 1);
            break;
        }

        ttDelayTask(1);
    }
}

/*
================
startMessage
================
*/
void startMessage(int mes)
{
    if (mesID == 0) {
        ttStartTask(TGROUP, dispMessageTask, mes, 8192, TPRIO);
    } else {
        mesID = mes;
    }
}

/*
================
stopMessage
================
*/
void stopMessage(void)
{
    mesID = 0;
}

/*
================
autoLoadTask

At the start of the game: loads without a question when there is a save.
================
*/
void autoLoadTask(void)
{
    int i;
    int ret;
    int ret2;    // unused in the original as well

    autoLoadTaskFlag = 1;

    initRomCtrl(RF_mcardrom, &mcardRc);
    loadRomFile(RF_mcardrom, NULL, mcardRc);

    while (autoLoadTaskFlag) {
        switch (autoLoadTaskFlag) {
        case 1:
            cardSts = MCardTest();
            autoLoadTaskFlag = 2;
            break;
        case 2:
            if (cardSts->type != 2) {
                autoLoadTaskFlag = 8;
            } else {
                autoLoadTaskFlag = 3;
            }
            break;
        case 3:
            if (cardSts->format == 0) {
                autoLoadTaskFlag = 9;
            } else {
                autoLoadTaskFlag = 4;
            }
            break;
        case 4:
            ret = MCardExistDir(MCardName[0]);

            if (ret == 0) {
                autoLoadTaskFlag = 10;
            } else if (ret == -1) {
                autoLoadTaskFlag = 6;
            } else {
                ret = MCardExistFile(MCardName[0]);

                if (ret == -1) {
                    autoLoadTaskFlag = 6;
                } else if (ret & 1) {
                    autoLoadTaskFlag = 5;
                } else {
                    autoLoadTaskFlag = 6;
                }
            }
            break;
        case 5:
            setDataBuffer((char *) &loadBuffer, 452);
            ret = MCardReadWS();
            if (ret == 1) {
                autoLoadTaskFlag = 6;
            } else {
                startMessage(2);
                autoLoadTaskFlag = 7;
            }

            break;
        case 6:
            startMessage(3);
            startGetPadCancel(0);
            for (i = 0; i < 40; i++) {
                ttDelayTask(1);
                cardSts = MCardTest();

                if (cardSts->type == 0) {
                    break;
                }

                if (getPadCancelTaskFlag == 0) {
                    break;
                }
            }
            stopGetPadCancel();
            stopMessage();
            autoLoadTaskFlag = 0;
            break;
        case 7:
            memcpy(&gameConfig, &loadBuffer, sizeof(gameConfig));

            ttDelayTask(60);
            startMessage(4);
            for (i = 0; i < 240; i++) {
                ttDelayTask(1);
                if (inkeyP[0]->just & PADcancel) {
                    break;
                }
            }
            stopMessage();
            autoLoadTaskFlag = 0;

            affectGameConfig(&gameConfig);
            break;
        case 8:
            startMessage(5);
            for (i = 0; i < 480; i++) {
                ttDelayTask(1);

                if (inkeyP[0]->just & PADcancel) {
                    break;
                }
            }
            stopMessage();
            autoLoadTaskFlag = 0;
            break;
        case 9:
            startMessage(6);

            startGetPadCancel(0);

            for (i = 0; i < 160; i++) {
                ttDelayTask(1);
                cardSts = MCardTest();

                if (cardSts->type == 0) {
                    break;
                }
                if (getPadCancelTaskFlag == 0) {
                    break;
                }
            }
            stopGetPadCancel();
            stopMessage();
            autoLoadTaskFlag = 0;
            break;
        case 10:
            if (cardSts->free > 128) {
                autoLoadTaskFlag = 11;
            } else {
                autoLoadTaskFlag = 12;
            }
            break;
        case 11:
            startMessage(6);
            startGetPadCancel(0);
            for (i = 0; i < 40; i++) {
                ttDelayTask(1);
                cardSts = MCardTest();

                if (cardSts->type == 0) {
                    break;
                }
                if (getPadCancelTaskFlag == 0) {
                    break;
                }
            }
            stopGetPadCancel();
            stopMessage();
            autoLoadTaskFlag = 0;
            break;
        case 12:
            startMessage(7);

            while (1) {
                ttDelayTask(1);
                if (inkeyP[0]->just & PADdetermine) {
                    stopMessage();
                    autoLoadTaskFlag = 1;
                    break;
                } else if (inkeyP[0]->just & PADcancel) {
                    stopMessage();
                    autoLoadTaskFlag = 0;
                    break;
                }
            }
            break;
        }
        ttDelayTask(1);
    }

    freeRomFile(RF_mcardrom);

    freeRomCtrl(RF_mcardrom, &mcardRc);

    transDelayFunc = nowLoading;

    autoLoadTaskFlag = -1;
}

/*
================
autoLoad
================
*/
void autoLoad(void)
{
    mesID = 0;
    autoLoadTaskFlag = 1;
    transDelayFunc = NULL;
    ttStartTask(TGROUP, autoLoadTask, 0, 8192, TPRIO);
    while (autoLoadTaskFlag != -1) {
        ttDelayTask(1);
    }
    affectGameConfig(&gameConfig);
}

/*
================
manualLoadTask

Loads when the player asks for it, and says what happens.
================
*/
void manualLoadTask(void)
{
    int i;
    int ret;

    manualLoadTaskFlag = 1;

    transDelayFunc = NULL;

    initRomCtrl(RF_mcardrom, &mcardRc);
    loadRomFile(RF_mcardrom, NULL, mcardRc);

    while (manualLoadTaskFlag) {
        switch (manualLoadTaskFlag) {
        case 1:
            startMessage(1);

            ttDelayTask(120);

            cardSts = MCardTest();
            manualLoadTaskFlag = 2;
            break;
        case 2:
            if (cardSts->type != 2) {
                startMessage(8);
                startGetPadCancel(0);
                while (1) {
                    ttDelayTask(1);
                    cardSts = MCardTest();
                    if (cardSts->type == 2) {
                        manualLoadTaskFlag = 1;
                        break;
                    }

                    if (getPadCancelTaskFlag == 0) {
                        stopMessage();
                        manualLoadTaskFlag = 0;
                        break;
                    }
                }

                stopGetPadCancel();
            } else {
                manualLoadTaskFlag = 3;
            }
            break;
        case 3:
            if (cardSts->format) {
                ret = MCardExistDir(MCardName[0]);

                if (ret == 1) {
                    ret = MCardExistFile(MCardName[0]);

                    if (ret == -1) {
                        manualLoadTaskFlag = 5;
                        break;
                    }

                    if (ret & 1) {
                        manualLoadTaskFlag = 4;
                        break;
                    } else {
                        manualLoadTaskFlag = 7;
                        break;
                    }
                }

                if (ret == -1) {
                    manualLoadTaskFlag = 5;
                    break;
                }
            } else {
                startMessage(28);
                startGetPadCancel(0);

                for (;;) {
                    ttDelayTask(1);
                    cardSts = MCardTest();

                    if (cardSts->type == 0) {
                        manualLoadTaskFlag = 1;
                        break;
                    }

                    if (getPadCancelTaskFlag == 0) {
                        stopMessage();
                        manualLoadTaskFlag = 0;
                        break;
                    }
                }

                stopGetPadCancel();
                break;
            }

            startMessage(9);
            startGetPadCancel(0);
            while (1) {
                ttDelayTask(1);
                cardSts = MCardTest();
                if (cardSts->type == 0) {
                    manualLoadTaskFlag = 1;
                    break;
                }

                if (getPadCancelTaskFlag == 0) {
                    stopMessage();
                    manualLoadTaskFlag = 0;
                    break;
                }
            }

            stopGetPadCancel();
            break;
        case 4:
            startMessage(10);

            setDataBuffer((char *) &gameConfig, 452);
            ret = MCardReadWS();
            if (ret == 1) {
                manualLoadTaskFlag = 5;
            } else {
                manualLoadTaskFlag = 6;
            }
            break;
        case 5:
            startMessage(11);
            startGetPadCancel(0);
            while (1) {
                cardSts = MCardTest();
                if (cardSts->type == 0) {
                    manualLoadTaskFlag = 1;
                    break;
                }

                if (getPadCancelTaskFlag == 0) {
                    manualLoadTaskFlag = 0;
                    stopMessage();
                    break;
                }

                ttDelayTask(1);
            }
            stopGetPadCancel();
            break;
        case 6:
            startMessage(12);
            startGetPadCancel(0);
            for (i = 0; i < 40; i++) {
                ttDelayTask(1);
                if (inkeyP[0]->just & PADcancel) {
                    break;
                }
                cardSts = MCardTest();
                if (cardSts->type == 0) {
                    break;
                }
                if (getPadCancelTaskFlag == 0) {
                    break;
                }
            }
            stopGetPadCancel();
            stopMessage();
            manualLoadTaskFlag = 0;
            break;
        case 7:
            startMessage(13);
            startGetPadCancel(0);
            i = 0;
            while (1) {
                ttDelayTask(1);
                cardSts = MCardTest();
                if (cardSts->type == 0) {
                    manualLoadTaskFlag = 1;
                    break;
                }

                if (getPadCancelTaskFlag == 0 || ++i > 40) {
                    manualLoadTaskFlag = 0;
                    stopMessage();
                    break;
                }
            }

            stopGetPadCancel();
        }
        ttDelayTask(1);
    }

    freeRomFile(RF_mcardrom);

    freeRomCtrl(RF_mcardrom, &mcardRc);

    transDelayFunc = nowLoading;
    manualLoadTaskFlag = -1;
}

/*
================
manualLoad
================
*/
void manualLoad(void)
{
    mesID = 0;
    manualLoadTaskFlag = 1;
    ttStartTask(TGROUP, manualLoadTask, 0, 8192, TPRIO);
}

/*
================
saveTask

Saves, and asks before it overwrites, creates or formats.
================
*/
void saveTask(void)
{
    int i;
    int ret;
    int ret2;

    saveTaskFlag = 1;

    transDelayFunc = NULL;

    initRomCtrl(RF_mcardrom, &mcardRc);
    loadRomFile(RF_mcardrom, NULL, mcardRc);

    while (saveTaskFlag) {
        switch (saveTaskFlag) {
        case 1:
            startMessage(1);

            ttDelayTask(120);

            cardSts = MCardTest();
            saveTaskFlag = 2;
            break;
        case 2:
            if (cardSts->type != 2) {
                startMessage(14);
                startGetPadCancel(0);
                while (1) {
                    ttDelayTask(1);
                    cardSts = MCardTest();
                    if (cardSts->type == 2) {
                        saveTaskFlag = 1;
                        break;
                    }

                    if (getPadCancelTaskFlag == 0) {
                        stopMessage();
                        saveTaskFlag = 0;
                        break;
                    }
                }

                stopGetPadCancel();
            } else {
                saveTaskFlag = 3;
            }
            break;
        case 3:
            if (cardSts->format) {
                saveTaskFlag = 4;
                break;
            } else {
                startPadYesNo(0, 0);
                startMessage(15);
                while (1) {
                    ttDelayTask(1);
                    if (getPadYesNoFlag == 2) {
                        saveTaskFlag = 31;
                        break;
                    }

                    if (getPadYesNoFlag == 3) {
                        saveTaskFlag = 32;
                        break;
                    }

                    cardSts = MCardTest();
                    if (cardSts->type == 0) {
                        saveTaskFlag = 1;
                        break;
                    }
                }
            }

            break;
        case 31:
            startMessage(16);
            startGetPadCancel(0);
            while (1) {
                ttDelayTask(1);
                cardSts = MCardTest();

                if (cardSts->type == 0) {
                    saveTaskFlag = 1;
                    break;
                }

                if (getPadCancelTaskFlag == 0) {
                    saveTaskFlag = 0;
                    stopMessage();
                    break;
                }
            }

            stopGetPadCancel();
            break;
        case 32:
            startMessage(17);
            ret = MCformat();
            if (ret == 1) {
                saveTaskFlag = 34;
            } else {
                saveTaskFlag = 33;
            }
            break;
        case 33:
            startMessage(18);
            startGetPadButton(0);
            for (i = 0; i < 40; i++) {
                ttDelayTask(1);
                cardSts = MCardTest();
                if (cardSts->type == 0) {
                    saveTaskFlag = 1;
                    break;
                }

                if (getPadButtonTaskFlag == 0) {
                    saveTaskFlag = 6;
                    break;
                }
            }

            saveTaskFlag = 6;
            stopGetPadButton();
            break;
        case 34:
            startMessage(19);
            startGetPadCancel(0);
            for (i = 0; i < 40; i++) {
                ttDelayTask(1);
                cardSts = MCardTest();
                if (cardSts->type == 0) {
                    saveTaskFlag = 1;
                    break;
                }

                if (getPadCancelTaskFlag == 0) {
                    saveTaskFlag = 0;
                    stopMessage();
                    break;
                }
            }

            stopGetPadCancel();
            if (i == 40) {
                saveTaskFlag = 6;
            }
            break;
        case 4:
            ret = MCardExistDir(MCardName[0]);

            if (ret == 0) {
                saveTaskFlag = 5;
            } else if (ret == -1) {
                saveTaskFlag = 7;
            } else {
                startPadYesNo(0, 0);
                startMessage(20);
                while (1) {
                    ttDelayTask(1);
                    if (getPadYesNoFlag == 2) {
                        saveTaskFlag = 41;
                        break;
                    }

                    if (getPadYesNoFlag == 3) {
                        saveTaskFlag = 42;
                        break;
                    }

                    cardSts = MCardTest();
                    if (cardSts->type == 0) {
                        saveTaskFlag = 1;
                        break;
                    }
                }
            }
            break;
        case 41:
            startMessage(16);
            startGetPadCancel(0);
            while (1) {
                ttDelayTask(1);
                cardSts = MCardTest();

                if (cardSts->type == 0) {
                    saveTaskFlag = 1;
                    break;
                }

                if (getPadCancelTaskFlag == 0) {
                    saveTaskFlag = 0;
                    stopMessage();
                    break;
                }
            }

            stopGetPadCancel();
            break;
        case 42:
            startMessage(21);

            ret = MCardExistFile(MCardName[0]);

            if (ret == -1) {
                saveTaskFlag = 44;
            }

            if (!(ret & 2)) {
                ttMCardSetMcIcon(&iconSys, 96, bgcolor[0], lightdir[0], lightcolor[0], ambient,
                        "Ｓｕｐｅｒ　　　　　　　　　　　　　　　　Ｂｕｓｔ－Ａ－Ｍｏｖｅ", 32, &MCardChkName[2]);

                setDataBuffer((char *) &iconSys, 964);

                cardSts = MCardTest();

                if (cardSts->free == 0) {
                    saveTaskFlag = 44;
                    break;
                }

                ret2 = MCardWriteNS(MCardName[2]);

                if (ret2 == 1) {
                    saveTaskFlag = 44;
                    break;
                }
            }

            if (!(ret & 4)) {
                setDataBuffer((char *) mcardRc->param[0], 70276);

                cardSts = MCardTest();

                if (cardSts->free < (70276 + 1023) / 1024) {
                    saveTaskFlag = 44;
                    break;
                }

                ret2 = MCardWriteNS(MCardName[3]);

                if (ret2 == 1) {
                    saveTaskFlag = 44;
                    break;
                }
            }

            if (!(ret & 8)) {
                setDataBuffer((char *) mcardRc[Rom_mcardrom_ico_bur01_ico].param[0], 54724);

                cardSts = MCardTest();

                if (cardSts->free < (54724 + 1023) / 1024) {
                    saveTaskFlag = 44;
                    break;
                }

                ret2 = MCardWriteNS(MCardName[4]);

                if (ret2 == 1) {
                    saveTaskFlag = 44;
                    break;
                }
            }

            setDataBuffer((char *) &gameConfig, 452);

            if (ret & 1) {
                ret2 = MCardWriteWS(0);
            } else {
                ret2 = MCardWriteWS(1);
            }
            if (ret2 == 1) {
                saveTaskFlag = 44;
                break;
            }
            saveTaskFlag = 43;
            break;
        case 43:
            startMessage(22);

            for (i = 0; i < 240; i++) {
                ttDelayTask(1);
                if (inkeyP[0]->just & (PADdetermine | PADcancel)) {
                    SE_ON(SE_DETERMINE);
                    break;
                }
            }
            saveTaskFlag = 0;
            stopMessage();
            break;
        case 44:
            startMessage(23);
            startGetPadCancel(0);
            while (1) {
                ttDelayTask(1);
                cardSts = MCardTest();

                if (cardSts->type == 0) {
                    saveTaskFlag = 1;
                    break;
                }

                if (getPadCancelTaskFlag == 0) {
                    saveTaskFlag = 0;
                    stopMessage();
                    break;
                }
            }

            stopGetPadCancel();
            break;
        case 5:
            if (cardSts->free > 128) {
                saveTaskFlag = 6;
            } else {
                cardFree = cardSts->free;

                startMessage(24);

                startGetPadCancel(0);
                while (1) {
                    ttDelayTask(1);
                    cardSts = MCardTest();

                    if (cardSts->type == 0) {
                        saveTaskFlag = 1;
                        break;
                    }

                    if (getPadCancelTaskFlag == 0) {
                        saveTaskFlag = 0;
                        stopMessage();
                        break;
                    }
                }

                stopGetPadCancel();
            }
            break;
        case 6:
            startMessage(25);

            ret = MCardMkdir(MCardName[0]);
            if (ret == 1) {
                saveTaskFlag = 7;
                break;
            }
            ttMCardSetMcIcon(&iconSys, 96, bgcolor[0], lightdir[0], lightcolor[0], ambient,
                    "Ｓｕｐｅｒ　　　　　　　　　　　　　　　　Ｂｕｓｔ－Ａ－Ｍｏｖｅ", 32, &MCardChkName[2]);

            setDataBuffer((char *) &iconSys, 964);

            cardSts = MCardTest();

            if (cardSts->free == 0) {
                saveTaskFlag = 7;
                break;
            }
            ret = MCardWriteNS(MCardName[2]);
            if (ret == 1) {
                saveTaskFlag = 7;
                break;
            }
            setDataBuffer((char *) mcardRc->param[0], 70276);

            cardSts = MCardTest();

            if (cardSts->free < (70276 + 1023) / 1024) {
                saveTaskFlag = 7;
                break;
            }
            ret = MCardWriteNS(MCardName[3]);
            if (ret == 1) {
                saveTaskFlag = 7;
                break;
            }
            setDataBuffer((char *) mcardRc[Rom_mcardrom_ico_bur01_ico].param[0], 54724);

            cardSts = MCardTest();

            if (cardSts->free < (54724 + 1023) / 1024) {
                saveTaskFlag = 7;
                break;
            }
            ret = MCardWriteNS(MCardName[4]);
            if (ret == 1) {
                saveTaskFlag = 7;
                break;
            }
            setDataBuffer((char *) &gameConfig, 452);

            cardSts = MCardTest();
            printf("write size %d,free:%dKB\n", 452, cardSts->free);
            if (cardSts->free == 0) {
                saveTaskFlag = 7;
                break;
            }
            ret = MCardWriteWS(1);
            if (ret == 1) {
                saveTaskFlag = 7;
                break;
            }
            saveTaskFlag = 8;
            break;
        case 7:
            startMessage(26);
            startGetPadCancel(0);
            while (1) {
                ttDelayTask(1);
                cardSts = MCardTest();

                if (cardSts->type == 0) {
                    saveTaskFlag = 1;
                    break;
                }

                if (getPadCancelTaskFlag == 0) {
                    saveTaskFlag = 0;
                    stopMessage();
                    break;
                }
            }

            stopGetPadCancel();
            break;
        case 8:
            startMessage(27);
            startGetPadButton(0);
            for (i = 0; i < 40; i++) {
                ttDelayTask(1);
                cardSts = MCardTest();

                if (cardSts->type == 0) {
                    break;
                }

                if (getPadButtonTaskFlag == 0) {
                    saveTaskFlag = 0;
                    stopMessage();
                    break;
                }
            }

            stopGetPadButton();
            stopMessage();
            saveTaskFlag = 0;
        }
        ttDelayTask(1);
    }

    freeRomFile(RF_mcardrom);

    freeRomCtrl(RF_mcardrom, &mcardRc);

    transDelayFunc = nowLoading;

    saveTaskFlag = -1;
}

/*
================
saveCard2
================
*/
void saveCard2(void)
{
    mesID = 0;
    saveTaskFlag = 1;
    ttStartTask(TGROUP, saveTask, 0, 8192, TPRIO);
}

/*
================
saveCard
================
*/
void saveCard(void)
{
    if (gameConfig.withAutoSave) {
        saveCard2();
    } else {
        saveTaskFlag = -1;
    }
}
