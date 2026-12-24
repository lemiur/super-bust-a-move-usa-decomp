// se20rom.c -- what is where in \DATA\DATA04\DATA03.DAT, the sounds of set 20

#include "common.h"

static RomList romList_se20rom[] = {
    { 2048, 89728, 89728, NULL, 5 },
    { 91776, 853, 6176, NULL, 4 }
};
RomFile RF_se20rom[] = { { "\\DATA\\DATA04\\DATA03.DAT;1", romList_se20rom, NULL, 92629, 2, 0xFFFFFFFF } };
