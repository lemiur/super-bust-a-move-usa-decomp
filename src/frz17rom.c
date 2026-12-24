// frz17rom.c -- what is where in \DATA\DATA01\DATA01.DAT, the pictures of frame z17

#include "common.h"

static RomList romList_frz17rom[] = {
    { 44, 747, 2176, NULL, 1 },
    { 791, 5141, 17472, NULL, 1 },
    { 5932, 43722, 328768, NULL, 1 },
    { 49654, 43944, 328768, NULL, 1 },
    { 93598, 43820, 328768, NULL, 1 }
};
RomFile RF_frz17rom[] = { { "\\DATA\\DATA01\\DATA01.DAT;1", romList_frz17rom, NULL, 137418, 5, 0xFFFFFFFF } };
