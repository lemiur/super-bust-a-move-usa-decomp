// frh10rom.c -- what is where in \DATA\DATA01\DATA15.DAT, the pictures of frame h10

#include "common.h"

static RomList romList_frh10rom[] = {
    { 44, 20146, 163968, NULL, 1 },
    { 20190, 19416, 163968, NULL, 1 },
    { 39606, 5801, 8320, NULL, 1 },
    { 45407, 5471, 8320, NULL, 1 },
    { 50878, 5141, 17472, NULL, 1 }
};
RomFile RF_frh10rom[] = { { "\\DATA\\DATA01\\DATA15.DAT;1", romList_frh10rom, NULL, 56019, 5, 0xFFFFFFFF } };
