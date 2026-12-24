// frz20rom.c -- what is where in \DATA\DATA01\DATA04.DAT, the pictures of frame z20

#include "common.h"

static RomList romList_frz20rom[] = {
    { 44, 747, 2176, NULL, 1 },
    { 791, 5141, 17472, NULL, 1 },
    { 5932, 60109, 328768, NULL, 1 },
    { 66041, 56871, 328768, NULL, 1 },
    { 122912, 65060, 328768, NULL, 1 }
};
RomFile RF_frz20rom[] = { { "\\DATA\\DATA01\\DATA04.DAT;1", romList_frz20rom, NULL, 187972, 5, 0xFFFFFFFF } };
