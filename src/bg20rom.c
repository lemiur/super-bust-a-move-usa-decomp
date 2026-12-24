// bg20rom.c -- what is where in \DATA\DATA02\DATA14.DAT, the pictures of background 20

#include "common.h"

static RomList romList_bg20rom[] = {
    { 36, 92726, 164928, NULL, 1 },
    { 92762, 90802, 197696, NULL, 1 },
    { 183564, 3309, 4000, NULL, 1 }
};
RomFile RF_bg20rom[] = { { "\\DATA\\DATA02\\DATA14.DAT;1", romList_bg20rom, NULL, 186873, 3, 0xFFFFFFFF } };
