// frz16rom.c -- what is where in \DATA\DATA01\DATA00.DAT, the pictures of frame z16

#include "common.h"

static RomList romList_frz16rom[] = {
    { 44, 747, 2176, NULL, 1 },
    { 791, 5141, 17472, NULL, 1 },
    { 5932, 75606, 328768, NULL, 1 },
    { 81538, 71836, 328768, NULL, 1 },
    { 153374, 59742, 328768, NULL, 1 }
};
RomFile RF_frz16rom[] = { { "\\DATA\\DATA01\\DATA00.DAT;1", romList_frz16rom, NULL, 213116, 5, 0xFFFFFFFF } };
