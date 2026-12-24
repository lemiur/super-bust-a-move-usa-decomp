// bg01rom.c -- what is where in \DATA\DATA02\DATA01.DAT, the pictures of background 1

#include "common.h"

static RomList romList_bg01rom[] = {
    { 36, 85393, 327808, NULL, 1 },
    { 85429, 103567, 231488, NULL, 1 },
    { 188996, 3309, 4000, NULL, 1 }
};
RomFile RF_bg01rom[] = { { "\\DATA\\DATA02\\DATA01.DAT;1", romList_bg01rom, NULL, 192305, 3, 0xFFFFFFFF } };
