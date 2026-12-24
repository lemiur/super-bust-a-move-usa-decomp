// frz10rom.c -- what is where in \DATA\DATA00\DATA18.DAT, the pictures of frame z10

#include "common.h"

static RomList romList_frz10rom[] = {
    { 44, 80834, 328768, NULL, 1 },
    { 80878, 81165, 328768, NULL, 1 },
    { 162043, 69289, 328768, NULL, 1 },
    { 231332, 747, 2176, NULL, 1 },
    { 232079, 5141, 17472, NULL, 1 }
};
RomFile RF_frz10rom[] = { { "\\DATA\\DATA00\\DATA18.DAT;1", romList_frz10rom, NULL, 237220, 5, 0xFFFFFFFF } };
