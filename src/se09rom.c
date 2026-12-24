// se09rom.c -- what is where in \DATA\DATA03\DATA16.DAT, the sounds of set 9

#include "common.h"

static RomList romList_se09rom[] = {
    { 2048, 46976, 46976, NULL, 5 },
    { 49024, 853, 6176, NULL, 4 }
};
RomFile RF_se09rom[] = { { "\\DATA\\DATA03\\DATA16.DAT;1", romList_se09rom, NULL, 49877, 2, 0xFFFFFFFF } };
