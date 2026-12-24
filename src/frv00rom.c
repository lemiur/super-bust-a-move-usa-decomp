// frv00rom.c -- what is where in \DATA\DATA01\DATA1B.DAT, the pictures of frame v0

#include "common.h"

static RomList romList_frv00rom[] = {
    { 32, 459, 640, NULL, 1 },
    { 491, 5141, 17472, NULL, 1 }
};
RomFile RF_frv00rom[] = { { "\\DATA\\DATA01\\DATA1B.DAT;1", romList_frv00rom, NULL, 5632, 2, 0xFFFFFFFF } };
