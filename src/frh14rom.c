// frh14rom.c -- what is where in \DATA\DATA01\DATA19.DAT, the pictures of frame h14

#include "common.h"

static RomList romList_frh14rom[] = {
    { 44, 20159, 163968, NULL, 1 },
    { 20203, 19418, 163968, NULL, 1 },
    { 39621, 5801, 8320, NULL, 1 },
    { 45422, 5471, 8320, NULL, 1 },
    { 50893, 5141, 17472, NULL, 1 }
};
RomFile RF_frh14rom[] = { { "\\DATA\\DATA01\\DATA19.DAT;1", romList_frh14rom, NULL, 56034, 5, 0xFFFFFFFF } };
