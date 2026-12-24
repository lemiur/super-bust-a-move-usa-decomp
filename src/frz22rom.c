// frz22rom.c -- what is where in \DATA\DATA01\DATA06.DAT, the pictures of frame z22

#include "common.h"

static RomList romList_frz22rom[] = {
    { 44, 54094, 328768, NULL, 1 },
    { 54138, 54490, 328768, NULL, 1 },
    { 108628, 54320, 328768, NULL, 1 },
    { 162948, 747, 2176, NULL, 1 },
    { 163695, 5141, 17472, NULL, 1 }
};
RomFile RF_frz22rom[] = { { "\\DATA\\DATA01\\DATA06.DAT;1", romList_frz22rom, NULL, 168836, 5, 0xFFFFFFFF } };
