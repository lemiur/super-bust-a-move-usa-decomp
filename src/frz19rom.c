// frz19rom.c -- what is where in \DATA\DATA01\DATA03.DAT, the pictures of frame z19

#include "common.h"

static RomList romList_frz19rom[] = {
    { 44, 747, 2176, NULL, 1 },
    { 791, 5141, 17472, NULL, 1 },
    { 5932, 73418, 328768, NULL, 1 },
    { 79350, 69329, 328768, NULL, 1 },
    { 148679, 54918, 328768, NULL, 1 }
};
RomFile RF_frz19rom[] = { { "\\DATA\\DATA01\\DATA03.DAT;1", romList_frz19rom, NULL, 203597, 5, 0xFFFFFFFF } };
