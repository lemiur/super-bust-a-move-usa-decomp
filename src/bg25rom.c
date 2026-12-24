// bg25rom.c -- what is where in \DATA\DATA02\DATA19.DAT, the pictures of background 25

#include "common.h"

static RomList romList_bg25rom[] = {
    { 36, 34300, 163968, NULL, 1 },
    { 34336, 17651, 49280, NULL, 1 },
    { 51987, 3309, 4000, NULL, 1 }
};
RomFile RF_bg25rom[] = { { "\\DATA\\DATA02\\DATA19.DAT;1", romList_bg25rom, NULL, 55296, 3, 0xFFFFFFFF } };
