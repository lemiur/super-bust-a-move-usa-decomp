// se04rom.c -- what is where in \DATA\DATA03\DATA11.DAT, the sounds of set 4

#include "common.h"

static RomList romList_se04rom[] = {
    { 2048, 57120, 57120, NULL, 5 },
    { 59168, 992, 7200, NULL, 4 }
};
RomFile RF_se04rom[] = { { "\\DATA\\DATA03\\DATA11.DAT;1", romList_se04rom, NULL, 60160, 2, 0xFFFFFFFF } };
