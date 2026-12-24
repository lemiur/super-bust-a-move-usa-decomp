// bg04rom.c -- what is where in \DATA\DATA02\DATA04.DAT, the pictures of background 4

#include "common.h"

static RomList romList_bg04rom[] = {
    { 40, 25789, 163968, NULL, 1 },
    { 25829, 25611, 163968, NULL, 1 },
    { 51440, 2031, 7168, NULL, 1 },
    { 53471, 3309, 4000, NULL, 1 }
};
RomFile RF_bg04rom[] = { { "\\DATA\\DATA02\\DATA04.DAT;1", romList_bg04rom, NULL, 56780, 4, 0xFFFFFFFF } };
