// frh06rom.c -- what is where in \DATA\DATA01\DATA11.DAT, the pictures of frame h6

#include "common.h"

static RomList romList_frh06rom[] = {
    { 44, 20108, 163968, NULL, 1 },
    { 20152, 19418, 163968, NULL, 1 },
    { 39570, 5801, 8320, NULL, 1 },
    { 45371, 5471, 8320, NULL, 1 },
    { 50842, 5141, 17472, NULL, 1 }
};
RomFile RF_frh06rom[] = { { "\\DATA\\DATA01\\DATA11.DAT;1", romList_frh06rom, NULL, 55983, 5, 0xFFFFFFFF } };
