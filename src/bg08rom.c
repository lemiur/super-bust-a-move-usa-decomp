// bg08rom.c -- what is where in \DATA\DATA02\DATA08.DAT, the pictures of background 8

#include "common.h"

static RomList romList_bg08rom[] = {
    { 40, 980, 4000, NULL, 1 },
    { 1020, 898, 4000, NULL, 1 },
    { 1918, 900, 4000, NULL, 1 },
    { 2818, 3309, 4000, NULL, 1 }
};
RomFile RF_bg08rom[] = { { "\\DATA\\DATA02\\DATA08.DAT;1", romList_bg08rom, NULL, 6127, 4, 0xFFFFFFFF } };
