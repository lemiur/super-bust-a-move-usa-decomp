// game.c -- the order of title, demos and rankings, and the logos

#include "common.h"
#include "title.h"

static void ranking1(void);
static void ranking2(void);

int playStartFg;
int playDemoMode;
int playingFg;

/*
================
ranking1
================
*/
static void ranking1(void)
{
    startRanking(0);
}

/*
================
ranking2
================
*/
static void ranking2(void)
{
    startRanking(1);
}

static FUNC_TBL game_func[] = {
    { 0, (int) dispTitle },
    { 0, (int) playDemo1 },
    { 0, (int) ranking1 },
    { 0, (int) dispTitle },
    { 0, (int) playDemo2 },
    { 0, (int) ranking2 },
    { 1, 0 }
};

/*
================
game

Goes through game_func again and again. A place that can start the game sets playStartFg; an entry with a mode says
where to go on.
================
*/
void game(void)
{
    int mode = 0;

    playDemoMode = 0;
    playingFg = 0;

    ttDelayTask(60);

    while (1) {
        if (game_func[mode].mode) {
            mode = game_func[mode].func;
            playDemoMode = 1 - playDemoMode;
            continue;
        }
        playStartFg = 0;
        ((void (*)(void)) game_func[mode].func)();

        if (playStartFg || gameStatus.gameExitFg) {
            mode = 0;
            continue;
        }
        mode++;
    }
}

/*
================
dispAccLogo
================
*/
void dispAccLogo(void)
{
    int i;
    ttKSPRITE _spr;
    ttKSPRITE *spr;
    ttTIM2_ENV _env;
    ttTIM2_ENV *env;

    spr = &_spr;
    env = &_env;

    spr->prim = 0;
    spr->alpha = 128;
    spr->u0 = spr->v0 = 0;
    spr->u1 = 10240;
    spr->v1 = 8192;
    spr->xSize = spr->u1 - spr->u0;
    spr->ySize = spr->v1 - spr->v0;
    ttMakeTIM2Env(baseRc[Rom_rxrom_tim_acclaim_tm2].w, env);

    for (i = 0; i < 30; i++) {
        ttDelayTask(1);
    }

    for (i = 0; i < 300; i++) {
        int prims;    // unused in the original as well

        setDefaultEnv(mainOTP);
        ttPutKSprite(mainOTP, spr, -(spr->xSize / 2), -(spr->ySize / 2), 0, env);

        ttDelayTask(1);
    }

    for (i = 0; i < 30; i++) {
        ttDelayTask(1);
    }
}

/*
================
dispLegal
================
*/
void dispLegal(void)
{
    int i;
    ttKSPRITE _spr;
    ttKSPRITE *spr;
    ttTIM2_ENV _env;
    ttTIM2_ENV *env;

    spr = &_spr;
    env = &_env;

    spr->prim = 0;
    spr->alpha = 128;
    spr->u0 = spr->v0 = 0;
    spr->u1 = 10240;
    spr->v1 = 8192;
    spr->xSize = spr->u1 - spr->u0;
    spr->ySize = spr->v1 - spr->v0;
    ttMakeTIM2Env(baseRc[Rom_rxrom_tim_regal_tm2].w, env);

    for (i = 0; i < 30; i++) {
        ttDelayTask(1);
    }

    for (i = 0; i < 300; i++) {
        int prims;    // unused in the original as well

        setDefaultEnv(mainOTP);
        ttPutKSprite(mainOTP, spr, -(spr->xSize / 2), -(spr->ySize / 2), 0, env);

        ttDelayTask(1);
    }

    for (i = 0; i < 30; i++) {
        ttDelayTask(1);
    }
}
