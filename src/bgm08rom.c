// bgm08rom.c -- what is where in \DATA\DATA03\DATA09.DAT, the music of set 8

#include "common.h"

static RomList romList_bgm08rom[] = {
    { 36, 370907, 395152, NULL, 5 },
    { 370943, 1679, 10784, NULL, 4 },
    { 372622, 14695, 36036, NULL, 3 }
};
RomFile RF_bgm08rom[] = { { "\\DATA\\DATA03\\DATA09.DAT;1", romList_bgm08rom, NULL, 387317, 3, 0xFFFFFFFF } };
