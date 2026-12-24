// libdisp.c -- the display: video mode, frame buffers and their exchange

#include "common.h"

unsigned int screenW;
unsigned int screenH;
unsigned int screenDepth;
unsigned int isInter;
unsigned int isClear;
unsigned int viewoMode;
unsigned int zTest;
unsigned int zDepth;
static unsigned int isField;
static unsigned int videoMode;
static sceGsDBuffDc dbDc;
static sceGsDBuff db;
unsigned int frame;
int oddEven;

/*
================
ttInitDispMode

640 x 224, NTSC, interlaced, with a buffer for each field.
================
*/
void ttInitDispMode(void)
{
    screenW = 640;
    screenH = 224;
    screenDepth = 0;
    isInter = 1;
    isClear = 1;
    videoMode = 2;
    zTest = 2;
    zDepth = 58;
    isField = 1;

    if (isField == 1) {
        sceGsResetGraph(0, isInter, videoMode, isField);
        sceGsSyncPath(0, 0);

        sceGsSetDefDBuffDc(&dbDc, screenDepth, screenW, screenH, zTest, zDepth,
                isClear);

        dbDc.clear0.rgbaq.R = 0;
        dbDc.clear0.rgbaq.G = 0;
        dbDc.clear0.rgbaq.B = 0;
        dbDc.clear1.rgbaq.R = 0;
        dbDc.clear1.rgbaq.G = 0;
        dbDc.clear1.rgbaq.B = 0;
    } else {
        sceGsResetGraph(0, isInter, videoMode, isField);
        sceGsSyncPath(0, 0);

        sceGsSetDefDBuff(&db, screenDepth, screenW, screenH, zTest, zDepth,
                isClear);

        db.clear0.rgbaq.R = 0;
        db.clear0.rgbaq.G = 0;
        db.clear0.rgbaq.B = 0;
        db.clear1.rgbaq.R = 0;
        db.clear1.rgbaq.G = 0;
        db.clear1.rgbaq.B = 0;
    }

    oddEven = 0;
    frame = 0;
    FlushCache(0);
}

/*
================
ttSwapDB

Shows the picture that was just drawn. f is the field, 0 or 1.
================
*/
void ttSwapDB(int f)
{
    if (isField == 1) {
        oddEven = f;
        if (isInter == 1) {
            if (frame & 1) {
                sceGsSetHalfOffset(&dbDc.draw11, 2048, 2048, oddEven);
                sceGsSetHalfOffset2(&dbDc.draw12, 2048, 2048, oddEven);
            } else {
                sceGsSetHalfOffset(&dbDc.draw01, 2048, 2048, oddEven);
                sceGsSetHalfOffset2(&dbDc.draw02, 2048, 2048, oddEven);
            }
        }
        FlushCache(0);
        sceGsSwapDBuffDc(&dbDc, frame);

        while (*D2_CHCR & 0x100) {
        }
        frame++;
    } else {
        sceGsSyncV(0);

        sceGsSwapDBuff(&db, frame);

        while (*D2_CHCR & 0x100) {
        }
        frame++;
    }
}

/*
================
ttChangeResolution
================
*/
void ttChangeResolution(unsigned int scrW, unsigned int scrH, unsigned int dispMode, unsigned int isInt)
{
    screenW = scrW;
    screenH = scrH;
    isField = dispMode;
    isInter = isInt;

    sceGsResetGraph(0, isInter, videoMode, isField);
    sceGsSyncPath(0, 0);
    if (isField == 1) {
        sceGsSetDefDBuffDc(&dbDc, screenDepth, screenW, screenH, zTest, zDepth,
                isClear);

        dbDc.clear0.rgbaq.R = 0;
        dbDc.clear0.rgbaq.G = 0;
        dbDc.clear0.rgbaq.B = 0;
        dbDc.clear1.rgbaq.R = 0;
        dbDc.clear1.rgbaq.G = 0;
        dbDc.clear1.rgbaq.B = 0;
    } else {
        sceGsSetDefDBuff(&db, screenDepth, screenW, screenH, zTest, zDepth,
                isClear);

        db.clear0.rgbaq.R = 0;
        db.clear0.rgbaq.G = 0;
        db.clear0.rgbaq.B = 0;
        db.clear1.rgbaq.R = 0;
        db.clear1.rgbaq.G = 0;
        db.clear1.rgbaq.B = 0;
    }
    FlushCache(0);
}

/*
================
updateDB

Sets the drawing environments up again, after something else used the drawing hardware.
================
*/
void updateDB(void)
{
    sceGsSetDefDBuffDc(&dbDc, screenDepth, screenW, screenH, zTest, zDepth,
            isClear);

    dbDc.clear0.rgbaq.R = 0;
    dbDc.clear0.rgbaq.G = 0;
    dbDc.clear0.rgbaq.B = 0;
    dbDc.clear1.rgbaq.R = 0;
    dbDc.clear1.rgbaq.G = 0;
    dbDc.clear1.rgbaq.B = 0;
}
