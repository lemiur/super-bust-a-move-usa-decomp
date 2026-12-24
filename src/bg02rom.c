// bg02rom.c -- what is where in \DATA\DATA02\DATA02.DAT, the pictures of background 2

#include "common.h"

static RomList romList_bg02rom[] = {
    { 36, 139385, 163968, NULL, 1 },
    { 139421, 83093, 119360, NULL, 1 },
    { 222514, 3309, 4000, NULL, 1 }
};
RomFile RF_bg02rom[] = { { "\\DATA\\DATA02\\DATA02.DAT;1", romList_bg02rom, NULL, 225823, 3, 0xFFFFFFFF } };
