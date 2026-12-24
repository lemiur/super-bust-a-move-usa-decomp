// bg03rom.c -- what is where in \DATA\DATA02\DATA03.DAT, the pictures of background 3

#include "common.h"

static RomList romList_bg03rom[] = {
    { 36, 50641, 163968, NULL, 1 },
    { 50677, 11028, 32896, NULL, 1 },
    { 61705, 3309, 4000, NULL, 1 }
};
RomFile RF_bg03rom[] = { { "\\DATA\\DATA02\\DATA03.DAT;1", romList_bg03rom, NULL, 65014, 3, 0xFFFFFFFF } };
