// bg06rom.c -- what is where in \DATA\DATA02\DATA06.DAT, the pictures of background 6

#include "common.h"

static RomList romList_bg06rom[] = {
    { 32, 42402, 163968, NULL, 1 },
    { 42434, 3309, 4000, NULL, 1 }
};
RomFile RF_bg06rom[] = { { "\\DATA\\DATA02\\DATA06.DAT;1", romList_bg06rom, NULL, 45743, 2, 0xFFFFFFFF } };
