// play.c -- a game from its first round to its end: zones, rounds, continue, music

#include "common.h"

// The original's own names, from the debug info
enum {
    SB_NONE, SB_GAMEOVER, SB_ALLCLEAR
};

static void playDemo0(int demoCount, int demoTime);
static void modeSelectTest(GameStatus *gs);
static void gameover0(void);
static void initPlayFirst(GameStatus *gs);
static void initPlayFirst2(GameStatus *gs);
static void initStageFirst(GameStatus *gs);
static void initStageFirst2(GameStatus *gs);
static void initRoundFirst(GameStatus *gs);
static void initRoundFirst2(GameStatus *gs);
static void updateRound(GameStatus *gs);
static int checkStageExit(GameStatus *gs);
static void updateStage(GameStatus *gs);
static int checkPlayExit(GameStatus *gs);
static void updatePlay(GameStatus *gs);
static void playRoundCommon(GameStatus *gs);
static void setGameStatus(GameStatus *gs, u_char *mapdata);
static void continueTask(void);
static void dispRound(GameStatus *gs);
static void startBgm0(int type, int s);
static void calcBgmKind(int *code, int exc);
static void initControlBgmTempo(void);
static void controlBgmTempo(void);
static void initTaisenResult(void);
static void setTaisenResult(void);
static void initCheckSoftReset(void);
static void checkSoftReset(void);

static int randomPlayer[] = {
    PLK_MR_A, PLK_CATCH_KUN, PLK_MOG, PLK_PUKADON, PLK_MISST, PLK_PINKY, PLK_WOLO, PLK_TOMYUM
};
int roundCpuPlayer[] = {
    PLK_MOG, PLK_PINKY, PLK_MR_A, PLK_WOLO, PLK_CATCH_KUN, PLK_MISST, PLK_TOMYUM, PLK_PUKADON, PLK_FUNGILA, PLK_KATZE
};
int WXD = 160;
int WYR = 160;
int WXU = 120;
int WYL = 120;
int WDX = 1;
int WDY = 1;
int BUBBLE_HSIZE2 = 12;
static int playingBgmCode = 0;
RomCtrl *ballRc;
GameStatus gameStatus;
SeqCtrl playSeq[15];
static char c[256];
unsigned int backBasePointer;
unsigned int playBasePointer;
unsigned int stageBasePointer;
unsigned int roundBasePointer;
RomCtrl *bgmRc;
unsigned int save_addr;
ContinueShade *cs;
static short krandSeed;
int nowLoadingLeftTime;
short softResetTimer;

/*
================
play

The loop over the zones and rounds of all modes.
================
*/
void play(void)
{
    int i;
    int side;
    int first;

    first = 1;

    gameStatus.isDemo = 0;
    sound_alloc_p = commonSoundAllocP;

    setActuatorMuteMode(0, 0, 1);
    setActuatorPauseMode(0, 0, 1);
    if (gameStatus.mode == CPU_TAISEN) {
        setActuatorMuteMode(1, 1, 1);
        setActuatorPauseMode(1, 1, 1);
    } else {
        setActuatorMuteMode(1, 0, 1);
        setActuatorPauseMode(1, 0, 1);
    }

    initPlayFirst(&gameStatus);

    if (gameStatus.mode == HITORI_DE_PUZZLE && gameStatus.submode) {
        while (nextLoadStatus) {
            ttDelayTask(1);
        }
    } else {
        gameStatus.zone = 0;
    }

    while (1) {
        int stageBreakFg = SB_NONE;
        int roundDemoWaitFg = 1;

        if (checkPlayExit(&gameStatus)) {
            break;
        }
        initStageFirst(&gameStatus);

        while (1) {
            if (checkStageExit(&gameStatus) || stageBreakFg) {
                break;
            }
            initRoundFirst(&gameStatus);
            stageBreakFg = SB_NONE;

            gameStatus.readyGoResult = 0;

            switch (gameStatus.mode) {
            case HITORI_DE_PUZZLE:
                disposeNowBubble(pl);
                break;
            case CPU_TAISEN:
            case FUTARI_DE_TAISEN:
                for (side = 0; side < 2; side++) {
                    disposeNowBubble(&pl[side]);
                }
                break;
            }

            if (roundDemoWaitFg) {
                int qnextStatus = -1;

                roundDemoWaitFg = 0;
                nextLoadStatus = 1;
                while (nextStatus != 10) {
                    if (nextStatus != qnextStatus) {
                        qnextStatus = nextStatus;
                    }
                    playRoundCommon(&gameStatus);
                    ttDelayTask(1);
                }
            }

            StopSelBgm();
            gameStatus.roundReadyFg = 1;

            if (gameStatus.mode == FUTARI_DE_TAISEN) {
                setGameDispStat(GD_VSBOARD, GDS_GO);
                setGameDispStat(GD_VSCOUNT, GDS_GO);
            }

            for (i = 5; i--;) {
                playRoundCommon(&gameStatus);
                ttDelayTask(1);
            }

            transDelayFunc = playDelayFunc;
            calcBgmKind(&playingBgmCode, -1);
            startBgmInGame(playingBgmCode);
            transDelayFunc = nowLoading;

            if (gameStatus.mode == CPU_TAISEN) {
                while (gameStatus.okReadyGo == 0) {
                    playRoundCommon(&gameStatus);
                    ttDelayTask(1);
                }

                for (i = 32; i--;) {
                    playRoundCommon(&gameStatus);
                    ttDelayTask(1);
                }
            }

            ttStartTask(TGROUP, readyGoTask, 0, 8192, TPRIO);

            while (gameStatus.readyGoResult == 0) {
                playRoundCommon(&gameStatus);
                ttDelayTask(1);
            }

            switch (gameStatus.mode) {
            case HITORI_DE_PUZZLE:
                approveNowBubble(pl);
                break;
            case CPU_TAISEN:
            case FUTARI_DE_TAISEN:
                for (side = 0; side < 2; side++) {
                    approveNowBubble(&pl[side]);
                }
                break;
            }
            gameStatus.pauseEnable = 1;
            gameStatus.gameExitFg = 0;

            initCheckSoftReset();

            while (1) {
                if (pauseTask2_fg == 0) {
                    checkSoftReset();
                }
                if (gameStatus.gameExitFg) {
                    gameStatus.pauseEnable = 0;
                    playStartFg = 1;
                    stopBgm(playingBgmCode);
                    playingBgmCode = 0;
                    se_off(0, -1);
                    stopAllActuator(0);
                    stopAllActuator(1);

                    setServePad(SERVEPAD_NORMAL, 0);

                    updateRound(&gameStatus);
                    updateStage(&gameStatus);
                    updatePlay(&gameStatus);
                    effectAllEnd();

                    gameStatus.umode = UM_NORMAL;

                    ttDelayTask(2);
                    return;
                }

                if (gameStatus.lineOverFg || gameStatus.roundClearFg) {
                    break;
                }
                playRoundCommon(&gameStatus);

                gameStatus.roundTimer++;
                ttDelayTask(1);
            }

            gameStatus.pauseEnable = 0;

            if (gameStatus.mode == HITORI_DE_PUZZLE) {
                if (gameStatus.lineOverFg) {
                    disposeActiveMBubble(&field[0].mbw);
                    disposeNowBubble(pl);
                    losePlayer(pl);

                    for (i = 60; i--;) {
                        playRoundCommon(&gameStatus);
                        ttDelayTask(1);
                    }

                    stopAllActuator(0);
                    stopAllActuator(1);

                    gameStatus.continueResult = 0;
                    ttStartTask(TGROUP, continueTask, 0, 4096, TPRIO);

                    while (gameStatus.continueResult == 0) {
                        playRoundCommon(&gameStatus);
                        ttDelayTask(1);
                    }

                    se_off(0, -1);

                    if (gameStatus.continueResult == GS_CONT_YES) {
                        updateRound(&gameStatus);
                        gameStatus.round--;
                        gameStatus.vsWin[0] = 0;
                        gameStatus.totalVsRound = 0;
                        gameStatus.vsWin[1] = 0;
                        gameStatus.inRetry = 1;
                        if (pl[0].continueCount != 255) {
                            pl[0].continueCount++;
                        }
                    } else {
                        updateRound(&gameStatus);
                        stageBreakFg = SB_GAMEOVER;
                        gameStatus.inRetry = 0;
                    }
                } else {
                    disposeActiveMBubble(&field[0].mbw);
                    disposeNowBubble(pl);

                    stopBgm(playingBgmCode);
                    playingBgmCode = 0;

                    for (i = 5; i--;) {
                        playRoundCommon(&gameStatus);
                        ttDelayTask(1);
                    }

                    SE_ON(SE_CLEAR);
                    winPlayer(pl);

                    if ((gameStatus.submode && gameStatus.stage == 5 && gameStatus.round == 4)
                            || (gameStatus.submode == SM_TRAINING && gameStatus.stage == 0 && gameStatus.round == 4)) {
                        stopAllActuator(0);
                        stopAllActuator(1);

                        startAllclear();

                        while (allclearFlag) {
                            playRoundCommon(&gameStatus);
                            ttDelayTask(1);
                        }

                        for (i = 60; i--;) {
                            playRoundCommon(&gameStatus);
                            ttDelayTask(1);
                        }
                    } else {
                        for (i = 120; i--;) {
                            playRoundCommon(&gameStatus);
                            ttDelayTask(1);
                        }

                        transDelayFunc = playDelayFunc;
                        startBgmSecond(BGM_CLEAR);
                        transDelayFunc = nowLoading;

                        for (i = 120; i--;) {
                            playRoundCommon(&gameStatus);
                            ttDelayTask(1);
                        }

                        stopAllActuator(0);
                        stopAllActuator(1);

                        stopBgm(BGM_CLEAR);
                    }

                    se_off(0, -1);

                    StartNextDemo(pl);
                    roundDemoWaitFg = 1;

                    while (nextStatus == 0) {
                        playRoundCommon(&gameStatus);
                        ttDelayTask(1);
                    }

                    while (nextLoadStatus) {
                        ttDelayTask(1);
                    }

                    updateRound(&gameStatus);

                    gameStatus.inRetry = 0;

                    if ((gameStatus.submode && gameStatus.stage == 5 && gameStatus.round == 5)
                            || (gameStatus.submode == SM_TRAINING && gameStatus.stage == 0 && gameStatus.round == 5)) {
                        nextLoadStatus = 1;

                        while (nextStatus != 10) {
                            PaintColor(mainOTP, 0, 0x80000000);
                            ttDelayTask(1);
                        }

                        StopSelBgm();

                        stageBreakFg = SB_ALLCLEAR;
                    }
                }
            } else if (gameStatus.mode == FUTARI_DE_TAISEN) {
                for (side = 0; side < 2; side++) {
                    disposeActiveMBubble(&field[side].mbw);
                    disposeNowBubble(&pl[side]);

                    if (side == gameStatus.loser) {
                        losePlayer(&pl[side]);
                    } else {
                        winPlayer(&pl[side]);
                        gameStatus.vsTotalWin[side]++;
                        gameStatus.vsWin[side]++;
                    }
                }

                setTaisenResult();

                gameStatus.totalVsRound++;

                if (gameStatus.vsWin[0] != gameConfig.vsRoundNum && gameStatus.vsWin[1] != gameConfig.vsRoundNum) {
                    for (i = 60; i--;) {
                        playRoundCommon(&gameStatus);
                        ttDelayTask(1);
                    }

                    gameStatus.wonlostResult = 0;
                    ttStartTask(TGROUP, wonLostTask, 0, 8192, TPRIO);

                    while (gameStatus.wonlostResult == 0) {
                        playRoundCommon(&gameStatus);
                        ttDelayTask(1);
                    }

                    stopBgm(playingBgmCode);
                    playingBgmCode = 0;
                    se_off(0, -1);
                    stopAllActuator(0);
                    stopAllActuator(1);

                    StartNextDemo(&pl[1] - gameStatus.loser);
                    roundDemoWaitFg = 1;

                    while (nextStatus == 0) {
                        playRoundCommon(&gameStatus);
                        ttDelayTask(1);
                    }

                    while (nextLoadStatus) {
                        ttDelayTask(1);
                    }

                    gameStatus.inRetry = 0;
                    updateRound(&gameStatus);
                } else {
                    for (i = 60; i--;) {
                        playRoundCommon(&gameStatus);
                        ttDelayTask(1);
                    }

                    stopAllActuator(0);
                    stopAllActuator(1);

                    gameStatus.wonlostResult = 2;
                    ttStartTask(TGROUP, wonLostTask, 0, 8192, TPRIO);

                    gameStatus.continueResult = 0;
                    ttStartTask(TGROUP, continueTask, 0, 4096, TPRIO);

                    while (gameStatus.continueResult == 0) {
                        playRoundCommon(&gameStatus);
                        ttDelayTask(1);
                    }

                    se_off(0, -1);

                    gameStatus.wonlostResult = 3;

                    if (gameStatus.continueResult == GS_CONT_YES) {
                        StartSelect(0);
                        roundDemoWaitFg = 1;

                        while (nextStatus <= 0) {
                            playRoundCommon(&gameStatus);
                            ttDelayTask(1);
                        }

                        while (nextLoadStatus < 0) {
                            ttDelayTask(1);
                        }
                    } else {
                        StartNextDemo(&pl[1] - gameStatus.loser);
                        roundDemoWaitFg = 1;

                        while (nextStatus == 0) {
                            playRoundCommon(&gameStatus);
                            ttDelayTask(1);
                        }
                        while (nextLoadStatus) {
                            ttDelayTask(1);
                        }
                    }

                    updateRound(&gameStatus);

                    if (gameStatus.continueResult == GS_CONT_YES) {
                        gameStatus.round = 0;
                        gameStatus.vsWin[0] = 0;
                        gameStatus.totalVsRound = 0;
                        gameStatus.vsWin[1] = 0;
                        gameStatus.inRetry = 0;
                        if (pl[gameStatus.loser].continueCount != 255) {
                            pl[gameStatus.loser].continueCount++;
                        }
                    } else {
                        ttDelayTask(120);

                        nextLoadStatus = 1;

                        while (nextStatus != 10) {
                            PaintColor(mainOTP, 0, 0x80000000);
                            ttDelayTask(1);
                        }

                        StopSelBgm();

                        stageBreakFg = SB_GAMEOVER;
                        gameStatus.inRetry = 0;
                    }
                }
            } else if (gameStatus.mode == CPU_TAISEN) {
                for (side = 0; side < 2; side++) {
                    disposeActiveMBubble(&field[side].mbw);
                    disposeNowBubble(&pl[side]);

                    if (side == gameStatus.loser) {
                        losePlayer(&pl[side]);
                    } else {
                        winPlayer(&pl[side]);
                        gameStatus.vsTotalWin[side]++;
                        gameStatus.vsWin[side]++;
                    }
                }

                gameStatus.totalVsRound++;

                if (gameStatus.loser) {
                    for (i = 60; i--;) {
                        playRoundCommon(&gameStatus);
                        ttDelayTask(1);
                    }

                    gameStatus.wonlostResult = 0;
                    ttStartTask(TGROUP, wonLostTask, 0, 8192, TPRIO);

                    while (gameStatus.wonlostResult == 0) {
                        playRoundCommon(&gameStatus);
                        ttDelayTask(1);
                    }

                    stopBgm(playingBgmCode);
                    playingBgmCode = 0;
                    se_off(0, -1);
                    stopAllActuator(0);
                    stopAllActuator(1);

                    StartNextDemo(pl);
                    roundDemoWaitFg = 1;

                    while (nextStatus == 0) {
                        playRoundCommon(&gameStatus);
                        ttDelayTask(1);
                    }

                    while (nextLoadStatus) {
                        ttDelayTask(1);
                    }

                    updateRound(&gameStatus);
                    gameStatus.inRetry = 0;

                    if (gameStatus.round == 10) {
                        nextLoadStatus = 1;

                        while (nextStatus != 10) {
                            PaintColor(mainOTP, 0, 0x80000000);
                            ttDelayTask(1);
                        }

                        StopSelBgm();

                        stageBreakFg = SB_ALLCLEAR;
                    }
                } else {
                    for (i = 60; i--;) {
                        playRoundCommon(&gameStatus);
                        ttDelayTask(1);
                    }

                    stopAllActuator(0);
                    stopAllActuator(1);

                    gameStatus.wonlostResult = 2;
                    ttStartTask(TGROUP, wonLostTask, 0, 8192, TPRIO);

                    gameStatus.continueResult = 0;
                    ttStartTask(TGROUP, continueTask, 0, 4096, TPRIO);

                    while (gameStatus.continueResult == 0) {
                        playRoundCommon(&gameStatus);
                        ttDelayTask(1);
                    }

                    se_off(0, -1);

                    gameStatus.wonlostResult = 3;

                    if (gameStatus.continueResult == GS_CONT_YES) {
                        StartSelect(0);
                        roundDemoWaitFg = 1;

                        while (nextStatus <= 0) {
                            playRoundCommon(&gameStatus);
                            ttDelayTask(1);
                        }

                        while (nextLoadStatus < 0) {
                            ttDelayTask(1);
                        }
                    } else {
                        StartNextDemo(pl);
                        roundDemoWaitFg = 1;

                        while (nextStatus == 0) {
                            playRoundCommon(&gameStatus);
                            ttDelayTask(1);
                        }
                        while (nextLoadStatus) {
                            ttDelayTask(1);
                        }
                    }

                    updateRound(&gameStatus);

                    if (gameStatus.continueResult == GS_CONT_YES) {
                        gameStatus.round--;
                        gameStatus.vsWin[0] = 0;
                        gameStatus.totalVsRound = 0;
                        gameStatus.vsWin[1] = 0;
                        gameStatus.inRetry = 1;
                        if (pl[0].continueCount != 255) {
                            pl[0].continueCount++;
                        }
                    } else if (gameStatus.continueResult == GS_CONT_NO) {
                        ttDelayTask(120);

                        nextLoadStatus = 1;

                        while (nextStatus != 10) {
                            PaintColor(mainOTP, 0, 0x80000000);
                            ttDelayTask(1);
                        }

                        StopSelBgm();

                        stageBreakFg = SB_GAMEOVER;
                        gameStatus.inRetry = 0;
                    }
                }
            }
        }

        ttDelayTask(2);
        updateStage(&gameStatus);

        if (stageBreakFg == SB_GAMEOVER) {
            break;
        } else if (stageBreakFg == SB_ALLCLEAR) {
            if (gameStatus.mode || gameStatus.submode) {
                StartEnding();
            }
            break;
        }
    }

    startNameEntry();
    gameover();
    gameover0();
    updatePlay(&gameStatus);
}

/*
================
playDemo1
================
*/
void playDemo1(void)
{
    int demoCount = 0;

    gameStatus.isDemo = 1;
    gameStatus.isChain = 0;
    sound_alloc_p = commonSoundAllocP;
    setActuatorMuteMode(0, 1, 1);
    setActuatorPauseMode(0, 1, 1);
    setActuatorMuteMode(1, 1, 1);
    setActuatorPauseMode(1, 1, 1);

    gameStatus.umode = UM_NORMAL;
    gameStatus.mode = HITORI_DE_PUZZLE;
    gameStatus.submode = SM_NORMAL;
    gameStatus.bgType = 0;
    gameStatus.ballSet = 0;
    gameStatus.frameeSet = 0;
    gameStatus.zone = 0;
    gameStatus.stage = 0;
    gameStatus.round = 0;

    save_addr = (unsigned int) demoKeyTbl[0];

    playDemo0(demoCount, 1800);
}

/*
================
playDemo2
================
*/
void playDemo2(void)
{
    int demoCount = 0;

    gameStatus.isDemo = 1;
    gameStatus.isChain = 0;
    sound_alloc_p = commonSoundAllocP;
    setActuatorMuteMode(0, 1, 1);
    setActuatorPauseMode(0, 1, 1);
    setActuatorMuteMode(1, 1, 1);
    setActuatorPauseMode(1, 1, 1);

    gameStatus.umode = UM_NORMAL;
    gameStatus.mode = FUTARI_DE_TAISEN;
    gameStatus.submode = SM_NORMAL;
    gameStatus.bgType = 0;
    gameStatus.ballSet = 0;
    gameStatus.stage = 0;
    gameStatus.zone = 3;
    gameStatus.frameeSet = 1;
    gameStatus.round = 0;

    save_addr = (unsigned int) demoKeyTbl[1];

    playDemo0(demoCount, 1800);
}

/*
================
playDemo0

A round of the demo. The random numbers start from a fixed seed.
================
*/
static void playDemo0(int demoCount, int demoTime)
{
    requestInitKrand = 1;
    requestInitKrandSeed = 20513;
    ttDelayTask(1);

    pl[0].type = randomPlayer[(unsigned int) ((krand() & 0x7FFF) * 8) >> 15];
    pl[1].type = randomPlayer[(unsigned int) ((krand() & 0x7FFF) * 8) >> 15];
    pl[0].color = 0;
    pl[1].color = 1;
    pl[1].handicap = 0;
    pl[0].handicap = 0;

    initPlayFirst2(&gameStatus);
    initStageFirst2(&gameStatus);
    initRoundFirst2(&gameStatus);
    gameStatus.inRetry = 1;

    calcBgmKind(&playingBgmCode, 1);
    startBgmInGame(playingBgmCode);
    gameStatus.roundReadyFg = 1;

    if (gameStatus.mode == FUTARI_DE_TAISEN) {
        setGameDispStat(GD_VSBOARD, GDS_GO);
        setGameDispStat(GD_VSCOUNT, GDS_GO);
    }

    setServePad(SERVEPAD_LOAD, save_addr);

    gameStatus.pauseEnable = 0;
    gameStatus.gameExitFg = 0;

    while (1) {
        long pad = inkeyP[0]->rawData2;

        if (servePadMode == SERVEPAD_LOAD && (PADdemobreak & pad)) {
            playStartFg = 1;
            gameStatus.gameExitFg = 1;
            break;
        }

        if (gameStatus.roundTimer >= demoTime) {
            break;
        }
        playRoundCommon(&gameStatus);

        gameStatus.roundTimer++;

        if ((frame & 0x3F) < 48) {
            useFont(&game_font);
            color(pFont->cols[COL_RED]);
            if (resolution == HI_RESO) {
                LOCATE(320 / pFont->fx - (strlen("DEMO") >> 1), 448 / pFont->fy / 2);
            } else {
                LOCATE(160 / pFont->fx - (strlen("DEMO") >> 1), 224 / pFont->fy / 2);
            }
            pstr("DEMO");
        }
        ttDelayTask(1);
    }

    stopBgm(playingBgmCode);
    playingBgmCode = 0;
    se_off(0, -1);
    stopAllActuator(0);
    stopAllActuator(1);

    setServePad(SERVEPAD_NORMAL, 0);

    updateRound(&gameStatus);
    updateStage(&gameStatus);
    updatePlay(&gameStatus);
    effectAllEnd();

    ttDelayTask(2);
}

/*
================
titibu

guess: a test of the developers. Its menu chooses mode, zone and round.
================
*/
void titibu(void)
{
    gameStatus.isDemo = 0;
    sound_alloc_p = commonSoundAllocP;
    modeSelectTest(&gameStatus);

    pl[0].type = randomPlayer[(unsigned int) ((krand() & 0x7FFF) * 8) >> 15];
    pl[1].type = randomPlayer[(unsigned int) ((krand() & 0x7FFF) * 8) >> 15];
    pl[1].handicap = 2;
    pl[0].handicap = 2;

    setActuatorMuteMode(0, 0, 1);
    setActuatorPauseMode(0, 0, 1);
    if (gameStatus.mode == CPU_TAISEN) {
        setActuatorMuteMode(1, 1, 1);
        setActuatorPauseMode(1, 1, 1);
    } else {
        setActuatorMuteMode(1, 0, 1);
        setActuatorPauseMode(1, 0, 1);
    }

    gameStatus.stage = 0;

    switch (gameStatus.mode) {
    case HITORI_DE_PUZZLE:
    case CPU_TAISEN:
    case FUTARI_DE_TAISEN:
        initPlayFirst2(&gameStatus);
        initStageFirst2(&gameStatus);
        initRoundFirst2(&gameStatus);
        gameStatus.inRetry = 1;

        calcBgmKind(&playingBgmCode, -1);
        startBgmInGame(playingBgmCode);
        gameStatus.roundReadyFg = 1;

        if (gameStatus.mode == FUTARI_DE_TAISEN) {
            setGameDispStat(GD_VSBOARD, GDS_GO);
            setGameDispStat(GD_VSCOUNT, GDS_GO);
        }

        gameStatus.pauseEnable = 1;
        gameStatus.gameExitFg = 0;

        while (1) {
            long padj = inkeyP[0]->just;

            if (PADcancel & padj) {
                stopAllActuator(0);
                stopAllActuator(1);
                stopBgm(playingBgmCode);
                playingBgmCode = 0;
                sound_alloc_p = commonSoundAllocP;
                se_off(0, -1);
                ttDelayTask(1);
                updateRound(&gameStatus);
                updateStage(&gameStatus);
                updatePlay(&gameStatus);
                break;
            }

            if (gameStatus.lineOverFg) {
                useFont(&game_font);
                color(pFont->cols[COL_BLUE]);
                if (resolution == HI_RESO) {
                    LOCATE(320 / pFont->fx - (strlen("GAME OVER") >> 1), 448 / pFont->fy / 2);
                } else {
                    LOCATE(160 / pFont->fx - (strlen("GAME OVER") >> 1), 224 / pFont->fy / 2);
                }
                pstr("GAME OVER");
            }

            playRoundCommon(&gameStatus);

            gameStatus.roundTimer++;
            ttDelayTask(1);
        }

        gameStatus.pauseEnable = 0;
        break;
    }
}

static const SelectTestMenu modeSelectTestMenu[] = {
    { "hitori de puzzle", 0 },
    { "CPU taisen", 1 },
    { "futari de taisen", 2 }
};

static const SelectTestMenu typeSelectTestMenu[] = {
    { "wide", 0 },
    { "middle", 1 },
    { "normal", 2 }
};

static const SelectTestMenu submodeSelectHITORITestMenu[] = {
    { "training", 0 },
    { "normal", 1 },
    { "classic", 2 }
};

static const SelectTestMenu submodeSelectFUTARITestMenu[] = {
    { "normal", 1 },
    { "expert", 3 }
};

/*
================
modeSelectTest
================
*/
static void modeSelectTest(GameStatus *gs)
{
    int cursor_pos = 0;

    gs->umode = ((int) inkeyP[0]->rawData >> 3) & 1;

    while (1) {
        int i;
        long padj;

        padj = (unsigned int) (inkeyP[0]->just | inkeyP[0]->repeat);

        if (PADdetermine & padj) {
            break;
        }
        if (padj & 0x1000) {
            cursor_pos--;
        }
        if (padj & 0x4000) {
            cursor_pos++;
        }
        if (cursor_pos < 0) {
            cursor_pos = 0;
        }
        if (cursor_pos >= 3U) {
            cursor_pos = 2;
        }
        useFont(&normal_font);
        color(pFont->cols[COL_WHITE]);
        LOCATE(4, 4);
        if (gs->umode == UM_NORMAL) {
            pstr("SELECT MODE");
        } else {
            pstr("SELECT UMODE");
        }

        LOCATE(4, cursor_pos + 6);
        pstr(">");

        for (i = 0; i < 3U; i++) {
            LOCATE(5, i + 6);
            pstr(modeSelectTestMenu[i].name);
        }

        ttDelayTask(1);
    }

    gs->mode = modeSelectTestMenu[cursor_pos].mode;

    ttDelayTask(1);

    if (gs->mode == HITORI_DE_PUZZLE) {
        cursor_pos = 0;

        while (1) {
            int i;
            long padj;

            padj = (unsigned int) (inkeyP[0]->just | inkeyP[0]->repeat);

            if (PADdetermine & padj) {
                break;
            }
            if (padj & 0x1000) {
                cursor_pos--;
            }
            if (padj & 0x4000) {
                cursor_pos++;
            }
            if (cursor_pos < 0) {
                cursor_pos = 0;
            }
            if (cursor_pos >= 3U) {
                cursor_pos = 2;
            }
            useFont(&normal_font);

            LOCATE(4, 4);
            pstr("SELECT SUBMODE");

            LOCATE(4, cursor_pos + 6);
            pstr(">");

            for (i = 0; i < 3U; i++) {
                LOCATE(5, i + 6);
                pstr(submodeSelectHITORITestMenu[i].name);
            }

            ttDelayTask(1);
        }

        gs->submode = submodeSelectHITORITestMenu[cursor_pos].mode;
    } else {
        cursor_pos = 0;

        while (1) {
            int i;
            long padj;

            padj = (unsigned int) (inkeyP[0]->just | inkeyP[0]->repeat);

            if (PADdetermine & padj) {
                break;
            }
            if (padj & 0x1000) {
                cursor_pos--;
            }
            if (padj & 0x4000) {
                cursor_pos++;
            }
            if (cursor_pos < 0) {
                cursor_pos = 0;
            }
            if (cursor_pos >= 2U) {
                cursor_pos = 1;
            }
            useFont(&normal_font);

            LOCATE(4, 4);
            pstr("SELECT SUBMODE");

            LOCATE(4, cursor_pos + 6);
            pstr(">");

            for (i = 0; i < 2U; i++) {
                LOCATE(5, i + 6);
                pstr(submodeSelectFUTARITestMenu[i].name);
            }

            ttDelayTask(1);
        }

        gs->submode = submodeSelectFUTARITestMenu[cursor_pos].mode;
    }

    ttDelayTask(1);

    if (gs->mode == HITORI_DE_PUZZLE) {
        int maxZone = getMaxZone(gs->mode, gs->submode) - 1;

        cursor_pos = 0;

        while (1) {
            int i;    // unused in the original as well
            long padj;

            padj = (unsigned int) (inkeyP[0]->just | inkeyP[0]->repeat);

            if (PADdetermine & padj) {
                break;
            }
            if (padj & 0x1000) {
                cursor_pos++;
            }
            if (padj & 0x4000) {
                cursor_pos--;
            }
            if (cursor_pos < 0) {
                cursor_pos = 0;
            }
            if (cursor_pos > maxZone) {
                cursor_pos = maxZone;
            }
            useFont(&normal_font);

            LOCATE(4, 4);
            pstr("SELECT ZONE");
            LOCATE(5, 6);
            if (maxZone) {
                sprintf(c, "ZONE %c (A-%c selectable)", cursor_pos + 65, maxZone + 65);
                pstr(c);
            } else {
                sprintf(c, "ZONE %c (only A selectable)", cursor_pos + 65);
                pstr(c);
            }
            ttDelayTask(1);
        }

        gs->zone = cursor_pos;
    }

    ttDelayTask(1);
    {
        int maxRound = getMaxRound(gs->mode, gs->submode) - 1;

        cursor_pos = 0;

        while (1) {
            int i;    // unused in the original as well
            long padj;

            padj = (unsigned int) (inkeyP[0]->just | inkeyP[0]->repeat);

            if (PADdetermine & padj) {
                break;
            }
            if (padj & 0x1000) {
                cursor_pos++;
            }
            if (padj & 0x4000) {
                cursor_pos--;
            }
            if (cursor_pos < 0) {
                cursor_pos = 0;
            }
            if (cursor_pos > maxRound) {
                cursor_pos = maxRound;
            }
            useFont(&normal_font);

            LOCATE(4, 4);
            pstr("SELECT ROUND");
            LOCATE(5, 6);
            if (maxRound) {
                sprintf(c, "ROUND %d (1-%d selectable)", cursor_pos + 1, maxRound + 1);
                pstr(c);
            } else {
                sprintf(c, "ROUND %d (only 1 selectable)", cursor_pos + 1);
                pstr(c);
            }
            ttDelayTask(1);
        }

        gs->round = cursor_pos;
    }

    ttDelayTask(1);
    {
        int maxBubble = bubbleSetDtQ - 1;

        cursor_pos = 0;

        while (1) {
            int i;    // unused in the original as well
            long padj;

            padj = (unsigned int) (inkeyP[0]->just | inkeyP[0]->repeat);

            if (PADdetermine & padj) {
                break;
            }
            if (padj & 0x1000) {
                cursor_pos++;
            }
            if (padj & 0x4000) {
                cursor_pos--;
            }
            if (cursor_pos < 0) {
                cursor_pos = 0;
            }
            if (cursor_pos > maxBubble) {
                cursor_pos = maxBubble;
            }
            useFont(&normal_font);

            LOCATE(4, 4);
            pstr("SELECT BUBBLE");
            LOCATE(5, 6);
            if (maxBubble) {
                sprintf(c, "BUBBLE %d (1-%d selectable)", cursor_pos + 1, maxBubble + 1);
                pstr(c);
            } else {
                sprintf(c, "BUBBLE %d (only 1 selectable)", cursor_pos + 1);
                pstr(c);
            }
            ttDelayTask(1);
        }

        gs->ballSet = cursor_pos;
    }
}

/*
================
gameover0

Saves, and waits for that at least a second.
================
*/
static void gameover0(void)
{
    int i;

    saveCard();

    for (i = 0; i < 60 || saveTaskFlag != -1; i++) {
        ttDelayTask(1);
    }

    gameStatus.umode = UM_NORMAL;
}

/*
================
initPlayFirst
================
*/
static void initPlayFirst(GameStatus *gs)
{
    gs->stage = 0;

    switch (gs->mode) {
    case HITORI_DE_PUZZLE:
        gs->frameeSet = gs->stage;
        break;
    case CPU_TAISEN:
    case FUTARI_DE_TAISEN:
        gs->frameeSet = 1;
        gs->zone = 3;
        break;
    }
    initPlayFirst2(gs);
}

/*
================
initPlayFirst2
================
*/
static void initPlayFirst2(GameStatus *gs)
{
    int side;

    backBasePointer = basePointer;

    loadBubbleRom(&ballRc, gs->ballSet);

    initGameDisp();

    playBasePointer = basePointer;

    switch (gs->mode) {
    case HITORI_DE_PUZZLE:
        pl[0].continueCount = 0;
        pl[0].score = 0;
        if (gameStatus.isDemo == 0) {
            gs->isChain = gs->isExtraChain;
            gs->isExtraChain = 0;
        } else {
            gs->isChain = 0;
        }
        break;
    case FUTARI_DE_TAISEN:
        for (side = 0; side < 2; side++) {
            pl[side].score = pl[side].continueCount = 0;
            gs->vsTotalWin[side] = 0;
            gs->vsWin[side] = 0;
            gs->totalVsRound = 0;
        }
        initTaisenResult();
        break;
    case CPU_TAISEN:
        for (side = 0; side < 2; side++) {
            pl[side].score = pl[side].continueCount = 0;
            gs->vsTotalWin[side] = 0;
            gs->vsWin[side] = 0;
        }

        gs->totalVsRound = 0;
        gs->isChain = 0;
        break;
    }

    gameStatus.inRetry = 0;
}

/*
================
initStageFirst
================
*/
static void initStageFirst(GameStatus *gs)
{
    gs->round = 0;
    initStageFirst2(gs);
}

/*
================
initStageFirst2
================
*/
static void initStageFirst2(GameStatus *gs)
{
    int bp;

    bp = basePointer;
    if (gameStatus.mode == HITORI_DE_PUZZLE) {
        InitBG(gs->zone, &basePointer);
    }
    loadFrameeRom(&frameControl, gs->mode, gs->zone);
    stageBasePointer = basePointer;
}

/*
================
initRoundFirst
================
*/
static void initRoundFirst(GameStatus *gs)
{
    initRoundFirst2(gs);
}

/*
================
initRoundFirst2
================
*/
static void initRoundFirst2(GameStatus *gs)
{
    int side;

    gs->lineOverFg = 0;
    gs->roundClearFg = 0;
    gs->roundTimer = 0;
    gs->roundReadyFg = 0;
    gs->okReadyGo = 0;

    if (gameStatus.mode == CPU_TAISEN) {
        InitBG(gs->round, &basePointer);
    }
    if (gameStatus.mode == FUTARI_DE_TAISEN && gs->round == 0) {
        InitBG(gs->zone, &basePointer);
    }
    switch (gs->mode) {
    case HITORI_DE_PUZZLE:
        gs->mapdata = getMapData(gs->umode, gs->mode, gs->submode, gs->zone, gs->round);
        setGameStatus(gs, gs->mapdata);
        loadHFrameeRom(&frameControl, gs->htype);
        initField(0, field, gs->mode, gs->type, 0, gs->mapdata, gs->frameeSet);
        initPlayer(pl, field, 0, gs->mapdata, 0);
        setLoadCharSE(gameStatus.charSeType, pl[0].type, -1, 1, gameStatus.charSeRc, gameStatus.charSeRCode);
        break;
    case CPU_TAISEN:
    case FUTARI_DE_TAISEN:
        gs->mapdata = getMapData(gs->umode, gs->mode, gs->submode, gs->zone, gs->round);
        setGameStatus(gs, gs->mapdata);
        if (gs->mode == CPU_TAISEN) {
            pl[1].type = roundCpuPlayer[gs->round];
        }
        pl[0].op = &pl[1];
        pl[1].op = pl;

        loadHFrameeRom(&frameControl, gs->htype);

        for (side = 0; side < 2; side++) {
            initField(side, &field[side], gs->mode, gs->type, side, gs->mapdata, gs->frameeSet);
            initPlayer(&pl[side], &field[side], side, gs->mapdata, gameStatus.mode == CPU_TAISEN && side);
            if (gs->mode == CPU_TAISEN && side == 1) {
                pl[side].cw = (struct CPU_WORK *) initCPU(&pl[side]);
            }
        }
        setLoadCharSE(gameStatus.charSeType, pl[0].type, pl[1].type, 1, gameStatus.charSeRc, gameStatus.charSeRCode);
        break;
    }

    if (gs->rtype) {
        SE_ON(SE_CONVEYOR_MOVE);
    }

    initControlBgmTempo();

    roundBasePointer = basePointer;
}

/*
================
updateRound

Frees what belongs to a round.
================
*/
static void updateRound(GameStatus *gs)
{
    int side;

    if (gs->mode == CPU_TAISEN) {
        FreeBG();
    }
    if (gs->mode == FUTARI_DE_TAISEN && (gameStatus.vsWin[0] == gameConfig.vsRoundNum
            || gameStatus.vsWin[1] == gameConfig.vsRoundNum || gameStatus.isDemo)) {
        FreeBG();
    }
    switch (gs->mode) {
    case HITORI_DE_PUZZLE:
        freeField(field);
        freePlayer(pl);
        if (gs->htype >= 0) {
            freeHFrameeRom(&frameControl);
        }
        break;
    case CPU_TAISEN:
    case FUTARI_DE_TAISEN:
        for (side = 0; side < 2; side++) {
            freeField(&field[side]);
            freePlayer(&pl[side]);
        }
        if (gs->htype >= 0) {
            freeHFrameeRom(&frameControl);
        }
        setGameDispStat(GD_VSBOARD, GDS_EXIT);
        setGameDispStat(GD_VSCOUNT, GDS_EXIT);
        break;
    }

    freeCharSE(gameStatus.charSeType, gameStatus.charSeRc, gameStatus.charSeRCode);
    basePointer = stageBasePointer;

    gs->round++;
}

/*
================
checkStageExit
================
*/
static int checkStageExit(GameStatus *gs)
{
    if (gs->mode == HITORI_DE_PUZZLE && gs->submode && gs->round > 4) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
updateStage
================
*/
static void updateStage(GameStatus *gs)
{
    if (gameStatus.mode == HITORI_DE_PUZZLE) {
        FreeBG();
    }
    basePointer = playBasePointer;

    if (gameStatus.mode == HITORI_DE_PUZZLE) {
        gs->stage++;

        gs->frameeSet = gs->zone;
    }

    freeFrameeRom(&frameControl);
}

/*
================
checkPlayExit
================
*/
static int checkPlayExit(GameStatus *gs)
{
    if (gs->stage >= 6) {
        return 1;
    } else {
        return 0;
    }
}

/*
================
updatePlay
================
*/
static void updatePlay(GameStatus *gs)
{
    freeBubbleRom(&ballRc, gs->ballSet);
    exitGameDisp();
    basePointer = backBasePointer;
}

/*
================
playRoundCommon

One frame of a round. While something loads, playDelayFunc calls it.
================
*/
static void playRoundCommon(GameStatus *gs)
{
    switch (gs->mode) {
    case HITORI_DE_PUZZLE:
        if (gameStatus.isDemo == 0) {
            setPadmap(0);
        } else {
            setDefaultPadmap(0);
        }
        goPlayer(pl);
        DispBG();
        goField(field);
        dispRound(gs);
        dispScore(pl);
        dispPointer(pl);
        controlBgmTempo();
        break;
    case CPU_TAISEN:
    case FUTARI_DE_TAISEN:
        if (gs->mode == CPU_TAISEN) {
            if (gameStatus.okReadyGo) {
                setPadmap(1);
                cpu_main((CPU_WORK *) pl[1].cw);
            } else {
                setSlavePad(1, 0);
            }
        }
        if (gameStatus.isDemo == 0) {
            setPadmap(0);
        } else {
            setDefaultPadmap(0);
        }
        goPlayer(pl);
        if (gameStatus.isDemo == 0) {
            setPadmap(1);
        } else {
            setDefaultPadmap(1);
        }
        goPlayer(&pl[1]);
        DispBG();
        dispDamage(pl);
        dispDamage(&pl[1]);
        goField(field);
        goField(&field[1]);
        dispRound(gs);
        if (gs->mode == FUTARI_DE_TAISEN) {
            dispScore(pl);
            dispScore(&pl[1]);
        } else if (gs->mode == CPU_TAISEN) {
            dispScore(pl);
        }
        dispPointer(pl);
        dispPointer(&pl[1]);
        controlBgmTempo();
        break;
    }

    if (0) {    // the size of the bubbles for the hit test, by the pad
        long padrj = (unsigned int) (inkeyP[0]->just | inkeyP[0]->repeat);

        if (padrj & 0x10) {
            BUBBLE_HSIZE2++;
        }
        if (padrj & 0x40) {
            BUBBLE_HSIZE2--;
        }
        if (BUBBLE_HSIZE2 <= 0) {
            BUBBLE_HSIZE2 = 1;
        }
        useFont(&normal_font);
        color(pFont->cols[COL_WHITE]);
        LOCATE(4, 4);
        sprintf(c, "BUBBLE HIT SIZE:%d", BUBBLE_HSIZE2);
        pstr(c);
    }

    if (gameStatus.isDemo) {
        dispSmallTitle();
    }
}

/*
================
setGameStatus
================
*/
static void setGameStatus(GameStatus *gs, u_char *mapdata)
{
    int ft;

    ft = *calcMapdata_FT(mapdata);

    gs->type = ft & 3;

    if ((gs->rtype = (ft & 0xC0) >> 6) == 3) {
        gs->rtype = 0;
        gs->htype = (ft & 0x3C) >> 2;
    } else {
        gs->htype = -1;
    }

    gs->ismall = calcNextBubbleByMapdata(mapdata, 0) == -2;
}

/*
================
continueTask

Asks whether to go on, and counts down.
================
*/
static void continueTask(void)
{
    int i;
    int yesno = 0;
    ContinueShade continueShade[2];
    ContinueShade *cs0 = continueShade;
    ContinueShade *cs1;
    int first;

    cs1 = &continueShade[1];
    first = 1;

    gameStatus.inContinue = 1;

    seq_volume(playSeq, -4096, 50);

    cs0->prio = PRIO_CONTINUESHADE;
    cs1->prio = PRIO_CONTINUESHADE2;

    for (i = 0; i < 61; i++) {
        if (i == 55) {
            stopBgm(playingBgmCode);
            playingBgmCode = 0;
        }
        cs0->alpha = (int) (cosf(i * 3.1415927f / 60.0f) * 32.0f + 96.0f);
        dispContinueShade(cs0);
        ttDelayTask(1);
    }

    cs = cs0;
    transDelayFunc = dispContinueShade0;
    playingBgmCode = BGM_CONTINUE;
    startBgmSecond(playingBgmCode);
    transDelayFunc = nowLoading;

    for (i = 0; i < 6; i++) {
        dispContinueShade(cs0);
        ttDelayTask(1);
    }

    while (1) {
        int qyesno = yesno;
        int yes_color;
        long padj;

        padj = inkeyP[0]->just | (gameStatus.mode == FUTARI_DE_TAISEN ? inkeyP[1]->just : 0);

        if ((PADdetermine & padj) && first == 0) {
            SE_ON(SE_DETERMINE);
            break;
        }

        first = 0;

        if (padj & 0x8000) {
            yesno = 0;
        }
        if (padj & 0x2000) {
            yesno = 1;
        }
        if (yesno != qyesno) {
            SE_ON(SE_CURSOR);
        }
        useFont(&game_font);
        color(pFont->cols[COL_RED]);
        if (resolution == HI_RESO) {
            LOCATE(320 / pFont->fx - (strlen("CONTINUE?") >> 1), 5);
        } else {
            LOCATE(160 / pFont->fx - (strlen("CONTINUE?") >> 1), 5);
        }
        pstrZ("CONTINUE?", PRIO_CONTINUEFONT);

        yes_color = (frame & 3) < 2 ? COL_PURPLE : COL_GREEN;

        if (yesno == 0) {
            color(pFont->cols[yes_color]);
        } else {
            color(pFont->cols[COL_BLUE]);
        }
        if (resolution == HI_RESO) {
            LOCATE(320 / pFont->fx - (strlen("YES   ") >> 1), 7);
        } else {
            LOCATE(160 / pFont->fx - (strlen("YES   ") >> 1), 7);
        }
        pstrZ("YES   ", PRIO_CONTINUEFONT);
        if (yesno == 1) {
            color(pFont->cols[yes_color]);
        } else {
            color(pFont->cols[COL_BLUE]);
        }
        if (resolution == HI_RESO) {
            LOCATE(320 / pFont->fx - (strlen("    NO") >> 1), 7);
        } else {
            LOCATE(160 / pFont->fx - (strlen("    NO") >> 1), 7);
        }
        pstrZ("    NO", PRIO_CONTINUEFONT);

        dispContinueShade(cs0);
        ttDelayTask(1);
    }

    stopBgm(playingBgmCode);
    playingBgmCode = 0;

    if (gameStatus.mode == HITORI_DE_PUZZLE) {
        for (i = 0; i < 31; i++) {
            if (i == 30) {
                gameStatus.continueResult = yesno == 0 ? GS_CONT_YES : GS_CONT_NO;
            }
            cs1->alpha = (int) (cosf(i * 3.1415927f / 30.0f) * 64.0f + 64.0f);
            dispContinueShade(cs0);
            dispContinueShade(cs1);
            ttDelayTask(1);
        }
    } else {
        for (i = 0; i < 61; i++) {
            if (i == 60) {
                gameStatus.continueResult = yesno == 0 ? GS_CONT_YES : GS_CONT_NO;
            }
            cs0->alpha = (int) (cosf(i * 3.1415927f / 60.0f) * -32.0f + 96.0f);
            dispContinueShade(cs0);
            ttDelayTask(1);
        }
    }

    gameStatus.inContinue = 0;
}

/*
================
dispContinueShade0
================
*/
void dispContinueShade0(void)
{
    dispContinueShade(cs);
}

/*
================
dispContinueShade
================
*/
void dispContinueShade(ContinueShade *cs)
{
    int prims;

    prims = setDefaultEnv(shadeOTP);
    prims += setSemiTrans0(shadeOTP, cs->semi, SEMI_HALF, cs->alpha);
    prims += ttPutMonoSprite(shadeOTP, cs->shade, 0x80000000, -320, -224, cs->prio, 640, 448, 64);
    ttAdd2OTZ(shadeOTZP, cs->prio, prims);
}

/*
================
dispRound
================
*/
static void dispRound(GameStatus *gs)
{
    int length;

    useFont(&game_font);
    if (gs->mode == HITORI_DE_PUZZLE) {
        color(pFont->cols[COL_RED]);
        sprintf(c, "ROUND %c%d", gs->zone != 26 ? gs->zone + 65 : 63, gs->round + 1);
        length = calcFontStrlen(c);
        locate(-length / 2, -3456);
        pstr(c);
    } else if (gs->mode == CPU_TAISEN) {
        color(pFont->cols[COL_RED]);
        sprintf(c, "ROUND %2d", gs->round + 1);
        length = calcFontStrlen(c);
        locate(-length / 2, -3456);
        pstr(c);
    }
}

int setLoadCharSETbl[][3] = {
    { 9, 20, -1 },
    { 2, 13, -1 },
    { 5, 16, -1 },
    { 0, 11, -1 },
    { 3, 14, -1 },
    { 7, 18, -1 },
    { 1, 12, -1 },
    { 6, 17, -1 },
    { 4, 10, 15 },
    { 8, 19, -1 }
};

/*
================
setLoadCharSE

Loads the voices of the characters in play.
================
*/
void setLoadCharSE(int *type, int plk1, int plk2, int s, RomCtrl **rc, int *r_code)
{
    int i;
    int id = 0;

    if (plk1 != -1) {
        for (i = 0; i < 3; i++) {
            if (setLoadCharSETbl[plk1][i] >= 0) {
                type[id++] = setLoadCharSETbl[plk1][i];
            }
        }
    }
    if (plk2 != -1) {
        for (i = 0; i < 3; i++) {
            if (setLoadCharSETbl[plk2][i] >= 0) {
                type[id++] = setLoadCharSETbl[plk2][i];
            }
        }
    }
    type[id] = -1;

    loadCharSE(type, s, rc, r_code);

    for (i = 0; i < 21; i++) {
        gameStatus.vbank[i] = -1;
    }
    for (i = 0; type[i] != -1; i++) {
        gameStatus.vbank[type[i]] = r_code[i];
    }
}

/*
================
loadCharSE
================
*/
void loadCharSE(int *type, int s, RomCtrl **rc, int *r_code)
{
    int code = 20;

    if (s) {
        sound_alloc_p = commonSoundAllocP;
    }
    while (*type >= 0) {
        int ct = *type;

        initRomCtrl((RomFile *) char_sa[ct][0], rc);
        loadRomFile((RomFile *) char_sa[ct][0], NULL, *rc);
        se_malloc(ct, &sound[code], char_sa, *rc);

        *r_code++ = code;

        type++;
        rc++;
        code++;
    }

    *r_code++ = -1;
}

/*
================
freeCharSE
================
*/
void freeCharSE(int *type, RomCtrl **rc, int *r_code)
{
    while (*r_code >= 0) {
        int ct = *type;

        se_free(&sound[*r_code]);
        freeRomCtrl((RomFile *) char_sa[ct][0], rc);
        freeAllRacFile((RomFile *) char_sa[ct][0]);

        type++;
        rc++;
        r_code++;
    }
}

/*
================
loadBgm
================
*/
void loadBgm(int type, int s)
{
    switch (s) {
    case 0:
        sound_alloc_p2 = sound_alloc_p;
        break;
    case 1:
        sound_alloc_p = sound_alloc_p2;
        break;
    case 2:
        sound_alloc_p = commonSoundAllocP;
        break;
    }

    initRomCtrl((RomFile *) seqTbl[type][0], &bgmRc);
    loadRomFile((RomFile *) seqTbl[type][0], NULL, bgmRc);
    se_malloc(type, &sound[VAB_BGM], seq_sa, bgmRc);
    seq_malloc(type, sequence, sound, bgmRc);
}

/*
================
freeBgm
================
*/
void freeBgm(int type)
{
    se_free(&sound[VAB_BGM]);
    seq_free(sequence);
    freeRomCtrl((RomFile *) seqTbl[type][0], &bgmRc);
    freeAllRacFile((RomFile *) seqTbl[type][0]);
}

/*
================
startBgmSecond
================
*/
void startBgmSecond(int type)
{
    startBgm0(type, 1);
}

/*
================
startBgm
================
*/
void startBgm(int type)
{
    startBgm0(type, 2);
}

/*
================
startBgmInGame
================
*/
void startBgmInGame(int type)
{
    startBgm0(type, 0);
}

/*
================
startBgm0
================
*/
static void startBgm0(int type, int s)
{
    loadBgm(type, s);
    seq_on(type, 1, playSeq, sequence);
}

/*
================
stopBgm
================
*/
void stopBgm(int type)
{
    freeBgm(type);
    playSeq[0].exit_req = 1;
}

/*
================
pauseBgm
================
*/
void pauseBgm(void)
{
    seq_pause(playSeq);
}

/*
================
restartBgm
================
*/
void restartBgm(void)
{
    seq_restart(playSeq);
}

/*
================
hurryupBgm
================
*/
void hurryupBgm(void)
{
    seq_tempo(playSeq, playSeq[0].defaultTempo + 25, 16);
}

/*
================
hurrydownBgm
================
*/
void hurrydownBgm(void)
{
    seq_tempo(playSeq, 0, 16);
}

/*
================
initKrand
================
*/
void initKrand(short newSeed)
{
    krandSeed = newSeed;
}

/*
================
krand

The random numbers of the game, 15 bits.
================
*/
short krand(void)
{
    register unsigned short w;

    w = (krandSeed ^ 0x9630) - 25939;
    krandSeed = ((w & 0xC000) >> 14) + (w << 2);
    return krandSeed & 0x7FFF;
}

/*
================
playDelayFunc
================
*/
void playDelayFunc(void)
{
    playRoundCommon(&gameStatus);
}

int nowLoadingTrig = 0;

int nowLoadingCalledFrame = -1;

int nowLoadingClock = 0;

int nowLoadingRunning = 0;

int nowLoadingClockDirection = 0;

int nowLoadingR = 0;

/*
================
nowLoading
================
*/
void nowLoading(void)
{
    nowLoadingTrig = 1;
}

/*
================
nowLoadingTask
================
*/
void nowLoadingTask(int param)
{
    ttKRSPRITE _spr[2];
    ttKRSPRITE *spr;
    ttTIM2_ENV _env[2];
    ttTIM2_ENV *env;

    env = _env;
    ttMakeTIM2Env(baseRc[Rom_rxrom_tim_loading0_tm2].w, env);
    env->info.tex01.TFX = env->info.tex01e1.TFX = 0;

    env = &_env[1];
    ttMakeTIM2Env(baseRc[Rom_rxrom_tim_loading1_tm2].w, env);
    env->info.tex01.TFX = env->info.tex01e1.TFX = 0;

    spr = _spr;
    spr->prim = 0;
    spr->alpha = 128;
    spr->u0 = spr->v0 = 0;

    spr->u1 = 2048;
    spr->v1 = 2048;
    spr->xSize = spr->u1 - spr->u0;
    spr->ySize = spr->v1 - spr->v0;

    spr++;
    spr->prim = 0;
    spr->alpha = 128;
    spr->u0 = spr->v0 = 0;

    spr->u1 = 1536;
    spr->v1 = 1536;
    spr->xSize = spr->u1 - spr->u0;
    spr->ySize = spr->v1 - spr->v0;

    while (1) {
        if (nowLoadingTrig) {
            if (nowLoadingRunning == 0) {
                nowLoadingRunning = 1;
                nowLoadingClock = 0;
                nowLoadingClockDirection = 1;
            }
            nowLoadingLeftTime = 10;
        } else if (nowLoadingLeftTime) {
            nowLoadingLeftTime--;
            if (nowLoadingLeftTime == 0) {
                nowLoadingClockDirection = -1;
            }
        }

        if (nowLoadingRunning) {
            int xp;
            int yp;
            int prims;

            prims = setDefaultEnv(shadeOTP);

            xp = (int) (cosf(nowLoadingClock * 3.1415927f / 1048576.0f) * 2048.0f + 6144.0f);
            yp = (int) (cosf(nowLoadingClock * 3.1415927f / 1048576.0f) * 256.0f + 2816.0f);

            prims += ttPutKRSprite(shadeOTP, _spr, xp, yp, PRIO_NOWLOADING, nowLoadingR, (_spr[0].xSize / 2),
                    (_spr[0].ySize / 2), _env);
            prims += ttPutKRSprite(shadeOTP, &_spr[1], xp, yp, PRIO_NOWLOADING, nowLoadingR * 2, (_spr[1].xSize / 2),
                    (_spr[1].ySize / 2), &_env[1]);

            ttAdd2OTZ(shadeOTZP, PRIO_NOWLOADING, prims);

            nowLoadingR -= 6990;
        }

        if (nowLoadingClockDirection == 1) {
            if ((nowLoadingClock += 21845) >= 0x100000) {
                nowLoadingClock = 0x100000;
            }
        } else if (nowLoadingClockDirection == -1) {
            if ((nowLoadingClock -= 21845) < 0) {
                nowLoadingRunning = 0;
            }
        }
        nowLoadingTrig = 0;

        ttDelayTask(1);
    }
}

int HITORI_DE_PUZZLE_BGM_CODE[] = { BGM_GAME1, BGM_GAME2, BGM_GAME4 };

int TAISEN_BGM_CODE[] = { BGM_TAISEN2, BGM_TAISEN3 };

/*
================
calcBgmKind

Chooses the music of the next rounds at random, or number exc of the list.
================
*/
static void calcBgmKind(int *code, int exc)
{
    int c;

    switch (gameStatus.mode) {
    case HITORI_DE_PUZZLE:
        *code = HITORI_DE_PUZZLE_BGM_CODE[c = ((rand() & 0x7FFF) * 3) >> 15];
        if (exc >= 0) {
            *code = HITORI_DE_PUZZLE_BGM_CODE[exc];
        }
        break;
    case CPU_TAISEN:
    case FUTARI_DE_TAISEN:
        *code = TAISEN_BGM_CODE[c = ((rand() & 0x7FFF) * 2) >> 15];
        if (exc >= 0) {
            *code = TAISEN_BGM_CODE[exc];
        }
        break;
    }
}

/*
================
initControlBgmTempo
================
*/
static void initControlBgmTempo(void)
{
    if (gameStatus.mode == HITORI_DE_PUZZLE) {
        gameStatus.isHurry = getFieldCondition(field);
    } else {
        gameStatus.isHurry = getFieldCondition(field) | getFieldCondition(&field[1]);
    }
}

/*
================
controlBgmTempo
================
*/
static void controlBgmTempo(void)
{
    int isHurry;

    if (!(playingBgmCode && playingBgmCode != BGM_GAME2)) {
        return;
    }
    if (gameStatus.mode == HITORI_DE_PUZZLE) {
        isHurry = getFieldCondition(field);
    } else {
        isHurry = getFieldCondition(field) | getFieldCondition(&field[1]);
    }

    switch ((isHurry == -1 ? 2 : 0) + (gameStatus.isHurry == -1)) {
    case 0:
        break;
    case 1:
        hurrydownBgm();
        break;
    case 2:
        hurryupBgm();
        break;
    case 3:
        break;
    }
    gameStatus.isHurry = isHurry;
}

/*
================
initTaisenResult
================
*/
static void initTaisenResult(void)
{
    int side;
    int w_l;
    int ch;

    for (side = 0; side < 2; side++) {
        for (w_l = 0; w_l < 2; w_l++) {
            for (ch = 0; ch < 10; ch++) {
                gameStatus.FUTARI_DE_TAISEN_result[side][w_l][ch] = 0;
            }
        }
    }
}

/*
================
setTaisenResult
================
*/
static void setTaisenResult(void)
{
    gameStatus.FUTARI_DE_TAISEN_result[0][1 - gameStatus.loser][pl[0].type]++;
    gameStatus.FUTARI_DE_TAISEN_result[1][gameStatus.loser][pl[1].type]++;
}

/*
================
initCheckSoftReset
================
*/
static void initCheckSoftReset(void)
{
    softResetTimer = 120;
}

/*
================
checkSoftReset

Start and select together, held for two seconds, end the game.
================
*/
static void checkSoftReset(void)
{
    long pad1 = inkeyP[0]->rawData;
    long pad2 = gameStatus.mode == FUTARI_DE_TAISEN ? inkeyP[1]->rawData : 0;

    if ((pad1 & 0x900) == 0x900 || (pad2 & 0x900) == 0x900) {
        softResetTimer--;

        if (softResetTimer < 0) {
            gameStatus.gameExitFg = 1;
        }
    } else {
        softResetTimer = 120;
    }
}
