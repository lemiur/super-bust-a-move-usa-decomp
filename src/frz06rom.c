// frz06rom.c -- what is where in \DATA\DATA00\DATA14.DAT, the pictures of frame z6

#include "common.h"

static RomList romList_frz06rom[] = {
    { 44, 91063, 328768, NULL, 1 },
    { 91107, 84807, 328768, NULL, 1 },
    { 175914, 747, 2176, NULL, 1 },
    { 176661, 57041, 328768, NULL, 1 },
    { 233702, 5141, 17472, NULL, 1 }
};
RomFile RF_frz06rom[] = { { "\\DATA\\DATA00\\DATA14.DAT;1", romList_frz06rom, NULL, 238843, 5, 0xFFFFFFFF } };
