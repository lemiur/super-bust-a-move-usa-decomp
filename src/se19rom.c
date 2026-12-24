// se19rom.c -- what is where in \DATA\DATA04\DATA02.DAT, the sounds of set 19

#include "common.h"

static RomList romList_se19rom[] = {
    { 2048, 61424, 61424, NULL, 5 },
    { 63472, 650, 4640, NULL, 4 }
};
RomFile RF_se19rom[] = { { "\\DATA\\DATA04\\DATA02.DAT;1", romList_se19rom, NULL, 64122, 2, 0xFFFFFFFF } };
