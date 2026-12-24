// title.c -- the title screen, the choice of the mode, and the pictures at the end of a game

#include "common.h"
#include "title.h"

static const FONTMAP titleFontMap[] = {
    { 0, 0, 1, 1, 14, 16 },
    { 112, 64, 16, 16, 16, 16 },
    { 127, 79, 1, 1, 16, 16 },
    { 0, 0, 1, 1, 7, 16 },
    { 127, 79, 1, 1, 16, 16 },
    { 127, 79, 1, 1, 16, 16 },
    { 127, 79, 1, 1, 16, 16 },
    { 127, 79, 1, 1, 16, 16 },
    { 127, 79, 1, 1, 16, 16 },
    { 127, 79, 1, 1, 16, 16 },
    { 127, 79, 1, 1, 16, 16 },
    { 127, 79, 1, 1, 16, 16 },
    { 84, 64, 8, 16, 8, 16 },
    { 127, 79, 1, 1, 16, 16 },
    { 127, 79, 1, 1, 16, 16 },
    { 127, 79, 1, 1, 16, 16 },
    { 16, 16, 14, 16, 14, 16 },
    { 0, 0, 10, 16, 10, 16 },
    { 16, 0, 14, 16, 14, 16 },
    { 32, 0, 16, 16, 16, 16 },
    { 48, 0, 15, 16, 15, 16 },
    { 64, 0, 16, 16, 16, 16 },
    { 80, 0, 16, 16, 16, 16 },
    { 96, 0, 16, 16, 16, 16 },
    { 112, 0, 16, 24, 16, 16 },
    { 0, 16, 14, 16, 16, 16 },
    { 127, 79, 1, 1, 16, 16 },
    { 127, 79, 1, 1, 16, 16 },
    { 0, 0, 1, 1, 16, 16 },
    { 0, 0, 1, 1, 16, 16 },
    { 0, 0, 1, 1, 16, 16 },
    { 96, 64, 16, 16, 16, 16 },
    { 64, 64, 16, 16, 16, 16 },
    { 32, 16, 14, 16, 14, 16 },
    { 48, 16, 16, 16, 16, 16 },
    { 64, 16, 14, 16, 14, 16 },
    { 80, 16, 14, 16, 14, 16 },
    { 96, 16, 14, 16, 14, 16 },
    { 112, 16, 16, 16, 16, 16 },
    { 0, 32, 14, 16, 14, 16 },
    { 16, 32, 14, 16, 14, 16 },
    { 34, 32, 8, 16, 8, 16 },
    { 48, 32, 16, 16, 16, 16 },
    { 64, 32, 16, 16, 16, 16 },
    { 80, 32, 14, 16, 14, 16 },
    { 16, 64, 20, 16, 20, 16 },
    { 96, 32, 14, 16, 14, 16 },
    { 16, 16, 14, 16, 14, 16 },
    { 112, 32, 14, 16, 14, 16 },
    { 0, 48, 16, 16, 16, 16 },
    { 16, 48, 14, 16, 14, 16 },
    { 32, 48, 14, 16, 14, 16 },
    { 48, 48, 14, 16, 14, 16 },
    { 64, 48, 16, 16, 16, 16 },
    { 80, 48, 14, 16, 14, 16 },
    { 40, 64, 20, 16, 20, 16 },
    { 96, 48, 16, 16, 16, 16 },
    { 112, 48, 16, 16, 16, 16 },
    { 0, 64, 16, 16, 16, 16 },
    { 127, 79, 1, 1, 16, 16 },
    { 127, 79, 1, 1, 16, 16 },
    { 127, 79, 1, 1, 16, 16 },
    { 127, 79, 1, 1, 16, 16 },
    { 127, 79, 1, 1, 16, 16 },
    { 127, 127, 1, 1, 16, 16 },
    { 32, 16, 14, 16, 14, 16 },
    { 48, 16, 16, 16, 16, 16 },
    { 64, 16, 14, 16, 14, 16 },
    { 80, 16, 14, 16, 14, 16 },
    { 96, 16, 14, 16, 14, 16 },
    { 112, 16, 16, 16, 16, 16 },
    { 0, 32, 14, 16, 14, 16 },
    { 16, 32, 14, 16, 14, 16 },
    { 34, 32, 8, 16, 8, 16 },
    { 48, 32, 16, 16, 16, 16 },
    { 64, 32, 16, 16, 16, 16 },
    { 80, 32, 14, 16, 14, 16 },
    { 16, 64, 20, 16, 20, 16 },
    { 96, 32, 14, 16, 14, 16 },
    { 16, 16, 14, 16, 14, 16 },
    { 112, 32, 14, 16, 14, 16 },
    { 0, 48, 16, 16, 16, 16 },
    { 16, 48, 14, 16, 14, 16 },
    { 32, 48, 14, 16, 14, 16 },
    { 48, 48, 14, 16, 14, 16 },
    { 64, 48, 16, 16, 16, 16 },
    { 80, 48, 14, 16, 14, 16 },
    { 40, 64, 20, 16, 20, 16 },
    { 96, 48, 16, 16, 16, 16 },
    { 112, 48, 16, 16, 16, 16 },
    { 0, 64, 16, 16, 16, 16 },
    { 127, 79, 1, 1, 16, 16 },
    { 127, 79, 1, 1, 16, 16 },
    { 127, 79, 1, 1, 16, 16 },
    { 127, 79, 1, 1, 16, 16 },
    { 127, 79, 1, 1, 16, 16 }
};
static const unsigned char titleFontCols[] = { 1, 2, 3 };
static const int psmtbl[] = { 2, 1, 0, 20, 19 };
int allclearFlag;
FONT title_font;
RomCtrl *titleCpRc;
RomCtrl *titleRc;
char c[256];
sceGsLoadImage sccLi_AW[2];
sceGsLoadImage sccLi_SC[2];
ttKSPRITE sccPrim_AW;
ttKSPRITE sccPrim_SC;
ttTIM2_ENV sccEnv_AW;
ttTIM2_ENV sccEnv_SC;
SEMI_TRANS_ENV sccSemiEnv_AW;
SEMI_TRANS_ENV sccSemiEnv_SC;

/*
================
initTitleFont
================
*/
void initTitleFont(unsigned int *lpBase)
{
    initRomCtrl0(&titleCpRc, 1);
    initRacFile(RF_titlerom);
    loadRomFile0(RF_titlerom, 0, lpBase, titleCpRc);

    initFont(lpBase, &title_font, titleCpRc->w, titleFontMap, titleFontCols, 32, 127, 0, 0, 14, 16, PRIO_INFO);

    closeRacFile(RF_titlerom);
    freeRomCtrl0(RF_titlerom, &titleCpRc, 1);
}

/*
================
loadTitle2
================
*/
void loadTitle2(void)
{
    initRomCtrl(RF_titlerom, &titleRc);

    loadRomFile(RF_titlerom, NULL, titleRc);
}

/*
================
freeTitle2
================
*/
void freeTitle2(void)
{
    freeRomFile(RF_titlerom);

    freeRomCtrl(RF_titlerom, &titleRc);
}

/*
================
ipow

base to the power of d.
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

static const unsigned int titleColTbl[][16] __attribute__((aligned(16))) = {
    {
        0x00FFFFFF, 0x17D070FF, 0x25D070FF, 0x59D070FF, 0x67D070FF, 0x6CD070FF, 0x7BD070FF, 0x80D070FF, 0x806020FF,
        0x806020FF, 0x0000F800, 0x4700F800, 0x5600F800, 0x6400F800, 0x7100F800, 0x0000F800
    },
    {
        0x00FFFFFF, 0x172000FF, 0x252000FF, 0x592000FF, 0x672000FF, 0x6C2000FF, 0x7B2000FF, 0x802000FF, 0x806020FF,
        0x806020FF, 0x0000F800, 0x4700F800, 0x5600F800, 0x6400F800, 0x7100F800, 0x0000F800
    },
    {
        0x00FFFFFF, 0x17A800FF, 0x25A800FF, 0x59A800FF, 0x67A800FF, 0x6CA800FF, 0x7BA800FF, 0x80A800FF, 0x806020FF,
        0x806020FF, 0x0000F800, 0x4700F800, 0x5600F800, 0x6400F800, 0x7100F800, 0x0000F800
    },
    {
        0x00FFFFFF, 0x17E0A0FF, 0x25E0A0FF, 0x59E0A0FF, 0x67E0A0FF, 0x6CE0A0FF, 0x7BE0A0FF, 0x80E0A0FF, 0x806020FF,
        0x806020FF, 0x0000F800, 0x4700F800, 0x5600F800, 0x6400F800, 0x7100F800, 0x0000F800
    },
    {
        0x00FFFFFF, 0x17FFD0FF, 0x25FFD0FF, 0x59FFD0FF, 0x67FFD0FF, 0x6CFFD0FF, 0x7BFFD0FF, 0x80FFD0FF, 0x806020FF,
        0x806020FF, 0x0000F800, 0x4700F800, 0x5600F800, 0x6400F800, 0x7100F800, 0x0000F800
    },
    {
        0x00FFFFFF, 0x1780FFD0, 0x2580FFD0, 0x5980FFD0, 0x6780FFD0, 0x6C80FFD0, 0x7B80FFD0, 0x8080FFD0, 0x806020FF,
        0x806020FF, 0x0000F800, 0x4700F800, 0x5600F800, 0x6400F800, 0x7100F800, 0x0000F800
    },
    {
        0x00FFFFFF, 0x1780FFFF, 0x2580FFFF, 0x5980FFFF, 0x6780FFFF, 0x6C80FFFF, 0x7B80FFFF, 0x8080FFFF, 0x806020FF,
        0x806020FF, 0x0000F800, 0x4700F800, 0x5600F800, 0x6400F800, 0x7100F800, 0x0000F800
    },
    {
        0x00FFFFFF, 0x1780FF80, 0x2580FF80, 0x5980FF80, 0x6780FF80, 0x6C80FF80, 0x7B80FF80, 0x8080FF80, 0x806020FF,
        0x806020FF, 0x0000F800, 0x4700F800, 0x5600F800, 0x6400F800, 0x7100F800, 0x0000F800
    },
    {
        0x003A2594, 0x4000F800, 0x6000F800, 0x8000F800, 0x60000000, 0x80000000, 0x8000C0C0, 0x8000FFFF, 0x80FF0000,
        0x80FF0000, 0x80FF64FF, 0x7EF790AA, 0x7EEFBC55, 0x80E7E800, 0x7EEFBC55, 0x7EF790AA
    },
    {
        0x003A2594, 0x4000A0FF, 0x6000A0FF, 0x8000A0FF, 0x60000000, 0x80000000, 0x8000C0C0, 0x8000FFFF, 0x80FF0000,
        0x80FF0000, 0x80FF64FF, 0x7EF790AA, 0x7EEFBC55, 0x80E7E800, 0x7EEFBC55, 0x7EF790AA
    },
    {
        0x003A2594, 0x4000F800, 0x6000F800, 0x8000F800, 0x60000000, 0x80000000, 0x8000C0C0, 0x8000FFFF, 0x80FF0000,
        0x80FF0000, 0x7EF790AA, 0x7EEFBC55, 0x80E7E800, 0x7EEFBC55, 0x7EF790AA, 0x80FF64FF
    },
    {
        0x003A2594, 0x4000F800, 0x6000F800, 0x8000F800, 0x60000000, 0x80000000, 0x8000C0C0, 0x8000FFFF, 0x80FF0000,
        0x80FF0000, 0x7EEFBC55, 0x80E7E800, 0x7EEFBC55, 0x7EF790AA, 0x80FF64FF, 0x7EF790AA
    },
    {
        0x003A2594, 0x4000F800, 0x6000F800, 0x8000F800, 0x60000000, 0x80000000, 0x8000C0C0, 0x8000FFFF, 0x80FF0000,
        0x80FF0000, 0x80E7E800, 0x7EEFBC55, 0x7EF790AA, 0x80FF64FF, 0x7EF790AA, 0x7EEFBC55
    },
    {
        0x003A2594, 0x4000F800, 0x6000F800, 0x8000F800, 0x60000000, 0x80000000, 0x8000C0C0, 0x8000FFFF, 0x80FF0000,
        0x80FF0000, 0x7EEFBC55, 0x7EF790AA, 0x80FF64FF, 0x7EF790AA, 0x7EEFBC55, 0x80E7E800
    },
    {
        0x003A2594, 0x4000F800, 0x6000F800, 0x8000F800, 0x60000000, 0x80000000, 0x8000C0C0, 0x8000FFFF, 0x80FF0000,
        0x80FF0000, 0x7EF790AA, 0x80FF64FF, 0x7EF790AA, 0x7EEFBC55, 0x80E7E800, 0x7EEFBC55
    }
};

/*
================
transTitleTex0

Adds texture code of rc to the drawing list. The sprite behind it can use it then.
================
*/
int transTitleTex0(ttOT *otP, RomCtrl *rc, int code, ttTIM2_INFO *info, sceGsLoadImage *li, int mode)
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

    if (mode == -1) {
        cp = (u_long128 *) ((int) (ph->HeaderSize + (int) ph) + ph->ImageSize);
    } else {
        cp = (u_long128 *) &titleColTbl[mode];
    }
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

/*
================
transTitleTex
================
*/
int transTitleTex(ttOT *otP, RomCtrl *rc, int code, ttTIM2_INFO *info, sceGsLoadImage *li)
{
    return transTitleTex0(otP, rc, code, info, li, -1);
}

/*
================
dispSeacretFactor

Shows which secret commands are on.
================
*/
void dispSeacretFactor(int clock)
{
    int prims = 0;

    sccPrim_AW.xSize = 2048;
    sccPrim_AW.ySize = 1280;
    sccPrim_AW.u0 = 0;
    sccPrim_AW.v0 = 0;
    sccPrim_AW.u1 = 2048;
    sccPrim_AW.v1 = 1280;
    sccPrim_AW.alpha = 0;
    sccPrim_AW.prim = 0;

    sccPrim_SC = sccPrim_AW;

    if (gameStatus.umode == UM_ANOTHER) {
        prims += setSemiTrans(shadeOTP, &sccSemiEnv_AW, SEMI_CROSS);
        prims += transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_gmenuaw0_tm2,
                titleRc[Rom_titlerom_tim_gmenuaw0_tm2].w, sccLi_AW);
        ttMakeTIM2Env(titleRc[Rom_titlerom_tim_gmenuaw0_tm2].w, &sccEnv_AW);

        prims += ttPutKSprite(shadeOTP, &sccPrim_AW, 3072, -3584, PRIO_TITLE_PANEL1, &sccEnv_AW);
    }

    if (gameStatus.secretCharFg) {
        prims += setSemiTrans(shadeOTP, &sccSemiEnv_AW, SEMI_CROSS);
        prims += transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_gmenusc0_tm2,
                titleRc[Rom_titlerom_tim_gmenusc0_tm2].w, sccLi_SC);
        ttMakeTIM2Env(titleRc[Rom_titlerom_tim_gmenusc0_tm2].w, &sccEnv_SC);

        prims += ttPutKSprite(shadeOTP, &sccPrim_SC, -5184, -3584, PRIO_TITLE_PANEL1, &sccEnv_SC);
    }

    ttAdd2OTZ(shadeOTZP, PRIO_TITLE_PANEL1, prims);
}

/*
================
dispTitle
================
*/
void dispTitle(void)
{
    modeSelect(&gameStatus);
}

static SCCTbl sccTbl[] = {
    { "DlrD" },
    { "DrlD" },
    { "DlrlD" },
    { "CudrlC" },
    { NULL }
};

/*
================
dispTitle0
================
*/
void dispTitle0(void)
{
    int dx;
    int panelCol[3];
    int i;    // unused in the original as well
    int prims;
    int timer;
    ttTIM2_ENV env00;
    ttTIM2_ENV env01;
    ttTIM2_ENV env02;
    ttTIM2_ENV env03;
    ttTIM2_ENV env04;
    ttTIM2_ENV f_env;
    SEMI_TRANS_ENV semi_env01;
    ttKSPRITE spr00;
    ttKSPRITE logo01;
    ttKSPRITE panel[7];
    ttKSPRITE PSButton;
    ttKMONOPLANE bgmono;
    sceGsLoadImage li[12];
    PLURAL plural;    // unused in the original as well
    ttTIM2_ENV env05;    // unused in the original as well
    ttKSPRITE bg05r;    // unused in the original as well
    ttKSPRITE bg05l;    // unused in the original as well
    SCC scc;

    timer = 0;

    spr00.xSize = 8000;
    spr00.ySize = 4736;
    spr00.v0 = 0;
    spr00.u0 = 0;
    spr00.u1 = 8000;
    spr00.v1 = 4736;
    spr00.prim = 64;
    spr00.alpha = 128;

    logo01.xSize = 2560;
    logo01.ySize = 896;
    logo01.v0 = 0;
    logo01.u0 = 0;
    logo01.u1 = 2560;
    logo01.v1 = 896;
    logo01.prim = 64;
    logo01.alpha = 128;

    PSButton.xSize = 4096;
    PSButton.ySize = 512;
    PSButton.u0 = 0;
    PSButton.v0 = 0;
    PSButton.u1 = 4096;
    PSButton.v1 = 512;
    PSButton.prim = 64;
    PSButton.alpha = 128;

    panel[0].xSize = 4096;
    panel[0].ySize = 512;
    panel[0].u0 = 512;
    panel[0].v0 = 0;
    panel[0].u1 = 768;
    panel[0].v1 = 512;
    panel[0].prim = 64;
    panel[0].alpha = 128;

    panel[1].xSize = 256;
    panel[1].ySize = 512;
    panel[1].v0 = 0;
    panel[1].u0 = 0;
    panel[1].u1 = 256;
    panel[1].v1 = 512;
    panel[1].prim = 64;
    panel[1].alpha = 128;

    panel[2].xSize = 256;
    panel[2].ySize = 512;
    panel[2].u0 = 256;
    panel[2].v0 = 0;
    panel[2].v1 = 512;
    panel[2].u1 = 512;
    panel[2].prim = 64;
    panel[2].alpha = 128;

    panel[3].v0 = 0;
    panel[3].u0 = 0;
    panel[3].v1 = 512;
    panel[3].u1 = 512;
    panel[3].prim = 64;
    panel[3].alpha = 128;
    panel[4] = panel[3];
    panel[5] = panel[4];
    panel[6] = panel[5];

    panelCol[0] = 2;
    panelCol[1] = 3;
    panelCol[2] = 0;

    initSCC(&scc, sccTbl);

    while (1) {
        long padj = inkeyP[0]->just;

        if (padj & 0x800) {
            SE_ON(SE_COIN);
            playStartFg = 1;
            break;
        }

        if (timer >= 1200) {
            se_off(0, -1);
            break;
        }

        checkSCC(&scc, (int) padj);

        if (scc.buffer->completed == 1) {
            if (gameStatus.umode != UM_ANOTHER) {
                SE_ON(SE_POINT4);
            }
            gameStatus.umode = UM_ANOTHER;
        }

        if (scc.buffer[1].completed == 1) {
            if (gameStatus.secretCharFg == 0) {
                SE_ON(SE_POINT3);
            }
            gameStatus.secretCharFg = 1;
        }

        if (scc.buffer[2].completed == 1) {
            if (gameStatus.umode != UM_ANOTHER) {
                SE_ON(SE_COIN);
            } else if (gameStatus.secretCharFg == 0) {
                SE_ON(SE_COIN);
            }
            gameStatus.umode = UM_ANOTHER;
            gameStatus.secretCharFg = 1;
        }

        if (scc.buffer[3].completed == 1) {
            if (gameStatus.isExtraChain != 1) {
                SE_ON(SE_EV1_CATCH_KUN);
            }
            gameStatus.isExtraChain = 1;
        }

        setDefaultEnv(mainOTP);
        prims = setDefaultEnv(shadeOTP);
        ttAdd2OTZ(shadeOTZP, PRIO_TITLE_BG, prims);

        prims = setSemiTrans(shadeOTP, &semi_env01, SEMI_CROSS);
        prims += ttPutMonoSprite(shadeOTP, &bgmono, 0x80FFFFFF, -320, -256, PRIO_TITLE_BG, 640, 512, 0);
        ttAdd2OTZ(shadeOTZP, PRIO_TITLE_BG, prims);

        prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_titlea00_tm2,
                titleRc[Rom_titlerom_tim_titlea00_tm2].w, li);
        ttMakeTIM2Env(titleRc[Rom_titlerom_tim_titlea00_tm2].w, &env00);
        prims += ttPutKSprite(shadeOTP, &spr00, -(spr00.xSize / 2), -1152 - spr00.ySize / 2, PRIO_TITLE,
                &env00);
        ttAdd2OTZ(shadeOTZP, PRIO_TITLE, prims);

        prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_tlogo02_tm2, titleRc[Rom_titlerom_tim_tlogo02_tm2].w,
                &li[2]);
        ttMakeTIM2Env(titleRc[Rom_titlerom_tim_tlogo02_tm2].w, &env01);
        prims += ttPutKSprite(shadeOTP, &logo01, -(logo01.xSize / 2), 2304 - logo01.ySize / 2, PRIO_TITLE_LOGO,
                &env01);
        ttAdd2OTZ(shadeOTZP, PRIO_TITLE_LOGO, prims);

        prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_tselectx_tm2,
                titleRc[Rom_titlerom_tim_tselectx_tm2].w, &li[4]);
        ttMakeTIM2Env(titleRc[Rom_titlerom_tim_tselectx_tm2].w, &f_env);
        prims += ttPutKSprite(shadeOTP, &PSButton, -(PSButton.xSize / 2), 1536 - PSButton.ySize / 2,
                PRIO_TITLE_SEL, &f_env);
        ttAdd2OTZ(shadeOTZP, PRIO_TITLE_SEL, prims);

        if (timer % 40 == 10) {
            panelCol[0] = 2;
            panelCol[1] = 3;
            panelCol[2] = 0;
        }
        if (timer % 40 == 30) {
            panelCol[0] = 0;
            panelCol[1] = 4;
            panelCol[2] = 3;
        }

        prims = transTitleTex0(shadeOTP, titleRc, Rom_titlerom_tim_tpanel_tm2, titleRc[Rom_titlerom_tim_tpanel_tm2].w,
                &li[6], panelCol[0]);
        ttMakeTIM2Env(titleRc[Rom_titlerom_tim_tpanel_tm2].w, &env02);

        if (timer % 40 < 20) {
            panel[0].xSize = (272 - ((timer % 20) * 16) / 20) * 16;
        } else {
            panel[0].xSize = ((((timer % 20) * 16) / 20 + 256) << 4);
        }
        dx = (panel[0].xSize / 2) + 128;

        prims += ttPutKSprite(shadeOTP, panel, -(panel[0].xSize / 2), 1520 - panel[0].ySize / 2, PRIO_TITLE_PANEL2,
                &env02);
        prims += ttPutKSprite(shadeOTP, &panel[1], -dx - panel[1].xSize / 2,
                1520 - panel[1].ySize / 2, PRIO_TITLE_PANEL2, &env02);
        prims += ttPutKSprite(shadeOTP, &panel[2], dx - panel[2].xSize / 2,
                1520 - panel[2].ySize / 2, PRIO_TITLE_PANEL2, &env02);
        ttAdd2OTZ(shadeOTZP, PRIO_TITLE_PANEL2, prims);

        prims = transTitleTex0(shadeOTP, titleRc, Rom_titlerom_tim_tpanel_tm2, titleRc[Rom_titlerom_tim_tpanel_tm2].w,
                &li[8], panelCol[1]);
        ttMakeTIM2Env(titleRc[Rom_titlerom_tim_tpanel_tm2].w, &env03);

        if (timer % 40 < 20) {
            panel[3].xSize = panel[4].xSize = panel[3].ySize = panel[4].ySize = ((((timer % 20) * 8) / 20 + 16) << 4);
        } else {
            panel[3].xSize = panel[4].xSize = panel[3].ySize = panel[4].ySize = (24 - ((timer % 20) * 8) / 20) * 16;
        }

        prims += ttPutKSprite(shadeOTP, &panel[3], -3200 - panel[3].xSize / 2,
                1520 - panel[3].ySize / 2, PRIO_TITLE_PANEL1, &env03);
        prims += ttPutKSprite(shadeOTP, &panel[4], 3200 - panel[4].xSize / 2,
                1520 - panel[4].ySize / 2, PRIO_TITLE_PANEL1, &env03);
        ttAdd2OTZ(shadeOTZP, PRIO_TITLE_PANEL1, prims);

        prims = transTitleTex0(shadeOTP, titleRc, Rom_titlerom_tim_tpanel_tm2, titleRc[Rom_titlerom_tim_tpanel_tm2].w,
                &li[10], panelCol[2]);
        ttMakeTIM2Env(titleRc[Rom_titlerom_tim_tpanel_tm2].w, &env04);

        if (timer % 40 < 20) {
            panel[5].xSize = panel[6].xSize = panel[5].ySize = panel[6].ySize = ((((timer % 20) * 8) / 20 + 24) << 4);
        } else {
            panel[5].xSize = panel[6].xSize = panel[5].ySize = panel[6].ySize = (32 - ((timer % 20) * 8) / 20) * 16;
        }

        prims += ttPutKSprite(shadeOTP, &panel[5], -2688 - panel[5].xSize / 2,
                1520 - panel[5].ySize / 2, PRIO_TITLE_PANEL1, &env04);
        prims += ttPutKSprite(shadeOTP, &panel[6], 2688 - panel[6].xSize / 2,
                1520 - panel[6].ySize / 2, PRIO_TITLE_PANEL1, &env04);
        ttAdd2OTZ(shadeOTZP, PRIO_TITLE_PANEL1, prims);

        useFont(&title_font);
        color(*pFont->cols);

        LOCATE(9, 25);
        pstr("@ TAITO CORPORATION 1994,2000");

        LOCATE(14, 26);
        pstr("ALL RIGHTS RESERVED");

        dispSeacretFactor(0);

        timer++;
        ttDelayTask(1);
    }
    exitSCC(&scc);
}

/*
================
dispTitle1

The menu.
================
*/
void dispTitle1(void)
{
    int i;
    int dx;
    int dy;
    int deg;
    int curY;
    int prims = 0;
    int timer = 0;
    ttTIM2_ENV env00;
    ttTIM2_ENV env01;
    ttTIM2_ENV env02;
    ttTIM2_ENV env03;
    ttTIM2_ENV env04;
    ttTIM2_ENV env05;
    ttTIM2_ENV env06;
    ttTIM2_ENV env07;
    SEMI_TRANS_ENV semi_env01;
    ttKMONOPLANE bgmono;
    ttKSPRITE spr00;
    ttKSPRITE bg01l;
    ttKSPRITE bg01r;
    ttKSPRITE logo02;
    ttKSPRITE panel[3];
    ttKSPRITE gm07a;
    ttKSPRITE gm07b;
    ttKRSPRITE panelR[17];
    ttKRSPRITE panelS[5];
    sceGsLoadImage li[24];

    spr00.xSize = 8000;
    spr00.ySize = 4736;
    spr00.v0 = 0;
    spr00.u0 = 0;
    spr00.u1 = 8000;
    spr00.v1 = 4736;
    spr00.prim = 64;
    spr00.alpha = 128;

    bg01l.xSize = 5120;
    bg01l.ySize = 8192;
    bg01l.u0 = 0;
    bg01l.v0 = 0;
    bg01l.u1 = 6400;
    bg01l.v1 = 10240;
    bg01l.alpha = 128;
    bg01l.prim = 64;
    bg01r = bg01l;

    logo02.xSize = 2560;
    logo02.ySize = 896;
    logo02.v0 = 0;
    logo02.u0 = 0;
    logo02.u1 = 2560;
    logo02.v1 = 896;
    logo02.prim = 64;
    logo02.alpha = 128;

    panel[0].xSize = 4096;
    panel[0].ySize = 512;
    panel[0].u0 = 512;
    panel[0].v0 = 0;
    panel[0].u1 = 768;
    panel[0].v1 = 512;
    panel[0].prim = 64;
    panel[0].alpha = 128;

    panel[1].xSize = 256;
    panel[1].ySize = 512;
    panel[1].v0 = 0;
    panel[1].u0 = 0;
    panel[1].u1 = 256;
    panel[1].v1 = 512;
    panel[1].prim = 64;
    panel[1].alpha = 128;

    panel[2].xSize = 256;
    panel[2].ySize = 512;
    panel[2].u0 = 256;
    panel[2].v0 = 0;
    panel[2].v1 = 512;
    panel[2].u1 = 512;
    panel[2].prim = 64;
    panel[2].alpha = 128;

    panelR[0].xSize = 384;
    panelR[0].ySize = 192;
    panelR[0].u0 = 0;
    panelR[0].v0 = 0;
    panelR[0].u1 = 512;
    panelR[0].v1 = 256;
    panelR[0].prim = 64;
    panelR[0].alpha = 128;
    panelR[3] = panelR[0];
    panelR[6] = panelR[3];
    panelR[9] = panelR[6];
    panelR[6].xSize = 256;
    panelR[9].xSize = 256;
    panelR[6].ySize = 128;
    panelR[9].ySize = 128;

    panelR[1].xSize = 0;
    panelR[1].ySize = 384;
    panelR[1].u0 = 512;
    panelR[1].v0 = 0;
    panelR[1].u1 = 768;
    panelR[1].v1 = 512;
    panelR[1].prim = 64;
    panelR[1].alpha = 128;
    panelR[4] = panelR[1];
    panelR[7] = panelR[4];
    panelR[10] = panelR[7];
    panelR[7].ySize = 256;
    panelR[10].ySize = 256;

    panelR[2].xSize = 384;
    panelR[2].ySize = 192;
    panelR[2].u0 = 0;
    panelR[2].v0 = 256;
    panelR[2].u1 = 512;
    panelR[2].v1 = 512;
    panelR[2].prim = 64;
    panelR[2].alpha = 128;
    panelR[5] = panelR[2];
    panelR[8] = panelR[5];
    panelR[11] = panelR[8];
    panelR[8].xSize = 256;
    panelR[11].xSize = 256;
    panelR[8].ySize = 128;
    panelR[11].ySize = 128;

    panelS[0].xSize = 6528;
    panelS[0].ySize = 1280;
    panelS[0].u0 = 0;
    panelS[0].v0 = 0;
    panelS[0].u1 = 6528;
    panelS[0].v1 = 1280;
    panelS[0].alpha = 0;
    panelS[0].prim = 64;

    panelS[1].xSize = 5760;
    panelS[1].ySize = 1024;
    panelS[1].u0 = 0;
    panelS[1].v0 = 0;
    panelS[1].u1 = 5760;
    panelS[1].v1 = 1024;
    panelS[1].alpha = 0;
    panelS[1].prim = 64;
    panelS[2] = panelS[1];
    panelS[3] = panelS[2];

    panelS[4].xSize = 4352;
    panelS[4].ySize = 1024;
    panelS[4].u0 = 0;
    panelS[4].v0 = 0;
    panelS[4].u1 = 4352;
    panelS[4].v1 = 1024;
    panelS[4].alpha = 0;
    panelS[4].prim = 64;

    gm07a.xSize = 5120;
    gm07a.ySize = 1280;
    gm07a.u0 = 0;
    gm07a.v0 = 0;
    gm07a.u1 = 2560;
    gm07a.v1 = 640;
    gm07a.alpha = 32;
    gm07a.prim = 64;

    gm07b.xSize = 5120;
    gm07b.ySize = 1280;
    gm07b.u0 = 0;
    gm07b.v0 = 640;
    gm07b.u1 = 2560;
    gm07b.v1 = 1280;
    gm07b.alpha = 32;
    gm07b.prim = 64;

    while (1) {
        setDefaultEnv(mainOTP);
        setDefaultEnv(shadeOTP);
        ttAdd2OTZ(shadeOTZP, PRIO_TITLE_BG, 1);

        ttPutMonoSprite(mainOTP, &bgmono, 0x80FFFFFF, -320, -256, PRIO_TITLE_BG, 640, 512, 0);

        prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_titlea00_tm2,
                titleRc[Rom_titlerom_tim_titlea00_tm2].w, li);
        ttMakeTIM2Env(titleRc[Rom_titlerom_tim_titlea00_tm2].w, &env00);
        spr00.alpha = timer < 10 ? 128 - timer * 9 : 32;
        env00.info.tex01e1.TFX = 0;
        env00.info.tex01.TFX = 0;
        prims += setSemiTrans(shadeOTP, &semi_env01, SEMI_CROSS);
        prims += ttPutKSprite(shadeOTP, &spr00, -(spr00.xSize / 2), -1152 - spr00.ySize / 2, PRIO_TITLE,
                &env00);
        ttAdd2OTZ(shadeOTZP, PRIO_TITLE, prims);

        bg01l.xSize = bg01r.xSize = timer >= 40 ? (((timer - 40) * 80 / 24 + 320) << 4) : 5120;
        bg01l.ySize = bg01r.ySize = timer >= 40 ? (((timer - 40) * 128 / 24 + 512) << 4) : 8192;
        bg01l.alpha = bg01r.alpha = timer >= 40 ? (timer - 40) * 128 / 24 : 0;

        prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_gmenubka_tm2,
                titleRc[Rom_titlerom_tim_gmenubka_tm2].w, &li[2]);
        ttMakeTIM2Env(titleRc[Rom_titlerom_tim_gmenubka_tm2].w, &env01);
        env01.info.tex01e1.TFX = 0;
        env01.info.tex01.TFX = 0;
        prims += ttPutKSprite(shadeOTP, &bg01l, -bg01l.xSize, -bg01l.ySize / 2, PRIO_TITLE_BG2, &env01);
        ttAdd2OTZ(shadeOTZP, PRIO_TITLE_BG2, prims);

        prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_gmenubkb_tm2,
                titleRc[Rom_titlerom_tim_gmenubkb_tm2].w, &li[4]);
        ttMakeTIM2Env(titleRc[Rom_titlerom_tim_gmenubkb_tm2].w, &env01);
        env01.info.tex01e1.TFX = 0;
        env01.info.tex01.TFX = 0;
        prims += ttPutKSprite(shadeOTP, &bg01r, 0, -bg01r.ySize / 2, PRIO_TITLE_BG2, &env01);
        ttAdd2OTZ(shadeOTZP, PRIO_TITLE_BG2, prims);

        prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_tlogo02_tm2, titleRc[Rom_titlerom_tim_tlogo02_tm2].w,
                &li[6]);
        ttMakeTIM2Env(titleRc[Rom_titlerom_tim_tlogo02_tm2].w, &env02);
        logo02.alpha = timer < 10 ? 128 - timer * 128 / 10 : 0;
        env02.info.tex01e1.TFX = 0;
        env02.info.tex01.TFX = 0;
        prims += ttPutKSprite(shadeOTP, &logo02, -(logo02.xSize / 2), 2304 - logo02.ySize / 2, PRIO_TITLE_LOGO,
                &env02);
        ttAdd2OTZ(shadeOTZP, PRIO_TITLE_LOGO, prims);

        panel[0].alpha = panel[1].alpha = panel[2].alpha = timer >= 40 ? 128 - (timer - 40) * 128 / 24 : 128;

        curY = timer < 20 ? 95 - timer * 9 : -85 - (timer - 20) * 75 / 44;

        prims = transTitleTex0(shadeOTP, titleRc, Rom_titlerom_tim_tpanel_tm2, titleRc[Rom_titlerom_tim_tpanel_tm2].w,
                &li[8], 0);

        ttMakeTIM2Env(titleRc[Rom_titlerom_tim_tpanel_tm2].w, &env03);
        env03.info.tex01e1.TFX = 0;
        env03.info.tex01.TFX = 0;

        panel[0].xSize = timer < 20 ? ((timer * 384 / 20 + 256) << 4) : timer >= 40 ? (640 - (timer - 40) * 232 / 24)
                * 16
                : 10240;
        panel[0].ySize = timer < 20 ? (32 - timer * 30 / 20) * 16 : timer >= 40 ? (((timer - 40) * 78 / 24 + 2) << 4)
                : 32;
        panel[2].xSize = panel[1].xSize = panel[0].ySize / 2;
        panel[2].ySize = panel[1].ySize = panel[0].ySize;

        prims += ttPutKSprite(shadeOTP, panel, -(panel[0].xSize / 2),
                (curY << 4) - panel[0].ySize / 2, PRIO_TITLE_PANEL2, &env03);
        prims += ttPutKSprite(shadeOTP, &panel[1], -((panel[0].xSize / 2) + panel[1].xSize),
                (curY << 4) - panel[1].ySize / 2, PRIO_TITLE_PANEL2, &env03);
        prims += ttPutKSprite(shadeOTP, &panel[2], (panel[0].xSize / 2),
                (curY << 4) - panel[2].ySize / 2, PRIO_TITLE_PANEL2, &env03);
        ttAdd2OTZ(shadeOTZP, PRIO_TITLE_PANEL2, prims);

        panelS[0].alpha = 128 - panel[0].alpha;
        panelS[0].xSize = panel[0].xSize + panel[0].ySize;
        panelS[0].ySize = panel[0].ySize;

        prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_gmenupn0_tm2,
                titleRc[Rom_titlerom_tim_gmenupn0_tm2].w, &li[14]);
        ttMakeTIM2Env(titleRc[Rom_titlerom_tim_gmenupn0_tm2].w, &env04);
        env02.info.tex01e1.TFX = 0;
        env04.info.tex01.TFX = 0;
        prims += ttPutKRSprite(shadeOTP, panelS, 0, curY << 4, PRIO_TITLE_PANEL2S, 0, (panelS[0].xSize / 2),
                (panelS[0].ySize / 2), &env04);
        ttAdd2OTZ(shadeOTZP, PRIO_TITLE_PANEL2S, prims);

        for (i = 0; i < 12; i++) {
            panelR[i].alpha = timer >= 40 ? 128 - (timer - 40) * 128 / 24 : 128;
        }
        for (i = 1; i < 5; i++) {
            panelS[i].alpha = panelS[0].alpha;
        }

        prims = transTitleTex0(shadeOTP, titleRc, Rom_titlerom_tim_tpanel_tm2, titleRc[Rom_titlerom_tim_tpanel_tm2].w,
                &li[10], 3);
        if (timer < 40) {
            panelR[1].xSize = panelR[4].xSize = timer < 30 ? (timer * 12 << 4) : 5760;
            prims += ttPutKRSprite(shadeOTP, panelR, -2688, -panelR[1].xSize + 1520, PRIO_TITLE_PANEL1, 0, 192, 192,
                    &env03);
            prims += ttPutKRSprite(shadeOTP, &panelR[1], -2688, 1520, PRIO_TITLE_PANEL1, 0x40000, panelR[1].xSize,
                    (panelR[1].ySize / 2), &env03);
            prims += ttPutKRSprite(shadeOTP, &panelR[2], -2688, 1520, PRIO_TITLE_PANEL1, 0, 192, 0, &env03);

            prims += ttPutKRSprite(shadeOTP, &panelR[3], 2688, -panelR[4].xSize + 1520, PRIO_TITLE_PANEL1, 0, 192, 192,
                    &env03);
            prims += ttPutKRSprite(shadeOTP, &panelR[4], 2688, 1520, PRIO_TITLE_PANEL1, 0x40000, panelR[4].xSize,
                    (panelR[4].ySize / 2), &env03);
            prims += ttPutKRSprite(shadeOTP, &panelR[5], 2688, 1520, PRIO_TITLE_PANEL1, 0, 192, 0, &env03);
        } else {
            panelR[0].xSize = panelR[1].ySize = panelR[2].xSize = panelR[3].xSize = panelR[4].ySize = panelR[5].xSize =
                    (((timer - 40) * 40 / 24 + 24) << 4);

            panelR[0].ySize = panelR[2].ySize = panelR[3].ySize = panelR[5].ySize = (((timer - 40) * 20 / 24 + 12)
                    << 4);

            panelR[4].xSize = 5760;
            panelR[1].xSize = 5760;

            dx = ((timer - 40) * 7 - 168) << 4;
            dy = ((timer - 40) * 141 / 24 - 85) << 4;
            deg = (timer - 40) * -10922;
            prims += ttPutKRSprite(shadeOTP, panelR, dx, dy, PRIO_TITLE_PANEL1, deg, (panelR[0].xSize / 2),
                    (panelR[1].xSize / 2) + panelR[0].ySize, &env03);
            prims += ttPutKRSprite(shadeOTP, &panelR[1], dx, dy, PRIO_TITLE_PANEL1, deg + 0x40000,
                    (panelR[1].xSize / 2), (panelR[1].ySize / 2), &env03);
            prims += ttPutKRSprite(shadeOTP, &panelR[2], dx, dy, PRIO_TITLE_PANEL1, deg, (panelR[2].xSize / 2),
                    -panelR[1].xSize / 2, &env03);

            dx = (168 - (timer - 40) * 7) << 4;
            dy = ((timer - 40) * 77 / 24 - 85) << 4;
            prims += ttPutKRSprite(shadeOTP, &panelR[3], dx, dy, PRIO_TITLE_PANEL1, deg, (panelR[3].xSize / 2),
                    (panelR[4].xSize / 2) + panelR[3].ySize, &env03);
            prims += ttPutKRSprite(shadeOTP, &panelR[4], dx, dy, PRIO_TITLE_PANEL1, deg + 0x40000,
                    (panelR[4].xSize / 2), (panelR[4].ySize / 2), &env03);
            prims += ttPutKRSprite(shadeOTP, &panelR[5], dx, dy, PRIO_TITLE_PANEL1, deg, (panelR[5].xSize / 2),
                    -panelR[4].xSize / 2, &env03);
        }

        prims += transTitleTex0(shadeOTP, titleRc, Rom_titlerom_tim_tpanel_tm2, titleRc[Rom_titlerom_tim_tpanel_tm2].w,
                &li[12], 4);
        if (timer < 40) {
            panelR[7].xSize = panelR[10].xSize = timer < 30 ? (timer * 12 << 4) : 5760;
            prims += ttPutKRSprite(shadeOTP, &panelR[6], -3200, -panelR[7].xSize + 1520, PRIO_TITLE_PANEL1, 0, 128, 128,
                    &env03);
            prims += ttPutKRSprite(shadeOTP, &panelR[7], -3200, 1520, PRIO_TITLE_PANEL1, 0x40000, panelR[7].xSize,
                    (panelR[7].ySize / 2), &env03);
            prims += ttPutKRSprite(shadeOTP, &panelR[8], -3200, 1520, PRIO_TITLE_PANEL1, 0, 128, 0, &env03);

            prims += ttPutKRSprite(shadeOTP, &panelR[9], 3200, -panelR[7].xSize + 1520, PRIO_TITLE_PANEL1, 0, 128, 128,
                    &env03);
            prims += ttPutKRSprite(shadeOTP, &panelR[10], 3200, 1520, PRIO_TITLE_PANEL1, 0x40000, panelR[10].xSize,
                    (panelR[10].ySize / 2), &env03);
            prims += ttPutKRSprite(shadeOTP, &panelR[11], 3200, 1520, PRIO_TITLE_PANEL1, 0, 128, 0, &env03);
        } else {
            panelR[6].xSize = panelR[7].ySize = panelR[8].xSize = panelR[9].xSize = panelR[10].ySize =
                    panelR[11].xSize = (((timer - 40) * 2 + 16) << 4);

            panelR[6].ySize = panelR[8].ySize = panelR[9].ySize = panelR[11].ySize = ((timer - 32) << 4);

            panelR[7].xSize = panelR[10].xSize = (360 - (timer - 40) * 88 / 24) * 16;

            dx = ((timer - 40) * 200 / 24 - 200) << 4;
            dy = ((timer - 40) * 205 / 24 - 85) << 4;
            deg = (timer - 40) * -10922;
            prims += ttPutKRSprite(shadeOTP, &panelR[6], dx, dy, PRIO_TITLE_PANEL1, deg, (panelR[6].xSize / 2),
                    (panelR[7].xSize / 2) + panelR[6].ySize, &env03);
            prims += ttPutKRSprite(shadeOTP, &panelR[7], dx, dy, PRIO_TITLE_PANEL1, deg + 0x40000,
                    (panelR[7].xSize / 2), (panelR[7].ySize / 2), &env03);
            prims += ttPutKRSprite(shadeOTP, &panelR[8], dx, dy, PRIO_TITLE_PANEL1, deg, (panelR[8].xSize / 2),
                    -panelR[7].xSize / 2, &env03);

            dx = (200 - (timer - 40) * 200 / 24) << 4;
            dy = ((timer - 40) * 13 / 24 - 85) << 4;
            prims += ttPutKRSprite(shadeOTP, &panelR[9], dx, dy, PRIO_TITLE_PANEL1, deg, (panelR[9].xSize / 2),
                    (panelR[10].xSize / 2) + panelR[9].ySize, &env03);
            prims += ttPutKRSprite(shadeOTP, &panelR[10], dx, dy, PRIO_TITLE_PANEL1, deg + 0x40000,
                    (panelR[10].xSize / 2), (panelR[10].ySize / 2), &env03);
            prims += ttPutKRSprite(shadeOTP, &panelR[11], dx, dy, PRIO_TITLE_PANEL1, deg, (panelR[11].xSize / 2),
                    -panelR[10].xSize / 2, &env03);
        }
        ttAdd2OTZ(shadeOTZP, PRIO_TITLE_PANEL1, prims);

        if (timer >= 40) {
            prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_gmenupn1_tm2,
                    titleRc[Rom_titlerom_tim_gmenupn1_tm2].w, &li[16]);
            ttMakeTIM2Env(titleRc[Rom_titlerom_tim_gmenupn1_tm2].w, &env05);
            env05.info.tex01e1.TFX = 0;
            env05.info.tex01.TFX = 0;

            deg = (timer - 40) * -10922;
            prims += ttPutKRSprite(shadeOTP, &panelS[1], ((timer - 40) * 7 - 168) << 4,
                    ((timer - 40) * 141 / 24 - 85) << 4, PRIO_TITLE_PANEL1S, deg + 0x40000, (panelS[1].xSize / 2),
                    (panelS[1].ySize / 2), &env05);

            prims += ttPutKRSprite(shadeOTP, &panelS[2], (168 - (timer - 40) * 7) << 4,
                    ((timer - 40) * 77 / 24 - 85) << 4, PRIO_TITLE_PANEL1S, deg + 0x40000, (panelS[2].xSize / 2),
                    (panelS[2].ySize / 2), &env05);

            prims += ttPutKRSprite(shadeOTP, &panelS[3], (200 - (timer - 40) * 200 / 24) << 4,
                    ((timer - 40) * 13 / 24 - 85) << 4, PRIO_TITLE_PANEL1S, deg + 0x40000, (panelS[3].xSize / 2),
                    (panelS[3].ySize / 2), &env05);

            prims += transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_gmenupn2_tm2,
                    titleRc[Rom_titlerom_tim_gmenupn2_tm2].w, &li[18]);
            ttMakeTIM2Env(titleRc[Rom_titlerom_tim_gmenupn2_tm2].w, &env06);
            env06.info.tex01e1.TFX = 0;
            env06.info.tex01.TFX = 0;
            prims += ttPutKRSprite(shadeOTP, &panelS[4], ((timer - 40) * 200 / 24 - 200) << 4,
                    ((timer - 40) * 205 / 24 - 85) << 4, PRIO_TITLE_PANEL1S, deg + 0x40000, (panelS[4].xSize / 2),
                    (panelS[4].ySize / 2), &env06);

            ttAdd2OTZ(shadeOTZP, PRIO_TITLE_PANEL1S, prims);
        }

        prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_gamemenu_tm2,
                titleRc[Rom_titlerom_tim_gamemenu_tm2].w, &li[20]);
        ttMakeTIM2Env(titleRc[Rom_titlerom_tim_gamemenu_tm2].w, &env07);
        env07.info.tex01e1.TFX = 0;
        env07.info.tex01.TFX = 0;
        if (timer < 40) {
            dx = (410 - timer * 730 / 40) << 4;
        } else {
            dx = ((timer - 40) * 410 / 24 - 320) << 4;
            gm07a.xSize = gm07b.xSize = (320 - (timer - 40) * 160 / 24) * 16;
            gm07a.ySize = gm07b.ySize = (80 - (timer - 40) * 40 / 24) * 16;
            gm07a.alpha = gm07b.alpha = (timer - 40) * 4 + 32;
        }
        prims += ttPutKSprite(shadeOTP, &gm07a, -dx - gm07a.xSize / 2, -2239 - gm07a.ySize, PRIO_TITLE_SEL, &env07);
        prims += ttPutKSprite(shadeOTP, &gm07b, dx - gm07b.xSize / 2, -2239 - gm07b.ySize, PRIO_TITLE_SEL, &env07);
        ttAdd2OTZ(shadeOTZP, PRIO_TITLE_SEL, prims);

        dispSeacretFactor(0);

        timer++;
        ttDelayTask(1);
        if (timer >= 64) {
            break;
        }
    }
}

/*
================
allclear

All zones are done.
================
*/
void allclear(void)
{
    PL *pPl;
    ttKSPRITE prim[6];
    SEMI_TRANS_ENV semi_env;
    ttTIM2_ENV env;
    sceGsLoadImage li[2];
    int timer = 0;
    int k;    // unused in the original as well
    int prims;

    transDelayFunc = NULL;
    loadTitle2();
    transDelayFunc = nowLoading;

    pPl = &pl[1];

    initConfetti(pPl->heart);

    prim[0].xSize = 10688;
    prim[0].ySize = 1968;
    prim[0].u0 = 0;
    prim[0].v0 = 0;
    prim[0].u1 = 0x2600;
    prim[0].v1 = 1792;
    prim[0].alpha = 128;
    prim[0].prim = 64;

    prim[1].xSize = 0x2600;
    prim[1].ySize = 1792;
    prim[1].u0 = 0;
    prim[1].v0 = 1792;
    prim[1].u1 = 0x2600;
    prim[1].v1 = 3584;
    prim[1].alpha = 128;
    prim[1].prim = 64;

    prim[2] = prim[1];

    prim[3].xSize = 0x2600;
    prim[3].ySize = 1792;
    prim[3].u0 = 0;
    prim[3].v0 = 3584;
    prim[3].u1 = 0x2600;
    prim[3].v1 = 0x1500;
    prim[3].alpha = 128;
    prim[3].prim = 64;

    prim[4] = prim[3];
    prim[5] = prim[4];

    transDelayFunc = NULL;
    startBgm(BGM_BEST);
    transDelayFunc = nowLoading;

    for (timer = 0; timer < 300; timer++) {
        prims = setDefaultEnv(shadeOTP);
        prims += setSemiTrans(shadeOTP, &semi_env, SEMI_CROSS);
        prims += transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_congra0g_tm2,
                titleRc[Rom_titlerom_tim_congra0g_tm2].w, li);
        ttMakeTIM2Env(titleRc[Rom_titlerom_tim_congra0g_tm2].w, &env);
        env.info.tex01e1.TFX = 0;
        env.info.tex01.TFX = 0;

        if (timer >= 16) {
            if (timer < 55) {
                prim[0].xSize = (668 - (timer - 16) * 60 / 38) * 16;
                prim[0].ySize = (123 - (timer - 16) * 11 / 38) * 16;
            }
            prims += ttPutKSprite(shadeOTP, prim, -(prim[0].xSize / 2), -1024 - prim[0].ySize / 2,
                    PRIO_EFFECT, &env);
        }

        if (timer < 16) {
            int dx = timer * 56 / 15 - 120;
            int dx2 = -8 - timer * 56 / 15;

            prim[1].alpha = timer * 6 + 38;
            prim[2].alpha = timer * 6 + 38;
            prims += ttPutKSprite(shadeOTP, &prim[1], -(prim[1].xSize / 2),
                    (dx << 4) - prim[1].ySize / 2, PRIO_EFFECT, &env);
            prims += ttPutKSprite(shadeOTP, &prim[2], -(prim[2].xSize / 2),
                    (dx2 << 4) - prim[2].ySize / 2, PRIO_EFFECT, &env);
        }

        if (timer < 16) {
            prim[3].alpha = timer * 64 / 15 + 64;
            prims += ttPutKSprite(shadeOTP, &prim[3], -(prim[3].xSize / 2), -1024 - prim[3].ySize / 2,
                    PRIO_EFFECT, &env);
        } else if (timer < 46) {
            prim[5].alpha = prim[4].alpha = prim[3].alpha = 128 - (timer - 15) * 128 / 30;

            prim[3].xSize = (((timer - 15) * 1216 / 30 + 608) << 4);
            prim[3].ySize = (((timer - 15) * 224 / 30 + 112) << 4);
            prim[4].xSize = (((timer - 17) * 1216 / 30 + 608) << 4);
            prim[4].ySize = (((timer - 17) * 224 / 30 + 112) << 4);
            prim[5].xSize = (((timer - 19) * 1216 / 30 + 608) << 4);
            prim[5].ySize = (((timer - 19) * 224 / 30 + 112) << 4);

            prims += ttPutKSprite(shadeOTP, &prim[3], -(prim[3].xSize / 2),
                    -1024 - prim[3].ySize / 2, PRIO_EFFECT, &env);
            prims += ttPutKSprite(shadeOTP, &prim[4], -(prim[4].xSize / 2),
                    -1024 - prim[4].ySize / 2, PRIO_EFFECT, &env);
            prims += ttPutKSprite(shadeOTP, &prim[5], -(prim[5].xSize / 2),
                    -1024 - prim[5].ySize / 2, PRIO_EFFECT, &env);
        }
        ttAdd2OTZ(shadeOTZP, PRIO_EFFECT, prims);

        setConfetti(pPl, pPl->heart, ((krand() & 0x3FF) - 512) << 4, ((krand() & 0x1FF) - 256) << 4, 0,
                0, 5120);

        goConfetti(pPl, pPl->heart, PRIO_EFFECT);
        ttDelayTask(1);
    }

    stopBgm(BGM_BEST);
    ttDelayTask(5);

    freeTitle2();

    allclearFlag = 0;
}

/*
================
startAllclear
================
*/
void startAllclear(void)
{
    allclearFlag = 1;
    ttStartTask(TGROUP, allclear, 0, 8192, TPRIO);
}

static int gOTbl[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 10 };

static sXY goPos0[8][3] = {
    {
        { 1792, 4016 },
        { 992, 2624 },
        { 256, 1408 }
    },
    {
        { 1584, 704 },
        { 2528, 1968 },
        { 1792, 2944 }
    },
    {
        { 3024, 224 },
        { 2112, 672 },
        { 2304, 1920 }
    },
    {
        { 3424, 4864 },
        { 3360, 3872 },
        { 3712, 2560 }
    },
    {
        { 6016, 1744 },
        { 5248, 848 },
        { 4480, 2048 }
    },
    {
        { 4912, 2672 },
        { 6256, 3536 },
        { 6400, 2176 }
    },
    {
        { 7408, 320 },
        { 5536, 1728 },
        { 7168, 2944 }
    },
    {
        { 8272, 5392 },
        { 6320, 5088 },
        { 8064, 3328 }
    }
};

static sXY goMove[] = {
    { 11200, 4000 },
    { 9728, 5600 },
    { 10400, 4352 },
    { 9728, 4560 },
    { 9728, 4352 }
};

static sXY buMove[6][2] = {
    {
        { 248, -112 },
        { 32, 0 }
    },
    {
        { 46, -103 },
        { 220, -118 }
    },
    {
        { 133, 132 },
        { 32, 0 }
    },
    {
        { -58, -39 },
        { -143, 66 }
    },
    {
        { -212, -157 },
        { 32, 0 }
    },
    {
        { -179, 118 },
        { -150, -93 }
    }
};

/*
================
gameover
================
*/
void gameover(void)
{
    SEMI_TRANS_ENV semi_env;    // unused in the original as well
    int i;
    int prims;
    int timer;
    ttKSPRITE spr[16];
    ttTIM2_ENV env[16];
    sceGsLoadImage li[22];
    RomCtrl *overRc;
    sXY pos;
    sXY buPos[6];

    timer = 0;

    for (i = 0; i < 16; i++) {
        spr[i].u0 = spr[i].v0 = 0;
        spr[i].alpha = 128;
        spr[i].prim = 64;
    }
    spr[0].u1 = 2688;
    spr[0].xSize = 2688;
    spr[0].v1 = 3072;
    spr[0].ySize = 3072;
    spr[1].u1 = 1792;
    spr[1].xSize = 1792;
    spr[1].v1 = 2048;
    spr[1].ySize = 2048;
    spr[2].u1 = 2432;
    spr[2].xSize = 2432;
    spr[2].v1 = 2816;
    spr[2].ySize = 2816;
    spr[3].u1 = 1920;
    spr[3].xSize = 1920;
    spr[3].v1 = 2304;
    spr[3].ySize = 2304;
    spr[4].u1 = 2560;
    spr[4].xSize = 2560;
    spr[4].v1 = 2560;
    spr[4].ySize = 2560;
    spr[5].u1 = 1792;
    spr[5].xSize = 1792;
    spr[5].v1 = 2560;
    spr[5].ySize = 2560;
    spr[6].u1 = 2048;
    spr[6].xSize = 2048;
    spr[6].v1 = 2304;
    spr[6].ySize = 2304;
    spr[7].u1 = 1920;
    spr[7].xSize = 1920;
    spr[7].v1 = 2304;
    spr[7].ySize = 2304;
    spr[8].u1 = 1536;
    spr[8].xSize = 1536;
    spr[8].v1 = 1536;
    spr[8].ySize = 1536;
    spr[9].u1 = 9728;
    spr[9].xSize = 9728;
    spr[9].v1 = 4352;
    spr[9].ySize = 4352;
    spr[10].u1 = 10240;
    spr[10].xSize = 10240;
    spr[10].v1 = 8192;
    spr[10].ySize = 8192;

    for (i = 11; i < 16; i++) {
        spr[i] = spr[8];
    }

    transDelayFunc = NULL;

    initRomCtrl(RF_overrom, &overRc);

    loadRomFile(RF_overrom, NULL, overRc);

    optBgmStartFlag = 1;
    ttStartTask(TGROUP, optBgmStartTask, 5, 8192, TPRIO);
    while (optBgmStartFlag) {
        ttDelayTask(1);
    }
    for (timer = 0; timer < 500; timer++) {
        if (inkeyP[0]->just & 0x800) {
            break;
        }

        if (gameStatus.mode == FUTARI_DE_TAISEN) {
            if (inkeyP[1]->just & 0x800) {
                break;
            }
        }

        prims = setDefaultEnv(shadeOTP);
        prims += setSemiTrans(shadeOTP, &semi_env, SEMI_CROSS);
        prims += transTitleTex(shadeOTP, overRc, gOTbl[10], overRc[gOTbl[10]].w, &li[20]);
        ttMakeTIM2Env(overRc[gOTbl[10]].w, &env[10]);
        prims += ttPutKSprite(shadeOTP, &spr[10], -(spr[10].xSize / 2), -(spr[10].ySize / 2), PRIO_TITLE_BG,
                &env[10]);
        ttAdd2OTZ(shadeOTZP, PRIO_TITLE_BG, prims);

        if (timer < 332) {
            if (timer < 300) {
                spr[8].alpha = 128;
            } else {
                spr[8].alpha = 128 - (timer - 300) * 4;
            }
            for (i = 11; i < 16; i++) {
                spr[i].alpha = spr[8].alpha;
            }
            for (i = 0; i < 6; i++) {
                buPos[i].x = buMove[i][0].x + (buMove[i][1].x - buMove[i][0].x) * timer / 332;
                buPos[i].y = buMove[i][0].y + (buMove[i][1].y - buMove[i][0].y) * timer / 332;
            }

            prims = transTitleTex(shadeOTP, overRc, gOTbl[8], overRc[gOTbl[8]].w, &li[16]);
            ttMakeTIM2Env(overRc[gOTbl[8]].w, &env[8]);
            env[8].info.tex01e1.TFX = 0;
            env[8].info.tex01.TFX = 0;
            prims += ttPutKSprite(shadeOTP, &spr[8], (buPos[0].x << 4) - spr[8].xSize / 2,
                    (buPos[0].y << 4) - spr[8].ySize / 2, PRIO_TITLE_BG, &env[8]);
            for (i = 11; i < 16; i++) {
                prims += ttPutKSprite(shadeOTP, &spr[i], (buPos[i - 10].x << 4) - ((&spr[i])->xSize / 2),
                        (buPos[i - 10].y << 4) - ((&spr[i])->ySize / 2), PRIO_TITLE_BG, &env[8]);
            }
            ttAdd2OTZ(shadeOTZP, PRIO_TITLE_BG, prims);
        }
        if (timer < 280) {
            for (i = 0, prims = 0; i < 8; i++) {
                pos.x = goPos0[i][0].x + (goPos0[i][1].x - goPos0[i][0].x) * timer / 280;
                pos.y = goPos0[i][0].y + (goPos0[i][1].y - goPos0[i][0].y) * timer / 280;
                prims += transTitleTex(shadeOTP, overRc, gOTbl[i], overRc[gOTbl[i]].w, &li[i * 2]);
                ttMakeTIM2Env(overRc[gOTbl[i]].w, &env[i]);
                prims += ttPutKSprite(shadeOTP, &spr[i], pos.x - 5120, pos.y - 0x1000, PRIO_TITLE, &env[i]);
            }
            ttAdd2OTZ(shadeOTZP, PRIO_TITLE, prims);
        } else if (timer < 300) {
            for (i = 0, prims = 0; i < 8; i++) {
                pos.x = goPos0[i][1].x + (goPos0[i][2].x - goPos0[i][1].x) * (timer - 280) / 20;
                pos.y = goPos0[i][1].y + (goPos0[i][2].y - goPos0[i][1].y) * (timer - 280) / 20;
                prims += transTitleTex(shadeOTP, overRc, gOTbl[i], overRc[gOTbl[i]].w, &li[i * 2]);
                ttMakeTIM2Env(overRc[gOTbl[i]].w, &env[i]);
                prims += ttPutKSprite(shadeOTP, &spr[i], pos.x - 5120, pos.y - 0x1000, PRIO_TITLE, &env[i]);
            }
            ttAdd2OTZ(shadeOTZP, PRIO_TITLE, prims);
        } else {
            if (timer <= 304) {
                spr[9].xSize = goMove[0].x + (goMove[1].x - goMove[0].x) * (timer - 300) / 5;
                spr[9].ySize = goMove[0].y + (goMove[1].y - goMove[0].y) * (timer - 300) / 5;
            } else if (timer < 310) {
                spr[9].xSize = goMove[1].x + (goMove[2].x - goMove[1].x) * (timer - 305) / 5;
                spr[9].ySize = goMove[1].y + (goMove[2].y - goMove[1].y) * (timer - 305) / 5;
            } else if (timer < 315) {
                spr[9].xSize = goMove[2].x + (goMove[3].x - goMove[2].x) * (timer - 310) / 5;
                spr[9].ySize = goMove[2].y + (goMove[3].y - goMove[2].y) * (timer - 310) / 5;
            } else if (timer < 322) {
                spr[9].xSize = goMove[3].x + (goMove[4].x - goMove[3].x) * (timer - 315) / 7;
                spr[9].ySize = goMove[3].y + (goMove[4].y - goMove[3].y) * (timer - 315) / 7;
            } else {
                spr[9].xSize = goMove[4].x;
                spr[9].ySize = goMove[4].y;
            }
            prims = transTitleTex(shadeOTP, overRc, gOTbl[9], overRc[gOTbl[9]].w, &li[18]);
            ttMakeTIM2Env(overRc[gOTbl[9]].w, &env[9]);
            prims += ttPutKSprite(shadeOTP, &spr[9], -(spr[9].xSize / 2), -512 - spr[9].ySize / 2,
                    PRIO_TITLE, &env[9]);
            ttAdd2OTZ(shadeOTZP, PRIO_TITLE, prims);
        }
        ttDelayTask(1);
    }

    stopBgm(BGM_OVER);
    ttDelayTask(5);

    freeRomFile(RF_overrom);

    freeRomCtrl(RF_overrom, &overRc);
    transDelayFunc = nowLoading;
}

/*
================
titleL

The title's picture, while something loads.
================
*/
void titleL(void)
{
    ttTIM2_ENV env00;
    ttTIM2_ENV env01;
    ttKMONOPLANE bgmono;
    ttKSPRITE spr00;
    ttKSPRITE logo01;
    sceGsLoadImage li[4];

    spr00.xSize = 8000;
    spr00.ySize = 4736;
    spr00.v0 = 0;
    spr00.u0 = 0;
    spr00.u1 = 8000;
    spr00.v1 = 4736;
    spr00.prim = 64;
    spr00.alpha = 128;

    logo01.xSize = 2560;
    logo01.ySize = 896;
    logo01.v0 = 0;
    logo01.u0 = 0;
    logo01.u1 = 2560;
    logo01.v1 = 896;
    logo01.prim = 0;
    logo01.alpha = 128;

    ttPutMonoSprite(mainOTP, &bgmono, 0x80FFFFFF, -320, -256, PRIO_TITLE_BG, 640, 512, 0);

    transTitleTex(mainOTP, titleRc, Rom_titlerom_tim_titlea00_tm2, titleRc[Rom_titlerom_tim_titlea00_tm2].w, li);

    ttMakeTIM2Env(titleRc[Rom_titlerom_tim_titlea00_tm2].w, &env00);

    ttPutKSprite(mainOTP, &spr00, -(spr00.xSize / 2), -1152 - spr00.ySize / 2, PRIO_TITLE, &env00);

    transTitleTex(mainOTP, titleRc, Rom_titlerom_tim_tlogo02_tm2, titleRc[Rom_titlerom_tim_tlogo02_tm2].w, &li[2]);

    ttMakeTIM2Env(titleRc[Rom_titlerom_tim_tlogo02_tm2].w, &env01);

    ttPutKSprite(mainOTP, &logo01, -(logo01.xSize / 2), 2304 - logo01.ySize / 2, PRIO_TITLE_LOGO, &env01);

    useFont(&title_font);
    color(*pFont->cols);

    LOCATE(9, 25);
    pstr("@ TAITO CORPORATION 1994,2000");

    LOCATE(14, 26);
    pstr("ALL RIGHTS RESERVED");
}

/*
================
modeSelectL
================
*/
void modeSelectL(void)
{
    int prims;
    ttTIM2_ENV env00;
    ttTIM2_ENV env01;
    ttKMONOPLANE bgmono;
    ttKSPRITE spr00;
    ttKSPRITE bg01l;
    ttKSPRITE bg01r;
    sceGsLoadImage li[6];
    SEMI_TRANS_ENV semi_env00;

    spr00.xSize = 8000;
    spr00.ySize = 4736;
    spr00.v0 = 0;
    spr00.u0 = 0;
    spr00.u1 = 8000;
    spr00.v1 = 4736;
    spr00.prim = 0;
    spr00.alpha = 32;

    bg01l.xSize = 6400;
    bg01l.ySize = 10240;
    bg01l.u0 = 0;
    bg01l.v0 = 0;
    bg01l.u1 = 6400;
    bg01l.v1 = 10240;
    bg01l.alpha = 128;
    bg01l.prim = 64;
    bg01r = bg01l;

    ttPutMonoSprite(mainOTP, &bgmono, 0x80FFFFFF, -320, -256, PRIO_TITLE_BG, 640, 512, 0);

    prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_titlea00_tm2, titleRc[Rom_titlerom_tim_titlea00_tm2].w,
            li);
    ttMakeTIM2Env(titleRc[Rom_titlerom_tim_titlea00_tm2].w, &env00);
    env00.info.tex01e1.TFX = 0;
    env00.info.tex01.TFX = 0;
    prims += setSemiTrans(shadeOTP, &semi_env00, SEMI_CROSS);
    prims += ttPutKSprite(shadeOTP, &spr00, -(spr00.xSize / 2), -1152 - spr00.ySize / 2, PRIO_TITLE, &env00);
    ttAdd2OTZ(shadeOTZP, PRIO_TITLE, prims);

    prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_gmenubka_tm2, titleRc[Rom_titlerom_tim_gmenubka_tm2].w,
            &li[2]);
    ttMakeTIM2Env(titleRc[Rom_titlerom_tim_gmenubka_tm2].w, &env01);
    env01.info.tex01e1.TFX = 0;
    env01.info.tex01.TFX = 0;
    prims += ttPutKSprite(shadeOTP, &bg01l, -bg01l.xSize, -bg01l.ySize / 2, PRIO_TITLE_BG2, &env01);
    ttAdd2OTZ(shadeOTZP, PRIO_TITLE_BG2, prims);

    prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_gmenubkb_tm2, titleRc[Rom_titlerom_tim_gmenubkb_tm2].w,
            &li[4]);
    ttMakeTIM2Env(titleRc[Rom_titlerom_tim_gmenubkb_tm2].w, &env01);
    env01.info.tex01e1.TFX = 0;
    env01.info.tex01.TFX = 0;
    prims += ttPutKSprite(shadeOTP, &bg01r, 0, -bg01r.ySize / 2, PRIO_TITLE_BG2, &env01);
    ttAdd2OTZ(shadeOTZP, PRIO_TITLE_BG2, prims);
}

/*
================
modeSelect

Title and menu, until gs says what to play.
================
*/
void modeSelect(GameStatus *gs)
{
    static SPRITEu tutoPkt[3];
    int decideFlag;
    int optionFlag;
    int status;
    int stTime;
    int i;    // unused in the original as well
    int cx;
    int cy;
    int dx;
    int dy;    // unused in the original as well
    int sel;
    int clock;
    int selAlpha;
    ttTIM2_ENV env00;
    ttTIM2_ENV env01;
    ttTIM2_ENV env02;
    ttTIM2_ENV env03;
    ttTIM2_ENV env04;
    ttTIM2_ENV env05;
    ttTIM2_ENV env06;    // unused in the original as well
    ttTIM2_ENV env07;
    ttTIM2_ENV env08;    // unused in the original as well
    ttTIM2_ENV env09;    // unused in the original as well
    ttTIM2_ENV env10;    // unused in the original as well
    ttTIM2_ENV env11;    // unused in the original as well
    ttKMONOPLANE bgmono;
    ttKSPRITE spr00;
    ttKSPRITE bg01l;
    ttKSPRITE bg01r;
    ttKSPRITE panel[5];
    ttKSPRITE gm05a;
    ttKSPRITE gm05b;
    ttKSPRITE panSub[2];
    SPRITEu font06a[10];
    SPRITEu font06b[10];
    SPRITEu font06c[10];
    SPRITEu font06d[10];
    SEMI_TRANS_ENV semi_env00;
    int panelCol[6];    // unused in the original as well
    PLURAL plural[6];    // unused in the original as well
    sceGsLoadImage li[24];

    decideFlag = 0;
    optionFlag = 0;
    status = 1;
    stTime = 0;

    sel = 0;
    clock = 0;

    loadTitle2();

    ttDelayTask(1);
    if (gameStatus.gameExitFg == 0) {
        StartAttract();
    }
    gameStatus.gameExitFg = 0;

    do {
        titleL();
        ttDelayTask(1);
    } while (attractFlag == 1);

    transDelayFunc = titleL;
    startBgm(BGM_SELECT2);
    transDelayFunc = nowLoading;

    dispTitle0();

    if (playStartFg != 1) {
        stopBgm(BGM_SELECT2);

        freeTitle2();
    } else {
        dispTitle1();

        spr00.xSize = 8000;
        spr00.ySize = 4736;
        spr00.v0 = 0;
        spr00.u0 = 0;
        spr00.u1 = 8000;
        spr00.v1 = 4736;
        spr00.prim = 0;
        spr00.alpha = 32;

        bg01l.xSize = 6400;
        bg01l.ySize = 10240;
        bg01l.u0 = 0;
        bg01l.v0 = 0;
        bg01l.u1 = 6400;
        bg01l.v1 = 10240;
        bg01l.alpha = 128;
        bg01l.prim = 64;
        bg01r = bg01l;

        panel[0].xSize = 6528;
        panel[0].ySize = 1280;
        panel[0].u0 = 0;
        panel[0].v0 = 0;
        panel[0].u1 = 6528;
        panel[0].v1 = 1280;
        panel[0].alpha = 128;
        panel[0].prim = 64;

        panel[1].xSize = 5760;
        panel[1].ySize = 1024;
        panel[1].u0 = 0;
        panel[1].v0 = 0;
        panel[1].u1 = 5760;
        panel[1].v1 = 1024;
        panel[1].alpha = 128;
        panel[1].prim = 64;
        panel[2] = panel[1];
        panel[3] = panel[2];

        panel[4].xSize = 4352;
        panel[4].ySize = 1024;
        panel[4].u0 = 0;
        panel[4].v0 = 0;
        panel[4].u1 = 4352;
        panel[4].v1 = 1024;
        panel[4].alpha = 128;
        panel[4].prim = 64;

        panSub[0].xSize = 768;
        panSub[0].ySize = 896;
        panSub[0].u0 = 0;
        panSub[0].v0 = 0;
        panSub[0].u1 = 768;
        panSub[0].v1 = 896;
        panSub[0].alpha = 128;
        panSub[0].prim = 64;
        panSub[1] = panSub[0];

        gm05a.xSize = 2560;
        gm05a.ySize = 640;
        gm05a.u0 = 0;
        gm05a.v0 = 0;
        gm05a.u1 = 2560;
        gm05a.v1 = 640;
        gm05a.alpha = 128;
        gm05a.prim = 64;

        gm05b.xSize = 2560;
        gm05b.ySize = 640;
        gm05b.u0 = 0;
        gm05b.v0 = 640;
        gm05b.u1 = 2560;
        gm05b.v1 = 1280;
        gm05b.alpha = 128;
        gm05b.prim = 64;

        optBgmStartFlag = 0;

        bubAlpha = 0;

        while (1) {
            int prims;
            int qsel;
            long padj;

            qsel = sel;
            padj = inkeyP[0]->just;

            setDefaultEnv(mainOTP);
            setDefaultEnv(shadeOTP);
            ttAdd2OTZ(shadeOTZP, PRIO_TITLE_BG, 1);

            if (clock && decideFlag == 0 && bubAlpha <= 0) {
                if (PADdetermine & padj) {
                    if (controller[1].connectStatus && sel == 2) {
                        SE_ON(SE_PAUSE);
                        decideFlag = 0;
                    } else {
                        SE_ON(SE_DETERMINE);
                        decideFlag = 1;
                    }
                } else {
                    if ((padj & 0x1000) && sel) {
                        sel--;
                    } else {
                        // nothing under this test in the release
                    }
                    if ((padj & 0x4000) && sel != 3) {
                        sel++;
                    } else {
                        // nothing under this test in the release
                    }
                }
            }

            if (sel != qsel) {
                SE_ON(SE_CURSOR);
            }

            dispSeacretFactor(0);

            ttPutMonoSprite(mainOTP, &bgmono, 0x80FFFFFF, -320, -256, PRIO_TITLE_BG, 640, 512, 0);

            prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_titlea00_tm2,
                    titleRc[Rom_titlerom_tim_titlea00_tm2].w, li);
            ttMakeTIM2Env(titleRc[Rom_titlerom_tim_titlea00_tm2].w, &env00);
            env00.info.tex01e1.TFX = 0;
            env00.info.tex01.TFX = 0;
            prims += setSemiTrans(shadeOTP, &semi_env00, SEMI_CROSS);
            prims += ttPutKSprite(shadeOTP, &spr00, -(spr00.xSize / 2), -1152 - spr00.ySize / 2, PRIO_TITLE,
                    &env00);
            ttAdd2OTZ(shadeOTZP, PRIO_TITLE, prims);

            prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_gmenubka_tm2,
                    titleRc[Rom_titlerom_tim_gmenubka_tm2].w, &li[2]);
            ttMakeTIM2Env(titleRc[Rom_titlerom_tim_gmenubka_tm2].w, &env01);
            env01.info.tex01e1.TFX = 0;
            env01.info.tex01.TFX = 0;
            prims += ttPutKSprite(shadeOTP, &bg01l, -bg01l.xSize, -bg01l.ySize / 2, PRIO_TITLE_BG2, &env01);
            ttAdd2OTZ(shadeOTZP, PRIO_TITLE_BG2, prims);

            prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_gmenubkb_tm2,
                    titleRc[Rom_titlerom_tim_gmenubkb_tm2].w, &li[4]);
            ttMakeTIM2Env(titleRc[Rom_titlerom_tim_gmenubkb_tm2].w, &env01);
            env01.info.tex01e1.TFX = 0;
            env01.info.tex01.TFX = 0;
            prims += ttPutKSprite(shadeOTP, &bg01r, 0, -bg01r.ySize / 2, PRIO_TITLE_BG2, &env01);
            ttAdd2OTZ(shadeOTZP, PRIO_TITLE_BG2, prims);

            prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_gmenupn0_tm2,
                    titleRc[Rom_titlerom_tim_gmenupn0_tm2].w, &li[6]);
            ttMakeTIM2Env(titleRc[Rom_titlerom_tim_gmenupn0_tm2].w, &env02);
            env02.info.tex01e1.TFX = 0;
            env02.info.tex01.TFX = 0;
            prims += ttPutKSprite(shadeOTP, panel, -(panel[0].xSize / 2), -2560 - panel[0].ySize / 2,
                    PRIO_TITLE_PANEL1, &env02);
            ttAdd2OTZ(shadeOTZP, PRIO_TITLE_PANEL1, prims);

            prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_gmenupn1_tm2,
                    titleRc[Rom_titlerom_tim_gmenupn1_tm2].w, &li[8]);
            ttMakeTIM2Env(titleRc[Rom_titlerom_tim_gmenupn1_tm2].w, &env03);
            env03.info.tex01e1.TFX = 0;
            env03.info.tex01.TFX = 0;
            prims += ttPutKSprite(shadeOTP, &panel[1], -96 - panel[1].xSize / 2,
                    -1152 - panel[1].ySize / 2, PRIO_TITLE_PANEL2, &env03);
            prims += ttPutKSprite(shadeOTP, &panel[2], -96 - panel[2].xSize / 2,
                    -128 - panel[2].ySize / 2, PRIO_TITLE_PANEL2, &env03);
            prims += ttPutKSprite(shadeOTP, &panel[3], -96 - panel[3].xSize / 2,
                    896 - panel[3].ySize / 2, PRIO_TITLE_PANEL2, &env03);

            prims += transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_gmenupn2_tm2,
                    titleRc[Rom_titlerom_tim_gmenupn2_tm2].w, &li[10]);
            ttMakeTIM2Env(titleRc[Rom_titlerom_tim_gmenupn2_tm2].w, &env04);
            env04.info.tex01e1.TFX = 0;
            env04.info.tex01.TFX = 0;
            prims += ttPutKSprite(shadeOTP, &panel[4], -96 - panel[4].xSize / 2,
                    1920 - panel[4].ySize / 2, PRIO_TITLE_PANEL2, &env04);
            ttAdd2OTZ(shadeOTZP, PRIO_TITLE_PANEL2, prims);

            prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_gamemenu_tm2,
                    titleRc[Rom_titlerom_tim_gamemenu_tm2].w, &li[12]);
            ttMakeTIM2Env(titleRc[Rom_titlerom_tim_gamemenu_tm2].w, &env05);
            env05.info.tex01e1.TFX = 0;
            env05.info.tex01.TFX = 0;
            prims += ttPutKSprite(shadeOTP, &gm05a, -1440 - gm05a.xSize / 2,
                    -2560 - gm05a.ySize / 2, PRIO_TITLE_SEL, &env05);
            prims += ttPutKSprite(shadeOTP, &gm05b, 1376 - gm05b.xSize / 2, -2560 - gm05b.ySize / 2,
                    PRIO_TITLE_SEL, &env05);
            ttAdd2OTZ(shadeOTZP, PRIO_TITLE_SEL, prims);

            SetTexture(shadeOTP, cmTexEnv, PRIO_TITLE_SEL, 0);

            selAlpha = stTime % 64 < 32 ? 128 - stTime % 32 * 2 : (stTime - 32) % 32 * 2 + 64;

            PrintFont32(shadeOTP, font06a, "1P PUZZLE", 2816, 2592, 9, sel == 0 ? selAlpha : 32);

            PrintFont32(shadeOTP, font06b, "CPU BATTLE", 2496, 3616, 9, sel == 1 ? selAlpha : 32);

            PrintFont32(shadeOTP, font06c, "2P BATTLE", 2816, 4640, 9, sel == 2 ? selAlpha : 32);

            PrintFont32(shadeOTP, font06d, "OPTION", 3584, 5664, 9, sel == 3 ? selAlpha : 32);

            switch (sel) {
            case 0:
                cx = 3008;
                cy = -1216;
                break;
            case 1:
                cx = 3008;
                cy = -192;
                break;
            case 2:
                cx = 3008;
                cy = 832;
                break;
            case 3:
                cx = 2304;
                cy = 1856;
                break;
            }
            if (stTime % 32 < 16) {
                dx = (stTime % 16) << 4;
            } else {
                dx = (16 - stTime % 16) << 4;
            }
            prims = transTitleTex(shadeOTP, titleRc, Rom_titlerom_tim_gmenupn3_tm2,
                    titleRc[Rom_titlerom_tim_gmenupn3_tm2].w, &li[16]);
            ttMakeTIM2Env(titleRc[Rom_titlerom_tim_gmenupn3_tm2].w, &env07);
            env07.info.tex01e1.TFX = 0;
            env07.info.tex01.TFX = 0;
            prims += ttPutKSprite(shadeOTP, panSub, -cx - 96 - dx - panSub[0].xSize / 2,
                    cy - panSub[0].ySize / 2, PRIO_TITLE_PANEL1, &env07);
            prims += ttPutKSprite(shadeOTP, &panSub[1], cx - 96 + dx - panSub[1].xSize / 2,
                    cy - panSub[1].ySize / 2, PRIO_TITLE_PANEL1, &env07);
            ttAdd2OTZ(shadeOTZP, PRIO_TITLE_PANEL1, prims);

            DispPadTutorial(shadeOTP, tutoPkt, 2, 392, 2880, 10, 10, 128);

            ttDelayTask(1);
            clock++;
            stTime++;

            if (decideFlag == 1) {
                switch (sel) {
                case 0:
                    gs->mode = HITORI_DE_PUZZLE;
                    break;
                case 1:
                    gs->mode = CPU_TAISEN;
                    break;
                case 2:
                    gs->mode = FUTARI_DE_TAISEN;
                    break;
                case 3:
                    optionFlag = 1;
                    break;
                }
                if (sel != 3) {
                    stopBgm(BGM_SELECT2);

                    StartSelect(1);
                } else {
                    startOpt();
                    optionFlag = 1;
                    decideFlag = 1;
                }
            }

            if (decideFlag > 0) {
                if (++decideFlag > 2) {
                    decideFlag = 2;
                }

                if (optionFlag) {
                    if (optStatus == 1) {
                        while (1) {
                            if (optStatus == 3) {
                                break;
                            }
                            ttDelayTask(1);
                        }
                    }
                    optionFlag++;
                    if (optStatus == 4) {
                        decideFlag = optionFlag = 0;
                    }
                } else if (selectStatus) {
                    while (selectStatus < 0) {
                        ttDelayTask(1);
                    }

                    if (selectStatus == 1) {
                        while (nextLoadStatus) {
                            ttDelayTask(1);
                        }
                        break;
                    }

                    while (selectStatus == 0) {
                        ttDelayTask(1);
                    }
                    optBgmStartFlag = 1;
                    ttStartTask(TGROUP, optBgmStartTask, 7, 8192, TPRIO);

                    decideFlag = 0;
                }
            }

            if (optBgmStartFlag) {
                clock = 0;
            }
        }
        freeTitle2();
        ttDelayTask(1);
        se_off(0, -1);

        gs->bgType = 0;
        gs->ballSet = 0;

        play();
    }
}
