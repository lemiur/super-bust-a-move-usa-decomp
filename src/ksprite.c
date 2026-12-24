// ksprite.c -- the sprites of the game: flat pictures through path 1, some of them turned

#include "common.h"
#include "const.h"

static u_long giftag2a[2] = { 0x7400000000008000L, 0xF535310 };
static u_long giftagSpr2[2] = { 0xB400000000008000L, 0xF5353535310L };
static u_long giftag2[2] = { 0x5400000000008000L, 0xF5510 };
static u_long giftag3[2] = { 0x5400000000008000L, 0xF5510 };
static sceVu0FVECTOR vertexFTable[4];
static sceVu0IVECTOR vertexITable[4];

/*
================
ttMakeVerKSprite

The corners of a sprite of this size.
================
*/
static void ttMakeVerKSprite(int xSize, int ySize)
{
    vertexITable[0][0] = FB_CENTER_X << 4;
    vertexITable[0][1] = FB_CENTER_Y << 4;
    vertexITable[0][2] = 0;
    vertexITable[1][0] = (FB_CENTER_X << 4) + xSize;
    vertexITable[1][1] = (FB_CENTER_Y << 4) + ySize;
    vertexITable[1][2] = 0;
}

/*
================
ttAddVerKSprite
================
*/
static void ttAddVerKSprite(int x, int y, int z)
{
    vertexITable[0][0] += x;
    vertexITable[0][1] += y;
    vertexITable[0][2] += z;
    vertexITable[1][0] += x;
    vertexITable[1][1] += y;
    vertexITable[1][2] += z;
}

/*
================
ttMakeVerKRSprite

The corners of a sprite that is turned by r around (ofx, ofy). The y axis has half as many lines.
================
*/
static void ttMakeVerKRSprite(ttKRSPRITE *spr, int x, int y, int z, int r, int ofx, int ofy, int xs, int ys)
{
    int i;
    sceVu0FMATRIX m;
    sceVu0FVECTOR v[4];

    sceVu0UnitMatrix(m);
    sceVu0RotMatrixZ(m, m, ANG2RAD(r));
    v[0][0] = v[2][0] = -ofx;
    v[1][0] = v[3][0] = -ofx + xs;
    v[0][1] = v[1][1] = -ofy;
    v[2][1] = v[3][1] = -ofy + ys;

    for (i = 0; i < 4; i++) {
        sceVu0ApplyMatrix(v[i], m, v[i]);
        vertexITable[i][0] = (int) v[i][0] + x + (FB_CENTER_X << 4);
        vertexITable[i][1] = (int) (v[i][1] / 2.0f) + y + (FB_CENTER_Y << 4);
        vertexITable[i][2] = z;
    }
}

/*
================
ttMakePacketKSprite

inv: bit 0 mirrors the picture, bit 1 turns it upside down.
================
*/
static void ttMakePacketKSprite(ttKSPRITE *spr, int inv)
{
    sceVif1Packet packet;
    unsigned int *dp;
    ttKPLANE *planeP = &spr->plane[frameNo];
    unsigned int x[2];
    unsigned int y[2];
    float fog;

    fog = 1.0f;

    dp = (unsigned int *) planeP;

    sceVif1PkInit(&packet, (u_long128 *) dp);
    sceVif1PkReset(&packet);
    sceVif1PkCnt(&packet, 0);
    sceVif1PkOpenDirectCode(&packet, 0);

    sceVif1PkOpenGifTag(&packet, *(u_long128 *) giftagAD);
    sceVif1PkAddGsData(&packet, 0);
    sceVif1PkAddGsData(&packet, 63);
    sceVif1PkCloseGifTag(&packet);

    sceVif1PkOpenGifTag(&packet, *(u_long128 *) giftag2a);

    sceVif1PkAddGsData(&packet, (spr->prim | 0x156));

    sceVif1PkAddGsData(&packet, ((long) spr->alpha << 24) | 0x808080 | ((long) *(unsigned int *) &fog << 32));

    if (!(inv & 1)) {
        x[0] = vertexITable[0][0];
        x[1] = vertexITable[1][0];
    } else {
        x[0] = vertexITable[1][0];
        x[1] = vertexITable[0][0];
    }

    if (!(inv & 2)) {
        y[0] = vertexITable[0][1];
        y[1] = vertexITable[1][1];
    } else {
        y[0] = vertexITable[1][1];
        y[1] = vertexITable[0][1];
    }

    sceVif1PkAddGsData(&packet, spr->u0 | ((long) spr->v0 << 16));
    sceVif1PkAddGsData(&packet, x[0] | ((long) y[0] << 16) | ((long) vertexITable[0][2] << 32));

    sceVif1PkAddGsData(&packet, spr->u1 | ((long) spr->v1 << 16));
    sceVif1PkAddGsData(&packet, x[1] | ((long) y[1] << 16) | ((long) vertexITable[1][2] << 32));

    sceVif1PkAddGsData(&packet, 0);
    sceVif1PkCloseGifTag(&packet);

    sceVif1PkCloseDirectCode(&packet);
    sceVif1PkTerminate(&packet);
}

/*
================
ttMakePacketKRSprite
================
*/
static void ttMakePacketKRSprite(ttKRSPRITE *spr, int inv)
{
    sceVif1Packet packet;
    unsigned int *dp;
    ttKRPLANE *planeP = &spr->plane[frameNo];
    float fog = 1.0f;
    unsigned int tmp;

    dp = (unsigned int *) planeP;

    sceVif1PkInit(&packet, (u_long128 *) dp);
    sceVif1PkReset(&packet);
    sceVif1PkCnt(&packet, 0);
    sceVif1PkOpenDirectCode(&packet, 0);

    sceVif1PkOpenGifTag(&packet, *(u_long128 *) giftagAD);
    sceVif1PkAddGsData(&packet, 0);
    sceVif1PkAddGsData(&packet, 63);
    sceVif1PkCloseGifTag(&packet);

    sceVif1PkOpenGifTag(&packet, *(u_long128 *) giftagSpr2);

    sceVif1PkAddGsData(&packet, (spr->prim | 0x154));

    sceVif1PkAddGsData(&packet, ((long) spr->alpha << 24) | 0x808080 | ((long) *(unsigned int *) &fog << 32));

    if (inv & 1) {
        tmp = vertexITable[0][0];
        vertexITable[0][0] = vertexITable[1][0];
        vertexITable[1][0] = tmp;
        tmp = vertexITable[0][1];
        vertexITable[0][1] = vertexITable[1][1];
        vertexITable[1][1] = tmp;
        tmp = vertexITable[2][0];
        vertexITable[2][0] = vertexITable[3][0];
        vertexITable[3][0] = tmp;
        tmp = vertexITable[2][1];
        vertexITable[2][1] = vertexITable[3][1];
        vertexITable[3][1] = tmp;
    }

    if (inv & 2) {
        tmp = vertexITable[0][0];
        vertexITable[0][0] = vertexITable[2][0];
        vertexITable[2][0] = tmp;
        tmp = vertexITable[0][1];
        vertexITable[0][1] = vertexITable[2][1];
        vertexITable[2][1] = tmp;
        tmp = vertexITable[1][0];
        vertexITable[1][0] = vertexITable[3][0];
        vertexITable[3][0] = tmp;
        tmp = vertexITable[1][1];
        vertexITable[1][1] = vertexITable[3][1];
        vertexITable[3][1] = tmp;
    }

    sceVif1PkAddGsData(&packet, spr->u0 | ((long) spr->v0 << 16));
    sceVif1PkAddGsData(&packet, vertexITable[0][0] | ((long) vertexITable[0][1] << 16)
            | ((long) vertexITable[0][2] << 32));

    sceVif1PkAddGsData(&packet, spr->u1 | ((long) spr->v0 << 16));
    sceVif1PkAddGsData(&packet, vertexITable[1][0] | ((long) vertexITable[1][1] << 16)
            | ((long) vertexITable[1][2] << 32));

    sceVif1PkAddGsData(&packet, spr->u0 | ((long) spr->v1 << 16));
    sceVif1PkAddGsData(&packet, vertexITable[2][0] | ((long) vertexITable[2][1] << 16)
            | ((long) vertexITable[2][2] << 32));

    sceVif1PkAddGsData(&packet, spr->u1 | ((long) spr->v1 << 16));
    sceVif1PkAddGsData(&packet, vertexITable[3][0] | ((long) vertexITable[3][1] << 16)
            | ((long) vertexITable[3][2] << 32));

    sceVif1PkAddGsData(&packet, 0);
    sceVif1PkCloseGifTag(&packet);

    sceVif1PkCloseDirectCode(&packet);
    sceVif1PkTerminate(&packet);
}

/*
================
ttPutKSprite
================
*/
int ttPutKSprite(ttOT *otP, ttKSPRITE *ksprite, int x, int y, int z, ttTIM2_ENV *tim2EnvP)
{
    return ttPutKSprite2(otP, ksprite, x, y, z, tim2EnvP, 0);
}

/*
================
ttPutKSprite2

Adds a sprite to the drawing list, with tim2EnvP before it when that isn't NULL. Returns how many entries that made,
for ttAdd2OTZ.
================
*/
int ttPutKSprite2(ttOT *otP, ttKSPRITE *ksprite, int x, int y, int z, ttTIM2_ENV *tim2EnvP, int inv)
{
    int prims = 0;
    int ySize = ksprite->ySize;

    if (resolution == HI_RESO) {
        y /= 2;
        ySize /= 2;
    }

    ttMakeVerKSprite(ksprite->xSize, ySize);
    ttAddVerKSprite(x - 8, y - 4, z);

    ttMakePacketKSprite(ksprite, inv);

    if (!(inv & 4)) {
        ttAdd2OT(otP, (unsigned int *) tim2EnvP, 15);
        prims++;
    }

    ttAdd2OT(otP, (unsigned int *) &ksprite->plane[frameNo], 8);
    prims++;

    return prims;
}

/*
================
ttPutKRSprite
================
*/
int ttPutKRSprite(ttOT *otP, ttKRSPRITE *spr, int x, int y, int z, int r, int ofx, int ofy, ttTIM2_ENV *tim2EnvP)
{
    return ttPutKRSprite2(otP, spr, x, y, z, r, ofx, ofy, tim2EnvP, 0);
}

/*
================
ttPutKRSprite2

The same for a turned sprite.
================
*/
int ttPutKRSprite2(ttOT *otP, ttKRSPRITE *spr, int x, int y, int z, int r, int ofx, int ofy, ttTIM2_ENV *tim2EnvP,
        int inv)
{
    int prims = 0;

    if (resolution == HI_RESO) {
        y /= 2;
    }

    ttMakeVerKRSprite(spr, x - 8, y - 4, z, r, ofx, ofy, spr->xSize, spr->ySize);

    ttMakePacketKRSprite(spr, inv);

    if (!(inv & 4)) {
        ttAdd2OT(otP, (unsigned int *) tim2EnvP, 15);
        prims++;
    }

    ttAdd2OT(otP, (unsigned int *) &spr->plane[frameNo], 10);
    prims++;

    return prims;
}

/*
================
ttPutMonoSprite

A rectangle of one colour.
================
*/
int ttPutMonoSprite(ttOT *otP, ttKMONOPLANE *planeP, unsigned int color, int x, int y, int z, int xSize, int ySize,
        int prim)
{
    sceVif1Packet packet;
    unsigned int *dp;
    float fog = 1.0f;

    if (resolution == HI_RESO) {
        y /= 2;
        ySize /= 2;
    }

    dp = (unsigned int *) planeP;

    sceVif1PkInit(&packet, (u_long128 *) dp);
    sceVif1PkReset(&packet);
    sceVif1PkCnt(&packet, 0);
    sceVif1PkOpenDirectCode(&packet, 0);

    sceVif1PkOpenGifTag(&packet, *(u_long128 *) giftagAD);
    sceVif1PkAddGsData(&packet, 0);
    sceVif1PkAddGsData(&packet, 63);
    sceVif1PkCloseGifTag(&packet);

    sceVif1PkOpenGifTag(&packet, *(u_long128 *) giftag2);

    sceVif1PkAddGsData(&packet, prim | 6);

    sceVif1PkAddGsData(&packet, (color & 0xFF) | ((long) (unsigned int) ((color >> 8) & 0xFF) << 8)
            | ((long) (unsigned int) ((color >> 16) & 0xFF) << 16)
            | ((long) (unsigned int) ((color >> 24) & 0xFF) << 24) | ((long) *(unsigned int *) &fog << 32));

    sceVif1PkAddGsData(&packet, (unsigned int) ((x + FB_CENTER_X) << 4)
            | ((long) (unsigned int) ((y + FB_CENTER_Y) << 4) << 16) | ((long) z << 32));

    sceVif1PkAddGsData(&packet, (unsigned int) ((x + FB_CENTER_X + xSize) << 4)
            | ((long) (unsigned int) ((y + FB_CENTER_Y + ySize) << 4) << 16) | ((long) z << 32));

    sceVif1PkAddGsData(&packet, 0);
    sceVif1PkCloseGifTag(&packet);

    sceVif1PkCloseDirectCode(&packet);
    sceVif1PkTerminate(&packet);

    ttAdd2OT(otP, (unsigned int *) planeP, 7);

    return 1;
}

/*
================
ttPutMonoLine
================
*/
int ttPutMonoLine(ttOT *otP, ttKMONOLINE *planeP, int x, int y, int z, int x1, int y1, int z1, int r, int g, int b)
{
    sceVif1Packet packet;
    unsigned int *dp;
    float fog;

    fog = 1.0f;

    if (resolution == HI_RESO) {
        y /= 2;
        y1 /= 2;
    }

    dp = (unsigned int *) planeP;

    sceVif1PkInit(&packet, (u_long128 *) dp);
    sceVif1PkReset(&packet);
    sceVif1PkCnt(&packet, 0);
    sceVif1PkOpenDirectCode(&packet, 0);

    sceVif1PkOpenGifTag(&packet, *(u_long128 *) giftagAD);
    sceVif1PkAddGsData(&packet, 0);
    sceVif1PkAddGsData(&packet, 63);
    sceVif1PkCloseGifTag(&packet);

    sceVif1PkOpenGifTag(&packet, *(u_long128 *) giftag3);

    sceVif1PkAddGsData(&packet, 1);

    sceVif1PkAddGsData(&packet, r | ((long) g << 8) | ((long) b << 16) | 0x80000000L
            | ((long) *(unsigned int *) &fog << 32));

    sceVif1PkAddGsData(&packet, (unsigned int) ((FB_CENTER_X << 4) + x)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) + y) << 16) | ((long) z << 32));

    sceVif1PkAddGsData(&packet, (unsigned int) ((FB_CENTER_X << 4) + x1)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) + y1) << 16) | ((long) z1 << 32));

    sceVif1PkAddGsData(&packet, 0);
    sceVif1PkCloseGifTag(&packet);

    sceVif1PkCloseDirectCode(&packet);
    sceVif1PkTerminate(&packet);

    ttAdd2OT(otP, (unsigned int *) planeP, 7);

    return 1;
}
