// se14rom.c -- what is where in \DATA\DATA03\DATA1B.DAT, the sounds of set 14

#include "common.h"

static RomList romList_se14rom[] = {
    { 2048, 61824, 61824, NULL, 5 },
    { 63872, 715, 5152, NULL, 4 }
};
RomFile RF_se14rom[] = { { "\\DATA\\DATA03\\DATA1B.DAT;1", romList_se14rom, NULL, 64587, 2, 0xFFFFFFFF } };
