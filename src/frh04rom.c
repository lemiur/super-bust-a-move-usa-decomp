// frh04rom.c -- what is where in \DATA\DATA01\DATA0F.DAT, the pictures of frame h4

#include "common.h"

static RomList romList_frh04rom[] = {
    { 44, 20112, 163968, NULL, 1 },
    { 20156, 19418, 163968, NULL, 1 },
    { 39574, 5801, 8320, NULL, 1 },
    { 45375, 5471, 8320, NULL, 1 },
    { 50846, 5141, 17472, NULL, 1 }
};
RomFile RF_frh04rom[] = { { "\\DATA\\DATA01\\DATA0F.DAT;1", romList_frh04rom, NULL, 55987, 5, 0xFFFFFFFF } };
