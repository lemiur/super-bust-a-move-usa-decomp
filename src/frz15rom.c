// frz15rom.c -- what is where in \DATA\DATA00\DATA1D.DAT, the pictures of frame z15

#include "common.h"

static RomList romList_frz15rom[] = {
    { 60, 1418, 3328, NULL, 1 },
    { 1478, 1367, 3328, NULL, 1 },
    { 2845, 1382, 3328, NULL, 1 },
    { 4227, 747, 2176, NULL, 1 },
    { 4974, 5141, 17472, NULL, 1 },
    { 10115, 71729, 328768, NULL, 1 },
    { 81844, 65620, 328768, NULL, 1 },
    { 147464, 63963, 328768, NULL, 1 },
    { 211427, 1368, 3328, NULL, 1 }
};
RomFile RF_frz15rom[] = { { "\\DATA\\DATA00\\DATA1D.DAT;1", romList_frz15rom, NULL, 212795, 9, 0xFFFFFFFF } };
