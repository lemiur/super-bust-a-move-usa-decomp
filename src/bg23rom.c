// bg23rom.c -- what is where in \DATA\DATA02\DATA17.DAT, the pictures of background 23

#include "common.h"

static RomList romList_bg23rom[] = {
    { 32, 42897, 123968, NULL, 1 },
    { 42929, 3309, 4000, NULL, 1 }
};
RomFile RF_bg23rom[] = { { "\\DATA\\DATA02\\DATA17.DAT;1", romList_bg23rom, NULL, 46238, 2, 0xFFFFFFFF } };
