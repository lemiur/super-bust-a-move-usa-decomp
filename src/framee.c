// framee.c -- the frame around the bubbles. Some zones have a frame that moves, with functions of its own

#include "common.h"

// The original's own names, from the debug info
enum {
    FSR_LINEMOVE, FSR_COMMON, FSR_DATA = 1, FSR_ROLL = 4, FSR_COMMON2, FSR_08_FLOWER = 5, FSR_12_STAR = 5,
    FSR_13_FACE = 5, FSR_13_BASE = 7, FSR_15_FLOWER = 5, FSR_21_FILM = 5, FSR_26_FACE = 5, FSR_26_BASE = 7,
    FSR_H_DATA = 1, FSR_H_COMMON, FSR_H_MASK = 2, FSR_H_GRID, FSR_H00_RADIO = 2, FSR_V_DATA = 1
};

static void initFrame08(FRAMEE *framee);
static void goFrame08(FRAMEE *framee);
static void initFrame12(FRAMEE *framee);
static void goFrame12(FRAMEE *framee);
static void initFrame13(FRAMEE *framee);
static void goFrame13(FRAMEE *framee);
static void initFrame15(FRAMEE *framee);
static void goFrame15(FRAMEE *framee);
static void initFrame21(FRAMEE *framee);
static void goFrame21(FRAMEE *framee);
static void initFrameCommon(FRAMEE *framee);
static void goFrameCommon(FRAMEE *framee);
static void initHFrameCommon(FRAMEE *framee);
static void goHFrameCommon(FRAMEE *framee);
static void initHFrame00(FRAMEE *framee);
static void goHFrame00(FRAMEE *framee);
static void initHFrame0x(FRAMEE *framee);
static void goHFrame0x(FRAMEE *framee);
static void initVFrameCommon(FRAMEE *framee);
static void goVFrameCommon(FRAMEE *framee);
static void initFrameRoll(FRAMEE *framee);
static void goFrameRoll(FRAMEE *framee);
static void dispDeadLine(FRAMEE *framee);
static int transFrameTex(ttOT *otP, RomCtrl *rc, int code, ttTIM2_INFO *info, sceGsLoadImage *li);
static int calcUseFrame(void);

static const FrameeDt frameSetDt[] = {
    { initFrameCommon, goFrameCommon, { 4, 2, 1, 0, 3 } },
    { initFrameCommon, goFrameCommon, { 4, 2, 1, 0, 3 } },
    { initFrameCommon, goFrameCommon, { 4, 2, 1, 0, 3 } },
    { initFrameCommon, goFrameCommon, { 4, 2, 1, 0, 3 } },
    { initFrameCommon, goFrameCommon, { 4, 2, 1, 0, 3 } },
    { initFrameCommon, goFrameCommon, { 4, 2, 1, 0, 3 } },
    { initFrameCommon, goFrameCommon, { 4, 3, 1, 0, 2 } },
    { initFrameCommon, goFrameCommon, { 4, 2, 1, 0, 3 } },
    { initFrame08, goFrame08, { 5, 2, 1, 0, 3, 4 } },
    { initFrameCommon, goFrameCommon, { 4, 2, 1, 0, 3 } },
    { initFrameCommon, goFrameCommon, { 4, 2, 1, 0, 3 } },
    { initFrameCommon, goFrameCommon, { 4, 2, 1, 0, 3 } },
    { initFrame12, goFrame12, { 4, 2, 1, 0, 3, 5, 6, 7, 8, 9, 6, 10, 11 } },
    { initFrame13, goFrame13, { 8, 2, 1, 0, 3, 4, 5, 6, 7 } },
    { initFrameCommon, goFrameCommon, { 4, 2, 1, 0, 3 } },
    { initFrame15, goFrame15, { 4, 7, 6, 5, 3, 0, 1, 2 } },
    { initFrameCommon, goFrameCommon, { 1, 4, 3, 2 } },
    { initFrameCommon, goFrameCommon, { 1, 4, 3, 2 } },
    { initFrameCommon, goFrameCommon, { 1, 4, 3, 2 } },
    { initFrameCommon, goFrameCommon, { 1, 4, 3, 2 } },
    { initFrameCommon, goFrameCommon, { 1, 3, 2, 4 } },
    { initFrame21, goFrame21, { 5, 2, 1, 0, 3, 4, 6, 7, 8, 9, 10 } },
    { initFrameCommon, goFrameCommon, { 4, 2, 1, 0, 3 } },
    { initFrameCommon, goFrameCommon, { 4, 2, 1, 0, 3 } },
    { initFrameCommon, goFrameCommon, { 4, 2, 1, 0, 3 } },
    { initFrameCommon, goFrameCommon, { 4, 2, 1, 0, 3 } },
    { initFrame13, goFrame13, { 5, 2, 1, 0, 3, 4, 6, 7, 8 } },
    { initFrameCommon, goFrameCommon, { 4, 2, 1, 0, 3 } },
    { initFrameCommon, goFrameCommon, { 3, 2, 1, 0, 4 } }
};
static const FrameeDt frameSetHDt[] = {
    { initHFrame00, goHFrame00, { 3, 0, 1, 2 } },
    { initHFrame0x, goHFrame0x, { 1 } },
    { initHFrame0x, goHFrame0x, { 1 } },
    { initHFrame0x, goHFrame0x, { 1 } },
    { initHFrameCommon, goHFrameCommon, { 4, 0, 1, 2, 3 } },
    { initHFrameCommon, goHFrameCommon, { 4, 0, 1, 2, 3 } },
    { initHFrameCommon, goHFrameCommon, { 4, 0, 1, 2, 3 } },
    { initHFrameCommon, goHFrameCommon, { 4, 0, 1, 2, 3 } },
    { initHFrameCommon, goHFrameCommon, { 4, 0, 1, 2, 3 } },
    { initHFrameCommon, goHFrameCommon, { 4, 0, 1, 2, 3 } },
    { initHFrameCommon, goHFrameCommon, { 4, 0, 1, 2, 3 } },
    { initHFrameCommon, goHFrameCommon, { 4, 0, 1, 2, 3 } },
    { initHFrameCommon, goHFrameCommon, { 4, 0, 1, 2, 3 } },
    { initHFrameCommon, goHFrameCommon, { 4, 0, 1, 2, 3 } },
    { initHFrameCommon, goHFrameCommon, { 4, 0, 1, 2, 3 } },
    { initHFrameCommon, goHFrameCommon, { 4, 0, 1, 2, 3 } }
};
static const FrameeDt frameSetVDt[] = { { initVFrameCommon, goVFrameCommon, { 1 } } };
static const RobotFrameSciDt robotFrameSciDtNormal[] = {
    { 8, -16, 247, -1, 256 },
    { 256, 7, 271, 375, 384 },
    { 8, 384, 247, 399, 256 },
    { -16, 7, -1, 376, 384 }
};
static const RobotFrameSciDt robotFrameSciDtMiddle[] = {
    { 8, -16, 343, -1, 384 },
    { 352, 7, 367, 375, 384 },
    { 8, 384, 343, 399, 384 },
    { -16, 7, -1, 376, 384 }
};
static const RobotFrameSciDt robotFrameSciDtWide[] = {
    { 8, -16, 535, -1, 576 },
    { 544, 7, 559, 375, 384 },
    { 8, 384, 535, 399, 576 },
    { -16, 7, -1, 376, 384 }
};
static const RobotFrameDt robotFrameDtNormal[] = {
    { 0, 3, 0, -16, 0 },
    { 64, 3, 0, -16, 0 },
    { 128, 3, 0, -16, 0 },
    { 192, 3, 0, -16, 0 },
    { 256, 3, 0, -16, 0 },
    { 0, 0, 256, 0, 1 },
    { 64, 0, 256, 0, 1 },
    { 128, 0, 256, 0, 1 },
    { 192, 0, 256, 0, 1 },
    { 256, 0, 256, 0, 1 },
    { 320, 0, 256, 0, 1 },
    { 384, 0, 256, 0, 1 },
    { 0, 1, 255, 384, 2 },
    { 64, 1, 255, 384, 2 },
    { 128, 1, 255, 384, 2 },
    { 192, 1, 255, 384, 2 },
    { 256, 1, 255, 384, 2 },
    { 0, 2, 0, 383, 3 },
    { 64, 2, 0, 383, 3 },
    { 128, 2, 0, 383, 3 },
    { 192, 2, 0, 383, 3 },
    { 256, 2, 0, 383, 3 },
    { 320, 2, 0, 383, 3 },
    { 384, 2, 0, 383, 3 }
};
static const RobotFrameDt robotFrameDtMiddle[] = {
    { 0, 3, 0, -16, 0 },
    { 64, 3, 0, -16, 0 },
    { 128, 3, 0, -16, 0 },
    { 192, 3, 0, -16, 0 },
    { 256, 3, 0, -16, 0 },
    { 320, 3, 0, -16, 0 },
    { 384, 3, 0, -16, 0 },
    { 0, 0, 352, 0, 1 },
    { 64, 0, 352, 0, 1 },
    { 128, 0, 352, 0, 1 },
    { 192, 0, 352, 0, 1 },
    { 256, 0, 352, 0, 1 },
    { 320, 0, 352, 0, 1 },
    { 384, 0, 352, 0, 1 },
    { 0, 1, 351, 384, 2 },
    { 64, 1, 351, 384, 2 },
    { 128, 1, 351, 384, 2 },
    { 192, 1, 351, 384, 2 },
    { 256, 1, 351, 384, 2 },
    { 320, 1, 351, 384, 2 },
    { 384, 1, 351, 384, 2 },
    { 0, 2, 0, 383, 3 },
    { 64, 2, 0, 383, 3 },
    { 128, 2, 0, 383, 3 },
    { 192, 2, 0, 383, 3 },
    { 256, 2, 0, 383, 3 },
    { 320, 2, 0, 383, 3 },
    { 384, 2, 0, 383, 3 }
};
static const RobotFrameDt robotFrameDtWide[] = {
    { 0, 3, 0, -16, 0 },
    { 64, 3, 0, -16, 0 },
    { 128, 3, 0, -16, 0 },
    { 192, 3, 0, -16, 0 },
    { 256, 3, 0, -16, 0 },
    { 320, 3, 0, -16, 0 },
    { 384, 3, 0, -16, 0 },
    { 448, 3, 0, -16, 0 },
    { 512, 3, 0, -16, 0 },
    { 576, 3, 0, -16, 0 },
    { 0, 0, 544, 0, 1 },
    { 64, 0, 544, 0, 1 },
    { 128, 0, 544, 0, 1 },
    { 192, 0, 544, 0, 1 },
    { 256, 0, 544, 0, 1 },
    { 320, 0, 544, 0, 1 },
    { 384, 0, 544, 0, 1 },
    { 0, 1, 543, 384, 2 },
    { 64, 1, 543, 384, 2 },
    { 128, 1, 543, 384, 2 },
    { 192, 1, 543, 384, 2 },
    { 256, 1, 543, 384, 2 },
    { 320, 1, 543, 384, 2 },
    { 384, 1, 543, 384, 2 },
    { 448, 1, 543, 384, 2 },
    { 512, 1, 543, 384, 2 },
    { 576, 1, 543, 384, 2 },
    { 0, 2, 0, 383, 3 },
    { 64, 2, 0, 383, 3 },
    { 128, 2, 0, 383, 3 },
    { 192, 2, 0, 383, 3 },
    { 256, 2, 0, 383, 3 },
    { 320, 2, 0, 383, 3 },
    { 384, 2, 0, 383, 3 }
};
static const RobotCornerDt robotCornerDt1Normal[] = {
    { -256, -256, 128, 192, 0 },
    { 3968, -256, 192, 128, 0x40000 },
    { 4096, 6016, 128, 192, 0x80000 },
    { -256, 6144, 192, 128, 0xC0000 }
};
static const RobotCornerDt robotCornerDt2Normal[] = {
    { 0, -256, 64, 128, 0xC0000 },
    { 4096, 0, 128, 64, 0 },
    { 3968, 6144, 64, 128, 0x40000 },
    { -256, 6032, 128, 64, 0x80000 }
};
static const RobotCornerDt robotCornerDt1Middle[] = {
    { -256, -256, 128, 192, 0 },
    { 5504, -256, 192, 128, 0x40000 },
    { 5632, 6016, 128, 192, 0x80000 },
    { -256, 6144, 192, 128, 0xC0000 }
};
static const RobotCornerDt robotCornerDt2Middle[] = {
    { 0, -256, 64, 128, 0xC0000 },
    { 5632, 0, 128, 64, 0 },
    { 5504, 6144, 64, 128, 0x40000 },
    { -256, 6032, 128, 64, 0x80000 }
};
static const RobotCornerDt robotCornerDt1Wide[] = {
    { -256, -256, 128, 192, 0 },
    { 8576, -256, 192, 128, 0x40000 },
    { 8704, 6016, 128, 192, 0x80000 },
    { -256, 6144, 192, 128, 0xC0000 }
};
static const RobotCornerDt robotCornerDt2Wide[] = {
    { 0, -256, 64, 128, 0xC0000 },
    { 8704, 0, 128, 64, 0 },
    { 8576, 6144, 64, 128, 0x40000 },
    { -256, 6032, 128, 64, 0x80000 }
};
static const RobotSetDt robotSetDt[] = {
    { robotFrameSciDtWide, robotFrameDtWide, 34, { robotCornerDt1Wide, robotCornerDt2Wide }, { 4, 4 } },
    { robotFrameSciDtMiddle, robotFrameDtMiddle, 28, { robotCornerDt1Middle, robotCornerDt2Middle }, { 4, 4 } },
    { robotFrameSciDtNormal, robotFrameDtNormal, 24, { robotCornerDt1Normal, robotCornerDt2Normal }, { 4, 4 } }
};
static const StripeDt stripeDt[] = {
    { -8, -8, 16, 16, 8, 8, 0, 0, 16, 16, 0 },
    { 264, -8, 16, 16, 8, 8, 0, 0, 16, 16, 0x40000 },
    { 264, 392, 16, 16, 8, 8, 0, 0, 16, 16, 0x80000 },
    { -8, 392, 16, 16, 8, 8, 0, 0, 16, 16, 0xC0000 },
    { 128, -8, 16, 256, 8, 128, 0, 16, 16, 32, 0x40000 },
    { 264, 188, 16, 384, 8, 196, 0, 16, 16, 32, 0x80000 },
    { 128, 392, 16, 256, 8, 128, 0, 16, 16, 32, 0xC0000 },
    { -8, 196, 16, 384, 8, 196, 0, 16, 16, 32, 0 },
    { 64, -8, 16, 16, 8, 8, 16, 0, 32, 16, 0 },
    { 200, -8, 16, 16, 8, 8, 16, 0, 32, 16, 0 },
    { 264, 50, 16, 16, 8, 8, 16, 16, 32, 32, 0x80000 },
    { 264, 300, 16, 16, 8, 8, 16, 16, 32, 32, 0x80000 },
    { 64, 392, 16, 16, 8, 8, 16, 0, 32, 16, 0x80000 },
    { 200, 392, 16, 16, 8, 8, 16, 0, 32, 16, 0x80000 },
    { -8, 50, 16, 16, 8, 8, 16, 16, 32, 32, 0 },
    { -8, 300, 16, 16, 8, 8, 16, 16, 32, 32, 0 }
};
static char c[256];
FrameControl frameControl;

/*
================
initFramee
================
*/
void initFramee(FrameControl *fc, FRAMEE *framee, FIELD *field)
{
    framee->field = field;

    fc->initProg(framee);

    if (gameStatus.rtype) {
        initFrameRoll(framee);
    }
    ttDelayTask(1);
}

static RomFile *z_rf[] = {
    RF_frz00rom, RF_frz01rom, RF_frz02rom, RF_frz03rom, RF_frz04rom, RF_frz05rom, RF_frz06rom, RF_frz07rom,
    RF_frz08rom, RF_frz09rom, RF_frz10rom, RF_frz11rom, RF_frz12rom, RF_frz13rom, RF_frz14rom, RF_frz15rom,
    RF_frz16rom, RF_frz17rom, RF_frz18rom, RF_frz19rom, RF_frz20rom, RF_frz21rom, RF_frz22rom, RF_frz23rom,
    RF_frz24rom, RF_frz25rom, RF_frz26rom, RF_frz27rom, RF_frz28rom
};

static RomFile *v_rf[] = { RF_frv00rom };

/*
================
loadFrameeRom

The frame of a zone. The modes for two have only one.
================
*/
void loadFrameeRom(FrameControl *fc, int mode, int zone)
{
    RomFile *rf;

    if (mode == 0) {
        int z = calcUseFrame();

        rf = z_rf[z];
        fc->initProg0 = frameSetDt[z].initProg;
        fc->goProg0 = frameSetDt[z].goProg;
    } else {
        rf = v_rf[0];
        fc->initProg0 = frameSetVDt[0].initProg;
        fc->goProg0 = frameSetVDt[0].goProg;
    }

    initRomCtrl(rf, &fc->rc);
    loadRomFile(rf, NULL, fc->rc);

    fc->rf = rf;
}

/*
================
freeFrameeRom
================
*/
void freeFrameeRom(FrameControl *fc)
{
    RomFile *rf = fc->rf;

    freeRomFile(rf);
    freeRomCtrl(rf, &fc->rc);
}

static RomFile *h_rf[] = {
    RF_frh00rom, RF_frh01rom, RF_frh02rom, RF_frh03rom, RF_frh04rom, RF_frh05rom, RF_frh06rom, RF_frh07rom,
    RF_frh08rom, RF_frh09rom, RF_frh10rom, RF_frh11rom, RF_frh12rom, RF_frh13rom, RF_frh14rom, RF_frh15rom
};

/*
================
loadHFrameeRom

The frame for a field of shape htype. Without one, the frame of the zone stays.
================
*/
void loadHFrameeRom(FrameControl *fc, int htype)
{
    RomFile *rf;

    if (htype >= 0) {
        rf = h_rf[htype];

        initRomCtrl(rf, &fc->hrc);
        loadRomFile(rf, NULL, fc->hrc);

        fc->hrf = rf;

        fc->initProg = frameSetHDt[htype].initProg;
        fc->goProg = frameSetHDt[htype].goProg;
    } else {
        fc->initProg = fc->initProg0;
        fc->goProg = fc->goProg0;
    }
}

/*
================
freeHFrameeRom
================
*/
void freeHFrameeRom(FrameControl *fc)
{
    RomFile *rf = fc->hrf;

    freeRomFile(rf);
    freeRomCtrl(rf, &fc->hrc);
}

/*
================
dispFramee
================
*/
void dispFramee(FrameControl *fc, FRAMEE *framee)
{
    fc->goProg(framee);

    dispDeadLine(framee);
}

/*
================
initFrame08
================
*/
static void initFrame08(FRAMEE *framee)
{
    int i;

    for (i = 0; i < 4; i++) {
        framee->flowerR[i] = 0;
    }
}

int frame08Dt[3][4][3] = {
    {
        { 4352, 3200, 8192 },
        { -4352, 3200, -8192 },
        { 4352, -2944, -8192 },
        { -4352, -2944, 8192 }
    },
    {
        { 2816, 3200, -8192 },
        { -2816, 3200, 8192 },
        { 2816, -2944, 8192 },
        { -2816, -2944, -8192 }
    },
    {
        { 2048, 3200, 8192 },
        { -2048, 3200, -8192 },
        { 2048, -2944, -8192 },
        { -2048, -2944, 8192 }
    }
};

/*
================
goFrame08

Flowers.
================
*/
static void goFrame08(FRAMEE *framee)
{
    int i;
    int prims;    // unused in the original as well
    ttKRSPRITE *spr;
    ttTIM2_INFO *info;
    ttTIM2_ENV *env;
    FrameControl *fc = &frameControl;
    int rom;
    int z;

    z = calcUseFrame();

    rom = frameSetDt[z].rom[FSR_08_FLOWER];
    info = fc->rc[rom].w;
    env = &framee->frameEnv[1];

    transFrameTex(mainOTP, fc->rc, rom, info, &framee->li[2]);
    ttMakeTIM2Env(info, env);

    for (i = 0; i < 4; i++) {
        spr = &framee->flower[i];

        spr->xSize = 544;
        spr->ySize = 544;
        spr->prim = 0;
        spr->alpha = 128;

        spr->u0 = 0;
        spr->v0 = 0;
        spr->u1 = 544;
        spr->v1 = 544;

        setDefaultEnv(mainOTP);
        ttPutKRSprite(mainOTP, spr, frame08Dt[gameStatus.type][i][0], frame08Dt[gameStatus.type][i][1], PRIO_FRAMEE2,
                framee->flowerR[i], 272, 272, env);

        framee->flowerR[i] += frame08Dt[gameStatus.type][i][2];
    }

    goFrameCommon(framee);
}

/*
================
initFrame12
================
*/
static void initFrame12(FRAMEE *framee)
{
    int i;

    for (i = 0; i < 8; i++) {
        framee->starR[i] = 0;
    }
}

static int frame12Dt[3][8][4] = {
    {
        { 5632, 0, -1536, 21 },
        { 5632, 0, 256, 20 },
        { 5632, 0, -768, 19 },
        { 5632, 0, 128, 18 },
        { -5632, 0, -1536, 21 },
        { -5632, 0, -256, 20 },
        { -5632, 0, 768, 19 },
        { -5632, 0, -128, 18 }
    },
    {
        { 5120, 0, -1536, 21 },
        { 5120, 0, 256, 20 },
        { 5120, 0, -768, 19 },
        { 5120, 0, 128, 18 },
        { -5120, 0, 1536, 21 },
        { -5120, 0, -256, 20 },
        { -5120, 0, 768, 19 },
        { -5120, 0, -128, 18 }
    },
    {
        { 4352, 0, -1536, 21 },
        { 4352, 0, 256, 20 },
        { 4352, 0, -768, 19 },
        { 4352, 0, 128, 18 },
        { -4352, 0, -1536, 21 },
        { -4352, 0, -256, 20 },
        { -4352, 0, 768, 19 },
        { -4352, 0, -128, 18 }
    }
};

int frame12SciDt[][4] = {
    { 608, 0, 639, 224 },
    { 608, 0, 639, 224 },
    { 608, 0, 639, 224 },
    { 608, 0, 639, 224 },
    { 0, 0, 31, 224 },
    { 0, 0, 31, 224 },
    { 0, 0, 31, 224 },
    { 0, 0, 31, 224 }
};

/*
================
goFrame12

Stars that turn.
================
*/
static void goFrame12(FRAMEE *framee)
{
    int i;
    int prims;    // unused in the original as well
    ttKRSPRITE *spr;
    ttTIM2_INFO *info;
    ttTIM2_ENV *env;
    FrameControl *fc = &frameControl;
    int rom;

    for (i = 0; i < 8; i++) {
        int prims;
        int z;

        z = calcUseFrame();

        rom = frameSetDt[z].rom[i + 5];
        info = fc->rc[rom].w;
        env = &framee->frameEnv[i + 1];

        prims = transFrameTex(shadeOTP, fc->rc, rom, info, &framee->li[i * 2 + 2]);
        ttMakeTIM2Env(info, env);
        env->info.tex01.TFX = env->info.tex01e1.TFX = 0;

        spr = &framee->star[i];

        spr->xSize = 4864;
        spr->ySize = 4864;
        spr->prim = 0;
        spr->alpha = 128;

        spr->u0 = 0;
        spr->v0 = 0;
        spr->u1 = 4864;
        spr->v1 = 4864;

        prims += setDefaultEnv(shadeOTP);

        if (gameStatus.type == FT_WIDE) {
            prims += setScissor(shadeOTP, &framee->starsci[i], frame12SciDt[i][0], frame12SciDt[i][1],
                    frame12SciDt[i][2], frame12SciDt[i][3]);
        }

        if (i == 1 || i == 5) {
            prims += setSemiTrans(shadeOTP, &framee->semi_env[i / 4 + 4], SEMI_ADD);
        }
        prims += ttPutKRSprite(shadeOTP, spr, frame12Dt[gameStatus.type][i][0], frame12Dt[gameStatus.type][i][1],
                frame12Dt[gameStatus.type][i][3], framee->starR[i], 2432, 2432, env);

        ttAdd2OTZ(shadeOTZP, frame12Dt[gameStatus.type][i][3], prims);

        framee->starR[i] += frame12Dt[gameStatus.type][i][2];
    }

    goFrameCommon(framee);
}

/*
================
initFrame13
================
*/
static void initFrame13(FRAMEE *framee)
{
    int i;

    for (i = 0; i < 2; i++) {
        framee->faceR[i][0] = framee->faceR[i][1] = 0;
    }
}

static int frame13Dt[2][3][4][4] = {
    {
        {
            { 6784, 128, 2048, 272 },
            { 6784, 128, 4096, 272 },
            { -6784, 128, -2048, 272 },
            { -6784, 128, -4096, 272 }
        },
        {
            { 5248, 128, 2048, 272 },
            { 5248, 128, 4096, 272 },
            { -5248, 128, -2048, 272 },
            { -5248, 128, -4096, 272 }
        },
        {
            { 4480, 128, 2048, 272 },
            { 4480, 128, 4096, 272 },
            { -4480, 128, -2048, 272 },
            { -4480, 128, -4096, 272 }
        }
    },
    {
        {
            { 6784, 128, 2048, 256 },
            { 6784, 128, 4096, 256 },
            { -6784, 128, -2048, 256 },
            { -6784, 128, -4096, 256 }
        },
        {
            { 5248, 128, 2048, 256 },
            { 5248, 128, 4096, 256 },
            { -5248, 128, -2048, 256 },
            { -5248, 128, -4096, 256 }
        },
        {
            { 4480, 128, 2048, 256 },
            { 4480, 128, 4096, 256 },
            { -4480, 128, -2048, 256 },
            { -4480, 128, -4096, 256 }
        }
    }
};

/*
================
goFrame13

Faces.
================
*/
static void goFrame13(FRAMEE *framee)
{
    int i;
    int prims;    // unused in the original as well
    ttKRSPRITE *spr;
    ttTIM2_INFO *info;
    ttTIM2_ENV *env;
    FrameControl *fc = &frameControl;
    int rom;
    int z;
    int (*dt)[4][4];

    z = calcUseFrame();
    dt = (int (*)[4][4]) ((z != PRIO_HFIELD2 ? 192 : 0) + (int) frame13Dt + gameStatus.type * 64);

    for (i = 0; i < 2; i++) {
        int prims;

        rom = frameSetDt[z].rom[i + 5];
        info = fc->rc[rom].w;
        env = &framee->frameEnv[i * 2 + 1];

        prims = transFrameTex(shadeOTP, fc->rc, rom, info, &framee->li[i * 4 + 2]);
        ttMakeTIM2Env(info, env);
        env->info.tex01.TFX = env->info.tex01e1.TFX = 0;

        spr = framee->face[i];

        spr->xSize = spr->ySize = (*dt)[i * 2][3] << 4;

        spr->prim = 0;
        spr->alpha = 128;

        spr->u0 = spr->v0 = 0;

        spr->u1 = spr->v1 = (*dt)[i * 2][3] << 4;

        prims += setDefaultEnv(shadeOTP);
        prims += ttPutKRSprite(shadeOTP, spr, (*dt)[i * 2][0], (*dt)[i * 2][1], PRIO_FRAMEEM2, framee->faceR[i][0],
                (spr->xSize / 2), (spr->ySize / 2), env);
        ttAdd2OTZ(shadeOTZP, PRIO_FRAMEEM2, prims);

        framee->faceR[i][0] += (*dt)[i * 2][2];

        rom = frameSetDt[z].rom[i + 7];
        info = fc->rc[rom].w;
        env = &framee->frameEnv[i * 2 + 2];

        transFrameTex(shadeOTP, fc->rc, rom, info, &framee->li[i * 4 + 4]);
        ttMakeTIM2Env(info, env);
        env->info.tex01.TFX = env->info.tex01e1.TFX = 0;

        spr = &framee->face[i][1];

        spr->xSize = spr->ySize = (*dt)[i * 2 + 1][3] << 4;

        spr->prim = 0;
        spr->alpha = 128;

        spr->u0 = spr->v0 = 0;

        spr->u1 = spr->v1 = (*dt)[i * 2 + 1][3] << 4;

        setDefaultEnv(shadeOTP);
        ttPutKRSprite(shadeOTP, spr, (*dt)[i * 2 + 1][0], (*dt)[i * 2 + 1][1], PRIO_FRAMEEM3, framee->faceR[i][1],
                (spr->xSize / 2), (spr->ySize / 2), env);
        ttAdd2OTZ(shadeOTZP, PRIO_FRAMEEM3, prims);

        framee->faceR[i][1] += (*dt)[i * 2 + 1][2];
    }

    goFrameCommon(framee);
}

/*
================
initFrame15
================
*/
static void initFrame15(FRAMEE *framee)
{
    int i;

    for (i = 0; i < 10; i++) {
        framee->sunnyR[i] = 0;
    }
}

static int frame15Dt[3][10][4] = {
    {
        { 4608, -2048, 4096, 2 },
        { 4608, -640, 3072, 1 },
        { 0, 0, 0, -1 },
        { 4608, 768, 2048 },
        { 4608, 2176, 1536, 1 },
        { -4608, -2048, -1536, 1 },
        { -4608, -640, -2048, 2 },
        { 0, 0, 0, -1 },
        { -4608, 768, -3072, 1 },
        { -4608, 2176, -4096 }
    },
    {
        { 3328, -2560, -1536, 2 },
        { 4352, -1280, 256, 1 },
        { 3328, 0, -768, 2 },
        { 4352, 1280, 128 },
        { 3328, 2560, 128, 1 },
        { -3328, -2560, -1536, 1 },
        { -4352, -1280, -256, 2 },
        { -3328, 0, 768 },
        { -4352, 1280, -128, 1 },
        { -3328, 2560, -128 }
    },
    {
        { 2560, -2560, -1536, 2 },
        { 4352, -1280, 256, 1 },
        { 2560, 0, -768, 2 },
        { 4352, 1280, 128 },
        { 2560, 2560, 128, 1 },
        { -2560, -2560, -1536, 1 },
        { -4352, -1280, -256, 2 },
        { -2560, 0, 768 },
        { -4352, 1280, -128, 1 },
        { -2560, 2560, -128 }
    }
};

int frame15SciDt[][2][4] = {
    {
        { 608, 20, 639, 224 },
        { 0, 20, 31, 224 }
    },
    {
        { 512, 20, 616, 224 },
        { 24, 20, 128, 224 }
    },
    {
        { 464, 20, 616, 224 },
        { 24, 20, 176, 224 }
    }
};

/*
================
goFrame15

Flowers.
================
*/
static void goFrame15(FRAMEE *framee)
{
    int i;
    int prims;
    ttKRSPRITE *spr;
    ttTIM2_INFO *info;
    ttTIM2_ENV *env;
    FrameControl *fc = &frameControl;
    int rom;

    prims = setDefaultEnv(shadeOTP);

    for (i = 0; i < 2; i++) {
        for (i = 0; i < 10; i++) {
            int z = calcUseFrame();

            rom = frameSetDt[z].rom[frame15Dt[gameStatus.type][i][3] + 5];

            if (rom < 0) {
                continue;
            }
            info = &framee->sunnyInfo[i];
            env = &framee->sunnyEnv[i];

            if (i == 0 || i == 5) {
                prims += setScissor(shadeOTP, &framee->sunnysci[i / 5], frame15SciDt[gameStatus.type][i / 5][0],
                        frame15SciDt[gameStatus.type][i / 5][1], frame15SciDt[gameStatus.type][i / 5][2],
                        frame15SciDt[gameStatus.type][i / 5][3]);
            }

            prims += transFrameTex(shadeOTP, fc->rc, rom, info, &framee->summyLi[i * 2]);
            ttMakeTIM2Env(info, env);
            env->info.tex01.TFX = env->info.tex01e1.TFX = 0;

            spr = &framee->sunny[i];

            spr->xSize = 1280;
            spr->ySize = 1280;
            spr->prim = 0;
            spr->alpha = 128;

            spr->u0 = 0;
            spr->v0 = 0;
            spr->u1 = 1280;
            spr->v1 = 1280;

            prims += ttPutKRSprite(shadeOTP, spr, frame15Dt[gameStatus.type][i][0], frame15Dt[gameStatus.type][i][1],
                    PRIO_FRAMEE2, framee->sunnyR[i], 640, 640, env);

            framee->sunnyR[i] += frame15Dt[gameStatus.type][i][2];
        }
    }
    ttAdd2OTZ(shadeOTZP, PRIO_FRAMEE2, prims);

    goFrameCommon(framee);
}

static const short fr21xdt[][2] = {
    { -5440, 5440 },
    { -3904, 3904 },
    { -3584, 3584 }
};

/*
================
initFrame21
================
*/
static void initFrame21(FRAMEE *framee)
{
    framee->filmClock[0] = framee->filmClock[1] = 0;
}

/*
================
goFrame21

A film that runs.
================
*/
static void goFrame21(FRAMEE *framee)
{
    int i;
    int sd;
    int prims;    // unused in the original as well
    ttKRSPRITE *spr;
    ttTIM2_INFO *info;
    ttTIM2_ENV *env;
    FrameControl *fc;
    sceGsLoadImage *li;
    int rom;
    int z;

    spr = framee->filmSpr;
    info = framee->filmInfo;
    env = framee->filmEnv;
    fc = &frameControl;
    li = framee->filmLi;

    z = calcUseFrame();

    for (sd = 0; sd < 2; sd++) {
        int clk = framee->filmClock[sd];
        int x = fr21xdt[gameStatus.type][sd];

        for (i = 0; i < 5; i++, spr++, env++, li += 2, info++) {
            int prims;
            int y;

            rom = frameSetDt[z].rom[((sd * 5 + i - clk / 148) % 6 + 6) % 6 + 5];
            prims = transFrameTex(shadeOTP, fc->rc, rom, info, li);
            ttMakeTIM2Env(info, env);
            env->info.tex01.TFX = env->info.tex01e1.TFX = 0;

            spr->xSize = 2176;
            spr->ySize = 2368;
            spr->prim = 0;
            spr->alpha = 128;

            spr->u0 = spr->v0 = 0;

            spr->u1 = spr->xSize;
            spr->v1 = spr->ySize;

            if (sd == 0) {
                y = (clk % 148 - 147 + i * 148 - 256) << 4;
            } else {
                y = (147 - clk % 148 - i * 148 + 256) << 4;
            }
            prims += setDefaultEnv(shadeOTP);
            prims += ttPutKRSprite(shadeOTP, spr, x, y, PRIO_FRAMEE, sd * 0x80000, (spr->xSize / 2),
                    (spr->ySize / 2), env);
            ttAdd2OTZ(shadeOTZP, PRIO_FRAMEE, prims);
        }
        framee->filmClock[sd] += 2;
    }

    goFrameCommon(framee);
}

/*
================
initFrameCommon
================
*/
static void initFrameCommon(FRAMEE *framee)
{
}

/*
================
goFrameCommon
================
*/
static void goFrameCommon(FRAMEE *framee)
{
    int prims;
    ttKSPRITE *spr;
    ttTIM2_INFO *info;
    ttTIM2_ENV *env;
    FrameControl *fc = &frameControl;
    int rom;
    int z;

    z = calcUseFrame();

    spr = framee->frame;

    spr->xSize = 10240;
    spr->ySize = 8192;
    spr->prim = 0;
    spr->alpha = 128;

    spr->u0 = 0;
    spr->v0 = 0;
    spr->u1 = 10240;
    spr->v1 = 8192;

    rom = frameSetDt[z].rom[gameStatus.type + 1];
    info = fc->rc[rom].w;
    env = framee->frameEnv;

    prims = setDefaultEnv(shadeOTP);
    prims += transFrameTex(shadeOTP, fc->rc, rom, info, framee->li);
    ttMakeTIM2Env(info, env);
    env->info.tex01.TFX = env->info.tex01e1.TFX = 0;
    prims += setSemiTrans(shadeOTP, framee->semi_env, SEMI_CROSS);
    prims += ttPutKSprite(shadeOTP, spr, -(spr->xSize / 2), -(spr->ySize / 2), PRIO_FRAMEE, env);
    ttAdd2OTZ(shadeOTZP, PRIO_FRAMEE, prims);

    if (gameStatus.rtype) {
        goFrameRoll(framee);
    }
}

/*
================
initHFrameCommon0
================
*/
static void initHFrameCommon0(FRAMEE *framee)
{
}

/*
================
goHFrameCommon0
================
*/
static void goHFrameCommon0(FRAMEE *framee)
{
    int prims;
    ttKSPRITE *spr;
    ttTIM2_INFO *info;
    ttTIM2_ENV *env;
    FrameControl *fc = &frameControl;
    int rom;

    spr = framee->frame;

    spr->xSize = 10240;
    spr->ySize = 8192;
    spr->prim = 0;
    spr->alpha = 128;

    spr->u0 = 0;
    spr->v0 = 0;
    spr->u1 = 10240;
    spr->v1 = 8192;

    rom = frameSetHDt[gameStatus.htype].rom[FSR_H_DATA];
    info = fc->hrc[rom].w;
    env = framee->frameEnv;

    prims = setDefaultEnv(shadeOTP);
    prims += transFrameTex(shadeOTP, fc->hrc, rom, info, framee->li);
    ttMakeTIM2Env(info, env);
    env->info.tex01.TFX = env->info.tex01e1.TFX = 0;
    prims += setSemiTrans(shadeOTP, framee->semi_env, SEMI_CROSS);
    prims += ttPutKSprite(shadeOTP, spr, -(spr->xSize / 2), -(spr->ySize / 2), PRIO_FRAMEE, env);
    ttAdd2OTZ(shadeOTZP, PRIO_FRAMEE, prims);
}

/*
================
initHFrameCommon
================
*/
static void initHFrameCommon(FRAMEE *framee)
{
    int i;

    for (i = 0; i < 2; i++) {
        framee->grid_x[i] = framee->grid_y[i] = 0;
    }
}

short HF_grid_speed[][2] = {
    { -16, -16 },
    { 16, 32 }
};

/*
================
goHFrameCommon
================
*/
static void goHFrameCommon(FRAMEE *framee)
{
    int i;
    int prims;
    ttKSPRITE *spr;
    ttTIM2_INFO *info;
    ttTIM2_ENV *env;
    FrameControl *fc = &frameControl;
    int rom;

    goHFrameCommon0(framee);
    {
        int gx;    // unused in the original as well
        int gy;    // unused in the original as well

        spr = &framee->frame[3];

        spr->xSize = 10240;
        spr->ySize = 8192;
        spr->prim = 0;
        spr->alpha = 2;

        spr->u0 = 0;
        spr->v0 = 0;
        spr->u1 = 10240;
        spr->v1 = 8192;

        rom = frameSetHDt[gameStatus.htype].rom[FSR_H_COMMON];
        info = fc->hrc[rom].w;
        env = &framee->frameEnv[3];

        prims = setDefaultEnv(shadeOTP);
        prims += transFrameTex(shadeOTP, fc->hrc, rom, info, &framee->li[6]);
        prims += setSemiTrans(shadeOTP, &framee->semi_env[3], SEMI_CROSS);
        ttMakeTIM2Env(info, env);
        env->info.tex01.TFX = env->info.tex01e1.TFX = 0;
        prims += ttPutKSprite(shadeOTP, spr, -(spr->xSize / 2), -(spr->ySize / 2), PRIO_HFIELD_MASK, env);
        ttAdd2OTZ(shadeOTZP, PRIO_HFIELD_PRE, prims);
    }

    for (i = 0; i < 2; i++) {
        int gx;
        int gy;

        spr = &framee->frame[i + 1];

        spr->xSize = 10240;
        spr->ySize = 8192;
        spr->prim = 0;
        spr->alpha = 128;

        gx = framee->grid_x[i] & 0x7FF;
        gy = framee->grid_y[i] & 0x7FF;

        spr->u0 = gx;
        spr->v0 = gy;
        spr->u1 = gx + 10240;
        spr->v1 = gy + 8192;

        rom = frameSetHDt[gameStatus.htype].rom[i + 3];
        info = fc->hrc[rom].w;
        env = &framee->frameEnv[i + 1];

        prims = setDefaultEnv(shadeOTP);
        prims += transFrameTex(shadeOTP, fc->hrc, rom, info, &framee->li[i * 2 + 2]);
        ttMakeTIM2Env(info, env);
        env->info.tex01.TFX = env->info.tex01e1.TFX = 0;
        prims += setSemiTrans(shadeOTP, &framee->semi_env[i + 1], SEMI_CROSS);
        prims += ttPutKSprite(shadeOTP, spr, -(spr->xSize / 2), -(spr->ySize / 2), i + 12, env);
        ttAdd2OTZ(shadeOTZP, i + 12, prims);

        framee->grid_x[i] += HF_grid_speed[i][0];
        framee->grid_y[i] += HF_grid_speed[i][1];
    }
}

/*
================
initHFrame00
================
*/
static void initHFrame00(FRAMEE *framee)
{
    initHFrameCommon0(framee);

    framee->denkiClock = 0;
}

/*
================
goHFrame00
================
*/
static void goHFrame00(FRAMEE *framee)
{
    int prims;
    int id = (framee->denkiClock % 40) > 22;
    ttKSPRITE *spr = &framee->frame[1];
    ttTIM2_ENV *env = &framee->frameEnv[1];
    SEMI_TRANS_ENV *senv = &framee->semi_env[1];
    int rom;
    ttTIM2_INFO *info;
    FrameControl *fc;

    fc = &frameControl;

    goHFrameCommon0(framee);

    rom = frameSetHDt[gameStatus.htype].rom[id + 2];
    info = fc->hrc[rom].w;
    prims = transFrameTex(shadeOTP, fc->hrc, rom, info, &framee->li[2]);

    spr->xSize = 10240;
    spr->ySize = 8192;
    spr->prim = 0;
    spr->alpha = 128;
    spr->u0 = spr->v0 = 0;
    spr->u1 = spr->xSize;
    spr->v1 = spr->ySize;

    ttMakeTIM2Env(info, env);
    env->info.tex01.TFX = env->info.tex01e1.TFX = 0;
    prims += setDefaultEnv(shadeOTP);
    prims += setSemiTrans(shadeOTP, senv, SEMI_CROSS);
    prims += ttPutKSprite(shadeOTP, spr, -(spr->xSize / 2), -(spr->ySize / 2), PRIO_FRAMEE_DENKI, env);
    ttAdd2OTZ(shadeOTZP, PRIO_FRAMEE_DENKI, prims);

    framee->denkiClock++;
}

/*
================
initHFrame0x
================
*/
static void initHFrame0x(FRAMEE *framee)
{
    initHFrameCommon0(framee);
}

/*
================
goHFrame0x
================
*/
static void goHFrame0x(FRAMEE *framee)
{
    goHFrameCommon0(framee);
}

/*
================
initVFrameCommon
================
*/
static void initVFrameCommon(FRAMEE *framee)
{
}

/*
================
goVFrameCommon
================
*/
static void goVFrameCommon(FRAMEE *framee)
{
    int i;
    StripeDt *sdt;
    ttKRSPRITE *spr;
    ttTIM2_ENV *env;
    FIELD *field = framee->field;
    int rom;
    FrameControl *fc;
    ttTIM2_INFO *info;

    fc = &frameControl;

    sdt = stripeDt;
    spr = framee->rframe[frame & 1];
    env = framee->rframeEnv[frame & 1];

    rom = frameSetVDt[0].rom[FSR_V_DATA];
    info = fc->rc[rom].w;
    transFrameTex(mainOTP, fc->rc, rom, info, framee->li);

    setDefaultEnv(mainOTP);

    for (i = 0; i < 16U; i++, sdt++, spr++, env++) {
        ttMakeTIM2Env(info, env);

        spr->prim = 0;
        spr->xSize = sdt->xs << 4;
        spr->ySize = sdt->ys << 4;
        spr->u0 = sdt->u0 << 4;
        spr->v0 = sdt->v0 << 4;
        spr->u1 = sdt->u1 << 4;
        spr->v1 = sdt->v1 << 4;

        ttPutKRSprite(mainOTP, spr, (sdt->x << 4) + field->baseXp, (sdt->y << 4) + field->baseYp, PRIO_FRAMEE2, sdt->r,
                sdt->xo << 4, sdt->yo << 4, env);
    }
}

/*
================
initFrameRoll
================
*/
static void initFrameRoll(FRAMEE *framee)
{
    int i;
    ttKRSPRITE *spr = framee->rframe[0];

    for (i = 84; i--; spr++) {
        spr->prim = 0;
    }

    framee->roundClock = 0;
}

/*
================
goFrameRoll

The rollers.
================
*/
static void goFrameRoll(FRAMEE *framee)
{
    int i;
    FIELD *field = framee->field;
    int oldSciType;
    int sciCount;    // unused in the original as well
    RobotFrameDt *rdt;
    RobotCornerDt *cdt;
    OneScissor *sci;
    ttKRSPRITE *spr;
    ttTIM2_ENV *env;
    RobotSetDt *rsetdt;
    int rom;
    ttTIM2_INFO *info;
    FrameControl *fc;
    int z;

    rsetdt = &robotSetDt[framee->field->type];

    fc = &frameControl;
    z = calcUseFrame();

    oldSciType = -1;
    sci = framee->scissor;
    rdt = rsetdt->rdt;
    spr = framee->rframe[frame & 1];
    env = framee->rframeEnv[frame & 1];

    setDefaultEnv(mainOTP);
    rom = frameSetDt[z].rom[FSR_ROLL];
    info = fc->rc[rom].w;
    transFrameTex(mainOTP, fc->rc, rom, info, &framee->li[20]);

    for (i = rsetdt->rdt_q; i--; rdt++, spr++, env++) {
        int localClock;
        RobotFrameSciDt *sciDt;

        sciDt = &rsetdt->sci[rdt->sciType];

        if (rdt->sciType != oldSciType) {
            setScissor(mainOTP, sci, sciDt->scax0 + (field->baseXp >> 4) + 320,
                    (sciDt->scay0 + (field->baseYp >> 4) + 224) / 2,
                    sciDt->scax1 + (field->baseXp >> 4) + 320,
                    (sciDt->scay1 + (field->baseYp >> 4) + 224) / 2);

            oldSciType = rdt->sciType;
            sci++;
        }

        ttMakeTIM2Env(info, env);

        localClock =
                ((framee->roundClock + ((rdt->offset + 63) << 4)) % ((sciDt->length + 64) << 4)
                + ((sciDt->length + 64) << 4)) % ((sciDt->length + 64) << 4) - 1008;

        spr->xSize = 256;
        spr->ySize = 1024;
        spr->u0 = 0;
        spr->v0 = 0;
        spr->u1 = 256;
        spr->v1 = 1024;

        switch (rdt->dir) {
        case 0:
            ttPutKRSprite(mainOTP, spr, ((rdt->sx + 8) << 4) + field->baseXp, ((rdt->sy + 32) << 4) + localClock
                    + field->baseYp,
                    PRIO_FRAMEE_ROLL, gameStatus.rtype != 1 ? 0x100000 : 0x80000, 128, 512, env);
            break;
        case 1:
            ttPutKRSprite(mainOTP, spr, ((rdt->sx + 32) << 4) - localClock + field->baseXp - 1024,
                    ((rdt->sy + 8) << 4) + field->baseYp,
                    PRIO_FRAMEE_ROLL, gameStatus.rtype != 1 ? 0x140000 : 0xC0000, 128, 512, env);
            break;
        case 2:
            ttPutKRSprite(mainOTP, spr, ((rdt->sx - 8) << 4) + field->baseXp, ((rdt->sy - 32) << 4) - localClock
                    + field->baseYp,
                    PRIO_FRAMEE_ROLL, gameStatus.rtype != 1 ? 0x80000 : 0, 128, 512, env);
            break;
        case 3:
            ttPutKRSprite(mainOTP, spr, ((rdt->sx + 32) << 4) + localClock + field->baseXp, ((rdt->sy + 8) << 4)
                    + field->baseYp,
                    PRIO_FRAMEE_ROLL, gameStatus.rtype != 1 ? 0xC0000 : 0x40000, 128, 512, env);
            break;
        }
    }

    spr = &framee->rframe[frame & 1][34];
    env = &framee->rframeEnv[frame & 1][34];
    cdt = rsetdt->cdt[0];

    setDefaultEnv(mainOTP);

    for (i = rsetdt->cdt_q[0]; i--; cdt++, spr++, env++) {
        spr->xSize = 256;
        spr->ySize = 384;
        if (gameStatus.rtype == 1) {
            spr->u0 = 768;
            spr->v0 = 0;
            spr->u1 = 1024;
            spr->v1 = 384;
        } else {
            spr->u0 = 768;
            spr->v0 = 384;
            spr->u1 = 1024;
            spr->v1 = 768;
        }

        ttMakeTIM2Env(info, env);
        ttPutKRSprite(mainOTP, spr, cdt->x + cdt->ox + field->baseXp, cdt->y + cdt->oy + field->baseYp,
                PRIO_FRAMEE_ROLL2, cdt->r, 128, 192, env);
    }

    spr = &framee->rframe[frame & 1][38];
    env = &framee->rframeEnv[frame & 1][38];
    cdt = rsetdt->cdt[1];

    setDefaultEnv(mainOTP);

    for (i = rsetdt->cdt_q[1]; i--; cdt++, spr++, env++) {
        spr->xSize = 256;
        spr->ySize = 128;
        spr->u0 = 768;
        spr->v0 = 256;
        spr->u1 = 1024;
        spr->v1 = 384;

        ttMakeTIM2Env(info, env);
        ttPutKRSprite(mainOTP, spr, cdt->x + cdt->ox + field->baseXp, cdt->y + cdt->oy + field->baseYp,
                PRIO_FRAMEE_ROLL2, cdt->r, 128, 64, env);
    }

    framee->roundClock += gameStatus.rtype == 1 ? 64 : -64;
}

static int deadLineDt[] = { 11, 13, 7, 12, 8, 8, 8, 8, 11, 7, 11, 11, 12, 13, 17, 17 };

/*
================
dispDeadLine

The line that the bubbles mustn't cross.
================
*/
static void dispDeadLine(FRAMEE *framee)
{
    int hs;
    int ds;
    int cx;
    int cy;
    FIELD *field;
    ttKSPRITE *spr;
    ttTIM2_ENV *env;
    int rom;
    ttTIM2_INFO *info;
    FrameControl *fc;
    int z;

    field = framee->field;

    env = &framee->deadLineEnv;

    fc = &frameControl;
    z = calcUseFrame();

    hs = (field->bw.xnum * 32) << 4;

    if (gameStatus.htype < 0) {
        ds = hs;
    } else {
        ds = (deadLineDt[gameStatus.htype] * 32) << 4;
    }

    cx = field->baseXp + hs / 2;
    cy = field->baseYp + 4672;

    if (gameStatus.htype < 0) {
        if (gameStatus.mode == HITORI_DE_PUZZLE) {
            rom = frameSetDt[z].rom[FSR_LINEMOVE];
            info = fc->rc[rom].w;
            transFrameTex(mainOTP, fc->rc, rom, info, &framee->li[22]);
        } else {
            rom = frameSetVDt[0].rom[FSR_LINEMOVE];
            info = fc->rc[rom].w;
            transFrameTex(mainOTP, fc->rc, rom, info, &framee->li[22]);
        }
    } else {
        rom = frameSetHDt[gameStatus.htype].rom[FSR_LINEMOVE];
        info = fc->hrc[rom].w;
        transFrameTex(mainOTP, fc->hrc, rom, info, &framee->li[22]);
    }

    ttMakeTIM2Env(info, env);
    setDefaultEnv(mainOTP);

    spr = framee->deadLine;
    spr->xSize = 384;
    spr->ySize = 384;
    spr->prim = 0;
    spr->alpha = 128;
    spr->u0 = 896;
    spr->v0 = 0;
    spr->u1 = 1280;
    spr->v1 = 384;
    ttPutKSprite2(mainOTP, spr, cx - ds / 2 - 352, cy, PRIO_DEADLINE, env, 1);

    spr = &framee->deadLine[1];
    spr->xSize = 384;
    spr->ySize = 384;
    spr->prim = 0;
    spr->alpha = 128;
    spr->u0 = 896;
    spr->v0 = 0;
    spr->u1 = 1280;
    spr->v1 = 384;
    ttPutKSprite2(mainOTP, spr, ds / 2 + cx - 32, cy, PRIO_DEADLINE, env, 0);

    spr = &framee->deadLine[2];
    spr->xSize = ds + 64;
    spr->ySize = 384;
    spr->prim = 0;
    spr->alpha = 128;
    spr->u0 = 896;
    spr->v0 = 0;
    spr->u1 = 896;
    spr->v1 = 384;
    ttPutKSprite2(mainOTP, spr, cx - ds / 2 - 32, cy, PRIO_DEADLINE, env, 0);
}

/*
================
ipow
================
*/
static int ipow(int base, int d)
{
    int r = 1;

    while (d--) {
        r *= base;
    }
    return r;
}

static const int psmtbl[] = { 2, 1, 0, 20, 19 };

/*
================
transFrameTex

Adds texture code of rc to the drawing list. The sprite behind it can use it then.
================
*/
static int transFrameTex(ttOT *otP, RomCtrl *rc, int code, ttTIM2_INFO *info, sceGsLoadImage *li)
{
    int prims;
    int tw;
    int th;
    u_long128 *dataP;
    unsigned int tbp;
    unsigned int cbp;
    TIM2_PICTUREHEADER *ph;
    u_long128 *dp;
    u_long128 *cp;

    dataP = (u_long128 *) rc[code].param[0];

    ph = Tim2GetPictureHeader(dataP, 0);
    dp = (u_long128 *) ((int) ph + ph->HeaderSize);
    cp = (u_long128 *) ((int) (ph->HeaderSize + (int) ph) + ph->ImageSize);

    tw = ph->ImageWidth;
    th = ph->ImageHeight;

    ttSendTIM2Picture2(ph, 0, 0, info, 0);

    cbp = 14332;
    tbp = 14336;

    if (psmtbl[ph->ImageType - 1] == 20) {
        prims = ttLoadImage(otP, &li[1], cp, ph->ClutSize, cbp, 1, info->tex01.CPSM, 0, 0, 8, 2);
    } else {
        prims = ttLoadImage(otP, &li[1], cp, ph->ClutSize, cbp, 1, info->tex01.CPSM, 0, 0, 16, 16);
    }
    prims += ttLoadImage(otP, li, dp, ph->ImageSize, tbp, (ipow(2, info->tex01.TW) + 63) / 64, info->tex01.PSM, 0, 0,
            tw, th);
    info->tex01.CBP = info->tex01e0.CBP = info->tex01e1.CBP = cbp;
    info->tex01.TBP0 = info->tex01e0.TBP0 = info->tex01e1.TBP0 = tbp;
    info->tex01.TBW = info->tex01e0.TBW = info->tex01e1.TBW = Tim2CalcBufWidth(psmtbl[ph->ImageType - 1],
            ipow(2, info->tex01.TW));

    return prims;
}

static const unsigned char useFrameNormal[] =
        { 0, 1, 21, 3, 14, 18, 10, 16, 6, 9, 15, 20, 4, 24, 12, 11, 7, 22, 26, 17, 27, 8, 5, 2, 13, 23, 19 };

static const unsigned char useFrameClassic[] =
        { 27, 11, 2, 1, 26, 4, 23, 8, 10, 5, 7, 14, 13, 17, 12, 3, 15, 18, 22, 24, 19, 0, 9, 16, 21, 20, 25 };

/*
================
calcUseFrame

Which frame this zone has.
================
*/
static int calcUseFrame(void)
{
    if (gameStatus.mode == HITORI_DE_PUZZLE) {
        if (gameStatus.submode == SM_TRAINING) {
            return 28;
        } else if (gameStatus.submode == SM_NORMAL) {
            return useFrameNormal[gameStatus.zone];
        } else if (gameStatus.submode == SM_CLASSIC) {
            return useFrameClassic[gameStatus.zone];
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}
