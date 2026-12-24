// display.c -- the drawing environments, the camera and the settings that a drawing list can change

#include "common.h"
#include "const.h"

int FB_CENTER_X = 2048;
int FB_CENTER_Y = 2048;
static sceVu0FMATRIX lightMtx0 = { { -0.55f, 0.33f, -0.77f } };
static float fogInfo[] = {
    0.0f, 155.0f, 1000.0f, 2000.0f, 255.0f, 255.0f, 255.0f, -320.0f, 320.0f, -110.0f, 110.0f, 64.0f, 65536.0f
};
static int aInfo[] = { 0, 0, 1, 128, 0, 1, 0, 1, 1, 0 };
int testInfo[] = { 1, 7, 0, 0, 0, 0, 1, 2, 0 };
static float amInfo[] = {
    1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.2f, 0.2f, 0.2f, 1.0f, 128.0f, 128.0f, 128.0f, 128.0f
};
static ttVIEW view = {
    { 0.0f, -1.0f }, { 0.0f, -0.5f, 0.867f }, { 0.0f, 100.0f, -100.0f, 1.0f }, { { 0.0f } }, { { 0.0f } },
    { { 0.0f } }
};
static ttSCREEN screen = { 1024.0f, 1.0f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, { { 0.0f } }, { { 0.0f } } };
static sceVu0FMATRIX lightColor;
static sceVu0FVECTOR baseColor;
static sceVu0FMATRIX lightMtx;
static sceVu0FVECTOR ambient;
sceGsTex1 tex11;
static sceGsFogcol fogcol;
static sceGsTest test;
static sceGsAlphaEnv alphaEnv;
static sceGsAlphaEnv2 alphaEnv2;
sceGsClamp clamp;
sceGsScissor scissor;
static DEBUG_ENV debugEnv;
static DEBUG_SUB_ENV debugSubEnv;
int resolution;
static unsigned short adjustedScissor[4];

/*
================
setTexEnv
================
*/
void setTexEnv(sceGsTexEnv *texEnvP)
{
}

/*
================
setDefaultEnv

Adds the default environment to a drawing list. Like all functions here that do so, it returns the number of
entries.
================
*/
int setDefaultEnv(ttOT *otP)
{
    unsigned short *adj;
    unsigned short x0;
    unsigned short x1;
    unsigned short y0;
    unsigned short y1;
    sceVif1Packet packet;
    DEBUG_SUB_ENV *subEnvP;

    adj = adjustScissor(0, 639, 0, 223);
    x0 = adj[0];
    x1 = adj[1];
    y0 = adj[2];
    y1 = adj[3];

    *(long *) &scissor = x0 | ((long) x1 << 16) | ((long) y0 << 32) | ((long) y1 << 48);

    subEnvP = &debugSubEnv;

    subEnvP->tex11 = tex11;
    subEnvP->tex11addr = 20;
    subEnvP->fogcol = fogcol;
    subEnvP->fogcoladdr = 61;
    subEnvP->test1 = test;
    subEnvP->test1addr = 71;
    subEnvP->test2 = test;
    subEnvP->test2addr = 72;
    subEnvP->clamp1 = clamp;
    subEnvP->clamp1addr = 8;
    subEnvP->clamp2 = clamp;
    subEnvP->clamp2addr = 9;
    subEnvP->scissor1 = scissor;
    subEnvP->scissor1addr = 64;
    subEnvP->scissor2 = scissor;
    subEnvP->scissor2addr = 65;

    sceVif1PkInit(&packet, &debugEnv.dmaTag);
    sceVif1PkReset(&packet);
    sceVif1PkCnt(&packet, 0);
    sceVif1PkOpenDirectHLCode(&packet, 0);
    sceVif1PkOpenGifTag(&packet, *(u_long128 *) giftagAD);

    *(DEBUG_SUB_ENV *) packet.pCurrent = *subEnvP;
    sceVif1PkReserve(&packet, 32);

    *(sceGsAlphaEnv *) packet.pCurrent = alphaEnv;
    sceVif1PkReserve(&packet, 16);

    *(sceGsAlphaEnv2 *) packet.pCurrent = alphaEnv2;
    sceVif1PkReserve(&packet, 16);

    sceVif1PkCloseGifTag(&packet);
    sceVif1PkCloseDirectHLCode(&packet);

    sceVif1PkTerminate(&packet);
    FlushCache(0);

    ttAdd2OT(otP, (unsigned int *) &debugEnv, 18);

    ttDBSetLightColorMatrix(lightColor);

    ttDBSetBaseColor(baseColor);

    ttDBSetFogParameter(fogInfo[0], fogInfo[1], fogInfo[2], fogInfo[3]);

    ttDBSetClippingParameter(fogInfo[7], fogInfo[8], fogInfo[9], fogInfo[10], fogInfo[11], fogInfo[12]);

    return 1;
}

/*
================
ttChangeLightColor
================
*/
void ttChangeLightColor(float r, float g, float b)
{
    lightColor[0][0] = r;
    lightColor[0][1] = g;
    lightColor[0][2] = b;
}

/*
================
initBasicEnv
================
*/
void initBasicEnv(void)
{
    unsigned short *adj;
    unsigned short x0;
    unsigned short x1;
    unsigned short y0;
    unsigned short y1;

    sceGsSetDefAlphaEnv(&alphaEnv, 0);
    sceGsSetDefAlphaEnv2(&alphaEnv2, 0);

    lightColor[0][0] = amInfo[0];
    lightColor[0][1] = amInfo[1];
    lightColor[0][2] = amInfo[2];
    lightColor[1][0] = amInfo[3];
    lightColor[1][1] = amInfo[4];
    lightColor[1][2] = amInfo[5];
    lightColor[2][0] = amInfo[6];
    lightColor[2][1] = amInfo[7];
    lightColor[2][2] = amInfo[8];
    lightColor[3][0] = amInfo[9];
    lightColor[3][1] = amInfo[10];
    lightColor[3][2] = amInfo[11];
    lightColor[3][3] = amInfo[12];

    ttDBSetLightColorMatrix(lightColor);

    baseColor[0] = amInfo[13];
    baseColor[1] = amInfo[14];
    baseColor[2] = amInfo[15];
    baseColor[3] = amInfo[16];

    ttDBSetBaseColor(baseColor);

    *(long *) &clamp = 0xF0140A00A5L;

    adj = adjustScissor(0, 639, 0, 223);
    x0 = adj[0];
    x1 = adj[1];
    y0 = adj[2];
    y1 = adj[3];

    *(long *) &scissor = x0 | ((long) x1 << 16) | ((long) y0 << 32) | ((long) y1 << 48);

    *(long *) &fogcol = ((int) fogInfo[6] << 16) | ((int) fogInfo[5] << 8) | (int) fogInfo[4];

    ttDBSetFogParameter(fogInfo[0], fogInfo[1], fogInfo[2], fogInfo[3]);

    *(long *) &alphaEnv.fba1 = aInfo[9];
    *(long *) &alphaEnv.alpha1 = aInfo[4] | ((long) aInfo[5] << 2) | ((long) aInfo[6] << 4) | ((long) aInfo[7] << 6)
            | ((long) aInfo[8] << 32);
    *(long *) &alphaEnv.texa = aInfo[1] | ((long) aInfo[2] << 15) | ((long) aInfo[3] << 32);
    *(long *) &alphaEnv.pabe = aInfo[0];

    *(long *) &alphaEnv2.fba2 = aInfo[9];
    *(long *) &alphaEnv2.alpha2 = aInfo[4] | ((long) aInfo[5] << 2) | ((long) aInfo[6] << 4) | ((long) aInfo[7] << 6)
            | ((long) aInfo[8] << 32);
    *(long *) &alphaEnv2.texa = aInfo[1] | ((long) aInfo[2] << 15) | ((long) aInfo[3] << 32);
    *(long *) &alphaEnv2.pabe = aInfo[0];

    *(long *) &test = testInfo[0] | ((long) testInfo[1] << 1) | ((long) testInfo[2] << 4) | ((long) testInfo[3] << 12)
            | ((long) testInfo[4] << 14) | ((long) testInfo[5] << 15) | ((long) testInfo[6] << 16)
            | ((long) testInfo[7] << 17);

    *(long *) &tex11 = ((long) testInfo[8] << 5) | 1;

    ttDBSetClippingParameter(-640.0f, 640.0f, -224.0f, 224.0f, 0.0f, 65536.0f);

    FlushCache(0);

    ttUpdateView(&ttDefaultScreen, &ttDefaultView);
}

/*
================
setCameraVector

The camera at pos looks along dir.
================
*/
void setCameraVector(float *pos, float *dir, float *ydir)
{
    pos[3] = 1.0f;
    memcpy(ttDefaultView.p, pos, sizeof(ttDefaultView.p));

    dir[3] = 0.0f;
    memcpy(ttDefaultView.zd, dir, sizeof(ttDefaultView.zd));

    ydir[3] = 0.0f;
    memcpy(ttDefaultView.yd, ydir, sizeof(ttDefaultView.yd));

    ttUpdateView(&ttDefaultScreen, &ttDefaultView);
}

/*
================
setCameraView

The camera at pos looks at lpos.
================
*/
void setCameraView(float *pos, float *lpos)
{
    float r;
    sceVu0FVECTOR v;

    pos[3] = 1.0f;
    memcpy(ttDefaultView.p, pos, sizeof(ttDefaultView.p));

    v[0] = lpos[0] - pos[0];
    v[1] = lpos[1] - pos[1];
    v[2] = lpos[2] - pos[2];
    r = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    v[0] /= r;
    v[1] /= r;
    v[2] /= r;
    v[3] = 0.0f;
    memcpy(ttDefaultView.zd, v, sizeof(ttDefaultView.zd));

    ttDefaultView.yd[0] = 0.0f;
    ttDefaultView.yd[1] = -1.0f;
    ttDefaultView.yd[2] = 0.0f;

    ttUpdateView(&ttDefaultScreen, &ttDefaultView);
}

/*
================
setCameraAngle

The camera's direction comes from two angles.
================
*/
void setCameraAngle(float *pos, float *angle)
{
    sceVu0FVECTOR v;
    float s;
    float c;

    pos[3] = 1.0f;
    memcpy(ttDefaultView.p, pos, sizeof(ttDefaultView.p));

    v[1] = sinf(angle[0]);
    v[2] = cosf(angle[0]);

    v[0] = s = sinf(angle[1]);
    c = cosf(angle[1]);
    v[2] *= c;

    v[3] = 0.0f;
    memcpy(ttDefaultView.zd, v, sizeof(ttDefaultView.zd));

    v[0] = v[2] = sinf(angle[2]);
    v[1] = -cosf(angle[2]);
    v[0] *= c;
    v[2] *= s;
    memcpy(ttDefaultView.yd, v, sizeof(ttDefaultView.yd));

    ttUpdateView(&ttDefaultScreen, &ttDefaultView);
}

static const RDT rDt[] = {
    { 320, 224, 1, 0 },
    { 640, 224, 1, 1 }
};

/*
================
changeResolution

LO_RESO has 224 lines, HI_RESO 448.
================
*/
void changeResolution(int mode)
{
    RDT *rp = &rDt[mode];

    resolution = mode;
    ttChangeResolution(rp->w, rp->h, rp->dm, rp->i);
}

static unsigned long semiTransAlphaDt[] = { 0x8000000044L, 0x8000000048L, 0x8000000042L, 0x60000000A9L };

/*
================
setSemiTrans

Sets how the following pictures mix with what is behind them.
================
*/
int setSemiTrans(ttOT *otP, SEMI_TRANS_ENV *env, int mode)
{
    return setSemiTrans0(otP, env, mode, -1);
}

/*
================
setSemiTrans0
================
*/
int setSemiTrans0(ttOT *otP, SEMI_TRANS_ENV *env, int mode, int a)
{
    sceVif1Packet packet;
    sceGsAlphaEnv alpha;

    alpha = alphaEnv;
    if (a < 0) {
        *(long *) &alpha.alpha1 = semiTransAlphaDt[mode];
    } else {
        *(long *) &alpha.alpha1 = ((long) a << 32) | 0xA9;
    }
    sceVif1PkInit(&packet, (u_long128 *) env);
    sceVif1PkReset(&packet);
    sceVif1PkCnt(&packet, 0);
    sceVif1PkOpenDirectCode(&packet, 0);

    sceVif1PkOpenGifTag(&packet, *(u_long128 *) giftagAD);
    *(sceGsAlphaEnv *) packet.pCurrent = alpha;
    sceVif1PkReserve(&packet, 16);
    *(sceGsAlphaEnv *) packet.pCurrent = alpha;
    sceVif1PkReserve(&packet, 16);
    sceVif1PkCloseGifTag(&packet);

    sceVif1PkCloseDirectCode(&packet);
    sceVif1PkTerminate(&packet);
    FlushCache(0);
    ttAdd2OT(otP, (unsigned int *) env, 10);

    return 1;
}

/*
================
setPluralClut

Copies palette col of the palettes at sbp to dbp.
================
*/
int setPluralClut(ttOT *otP, PLURAL *plu, int sbp, int dbp, int col)
{
    sceVif1Packet packet;

    plu->bitbltbufaddr = 80;
    plu->trxposaddr = 81;
    plu->trxregaddr = 82;
    plu->trxdiraddr = 83;

    sceVif1PkInit(&packet, (u_long128 *) plu);
    sceVif1PkReset(&packet);
    sceVif1PkCnt(&packet, 0);
    sceVif1PkOpenDirectCode(&packet, 0);

    sceVif1PkOpenGifTag(&packet, *(u_long128 *) giftagAD);
    *(long *) &plu->bitbltbuf = sbp | 0x10000 | ((long) dbp << 32) | 0x1000000000000L;
    sceVif1PkReserve(&packet, 4);
    *(long *) &plu->trxpos = ((col & 1) * 8) | ((long) (col / 2 * 2) << 16);
    sceVif1PkReserve(&packet, 4);
    *(long *) &plu->trxreg = 0x200000008L;
    sceVif1PkReserve(&packet, 4);
    *(long *) &plu->trxdir = 2;
    sceVif1PkReserve(&packet, 4);
    sceVif1PkCloseGifTag(&packet);

    sceVif1PkCloseDirectCode(&packet);
    sceVif1PkTerminate(&packet);
    FlushCache(0);
    ttAdd2OT(otP, (unsigned int *) plu, 6);

    pstrD(otP);
    pstrD(otP);

    return 3;
}

/*
================
setScissor
================
*/
int setScissor(ttOT *otP, OneScissor *sci, int x0, int y0, int x1, int y1)
{
    unsigned short *adj;
    sceVif1Packet packet;

    sceVif1PkInit(&packet, (u_long128 *) sci);
    sceVif1PkReset(&packet);
    sceVif1PkCnt(&packet, 0);
    sceVif1PkOpenDirectCode(&packet, 0);

    adj = adjustScissor((unsigned short) x0, (unsigned short) x1, (unsigned short) y0, (unsigned short) y1);
    x0 = adj[0];
    x1 = adj[1];
    y0 = adj[2];
    y1 = adj[3];

    sceVif1PkOpenGifTag(&packet, *(u_long128 *) giftagAD);
    *(long *) &sci->scissor1 = *(long *) &sci->scissor2 = x0 | ((long) x1 << 16) | ((long) y0 << 32)
            | ((long) y1 << 48);

    sceVif1PkReserve(&packet, 8);
    sci->scissor1addr = 64;
    sci->scissor2addr = 65;
    sceVif1PkCloseGifTag(&packet);

    sceVif1PkCloseDirectCode(&packet);
    sceVif1PkTerminate(&packet);
    FlushCache(0);
    ttAdd2OT(otP, (unsigned int *) sci, 4);

    return 1;
}

/*
================
setTest
================
*/
int setTest(ttOT *otP, OneTest *tst, unsigned int mode)
{
    sceVif1Packet packet;

    sceVif1PkInit(&packet, (u_long128 *) tst);
    sceVif1PkReset(&packet);
    sceVif1PkCnt(&packet, 0);
    sceVif1PkOpenDirectCode(&packet, 0);

    sceVif1PkOpenGifTag(&packet, *(u_long128 *) giftagAD);
    *(long *) &tst->test1 = *(long *) &tst->test2 = mode;

    sceVif1PkReserve(&packet, 8);
    tst->test1addr = 71;
    tst->test2addr = 72;
    sceVif1PkCloseGifTag(&packet);

    sceVif1PkCloseDirectCode(&packet);
    sceVif1PkTerminate(&packet);
    FlushCache(0);
    ttAdd2OT(otP, (unsigned int *) tst, 4);

    return 1;
}

/*
================
ttLoadImage
================
*/
int ttLoadImage(ttOT *ot, sceGsLoadImage *p, void *tp, int tSize, int dbp, int dbw, int dpsm, int dsax, int dsay,
        int rrw, int rrh)
{
    static unsigned long tfTbl[4] = { 0x1000000000008001L, 14, 0, 63 };
    unsigned long *wp;
    unsigned long *dp;
    int size;

    wp = (unsigned long *) ot->otP;

    wp[0] = 0x10000000;
    wp[1] = 0x11000000;

    dp = (unsigned long *) p;

    dp[0] = 0x1000000000000004L;
    dp[1] = 14;

    dp[2] = ((long) dbp << 32) | ((long) dbw << 48) | ((long) dpsm << 56);
    dp[3] = 80;
    dp[4] = ((long) dsax << 32) | ((long) dsay << 48);
    dp[5] = 81;
    dp[6] = rrw | ((long) rrh << 32);
    dp[7] = 82;
    dp[8] = 0;
    dp[9] = 83;

    size = (tSize + 15) / 16;
    dp = (unsigned long *) &p->giftag1;

    dp[0] = size | 0x8000 | 0x800000000000000L;

    wp[2] = ((long) (unsigned int) p << 32) | 0x30000006;

    wp[3] = 0x5100000600000000L;

    wp[4] = ((long) (unsigned int) tp << 32) | 0x30000000 | size;

    wp[5] = (long) (unsigned int) (size | 0x51000000) << 32;

    wp[6] = ((long) (unsigned int) tfTbl << 32) | 0x30000000 | 2;

    wp[7] = 0x5100000200000000L;

    wp[8] = 0x70000000;
    wp[9] = 0;

    ot->otP = (u_long128 *) (wp + 8);

    return 4;
}

/*
================
adjustScissor

Cuts a rectangle to the screen. The result is in a static array.
================
*/
unsigned short *adjustScissor(unsigned short x0, unsigned short x1, unsigned short y0, unsigned short y1)
{
    short *as = (short *) adjustedScissor;
    int xl;
    int xh;
    int yl;
    int yh;
    int sx;
    int sy;

    sx = gameConfig.screenOffsetX;
    sy = gameConfig.screenOffsetY;

    if (gameConfig.screenOffsetX < 0) {
        if ((xl = x0 + sx) < 0) {
            xl = 0;
        }
        if ((xh = x1 + sx) < 0) {
            xh = 0;
        }
        as[0] = xl;
        as[1] = xh;
    } else if (gameConfig.screenOffsetX > 0) {
        if ((xl = x0 + sx) >= 640) {
            xl = 639;
        }
        if ((xh = x1 + sx) >= 640) {
            xh = 639;
        }
        as[0] = xl;
        as[1] = xh;
    } else {
        as[0] = x0;
        as[1] = x1;
    }

    if (gameConfig.screenOffsetY < 0) {
        if ((yl = y0 + sy) < 0) {
            yl = 0;
        }
        if ((yh = y1 + sy) < 0) {
            yh = 0;
        }
        as[2] = yl;
        as[3] = yh;
    } else if (gameConfig.screenOffsetY > 0) {
        if ((yl = y0 + sy) >= 224) {
            yl = 223;
        }
        if ((yh = y1 + sy) >= 224) {
            yh = 223;
        }
        as[2] = yl;
        as[3] = yh;
    } else {
        as[2] = y0;
        as[3] = y1;
    }

    return (unsigned short *) as;
}
