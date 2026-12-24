// se07rom.c -- what is where in \DATA\DATA03\DATA14.DAT, the sounds of set 7

#include "common.h"

static RomList romList_se07rom[] = {
    { 2048, 97408, 97408, NULL, 5 },
    { 99456, 1059, 7712, NULL, 4 }
};
RomFile RF_se07rom[] = { { "\\DATA\\DATA03\\DATA14.DAT;1", romList_se07rom, NULL, 100515, 2, 0xFFFFFFFF } };
