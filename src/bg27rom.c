// bg27rom.c -- what is where in \DATA\DATA02\DATA1B.DAT, the pictures of background 27

#include "common.h"

static RomList romList_bg27rom[] = {
    { 2048, 328768, 328768, NULL, 1 },
    { 330816, 129367, 328768, NULL, 1 },
    { 460183, 3309, 4000, NULL, 1 }
};
RomFile RF_bg27rom[] = { { "\\DATA\\DATA02\\DATA1B.DAT;1", romList_bg27rom, NULL, 463492, 3, 0xFFFFFFFF } };
