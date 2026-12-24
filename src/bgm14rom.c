// bgm14rom.c -- what is where in \DATA\DATA04\DATA0E.DAT, the music of set 14

#include "common.h"

static RomList romList_bgm14rom[] = {
    { 2048, 125392, 125392, NULL, 5 },
    { 127440, 513, 3616, NULL, 4 },
    { 129024, 74, 74, NULL, 3 }
};
RomFile RF_bgm14rom[] = { { "\\DATA\\DATA04\\DATA0E.DAT;1", romList_bgm14rom, NULL, 129098, 3, 0xFFFFFFFF } };
