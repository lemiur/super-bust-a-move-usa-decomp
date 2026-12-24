// selcrom.c -- what is where in \DATA\DATA04\DATA04.DAT, pictures of the select screens (c)

#include "common.h"

static RomList romList_selcrom[] = {
    { 80, 6351, 21632, NULL, 1 },
    { 6431, 408, 576, NULL, 1 },
    { 6839, 1500, 8320, NULL, 1 },
    { 8339, 19513, 163968, NULL, 1 },
    { 27852, 1132, 2176, NULL, 1 },
    { 28984, 771, 1408, NULL, 1 },
    { 29755, 286, 320, NULL, 1 },
    { 30041, 2468, 5312, NULL, 1 },
    { 32509, 550, 576, NULL, 1 },
    { 33059, 3337, 11328, NULL, 1 },
    { 36396, 2278, 6208, NULL, 1 },
    { 38674, 2693, 9280, NULL, 1 },
    { 41367, 3126, 9280, NULL, 1 },
    { 44493, 1132, 2176, NULL, 1 }
};
RomFile RF_selcrom[] = { { "\\DATA\\DATA04\\DATA04.DAT;1", romList_selcrom, NULL, 45625, 14, 0xFFFFFFFF } };
