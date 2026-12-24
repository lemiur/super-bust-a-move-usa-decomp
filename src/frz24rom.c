// frz24rom.c -- what is where in \DATA\DATA01\DATA08.DAT, the pictures of frame z24

#include "common.h"

static RomList romList_frz24rom[] = {
    { 44, 51994, 328768, NULL, 1 },
    { 52038, 51454, 328768, NULL, 1 },
    { 103492, 53908, 328768, NULL, 1 },
    { 157400, 747, 2176, NULL, 1 },
    { 158147, 5141, 17472, NULL, 1 }
};
RomFile RF_frz24rom[] = { { "\\DATA\\DATA01\\DATA08.DAT;1", romList_frz24rom, NULL, 163288, 5, 0xFFFFFFFF } };
