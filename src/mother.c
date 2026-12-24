// mother.c -- the task above all others: start, pause, and the test menu of the developers

#include "common.h"
#include "const.h"

// The original's own names, from the debug info
enum {
    PAUSE_BY_TRIGGER, PAUSE_BY_DISCON
};

static int filechop(char *fn, char *dp, int dpsize);

int stat_disp_sw = 0;
int shade_disp_sw = 0;
int ascii_ready = 0;
const GameConfig defaultGameConfig = {
    { { { 0 } } }, { { { 0 } } },
    {
        {
            { 0, { 89, 85, 77 }, 2 },
            { 0, { 69, 89, 65 }, 0 },
            { 0, { 66, 79, 85 }, 8 },
            { 0, { 84, 79, 75 }, 3 },
            { 0, { 65, 73, 68 }, 5 }
        },
        {
            { 0, { 89, 85, 77 }, 2 },
            { 0, { 69, 89, 65 }, 0 },
            { 0, { 66, 79, 85 }, 8 },
            { 0, { 84, 79, 75 }, 3 },
            { 0, { 65, 73, 68 }, 5 }
        }
    },
    {
        {
            { 0, { 89, 85, 77 }, 2 },
            { 0, { 69, 89, 65 }, 0 },
            { 0, { 66, 79, 85 }, 8 },
            { 0, { 84, 79, 75 }, 3 },
            { 0, { 65, 73, 68 }, 5 }
        },
        {
            { 0, { 89, 85, 77 }, 2 },
            { 0, { 69, 89, 65 }, 0 },
            { 0, { 66, 79, 85 }, 8 },
            { 0, { 84, 79, 75 }, 3 },
            { 0, { 65, 73, 68 }, 5 }
        }
    },
    {
        {
            { 0, { 89, 85, 77 }, 2 },
            { 0, { 69, 89, 65 }, 0 },
            { 0, { 66, 79, 85 }, 8 },
            { 0, { 84, 79, 75 }, 3 },
            { 0, { 65, 73, 68 }, 5 }
        },
        {
            { 0, { 89, 85, 77 }, 2 },
            { 0, { 69, 89, 65 }, 0 },
            { 0, { 66, 79, 85 }, 8 },
            { 0, { 84, 79, 75 }, 3 },
            { 0, { 65, 73, 68 }, 5 }
        }
    },
    {
        {
            { 0, { 89, 85, 77 }, 2 },
            { 0, { 69, 89, 65 }, 0 },
            { 0, { 66, 79, 85 }, 8 },
            { 0, { 84, 79, 75 }, 3 },
            { 0, { 65, 73, 68 }, 5 }
        },
        {
            { 0, { 89, 85, 77 }, 2 },
            { 0, { 69, 89, 65 }, 0 },
            { 0, { 66, 79, 85 }, 8 },
            { 0, { 84, 79, 75 }, 3 },
            { 0, { 65, 73, 68 }, 5 }
        }
    },
    2, 1, {
        { 15, 13, 2, 3, 12, 14, 6 },
        { 15, 13, 2, 3, 12, 14, 6 }
    }, { 1, 1 }, 0, 192, 192,
    192, 0, 0, 0, GL_NORMAL
};
static const FONTMAP fontMap[] = {
    { 0, 0, 8, 8, 16, 16 },
    { 8, 0, 8, 8, 16, 16 },
    { 16, 0, 8, 8, 16, 16 },
    { 24, 0, 8, 8, 16, 16 },
    { 32, 0, 8, 8, 16, 16 },
    { 40, 0, 8, 8, 16, 16 },
    { 48, 0, 8, 8, 16, 16 },
    { 56, 0, 8, 8, 16, 16 },
    { 0, 8, 8, 8, 16, 16 },
    { 8, 8, 8, 8, 16, 16 },
    { 16, 8, 8, 8, 16, 16 },
    { 24, 8, 8, 8, 16, 16 },
    { 32, 8, 8, 8, 16, 16 },
    { 40, 8, 8, 8, 16, 16 },
    { 48, 8, 8, 8, 16, 16 },
    { 56, 8, 8, 8, 16, 16 },
    { 0, 16, 8, 8, 16, 16 },
    { 8, 16, 8, 8, 16, 16 },
    { 16, 16, 8, 8, 16, 16 },
    { 24, 16, 8, 8, 16, 16 },
    { 32, 16, 8, 8, 16, 16 },
    { 40, 16, 8, 8, 16, 16 },
    { 48, 16, 8, 8, 16, 16 },
    { 56, 16, 8, 8, 16, 16 },
    { 0, 24, 8, 8, 16, 16 },
    { 8, 24, 8, 8, 16, 16 },
    { 16, 24, 8, 8, 16, 16 },
    { 24, 24, 8, 8, 16, 16 },
    { 32, 24, 8, 8, 16, 16 },
    { 40, 24, 8, 8, 16, 16 },
    { 48, 24, 8, 8, 16, 16 },
    { 56, 24, 8, 8, 16, 16 },
    { 0, 32, 8, 8, 16, 16 },
    { 8, 32, 8, 8, 16, 16 },
    { 16, 32, 8, 8, 16, 16 },
    { 24, 32, 8, 8, 16, 16 },
    { 32, 32, 8, 8, 16, 16 },
    { 40, 32, 8, 8, 16, 16 },
    { 48, 32, 8, 8, 16, 16 },
    { 56, 32, 8, 8, 16, 16 },
    { 0, 40, 8, 8, 16, 16 },
    { 8, 40, 8, 8, 16, 16 },
    { 16, 40, 8, 8, 16, 16 },
    { 24, 40, 8, 8, 16, 16 },
    { 32, 40, 8, 8, 16, 16 },
    { 40, 40, 8, 8, 16, 16 },
    { 48, 40, 8, 8, 16, 16 },
    { 56, 40, 8, 8, 16, 16 },
    { 0, 48, 8, 8, 16, 16 },
    { 8, 48, 8, 8, 16, 16 },
    { 16, 48, 8, 8, 16, 16 },
    { 24, 48, 8, 8, 16, 16 },
    { 32, 48, 8, 8, 16, 16 },
    { 40, 48, 8, 8, 16, 16 },
    { 48, 48, 8, 8, 16, 16 },
    { 56, 48, 8, 8, 16, 16 },
    { 0, 56, 8, 8, 16, 16 },
    { 8, 56, 8, 8, 16, 16 },
    { 16, 56, 8, 8, 16, 16 },
    { 24, 56, 8, 8, 16, 16 },
    { 32, 56, 8, 8, 16, 16 },
    { 40, 56, 8, 8, 16, 16 },
    { 48, 56, 8, 8, 16, 16 },
    { 56, 56, 8, 8, 16, 16 },
    { 0, 64, 8, 8, 16, 16 },
    { 8, 64, 8, 8, 16, 16 },
    { 16, 64, 8, 8, 16, 16 },
    { 24, 64, 8, 8, 16, 16 },
    { 32, 64, 8, 8, 16, 16 },
    { 40, 64, 8, 8, 16, 16 },
    { 48, 64, 8, 8, 16, 16 },
    { 56, 64, 8, 8, 16, 16 },
    { 0, 72, 8, 8, 16, 16 },
    { 8, 72, 8, 8, 16, 16 },
    { 16, 72, 8, 8, 16, 16 },
    { 24, 72, 8, 8, 16, 16 },
    { 32, 72, 8, 8, 16, 16 },
    { 40, 72, 8, 8, 16, 16 },
    { 48, 72, 8, 8, 16, 16 },
    { 56, 72, 8, 8, 16, 16 },
    { 0, 80, 8, 8, 16, 16 },
    { 8, 80, 8, 8, 16, 16 },
    { 16, 80, 8, 8, 16, 16 },
    { 24, 80, 8, 8, 16, 16 },
    { 32, 80, 8, 8, 16, 16 },
    { 40, 80, 8, 8, 16, 16 },
    { 48, 80, 8, 8, 16, 16 },
    { 56, 80, 8, 8, 16, 16 },
    { 0, 88, 8, 8, 16, 16 },
    { 8, 88, 8, 8, 16, 16 },
    { 16, 88, 8, 8, 16, 16 },
    { 24, 88, 8, 8, 16, 16 },
    { 32, 88, 8, 8, 16, 16 },
    { 40, 88, 8, 8, 16, 16 },
    { 48, 88, 8, 8, 16, 16 },
    { 56, 88, 8, 8, 16, 16 }
};
static const unsigned char fontCols[] = { 1, 1, 2, 3, 4, 5, 6, 7 };
FONTMAP gameFontMap[] = {
    { 127, 127, 1, 1, 16, 24 },
    { 88, 96, 9, 24, 9, 24 },
    { 88, 96, 8, 24, 8, 24 },
    { 88, 96, 8, 24, 8, 24 },
    { 88, 96, 8, 24, 8, 24 },
    { 0, 120, 16, 24, 16, 24 },
    { 32, 120, 16, 24, 16, 24 },
    { 88, 96, 8, 24, 8, 24 },
    { 64, 120, 12, 24, 12, 24 },
    { 80, 120, 12, 24, 12, 24 },
    { 88, 96, 8, 24, 8, 24 },
    { 88, 96, 8, 24, 8, 24 },
    { 88, 96, 8, 24, 8, 24 },
    { 48, 120, 16, 24, 16, 24 },
    { 120, 96, 8, 24, 8, 24 },
    { 88, 96, 8, 24, 8, 24 },
    { 16, 24, 16, 24, 16, 24 },
    { 1, 0, 13, 24, 12, 24 },
    { 16, 0, 16, 24, 16, 24 },
    { 32, 0, 16, 24, 16, 24 },
    { 48, 0, 16, 24, 16, 24 },
    { 64, 0, 16, 24, 16, 24 },
    { 80, 0, 16, 24, 16, 24 },
    { 96, 0, 16, 24, 16, 24 },
    { 112, 0, 16, 24, 16, 24 },
    { 0, 24, 16, 24, 16, 24 },
    { 88, 96, 16, 24, 16, 24 },
    { 88, 96, 8, 24, 8, 24 },
    { 88, 96, 8, 24, 8, 24 },
    { 88, 96, 8, 24, 8, 24 },
    { 88, 96, 8, 24, 8, 24 },
    { 72, 96, 16, 24, 16, 24 },
    { 16, 120, 16, 24, 16, 24 },
    { 32, 24, 16, 24, 16, 24 },
    { 48, 24, 16, 24, 16, 24 },
    { 64, 24, 16, 24, 16, 24 },
    { 80, 24, 16, 24, 16, 24 },
    { 96, 24, 16, 24, 16, 24 },
    { 112, 24, 16, 24, 16, 24 },
    { 0, 48, 16, 24, 16, 24 },
    { 16, 48, 16, 24, 16, 24 },
    { 104, 96, 9, 24, 8, 24 },
    { 40, 48, 16, 24, 16, 24 },
    { 56, 48, 16, 24, 16, 24 },
    { 72, 48, 16, 24, 16, 24 },
    { 88, 48, 20, 24, 20, 24 },
    { 112, 48, 16, 24, 16, 24 },
    { 0, 72, 16, 24, 16, 24 },
    { 16, 72, 16, 24, 16, 24 },
    { 32, 72, 16, 24, 16, 24 },
    { 48, 72, 16, 24, 16, 24 },
    { 64, 72, 16, 24, 16, 24 },
    { 80, 72, 16, 24, 16, 24 },
    { 96, 72, 16, 24, 16, 24 },
    { 112, 72, 16, 24, 16, 24 },
    { 0, 96, 20, 24, 20, 24 },
    { 24, 96, 16, 24, 16, 24 },
    { 40, 96, 16, 24, 16, 24 },
    { 56, 96, 16, 24, 16, 24 },
    { 88, 96, 8, 24, 8, 24 },
    { 88, 96, 8, 24, 8, 24 },
    { 88, 96, 8, 24, 8, 24 },
    { 88, 96, 8, 24, 8, 24 },
    { 88, 96, 8, 24, 8, 24 },
    { 88, 96, 8, 24, 8, 24 },
    { 32, 24, 16, 24, 16, 24 },
    { 48, 24, 16, 24, 16, 24 },
    { 64, 24, 16, 24, 16, 24 },
    { 80, 24, 16, 24, 16, 24 },
    { 96, 24, 16, 24, 16, 24 },
    { 112, 24, 16, 24, 16, 24 },
    { 0, 48, 16, 24, 16, 24 },
    { 16, 48, 16, 24, 16, 24 },
    { 104, 96, 9, 24, 8, 24 },
    { 40, 48, 16, 24, 16, 24 },
    { 56, 48, 16, 24, 16, 24 },
    { 72, 48, 16, 24, 16, 24 },
    { 88, 48, 20, 24, 20, 24 },
    { 112, 48, 16, 24, 16, 24 },
    { 0, 72, 16, 24, 16, 24 },
    { 16, 72, 16, 24, 16, 24 },
    { 32, 72, 16, 24, 16, 24 },
    { 48, 72, 16, 24, 16, 24 },
    { 64, 72, 16, 24, 16, 24 },
    { 80, 72, 16, 24, 16, 24 },
    { 96, 72, 16, 24, 16, 24 },
    { 112, 72, 16, 24, 16, 24 },
    { 0, 96, 20, 24, 20, 24 },
    { 24, 96, 16, 24, 16, 24 },
    { 40, 96, 16, 24, 16, 24 },
    { 56, 96, 16, 24, 16, 24 },
    { 88, 96, 8, 24, 8, 24 },
    { 88, 96, 8, 24, 8, 24 },
    { 88, 96, 8, 24, 8, 24 },
    { 88, 96, 8, 24, 8, 24 },
    { 88, 96, 8, 24, 8, 24 }
};
static const unsigned char gameFontCols[] = { 1, 1, 5, 2, 1, 4, 6, 7, 8 };
static const unsigned int fontColor[] = {
    0, 0x80F0F7F0, 0x80808780, 0x801E0F14, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0,
    0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0, 0x8000FF00, 0x80008000, 0x801E0F14,
    0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0,
    0x80F047A0, 0x80F047A0, 0x80F047A0, 0, 0x800000FF, 0x80000080, 0x801E0F14, 0x80F047A0, 0x80F047A0, 0x80F047A0,
    0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0,
    0x80FF0000, 0x80800000, 0x801E0F14, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0,
    0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0, 0x8000FFFF, 0x80008080, 0x801E0F14,
    0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0,
    0x80F047A0, 0x80F047A0, 0x80F047A0, 0, 0x80FFFF00, 0x80808000, 0x801E0F14, 0x80F047A0, 0x80F047A0, 0x80F047A0,
    0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0,
    0x80FF00FF, 0x80800080, 0x801E0F14, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0,
    0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0, 0x80F047A0
};
unsigned int commonBasePointer;
unsigned int basePointer;
FONT normal_font;
FONT game_font;
GameConfig gameConfig;
unsigned long cbp0;
static char c[256];
RomCtrl *baseRc;
int pauseTask2_fg;
int retrigger_fg;
int waittrigger_fg;
int pauseRelease_fg;
int pauseByDisconnect;
int inPause;
int inPause2;
int pauseCause;
int pauseID;
long padj0[2];
u_long128 pauseBuffer[1][35840];
ttKMONOPLANE pauseBg[2];
char fcData[2048][128];
PLURAL plu[2];
SeqCtrl STctrl;
char bcData[512][128];
ttKSPRITE dstSpr;
ttTIM2_ENV dstEnv;
SEMI_TRANS_ENV dstSEnv;
PBDS _pbds;

/*
================
dummyTask
================
*/
void dummyTask(void)
{
    ttStartTask(TGROUP_MOTHER, motherTask, 0, 0x20000, TPRIO_MOTHER);

    while (1) {
        ttDelayTask(1);
    }
}

/*
================
motherTask

Loads what stays in memory, then starts the task of the game.
================
*/
void motherTask(void)
{
    int i;    // unused in the original as well
    void (*func)();

    transDelayFunc = NULL;

    commonBasePointer = 5760;
    cbp0 = 5760;

    initRomCtrl(RF_rxrom, &baseRc);
    loadRomFile(RF_rxrom, &commonBasePointer, baseRc);
    freeRomFile(RF_rxrom);

    ttStartTask(TGROUP_SYS, nowLoadingTask, 0, 4096, TPRIO_SYS);
    ttDelayTask(1);

    initFont(&commonBasePointer, &normal_font, baseRc[Rom_rxrom_tim_ascii3_tm2].w, fontMap, fontCols, 32, 127, 0, 0, 16,
            16, PRIO_DEBUGFONT);

    initFont(&commonBasePointer, &game_font, baseRc[Rom_rxrom_tim_font_tm2].w, gameFontMap, gameFontCols, 32, 127, 0, 0,
            16, 24, PRIO_INFO);

    useFont(&normal_font);

    ascii_ready = 1;
    {
        int i;
        RomCtrl *rc;

        initRomCtrl(RF_sndcom, &rc);
        loadRomFile(RF_sndcom, NULL, rc);

        sound_alloc_p = 0x100000;
        for (i = 0; i < 20; i++) {
            se_malloc(i, &sound[i], sound_access, rc);
        }

        sound_alloc_p = 24576;
        commonSoundAllocP = 24576;
    }

    initActuatorTask();
    ttStartTask(TGROUP_SYS, actuatorTask, 0, 4096, TPRIO_SYS);

    autoLoad();

    dispLegal();
    dispAccLogo();
    initEffect();
    loadEffectRom(0, &commonBasePointer);
    basePointer = commonBasePointer;

    FlushCache(0);

    ttStartTask(TGROUP_SYS, pauseByDisconnectTask, 0, 4096, TPRIO_PAUSE);
    ttStartTask(TGROUP_SYS, pauseTask, 0, 4096, TPRIO_PAUSE);
    ttStartTask(TGROUP_SYS, pauseTask2, 0, 4096, TPRIO_PAUSE2);

    transDelayFunc = nowLoading;

    InitSelTexture();
    InitNextTexture();
    initTitleFont(&commonBasePointer);

    initPlayerRomCtrl((int *) &commonBasePointer);

    ttStartTask(TGROUP_SYS, resolutionTask, 0, 4096, TPRIO_SYS);
    ttStartTask(TGROUP_SYS, meterTask, 0, 4096, TPRIO_SYS);

    while (1) {
        func = game;

        basePointer = commonBasePointer;
        func();
        basePointer = commonBasePointer;

        ttDelayTask(1);
    }

    freeRomCtrl(RF_rxrom, &baseRc);
}

static const rdt rDt[] = {
    { 0, "320x224 non-interlace" },
    { 1, "640x448 frame interlaced" }
};

/*
================
resolutionTask

Shows how much memory is in use, for the developers.
================
*/
void resolutionTask(void)
{
    long t = 1;
    long ofs = 0;
    long xofs = 0;
    long yofs;

    yofs = 0;

    while (1) {
        if (stat_disp_sw) {
            useFont(&normal_font);
            color(pFont->cols[COL_WHITE]);

            sprintf(c, "bp:%04X snd:%06X alc:%d", basePointer, sound_alloc_p, reservedBlock);
            if (resolution == HI_RESO) {
                LOCATE(320 / pFont->fx - (strlen(c) >> 1), 448 / pFont->fy - 1);
            } else {
                LOCATE(160 / pFont->fx - (strlen(c) >> 1), 224 / pFont->fy - 1);
            }
            pstr(c);
        }

        ttDelayTask(1);
    }
}

static const unsigned long meterColor[] = { 0x000000FF, 0x0000FF00, 0xFF0000, 0x0000FFFF, 0x00FF00FF, 0x00FFFF00,
        0x00FFFFFF };

/*
================
meterTask

Draws the time that the tasks took of a frame, for the developers.
================
*/
void meterTask(void)
{
    int i;
    int *tp;

    while (1) {
        unsigned long long *p;
        u_int *dp;
        sceGifPacket packet;
        unsigned long long mx;
        unsigned long long my;
        unsigned long long mz;

        if (!stat_disp_sw) {
            ttDelayTask(1);
            continue;
        }
        dmaGif->chcr.TTE = 1;
        dp = ttGetSPR();
        sceGifPkInit(&packet, (u_long128 *) dp);
        sceGifPkEnd(&packet, 0, 0, 0);
        sceGifPkOpenGifTag(&packet, *(u_long128 *) giftagAD);
        p = (unsigned long long *) packet.pCurrent;

        tp = (int *) ttMotherP;

        *p++ = 1;
        *p++ = 0;
        sceGifPkReserve(&packet, 4);

        mx = resolution == HI_RESO ? 27872 : 30432;
        my = 0;
        mz = 65285;

        for (i = 0; tp; i++, tp = (int *) tp[3]) {
            long y;

            *p++ = meterColor[i] | ~0xFFFFFF;
            *p++ = 1;
            y = my * 0xE0000 / 2499900 + 30976;
            *p++ = (y << 16) | mx | (mz << 32);
            *p++ = 5;
            my += tp[7];
            y = my * 0xE0000 / 2499900 + 30976;
            *p++ = (y << 16) | mx | (mz << 32);
            *p++ = 5;
            sceGifPkReserve(&packet, 12);
        }

        sceGifPkCloseGifTag(&packet);
        sceGifPkTerminate(&packet);
        sceGsSyncPath(0, 0);
        sceDmaSend(dmaGif, (void *) ((int) packet.pBase | ~0x7FFFFFFF));

        ttDelayTask(1);
    }
}

/*
================
pauseTask

Pauses the game: for the start button, or for pauseByDisconnectTask.
================
*/
void pauseTask(void)
{
    int pause = 0;
    SEMI_TRANS_ENV semi_env[2];    // unused in the original as well

    pauseTask2_fg = 0;
    retrigger_fg = 0;
    waittrigger_fg = 0;
    pauseRelease_fg = 0;
    pauseByDisconnect = 0;
    inPause2 = 0;
    inPause = 0;

    while (1) {
        long padj;
        long padr;

        padr = inkeyP[0]->repeat | inkeyP[0]->just
                | (gameStatus.mode == FUTARI_DE_TAISEN ? inkeyP[1]->repeat | inkeyP[1]->just : 0);

        padj0[0] = inkeyP[0]->just;
        padj0[1] = gameStatus.mode == FUTARI_DE_TAISEN ? inkeyP[1]->just : 0;

        padj = padj0[0] | padj0[1];

        if (pauseByDisconnect) {
            padj |= PADpause;
        }

        switch (pause) {
        case 0:
            if (waittrigger_fg) {
                if (gameStatus.pauseEnable) {
                    waittrigger_fg = 0;
                    retrigger_fg = 1;
                } else {
                    waittrigger_fg = 0;
                }
            }

            if ((PADpause & padj) && (frame & 1) && gameStatus.pauseEnable) {
                waittrigger_fg = 1;
                inPause = 1;
                pauseCause = pauseByDisconnect ? PAUSE_BY_DISCON : PAUSE_BY_TRIGGER;
                pauseID = (PADpause & padj0[0]) == 0;
            }

            if (((PADpause & padj) && !(frame & 1) && gameStatus.pauseEnable) || retrigger_fg) {
                if (retrigger_fg == 0) {
                    pauseCause = pauseByDisconnect ? PAUSE_BY_DISCON : PAUSE_BY_TRIGGER;
                    pauseID = (PADpause & padj0[0]) == 0;
                }

                retrigger_fg = 0;
                inPause = 1;

                updateDB();
                pauseTask2_fg = 1;
                setActuatorMuteMode(0, 1, 0);
                setActuatorPauseMode(0, 1, 0);
                setActuatorMuteMode(1, 1, 0);
                setActuatorPauseMode(1, 1, 0);
                pause++;
            }
            break;
        case 1:
            {
                int i;
                long d1chcr_keep;
                sceGsStoreImage gs_simage;
                sceGsLoadImage gs_limage;

                updateDB();
                pauseTask2_fg = 3;

                d1chcr_keep = *D1_CHCR;
                for (i = 0; i < 4; i++) {
                    sceGsSetDefStoreImage(&gs_simage, !(frame & 1) ? 2240 : 0, 10, 0, 0, i * 56, 640, 56);
                    FlushCache(0);
                    sceGsExecStoreImage(&gs_simage, &pauseBuffer[0][i * 8960]);
                    sceGsSyncPath(0, 0);
                }
                *D1_CHCR = d1chcr_keep;
                for (i = 0; i < 4; i++) {
                    sceGsSetDefLoadImage(&gs_limage, frame & 1 ? 2240 : 0, 10, 0, 0, i * 56, 640, 56);
                    FlushCache(0);
                    sceGsExecLoadImage(&gs_limage, &pauseBuffer[0][i * 8960]);
                    sceGsSyncPath(0, 0);
                }

                inPause2 = 1;
                pause++;
            }
            break;
        case 2:
            if ((pauseCause == PAUSE_BY_TRIGGER && pauseRelease_fg)
                    || (pauseCause == PAUSE_BY_DISCON && pauseByDisconnect)) {
                pauseRelease_fg = 0;
                pauseTask2_fg = 2;
                inPause2 = 0;
                inPause = 0;
                pause = 0;
                setActuatorMuteMode(0, 0, 0);
                setActuatorPauseMode(0, 0, 0);
                setActuatorMuteMode(1, 0, 0);
                setActuatorPauseMode(1, 0, 0);
            }
            {
                int i;
                sceGsLoadImage gs_limage;

                for (i = 0; i < 4; i++) {
                    sceGsSetDefLoadImage(&gs_limage, frame & 1 ? 2240 : 0, 10, 0, 0, i * 56, 640, 56);

                    FlushCache(0);

                    sceGsExecLoadImage(&gs_limage, &pauseBuffer[0][i * 8960]);

                    sceGsSyncPath(0, 0);
                }
            }

            break;
        }
        pauseByDisconnect = 0;

        ttDelayTask(1);
    }
}

/*
================
pauseTask2
================
*/
void pauseTask2(void)
{
    int i;
    int tgp;

    while (1) {
        switch (pauseTask2_fg) {
        case 1:
            pauseBgm();
            for (i = 32, tgp = TGROUP; i; i--, tgp++) {
                ttStopTask(tgp, 1);
            }
            ttStopTask(TGROUP_MOTHER, 1);
            pauseTask2_fg = 0;
            break;
        case 2:
            restartBgm();
            for (i = 32, tgp = TGROUP; i; i--, tgp++) {
                ttStopTask(tgp, 2);
            }
            ttStopTask(TGROUP_MOTHER, 2);
            ttStopTask(TGROUP_PAUSEMENU, 0);
            pauseTask2_fg = 0;
            break;
        case 3:
            ttStartTask(TGROUP_PAUSEMENU, pmenuTask, pauseCause != 0, 4096, TPRIO_SYS);

            pauseTask2_fg = 0;
            break;
        }
        ttDelayTask(1);
    }
}

/*
================
frameDump
================
*/
void frameDump(void)
{
    ttSnapShot(0, 640, 224, frame & 1, 1);
}

/*
================
frameDumpFull
================
*/
void frameDumpFull(void)
{
    ttSnapShot(0, 1024, 1024, frame & 1, 0);
}

static StartMenu tiltMenuTbl[] = {
    { "TILT MENU", toggleMenuDisp },
    { "----", NULL },
    { "toggle status display", toggleStatusDisplay },
    { "toggle pause shade", togglePauseShade },
    { "frame dump(ALL)", frameDumpFull },
    { "frame dump(view)", frameDump },
    { "round clear", roundClear },
    { "end", exitGame },
    { "reset", resetGame }
};

int menuDispFg = 1;

/*
================
pauseMenu

The test menu.
================
*/
void pauseMenu(void)
{
    long cursor_y = 0;

    while (1) {
        long i;
        long padj;

        padj = inkeyP[0]->just;

        useFont(&normal_font);

        if ((PADdetermine & padj) && tiltMenuTbl[cursor_y].func) {
            ttDelayTask(1);
            tiltMenuTbl[cursor_y].func();
            pauseRelease_fg = 1;
            ttDelayTask(1);
            break;
        }

        if (menuDispFg) {
            color(pFont->cols[COL_WHITE]);

            for (i = 0; i < 9; i++) {
                LOCATE(2, i + 14);
                pstr(tiltMenuTbl[i].s);
            }

            LOCATE(1, cursor_y + 14);
            pstr(">");
        }

        if (padj & 0x1000) {
            cursor_y--;
        }
        if (padj & 0x4000) {
            cursor_y++;
        }
        if (cursor_y < 0) {
            cursor_y = 0;
        }
        if (cursor_y > 8) {
            cursor_y = 8;
        }
        ttDelayTask(1);
    }
}

/*
================
resetGame

Starts the program again from the host.
================
*/
void resetGame(void)
{
    sceSifExitCmd();
    LoadExecPS2("host0:main.elf", 0, NULL);
}

/*
================
exitGame
================
*/
void exitGame(void)
{
    gameStatus.gameExitFg = 1;
}

/*
================
roundClear
================
*/
void roundClear(void)
{
    if (gameStatus.mode == HITORI_DE_PUZZLE || gameStatus.mode == CPU_TAISEN) {
        gameStatus.roundClearFg = 1;
    }
    if (gameStatus.mode == CPU_TAISEN) {
        gameStatus.loser = 1;
    }
}

/*
================
toggleStatusDisplay
================
*/
void toggleStatusDisplay(void)
{
    stat_disp_sw ^= 1;
}

/*
================
toggleMenuDisp
================
*/
void toggleMenuDisp(void)
{
    menuDispFg ^= 1;
}

/*
================
togglePauseShade
================
*/
void togglePauseShade(void)
{
    shade_disp_sw ^= 1;
}

/*
================
fileChecker

Starts fc, a viewer for textures on the host.
================
*/
void fileChecker(void)
{
    int i;    // unused in the original as well

    ttStartTask(TGROUP, fc, 0, 8192, TPRIO);

    while (1) {
        long padj = inkeyP[0]->just;

        if (PADcancel & padj) {
            ttStopTask(TGROUP, 0);
            ttDelayTask(1);
            break;
        }

        ttDelayTask(1);
    }
}

char *psmName[] = {
    "PSMCT32", "PSMCT24", "PSMCT16", "unsupported", "unsupported", "unsupported", "unsupported", "unsupported",
    "unsupported", "unsupported", "PSMCT16S", "unsupported", "unsupported", "unsupported", "unsupported",
    "unsupported", "unsupported", "unsupported", "unsupported", "PSMT8", "PSMT4", "unsupported", "unsupported",
    "unsupported", "unsupported", "unsupported", "unsupported", "PSMT8H", "unsupported", "unsupported",
    "unsupported", "unsupported", "unsupported", "unsupported", "unsupported", "unsupported", "PSMT4HL",
    "unsupported", "unsupported", "unsupported", "unsupported", "unsupported", "unsupported", "unsupported",
    "PSMT4HH", "unsupported", "unsupported", "unsupported", "PSMZ32", "PSMZ24", "PSMZ16", "unsupported",
    "unsupported", "unsupported", "unsupported", "unsupported", "unsupported", "unsupported", "PSMZ16S",
    "unsupported"
};

/*
================
fc

Shows the textures of the files that file.txt on the host lists.
================
*/
void fc(void)
{
    int i;
    int first_pos = 0;
    int offset_pos = 0;
    char fn[1024];
    unsigned int bp;
    unsigned int bp0;
    unsigned char *txtp;    // unused in the original as well
    unsigned char *txtp0;    // unused in the original as well
    int FN_Q;
    ttTIM2_INFO *info;
    int ko;
    int redo;

    redo = 0;

    bp0 = basePointer;

    FN_Q = filechop("host0:file.txt", fcData[0], 128);

    while (1) {
        int key;
        int ofs;
        long pad;
        long padj;
        long padr;

        pad = inkeyP[0]->rawData;
        padj = inkeyP[0]->just;
        padr = (unsigned int) (inkeyP[0]->repeat | inkeyP[0]->just);

        useFont(&normal_font);
        LOCATE(1, 0);
        pstr("file checker");

        ko = 0;

        if ((PADdetermine & padj) || redo) {
            int loc = first_pos + offset_pos;
            char *ext = strrchr(fcData[loc], 46);
            int col = 0;

            if (!strncmp(ext, ".tm2", 4)) {
                int sx = 0;
                int sy = 0;
                ttTIM2_ENV env;
                int abx;
                int aby;
                int mabx;
                int maby;
                int asp;
                int ac;
                int ap;
                int cx;
                int cy;
                int csa;    // unused in the original as well
                unsigned int dataP;
                int tw;
                int th;

                ext[4] = '\0';

                useFont(&normal_font);
                if (resolution == HI_RESO) {
                    LOCATE(320 / pFont->fx - (strlen("LOADING...") >> 1), 448 / pFont->fy / 2);
                } else {
                    LOCATE(160 / pFont->fx - (strlen("LOADING...") >> 1), 224 / pFont->fy / 2);
                }
                pstr("LOADING...");

                ttDelayTask(1);

                bp = bp0;
                sprintf(fn, "host0:%s", fcData[loc]);
                dataP = loadTim2Kept(fn, &bp, &info);
                tw = Tim2GetPictureHeader((void *) dataP, 0)->ImageWidth;
                th = Tim2GetPictureHeader((void *) dataP, 0)->ImageHeight;
                free((void *) dataP);

                ttMakeTIM2Env(info, &env);

                mabx = abx = tw;
                maby = aby = th;
                asp = 10;
                ac = 0;
                ap = 0;

                ttDelayTask(1);

                while (1) {
                    long pad = inkeyP[0]->rawData;
                    long padj = inkeyP[0]->just;
                    long padr = (unsigned int) (inkeyP[0]->repeat | inkeyP[0]->just);
                    ttKSPRITE spr;
                    int reduce;
                    int mac;

                    if (PADdetermine & padj) {
                        break;
                    }
                    if ((int) (padr & 1) != 0) {
                        ko = -1;
                        break;
                    }
                    if (padr & 2) {
                        ko = 1;
                        break;
                    }
                    if (!(pad & 0x10)) {
                        if (pad & 0x1000) {
                            sy -= 64;
                        }
                        if (pad & 0x4000) {
                            sy += 64;
                        }
                        if (pad & 0x8000) {
                            sx -= 64;
                        }
                        if (pad & 0x2000) {
                            sx += 64;
                        }
                        if (padr & 4) {
                            col--;
                        }
                        if (padr & 8) {
                            col++;
                        }
                        if (col < 0) {
                            col = 0;
                        }
                    } else {
                        if (padr & 0x1000) {
                            aby--;
                        }
                        if (padr & 0x4000) {
                            aby++;
                        }
                        if (padr & 0x8000) {
                            abx--;
                        }
                        if (padr & 0x2000) {
                            abx++;
                        }
                        if (padr & 4) {
                            asp--;
                        }
                        if (padr & 8) {
                            asp++;
                        }
                        if (padj & 0x80) {
                            abx = aby = 32;
                        }
                        if (abx <= 0) {
                            abx = 1;
                        }
                        if (abx > mabx) {
                            abx = mabx;
                        }
                        if (aby <= 0) {
                            aby = 1;
                        }
                        if (aby > maby) {
                            aby = maby;
                        }
                        if (asp <= 0) {
                            asp = 1;
                        }
                        if (asp > 120) {
                            asp = 120;
                        }
                    }
                    cx = tw / abx;
                    cy = th / aby;
                    mac = cx * cy;

                    ac++;
                    if (ac >= asp) {
                        ac = 0;
                        ap++;
                    }

                    if (ap >= mac) {
                        ac = 0;
                        ap = 0;
                    }

                    useFont(&normal_font);
                    LOCATE(1, 0);
                    pstr("file checker");
                    color(pFont->cols[COL_RED]);
                    LOCATE(1, 2);
                    sprintf(c, "FILE: %s", fcData[loc]);
                    pstr(c);
                    color(pFont->cols[COL_WHITE]);

                    spr.xSize = abx << 4;
                    spr.ySize = aby << 4;

                    spr.u0 = ap % cx * abx * 16;
                    spr.u1 = spr.u0 + (abx << 4);
                    spr.v0 = ap / cx * aby * 16;
                    spr.v1 = spr.v0 + (aby << 4);
                    spr.alpha = 128;
                    spr.prim = 64;

                    if (spr.u1 >= 16384U) {
                        spr.u1 = 16368;
                    }
                    if (spr.v1 >= 16384U) {
                        spr.v1 = 16368;
                    }
                    reduce = 0;

                    setDefaultEnv(mainOTP);
                    ttPutKSprite(mainOTP, &spr, sx - spr.xSize / 2, sy - spr.ySize / 2, 0, &env);
                    setPluralClut(mainOTP, plu, info->tex01.CBP, info->tex01.CBP, col);

                    color(pFont->cols[COL_GREEN]);
                    if (reduce == 0) {
                        LOCATE(1, 3);
                        sprintf(c, "size: %dx%d", tw, th);
                        pstr(c);
                    } else {
                        LOCATE(1, 3);
                        sprintf(c, "size: %dx%d(reduced to %d%%)", tw, th, 195);
                        pstr(c);
                    }
                    color(pFont->cols[COL_WHITE]);

                    LOCATE(1, 4);
                    sprintf(c, "anim: %dx%d(%d)", abx, aby, asp);
                    pstr(c);

                    LOCATE(1, 5);
                    sprintf(c, " fmt: %s", psmName[(int) info->tex01.PSM]);
                    pstr(c);
                    if ((int) info->tex01.PSM != 20 && (int) info->tex01.PSM != 19) {
                        LOCATE(1, 6);
                        sprintf(c, " blk: %d", Tim2CalcBufSize(info->tex01.PSM, tw, th));
                        pstr(c);
                        LOCATE(1, 7);
                        sprintf(c, " b64: %d", Tim2CalcBufSize(info->tex01.PSM, (tw + 63) & ~0x3F, th));
                        pstr(c);
                    } else {
                        int clutBlk;

                        if ((int) info->tex01.PSM == 20 && (int) info->tex01.CSM == 0) {
                            clutBlk = Tim2CalcBufSize(0, 8, 2);
                        } else if ((int) info->tex01.PSM == 20 && (int) info->tex01.CSM == 1) {
                            clutBlk = Tim2CalcBufSize(0, 16, 1);
                        } else if ((int) info->tex01.PSM == 19 && (int) info->tex01.CSM == 0) {
                            clutBlk = Tim2CalcBufSize(0, 16, 16);
                        } else if ((int) info->tex01.PSM == 19 && (int) info->tex01.CSM == 1) {
                            clutBlk = Tim2CalcBufSize(0, 256, 1);
                        }
                        LOCATE(1, 6);
                        sprintf(c, " blk: %d+%d(%s)", Tim2CalcBufSize(info->tex01.PSM, tw, th), clutBlk,
                                (int) info->tex01.CSM == 0 ? "csm1" : "csm2");
                        pstr(c);
                        LOCATE(1, 7);
                        sprintf(c, " b64: %d+%d(%s)", Tim2CalcBufSize(info->tex01.PSM, (tw + 63) & ~0x3F, th), clutBlk,
                                (int) info->tex01.CSM == 0 ? "csm1" : "csm2");
                        pstr(c);
                    }

                    LOCATE(1, 8);
                    sprintf(c, " col: %d", col);
                    pstr(c);
                    ttDelayTask(1);
                }

                free(info);

                ttDelayTask(1);
            }
        }

        redo = ko != 0;

        if ((ofs = (resolution == HI_RESO ? offset_pos - (448 / pFont->fy - 5) : offset_pos - (224 / pFont->fy - 5))
                + 1) >= 0) {
            first_pos += ofs;
            offset_pos -= ofs;
        }

        key = ko + (padr & 0x1000 ? -1 : 0) + (padr & 0x4000 ? 1 : 0);
        if (key == 2) {
            key = 1;
        }
        if (key == -2) {
            key = -1;
        }
        if (key > 0) {
            if (offset_pos == (resolution == HI_RESO ? 448 / pFont->fy : 224 / pFont->fy) - 6) {
                if (FN_Q > first_pos + offset_pos + key) {
                    first_pos++;
                }
            } else if (first_pos + offset_pos < FN_Q - 1) {
                offset_pos++;
            }
        } else if (key < 0) {
            if (offset_pos == 0) {
                if (first_pos + offset_pos + key >= 0) {
                    first_pos--;
                }
            } else {
                offset_pos--;
            }
        }
        if (redo == 0) {
            LOCATE(1, offset_pos + 2);
            pstr(">");

            for (i = 0; i < (resolution == HI_RESO ? 448 / pFont->fy : 224 / pFont->fy) - 5; i++) {
                int loc = first_pos + i;

                if (loc >= FN_Q) {
                    break;
                }
                LOCATE(2, i + 2);
                pstr((unsigned char *) &fcData[loc]);
            }
        }

        ttDelayTask(1);
    }
}

/*
================
soundTest

Plays the music.
================
*/
void soundTest(void)
{
    int i;    // unused in the original as well
    int soundcode = 0;
    int playing = 0;

    STctrl.exit_note = 0;
    sound_alloc_p2 = sound_alloc_p;

    while (1) {
        long padj = inkeyP[0]->just;
        long padr = (unsigned int) (inkeyP[0]->just | inkeyP[0]->repeat);

        if (PADcancel & padj) {
            if (playing) {
                STctrl.exit_req = 1;

                while (STctrl.exit_note == 0) {
                    ttDelayTask(1);
                }
                freeBgm(soundcode);
            }
            sound_alloc_p = sound_alloc_p2;
            break;
        }

        if (STctrl.exit_note) {
            playing = 0;
            STctrl.exit_note = 0;
            freeBgm(soundcode);
        }

        if (padj & 0x20) {
            if (playing) {
                STctrl.exit_req = 1;
            } else {
                loadBgm(soundcode, 1);
                seq_on(soundcode, 1, &STctrl, sequence);
                playing = 1;
            }
        }

        if (padr & 0x2000) {
            soundcode++;
        }
        if (padr & 0x8000) {
            soundcode--;
        }
        if (soundcode < 0) {
            soundcode = 0;
        }
        if (soundcode > BGM_CPU) {
            soundcode = BGM_CPU;
        }
        useFont(&normal_font);
        color(pFont->cols[COL_GREEN]);
        LOCATE(2, 2);
        pstr("sound test");
        color(pFont->cols[COL_WHITE]);
        LOCATE(3, 4);
        sprintf(c, "sound CODE %d", soundcode);
        pstr(c);
        color(pFont->cols[COL_PURPLE]);
        LOCATE(3, 5);
        pstr(soundCodeName[soundcode]);
        color(pFont->cols[COL_RED]);
        LOCATE(3, 6);
        pstr(playing == 0 ? "STOP" : "PLAYING");

        ttDelayTask(1);
    }
}

/*
================
seTest

Plays the sound effects.
================
*/
void seTest(void)
{
    int secode = 0;

    while (1) {
        long padj = inkeyP[0]->just;
        long padr = (unsigned int) (inkeyP[0]->just | inkeyP[0]->repeat);

        if (PADcancel & padj) {
            se_off(0, -1);
            break;
        }

        if (padj & 0x20) {
            se_on(0, secodeTbl[secode].code, 0, &sound[secodeTbl[secode].vab], secode);
        }

        if (padr & 0x2000) {
            secode++;
        }
        if (padr & 0x8000) {
            secode--;
        }
        if (secode < 0) {
            secode = 0;
        }
        if (secode >= SE_Q) {
            secode = SE_Q - 1;
        }
        useFont(&normal_font);
        color(pFont->cols[COL_GREEN]);
        LOCATE(2, 2);
        pstr("se test");
        color(pFont->cols[COL_WHITE]);
        LOCATE(3, 4);
        sprintf(c, "SE CODE %d(bank:%d code:%d)", secode, secodeTbl[secode].vab, secodeTbl[secode].code);
        pstr(c);
        color(pFont->cols[COL_PURPLE]);
        LOCATE(3, 5);
        pstr(seCodeName[secode]);

        ttDelayTask(1);
    }
}

/*
================
cvTest

Plays the voices of the characters.
================
*/
void cvTest(void)
{
    int bank = 0;
    int secode = 0;
    int bank_loaded = -1;
    RomCtrl *cvRc[1];
    int type[2];
    int r_code[2];

    while (1) {
        long padj = inkeyP[0]->just;
        long padr = (unsigned int) (inkeyP[0]->just | inkeyP[0]->repeat);

        if (PADcancel & padj) {
            if (bank_loaded != -1) {
                freeCharSE(type, cvRc, r_code);
            }
            break;
        }

        if (padj & 0x20) {
            if (bank_loaded != bank) {
                if (bank_loaded != -1) {
                    freeCharSE(type, cvRc, r_code);
                }
                type[0] = bank;
                type[1] = -1;
                loadCharSE(type, 1, cvRc, r_code);
                bank_loaded = bank;
            }

            se_on(0, secode + 1, 0, &sound[VAB_CHAR], secode + SE_VOICE);
        }

        if (padr & 0x1000) {
            bank--;
        }
        if (padr & 0x4000) {
            bank++;
        }
        if (bank < 0) {
            bank = 0;
        }
        if (bank > 20) {
            bank = 20;
        }
        if (padr & 0x2000) {
            secode++;
        }
        if (padr & 0x8000) {
            secode--;
        }
        if (secode < 0) {
            secode = 0;
        }
        if (secode >= cvCodeName[bank][0]) {
            secode = cvCodeName[bank][0] - 1;
        }
        useFont(&normal_font);
        color(pFont->cols[COL_GREEN]);
        LOCATE(2, 2);
        pstr("cv test");
        color(pFont->cols[COL_WHITE]);
        LOCATE(3, 4);
        sprintf(c, "CHAR %d", bank);
        pstr(c);
        color(pFont->cols[COL_PURPLE]);
        sprintf(c, " %s", cvCodeName[bank][2]);
        pstr(c);
        color(pFont->cols[COL_WHITE]);
        LOCATE(3, 5);
        sprintf(c, "VOICE %d", secode);
        pstr(c);
        color(pFont->cols[COL_RED]);
        sprintf(c, " %s", ((char **) cvCodeName[bank][1])[secode]);
        pstr(c);

        ttDelayTask(1);
    }
}

static char *actCodeName[] = { "FALL", "MISS", "SHAKE", "BIG SHAKE", "DAMAGE", "ROLL", "TEST" };

/*
================
actTest

Tries the vibration.
================
*/
void actTest(void)
{
    int actcode = 0;
    int playingSerialCode = -1;

    while (1) {
        long padj = inkeyP[0]->just;
        long padr = (unsigned int) (inkeyP[0]->just | inkeyP[0]->repeat);

        if (PADcancel & padj) {
            stopAllActuator(0);
            break;
        }

        if (padj & 0x20) {
            stopActuatorBySerial(0, playingSerialCode);
            playingSerialCode = setActuator(0, (unsigned char) actcode);
        }

        if (padr & 0x2000) {
            actcode++;
        }
        if (padr & 0x8000) {
            actcode--;
        }
        if (actcode < 0) {
            actcode = 0;
        }
        if (actcode > AD_TEST) {
            actcode = AD_TEST;
        }
        useFont(&normal_font);
        color(pFont->cols[COL_GREEN]);
        LOCATE(2, 2);
        pstr("actuator test");
        color(pFont->cols[COL_WHITE]);
        LOCATE(3, 4);
        sprintf(c, "ACTUATOR CODE %d", actcode);
        pstr(c);
        color(pFont->cols[COL_PURPLE]);
        LOCATE(3, 5);
        pstr(actCodeName[actcode]);

        ttDelayTask(1);
    }
}

static char *BCDtitles[] = { "SCPS", "SLPS", "SLPM", "PAPX" };

/*
================
bootCD
================
*/
void bootCD(void)
{
    int i;
    int cursor = 0;
    int sel = 0;
    int num[6];

    for (i = 0; i < 6; i++) {
        num[i] = 0;
    }
    while (1) {
        long padj = inkeyP[0]->just;

        if (PADcancel & padj) {
            return;
        }
        if (padj & 0x20) {
            break;
        }
        sel += (padj & 0x4000 ? 1 : 0) - (padj & 0x1000 ? 1 : 0);
        if (sel < 0) {
            sel = 0;
        }
        if (sel > 0) {
            sel = 0;
        }
        if (sel == 0) {
            cursor += (padj & 0x8000 ? 1 : 0) - (padj & 0x2000 ? 1 : 0);
            if (cursor < 0) {
                cursor = 0;
            }
            if (cursor > 6) {
                cursor = 6;
            }
            num[cursor] = num[cursor] + (padj & 0x1000 ? 1 : 0) + (padj & 0x4000 ? -1 : 0);
            if (cursor != 5) {
                if (num[cursor] < 0) {
                    num[cursor] = 9;
                }
                if (num[cursor] >= 10) {
                    num[cursor] = 0;
                }
            } else {
                if (num[cursor] < 0) {
                    num[cursor] = 3;
                }
                if (num[cursor] >= 4U) {
                    num[cursor] = 0;
                }
            }
        }
        useFont(&normal_font);

        LOCATE(2, 2);
        pstr("bootCD");

        LOCATE(4, sel + 4);
        pstr(">");

        if (cursor != 5 || (frame & 1)) {
            LOCATE(5, 4);
            sprintf(c, "%s", BCDtitles[num[5]]);
            pstr(c);
        }

        LOCATE(9, 4);
        pstr("-");

        for (i = 0; i < 5; i++) {
            if (i != cursor || (frame & 1)) {
                LOCATE(14 - i, 4);
                sprintf(c, "%d", num[i]);
                pstr(c);
            }
        }

        if (0) {
            LOCATE(5, 5);
            pstr("AUTO DETECT");
        }
        ttDelayTask(1);
    }

    sceSifInitRpc(0);
    sceSifExitCmd();

    if (sel == 0) {
        sprintf(c, "cdrom0:\\%s_%d%d%d.%d%d;1", BCDtitles[num[5]], num[4], num[3], num[2], num[1], num[0]);
    } else {
        int i;
        int FN_Q;

        FN_Q = filechop("cdrom0:\\SYSTEM.CNF", bcData[0], 128);

        for (i = 0; i < FN_Q; i++) {
            if (!strncmp(bcData[i], "BOOT2", 5)) {
                sprintf(c, "%s", bcData[i] + 8);
                break;
            }
        }

        if (i == FN_Q) {
            return;
        }
    }
    LoadExecPS2(c, 0, NULL);
}

/*
================
filechop

Cuts a list of names into its lines.
================
*/
static int filechop(char *fn, char *dp, int dpsize)
{
    int i;
    int fsize;
    unsigned char *txtp;
    unsigned char *txtp0 = txtp = (unsigned char *) ttReadFile2(fn, &fsize);

    for (i = 0; fsize > txtp - txtp0; i++) {
        unsigned char *np;

        np = txtp;
        while (*np++ != 10) {
        }
        *(np - 1) = 0;
        strcpy(dp, txtp);
        dp += dpsize;
        txtp = np;
    }

    ttFree(txtp0);

    return i;
}

/*
================
dispSmallTitle
================
*/
void dispSmallTitle(void)
{
    int prims;
    int r1;
    int r2;
    ttKSPRITE *spr;
    ttTIM2_ENV *env;
    SEMI_TRANS_ENV *senv;

    spr = &dstSpr;
    env = &dstEnv;
    senv = &dstSEnv;

    r1 = (int) (sinf(ANG2RAD((frame & 0x3F) * 16384)) * 256.0f);
    r2 = (int) (sinf(ANG2RAD(((frame & 0x3F) + 3) * 16384))
            * 256.0f);

    spr->xSize = r1 + 3328;
    spr->ySize = r2 + 2048;
    spr->prim = 0;
    spr->alpha = 128;
    spr->u0 = spr->v0 = 0;
    spr->u1 = 3328;
    spr->v1 = 2048;

    ttMakeTIM2Env(baseRc->w, env);
    env->info.tex01.TFX = env->info.tex01e1.TFX = 0;
    prims = setDefaultEnv(shadeOTP);
    prims += setSemiTrans(shadeOTP, senv, SEMI_CROSS);
    prims += ttPutKSprite(shadeOTP, spr, 3328 - spr->xSize / 2, -2512 - spr->ySize / 2, PRIO_SMALLTITLE, env);
    ttAdd2OTZ(shadeOTZP, PRIO_SMALLTITLE, prims);
}

/*
================
setDefaultGameConfig
================
*/
void setDefaultGameConfig(GameConfig *gc)
{
    *gc = defaultGameConfig;
}

/*
================
affectGameConfig

Puts the settings into effect.
================
*/
void affectGameConfig(GameConfig *gc)
{
    affectSoundGameConfig(gc, 1);
    affectVibrateGameConfig(gc);
}

/*
================
affectSoundGameConfig
================
*/
void affectSoundGameConfig(GameConfig *gc, int mode)
{
    vol.seq.r = vol.seq.l = gc->bgmVolume;
    vol.se.r = vol.se.l = gc->seVolume;
    vol.voice.r = vol.voice.l = gc->voiceVolume;

    if (mode) {
        if (gc->isMono) {
            soundMono();
        } else {
            soundStereo();
        }
    }
}

/*
================
affectVibrateGameConfig
================
*/
void affectVibrateGameConfig(GameConfig *gc)
{
    int i;

    for (i = 0; i < 2; i++) {
        setActuatorMuteMode(i, 1 - gc->withVibration[i], 2);
        setActuatorPauseMode(i, 1 - gc->withVibration[i], 2);
    }
}

static char *pbds_str[] = { "N/A", "DIS", "WAIT" };

/*
================
pauseByDisconnectTask

Pauses the game when a pad is pulled out.
================
*/
void pauseByDisconnectTask(void)
{
    PBDS *pbds = &_pbds;

    pbds->stat[0] = pbds->stat[1] = PBDS_STAT_NA;
    pbds->p = pbds->q = 0;

    while (1) {
        int port;
        unsigned char qq;
        unsigned char pq;
        CONTROLLER *contP;

        qq = pbds->q;
        pq = pbds->p;

        if (gameStatus.pauseEnable) {
            for (port = 0, contP = controller; port < (gameStatus.mode != FUTARI_DE_TAISEN ? 1 : 2); port++, contP++) {
                if (pbds->stat[port] == PBDS_STAT_NA && contP->connectStatus == CCS_DISCONNECT) {
                    pbds->stat[port] = PBDS_STAT_DISCONNECT;
                    pbds->q++;

                    if (pbds->stat[1 - port] == PBDS_STAT_NA) {
                        pbds->p = port;
                    } else if (pbds->stat[1 - port] == PBDS_STAT_CONNECT) {
                        pbds->stat[1 - port] = PBDS_STAT_NA;
                        pbds->q--;
                        pbds->p = port;
                    }

                    continue;
                }
                if (pbds->stat[port] == PBDS_STAT_DISCONNECT && contP->connectStatus == CCS_CONNECT) {
                    if (pbds->stat[1 - port] == PBDS_STAT_DISCONNECT) {
                        pbds->stat[port] = PBDS_STAT_NA;
                        pbds->q--;
                        pbds->p = 1 - port;
                    } else if (pbds->stat[1 - port] == PBDS_STAT_CONNECT) {
                        pbds->stat[port] = PBDS_STAT_NA;
                        pbds->q--;
                    } else if (gameStatus.pauseEnable == 0) {
                        pbds->stat[port] = PBDS_STAT_NA;
                        pbds->q--;
                    } else {
                        pbds->stat[port] = PBDS_STAT_CONNECT;
                    }
                    continue;
                }
                if (pbds->stat[port] == PBDS_STAT_CONNECT) {
                    if (contP->connectStatus == CCS_DISCONNECT) {
                        pbds->stat[port] = PBDS_STAT_DISCONNECT;
                    } else if (contP->just & PADpause) {
                        pbds->stat[port] = PBDS_STAT_NA;
                        pbds->q--;

                        if (pbds->stat[1 - port]) {
                            pbds->p = 1 - port;
                        }
                    }
                }
            }
        }

        if ((pbds->q && inPause == 0) || (pbds->q == 0 && inPause && pauseCause == PAUSE_BY_DISCON)) {
            pauseByDisconnect = 1;
        }

        if (pauseCause == PAUSE_BY_DISCON && pbds->q && inPause2) {
            useFont(&normal_font);
            color(pFont->cols[COL_WHITE]);
            sprintf(c, "%dP pause", pbds->p + 1);
            if (resolution == HI_RESO) {
                LOCATE(320 / pFont->fx - (strlen(c) >> 1), 21);
            } else {
                LOCATE(160 / pFont->fx - (strlen(c) >> 1), 21);
            }
            pstr(c);

            if (pbds->stat[pbds->p] == PBDS_STAT_DISCONNECT) {
                color(pFont->cols[COL_GREEN]);
                sprintf(c, "Please insert a controller");
                if (resolution == HI_RESO) {
                    LOCATE(320 / pFont->fx - (strlen(c) >> 1), 22);
                } else {
                    LOCATE(160 / pFont->fx - (strlen(c) >> 1), 22);
                }
                pstr(c);
                sprintf(c, "in controller port %d", pbds->p + 1);
                if (resolution == HI_RESO) {
                    LOCATE(320 / pFont->fx - (strlen(c) >> 1), 23);
                } else {
                    LOCATE(160 / pFont->fx - (strlen(c) >> 1), 23);
                }
                pstr(c);
            }
        }

        ttDelayTask(1);
    }
}
