// frz08rom.c -- what is where in \DATA\DATA00\DATA16.DAT, the pictures of frame z8

#include "common.h"

static RomList romList_frz08rom[] = {
    { 48, 72953, 328768, NULL, 1 },
    { 73001, 71590, 328768, NULL, 1 },
    { 144591, 69437, 328768, NULL, 1 },
    { 214028, 747, 2176, NULL, 1 },
    { 214775, 571, 720, NULL, 1 },
    { 215346, 5141, 17472, NULL, 1 }
};
RomFile RF_frz08rom[] = { { "\\DATA\\DATA00\\DATA16.DAT;1", romList_frz08rom, NULL, 220487, 6, 0xFFFFFFFF } };
