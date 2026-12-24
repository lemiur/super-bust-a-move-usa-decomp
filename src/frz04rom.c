// frz04rom.c -- what is where in \DATA\DATA00\DATA12.DAT, the pictures of frame z4

#include "common.h"

static RomList romList_frz04rom[] = {
    { 44, 43101, 163968, NULL, 1 },
    { 43145, 42285, 163968, NULL, 1 },
    { 85430, 40272, 163968, NULL, 1 },
    { 125702, 747, 2176, NULL, 1 },
    { 126449, 5141, 17472, NULL, 1 }
};
RomFile RF_frz04rom[] = { { "\\DATA\\DATA00\\DATA12.DAT;1", romList_frz04rom, NULL, 131590, 5, 0xFFFFFFFF } };
