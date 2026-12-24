// frh13rom.c -- what is where in \DATA\DATA01\DATA18.DAT, the pictures of frame h13

#include "common.h"

static RomList romList_frh13rom[] = {
    { 44, 20489, 163968, NULL, 1 },
    { 20533, 19416, 163968, NULL, 1 },
    { 39949, 5801, 8320, NULL, 1 },
    { 45750, 5471, 8320, NULL, 1 },
    { 51221, 5141, 17472, NULL, 1 }
};
RomFile RF_frh13rom[] = { { "\\DATA\\DATA01\\DATA18.DAT;1", romList_frh13rom, NULL, 56362, 5, 0xFFFFFFFF } };
