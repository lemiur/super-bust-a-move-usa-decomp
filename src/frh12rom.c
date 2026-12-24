// frh12rom.c -- what is where in \DATA\DATA01\DATA17.DAT, the pictures of frame h12

#include "common.h"

static RomList romList_frh12rom[] = {
    { 44, 20346, 163968, NULL, 1 },
    { 20390, 19418, 163968, NULL, 1 },
    { 39808, 5801, 8320, NULL, 1 },
    { 45609, 5471, 8320, NULL, 1 },
    { 51080, 5141, 17472, NULL, 1 }
};
RomFile RF_frh12rom[] = { { "\\DATA\\DATA01\\DATA17.DAT;1", romList_frh12rom, NULL, 56221, 5, 0xFFFFFFFF } };
