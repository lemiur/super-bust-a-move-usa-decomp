// frh00rom.c -- what is where in \DATA\DATA01\DATA0B.DAT, the pictures of frame h0

#include "common.h"

static RomList romList_frh00rom[] = {
    { 40, 22856, 163968, NULL, 1 },
    { 22896, 21118, 163968, NULL, 1 },
    { 44014, 21374, 163968, NULL, 1 },
    { 65388, 5141, 17472, NULL, 1 }
};
RomFile RF_frh00rom[] = { { "\\DATA\\DATA01\\DATA0B.DAT;1", romList_frh00rom, NULL, 70529, 4, 0xFFFFFFFF } };
