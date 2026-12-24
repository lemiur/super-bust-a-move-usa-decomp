// plrom.c -- what is where in \DATA\DATA00\DATA06.DAT, the pictures that all players share

#include "common.h"

static RomList romList_plrom[] = {
    { 108, 5920, 24704, NULL, 1 },
    { 6028, 3540, 13952, NULL, 1 },
    { 9568, 582, 1280, NULL, 1 },
    { 10150, 1562, 10496, NULL, 1 },
    { 11712, 751, 3008, NULL, 1 },
    { 12463, 637, 2240, NULL, 1 },
    { 13100, 340, 896, NULL, 1 },
    { 13440, 1209, 2624, NULL, 1 },
    { 14649, 2321, 4288, NULL, 1 },
    { 16970, 150, 160, NULL, 1 },
    { 17120, 348, 704, NULL, 1 },
    { 17468, 9171, 41792, NULL, 1 },
    { 26639, 1173, 4224, NULL, 1 },
    { 27812, 395, 640, NULL, 1 },
    { 28207, 511, 896, NULL, 1 },
    { 28718, 1310, 2432, NULL, 1 },
    { 30028, 692, 2176, NULL, 1 },
    { 30720, 1203, 3392, NULL, 1 },
    { 31923, 677, 1664, NULL, 1 },
    { 32600, 1074, 1472, NULL, 1 },
    { 33674, 479, 576, NULL, 1 }
};
RomFile RF_plrom[] = { { "\\DATA\\DATA00\\DATA06.DAT;1", romList_plrom, NULL, 34153, 21, 0xFFFFFFFF } };
