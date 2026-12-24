// pad.c -- what the buttons mean, and pads that are played back or steered by the computer

#include "common.h"

unsigned int PADdetermine;
unsigned int PADcancel;
unsigned int PADgamestart;
unsigned int PADshot;
unsigned int PADrotateR;
unsigned int PADrotateL;
unsigned int PADrotateR2;
unsigned int PADrotateL2;
unsigned int PADcentering;
unsigned int PADcentering2;
unsigned int PADpause;
unsigned int PADstep;
unsigned int PADdemobreak;
int servePadMode;
int servePadRequest;
int servePadSize;
SLAVEDATA slaveData[2];
RAWDATA *servePadAddr;
RAWDATA *servePadAddr0;
RAWDATA *servePadAddrRequest;

/*
================
initPadmap
================
*/
void initPadmap(void)
{
    PADpause = 0x800;    // start
    PADstep = 0x100;    // select
    PADdemobreak = 0xF9FF;

    PADdetermine = 0x40;    // cross
    PADcancel = 0x10;    // triangle
    PADgamestart = 0x820;    // start or circle
}

/*
================
setPadmap

Takes the buttons of a player from the settings.
================
*/
void setPadmap(int side)
{
    unsigned char (*kc)[7] = &gameConfig.keySetting[side];

    PADrotateL = 1 << (*kc)[0];
    PADrotateR = 1 << (*kc)[1];
    PADrotateL2 = 1 << (*kc)[2];
    PADrotateR2 = 1 << (*kc)[3];
    PADcentering = 1 << (*kc)[4];
    PADcentering2 = 1 << (*kc)[5];
    PADshot = 1 << (*kc)[6];
}

/*
================
setDefaultPadmap
================
*/
void setDefaultPadmap(int side)
{
    unsigned char (*kc)[7] = &defaultGameConfig.keySetting[side];

    PADrotateL = 1 << (*kc)[0];
    PADrotateR = 1 << (*kc)[1];
    PADrotateL2 = 1 << (*kc)[2];
    PADrotateR2 = 1 << (*kc)[3];
    PADcentering = 1 << (*kc)[4];
    PADcentering2 = 1 << (*kc)[5];
    PADshot = 1 << (*kc)[6];
}

/*
================
initServePad
================
*/
void initServePad(void)
{
    servePadMode = SERVEPAD_NORMAL;
    servePadRequest = SERVEPAD_NOREQUEST;
}

/*
================
servePad

Changes between normal play, recording and playback, when setServePad asked for it.
================
*/
void servePad(void)
{
    if (servePadRequest == servePadMode || servePadRequest == SERVEPAD_NOREQUEST) {
        return;
    }

    if (servePadMode == SERVEPAD_STORE) {
        exitSavePad();
    }
    servePadMode = servePadRequest;
    servePadRequest = SERVEPAD_NOREQUEST;

    switch (servePadMode) {
    case SERVEPAD_NORMAL:
        break;
    case SERVEPAD_STORE:
        initSavePad((unsigned int) servePadAddrRequest);
        break;
    case SERVEPAD_LOAD:
        initLoadPad((unsigned int) servePadAddrRequest);
        break;
    }
}

/*
================
initSavePad

The recording starts with its number of frames.
================
*/
void initSavePad(unsigned int addr)
{
    servePadSize = 0;
    addr += 4;
    servePadAddr = servePadAddr0 = (RAWDATA *) addr;
}

/*
================
savePad
================
*/
void savePad(void)
{
    servePadAddr->rawData[0] = controller[0].rawData;
    *(servePadAddr->rawData + 1) = controller[1].rawData;

    servePadAddr++;
    servePadSize++;
}

/*
================
exitSavePad
================
*/
void exitSavePad(void)
{
    *((int *) servePadAddr0 - 1) = servePadSize;
}

/*
================
initLoadPad
================
*/
void initLoadPad(unsigned int addr)
{
    servePadSize = *(int *) addr;
    addr += 4;
    servePadAddr = (RAWDATA *) addr;
}

/*
================
loadPad
================
*/
void loadPad(void)
{
    if (servePadSize) {
        controller[0].rawData2 = controller[0].rawData;
        controller[1].rawData2 = controller[1].rawData;
        controller[0].rawData = servePadAddr->rawData[0];
        controller[1].rawData = *(servePadAddr->rawData + 1);

        servePadAddr++;
        servePadSize--;
    }
}

/*
================
setServePad

SERVEPAD_STORE records to addr, SERVEPAD_LOAD plays back from there.
================
*/
void setServePad(int request, unsigned int addr)
{
    servePadRequest = request;
    servePadAddrRequest = (RAWDATA *) addr;
}

/*
================
initSlavePad
================
*/
void initSlavePad(void)
{
    int i;
    SLAVEDATA *sd;

    for (i = 0, sd = slaveData; i < 2; i++, sd++) {
        sd->fg = 0;
    }
}

/*
================
slavePad
================
*/
void slavePad(void)
{
    int i;
    SLAVEDATA *sd;

    for (i = 0, sd = slaveData; i < 2; i++, sd++) {
        if (sd->fg) {
            // the original goes through the members' addresses here, and only here
            *(&controller[i].rawData2) = *(&controller[i].rawData);
            *(&controller[i].rawData) = sd->rawData;
            sd->fg = 0;
        }
    }
}

/*
================
setSlavePad

Gives pad id the buttons rawData for the next frame.
================
*/
void setSlavePad(int id, int rawData)
{
    SLAVEDATA *sd = &slaveData[id];

    sd->rawData = rawData;
    sd->fg = 1;
}

/*
================
checkPadConnection
================
*/
void checkPadConnection(void)
{
    int port;
    CONTROLLER *contP;
    char c[256];    // unused in the original as well

    for (port = 0, contP = controller; port < 2; port++, contP++) {
        if ((contP->state == 6 || contP->state == 2) && contP->phase == 99) {
            contP->connectStatus = CCS_CONNECT;
            continue;
        }

        if (contP->state == 0 || contP->state == 7) {
            contP->connectStatus = CCS_DISCONNECT;
        } else {
            contP->connectStatus = CCS_CONNECTING;
        }
    }
}
