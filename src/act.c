// act.c -- the vibration of the pads: up to eight courses at a time for each

#include "common.h"

static void goActuatorWave(ActuatorControl *ac, WaveControl *wc);
static void synthActuatorWave(ActuatorControl *ac);
static void setActuatorWave(ActuatorControl *ac);
static unsigned int findEmptyWave(WaveControl *wc);

static const ActuatorData ad_fall[] = {
    { ACD_VAL, 0, 51200 },
    { ACD_WAIT_TIME, 20, 0 },
    { ACD_EXIT, 0, 0 }
};
static const ActuatorData ad_miss[] = {
    { ACD_VAL, 0, 64000 },
    { ACD_WAIT_TIME, 60, 0 },
    { ACD_EXIT, 0, 0 }
};
static const ActuatorData ad_shake[] = {
    { ACD_VAL, 0, 38400 },
    { ACD_WAIT_TIME, 20, 0 },
    { ACD_VAL, 0, 0 },
    { ACD_WAIT_TIME, 120, 0 },
    { ACD_VAL, 0, 38400 },
    { ACD_WAIT_TIME, 20, 0 },
    { ACD_VAL, 0, 0 },
    { ACD_WAIT_TIME, 120, 0 },
    { ACD_VAL, 0, 38400 },
    { ACD_WAIT_TIME, 20, 0 },
    { ACD_EXIT, 0, 0 }
};
static const ActuatorData ad_bigshake[] = {
    { ACD_VAL, 0, 38400 },
    { ACD_WAIT_TIME, 20, 0 },
    { ACD_VAL, 0, 0 },
    { ACD_WAIT_TIME, 80, 0 },
    { ACD_VAL, 0, 38400 },
    { ACD_WAIT_TIME, 20, 0 },
    { ACD_VAL, 0, 0 },
    { ACD_WAIT_TIME, 80, 0 },
    { ACD_VAL, 0, 38400 },
    { ACD_WAIT_TIME, 20, 0 },
    { ACD_EXIT, 0, 0 }
};
static const ActuatorData ad_damage[] = {
    { ACD_VAL, 0, 51200 },
    { ACD_WAIT_TIME, 30, 0 },
    { ACD_EXIT, 0, 0 }
};
ActuatorData ad_roll[] = {
    { ACD_VAL, 0, 16896 },
    { ACD_SC, 120, 12800 },
    { ACD_WAIT_TIME, 5280, 0 },
    { ACD_SC, 3600, 0 },
    { ACD_EXIT, 0, 0 }
};
static const ActuatorData ad_test[] = {
    { ACD_SC, 128, 51200 },
    { ACD_SC, 128, 0 },
    { ACD_OUT, 0, 37 },
    { ACD_EXIT, 0, 0 }
};
static ActuatorData *actuatorData[] = { ad_fall, ad_miss, ad_shake, ad_bigshake, ad_damage, ad_roll, ad_test };
static ActuatorControl actuatorControl[2];

/*
================
initActuatorTask
================
*/
void initActuatorTask(void)
{
    int aid;
    ActuatorControl *ac;

    for (aid = 0, ac = actuatorControl; aid < 2; aid++, ac++) {
        int wid;
        WaveControl *wc;

        ac->activeWaveNum = 0;
        ac->serial = 0;
        ac->aid = aid;
        ac->muteMode = ac->pauseMode = 0;

        for (wid = 0, wc = ac->wave; wid < 8; wid++, wc++) {
            wc->stat = WCS_EMPTY;
        }
    }
}

/*
================
stopAllActuator
================
*/
void stopAllActuator(int aid)
{
    int wid;
    WaveControl *wc;
    ActuatorControl *ac = &actuatorControl[aid];

    ac->activeWaveNum = 0;

    for (wid = 0, wc = ac->wave; wid < 8; wid++, wc++) {
        wc->stat = WCS_EMPTY;
    }
}

/*
================
stopActuatorBySerial
================
*/
void stopActuatorBySerial(int aid, unsigned int serial)
{
    int wid;
    WaveControl *wc;
    ActuatorControl *ac = &actuatorControl[aid];

    for (wid = 0, wc = ac->wave; wid < 8; wid++, wc++) {
        if (wc->serial == serial && wc->stat) {
            wc->stat = WCS_EMPTY;
            ac->activeWaveNum--;
            break;
        }
    }
}

/*
================
stopActuatorByCom
================
*/
void stopActuatorByCom(int aid, unsigned char com)
{
    int wid;
    WaveControl *wc;
    ActuatorControl *ac = &actuatorControl[aid];

    for (wid = 0, wc = ac->wave; wid < 8; wid++, wc++) {
        if (wc->com == com && wc->stat) {
            wc->stat = WCS_EMPTY;
            ac->activeWaveNum--;
        }
    }
}

/*
================
setActuatorPauseMode

Each level is a bit, so that several places can stop the pad.
================
*/
void setActuatorPauseMode(int aid, int mode, int level)
{
    ActuatorControl *ac = &actuatorControl[aid];

    ac->pauseMode = (ac->pauseMode & ~(1 << level)) | (mode << level);
}

/*
================
getActuatorPauseMode
================
*/
unsigned int getActuatorPauseMode(int aid)
{
    ActuatorControl *ac = &actuatorControl[aid];

    return ac->pauseMode;
}

/*
================
setActuatorMuteMode
================
*/
void setActuatorMuteMode(int aid, int mode, int level)
{
    ActuatorControl *ac = &actuatorControl[aid];

    ac->muteMode = (ac->muteMode & ~(1 << level)) | (mode << level);
}

/*
================
getActuatorMuteMode
================
*/
unsigned int getActuatorMuteMode(int aid)
{
    ActuatorControl *ac = &actuatorControl[aid];

    return ac->muteMode;
}

/*
================
actuatorTask

Goes on with all courses, in every frame.
================
*/
void actuatorTask(void)
{
    int aid;
    ActuatorControl *ac;

    while (1) {
        for (aid = 0, ac = actuatorControl; aid < 2; aid++, ac++) {
            int wid;
            WaveControl *wc;

            if (ac->pauseMode == 0) {
                for (wid = 0, wc = ac->wave; wid < 8; wid++, wc++) {
                    goActuatorWave(ac, wc);
                }
            }
            synthActuatorWave(ac);
            setActuatorWave(ac);
        }

        ttDelayTask(1);
    }
}

/*
================
goActuatorWave

Carries out the commands of a course until one of them has to wait.
================
*/
static void goActuatorWave(ActuatorControl *ac, WaveControl *wc)
{
    do {
        switch (wc->stat) {
        case WCS_EMPTY:
            return;
        case WCS_UNINITIALIZED:
            {
                ActuatorData *tbl = wc->tbl;
                unsigned char com = tbl->com;

                switch (com) {
                case ACD_VAL:
                    wc->val = tbl->dt;
                    wc->tbl++;
                    break;
                case ACD_VAL0:
                    wc->val0 = tbl->dt;
                    wc->tbl++;
                    break;
                case ACD_SC:
                    wc->clock = 0;
                    wc->waitCount = tbl->time;
                    wc->firstVal = wc->val;
                    wc->targetVal = tbl->dt;
                    wc->stat = WCS_SC;
                    break;
                case ACD_WAIT_TIME:
                    wc->waitCount = tbl->time;
                    wc->stat = WCS_WAIT_TIME;
                    break;
                case ACD_WAIT_IN:
                    if (wc->in) {
                        wc->clock = tbl->time;
                        wc->stat = WCS_WAIT_IN;
                    } else {
                        wc->tbl++;
                    }
                    break;
                case ACD_OUT:
                    if (wc->out) {
                        wc->out[tbl->time] = tbl->dt;
                    }
                    wc->tbl++;
                    break;
                case ACD_EXIT:
                    wc->stat = WCS_EMPTY;
                    ac->activeWaveNum--;
                    break;
                case ACD_HALT:
                    return;
                }
            } break;
        case WCS_WAIT_TIME:
            if (wc->waitCount-- > 0) {
                return;
            }
            wc->stat = WCS_UNINITIALIZED;
            wc->tbl++;
            break;
        case WCS_WAIT_IN:
            if (wc->in[wc->clock] == 0) {
                return;
            }
            wc->stat = WCS_UNINITIALIZED;
            wc->tbl++;
            break;
        case WCS_SC:
            if (wc->clock >= wc->waitCount) {
                wc->val = wc->targetVal;
                wc->stat = WCS_UNINITIALIZED;
                wc->tbl++;
                break;
            } else {
                wc->val =
                        (int) (cosf(wc->clock * 3.1415927f / wc->waitCount) * ((int) (wc->firstVal - wc->targetVal) / 2)
                        + (int) (wc->firstVal + wc->targetVal) / 2);
                wc->clock++;
                return;
            }
        }
    } while (1);
}

/*
================
synthActuatorWave

The strongest course wins.
================
*/
static void synthActuatorWave(ActuatorControl *ac)
{
    int wid;
    unsigned int w_max[2];
    WaveControl *wc;

    w_max[1] = 0;
    w_max[0] = 0;

    for (wid = 0, wc = ac->wave; wid < 8; wid++, wc++) {
        if (wc->stat == WCS_EMPTY) {
            continue;
        }
        if (wc->val0 > w_max[0]) {
            w_max[0] = wc->val0;
        }
        if (wc->val > w_max[1]) {
            w_max[1] = wc->val;
        }
    }
    if (w_max[0] >= 2) {
        w_max[0] = 1;
    }
    if (w_max[1] > 65280) {
        w_max[1] = 65280;
    }
    ac->synthedWave[0] = w_max[0];
    ac->synthedWave[1] = w_max[1];
}

/*
================
setActuatorWave
================
*/
static void setActuatorWave(ActuatorControl *ac)
{
    unsigned int aid = ac->aid;
    CONTROLLER *con = &controller[aid];

    if (ac->muteMode) {
        con->act_direct[0] = 0;
        con->act_direct[1] = 0;
    } else {
        con->act_direct[0] = ac->synthedWave[0];
        con->act_direct[1] = ac->synthedWave[1] >> 8;
    }
}

/*
================
setActuator
================
*/
unsigned int setActuator(int aid, unsigned char com)
{
    return setActuatorWithSync(aid, com, NULL, NULL);
}

/*
================
setActuatorWithSync

in: a course can wait for a byte of it; out: a course can write to it. Returns a number that stopActuatorBySerial
takes.
================
*/
unsigned int setActuatorWithSync(int aid, unsigned char com, unsigned char *in, unsigned char *out)
{
    unsigned int wid;
    ActuatorControl *ac = &actuatorControl[aid];
    WaveControl *wc;

    if (ac->activeWaveNum == 8) {
        return ACTE_FULL;
    }

    wid = findEmptyWave(ac->wave);
    if (wid < 0) {    // BUG: never true, wid is unsigned
        return ACTE_PERROR;
    }

    wc = &ac->wave[wid];

    wc->stat = WCS_UNINITIALIZED;
    wc->serial = ac->serial++;
    wc->com = com;
    wc->tbl = actuatorData[com];
    wc->val = wc->val0 = 0;
    wc->in = in;
    wc->out = out;

    ac->activeWaveNum++;

    return wc->serial;
}

/*
================
findEmptyWave
================
*/
static unsigned int findEmptyWave(WaveControl *wc)
{
    int wid;

    for (wid = 0; wid < 8; wid++, wc++) {
        if (wc->stat == WCS_EMPTY) {
            return wid;
        }
    }
    return 0xFFFFFFFF;
}
