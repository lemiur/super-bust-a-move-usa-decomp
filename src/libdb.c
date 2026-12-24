// libdb.c -- prepares 3D models: light, fog and clipping for the program of vector unit 1, and changes in their data

#include "common.h"

sceVu0FVECTOR ttBaseColor = { 128.0f, 128.0f, 128.0f, 128.0f };
ttDB_COMMON_INFO ttDBCommonInfo;
sceVu0FVECTOR ttFA;
sceVu0FVECTOR ttFB;
sceVu0FMATRIX ttLightColorMatrix;
sceVu0FMATRIX ttLightMatrix;
sceVu0FMATRIX ttLightPosition;
sceVu0FMATRIX ttClippingMatrix;

/*
================
ttDBTransVU1Program

Sends the program to the vector unit.
================
*/
void ttDBTransVU1Program(int programNo)
{
    dmaVif->chcr.TTE = 1;
    sceDmaSend(dmaVif, &lib_vu1_start);
    sceGsSyncPath(0, 0);
}

/*
================
ttDBPresetInfo
================
*/
void ttDBPresetInfo(ttDB_INFO *infoP)
{
    infoP->vifCode[0] = 0x11000000;
    infoP->vifCode[1] = 50331748;
    infoP->vifCode[2] = 33554982;
    infoP->vifCode[3] = 0x6C0F0000;

    infoP->vifCode2[0] = 0;
    infoP->vifCode2[1] = 0;
    infoP->vifCode2[2] = 0;
    infoP->vifCode2[3] = ((unsigned int) &lib_vu1_main >> 3) | 0x14000000;
}

/*
================
dumpQW
================
*/
static void dumpQW(unsigned int *p)
{
    int i;
    unsigned int *p2;

    p2 = &p[3];
    for (i = 0; i < 4; i++) {
        printf("%08x_", *p2);
        p2--;
    }
    printf("\n");
}

/*
================
ttDBSetLightInfo

Turns the lights into the space of the model with matrix m.
================
*/
void ttDBSetLightInfo(float (*m)[4], ttDB_INFO *infoP)
{
    int l;
    int i;
    int j;
    sceVu0FMATRIX m0;
    sceVu0FMATRIX m1;
    sceVu0FMATRIX lightMatrix;

    sceVu0InversMatrix(m1, m);

    for (l = 0; l < 3; l++) {
        sceVu0UnitMatrix(m0);
        m0[3][0] = ttLightPosition[l][0];
        m0[3][1] = ttLightPosition[l][1];
        m0[3][2] = ttLightPosition[l][2];
        sceVu0MulMatrix(m0, m1, m0);

        infoP->myLightPosition[l][0] = m0[3][0];
        infoP->myLightPosition[l][1] = m0[3][1];
        infoP->myLightPosition[l][2] = m0[3][2];
    }

    sceVu0InversMatrix(m1, m);
    sceVu0MulMatrix(lightMatrix, m1, ttLightMatrix);

    for (j = 0; j < 3; j++) {
        for (i = 0; i < 3; i++) {
            infoP->myLightMatrix[j][i] = lightMatrix[i][j];
        }
    }
}

/*
================
ttDBSetCommonInfo
================
*/
void ttDBSetCommonInfo(ttDB_COMMON_INFO *infoP)
{
    infoP->vifCode[0] = 0x11000000;
    infoP->vifCode[1] = 50331748;
    infoP->vifCode[2] = 33554982;
    infoP->vifCode[3] = 0x6C180000;

    infoP->vifCode2[0] = 0;
    infoP->vifCode2[1] = 0;
    infoP->vifCode2[2] = 0;

    infoP->vifCode2[3] = 0;

    infoP->myClippingMatrix[0][0] = ttClippingMatrix[0][0];
    infoP->myClippingMatrix[0][1] = ttClippingMatrix[0][1];
    infoP->myClippingMatrix[0][2] = ttClippingMatrix[0][2];
    infoP->myClippingMatrix[0][3] = ttClippingMatrix[0][3];
    infoP->myClippingMatrix[1][0] = ttClippingMatrix[1][0];
    infoP->myClippingMatrix[1][1] = ttClippingMatrix[1][1];
    infoP->myClippingMatrix[1][2] = ttClippingMatrix[1][2];
    infoP->myClippingMatrix[1][3] = ttClippingMatrix[1][3];

    infoP->myClippingMatrix[2][0] = ttFA[0];
    infoP->myClippingMatrix[2][1] = ttFA[1];
    infoP->myClippingMatrix[2][2] = ttFA[2];
    infoP->myClippingMatrix[2][3] = ttFA[3];
    infoP->myClippingMatrix[3][0] = ttFB[0];
    infoP->myClippingMatrix[3][1] = ttFB[1];
    infoP->myClippingMatrix[3][2] = ttFB[2];
    infoP->myClippingMatrix[3][3] = ttFB[3];

    infoP->myBaseColor[0] = ttBaseColor[0];
    infoP->myBaseColor[1] = ttBaseColor[1];
    infoP->myBaseColor[2] = ttBaseColor[2];
    infoP->myBaseColor[3] = ttBaseColor[3];

    sceVu0CopyMatrix(infoP->myLightColor, ttLightColorMatrix);
}

/*
================
ttDBSetFogParameter
================
*/
void ttDBSetFogParameter(float fMin, float fMax, float fogNear, float fogFar)
{
    ttFA[3] = ((fMin - fMax) * (fogFar + fogNear) / (fogFar - fogNear) + (fMin + fMax)) / 2.0f;
    ttFB[3] = fogFar * fogNear * (fMax - fMin) / (fogFar - fogNear);
    FlushCache(0);
}

/*
================
ttDBSetClippingParameter
================
*/
void ttDBSetClippingParameter(float xMin, float xMax, float yMin, float yMax, float zMin, float zMax)
{
    ttClippingMatrix[0][0] = xMin + 2048.0f;
    ttClippingMatrix[0][1] = yMin + 2048.0f;
    ttClippingMatrix[0][2] = 0.0f;
    ttClippingMatrix[0][3] = zMin;

    ttClippingMatrix[1][0] = xMax + 2048.0f;
    ttClippingMatrix[1][1] = yMax + 2048.0f;
    ttClippingMatrix[1][2] = 0.0f;
    ttClippingMatrix[1][3] = zMax;
}

/*
================
ttDBSetLightMatrix
================
*/
void ttDBSetLightMatrix(float (*mtx)[4])
{
    sceVu0CopyMatrix(ttLightMatrix, mtx);
}

/*
================
ttDBSetLightColorMatrix
================
*/
void ttDBSetLightColorMatrix(float (*mtx)[4])
{
    sceVu0CopyMatrix(ttLightColorMatrix, mtx);
}

/*
================
ttDBSetLightPosition
================
*/
void ttDBSetLightPosition(float (*mtx)[4])
{
    sceVu0CopyMatrix(ttLightPosition, mtx);
}

/*
================
ttDBSetAmbient
================
*/
void ttDBSetAmbient(float *a)
{
    ttLightColorMatrix[3][0] = *a;
    ttLightColorMatrix[3][1] = a[1];
    ttLightColorMatrix[3][2] = a[2];
    ttLightColorMatrix[3][3] = a[3];
}

/*
================
ttDBSetBaseColor
================
*/
void ttDBSetBaseColor(float *a)
{
    ttBaseColor[0] = *a;
    ttBaseColor[1] = a[1];
    ttBaseColor[2] = a[2];
    ttBaseColor[3] = a[3];
}

/*
================
ttDBSetPrim
================
*/
void ttDBSetPrim(u_long128 *dbP, unsigned int prim)
{
    unsigned int *tempP;
    unsigned int *nextP;
    unsigned int version;
    unsigned int length;
    unsigned int isVertColor;
    unsigned int qw[4];
    unsigned int elementLength;
    unsigned int elementInfo;
    unsigned int texID;
    unsigned int d3;
    unsigned int regsNum;

    tempP = (unsigned int *) dbP;

    length = *tempP;
    version = tempP[1];
    tempP += 4;

    tempP += 4;

    while (1) {
        elementLength = *tempP++;
        elementInfo = *tempP++;
        texID = *tempP++;
        texID &= 0xFF;
        d3 = *tempP++;
        if (elementLength == 0xFFFFFFFF) {
            break;
        }
        regsNum = elementInfo & 0xF;
        isVertColor = elementInfo & 0x100;
        nextP = &tempP[elementLength * 4];

        if (regsNum) {
            tempP += 4;

            tempP = &tempP[regsNum * 4];
        }

        if (isVertColor == 0) {
            tempP += 4;
        }

        qw[0] = *tempP++;
        qw[1] = *tempP;
        qw[1] |= prim << 15;
        *tempP++ = qw[1];
        FlushCache(0);

        tempP = nextP;
    }
}

/*
================
ttDBResetPrim
================
*/
void ttDBResetPrim(u_long128 *dbP, unsigned int prim)
{
    unsigned int *tempP;
    unsigned int *nextP;
    unsigned int version;
    unsigned int length;
    unsigned int isVertColor;
    unsigned int qw[4];
    unsigned int elementLength;
    unsigned int elementInfo;
    unsigned int texID;
    unsigned int d3;
    unsigned int regsNum;
    unsigned int a0;
    unsigned int a1;
    unsigned int bf;

    tempP = (unsigned int *) dbP;

    length = *tempP;
    version = tempP[1];
    tempP += 4;

    tempP += 4;

    while (1) {
        elementLength = *tempP++;
        elementInfo = *tempP++;
        texID = *tempP++;
        texID &= 0xFF;
        d3 = *tempP++;
        if (elementLength == 0xFFFFFFFF) {
            break;
        }
        regsNum = elementInfo & 0xF;
        isVertColor = elementInfo & 0x100;
        nextP = &tempP[elementLength * 4];

        if (regsNum) {
            tempP += 4;

            tempP = &tempP[regsNum * 4];
        }

        if (isVertColor == 0) {
            tempP += 4;
        }

        bf = ~(prim << 15) | ~0x3FF8000;
        qw[0] = *tempP++;
        a1 = a0 = *tempP;
        a0 &= bf;
        *tempP++ = a0;
        FlushCache(0);

        tempP = nextP;
    }
}

/*
================
ttDBScale

Multiplies all vertices of the model.
================
*/
void ttDBScale(u_long128 *dbP, float *scale)
{
    unsigned int *tempP;
    unsigned int *nextP;
    unsigned int *vertP;
    unsigned int version;
    unsigned int length;
    unsigned int isVertColor;
    unsigned int nPrim;
    unsigned int qw[4];
    unsigned int elementLength;
    unsigned int elementInfo;
    unsigned int texID;
    unsigned int d3;
    unsigned int regsNum;
    int i;
    float X;
    float Y;
    float Z;

    tempP = (unsigned int *) dbP;

    length = *tempP;
    version = tempP[1];
    tempP += 4;

    tempP += 4;

    while (1) {
        elementLength = *tempP++;
        elementInfo = *tempP++;
        texID = *tempP++;
        texID &= 0xFF;
        d3 = *tempP++;
        if (elementLength == 0xFFFFFFFF) {
            break;
        }
        regsNum = elementInfo & 0xF;

        nextP = &tempP[elementLength * 4];

        if (regsNum) {
            tempP = &tempP[(regsNum + 1) * 4];
        }
        isVertColor = elementInfo & 0x100;

        if (isVertColor == 0) {
            tempP += 4;
        }

        nPrim = *tempP & 0x7FFF;

        tempP += 4;

        for (i = 0; i < nPrim; i++) {
            vertP = tempP;

            qw[0] = *tempP++;
            qw[1] = *tempP++;
            qw[2] = *tempP++;
            qw[3] = *tempP++;
            FlushCache(0);

            X = *(float *) &qw[0] * scale[0];
            Y = *(float *) &qw[1] * scale[1];
            Z = *(float *) &qw[2] * scale[2];
            FlushCache(0);

            *vertP++ = *(unsigned int *) &X;
            *vertP++ = *(unsigned int *) &Y;
            *vertP++ = *(unsigned int *) &Z;
        }

        tempP = nextP;
    }
    printf("ttDBScale exitting.\n");
}

/*
================
ttDBDumpInfo

Prints a whole model.
================
*/
void ttDBDumpInfo(u_long128 *dbP)
{
    unsigned int *tempP;
    unsigned int *nextP;
    unsigned int version;
    unsigned int length;
    unsigned int isVertColor;
    unsigned int nPrim;
    unsigned int isTex;
    unsigned int elementLength;
    unsigned int elementInfo;
    unsigned int texID;
    unsigned int d3;
    unsigned int regsNum;
    int i;
    float v[4];
    float alpha;

    tempP = (unsigned int *) dbP;

    length = *tempP;
    version = tempP[1];
    tempP += 4;
    printf("%d\n", version);

    tempP += 4;

    while (1) {
        printf("** element header\n");
        dumpQW(tempP);

        elementLength = *tempP++;
        elementInfo = *tempP++;
        texID = *tempP++;
        texID &= 0xFF;
        d3 = *tempP++;
        if (elementLength == 0xFFFFFFFF) {
            break;
        }
        regsNum = elementInfo & 0xF;
        isVertColor = elementInfo & 0x100;
        isTex = elementInfo & 0x10;
        if (isTex) {
            printf("isTex=%d\n", isTex);
            printf("texID=%d\n", texID);
        }
        printf("regs=%d\n", regsNum);
        printf("vertColor=%d\n", isVertColor);
        nextP = &tempP[elementLength * 4];

        if (regsNum) {
            printf("** GS registerse GIFtag\n");
            dumpQW(tempP);
            tempP += 4;

            printf("** GS registerse =%d\n", regsNum * 2);
            {
                unsigned int *dP;
                unsigned int low;
                unsigned int high;

                dP = tempP;
                for (i = 0; i < regsNum * 2; i++) {
                    low = *dP++;
                    high = *dP++;
                    printf("%08x", high);
                    printf("%08x\n", low);
                }
            }
            tempP = &tempP[regsNum * 4];
        }
        alpha = 128.0f;

        if (isVertColor == 0) {
            printf("** base color\n");
            tempP[3] = *(unsigned int *) &alpha;
            FlushCache(0);
            dumpQW(tempP);
            *(unsigned int *) &v[0] = *tempP++;
            *(unsigned int *) &v[1] = *tempP++;
            *(unsigned int *) &v[2] = *tempP++;
            *(unsigned int *) &v[3] = *tempP++;
            printf("%f,%f,%f,%f\n", v[0], v[1], v[2], v[3]);
        }

        nPrim = *tempP & 0x7FFF;
        printf("** PRIM\n");
        dumpQW(tempP);
        tempP += 4;

        printf("** vertex\n");
        for (i = 0; i < nPrim; i++) {
            *(unsigned int *) &v[0] = *tempP++;
            *(unsigned int *) &v[1] = *tempP++;
            *(unsigned int *) &v[2] = *tempP++;
            *(unsigned int *) &v[3] = *tempP++;
            printf("%f,%f,%f,%f\n", v[0], v[1], v[2], v[3]);
        }
        printf("** normal\n");
        for (i = 0; i < nPrim; i++) {
            *(unsigned int *) &v[0] = *tempP++;
            *(unsigned int *) &v[1] = *tempP++;
            *(unsigned int *) &v[2] = *tempP++;
            *(unsigned int *) &v[3] = *tempP++;
            printf("%f,%f,%f,%f\n", v[0], v[1], v[2], v[3]);
        }
        if (isVertColor) {
            printf("vertex color\n");
            for (i = 0; i < nPrim; i++) {
                *(unsigned int *) &v[0] = *tempP++;
                *(unsigned int *) &v[1] = *tempP++;
                *(unsigned int *) &v[2] = *tempP++;
                *(unsigned int *) &v[3] = *tempP++;
                printf("%f,%f,%f,%f\n", v[0], v[1], v[2], v[3]);
            }
        }
        if (isTex) {
            printf("** uv\n");
            for (i = 0; i < nPrim; i++) {
                *(unsigned int *) &v[0] = *tempP++;
                *(unsigned int *) &v[1] = *tempP++;
                *(unsigned int *) &v[2] = *tempP++;
                *(unsigned int *) &v[3] = *tempP++;
                printf("%f,%f,%f,%f\n", v[0], v[1], v[2], v[3]);
            }
        }

        tempP = nextP;
    }
}
