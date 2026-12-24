// bg21rom.c -- what is where in \DATA\DATA02\DATA15.DAT, the pictures of background 21

#include "common.h"

static RomList romList_bg21rom[] = {
    { 44, 4587, 20608, NULL, 1 },
    { 4631, 1960, 7168, NULL, 1 },
    { 6591, 2018, 7168, NULL, 1 },
    { 8609, 1980, 7168, NULL, 1 },
    { 10589, 3309, 4000, NULL, 1 }
};
RomFile RF_bg21rom[] = { { "\\DATA\\DATA02\\DATA15.DAT;1", romList_bg21rom, NULL, 13898, 5, 0xFFFFFFFF } };
