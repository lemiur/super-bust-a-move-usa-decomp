// frz01rom.c -- what is where in \DATA\DATA00\DATA0F.DAT, the pictures of frame z1

#include "common.h"

static RomList romList_frz01rom[] = {
    { 44, 82291, 328768, NULL, 1 },
    { 82335, 60129, 328768, NULL, 1 },
    { 142464, 60439, 328768, NULL, 1 },
    { 202903, 747, 2176, NULL, 1 },
    { 203650, 5141, 17472, NULL, 1 }
};
RomFile RF_frz01rom[] = { { "\\DATA\\DATA00\\DATA0F.DAT;1", romList_frz01rom, NULL, 208791, 5, 0xFFFFFFFF } };
