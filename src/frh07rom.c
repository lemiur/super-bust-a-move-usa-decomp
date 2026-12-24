// frh07rom.c -- what is where in \DATA\DATA01\DATA12.DAT, the pictures of frame h7

#include "common.h"

static RomList romList_frh07rom[] = {
    { 44, 21427, 163968, NULL, 1 },
    { 21471, 19418, 163968, NULL, 1 },
    { 40889, 5801, 8320, NULL, 1 },
    { 46690, 5471, 8320, NULL, 1 },
    { 52161, 5141, 17472, NULL, 1 }
};
RomFile RF_frh07rom[] = { { "\\DATA\\DATA01\\DATA12.DAT;1", romList_frh07rom, NULL, 57302, 5, 0xFFFFFFFF } };
