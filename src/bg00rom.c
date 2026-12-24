// bg00rom.c -- what is where in \DATA\DATA02\DATA00.DAT, the pictures of background 0

#include "common.h"

static RomList romList_bg00rom[] = {
    { 36, 22891, 163968, NULL, 1 },
    { 22927, 2892, 16512, NULL, 1 },
    { 25819, 3309, 4000, NULL, 1 }
};
RomFile RF_bg00rom[] = { { "\\DATA\\DATA02\\DATA00.DAT;1", romList_bg00rom, NULL, 29128, 3, 0xFFFFFFFF } };
