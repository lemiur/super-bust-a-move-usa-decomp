// se11rom.c -- what is where in \DATA\DATA03\DATA18.DAT, the sounds of set 11

#include "common.h"

static RomList romList_se11rom[] = {
    { 2048, 19808, 19808, NULL, 5 },
    { 21856, 587, 4128, NULL, 4 }
};
RomFile RF_se11rom[] = { { "\\DATA\\DATA03\\DATA18.DAT;1", romList_se11rom, NULL, 22443, 2, 0xFFFFFFFF } };
