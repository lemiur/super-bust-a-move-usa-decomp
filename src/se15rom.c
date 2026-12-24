// se15rom.c -- what is where in \DATA\DATA03\DATA1C.DAT, the sounds of set 15

#include "common.h"

static RomList romList_se15rom[] = {
    { 2048, 81840, 81840, NULL, 5 },
    { 83888, 784, 5664, NULL, 4 }
};
RomFile RF_se15rom[] = { { "\\DATA\\DATA03\\DATA1C.DAT;1", romList_se15rom, NULL, 84672, 2, 0xFFFFFFFF } };
