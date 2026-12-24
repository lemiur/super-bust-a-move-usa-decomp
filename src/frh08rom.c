// frh08rom.c -- what is where in \DATA\DATA01\DATA13.DAT, the pictures of frame h8

#include "common.h"

static RomList romList_frh08rom[] = {
    { 44, 20997, 163968, NULL, 1 },
    { 21041, 19418, 163968, NULL, 1 },
    { 40459, 5801, 8320, NULL, 1 },
    { 46260, 5471, 8320, NULL, 1 },
    { 51731, 5141, 17472, NULL, 1 }
};
RomFile RF_frh08rom[] = { { "\\DATA\\DATA01\\DATA13.DAT;1", romList_frh08rom, NULL, 56872, 5, 0xFFFFFFFF } };
