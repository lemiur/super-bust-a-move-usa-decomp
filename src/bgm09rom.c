// bgm09rom.c -- what is where in \DATA\DATA03\DATA10.DAT, the music of set 9

#include "common.h"

static RomList romList_bgm09rom[] = {
    { 36, 162110, 176784, NULL, 5 },
    { 162146, 1282, 8224, NULL, 4 },
    { 163428, 12956, 30138, NULL, 3 }
};
RomFile RF_bgm09rom[] = { { "\\DATA\\DATA03\\DATA10.DAT;1", romList_bgm09rom, NULL, 176384, 3, 0xFFFFFFFF } };
