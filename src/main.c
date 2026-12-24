// main.c -- start of the program and its main loop

#include "common.h"

static int vsyncCallBackSignalSema(int param);

int activePlural[2];
PLURAL *plural;
int activeSemi[2];
SEMI_TRANS_ENV *semi;
SOUND_TYPE sound[27];
ttOT *mainOTP;
ttOT *shadeOTP;
static ttOT mainOT;
static ttOT shadeOT;
static u_long128 mainOTBuffer[2][2048];
static u_long128 shadeOTBuffer[3][2048];
ttOTZ *shadeOTZP;
static ttOTZ shadeOTZ;
static u_int shadeOTZBuffer[2][2048];
int frameNo;
SEQ_CONTROL sequence[15];
int requestInitKrand;
int requestInitKrandSeed;
unsigned int commonSoundAllocP;
PLURAL commonPlural[2][128];
SEMI_TRANS_ENV commonSemi[2][128];
static int mainSema;
static int mainFlg;
static int CSRField;

/*
================
main

Starts the I/O processor, its modules and the libraries, then runs the tasks once for each picture.
================
*/
int main(void)
{
    struct SemaParam sema;

    gameStatus.pauseEnable = 0;

    sceSifInitRpc(0);
    sceCdInit(0);
    sceCdMmode(1);

    while (!sceSifRebootIop("cdrom0:\\IOP\\IOPRP202.IMG;1")) {
    }
    while (!sceSifSyncIop()) {
    }
    sceSifInitRpc(0);
    sceCdInit(0);
    sceCdMmode(1);

    sceFsReset();

    sceSifInitRpc(0);
    sceSifInitIopHeap();

    while (sceSifLoadModule("cdrom0:\\IOP\\SIO2MAN.IRX;1", 0, NULL) < 0) {
    }
    while (sceSifLoadModule("cdrom0:\\IOP\\PADMAN.IRX;1", 0, NULL) < 0) {
    }
    while (sceSifLoadModule("cdrom0:\\IOP\\RSPU2DRV.IRX;1", 0, NULL) < 0) {
    }
    while (sceSifLoadModule("cdrom0:\\IOP\\MCMAN.IRX;1", 0, NULL) < 0) {
    }
    while (sceSifLoadModule("cdrom0:\\IOP\\MCSERV.IRX;1", 0, NULL) < 0) {
    }
    initKrand(-27080);

    *T0_MODE = 0x83;

    ttInitDevice();

    ttInitDispMode();
    changeResolution(HI_RESO);

    ttInitHeap();

    mainOTP = &mainOT;
    ttInitOT(&mainOT, mainOTBuffer[0], 2048);
    shadeOTP = &shadeOT;
    ttInitOT(&shadeOT, shadeOTBuffer[0], 2048);
    shadeOTZP = &shadeOTZ;
    ttInitOTZ(&shadeOTZ, shadeOTZBuffer[0], 2048);

    dmaVif->chcr.TTE = 1;

    ttInitPad(2);
    initPadmap();
    initServePad();

    ttMCardInit(0);

    ttInitTask();

    ttStartTask(0, dummyTask, 0, 4096, 0);

    ttTaskDebugFlag = 14;

    initBasicEnv();

    se_start();

    se_reverb_kind(0, 6, 0, 0);
    se_reverb_kind(1, 6, 0, 0);
    se_reverb_depth(0, 0x7FFF, 0x7FFF);
    se_reverb_depth(1, 0x7FFF, 0x7FFF);
    se_vol(0, 0x3FFF, 0x3FFF);
    se_vol(1, 0x3FFF, 0x3FFF);

    while (!sceGsSyncV(0)) {
    }
    plural = commonPlural[frame & 1];
    activePlural[frame & 1] = 0;
    semi = commonSemi[frame & 1];
    activeSemi[frame & 1] = 0;

    requestInitKrand = 0;

    initRomread();
    sema.initCount = 0;
    sema.maxCount = 1;
    mainSema = CreateSema(&sema);
    sceGsSyncVCallback(vsyncCallBackSignalSema);
    mainFlg = 0;

    gameStatus.secretCharFg = 0;
    gameStatus.inContinue = 0;
    gameStatus.isExtraChain = 0;
    gameStatus.umode = UM_NORMAL;

    setDefaultGameConfig(&gameConfig);
    affectGameConfig(&gameConfig);

    while (1) {
        FB_CENTER_X = gameConfig.screenOffsetX + 2048;
        FB_CENTER_Y = gameConfig.screenOffsetY + 2048;

        setPadmap(0);

        if (requestInitKrand) {
            initKrand(requestInitKrandSeed);
        }
        requestInitKrand = 0;

        plural = commonPlural[frame & 1];
        activePlural[frame & 1] = 0;
        semi = commonSemi[frame & 1];
        activeSemi[frame & 1] = 0;

        initSeOnTbl();
        initAscii();

        if (stat_disp_sw) {
            useFont(&normal_font);
            color(pFont->cols[COL_WHITE]);
            if ((frame & 0x1F) < 20) {
                LOCATE(39, 0);
                pstr("*");
            }
        }
        servePad();
        ttReadPad();

        ttControlTask();

        ttSendOT_VIF1(mainOTP, 1);
        ttSwapOT(mainOTP);

        ttSortOTbyOTZ(shadeOTP, shadeOTZP);
        ttSwapOTZ(shadeOTZP);

        shadeOTP->otTopP = &shadeOTP->ot[shadeOTP->otSize * 2];
        ttSendOT_VIF1(shadeOTP, 1);
        ttSwapOT(shadeOTP);

        mainFlg = 1;
        WaitSema(mainSema);
        mainFlg = 0;

        ttSwapDB(CSRField);
        frameNo = (frame + 1) & 1;

        rand();
    }
}

/*
================
ttMesBroken

Called by the task system when a task wrote behind its stack.
================
*/
void ttMesBroken(void)
{
    printf("**********************\n");
    printf("  TASK MEMORY BROKEN\n");
    printf("  NUMBER = %d\n", ttRunningNum);
    printf("**********************\n");
}

/*
================
ttMesMemShortage

Called by the task system when there is no memory for a task's stack.
================
*/
void ttMesMemShortage(int size)
{
    printf("*****************\n");
    printf("  OUT OF MEMORY\n");
    printf("  NUMBER = %d\n", ttRunningNum);
    printf("  SIZE = %d\n", size);
    printf("*****************\n");
}

/*
================
vsyncCallBackSignalSema

Runs in the interrupt at the start of a picture: wakes the main loop and notes which field comes next.
================
*/
static int vsyncCallBackSignalSema(int param)
{
    if (mainFlg == 1) {
        CSRField = ((*GS_CSR & 0x2000) >> 13) ^ 1;

        iSignalSema(mainSema);
    }
    return 0;
}
