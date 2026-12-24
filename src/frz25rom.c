// frz25rom.c -- what is where in \DATA\DATA01\DATA09.DAT, the pictures of frame z25

#include "common.h"

static RomList romList_frz25rom[] = {
    { 44, 108040, 328768, NULL, 1 },
    { 108084, 108202, 328768, NULL, 1 },
    { 216286, 79237, 328768, NULL, 1 },
    { 295523, 747, 2176, NULL, 1 },
    { 296270, 5141, 17472, NULL, 1 }
};
RomFile RF_frz25rom[] = { { "\\DATA\\DATA01\\DATA09.DAT;1", romList_frz25rom, NULL, 301411, 5, 0xFFFFFFFF } };
