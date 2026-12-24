// bgm07rom.c -- what is where in \DATA\DATA03\DATA08.DAT, the music of set 7

#include "common.h"

static RomList romList_bgm07rom[] = {
    { 2048, 198560, 198560, NULL, 5 },
    { 200608, 1126, 7200, NULL, 4 },
    { 201734, 3645, 10585, NULL, 3 }
};
RomFile RF_bgm07rom[] = { { "\\DATA\\DATA03\\DATA08.DAT;1", romList_bgm07rom, NULL, 205379, 3, 0xFFFFFFFF } };
