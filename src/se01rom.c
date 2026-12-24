// se01rom.c -- what is where in \DATA\DATA03\DATA0D.DAT, the sounds of set 1

#include "common.h"

static RomList romList_se01rom[] = {
    { 2048, 88576, 88576, NULL, 5 },
    { 90624, 1061, 7712, NULL, 4 }
};
RomFile RF_se01rom[] = { { "\\DATA\\DATA03\\DATA0D.DAT;1", romList_se01rom, NULL, 91685, 2, 0xFFFFFFFF } };
