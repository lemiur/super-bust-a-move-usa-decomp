// se10rom.c -- what is where in \DATA\DATA03\DATA17.DAT, the sounds of set 10

#include "common.h"

static RomList romList_se10rom[] = {
    { 2048, 58720, 58720, NULL, 5 },
    { 60768, 859, 6176, NULL, 4 }
};
RomFile RF_se10rom[] = { { "\\DATA\\DATA03\\DATA17.DAT;1", romList_se10rom, NULL, 61627, 2, 0xFFFFFFFF } };
