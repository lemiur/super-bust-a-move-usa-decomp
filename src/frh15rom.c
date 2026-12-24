// frh15rom.c -- what is where in \DATA\DATA01\DATA1A.DAT, the pictures of frame h15

#include "common.h"

static RomList romList_frh15rom[] = {
    { 44, 22523, 163968, NULL, 1 },
    { 22567, 19420, 163968, NULL, 1 },
    { 41987, 5801, 8320, NULL, 1 },
    { 47788, 5471, 8320, NULL, 1 },
    { 53259, 5141, 17472, NULL, 1 }
};
RomFile RF_frh15rom[] = { { "\\DATA\\DATA01\\DATA1A.DAT;1", romList_frh15rom, NULL, 58400, 5, 0xFFFFFFFF } };
