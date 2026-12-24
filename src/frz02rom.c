// frz02rom.c -- what is where in \DATA\DATA00\DATA10.DAT, the pictures of frame z2

#include "common.h"

static RomList romList_frz02rom[] = {
    { 44, 47481, 163968, NULL, 1 },
    { 47525, 42716, 163968, NULL, 1 },
    { 90241, 35102, 163968, NULL, 1 },
    { 125343, 747, 2176, NULL, 1 },
    { 126090, 5141, 17472, NULL, 1 }
};
RomFile RF_frz02rom[] = { { "\\DATA\\DATA00\\DATA10.DAT;1", romList_frz02rom, NULL, 131231, 5, 0xFFFFFFFF } };
