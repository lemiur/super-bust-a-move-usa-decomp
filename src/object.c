// object.c -- places a 3D model in the world and draws it

#include "common.h"

static sceVu0FVECTOR defaultScale = { 1.0f, 1.0f, 1.0f, 1.0f };
static sceVu0FMATRIX lightMtx0 = { { -0.55f, 0.33f, -0.77f } };
static char c[256];
static ttTIM2_INFO dmyTim2InfoTable[16];
static ttTIM2_ENV dmyTim2EnvTable[16];
static sceVu0FMATRIX lightMtx;
sceVu0IVECTOR lv;

/*
================
ttInitObject
================
*/
void ttInitObject(u_long128 *modelP, ttTIM2_INFO *info)
{
    ttDBScale(modelP, defaultScale);
    ttDBTexBind(modelP, info);
}

/*
================
ttSetTransObject
================
*/
void ttSetTransObject(ttOBJECT *objectP, float x, float y, float z)
{
    objectP->baseTrans[0] = x;
    objectP->baseTrans[1] = y;
    objectP->baseTrans[2] = z;
}

/*
================
ttSetRotObject
================
*/
void ttSetRotObject(ttOBJECT *objectP, float x, float y, float z)
{
    objectP->baseRot[0] = x;
    objectP->baseRot[1] = y;
    objectP->baseRot[2] = z;
}

/*
================
ttSetScaleObject
================
*/
void ttSetScaleObject(ttOBJECT *objectP, float x, float y, float z)
{
    objectP->baseScale[0] = x;
    objectP->baseScale[1] = y;
    objectP->baseScale[2] = z;
}

/*
================
ttCleanObject
================
*/
void ttCleanObject(ttOBJECT *objectP)
{
    free(objectP->modelP);
}

/*
================
ttCalcObjectMtx
================
*/
void ttCalcObjectMtx(ttOBJECT *objectP, sceVu0FMATRIX *world)
{
    sceVu0FMATRIX temp;
    sceVu0FMATRIX wm;

    sceVu0CopyMatrix(wm, (float (*)[4]) world);

    sceVu0UnitMatrix(objectP->baseMatrix);
    sceVu0UnitMatrix(temp);
    temp[0][0] = objectP->baseScale[0];
    temp[1][1] = objectP->baseScale[1];
    temp[2][2] = objectP->baseScale[2];
    sceVu0MulMatrix(objectP->baseMatrix, temp, objectP->baseMatrix);

    sceVu0RotMatrixY(objectP->baseMatrix, objectP->baseMatrix, objectP->baseRot[1]);
    sceVu0RotMatrixX(objectP->baseMatrix, objectP->baseMatrix, objectP->baseRot[0]);
    sceVu0RotMatrixZ(objectP->baseMatrix, objectP->baseMatrix, objectP->baseRot[2]);

    sceVu0TransMatrix(objectP->baseMatrix, objectP->baseMatrix, objectP->baseTrans);

    sceVu0MulMatrix(wm, objectP->baseMatrix, wm);
    sceVu0CopyMatrix(objectP->wlMatrix, wm);
}

/*
================
ttPutObject
================
*/
void ttPutObject(ttOBJECT *objectP)
{
    unsigned int *pTop;
    unsigned int length;
    unsigned int version;
    int i;    // unused in the original as well
    int j;    // unused in the original as well
    int k;    // unused in the original as well
    sceVu0FMATRIX temp;

    sceVu0CopyMatrix(temp, objectP->wlMatrix);
    ttDBSetLightInfo(temp, &objectP->dbInfo);

    sceVu0CopyMatrix(temp, objectP->wlMatrix);

    sceVu0MulMatrix(temp, ttDefaultView.wv, temp);
    sceVu0MulMatrix(objectP->dbInfo.myMatrix, ttDefaultScreen.vs, temp);

    objectP->dbInfo.param[0] = 0;
    objectP->dbInfo.param[1] = 0;
    objectP->dbInfo.param[2] = 0;
    objectP->dbInfo.param[3] = 1;

    pTop = (unsigned int *) objectP->modelP;
    length = *pTop;
    version = pTop[1];
    pTop += 4;

    if (version == 2) {
        ttAdd2OT(mainOTP, objectP->dbInfo.vifCode, 17);

        ttAdd2OT(mainOTP, pTop, (length - 1) >> 4);
    }
}

static sceVu0FVECTOR lightRot = { 0.0f, 1.5707964f };

static sceVu0FVECTOR lightTrans = { 1.0f };

/*
================
ttPutLightObject

Turns the light with the second pad.
================
*/
void ttPutLightObject(void)
{
    long pad = inkeyP[1]->rawData;

    sceVu0UnitMatrix(lightMtx0);

    lv[0] = lv[0] + ((pad & 0x80 ? 4096 : 0) + (pad & 0x8000 ? -4096 : 0));
    lv[1] = lv[1] + ((pad & 0x10 ? 4096 : 0) + (pad & 0x1000 ? -4096 : 0));
    lv[2] = lv[2] + ((pad & 0x20 ? 4096 : 0) + (pad & 0x2000 ? -4096 : 0));

    LOCATE(2, 2);
    sprintf(c, "LIGHT: %08X", lv[0]);
    pstr(c);
    LOCATE(2, 3);
    sprintf(c, "     : %08X", lv[1]);
    pstr(c);
    LOCATE(2, 4);
    sprintf(c, "     : %08X", lv[2]);
    pstr(c);

    lightRot[0] = ANG2RAD(lv[0]);
    lightRot[1] = ANG2RAD(lv[1]);
    lightRot[2] = ANG2RAD(lv[2]);

    ttRotMatrix(lightMtx0, lightRot, lightTrans);
    sceVu0UnitMatrix(lightMtx0);
    sceVu0RotMatrix(lightMtx0, lightMtx0, lightRot);
}

/*
================
ttRotLightObject
================
*/
void ttRotLightObject(float *rot)
{
    lightRot[0] = *rot;
    lightRot[1] = rot[1];
    lightRot[2] = rot[2];
}

/*
================
ttPutSimpleObject
================
*/
void ttPutSimpleObject(ttOBJECT *objectP)
{
    ttDBSetLightMatrix(lightMtx0);

    ttPutObject(objectP);
}

/*
================
ttTrans360ToPI

Degrees to radians, from -pi to pi.
================
*/
float ttTrans360ToPI(float dosuu)
{
    float one;

    while (dosuu < 0.0f) {
        dosuu += 360.0f;
    }
    while (dosuu >= 360.0f) {
        dosuu -= 360.0f;
    }
    dosuu -= 180.0f;

    one = DEG2RAD(1.0f);
    dosuu *= one;

    if (dosuu < DEG2RAD(-180.0f)) {
        return DEG2RAD(-180.0f);
    }
    if (dosuu > 3.1415927f) {
        return 3.1415927f;
    }
    return dosuu;
}
