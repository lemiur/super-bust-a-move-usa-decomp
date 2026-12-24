// rxrom.c -- what is where in \DATA\DATA00\DATA00.DAT, the pictures that the whole game shares, such as the fonts

#include "common.h"

static RomList romList_rxrom[] = {
    { 68, 15403, 27712, NULL, 1 },
    { 15471, 1502, 3728, NULL, 1 },
    { 16973, 4556, 9792, NULL, 1 },
    { 21529, 362, 720, NULL, 1 },
    { 21891, 8440, 17472, NULL, 1 },
    { 30331, 6067, 10304, NULL, 1 },
    { 36398, 2833, 4736, NULL, 1 },
    { 39231, 3116, 16128, NULL, 1 },
    { 42347, 43319, 328768, NULL, 1 },
    { 85666, 34305, 163968, NULL, 1 },
    { 119971, 479, 576, NULL, 1 }
};
RomFile RF_rxrom[] = { { "\\DATA\\DATA00\\DATA00.DAT;1", romList_rxrom, NULL, 120450, 11, 0xFFFFFFFF } };
