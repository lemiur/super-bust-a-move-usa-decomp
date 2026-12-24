// frh05rom.c -- what is where in \DATA\DATA01\DATA10.DAT, the pictures of frame h5

#include "common.h"

static RomList romList_frh05rom[] = {
    { 44, 20305, 163968, NULL, 1 },
    { 20349, 19418, 163968, NULL, 1 },
    { 39767, 5801, 8320, NULL, 1 },
    { 45568, 5471, 8320, NULL, 1 },
    { 51039, 5141, 17472, NULL, 1 }
};
RomFile RF_frh05rom[] = { { "\\DATA\\DATA01\\DATA10.DAT;1", romList_frh05rom, NULL, 56180, 5, 0xFFFFFFFF } };
