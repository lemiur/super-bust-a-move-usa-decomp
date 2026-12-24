// bgm05rom.c -- what is where in \DATA\DATA03\DATA06.DAT, the music of set 5

#include "common.h"

static RomList romList_bgm05rom[] = {
    { 2048, 134656, 134656, NULL, 5 },
    { 136704, 513, 3616, NULL, 4 },
    { 139264, 74, 74, NULL, 3 },
    { 141312, 74, 74, NULL, 3 }
};
RomFile RF_bgm05rom[] = { { "\\DATA\\DATA03\\DATA06.DAT;1", romList_bgm05rom, NULL, 141386, 4, 0xFFFFFFFF } };
