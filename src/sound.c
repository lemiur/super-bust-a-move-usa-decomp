// sound.c -- the tables of the sounds: banks and their files, the levels of each sound, the music, and names for the test menu

#include "common.h"

static const int base00Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 80, 80, 2 },
    { 2, 0, 69, 22, 80, 80, 3 },
    { 3, 0, 69, 22, 63, 63, -1 },
    { 4, 0, 69, 22, 80, 80, -1 },
    { 5, 0, 69, 22, 80, 80, -1 },
    { 6, 0, 69, 22, 80, 80, -1 },
    { 7, 0, 69, 22, 80, 80, -1 },
    { 8, 0, 69, 22, 75, 75, -1 },
    { 9, 0, 69, 22, 80, 80, -1 },
    { 10, 0, 69, 22, 70, 70, -1 },
    { 11, 0, 69, 22, 80, 80, -1 },
    { 12, 0, 69, 22, 60, 60, -1 },
    { 13, 0, 69, 22, 80, 80, -1 },
    { 14, 0, 69, 22, 80, 80, -1 },
    { 15, 0, 69, 22, 80, 80, -1 }
};
static const int base01Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 95, 95, -1 },
    { 2, 0, 69, 22, 80, 80, -1 }
};
static const int base02Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 100, 100, 1 },
    { 2, 0, 69, 22, 95, 95 }
};
static const int base03Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 85, 85, -1 },
    { 2, 0, 69, 22, 85, 85, -1 },
    { 3, 0, 69, 22, 90, 90, -1 },
    { 4, 0, 69, 22, 90, 90, -1 }
};
static const int base04Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 80, 80, -1 },
    { 2, 0, 69, 22, 70, 80, -1 },
    { 3, 0, 69, 22, 80, 80, -1 }
};
static const int base05Data[][7] = {
    { 0 },
    { 1, 0, 70, 70, 110, 110, -1 },
    { 2, 0, 70, 70, 110, 110, -1 },
    { 3, 0, 70, 70, 110, 110, -1 }
};
static const int base06Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 115, 115, -1 },
    { 2, 0, 69, 22, 127, 127, -1 },
    { 3, 0, 69, 22, 123, 123, -1 }
};
static const int base07Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 100, 100, -1 },
    { 2, 0, 69, 22, 127, 127, -1 }
};
static const int base08Data[][7] = {
    { 0 },
    { 1, 0, 83, 22, 80, 80, -1 },
    { 2, 0, 69, 22, 70, 70, -1 },
    { 3, 0, 69, 22, 80, 80, -1 },
    { 4, 0, 69, 22, 80, 80, -1 },
    { 5, 0, 69, 22, 80, 80, -1 },
    { 6, 0, 69, 22, 80, 80, -1 }
};
static const int base09Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 80, 80, -1 },
    { 2, 0, 69, 22, 80, 80, -1 }
};
static const int base10Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 80, 80, -1 }
};
static const int base11Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 80, 80, -1 },
    { 2, 0, 69, 22, 70, 70, -1 },
    { 3, 0, 69, 22, 90, 90, -1 },
    { 4, 0, 69, 22, 80, 80, -1 }
};
static const int base12Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 95, 95, -1 },
    { 2, 0, 66, 22, 120, 120, -1 },
    { 3, 0, 69, 22, 105, 105, -1 },
    { 4, 0, 69, 22, 122, 122, -1 },
    { 5, 0, 69, 22, 115, 115, -1 },
    { 6, 0, 69, 22, 90, 90, -1 },
    { 7, 0, 69, 22, 120, 120, -1 },
    { 8, 0, 69, 22, 127, 127, -1 },
    { 8, 0, 69, 22, 127, 127, -1 }
};
static const int base13Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 120, 120, -1 },
    { 2, 0, 69, 22, 120, 120, -1 },
    { 3, 0, 69, 22, 120, 120, -1 },
    { 4, 0, 69, 22, 120, 120, -1 }
};
static const int base14Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 90, 90, -1 },
    { 2, 0, 69, 22, 15, 15, -1 }
};
static const int base15Data[][7] = {
    { 0 },
    { 1, 0, 73, 22, 120, 120, -1 },
    { 2, 0, 69, 22, 120, 120, -1 },
    { 3, 0, 69, 22, 120, 120, -1 }
};
static const int game00Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 90, 90, -1 },
    { 2, 0, 69, 22, 100, 100, -1 },
    { 3, 0, 69, 22, 100, 100, -1 },
    { 4, 0, 69, 22, 100, 100, -1 },
    { 5, 0, 69, 22, 100, 100, -1 },
    { 6, 0, 69, 22, 100, 100, -1 },
    { 7, 0, 69, 22, 100, 100, -1 },
    { 8, 0, 69, 22, 100, 100, -1 },
    { 9, 0, 69, 22, 100, 100, -1 },
    { 10, 0, 69, 22, 100, 100, -1 },
    { 11, 0, 69, 22, 100, 100, -1 }
};
static const int game01Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 100, 100, -1 },
    { 2, 0, 69, 22, 100, 100, -1 },
    { 3, 0, 69, 22, 100, 100, -1 },
    { 4, 0, 69, 22, 100, 100, -1 },
    { 5, 0, 69, 22, 100, 100, -1 },
    { 6, 0, 69, 22, 100, 100, -1 },
    { 7, 0, 69, 22, 100, 100, -1 },
    { 8, 0, 69, 22, 100, 100, -1 },
    { 9, 0, 69, 22, 100, 100, -1 },
    { 10, 0, 69, 22, 100, 100, -1 }
};
static const int game02Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 100, 100, -1 },
    { 2, 0, 69, 22, 100, 100, -1 },
    { 3, 0, 69, 22, 100, 100, -1 },
    { 4, 0, 69, 22, 100, 100, -1 },
    { 5, 0, 69, 22, 100, 100, -1 },
    { 6, 0, 69, 22, 100, 100, -1 },
    { 7, 0, 69, 22, 100, 100, -1 },
    { 8, 0, 69, 22, 100, 100, -1 },
    { 9, 0, 69, 22, 100, 100, -1 },
    { 10, 0, 69, 22, 90, 90, -1 },
    { 11, 0, 69, 22, 100, 100, -1 }
};
static const int game03Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 100, 100, -1 },
    { 2, 0, 69, 22, 100, 100, -1 },
    { 3, 0, 69, 22, 100, 100, -1 },
    { 4, 0, 69, 22, 100, 100, -1 },
    { 5, 0, 69, 22, 100, 100, -1 },
    { 6, 0, 69, 22, 100, 100, -1 },
    { 7, 0, 69, 22, 100, 100, -1 },
    { 8, 0, 69, 22, 100, 100, -1 },
    { 9, 0, 69, 22, 100, 100, -1 },
    { 10, 0, 69, 22, 100, 100, -1 },
    { 11, 0, 69, 22, 100, 100, -1 },
    { 12, 0, 69, 22, 100, 100, -1 },
    { 13, 0, 69, 22, 100, 100, -1 },
    { 14, 0, 69, 22, 100, 100, -1 }
};
static const int game04Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 100, 100, -1 },
    { 2, 0, 69, 22, 100, 100, -1 },
    { 3, 0, 69, 22, 100, 100, -1 },
    { 4, 0, 69, 22, 100, 100, -1 },
    { 5, 0, 69, 22, 100, 100, -1 },
    { 6, 0, 69, 22, 90, 90, -1 },
    { 7, 0, 69, 22, 100, 100, -1 },
    { 8, 0, 69, 22, 100, 100, -1 },
    { 9, 0, 69, 22, 100, 100, -1 }
};
static const int game05Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 90, 90, -1 },
    { 2, 0, 69, 22, 95, 95, -1 },
    { 3, 0, 69, 22, 90, 90, -1 },
    { 4, 0, 69, 22, 90, 90, -1 },
    { 5, 0, 69, 22, 90, 90, -1 },
    { 6, 0, 69, 22, 90, 90, -1 },
    { 7, 0, 69, 22, 90, 90, -1 },
    { 8, 0, 69, 22, 90, 90, -1 },
    { 9, 0, 69, 22, 90, 90, -1 },
    { 10, 0, 69, 22, 90, 90, -1 },
    { 11, 0, 69, 22, 90, 90, -1 }
};
static const int game06Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 100, 100, -1 },
    { 2, 0, 69, 22, 100, 100, -1 },
    { 3, 0, 69, 22, 110, 110, -1 },
    { 4, 0, 69, 22, 100, 100, -1 },
    { 5, 0, 69, 22, 100, 100, -1 },
    { 6, 0, 69, 22, 100, 100, -1 },
    { 7, 0, 69, 22, 100, 100, -1 },
    { 8, 0, 69, 22, 100, 100, -1 },
    { 9, 0, 69, 22, 100, 100, -1 },
    { 10, 0, 69, 22, 100, 100, -1 }
};
static const int game07Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 100, 100, -1 },
    { 2, 0, 69, 22, 100, 100, -1 },
    { 3, 0, 69, 22, 110, 110, -1 },
    { 4, 0, 69, 22, 100, 100, -1 },
    { 5, 0, 69, 22, 100, 100, -1 },
    { 6, 0, 69, 22, 110, 110, -1 },
    { 7, 0, 69, 22, 105, 105, -1 },
    { 8, 0, 69, 22, 110, 110, -1 },
    { 9, 0, 69, 22, 100, 100, -1 },
    { 10, 0, 69, 22, 100, 100, -1 }
};
static const int game08Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 100, 100, -1 },
    { 2, 0, 69, 22, 100, 100, -1 },
    { 3, 0, 69, 22, 100, 100, -1 },
    { 4, 0, 69, 22, 100, 100, -1 },
    { 5, 0, 69, 22, 100, 100, -1 },
    { 6, 0, 69, 22, 105, 105, -1 },
    { 7, 0, 69, 22, 120, 120, -1 },
    { 8, 0, 69, 22, 100, 100, -1 },
    { 9, 0, 69, 22, 100, 100, -1 },
    { 10, 0, 69, 22, 110, 110, -1 }
};
static const int game09Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 90, 90, -1 },
    { 2, 0, 69, 22, 90, 90, -1 },
    { 3, 0, 69, 22, 90, 90, -1 },
    { 4, 0, 69, 22, 90, 90, -1 },
    { 5, 0, 69, 22, 90, 90, -1 },
    { 6, 0, 69, 22, 90, 90, -1 },
    { 7, 0, 69, 22, 90, 90, -1 }
};
static const int game10Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 110, 110, -1 },
    { 2, 0, 69, 22, 110, 110, -1 },
    { 3, 0, 69, 22, 110, 110, -1 },
    { 4, 0, 69, 22, 110, 110, -1 },
    { 5, 0, 69, 22, 110, 110, -1 },
    { 6, 0, 69, 22, 120, 120, -1 },
    { 7, 0, 69, 22, 127, 127, -1 }
};
static const int game11Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 60, 60, -1 },
    { 2, 0, 69, 22, 80, 80, -1 },
    { 3, 0, 69, 22, 80, 80, -1 }
};
static const int game12Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 80, 80, -1 },
    { 2, 0, 69, 22, 80, 80, -1 },
    { 3, 0, 69, 22, 80, 80, -1 },
    { 4, 0, 69, 22, 90, 90, -1 },
    { 5, 0, 69, 22, 80, 80, -1 }
};
static const int game13Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 75, 75, -1 },
    { 2, 0, 69, 22, 80, 80, -1 },
    { 3, 0, 69, 22, 80, 80, -1 },
    { 4, 0, 69, 22, 110, 110, -1 },
    { 5, 0, 69, 22, 80, 80, -1 },
    { 6, 0, 69, 22, 80, 80, -1 }
};
static const int game14Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 80, 80, -1 },
    { 2, 0, 69, 22, 75, 75, -1 },
    { 3, 0, 69, 22, 90, 90, -1 },
    { 4, 0, 69, 22, 80, 80, -1 },
    { 5, 0, 69, 22, 80, 80, -1 }
};
static const int game15Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 80, 80, -1 },
    { 2, 0, 69, 22, 110, 110, -1 },
    { 3, 0, 69, 22, 120, 120, -1 },
    { 4, 0, 69, 22, 100, 100, -1 },
    { 5, 0, 69, 22, 85, 85, -1 },
    { 6, 0, 69, 22, 95, 95, -1 }
};
static const int game16Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 65, 65, -1 },
    { 2, 0, 69, 22, 75, 75, -1 },
    { 3, 0, 69, 22, 60, 60, -1 },
    { 4, 0, 69, 22, 80, 80, -1 },
    { 5, 0, 69, 22, 100, 100, -1 }
};
static const int game17Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 75, 75, -1 },
    { 2, 0, 69, 22, 100, 100, -1 },
    { 3, 0, 69, 22, 90, 90, -1 },
    { 4, 0, 69, 22, 80, 80, -1 }
};
static const int game18Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 75, 75, -1 },
    { 2, 0, 69, 22, 80, 80, -1 },
    { 3, 0, 69, 22, 90, 90, -1 },
    { 4, 0, 69, 22, 80, 80, -1 },
    { 5, 0, 69, 22, 110, 110, -1 }
};
static const int game19Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 80, 80, -1 },
    { 2, 0, 69, 22, 100, 100, -1 },
    { 3, 0, 69, 22, 90, 90, -1 },
    { 4, 0, 69, 22, 90, 90, -1 }
};
static const int game20Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 80, 80, -1 },
    { 2, 0, 69, 22, 80, 80, -1 },
    { 3, 0, 69, 22, 80, 80, -1 },
    { 4, 0, 69, 22, 80, 80, -1 },
    { 5, 0, 69, 22, 80, 80, -1 },
    { 6, 0, 69, 22, 127, 127, -1 },
    { 7, 0, 69, 22, 80, 80, -1 }
};
static const int taitosData[][7] = {
    { 0 },
    { 1, 0, 77, 0, 115, 115, -1 }
};
static const int base16Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 70, 70, -1 },
    { 2, 0, 69, 22, 60, 60, -1 }
};
static const int game21Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 90, 90, -1 },
    { 2, 0, 69, 22, 100, 100, -1 },
    { 3, 0, 69, 22, 100, 100, -1 },
    { 4, 0, 69, 22, 100, 100, -1 },
    { 5, 0, 69, 22, 100, 100, -1 },
    { 6, 0, 69, 22, 100, 100, -1 },
    { 7, 0, 69, 22, 90, 90, -1 },
    { 8, 0, 69, 22, 100, 100, -1 },
    { 9, 0, 69, 22, 100, 100, -1 },
    { 10, 0, 69, 22, 110, 110, -1 },
    { 11, 0, 69, 22, 90, 90, -1 }
};
static const int game22Data[][7] = {
    { 0 },
    { 1, 0, 69, 22, 90, 90, -1 },
    { 2, 0, 69, 22, 100, 100, -1 },
    { 3, 0, 69, 22, 100, 100, -1 },
    { 4, 0, 69, 22, 100, 100, -1 },
    { 5, 0, 69, 22, 100, 100, -1 },
    { 6, 0, 69, 22, 90, 90, -1 },
    { 7, 0, 69, 22, 100, 100, -1 },
    { 8, 0, 69, 22, 100, 100, -1 },
    { 9, 0, 69, 22, 100, 100, -1 },
    { 10, 0, 69, 22, 90, 90, -1 }
};
const SecodeTbl secodeTbl[] = {
    { VAB_BASE00, 0 },
    { VAB_BASE00, 1 },
    { VAB_BASE00, 2 },
    { VAB_BASE00, 3 },
    { VAB_BASE00, 4 },
    { VAB_BASE00, 5 },
    { VAB_BASE00, 6 },
    { VAB_BASE00, 7 },
    { VAB_BASE00, 8 },
    { VAB_BASE00, 9 },
    { VAB_BASE00, 10 },
    { VAB_BASE00, 11 },
    { VAB_BASE00, 12 },
    { VAB_BASE00, 13 },
    { VAB_BASE00, 14 },
    { VAB_BASE00, 15 },
    { VAB_BASE01, 1 },
    { VAB_BASE01, 2 },
    { VAB_BASE02, 1 },
    { VAB_BASE02, 2 },
    { VAB_BASE03, 1 },
    { VAB_BASE03, 2 },
    { VAB_BASE03, 3 },
    { VAB_BASE03, 4 },
    { VAB_BASE04, 1 },
    { VAB_BASE04, 2 },
    { VAB_BASE04, 3 },
    { VAB_BASE06, 1 },
    { VAB_BASE06, 2 },
    { VAB_BASE06, 3 },
    { VAB_BASE07, 1 },
    { VAB_BASE07, 2 },
    { VAB_BASE08, 1 },
    { VAB_BASE08, 2 },
    { VAB_BASE08, 3 },
    { VAB_BASE08, 4 },
    { VAB_BASE08, 5 },
    { VAB_BASE08, 6 },
    { VAB_BASE09, 1 },
    { VAB_BASE09, 2 },
    { VAB_BASE10, 1 },
    { VAB_BASE11, 1 },
    { VAB_BASE11, 2 },
    { VAB_BASE11, 3 },
    { VAB_BASE11, 4 },
    { VAB_BASE12, 1 },
    { VAB_BASE12, 2 },
    { VAB_BASE12, 3 },
    { VAB_BASE12, 5 },
    { VAB_BASE12, 6 },
    { VAB_BASE12, 7 },
    { VAB_BASE12, 8 },
    { VAB_BASE12, 9 },
    { VAB_BASE13, 1 },
    { VAB_BASE13, 2 },
    { VAB_BASE13, 3 },
    { VAB_BASE13, 4 },
    { VAB_BASE14, 1 },
    { VAB_BASE14, 2 },
    { VAB_BASE15, 1 },
    { VAB_BASE16, 1 },
    { VAB_BASE16, 2 },
    { VAB_GAME21, 1 },
    { VAB_GAME21, 2 },
    { VAB_GAME21, 3 },
    { VAB_GAME21, 4 },
    { VAB_GAME21, 5 },
    { VAB_GAME21, 6 },
    { VAB_GAME21, 7 },
    { VAB_GAME21, 8 },
    { VAB_GAME21, 9 },
    { VAB_GAME21, 10 },
    { VAB_GAME21, 11 },
    { VAB_GAME22, 1 },
    { VAB_GAME22, 2 },
    { VAB_GAME22, 3 },
    { VAB_GAME22, 4 },
    { VAB_GAME22, 5 },
    { VAB_GAME22, 6 },
    { VAB_GAME22, 7 },
    { VAB_GAME22, 8 },
    { VAB_GAME22, 9 },
    { VAB_GAME22, 10 },
    { VAB_TAITOS, 1 }
};
const int sound_access[][6] = {
    { (int) RF_sndcom, 16, Rom_sndcom_base00_vh, Rom_sndcom_base00_vb, (int) base00Data },
    { (int) RF_sndcom, 3, Rom_sndcom_base01_vh, Rom_sndcom_base01_vb, (int) base01Data },
    { (int) RF_sndcom, 3, Rom_sndcom_base02_vh, Rom_sndcom_base02_vb, (int) base02Data },
    { (int) RF_sndcom, 5, Rom_sndcom_base03_vh, Rom_sndcom_base03_vb, (int) base03Data },
    { (int) RF_sndcom, 4, Rom_sndcom_base04_vh, Rom_sndcom_base04_vb, (int) base04Data },
    { (int) RF_sndcom, 4, Rom_sndcom_base05_vh, Rom_sndcom_base05_vb, (int) base05Data },
    { (int) RF_sndcom, 4, Rom_sndcom_base06_vh, Rom_sndcom_base06_vb, (int) base06Data },
    { (int) RF_sndcom, 3, Rom_sndcom_base07_vh, Rom_sndcom_base07_vb, (int) base07Data },
    { (int) RF_sndcom, 7, Rom_sndcom_base08_vh, Rom_sndcom_base08_vb, (int) base08Data },
    { (int) RF_sndcom, 3, Rom_sndcom_base09_vh, Rom_sndcom_base09_vb, (int) base09Data },
    { (int) RF_sndcom, 2, Rom_sndcom_base10_vh, Rom_sndcom_base10_vb, (int) base10Data },
    { (int) RF_sndcom, 5, Rom_sndcom_base11_vh, Rom_sndcom_base11_vb, (int) base11Data },
    { (int) RF_sndcom, 10, Rom_sndcom_base12_vh, Rom_sndcom_base12_vb, (int) base12Data },
    { (int) RF_sndcom, 5, Rom_sndcom_base13_vh, Rom_sndcom_base13_vb, (int) base13Data },
    { (int) RF_sndcom, 3, Rom_sndcom_base14_vh, Rom_sndcom_base14_vb, (int) base14Data },
    { (int) RF_sndcom, 4, Rom_sndcom_base15_vh, Rom_sndcom_base15_vb, (int) base15Data },
    { (int) RF_sndcom, 3, Rom_sndcom_base16_vh, Rom_sndcom_base16_vb, (int) base16Data },
    { (int) RF_sndcom, 12, Rom_sndcom_game21_vh, Rom_sndcom_game21_vb, (int) game21Data },
    { (int) RF_sndcom, 11, Rom_sndcom_game22_vh, Rom_sndcom_game22_vb, (int) game22Data },
    { (int) RF_sndcom, 2, Rom_sndcom_taitos_vh, Rom_sndcom_taitos_vb, (int) taitosData }
};
const int char_sa[][6] = {
    { (int) RF_se00rom, 12, Rom_se00rom_game00_vh, Rom_se00rom_game00_vb, (int) game00Data },
    { (int) RF_se01rom, 11, Rom_se01rom_game01_vh, Rom_se01rom_game01_vb, (int) game01Data },
    { (int) RF_se02rom, 12, Rom_se02rom_game02_vh, Rom_se02rom_game02_vb, (int) game02Data },
    { (int) RF_se03rom, 15, Rom_se03rom_game03_vh, Rom_se03rom_game03_vb, (int) game03Data },
    { (int) RF_se04rom, 10, Rom_se04rom_game04_vh, Rom_se04rom_game04_vb, (int) game04Data },
    { (int) RF_se05rom, 12, Rom_se05rom_game05_vh, Rom_se05rom_game05_vb, (int) game05Data },
    { (int) RF_se06rom, 11, Rom_se06rom_game06_vh, Rom_se06rom_game06_vb, (int) game06Data },
    { (int) RF_se07rom, 11, Rom_se07rom_game07_vh, Rom_se07rom_game07_vb, (int) game07Data },
    { (int) RF_se08rom, 11, Rom_se08rom_game08_vh, Rom_se08rom_game08_vb, (int) game08Data },
    { (int) RF_se09rom, 8, Rom_se09rom_game09_vh, Rom_se09rom_game09_vb, (int) game09Data },
    { (int) RF_se10rom, 8, Rom_se10rom_game10_vh, Rom_se10rom_game10_vb, (int) game10Data },
    { (int) RF_se11rom, 4, Rom_se11rom_game11_vh, Rom_se11rom_game11_vb, (int) game11Data },
    { (int) RF_se12rom, 6, Rom_se12rom_game12_vh, Rom_se12rom_game12_vb, (int) game12Data },
    { (int) RF_se13rom, 7, Rom_se13rom_game13_vh, Rom_se13rom_game13_vb, (int) game13Data },
    { (int) RF_se14rom, 6, Rom_se14rom_game14_vh, Rom_se14rom_game14_vb, (int) game14Data },
    { (int) RF_se15rom, 7, Rom_se15rom_game15_vh, Rom_se15rom_game15_vb, (int) game15Data },
    { (int) RF_se16rom, 6, Rom_se16rom_game16_vh, Rom_se16rom_game16_vb, (int) game16Data },
    { (int) RF_se17rom, 5, Rom_se17rom_game17_vh, Rom_se17rom_game17_vb, (int) game17Data },
    { (int) RF_se18rom, 6, Rom_se18rom_game18_vh, Rom_se18rom_game18_vb, (int) game18Data },
    { (int) RF_se19rom, 5, Rom_se19rom_game19_vh, Rom_se19rom_game19_vb, (int) game19Data },
    { (int) RF_se20rom, 8, Rom_se20rom_game20_vh, Rom_se20rom_game20_vb, (int) game20Data }
};
const int seq_sa[][6] = {
    { (int) RF_bgm00rom, 3, Rom_bgm00rom_bestn_vh, Rom_bgm00rom_bestn_vb, 0, 1 },
    { (int) RF_bgm01rom, 3, Rom_bgm01rom_clear_vh, Rom_bgm01rom_clear_vb, 0, 1 },
    { (int) RF_bgm02rom, 12, Rom_bgm02rom_conti_vh, Rom_bgm02rom_conti_vb, 0, 1 },
    { (int) RF_bgm03rom, 16, Rom_bgm03rom_game1_vh, Rom_bgm03rom_game1_vb, 0, 1 },
    { (int) RF_bgm04rom, 15, Rom_bgm04rom_game4_vh, Rom_bgm04rom_game4_vb, 0, 1 },
    { (int) RF_bgm05rom, 3, Rom_bgm05rom_over_vh, Rom_bgm05rom_over_vb, 0, 1 },
    { (int) RF_bgm06rom, 12, Rom_bgm06rom_select_vh, Rom_bgm06rom_select_vb, 0, 1 },
    { (int) RF_bgm07rom, 10, Rom_bgm07rom_select2_vh, Rom_bgm07rom_select2_vb, 0, 1 },
    { (int) RF_bgm08rom, 17, Rom_bgm08rom_taisen2_vh, Rom_bgm08rom_taisen2_vb, 0, 1 },
    { (int) RF_bgm09rom, 12, Rom_bgm09rom_taisen3_vh, Rom_bgm09rom_taisen3_vb, 0, 1 },
    { (int) RF_bgm10rom, 17, Rom_bgm10rom_game2_vh, Rom_bgm10rom_game2_vb, 0, 1 },
    { (int) RF_bgm11rom, 23, Rom_bgm11rom_ending_vh, Rom_bgm11rom_ending_vb, 0, 1 },
    { (int) RF_bgm12rom, 19, Rom_bgm12rom_demo_vh, Rom_bgm12rom_demo_vb, 0, 1 },
    { (int) RF_bgm13rom, 12, Rom_bgm13rom_name_vh, Rom_bgm13rom_name_vb, 0, 1 },
    { (int) RF_bgm14rom, 3, Rom_bgm14rom_cpu_vh, Rom_bgm14rom_cpu_vb, 0, 1 }
};
const int seqTbl[][5] = {
    { (int) RF_bgm00rom, Rom_bgm00rom_best_seq, VAB_BGM, 110, 100 },
    { (int) RF_bgm01rom, Rom_bgm01rom_clear_seq, VAB_BGM, 110, 100 },
    { (int) RF_bgm02rom, Rom_bgm02rom_continue_seq, VAB_BGM, 100, 100 },
    { (int) RF_bgm03rom, Rom_bgm03rom_game1_seq, VAB_BGM, 90, 118 },
    { (int) RF_bgm04rom, Rom_bgm04rom_game4_seq, VAB_BGM, 90, 177 },
    { (int) RF_bgm05rom, Rom_bgm05rom_over_seq, VAB_BGM, 128, 100 },
    { (int) RF_bgm06rom, Rom_bgm06rom_select_seq, VAB_BGM, 100, 100 },
    { (int) RF_bgm07rom, Rom_bgm07rom_select2_seq, VAB_BGM, 100, 100 },
    { (int) RF_bgm08rom, Rom_bgm08rom_taisen2_seq, VAB_BGM, 90, 156 },
    { (int) RF_bgm09rom, Rom_bgm09rom_taisen3_seq, VAB_BGM, 90, 213 },
    { (int) RF_bgm10rom, Rom_bgm10rom_game2_seq, VAB_BGM, 85, 70 },
    { (int) RF_bgm11rom, Rom_bgm11rom_ending_seq, VAB_BGM, 110, 100 },
    { (int) RF_bgm12rom, Rom_bgm12rom_demo_seq, VAB_BGM, 110, 100 },
    { (int) RF_bgm13rom, Rom_bgm13rom_name_seq, VAB_BGM, 90, 100 },
    { (int) RF_bgm14rom, Rom_bgm14rom_cpu_seq, VAB_BGM, 80, 100 }
};
char *soundCodeName[] = {
    "BEST", "CLEAR", "CONTINUE", "GAME1", "GAME4", "OVER", "SELECT", "SELECT2", "TAISEN2", "TAISEN3", "GAME2",
    "ENDING", "DEMO", "NAME", "CPU"
};
char *seCodeName[] = {
    "NOP", "SHOT_1P", "SHOT_2P", "TOUCH_BUBBLE_BUBBLE", "TOUCH_BUBBLE_CEILING", "TOUCH_GAMEOVER", "DISPOSE_BUBBLE",
    "DISPOSE_BUBBLE_MORE", "FALL_1", "FALL_2", "OJAMA", "BUBBLE_SHAKE", "BUBBLE_REFLECT_WALL",
    "BUBBLE_REFLECT_CEILING", "GUN", "METAL", "BUBBLE_MOVE", "STAR_BUBBLE", "CHALLANGE", "COIN", "POINT1",
    "POINT2", "POINT3", "POINT4", "ENERGY1", "ENERGY2", "ENERGY3", "GAME_OVER", "THANK_YOU", "SUPER PUZZLE BOBBLE",
    "HYU_HYU", "DON_HYU", "SBUBBLE_SHOT", "SBUBBLE_MOVE", "SBUBBLE_REFLECT", "SBUBBLE_TOUCH1", "SBUBBLE_TOUCH2",
    "SBUBBLE_TOUCH3", "OMEN1", "OMEN2", "RAINBOW_CHANGE", "CURSOR", "DETERMINE", "CANCEL", "PAUSE",
    "REFLECT_BLOCK", "DUMPER_REFLECT", "BASE_MOVE", "STARBUBBLE2", "DUMPER_SYNPATHY", "DUMPER_BROKE",
    "LBUBBLE DISPOSE", "LBUBBLE CEILING", "ready", "go", "out", "clear", "conveyor reflect", "conveyor move",
    "chain kirakira", "cpu vs disp", "cpu door close", "EV1_MOG", "EV1_PINKY", "EV1_MR_A", "EV1_PUKADON",
    "EV1_TOM", "EV1_YUM", "EV1_CATCH_KUN", "EV1_WOLO", "EV1_MISST", "EV1_FUNGILA", "EV1_KATZE", "EV2_MOG",
    "EV2_PINKY", "EV2_MR_A", "EV2_PUKADON", "EV2_TOMYUM", "EV2_CATCH_KUN", "EV2_WOLO", "EV2_MISST", "EV2_FUNGILA",
    "EV2_KATZE", "CATCH_THE_HEART"
};
char *cvCodeName00[] = {
    "name", "appear", "attack", "attack 2", "lattack", "lattack 2", "damage", "win", "ureshii", "kando", "yaru"
};
char *cvCodeName01[] =
        { "name", "appear", "attack", "attack 2", "lattack", "damage", "win", "kangeki", "ikuwayo", "namida" };
char *cvCodeName02[] = {
    "name", "appear", "attack", "attack 2", "lattack", "damage", "win", "yoshi", "hakase", "ureshii", "yaruzo"
};
char *cvCodeName03[] = {
    "name", "attack", "attack 2", "lattack", "fungun", "gerocho", "giee", "itaindana", "ugiee", "ugu", "win",
    "nandana", "shiawase", "yarudo"
};
char *cvCodeName04[] = { "name", "appear", "appear 2", "attack", "attack 2", "damage", "win", "yoder", "ikuzo" };
char *cvCodeName05[] = {
    "name", "appear(RC de GO)", "attack(JET de GO)", "attack 2(JET de GO)", "lattack(DENSHA de GO)", "damage",
    "win", "win 2", "isshoni", "shiawase", "ikuzo"
};
char *cvCodeName06[] =
        { "name", "appear", "attack", "attack 2", "lattack", "damage", "win", "kekeke", "tanoshii", "yaruzo" };
char *cvCodeName07[] = {
    "name", "chu", "attack", "attack 2", "lattack", "damage(aaa)", "damage(make)", "win", "shiawase", "iiwa"
};
char *cvCodeName08[] =
        { "name", "appear", "attack", "attack2", "lattack", "damage", "win", "nakinagara", "tasogare", "ureshii" };
char *cvCodeName09[] = { "name", "koshakuna", "madamada", "win", "oroka", "beautiful", "yare" };
char *cvCodeName10[] = { "appear", "nakayoshi", "lattack", "damage", "win", "yum", "yaruzo" };
char *cvCodeName11[] = { "appear", "attack", "lattack" };
char *cvCodeName12[] = { "appear", "attack", "lattack", "damage", "win" };
char *cvCodeName13[] = { "appear", "attack", "lattack", "damage", "win", "lose" };
char *cvCodeName14[] = { "appear", "attack", "lattack", "damage", "lose" };
char *cvCodeName15[] = { "appear", "attack", "lattack", "damage", "win", "lose" };
char *cvCodeName16[] = { "appear", "attack", "lattack", "damage", "lose" };
char *cvCodeName17[] = { "attack", "lattack", "damage", "win" };
char *cvCodeName18[] = { "attack", "lattack", "damage", "win", "lose" };
char *cvCodeName19[] = { "attack", "lattack", "damage", "win" };
char *cvCodeName20[] = { "appear", "attack", "lattack", "lattack 2", "damage", "damage 2", "lose" };
const unsigned int cvCodeName[][3] = {
    { 11, (unsigned int) cvCodeName00, (unsigned int) "MOG voice" },
    { 10, (unsigned int) cvCodeName01, (unsigned int) "PINKY voice" },
    { 11, (unsigned int) cvCodeName02, (unsigned int) "MR-A voice" },
    { 14, (unsigned int) cvCodeName03, (unsigned int) "PUKADOn voice" },
    { 9, (unsigned int) cvCodeName04, (unsigned int) "TOM voice" },
    { 11, (unsigned int) cvCodeName05, (unsigned int) "CATCH-KUN voice" },
    { 10, (unsigned int) cvCodeName06, (unsigned int) "WOLO voice" },
    { 10, (unsigned int) cvCodeName07, (unsigned int) "missT voice" },
    { 10, (unsigned int) cvCodeName08, (unsigned int) "FUNGILA voice" },
    { 7, (unsigned int) cvCodeName09, (unsigned int) "KATZE voice" },
    { 7, (unsigned int) cvCodeName10, (unsigned int) "YUM voice" },
    { 3, (unsigned int) cvCodeName11, (unsigned int) "MOG SE" },
    { 5, (unsigned int) cvCodeName12, (unsigned int) "PINKY SE" },
    { 6, (unsigned int) cvCodeName13, (unsigned int) "MR-A SE" },
    { 5, (unsigned int) cvCodeName14, (unsigned int) "PUKADOn SE" },
    { 6, (unsigned int) cvCodeName15, (unsigned int) "TOM SE" },
    { 5, (unsigned int) cvCodeName16, (unsigned int) "CATCH-KUN SE" },
    { 4, (unsigned int) cvCodeName17, (unsigned int) "WOLO SE" },
    { 5, (unsigned int) cvCodeName18, (unsigned int) "missT SE" },
    { 4, (unsigned int) cvCodeName19, (unsigned int) "FUNGILA SE" },
    { 7, (unsigned int) cvCodeName20, (unsigned int) "KATZE SE" }
};
const unsigned char cv2vnTbl[][2] = {
    { 0 },
    { 0, 1 },
    { 0, 2 },
    { 0, 3 },
    { 0, 4 },
    { 0, 5 },
    { 0, 6 },
    { 0, 7 },
    { 0, 8 },
    { 0, 9 },
    { 0, 10 },
    { 1 },
    { 1, 1 },
    { 1, 2 },
    { 1, 3 },
    { 1, 4 },
    { 1, 5 },
    { 1, 6 },
    { 1, 7 },
    { 1, 8 },
    { 1, 9 },
    { 2 },
    { 2, 1 },
    { 2, 2 },
    { 2, 3 },
    { 2, 4 },
    { 2, 5 },
    { 2, 6 },
    { 2, 7 },
    { 2, 8 },
    { 2, 9 },
    { 2, 10 },
    { 3 },
    { 3, 1 },
    { 3, 2 },
    { 3, 3 },
    { 3, 4 },
    { 3, 5 },
    { 3, 6 },
    { 3, 7 },
    { 3, 8 },
    { 3, 9 },
    { 3, 10 },
    { 3, 11 },
    { 3, 12 },
    { 3, 13 },
    { 4 },
    { 4, 1 },
    { 4, 2 },
    { 4, 3 },
    { 4, 4 },
    { 4, 5 },
    { 4, 6 },
    { 4, 7 },
    { 4, 8 },
    { 5 },
    { 5, 1 },
    { 5, 2 },
    { 5, 3 },
    { 5, 4 },
    { 5, 5 },
    { 5, 6 },
    { 5, 7 },
    { 5, 8 },
    { 5, 9 },
    { 5, 10 },
    { 6 },
    { 6, 1 },
    { 6, 2 },
    { 6, 3 },
    { 6, 4 },
    { 6, 5 },
    { 6, 6 },
    { 6, 7 },
    { 6, 8 },
    { 6, 9 },
    { 7 },
    { 7, 1 },
    { 7, 2 },
    { 7, 3 },
    { 7, 4 },
    { 7, 5 },
    { 7, 6 },
    { 7, 7 },
    { 7, 8 },
    { 7, 9 },
    { 8 },
    { 8, 1 },
    { 8, 2 },
    { 8, 3 },
    { 8, 4 },
    { 8, 5 },
    { 8, 6 },
    { 8, 7 },
    { 8, 8 },
    { 8, 9 },
    "\t",
    { 9, 1 },
    { 9, 2 },
    { 9, 3 },
    { 9, 4 },
    { 9, 5 },
    { 9, 6 },
    "\n",
    { 10, 1 },
    { 10, 2 },
    { 10, 3 },
    { 10, 4 },
    { 10, 5 },
    { 10, 6 },
    { 11 },
    { 11, 1 },
    { 11, 2 },
    { 12 },
    { 12, 1 },
    { 12, 2 },
    { 12, 3 },
    { 12, 4 },
    "\r",
    { 13, 1 },
    { 13, 2 },
    { 13, 3 },
    { 13, 4 },
    { 13, 5 },
    { 14 },
    { 14, 1 },
    { 14, 2 },
    { 14, 3 },
    { 14, 4 },
    { 15 },
    { 15, 1 },
    { 15, 2 },
    { 15, 3 },
    { 15, 4 },
    { 15, 5 },
    { 16 },
    { 16, 1 },
    { 16, 2 },
    { 16, 3 },
    { 16, 4 },
    { 17 },
    { 17, 1 },
    { 17, 2 },
    { 17, 3 },
    { 18 },
    { 18, 1 },
    { 18, 2 },
    { 18, 3 },
    { 18, 4 },
    { 19 },
    { 19, 1 },
    { 19, 2 },
    { 19, 3 },
    { 20 },
    { 20, 1 },
    { 20, 2 },
    { 20, 3 },
    { 20, 4 },
    { 20, 5 },
    { 20, 6 }
};
