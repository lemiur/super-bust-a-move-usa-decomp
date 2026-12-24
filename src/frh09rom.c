// frh09rom.c -- what is where in \DATA\DATA01\DATA14.DAT, the pictures of frame h9

#include "common.h"

static RomList romList_frh09rom[] = {
    { 44, 20362, 163968, NULL, 1 },
    { 20406, 19418, 163968, NULL, 1 },
    { 39824, 5801, 8320, NULL, 1 },
    { 45625, 5471, 8320, NULL, 1 },
    { 51096, 5141, 17472, NULL, 1 }
};
RomFile RF_frh09rom[] = { { "\\DATA\\DATA01\\DATA14.DAT;1", romList_frh09rom, NULL, 56237, 5, 0xFFFFFFFF } };
