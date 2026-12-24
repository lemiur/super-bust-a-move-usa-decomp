// bg10rom.c -- what is where in \DATA\DATA02\DATA0A.DAT, the pictures of background 10

#include "common.h"

static RomList romList_bg10rom[] = {
    { 32, 34751, 163968, NULL, 1 },
    { 34783, 3309, 4000, NULL, 1 }
};
RomFile RF_bg10rom[] = { { "\\DATA\\DATA02\\DATA0A.DAT;1", romList_bg10rom, NULL, 38092, 2, 0xFFFFFFFF } };
