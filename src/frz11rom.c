// frz11rom.c -- what is where in \DATA\DATA00\DATA19.DAT, the pictures of frame z11

#include "common.h"

static RomList romList_frz11rom[] = {
    { 44, 83570, 328768, NULL, 1 },
    { 83614, 72959, 328768, NULL, 1 },
    { 156573, 24878, 163968, NULL, 1 },
    { 181451, 747, 2176, NULL, 1 },
    { 182198, 5141, 17472, NULL, 1 }
};
RomFile RF_frz11rom[] = { { "\\DATA\\DATA00\\DATA19.DAT;1", romList_frz11rom, NULL, 187339, 5, 0xFFFFFFFF } };
