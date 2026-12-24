// sel.c -- the choice of the mode and of the characters, "ready, go", and the signs for won and lost

#include "common.h"

static BBANM anmBubStar[43];
static BBANM anmBubRainbow[18];
static TEXDEFENV slTexDefEnv = {
    { 7, 1, 0, 0, 0, 0, 0, 1, 14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 1, 7, 0, 0, 0, 0, 1, 2, 0 }, 71,
    { 0, 0, 0, 0, 0, 0, 0 }, 8, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, 20, { 0, 1, 0, 1, 0, 0, 0 }, 66, { 0, 0 }, 74,
    { 0, 0, 0, 0, 0, 0 }, 59, { 0, 0 }, 73
};
static DVECTOR cursorID[10] = {
    { -1, 9 },
    { 36, 3 },
    { 37, 2 },
    { 38, 6 },
    { 39, 4 },
    { 40, 5 },
    { 41, 1 },
    { 42, 7 },
    { 43, 8 },
    { -1, 0 }
};
static const unsigned long tex1Reg[][4] __attribute__((aligned(16))) = {
    { 0x1000000000008001L, 14, 0, 20 },
    { 0x1000000000008001L, 14, 32, 20 }
};
static const unsigned long testReg[][4] __attribute__((aligned(16))) = {
    { 0x1000000000008001L, 0xE, 0x5000F, 0x47 },
    { 0x1000000000008001L, 0xE, 0x3200F, 0x47 },
    { 0x1000000000008001L, 0xE, 0x3000F, 0x47 }
};
static const PLANM p0pat0[] = {
    { 9, 16, 16, 8, 0, 1, 64 },
    { 0, 17, 18, 0, 0, 8, 0 },
    { 1, 17, 18, 0, 0, 8, 0 },
    { 2, 17, 18, 0, 0, 8, 0 },
    { 3, 17, 18, 0, 0, 8, 0 },
    { 4, 17, 18, 0, 0, 8, 0 },
    { 5, 17, 18, 0, 0, 8, 0 },
    { 6, 17, 18, 0, 0, 8, 0 },
    { 7, 17, 18, 0, 0, 8, 71 },
    { 8, 64, 64, 10, -1, 32, 0 },
    { 8, 64, 64, 10, -1, 16, 0 },
    { 8, 64, 64, 10, 11, 16, 65 }
};
static const PLANM p1pat0[] = {
    { 10, 12, 17, 0, 8, 1, 64 },
    { 11, 12, 16, 0, 8, 6, 0 },
    { 13, 12, 16, 0, 8, 6, 0 },
    { 14, 12, 16, 0, 8, 6, 0 },
    { 12, 12, 16, 0, 8, 6, 0 },
    { 14, 12, 16, 0, 8, 6, 0 },
    { 13, 12, 16, 0, 8, 6, 69 },
    { 15, 14, 20, -8, 8, 10, 0 },
    { 15, 14, 20, -8, 8, 10, 0 },
    { 16, 14, 20, -8, 8, 10, 0 },
    { 17, 14, 20, -8, 8, 10, 66 }
};
static const PLANM p2pat0[] = {
    { 40, 17, 28, 4, 56, 1, 64 },
    { 18, 12, 20, 0, 8, 4, 133 },
    { 19, 12, 20, 0, 8, 4, 0 },
    { 20, 12, 20, 0, 8, 4, 0 },
    { 19, 12, 20, 0, 8, 4, 195 },
    { 21, 12, 20, 0, 8, 4, 0 },
    { 18, 12, 20, 0, 8, -4, 133 },
    { 19, 12, 20, 0, 8, -4, 0 },
    { 20, 12, 20, 0, 8, -4, 0 },
    { 19, 12, 20, 0, 8, -4, 195 },
    { 21, 12, 20, 0, 8, -4, 0 },
    { 18, 12, 20, 0, 8, 4, 133 },
    { 19, 12, 20, 0, 8, 4, 0 },
    { 20, 12, 20, 0, 8, 4, 0 },
    { 19, 12, 20, 0, 8, 4, 195 },
    { 21, 12, 20, 0, 8, 4, 0 },
    { 18, 12, 20, 0, 8, -4, 133 },
    { 19, 12, 20, 0, 8, -4, 0 },
    { 20, 12, 20, 0, 8, -4, 0 },
    { 19, 12, 20, 0, 8, -4, 195 },
    { 21, 12, 20, 0, 8, -4, 0 },
    { 18, 12, 20, 0, 8, 4, 133 },
    { 19, 12, 20, 0, 8, 4, 0 },
    { 20, 12, 20, 0, 8, 4, 0 },
    { 19, 12, 20, 0, 8, 4, 195 },
    { 21, 12, 20, 0, 8, 4, 0 },
    { 18, 12, 20, 0, 8, -4, 133 },
    { 19, 12, 20, 0, 8, -4, 0 },
    { 20, 12, 20, 0, 8, -4, 0 },
    { 19, 12, 20, 0, 8, -4, 195 },
    { 21, 12, 20, 0, 8, -4, 0 },
    { 18, 12, 20, 0, 8, 4, 133 },
    { 19, 12, 20, 0, 8, 4, 0 },
    { 20, 12, 20, 0, 8, 4, 0 },
    { 19, 12, 20, 0, 8, 4, 195 },
    { 21, 12, 20, 0, 8, 4, 0 },
    { 18, 12, 20, 0, 8, -4, 133 },
    { 19, 12, 20, 0, 8, -4, 0 },
    { 20, 12, 20, 0, 8, -4, 0 },
    { 19, 12, 20, 0, 8, -4, 195 },
    { 21, 12, 20, 0, 8, -4, 0 },
    { 18, 12, 20, 0, 8, 4, 133 },
    { 19, 12, 20, 0, 8, 4, 0 },
    { 20, 12, 20, 0, 8, 4, 0 },
    { 19, 12, 20, 0, 8, 4, 195 },
    { 21, 12, 20, 0, 8, 4, 0 },
    { 22, 16, 20, 5, 5, 4, 0 },
    { 23, 16, 20, 5, 5, 4, 0 },
    { 24, 16, 20, 5, 5, 4, 0 },
    { 25, 16, 20, 5, 5, 4, 0 },
    { 26, 16, 20, 5, 5, 4, 0 },
    { 27, 16, 20, 5, 5, 4, 0 },
    { 28, 16, 20, 5, 5, 4, 0 },
    { 29, 16, 20, 5, 5, 4, 0 },
    { 30, 16, 20, 5, 5, 4, 0 },
    { 31, 16, 20, 5, 5, 4, 0 },
    { 32, 16, 20, 5, 5, 4, 0 },
    { 33, 16, 20, 5, 5, 4, 0 },
    { 34, 16, 20, 5, 5, 4, 0 },
    { 35, 16, 20, 5, 5, 4, 0 },
    { 36, 16, 20, 5, 5, 4, 123 },
    { 37, 17, 28, 4, 8, 8, 0 },
    { 38, 17, 28, 4, 8, 8, 0 },
    { 39, 17, 28, 4, 8, 8, 0 },
    { 40, 17, 28, 4, 8, 10, 0 },
    { 41, 17, 28, 4, 8, 10, 0 },
    { 42, 17, 28, 4, 8, 10, 0 },
    { 43, 17, 28, 4, 8, 10, 0 },
    { 44, 17, 28, 4, 8, 10, 0 },
    { 43, 17, 28, 4, 8, 1, 64 }
};
static const PLANM p3pat0[] = {
    { 45, 12, 16, 0, 8, 1, 64 },
    { 46, 12, 16, 0, 8, 16, 0 },
    { 47, 12, 16, 0, 8, 8, 0 },
    { 48, 12, 16, 0, 8, 4, 0 },
    { 49, 12, 16, 0, 8, 8, 0 },
    { 50, 12, 16, 0, 8, 16, 0 },
    { 49, 12, 16, 0, 8, 8, 0 },
    { 48, 12, 16, 0, 8, 4, 0 },
    { 47, 12, 16, 0, 8, 8, 71 },
    { 51, 12, 16, 0, 8, 5, 0 },
    { 52, 12, 16, 0, 8, 5, 0 },
    { 53, 12, 16, 0, 8, 2, 0 },
    { 54, 12, 16, 0, 8, 12, 0 },
    { 55, 12, 16, 0, 8, 4, 0 },
    { 56, 12, 16, 0, 8, 4, 0 },
    { 57, 12, 16, 0, 8, 4, 0 },
    { 58, 12, 16, 0, 8, 2, 0 },
    { 59, 12, 16, 0, 8, 6, 0 },
    { 60, 12, 16, 0, 8, 6, 65 }
};
static const PLANM p4pat0[] = {
    { 61, 27, 23, 4, 8, 1, 64 },
    { 62, 20, 19, 0, 8, 6, 130 },
    { 63, 20, 19, 0, 8, 6, 0 },
    { 64, 20, 19, 0, 8, 6, 0 },
    { 65, 20, 19, 0, 8, 6, 0 },
    { 64, 20, 19, 0, 8, 6, 0 },
    { 63, 20, 19, 0, 8, 6, 0 },
    { 62, 20, 19, 0, 8, 6, 0 },
    { 66, 20, 19, 0, 8, 6, 0 },
    { 67, 20, 19, 0, 8, 6, 0 },
    { 68, 20, 19, 0, 8, 6, 0 },
    { 67, 20, 19, 0, 8, 6, 0 },
    { 66, 20, 19, 0, 8, 6, 203 },
    { 63, 20, 19, 0, 8, 4, 0 },
    { 69, 20, 19, 0, 8, 4, 0 },
    { 70, 20, 19, 0, 8, 4, 0 },
    { 71, 20, 19, 0, 8, 4, 0 },
    { 72, 20, 19, 0, 8, 4, 0 },
    { 73, 20, 19, 0, 8, 4, 0 },
    { 74, 20, 19, 0, 8, 4, 0 },
    { 71, 20, 19, 0, 8, 4, 0 },
    { 69, 20, 19, 0, 8, 4, 84 },
    { 75, 26, 20, 24, 8, 6, 0 },
    { 76, 26, 20, 24, 8, 6, 0 },
    { 77, 26, 20, 24, 8, 6, 0 },
    { 78, 26, 20, 24, 8, 6, 0 },
    { 79, 26, 20, 24, 8, 6, 0 },
    { 80, 26, 20, 24, 8, 6, 0 },
    { 81, 26, 20, 24, 8, 6, 0 },
    { 82, 26, 20, 24, 8, 6, 0 },
    { 83, 26, 20, 24, 8, 6, 0 },
    { 84, 26, 20, 24, 8, 4, 0 },
    { 85, 26, 20, 24, 8, 4, 0 },
    { 86, 26, 20, 24, 8, 1, 64 }
};
static const PLANM p5pat0[] = {
    { 87, 20, 20, -8, 8, 1, 64 },
    { 88, 18, 21, 0, 8, 6, 130 },
    { 89, 18, 21, 0, 8, 6, 0 },
    { 90, 18, 21, 0, 8, 6, 0 },
    { 91, 18, 21, 0, 8, 6, 0 },
    { 92, 18, 21, 0, 8, 6, 0 },
    { 93, 18, 21, 0, 8, 6, 0 },
    { 94, 18, 21, 0, 8, 6, 0 },
    { 95, 18, 21, 0, 8, 6, 0 },
    { 96, 18, 21, 0, 8, 6, 0 },
    { 97, 18, 21, 0, 8, 6, 0 },
    { 98, 18, 21, 0, 8, 6, 0 },
    { 99, 18, 21, 0, 8, 6, 0 },
    { 100, 18, 21, 0, 8, 6, 0 },
    { 101, 18, 21, 0, 8, 6, 0 },
    { 102, 18, 21, 0, 8, 6, 0 },
    { 103, 18, 21, 0, 8, 6, 0 },
    { 104, 18, 21, 0, 8, 6, 0 },
    { 105, 18, 21, 0, 8, 6, 0 },
    { 106, 18, 21, 0, 8, 6, 0 },
    { 107, 18, 21, 0, 8, 6, 211 },
    { 108, 18, 21, 0, 8, 6, 0 },
    { 109, 18, 21, 0, 8, 6, 0 },
    { 110, 18, 21, 0, 8, 6, 0 },
    { 111, 18, 21, 0, 8, 6, 0 },
    { 112, 18, 21, 0, 8, 6, 0 },
    { 113, 18, 21, 0, 8, 6, 89 },
    { 114, 20, 18, 0, 8, 6, 0 },
    { 115, 20, 18, 0, 8, 6, 0 },
    { 116, 20, 18, 0, 8, 6, 0 },
    { 117, 20, 18, 0, 8, 6, 0 },
    { 118, 20, 18, 0, 8, 12, 0 },
    { 119, 20, 18, 0, 8, 6, 0 },
    { 120, 20, 18, 0, 8, 6, 0 },
    { 121, 20, 18, 0, 8, 6, 0 },
    { 122, 20, 18, 0, 8, 6, 0 },
    { 123, 20, 18, 0, 8, 6, 0 },
    { 124, 20, 18, 0, 8, 6, 64 }
};
static const PLANM p6pat0[] = {
    { 125, 18, 23, 4, 32, 1, 64 },
    { 126, 17, 22, 0, 8, 4, 131 },
    { 127, 17, 22, 0, 8, 4, 0 },
    { 128, 17, 22, 0, 8, 4, 0 },
    { 129, 17, 22, 0, 8, 4, 0 },
    { 130, 17, 22, 0, 8, 4, 0 },
    { 129, 17, 22, 0, 8, 4, 0 },
    { 128, 17, 22, 0, 8, 4, 0 },
    { 127, 17, 22, 0, 8, 4, 199 },
    { 131, 17, 22, 0, 8, 4, 0 },
    { 132, 17, 22, 0, 8, 4, 0 },
    { 133, 17, 22, 0, 8, 4, 0 },
    { 134, 17, 22, 0, 8, 4, 0 },
    { 135, 17, 22, 0, 8, 4, 0 },
    { 136, 17, 22, 0, 8, 4, 131 },
    { 137, 17, 22, 0, 8, 4, 0 },
    { 138, 17, 22, 0, 8, 4, 0 },
    { 139, 17, 22, 0, 8, 4, 0 },
    { 140, 17, 22, 0, 8, 4, 0 },
    { 139, 17, 22, 0, 8, 4, 0 },
    { 138, 17, 22, 0, 8, 4, 0 },
    { 137, 17, 22, 0, 8, 4, 199 },
    { 135, 17, 22, 0, 8, 4, 0 },
    { 134, 17, 22, 0, 8, 4, 0 },
    { 133, 17, 22, 0, 8, 4, 0 },
    { 132, 17, 22, 0, 8, 4, 0 },
    { 131, 17, 22, 0, 8, 4, 89 },
    { 141, 14, 20, -4, 8, 8, 0 },
    { 142, 14, 20, -4, 8, 8, 0 },
    { 143, 14, 20, -4, 8, 8, 0 },
    { 144, 14, 20, -4, 8, 8, 0 },
    { 141, 14, 20, -4, 8, 8, 0 },
    { 143, 14, 20, -4, 8, 8, 69 }
};
static const PLANM p7pat0[] = {
    { 145, 20, 22, 0, -4, 1, 64 },
    { 146, 22, 18, 0, 12, 3, 129 },
    { 147, 22, 18, 0, 12, 3, 0 },
    { 148, 22, 18, 0, 12, 3, 0 },
    { 149, 22, 18, 0, 12, 3, 0 },
    { 150, 22, 18, 0, 12, 3, 0 },
    { 151, 22, 18, 0, 12, 3, 0 },
    { 152, 22, 18, 0, 12, 3, 198 },
    { 153, 22, 20, 8, 12, 3, 0 },
    { 154, 22, 20, 8, 12, 3, 0 },
    { 155, 22, 20, 8, 12, 3, 0 },
    { 156, 22, 20, 8, 12, 3, 0 },
    { 157, 22, 20, 8, 12, 3, 0 },
    { 158, 22, 20, 8, 12, 3, 0 },
    { 159, 22, 20, 8, 12, 3, 0 },
    { 160, 22, 20, 8, 12, 3, 0 },
    { 161, 22, 20, 8, 12, 3, 0 },
    { 162, 22, 20, 8, 12, 3, 0 },
    { 146, 22, 18, 0, 12, 3, 130 },
    { 147, 22, 18, 0, 12, 3, 0 },
    { 148, 22, 18, 0, 12, 3, 0 },
    { 149, 22, 18, 0, 12, 3, 0 },
    { 150, 22, 18, 0, 12, 3, 0 },
    { 151, 22, 18, 0, 12, 3, 0 },
    { 152, 22, 18, 0, 12, 3, 198 },
    { 153, 22, 20, 8, 12, 3, 0 },
    { 154, 22, 20, 8, 12, 3, 0 },
    { 155, 22, 20, 8, 12, 3, 0 },
    { 156, 22, 20, 8, 12, 3, 0 },
    { 157, 22, 20, 8, 12, 3, 0 },
    { 158, 22, 20, 8, 12, 3, 0 },
    { 159, 22, 20, 8, 12, 3, 0 },
    { 160, 22, 20, 8, 12, 3, 0 },
    { 161, 22, 20, 8, 12, 3, 0 },
    { 162, 22, 20, 8, 12, 3, 97 },
    { 163, 43, 33, 5, 12, 5, 0 },
    { 164, 43, 33, 5, 12, 5, 0 },
    { 165, 43, 33, 5, 12, 5, 0 },
    { 166, 43, 33, 5, 12, 5, 0 },
    { 167, 43, 33, 5, 12, 5, 0 },
    { 168, 43, 33, 5, 12, 5, 0 },
    { 169, 43, 33, 5, 12, 5, 0 },
    { 170, 43, 33, 5, 12, 5, 0 },
    { 171, 43, 33, 5, 12, 5, 0 },
    { 172, 43, 33, 5, 12, 5, 0 },
    { 173, 43, 33, 5, 12, 5, 0 },
    { 174, 43, 33, 5, 12, 5, 64 }
};
static const PLANM p8pat0[] = {
    { 211, 10, 13, -24, 0, 1, 64 },
    { 175, 19, 19, 0, 0, 5, 0 },
    { 176, 19, 19, 0, 0, 5, 0 },
    { 177, 19, 19, 0, 0, 5, 0 },
    { 178, 19, 19, 0, 0, 5, 0 },
    { 179, 19, 19, 0, 0, 5, 0 },
    { 180, 19, 19, 0, 0, 5, 0 },
    { 181, 19, 19, 0, 0, 5, 0 },
    { 182, 19, 19, 0, 0, 5, 0 },
    { 183, 19, 19, 0, 0, 5, 0 },
    { 184, 19, 19, 0, 0, 5, 0 },
    { 185, 19, 19, 0, 0, 5, 0 },
    { 186, 19, 19, 0, 0, 5, 0 },
    { 187, 19, 19, 0, 0, 5, 0 },
    { 188, 19, 19, 0, 0, 5, 0 },
    { 189, 19, 19, 0, 0, 5, 0 },
    { 190, 19, 19, 0, 0, 5, 0 },
    { 191, 19, 19, 0, 0, 5, 0 },
    { 192, 19, 19, 0, 0, 5, 81 },
    { 212, 10, 13, -36, 0, 6, 130 },
    { 213, 10, 13, -36, 0, 6, 0 },
    { 210, 10, 13, -36, 0, 6, 0 },
    { 211, 10, 13, -36, 0, 6, 0 },
    { 210, 10, 13, -36, 0, 6, 0 },
    { 213, 10, 13, -36, 0, 6, 197 },
    { 216, 10, 13, -36, 0, 6, 0 },
    { 214, 10, 13, -36, 0, 6, 0 },
    { 215, 10, 13, -36, 0, 6, 0 },
    { 214, 10, 13, -36, 0, 6, 73 }
};
static const PLANM p8pat1[] = {
    { 200, 14, 20, -8, 0, -1, 64 },
    { 193, 19, 19, 0, 0, 5, 0 },
    { 194, 19, 19, 0, 0, 5, 0 },
    { 195, 19, 19, 0, 0, 5, 0 },
    { 196, 19, 19, 0, 0, 5, 67 },
    { 197, 14, 20, 12, 0, 6, 130 },
    { 198, 14, 20, 12, 0, 6, 0 },
    { 199, 14, 20, 12, 0, 6, 0 },
    { 200, 14, 20, 12, 0, 6, 0 },
    { 201, 14, 20, 12, 0, 6, 0 },
    { 198, 14, 20, 12, 0, 6, 197 },
    { 202, 14, 20, 12, 0, 6, 0 },
    { 203, 14, 20, 12, 0, 6, 0 },
    { 204, 14, 20, 12, 0, 6, 0 },
    { 205, 14, 20, 12, 0, 6, 0 },
    { 206, 14, 20, 12, 0, 6, 0 },
    { 207, 14, 20, 12, 0, 6, 0 },
    { 208, 14, 20, 12, 0, 6, 0 },
    { 209, 14, 20, 12, 0, 6, 0 },
    { 208, 14, 20, 12, 0, 6, 0 },
    { 209, 14, 20, 12, 0, 6, 0 },
    { 207, 14, 20, 12, 0, 6, 0 },
    { 206, 14, 20, 12, 0, 6, 75 }
};
static const PLANM p9pat0[] = {
    { 224, 16, 14, 0, 0, 1, 64 },
    { 217, 16, 14, 0, 0, 5, 130 },
    { 218, 16, 14, 0, 0, 5, 0 },
    { 219, 16, 14, 0, 0, 5, 0 },
    { 220, 16, 14, 0, 0, 5, 195 },
    { 221, 16, 14, 0, 0, 5, 0 },
    { 222, 16, 14, 0, 0, 5, 0 },
    { 223, 16, 14, 0, 0, 5, 0 },
    { 224, 16, 14, 0, 0, 5, 0 },
    { 225, 16, 14, 0, 0, 5, 0 },
    { 226, 16, 14, 0, 0, 5, 0 },
    { 227, 16, 14, 0, 0, 5, 0 },
    { 228, 16, 14, 0, 0, 5, 75 },
    { 229, 22, 20, -12, 0, 6, 0 },
    { 230, 22, 20, -12, 0, 6, 0 },
    { 231, 22, 20, -12, 0, 6, 0 },
    { 232, 22, 20, -12, 0, 6, 0 },
    { 233, 22, 20, -12, 0, 6, 0 },
    { 234, 22, 20, -12, 0, 6, 0 },
    { 235, 22, 20, -12, 0, 6, 0 },
    { 236, 22, 20, -12, 0, 6, 65 }
};
static const unsigned int plAnmData[][2] = {
    { (unsigned int) p9pat0, 13 },
    { (unsigned int) p3pat0, 9 },
    { (unsigned int) p2pat0, 61 },
    { (unsigned int) p6pat0, 27 },
    { (unsigned int) p4pat0, 22 },
    { (unsigned int) p5pat0, 27 },
    { (unsigned int) p1pat0, 7 },
    { (unsigned int) p7pat0, 35 },
    { (unsigned int) p8pat0, 19 },
    { (unsigned int) p0pat0, 9 }
};
static int bgmTaskFlag = -1;
int selectStatus;
TEXTRENV cmTexEnv[13] __attribute__((aligned(16)));
TEXTRENV mdTexEnv[54];
TEXTRENV pcTexEnv[80];
int tutoID[2];
int bgmStatus;
static int gameID;
static int modeID;
static int char1st;
static short charID[2];
short charInv[2];
static short handicap[2];
static DVECTOR selpStatus[2];
static u_long128 pTexSelCm[15160];
static u_long128 pTexSelMd[27872];
static u_long128 pTexSelPc[75558];
static u_long128 pTexSelCh[197482];
static u_long128 *pDefFontColor;
TEXTRENV chTexEnv[237];
static int bgmRequest;
static int pnumCnt[2];
static DVECTOR pnumPos[2];
static int cursorCnt;
static char *mdBgPkt;
static DVECTOR nxScroll;
static int tornadoSize;
static DVECTOR tornadoDeg;
static DVECTOR tornadoPos;
static DVECTOR tornadoAlpha;
static int tornadoMsize;
static RSPRITEu tornadoPkt[12];
static TRANSENV tornadoEnv[12];
static char tMask[960];
static char *pcBgPkt;
static int pcBgWidth;
static DVECTOR pcBgPos[16][3];
static DVECTOR bubAnmCnt[2][14];
static int cycleBub;
static int cycleBubCnt;
static int panelScissor;
static int panelScissorSpd;
static int pcSize;
static int baseScissor;
static int iconStatus;
static int iconRange;
static int iconDeg;
static DVECTOR charStatus[2];
static DVECTOR charAnm[2];
static int charOld[2];
static int charLoop[2];
static int charColor[2];
static DVECTOR faceStatus[2];
static DVECTOR facePos[2];
static DVECTOR tomyumAnm[2];
static int tomyumLoop[2];
static DVECTOR tomyumConfetti[2];
static int katzeAnmCnt[2];
static DVECTOR nameData[2];
static int titleScissor;
int bubAlpha;

/*
================
startBgmTask

A task, because loading the music takes a while.
================
*/
static void startBgmTask(void)
{
    int bgm = bgmRequest;
    int time = frame;

    if (bgmStatus != bgm) {
        if (bgmStatus) {
            stopBgm(bgmStatus);

            bgmStatus = 0;
            ttDelayTask(5);
        }

        startBgm(bgm);
        bgmStatus = bgm;
    }

    bgmTaskFlag = -1;
}

/*
================
StartSelBgm
================
*/
void StartSelBgm(int bgm)
{
    if (bgmTaskFlag >= 0) {
        ttStopTask(bgmTaskFlag, 0);
    }

    bgmRequest = bgm;

    bgmTaskFlag = ttStartTask(TGROUP, startBgmTask, 0, 4096, TPRIO);
}

/*
================
StopSelBgm
================
*/
void StopSelBgm(void)
{
    int bgm;

    if (bgmTaskFlag >= 0) {
        ttStopTask(bgmTaskFlag, 0);
        bgmTaskFlag = -1;
    }

    bgm = bgmStatus;

    if (bgm) {
        stopBgm(bgm);

        bgmStatus = 0;
    }
}

/*
================
InitSelTexture
================
*/
void InitSelTexture(void)
{
    static int sel1stFlag = 0;
    TEXTRENV *tc;
    TEXTRENV *tm;
    TEXTRENV *tp;
    char *buf;
    int b;
    int bp;
    int cmax;
    int mmax;
    int pmax;
    int hmax;
    int i;
    int j;
    int k;

    if (sel1stFlag) {
        return;
    }
    sel1stFlag = 1;

    initRacFile(RF_selcrom);
    initRacFile(RF_selmrom);
    initRacFile(RF_selprom);
    initRacFile(RF_selhrom);

    bp = 14460;

    k = 0;

    cmax = RF_selcrom[0].fileNum - 1;
    buf = (char *) pTexSelCm;
    tc = cmTexEnv;

    b = bp;
    for (i = 0; i < cmax; i++, tc++) {
        j = LoadTexture(tc, RF_selcrom, i, &buf);
        if (j > k) {
            k = j;
        }

        j = b + tc->cBlock;
        tc->tex01.CBP = tc->bbb1.DBP = b;
        tc->tex01.TBP0 = tc->bbb0.DBP = j;

        if (i == 0) {
            bp = b = tc->pBlock + j;

            pDefFontColor = tc->pClut;
        }
    }

    initRacFile(RF_selcrom);

    mmax = RF_selmrom[0].fileNum - 1;
    buf = (char *) pTexSelMd;
    tm = mdTexEnv;

    b = bp;
    for (i = 0; i < mmax; i++, tm++) {
        j = LoadTexture(tm, RF_selmrom, i, &buf);
        if (j > k) {
            k = j;
        }

        j = b + tm->cBlock;
        tm->tex01.CBP = tm->bbb1.DBP = b;
        tm->tex01.TBP0 = tm->bbb0.DBP = j;
    }

    initRacFile(RF_selmrom);

    pmax = RF_selprom[0].fileNum - 1;
    buf = (char *) pTexSelPc;
    tp = pcTexEnv;

    b = bp;
    for (i = 0; i < pmax; i++, tp++) {
        j = LoadTexture(tp, RF_selprom, i, &buf);
        if (j > k) {
            k = j;
        }

        j = b + tp->cBlock;
        tp->tex01.CBP = tp->bbb1.DBP = b;
        tp->tex01.TBP0 = tp->bbb0.DBP = j;
    }

    initRacFile(RF_selprom);

    hmax = RF_selhrom[0].fileNum - 1;
    buf = (char *) pTexSelCh;
    tp = chTexEnv;

    b = bp;
    for (i = 0; i < hmax; i++, tp++) {
        j = LoadTexture(tp, RF_selhrom, i, &buf);
        if (j > k) {
            k = j;
        }

        j = b + tp->cBlock;
        tp->tex01.CBP = tp->bbb1.DBP = b;
        tp->tex01.TBP0 = tp->bbb0.DBP = j;
    }

    initRacFile(RF_selhrom);
}

/*
================
color32x32

Loads palette id of the letters with 32 pixels, unless it is there already.
================
*/
static int color32x32(ttOT *otp, int id, int flag)
{
    static int lastColor;
    TEXTRENV *tp;
    u_long128 *cp;
    int i;

    tp = cmTexEnv;

    if (flag == 0 && id == lastColor) {
        return 0;
    }
    lastColor = id;

    if (id > 0) {
        cp = &tp[1].pPixel[id * 4];
    } else {
        cp = tp->pClut;
    }

    *(long *) otp->otP = 0x10000000;
    ((long *) otp->otP)[1] = 0x11000000;
    otp->otP++;

    OT_REF(otp, &tp->gt3, 5);

    i = tp->sClut >> 4;
    *(long *) otp->otP = ((long) (unsigned int) cp << 32) | 0x30000000 | i;
    ((long *) otp->otP)[1] = (long) (unsigned int) (i | 0x51000000) << 32;
    otp->otP++;

    OT_REF(otp, tp, 3);

    return 4;
}

/*
================
DispPadTutorial

The buttons and what they do here.
================
*/
int DispPadTutorial(ttOT *otp, SPRITEu *sp, int type, int x, int y, int z, int otz, int a)
{
    static short boardType[7] = { 0, 1, 2, 3, 4, 1, 1 };
    static unsigned int boardUvTbl[5][4] = {
        { 0, 0x02001300, 4864, 256 },
        { 0, 0x09000900, 2304, 1152 },
        { 0, 0x09000900, 2304, 1152 },
        { 0, 0x09000900, 2304, 1152 },
        { 0, 0x09000900, 2304, 1152 }
    };
    static unsigned short keyUvTbl[9][4] = {
        { 0, 0, 304, 304 },
        { 384, 0, 304, 304 },
        { 768, 0, 304, 304 },
        { 1152, 0, 304, 304 },
        { 1648, 0, 368, 368 },
        { 1456, 0, 176, 368 },
        { 768, 336, 368, 176 },
        { 0, 320, 352, 192 },
        { 384, 304, 352, 208 }
    };
    static short keyPosTbl[7][3][4] = {
        {
            { 5, 192, 32 },
            { 1, 2112, 48 },
            { 2, 3328, 48 }
        },
        {
            { 5, 336, 296 },
            { 2, 272, 504 },
            { 1, 272, 696 }
        },
        {
            { 5, 336, 344 },
            { 1, 272, 632 },
            { -1 }
        },
        {
            { 5, 336, 296 },
            { 1, 272, 504 },
            { 2, 272, 696 }
        },
        {
            { 6, 240, 256 },
            { 5, 336, 504 },
            { 1, 272, 776 }
        },
        {
            { 5, 336, 296 },
            { 2, 272, 504 },
            { 1, 272, 696 }
        },
        {
            { 6, 240, 344 },
            { 2, 272, 504 },
            { 1, 272, 696 }
        }
    };
    TEXTRENV *tb;
    TEXTRENV *tp;
    unsigned int *bd;
    short *bp;
    unsigned short *bt;
    unsigned long gt;
    unsigned long pr;
    int bx;
    int by;
    int u;
    int v;
    int w;
    int h;
    int n;
    int i;
    int j;

    tb = &mdTexEnv[Rom_selmrom_tim_mdsebtn0_tm2];
    tp = &mdTexEnv[Rom_selmrom_tim_mdsebtp0_tm2];

    n = 0;

    gt = 0x6400000000008001L;

    pr = 342;

    bx = (FB_CENTER_X << 4) - 5120;
    by = (FB_CENTER_Y << 4) - 2048;

    i = boardType[type];
    SetTexture(otp, &tp[i], otz, 0);

    *(long *) &sp->gt0 = gt;
    ((long *) &sp->gt0)[1] = 0x535310;

    *(long *) &sp->prim = pr;
    *(long *) &sp->rgbaq0 = ((long) a << 24) | 0x808080;

    bd = boardUvTbl[i];

    w = bd[2];
    h = bd[3];

    *(long *) &sp->uv0 = bd[0];
    *(long *) &sp->uv1 = bd[1];
    *(long *) &sp->xyz0 = (bx + x) | ((long) (by + y) << 16) | ((long) z << 32);
    *(long *) &sp->xyz1 = (bx + x + w) | ((long) (by + y + h) << 16) | ((long) z << 32);

    OT_REF(otp, sp, 4);
    sp++;
    n++;

    SetTexture(otp, tb, otz, 0);

    bp = keyPosTbl[type][0];

    for (i = 0; i < 3; i++, bp += 4) {
        j = *bp;
        if (j < 0) {
            continue;
        }
        bt = keyUvTbl[j];

        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;

        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = ((long) a << 24) | 0x808080;

        u = bt[0];
        v = bt[1];
        w = bt[2];
        h = bt[3];

        *(long *) &sp->uv0 = u | ((long) v << 16);
        *(long *) &sp->uv1 = (u + w) | ((long) (v + h) << 16);

        u = bp[1];
        v = bp[2];

        u += x;
        w += u;
        v = y + v + 1;
        h = v + h / 2;
        *(long *) &sp->xyz0 = (bx + u) | ((long) (by + v) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (bx + w) | ((long) (by + h) << 16) | ((long) z << 32);

        OT_REF(otp, sp, 4);
        sp++;
        n++;
    }

    ttAdd2OTZ(shadeOTZP, otz, n);

    return n;
}

/*
================
DispModeTutorial

A picture that explains mode type.
================
*/
int DispModeTutorial(SPRITEu *sp, int type, int x, int y, int z, int a, int dir)
{
    static unsigned short mesUvTbl[36] = {
        6400, 7040, 6272, 3968, 7424, 4096, 4096, 5120, 4736, 5760, 4864, 4096, 2944, 5760, 4608, 4608, 4352, 4096,
        6400, 6400, 6400, 7680, 4608, 5120, 5248, 4224, 3072, 4224, 4096, 5760, 4224, 4480, 6400, 5376, 5376, 3712
    };
    static unsigned long scissorReg[3][4] = {
        { 0x1000000000008001L, 14, 0xDF0000027F0000L, 64 },
        { 0x1000000000008001L, 14, 0xDF000000000000L, 64 },
        { 0x1000000000008001L, 14, 0xDF000000000000L, 64 }
    };
    static int tutoFlag[2];
    static int tutoXpos[2];
    static int tutoCnt[2];
    static int tutoScrl[2];
    TEXTRENV *tp;
    short *scp;
    unsigned long gt;
    unsigned long pr;
    int bx;
    int by;
    int w;
    int scrl;
    int n;
    int i;
    int j;

    tp = &mdTexEnv[Rom_selmrom_tim_mdsetmi0_tm2];

    n = 0;

    if (tutoID[dir] != type) {
        tutoID[dir] = type;
        tutoFlag[dir] = 0;
        tutoScrl[dir] = 0;
        tutoXpos[dir] = dir ? -10240 : 10240;
        tutoCnt[dir] = 60;

        return 0;
    } else if (tutoFlag[dir] == 0) {
        if (--tutoCnt[dir] > 0) {
            return 0;
        }
        tutoFlag[dir] = 1;
    }

    i = tutoFlag[dir];
    bx = tutoXpos[dir];
    if (i < 2) {
        if (dir) {
            bx += 682;
            if (bx > 0) {
                tutoCnt[dir] = 682;
                bx = 0;
                i++;
            }
        } else {
            bx -= 682;
            if (bx < 0) {
                tutoCnt[dir] = 682;
                bx = 0;
                i++;
            }
        }
    } else if (i < 3) {
        j = tutoCnt[dir] / 2;
        if (dir) {
            bx += j;
        } else {
            bx -= j;
        }
        if (j == 0) {
            i++;
        }
        tutoCnt[dir] = j;
    } else if (i < 4) {
        if (dir) {
            bx -= 32;
            if (bx < 0) {
                bx = 0;
                i++;
            }
        } else {
            bx += 32;
            if (bx > 0) {
                bx = 0;
                i++;
            }
        }
    }
    tutoFlag[dir] = i;
    tutoXpos[dir] = bx;

    x -= bx;

    if (i >= 4) {
        tutoScrl[dir]++;
    }
    scrl = tutoScrl[dir] << 4;

    gt = 0x6400000000008001L;

    pr = 342;

    bx = (FB_CENTER_X << 4) - 5120;
    by = (FB_CENTER_Y << 4) - 2048;

    y /= 2;

    SetTexture(shadeOTP, tp, z, 0);

    *(long *) &sp->gt0 = gt;
    ((long *) &sp->gt0)[1] = 0x535310;

    *(long *) &sp->prim = pr;
    *(long *) &sp->rgbaq0 = ((long) a << 24) | 0x808080;
    *(long *) &sp->uv0 = 0;
    *(long *) &sp->uv1 = 0x2001000;
    *(long *) &sp->xyz0 = (bx + x) | ((long) (by + y) << 16) | ((long) z << 32);
    *(long *) &sp->xyz1 = (bx + x + 4096) | ((long) (by + y + 256) << 16) | ((long) z << 32);

    OT_REF(shadeOTP, sp, 4);
    sp++;
    n++;

    SetTexture(shadeOTP, &tp[type + 1], z, 0);

    w = mesUvTbl[type];

    i = x / 16 + 5;
    if (i < 0) {
        i = 0;
    } else if (i >= 640) {
        i = 639;
    }
    j = x / 16 + 251;
    if (j < 0) {
        j = 0;
    } else if (j >= 640) {
        j = 639;
    }
    scp = (short *) adjustScissor((unsigned short) i, (unsigned short) j, 0, 223);
    i = dir + 1;
    ((sceGsScissor *) &scissorReg[i][2])->SCAX0 = scp[0];
    ((sceGsScissor *) &scissorReg[i][2])->SCAX1 = scp[1];
    ((sceGsScissor *) &scissorReg[i][2])->SCAY0 = scp[2];
    ((sceGsScissor *) &scissorReg[i][2])->SCAY1 = scp[3];
    OT_REF(shadeOTP, &scissorReg[i], 2);

    scrl += w;

    i = -scrl % (w + 512);
    for (; i < 4096; i += w + 512) {
        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;

        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = ((long) a << 24) | 0x808080;

        *(long *) &sp->uv0 = 0;
        *(long *) &sp->uv1 = w | 0x2000000;

        j = bx + x + i;

        *(long *) &sp->xyz0 = j | ((long) (by + y) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (j + w) | ((long) (by + y + 256) << 16) | ((long) z << 32);

        OT_REF(shadeOTP, sp, 4);
        sp++;
        n++;
    }

    scp = (short *) adjustScissor(0, 639, 0, 223);
    ((sceGsScissor *) &scissorReg[0][2])->SCAX0 = scp[0];
    ((sceGsScissor *) &scissorReg[0][2])->SCAX1 = scp[1];
    ((sceGsScissor *) &scissorReg[0][2])->SCAY0 = scp[2];
    ((sceGsScissor *) &scissorReg[0][2])->SCAY1 = scp[3];
    OT_DATA(shadeOTP, scissorReg, 2);

    ttAdd2OTZ(shadeOTZP, z, n + 2);

    return n;
}

/*
================
dispPcNumber
================
*/
static int dispPcNumber(ttOT *otp, SPRITEu *sp, int x, int y, int z, int a, int pn)
{
    TEXTRENV *tp;
    unsigned long gt;
    unsigned long pr;
    int s;    // unused in the original as well
    int p;    // unused in the original as well
    int i;
    int j;
    int k;
    int n;

    n = 0;

    gt = 0x6400000000008001L;

    pr = 342;

    tp = &pcTexEnv[Rom_selprom_tim_plseln00_tm2];

    k = pnumCnt[pn];
    if (k > 0) {
        i = pnumPos[pn].x - x;
        i = i * k / 20 + x;

        j = pnumPos[pn].y - y;
        j = j * k / 20 + y;

        if (--k <= 0) {
            pnumPos[pn].x = i;
            pnumPos[pn].y = j;
        } else {
            z = 145;
        }
        pnumCnt[pn] = k;
        j /= 2;
    } else {
        pnumPos[pn].x = x;
        pnumPos[pn].y = y;

        i = x;
        j = y / 2;
    }

    SetTexture(otp, &tp[pn], z, 0);

    *(long *) &sp->gt0 = gt;
    ((long *) &sp->gt0)[1] = 0x535310;
    *(long *) &sp->prim = pr;
    *(long *) &sp->rgbaq0 = ((long) a << 24) | 0x808080;
    *(long *) &sp->uv0 = 0;
    *(long *) &sp->uv1 = 0x2000400;
    i += (FB_CENTER_X << 4) - 5120u;
    j += (FB_CENTER_Y << 4) - 2048u;
    *(long *) &sp->xyz0 = (i - 512) | ((long) (j - 128) << 16) | ((long) z << 32);
    *(long *) &sp->xyz1 = (i + 512) | ((long) (j + 128) << 16) | ((long) z << 32);
    OT_REF(otp, sp, 4);
    sp++;
    n++;
    ttAdd2OTZ(shadeOTZP, z, 1);

    return n;
}

/*
================
dispMdCursor
================
*/
static int dispMdCursor(ttOT *otp, SPRITEu *sp, int type, int x, int y, int z, int a, int pnum, int cnt)
{
    static unsigned short cursorUvTbl[5][4] = {
        { 768, 0, 512, 512 },
        { 1280, 0, 65024, 512 },
        { 0, 0, 512, 512 },
        { 511, 511, 65025, 65025 },
        { 512, 0, 65024, 512 }
    };
    static short cursolWork[4][4];
    TEXTRENV *tp;
    unsigned long gt;
    unsigned long pr;
    short *pt;
    int u;
    int v;
    int w;
    int h;
    int aa;
    int i;
    int j;
    int k;
    int n;

    tp = &cmTexEnv[Rom_selcrom____pc_tim_plselr00_tm2];

    n = 0;

    gt = 0x6400000000008001L;

    pr = 342;

    SetTexture(otp, tp, z, 0);

    if (type & 1) {
        *(long *) otp->otP = 0x10000000;
        ((long *) otp->otP)[1] = 0x11000000;
        otp->otP++;

        OT_REF(otp, &tp->gt3, 5);

        i = tp->sClut >> 4;
        *(long *) otp->otP = ((long) (unsigned int) (tp[1].pPixel + 8) << 32) | 0x30000000 | i;
        ((long *) otp->otP)[1] = (long) (unsigned int) (i | 0x51000000) << 32;
        otp->otP++;

        OT_REF(otp, tp, 3);
        ttAdd2OTZ(shadeOTZP, z, 4);
    }

    if (type < 2) {
        y += sini(cnt << 5) / 128;
    } else {
        x += sini((cnt << 4) + 1024) / 64;
        y += sini(cnt << 5) / 128;
    }

    *(long *) &sp->gt0 = gt;
    ((long *) &sp->gt0)[1] = 0x535310;

    *(long *) &sp->prim = pr;
    *(long *) &sp->rgbaq0 = ((long) a << 24) | 0x808080;

    pt = (short *) &cursorUvTbl[type];

    u = pt[0];
    v = pt[1];
    w = pt[2];
    h = pt[3];

    *(long *) &sp->uv0 = u | ((long) v << 16);
    *(long *) &sp->uv1 = (u + w) | ((long) (v + h) << 16);

    i = abs(w);
    u = x + ((FB_CENTER_X << 4) - 5120u) - i / 2;
    j = h < 0 ? -h / 2 : h / 2;
    v = y / 2 + ((FB_CENTER_Y << 4) - 2048u) - j / 2;

    *(long *) &sp->xyz0 = u | ((long) v << 16) | ((long) z << 32);
    *(long *) &sp->xyz1 = (u + i) | ((long) (v + j) << 16) | ((long) z << 32);
    OT_REF(otp, sp, 4);
    sp++;
    n++;

    for (i = 0; i < 2; i++) {
        if (type < 2) {
            j = (i * 32 + cnt) & 0x3F;
            aa = (64 - j) * 2 * a / 128;

            if (type & 1) {
                u = 0x1000300;
                v = 0x2000200;
                w = j * 7 + 256;
            } else {
                u = 0x1000200;
                v = 33555200;
                w = -j * 7 - 256;
            }

            h = 0;
        } else {
            u = 512;
            v = 0x1000300;

            j = (i * 32 + cnt) & 0x3F;
            aa = (64 - j) * 2 * a / 128;

            j = j * 4 + 192;
            w = type < 3 ? -j : j;
            h = (type & 1 ? -j : j) / 2;
        }

        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;

        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = ((long) aa << 24) | 0x808080;

        *(long *) &sp->uv0 = u;
        *(long *) &sp->uv1 = v;

        w += (FB_CENTER_X << 4) - 5120u + x;
        h += (FB_CENTER_Y << 4) - 2048u + y / 2;
        *(long *) &sp->xyz0 = (w - 128) | ((long) (h - 64) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (w + 128) | ((long) (h + 64) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        n++;
    }
    ttAdd2OTZ(shadeOTZP, z, n);

    if (type < 2) {
        tp = &pcTexEnv[Rom_selprom_tim_plses0_tm2];

        i = cursorID[(charID[type] & 0xF)].x - 36;
        SetTexture(otp, &tp[i], z, 0);

        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;
        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = 0x80808080;
        *(long *) &sp->uv0 = 0;
        *(long *) &sp->uv1 = 0x2000200;
        i = (FB_CENTER_X << 4) - 5120u + x;
        j = (FB_CENTER_Y << 4) - 2048u + y / 2;
        *(long *) &sp->xyz0 = (i - 256) | ((long) (j - 288) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (i + 256) | ((long) (j - 32) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        n++;
        ttAdd2OTZ(shadeOTZP, z, 1);

        if (pnum) {
            if (type == 0) {
                i = -768;
                j = -256;
            } else {
                i = 768;
                j = -256;
            }
            i = dispPcNumber(otp, sp, x + i, y + j, z, a, type);
            sp = &sp[i];
            n += i;
        }
    } else if (type < 4) {
        if (pnum) {
            k = type - 2;
            if (k == 0) {
                i = -704;
                j = 128;
            } else {
                i = 768;
                j = 128;
            }
            i = dispPcNumber(otp, sp, x + i, y + j, z, a, k);
            sp = &sp[i];
            n += i;
        }
    }

    return n;
}

/*
================
dispNamePanel
================
*/
static int dispNamePanel(ttOT *otp, SPRITEu *sp, NYORO *wp, int x, int y, int z, int size, int flag)
{
    TEXTRENV *tp = &mdTexEnv[Rom_selmrom_tim_tpanel_tm2];
    unsigned long gt;
    unsigned long pr;
    short *pt;    // unused in the original as well
    int x0;
    int x1;
    int u;    // unused in the original as well
    int v;    // unused in the original as well
    int w;    // unused in the original as well
    int h;    // unused in the original as well
    int cb;
    int cc0;
    int cc1;
    int i;
    int j;
    int k;
    int n;

    n = 0;

    if (flag) {
        if (wp->flag <= 0) {
            wp->flag = 1;
            wp->bCnt = 0;
            wp->fCnt = 0;
            wp->bw = 0;
            wp->cw = 4096;
        }
    } else if (wp->flag > 0) {
        wp->flag = -1;
        wp->bw = size;
        wp->bCnt = 0;
        wp->cCnt = 20;
    }

    j = wp->flag;
    if (j <= 0) {
        i = wp->bCnt;
        wp->bw = (9 - i) * size / 9;

        if (++i >= 10) {
            i = 9;
            wp->flag = 0;
        }
        wp->bCnt = i;
        cb = 4;

        i = wp->cCnt;
        wp->cw = i * 4096 / 20;

        if (--i < 0) {
            i = 0;
        }
        wp->cCnt = i;

        if (i < 10) {
            cc0 = 28;
            cc1 = 24;
        } else {
            cc0 = 20;
            cc1 = 16;
        }
    } else if (j < 2) {
        wp->bw = (size + 2304) * wp->bCnt / 8;
        i = wp->bCnt + 1;
        if (i >= 8) {
            i = 0;
            wp->flag++;
        }
        wp->bCnt = i;

        cb = wp->bCnt <= 8 ? 8 : 4;

        wp->cw = -1;
    } else if (j < 3) {
        i = wp->bCnt;
        j = 20 - i;
        wp->bw = size + j * 2304 / 20;
        if (j < 6) {
            j = 6;
        }
        wp->cw = (j - 6) * 4096 / 14;

        i = wp->bCnt + 1;
        if (i >= 20) {
            i = 0;
            wp->flag++;
        }
        wp->bCnt = i;

        cb = 4;

        if (j > 4) {
            cc0 = cc1 = 4;
        } else {
            cc0 = 20;
            cc1 = 16;
        }
    } else {
        i = wp->bCnt;
        j = i >= 20 ? 40 - i : i;
        wp->bw = size - j * 256 / 20;
        wp->cw = j * 4096 / 20;

        if (i < 20) {
            cb = 4;
            cc0 = 20;
            cc1 = 16;
        } else {
            cb = 12;
            cc0 = 16;
            cc1 = 4;
        }
        if (++i >= 40) {
            i = 0;
        }
        wp->bCnt = i;
    }

    if (flag < 0) {
        i = wp->fCnt;
        cb = cc0 = cc1 = i < 3 ? 32 : 4;

        if (++i > 6) {
            i = 0;
        }
        wp->fCnt = i;
    }

    gt = 0x6400000000008001L;

    pr = 342;

    SetTexture(otp, tp, z, -1);

    *(long *) otp->otP = 0x10000000;
    ((long *) otp->otP)[1] = 0x11000000;
    otp->otP++;

    OT_REF(otp, &tp->gt3, 5);

    i = tp->sClut >> 4;
    cb = (int) &tp[1].pPixel[cb];
    *(long *) otp->otP = ((long) (unsigned int) cb << 32) | 0x30000000 | i;
    ((long *) otp->otP)[1] = (long) (unsigned int) (i | 0x51000000) << 32;
    otp->otP++;

    OT_REF(otp, tp, 3);
    ttAdd2OTZ(shadeOTZP, z, 4);

    cb = ((int *) cb)[7];

    *(long *) &sp->gt0 = gt;
    ((long *) &sp->gt0)[1] = 0x535310;

    *(long *) &sp->prim = 262;
    *(long *) &sp->rgbaq0 = cb;

    x0 = (FB_CENTER_X << 4) - 5120u + x - wp->bw / 2;
    x1 = (FB_CENTER_X << 4) - 5120u + x + wp->bw / 2;
    *(long *) &sp->xyz0 = x0 | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y / 2 - 112) << 16)
            | ((long) z << 32);
    *(long *) &sp->xyz1 = x1 | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y / 2 + 108) << 16)
            | ((long) z << 32);
    OT_REF(otp, sp, 4);
    sp++;
    n++;

    if (wp->bw > 0) {
        for (i = 0; i < 2; i++) {
            *(long *) &sp->gt0 = gt;
            ((long *) &sp->gt0)[1] = 0x535310;
            *(long *) &sp->prim = pr;
            *(long *) &sp->rgbaq0 = 0x80808080;

            if (i == 0) {
                *(long *) &sp->uv0 = 0;
                *(long *) &sp->uv1 = 0x2000100;
                *(long *) &sp->xyz0 = (x0 - 256)
                        | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y / 2 - 128) << 16) | ((long) z << 32);
                *(long *) &sp->xyz1 = x0 | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y / 2 + 128) << 16)
                        | ((long) z << 32);
            } else {
                *(long *) &sp->uv0 = 256;
                *(long *) &sp->uv1 = 0x2000200;
                *(long *) &sp->xyz0 = x1 | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y / 2 - 128) << 16)
                        | ((long) z << 32);
                *(long *) &sp->xyz1 = (x1 + 256)
                        | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y / 2 + 128) << 16) | ((long) z << 32);
            }

            OT_REF(otp, sp, 4);
            sp++;
            n++;
        }
    }

    if (wp->cw >= 0) {
        *(long *) otp->otP = 0x10000000;
        ((long *) otp->otP)[1] = 0x11000000;
        otp->otP++;

        OT_REF(otp, &tp->gt3, 5);

        i = tp->sClut >> 4;
        cc0 = (int) &tp[1].pPixel[cc0];
        *(long *) otp->otP = ((long) (unsigned int) cc0 << 32) | 0x30000000 | i;
        ((long *) otp->otP)[1] = (long) (unsigned int) (i | 0x51000000) << 32;
        otp->otP++;

        OT_REF(otp, tp, 3);
        ttAdd2OTZ(shadeOTZP, z, 4);

        x0 = (FB_CENTER_X << 4) - 5120u + x - size / 2;
        x1 = x0 + size;

        j = wp->cw * 64 / 4096 + 128;

        if (wp->flag > 0) {
            k = 1024;
        } else {
            k = wp->cw * 256 / 4096 + 768;
        }
        for (i = 0; i < 2; i++) {
            *(long *) &sp->gt0 = gt;
            ((long *) &sp->gt0)[1] = 0x535310;
            *(long *) &sp->prim = pr;
            *(long *) &sp->rgbaq0 = 0x80808080;

            *(long *) &sp->uv0 = 0;
            *(long *) &sp->uv1 = 0x2000200;

            if (i == 0) {
                *(long *) &sp->xyz0 = (x0 - j - k)
                        | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y / 2 - j / 2) << 16) | ((long) z << 32);
                *(long *) &sp->xyz1 = (x0 + j - k)
                        | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y / 2 + j / 2) << 16) | ((long) z << 32);
            } else {
                *(long *) &sp->xyz0 = (x1 - j + k)
                        | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y / 2 - j / 2) << 16) | ((long) z << 32);
                *(long *) &sp->xyz1 = (x1 + j + k)
                        | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y / 2 + j / 2) << 16) | ((long) z << 32);
            }

            OT_REF(otp, sp, 4);
            sp++;
            n++;
        }

        *(long *) otp->otP = 0x10000000;
        ((long *) otp->otP)[1] = 0x11000000;
        otp->otP++;

        OT_REF(otp, &tp->gt3, 5);

        i = tp->sClut >> 4;
        cc1 = (int) &tp[1].pPixel[cc1];
        *(long *) otp->otP = ((long) (unsigned int) cc1 << 32) | 0x30000000 | i;
        ((long *) otp->otP)[1] = (long) (unsigned int) (i | 0x51000000) << 32;
        otp->otP++;

        OT_REF(otp, tp, 3);
        ttAdd2OTZ(shadeOTZP, z, 4);

        j = wp->cw * 64 / 4096 + 192;

        if (wp->flag > 0) {
            k = 512;
        } else {
            k = wp->cw * 256 / 4096 + 256;
        }
        for (i = 0; i < 2; i++) {
            *(long *) &sp->gt0 = gt;
            ((long *) &sp->gt0)[1] = 0x535310;
            *(long *) &sp->prim = pr;
            *(long *) &sp->rgbaq0 = 0x80808080;

            *(long *) &sp->uv0 = 0;
            *(long *) &sp->uv1 = 0x2000200;

            if (i == 0) {
                *(long *) &sp->xyz0 = (x0 - j - k)
                        | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y / 2 - j / 2) << 16) | ((long) z << 32);
                *(long *) &sp->xyz1 = (x0 + j - k)
                        | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y / 2 + j / 2) << 16) | ((long) z << 32);
            } else {
                *(long *) &sp->xyz0 = (x1 - j + k)
                        | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y / 2 - j / 2) << 16) | ((long) z << 32);
                *(long *) &sp->xyz1 = (x1 + j + k)
                        | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y / 2 + j / 2) << 16) | ((long) z << 32);
            }

            OT_REF(otp, sp, 4);
            sp++;
            n++;
        }
    }

    ttAdd2OTZ(shadeOTZP, z, n);

    return n;
}

/*
================
dispModeName
================
*/
static int dispModeName(ttOT *otp, SPRITEu *sp, int type, int x, int y, int z, int a, int cnt)
{
    static short nameUvTbl[5][2] = {
        { 3712, 512 },
        { 3200, 512 },
        { 3456, 512 },
        { 3072, 512 },
        { 3968, 1024 }
    };
    TEXTRENV *tp;
    unsigned long gt;
    unsigned long pr;
    int w;
    int h;
    int i;
    int j;    // unused in the original as well

    tp = &mdTexEnv[Rom_selmrom_tim_mdmojib0_tm2];

    gt = 0x6400000000008001L;

    pr = 342;

    SetTexture(otp, &tp[type], z, 0);

    *(long *) &sp->gt0 = gt;
    ((long *) &sp->gt0)[1] = 0x535310;

    *(long *) &sp->prim = pr;
    *(long *) &sp->rgbaq0 = ((long) a << 24) | 0x808080;

    w = nameUvTbl[type][0];
    h = nameUvTbl[type][1];

    *(long *) &sp->uv0 = 0;
    *(long *) &sp->uv1 = w | ((long) h << 16);

    i = cnt >= 20 ? 40 - cnt : cnt;
    i = i * 128 / 20;
    h += i;

    y = (y - i / 2) / 2;
    *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y) << 16) | ((long) z << 32);
    *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + x + w)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048u + y + h / 2) << 16) | ((long) z << 32);
    OT_REF(otp, sp, 4);
    ttAdd2OTZ(shadeOTZP, z, 1);

    return 1;
}

/*
================
dispModeBG
================
*/
static void dispModeBG(ttOT *otp)
{
    static int mdBgCol[3] = { 2, 1, 3 };
    TEXTRENV *tp;
    SPRITEu *sp;
    int bx;
    int by;
    int x;
    int y;
    int scrl;
    int line;
    int i;
    int j;
    int k;    // unused in the original as well
    int n;

    tp = mdTexEnv;

    scrl = nxScroll.x;
    if (scrl >= 5248) {
        scrl -= 5248;
    }

    tp->pClut = NULL;
    SetTexture(otp, tp, 141, -1);

    *(long *) otp->otP = 0x10000000;
    ((long *) otp->otP)[1] = 0x11000000;
    otp->otP++;

    OT_REF(otp, &tp->gt3, 5);

    i = tp->sClut >> 4;
    j = (int) &tp[1].pPixel[mdBgCol[gameStatus.mode] * 4];
    *(long *) otp->otP = ((long) (unsigned int) j << 32) | 0x30000000 | i;
    ((long *) otp->otP)[1] = (long) (unsigned int) (i | 0x51000000) << 32;
    otp->otP++;

    OT_REF(otp, tp, 3);
    ttAdd2OTZ(shadeOTZP, 141, 4);

    sp = (SPRITEu *) mdBgPkt;
    if (frameNo) {
        sp += 24;
    }
    n = 0;
    line = 0;
    for (by = 0; by < 8192; by += 1024) {
        y = (FB_CENTER_Y << 4) - 2048u + by / 2;

        bx = line & 1 ? -scrl : scrl - 5248;
        for (; bx < 10240; bx += 5248) {
            x = (FB_CENTER_X << 4) - 5120u + bx;

            *(long *) &sp->xyz0 = x | ((long) y << 16) | 0x8D00000000L;
            *(long *) &sp->xyz1 = (x + 5248) | ((long) (y + 512) << 16) | 0x8D00000000L;

            OT_REF(otp, sp, 4);
            sp++;
            n++;
        }

        line++;
    }
    ttAdd2OTZ(shadeOTZP, 141, n);

    scrl += 16;
    nxScroll.x = scrl;
}

/*
================
initDispModeBG
================
*/
static void initDispModeBG(void)
{
    SPRITEu *sp;
    unsigned long gt;
    unsigned long pr;
    int i;
    int j;    // unused in the original as well
    int n;

    n = 0;

    sp = ttMalloc(3072);
    FlushCache(0);

    mdBgPkt = (char *) sp;

    gt = 0x6400000000008001L;

    pr = 278;

    for (i = 0; i < 48; i++) {
        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;

        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = 0x80808080;

        *(long *) &sp->uv0 = 0;
        *(long *) &sp->uv1 = 0x4001480;
        sp++;
        n++;
    }
}

static int tornadoFlag = 1;

/*
================
putTornado
================
*/
static int putTornado(ttOT *otp, RSPRITEu *rp, int bx, int by, int z, int a, int deg, int flag)
{
    static unsigned int tornadoClut[7][4] = {
        { 0, 0x80853119 },
        { 0, 0x80853119, 0x0040C0FF },
        { 0, 0x80853119, 0x007070FF },
        { 0, 0x80853119, 0x00FF60FF },
        { 0, 0x80853119, 0x00FFB040 },
        { 0, 0x80853119, 0x0070FF70 },
        { 0, 0x80853119, 0x0040FFFF }
    };
    TEXTRENV *tp;
    TRANSENV *cp;
    u_long128 gt1;
    u_long128 bbb0;
    u_long128 reg0;
    u_long128 dir0;
    u_long128 gt2;
    unsigned long gt;
    unsigned long pr;
    int bp;    // unused in the original as well
    int w;
    int h;
    int i;
    int j;
    int k;

    tp = &cmTexEnv[Rom_selcrom____md_tim_mdseluz3_tm2];
    cp = tornadoEnv;

    gt = 0xA400000000008001L;

    pr = 340;

    gt1 = *(u_long128 *) &tp->gt3;
    bbb0 = *(u_long128 *) &tp->bbb1;
    reg0 = *(u_long128 *) &tp->reg1;
    dir0 = *(u_long128 *) &tp->dir1;
    gt2 = *(u_long128 *) &tp->gt4;

    if (flag) {
        cp += 6;
    }
    for (i = 0; i < 6; i++, rp++, cp++) {
        *(u_long128 *) cp = gt1;
        cp->gt0.NLOOP++;
        *(u_long128 *) &cp->bitbltbuf = bbb0;
        *(long *) &cp->trxpos = 0;
        ((long *) &cp->trxpos)[1] = 81;
        *(u_long128 *) &cp->trxreg = reg0;
        *(u_long128 *) &cp->trxdir = dir0;
        *(u_long128 *) &cp->gt1 = gt2;

        *(long *) otp->otP = 0x10000000;
        ((long *) otp->otP)[1] = 0x11000000;
        otp->otP++;

        OT_REF(otp, cp, 6);

        j = flag == 0 ? i + 1 : 0;

        tornadoClut[j][1] = (tornadoClut[j][1] & 0xFFFFFF) | (tornadoAlpha.x << 24);

        tornadoClut[j][2] = (tornadoClut[j][2] & 0xFFFFFF) | (tornadoAlpha.y << 24);
        j = (int) &tornadoClut[j];
        *(long *) otp->otP = ((long) (unsigned int) j << 32) | 0x30000004;
        ((long *) otp->otP)[1] = 0x5100000400000000L;
        otp->otP++;

        OT_REF(otp, tp, 3);
        ttAdd2OTZ(shadeOTZP, z, 4);

        *(long *) &rp->gt0 = gt;
        ((long *) &rp->gt0)[1] = 0x5353535310L;
        *(long *) &rp->prim = pr;
        *(long *) &rp->rgbaq0 = ((long) a << 24) | 0x808080;
        *(long *) &rp->uv0 = 0;
        *(long *) &rp->uv1 = 10240;
        *(long *) &rp->uv2 = 0x20000000;
        *(long *) &rp->uv3 = 0x20002800;
        j = tornadoSize / 8;
        w = j * 10240 / 4096;
        h = j * 2;
        k = j * 6368 / 4096;
        j = i * 4096 / 6;
        PutRSPRITE(otp, rp, bx, by, z, a, deg + j, k, 0, w, h);
        ttAdd2OTZ(shadeOTZP, z, 1);
    }

    return 6;
}

/*
================
dispBub
================
*/
static int dispBub(ttOT *otp, SPRITEu *sp, int bx, int by, int z, int a, int dir)
{
    TEXTRENV *tp = &cmTexEnv[Rom_selcrom____md_tim_mdseluz0_tm2];
    RSPRITEu *rp = tornadoPkt;
    void *cp = tMask;
    int x;    // unused in the original as well
    int y;    // unused in the original as well
    int uza;    // unused in the original as well
    int deg;
    int i;
    int j;
    int k;    // unused in the original as well
    int n;

    n = 0;

    i = tornadoFlag;
    if (i >= 0) {
        tp[1].pClut = NULL;
        SetTexture(otp, &tp[1], z, -1);

        deg = tornadoDeg.x;

        if (i < 3) {
            j = tornadoDeg.y + 1;
            if (j > 56) {
                j = 56;
            }
            tornadoDeg.y = j;

            tornadoDeg.x = deg - j;
        }

        tornadoAlpha.y = 128;
        tornadoAlpha.x = 128;

        if (i < 2) {
            j = i > 0 ? 4096 : 0;
            i = tornadoSize - 2457;
            if (i < j) {
                i = j;
            }
            tornadoSize = i;
        } else if (i < 3) {
            i = tornadoSize + 2457;
            if (i >= 49152) {
                i = 49152;

                tornadoFlag = 1;
            }
            tornadoSize = i;
        } else if (i <= 4) {
            int z0;
            int z1;

            tornadoSize = 49152;

            if (i < 4) {
                z0 = z;
                z1 = z + 1;
            } else {
                z0 = z + 1;
                z1 = z;
            }
            z += 2;

            tornadoAlpha.x = 128;
            tornadoAlpha.y = 0;
            rp = &rp[putTornado(otp, rp, bx, by, z0, 128, deg, 1)];

            OT_DATA(otp, &testReg[1], 2);
            ttAdd2OTZ(shadeOTZP, z1, 1);

            *(long *) &sp->gt0 = 0x6400000000008001L;
            ((long *) &sp->gt0)[1] = 0x535310;

            *(long *) &sp->prim = 262;
            *(long *) &sp->rgbaq0 = 0x8000;
            *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | 0xFFF00000000L;
            *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
                    | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | 0xFFF00000000L;
            OT_REF(otp, sp, 4);
            sp++;
            n++;
            ttAdd2OTZ(shadeOTZP, z1, 1);

            j = tornadoMsize + 665;
            DispCircle(otp, cp, 48, (FB_CENTER_X << 4) - 5120u + bx, (FB_CENTER_Y << 4) - 2048u + by / 2, 0, j, 0, 1,
                    z1);
            if (j >= 13312) {
                tornadoMsize = 512;
                tornadoFlag = i - 1;
            } else {
                tornadoMsize = j;
            }

            OT_DATA(otp, testReg, 2);
            ttAdd2OTZ(shadeOTZP, z1, 1);

            if (i >= 4) {
                goto putMap;
            }
            tornadoAlpha.x = 0;
            j /= 52;
            if (j > 128) {
                j = 128;
            }
            tornadoAlpha.y = j;
        }

        i = tornadoSize;
        if (i > 4096) {
            rp = &rp[putTornado(otp, rp, bx, by, z, 128, deg, 0)];
        } else {
            SetTexture(otp, tp, z, 0);

            *(long *) &rp->gt0 = 0xA400000000008001L;
            ((long *) &rp->gt0)[1] = 0x5353535310L;

            *(long *) &rp->prim = 340;
            *(long *) &rp->rgbaq0 = 0x80808080;
            *(long *) &rp->uv0 = 0;
            *(long *) &rp->uv1 = 2048;
            *(long *) &rp->uv2 = 0x8000000;
            *(long *) &rp->uv3 = 0x8000800;
            i /= 2;
            OT_DATA(otp, &tex1Reg[1], 2);
            PutRSPRITE(otp, rp, bx, by, z, 128, deg, i / 2, i / 2, i, i);
            OT_DATA(otp, tex1Reg, 2);
            ttAdd2OTZ(shadeOTZP, z, 3);
        }
    }

putMap:
    bx = (FB_CENTER_X << 4) - 5120u + bx;
    by = (FB_CENTER_Y << 4) - 2048u + by / 2;

    SetTexture(shadeOTP, &tp[2], z, 0);

    *(long *) &sp->gt0 = 0x6400000000008001L;
    ((long *) &sp->gt0)[1] = 0x535310;

    *(long *) &sp->prim = 342;
    *(long *) &sp->rgbaq0 = ((long) a << 24) | 0x808080;
    *(long *) &sp->uv0 = 0;
    if (dir) {
        i = 512;
        j = -512;
    } else {
        i = -512;
        j = 512;
    }
    *(long *) &sp->xyz0 = (bx + i) | ((long) (by - 256) << 16) | ((long) z << 32);
    *(long *) &sp->uv1 = 0x4000400;
    *(long *) &sp->xyz1 = (bx + j) | ((long) (by + 256) << 16) | ((long) z << 32);
    OT_REF(otp, sp, 4);
    sp++;
    n++;
    ttAdd2OTZ(shadeOTZP, z, 1);

    return n;
}

static struct modetbl modeTbl[][3] = {
    {
        { 2512, 3072, 3712, 0, 0, 0 },
        { 3520, 4224, 3200, 1, 1, 1 },
        { 4192, 5376, 3456, 2, 2, 2 }
    },
    {
        { 3008, 3456, 3200, 1, 3, 1 },
        { 4096, 4736, 3072, 3, 4, 3 }
    },
    {
        { 2752, 3072, 3200, 1, 5, 1 },
        { 3584, 4224, 3072, 3, 6, 3 },
        { 4128, 5376, 3968, 4, 7, -1 }
    }
};

/*
================
dispModeSelect
================
*/
static SPRITEu *dispModeSelect(SPRITEu *spTop, NYORO *np, int mdn, int decide)
{
    static int mdPnCol[3] = { 2, 1, 3 };
    TEXTRENV *tc;
    TEXTRENV *tm;
    SPRITEu *sp;
    struct modetbl *md;
    unsigned long gt;
    unsigned long pr;
    int x;
    int y;
    int i;
    int j;
    int k;
    int l;

    gt = 0x6400000000008001L;

    pr = 342;

    tc = cmTexEnv;
    tm = mdTexEnv;

    setDefaultEnv(shadeOTP);
    ttAdd2OTZ(shadeOTZP, 141, 1);

    OT_DATA(shadeOTP, &slTexDefEnv, 8);
    ttAdd2OTZ(shadeOTZP, 141, 1);

    sp = spTop + (frameNo ? 128 : 0);

    dispModeBG(shadeOTP);

    SetTexture(shadeOTP, &tm[2], 141, -1);

    *(long *) shadeOTP->otP = 0x10000000;
    ((long *) shadeOTP->otP)[1] = 0x11000000;
    shadeOTP->otP++;

    OT_REF(shadeOTP, &tm[2].gt3, 5);

    i = tm[2].sClut >> 4;
    j = (int) &tm[3].pPixel[mdPnCol[gameStatus.mode] * 4];
    *(long *) shadeOTP->otP = ((long) (unsigned int) j << 32) | 0x30000000 | i;
    ((long *) shadeOTP->otP)[1] = (long) (unsigned int) (i | 0x51000000) << 32;
    shadeOTP->otP++;

    OT_REF(shadeOTP, (tm + 2), 3);
    ttAdd2OTZ(shadeOTZP, 141, 4);

    *(long *) &sp->gt0 = gt;
    ((long *) &sp->gt0)[1] = 0x535310;
    *(long *) &sp->prim = pr;
    *(long *) &sp->rgbaq0 = 0x80808080;
    *(long *) &sp->uv0 = 0;
    *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | 0x8D00000000L;
    *(long *) &sp->uv1 = 0x20002800;
    *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | 0x8D00000000L;
    OT_REF(shadeOTP, sp, 4);
    sp++;
    ttAdd2OTZ(shadeOTZP, 141, 1);

    SetTexture(shadeOTP, tc, 141, -1);
    i = color32x32(shadeOTP, 2, 1);
    ttAdd2OTZ(shadeOTZP, 141, i);
    sp = &sp[PrintFont32(shadeOTP, sp, "MODE SELECT", 1408, 1040, 141, 128)];

    i = tornadoPos.x;
    j = tornadoPos.y;
    if (i < 8960) {
        i += 512;
        if (i > 8960) {
            i = 8960;
        }
        tornadoPos.x = i;
    } else if (j > 1280) {
        j -= 256;
        if (j < 1280) {
            j = 1280;
        }
        tornadoPos.y = j;
    }
    sp = &sp[dispBub(shadeOTP, sp, i, j, 181, 128, 0)];

    sp = &sp[DispPadTutorial(shadeOTP, sp, 1, 392, 2880, 141, 141, 128)];

    i = gameStatus.mode;
    md = modeTbl[i];
    j = i == 1 ? 2 : 3;

    for (i = 0; i < j; i++, np++) {
        x = md->x;
        y = md->y;

        if ((k = i == mdn) != 0) {
            if (decide > 0) {
                k = -1;
            }
        }
        l = md->name != 4 ? 256 : 512;
        sp = &sp[dispNamePanel(shadeOTP, sp, np, (md->size / 2) + x, y + l, 141, md->size, k)];

        l = np->flag > 2 ? np->bCnt : 0;
        sp = &sp[dispModeName(shadeOTP, sp, md->name, x, y, 141, 128, l)];

        if (k) {
            x += 1280;
            y += md->name != 4 ? 640 : 1152;
            sp = &sp[dispMdCursor(shadeOTP, sp, 4, x, y, 141, 128, 0, cursorCnt)];
            x += 256;
            y -= 256;
            sp = &sp[DispModeTutorial(sp, md->tuto, x, y, 141, 128, 0)];
        }

        md++;
    }

    return sp;
}

/*
================
selMode

Lets the player choose the mode.
================
*/
static int selMode(void)
{
    NYORO panelWork[3];    // unused in the original as well
    SPRITEu *spTop;
    SPRITEu *sp;
    int mdn;
    int wait;
    int bgm;
    int deg;    // unused in the original as well
    int decide;
    int i;
    int j;
    int k;
    int l;

    if (gameStatus.mode) {
        mdn = 0;
    } else {
        mdn = 1;
    }
    bgm = 30;

    wait = 30;
    decide = 0;

    tutoID[0] = -1;

    cursorCnt = 0;

    memset(panelWork, 0, sizeof(panelWork));

    initDispModeBG();

    spTop = ttMalloc(16384);
    FlushCache(0);

    do {
        RefugeFrame(shadeOTP);

        sp = dispModeSelect(spTop, panelWork, mdn, decide);

        if (decide > 0) {
            if (gameStatus.mode == HITORI_DE_PUZZLE) {
                if (mdn == 0) {
                    if (wait >= 2) {
                        if (--wait < 2) {
                            divideSpd = 384;
                            nextLoadStatus = 0;

                            transDelayFunc = nowLoading;
                        }
                    } else if (nextStatus >= 6) {
                        wait = 0;
                    }
                } else if (bgm > 0) {
                    if (--bgm <= 0) {
                        StartSelBgm(BGM_SELECT2);

                        transDelayFunc = NULL;
                    }
                } else {
                    i = MaskZone();
                    PutZone();

                    if (i) {
                        wait = 0;
                        nextStatus = 6;

                        selectStatus = 1;
                    }
                }
            } else if (wait >= 2) {
                if (--wait < 2) {
                    tornadoFlag = 2;
                }
            } else if (tornadoFlag < 2) {
                wait = 0;
            }
        } else if (decide < 0) {
            if (wait >= 2) {
                if (--wait < 2) {
                    tornadoFlag = 2;
                }
            } else if (tornadoFlag < 2) {
                selectStatus = 0;

                wait = 0;
            }
        } else {
            l = gameStatus.mode != FUTARI_DE_TAISEN ? 1 : 2;
            for (i = 0, k = 0; i < l; i++) {
                k |= inkeyP[i]->just;
            }

            if (tornadoSize > 0x1000 || tornadoFlag >= 2 || bgmStatus != BGM_SELECT) {
                k = 0;
            }
            if (k & PADcancel) {
                decide = -1;

                SE_ON(SE_CANCEL);

                StopSelBgm();
            } else if (k & PADdetermine) {
                decide = 1;

                i = modeTbl[gameStatus.mode][mdn].mode;
                if (i < 0) {
                    i = j = 1;
                } else {
                    j = 0;
                }
                gameStatus.submode = i;
                gameStatus.isChain = j;

                SE_ON(SE_DETERMINE);

                if (gameStatus.mode == HITORI_DE_PUZZLE) {
                    pl[0].type = PLK_MOG;
                    pl[0].color = 0;

                    StopSelBgm();

                    if (mdn > 0) {
                        InitZonemap();
                        InitNextDemo(pl);
                        InitZone();
                        nextStatus = 1;
                    } else {
                        selectStatus = 1;

                        gameStatus.zone = 0;
                    }
                }
            } else if (k & 0x5000) {
                SE_ON(SE_CURSOR);

                j = gameStatus.mode == CPU_TAISEN ? 2 : 3;

                if (k & 0x1000) {
                    mdn--;
                    if (mdn < 0) {
                        mdn = j - 1;
                    }
                } else {
                    mdn++;
                    if (mdn >= j) {
                        mdn = 0;
                    }
                }
            }
        }

        cursorCnt++;

        DivideScreen();

        ttDelayTask(1);
    } while (wait > 0);

    ttFree(spTop);
    ttFree(mdBgPkt);

    if (gameStatus.mode == HITORI_DE_PUZZLE && decide > 0 && mdn) {
        ZoneSelect();
    }

    return decide;
}

/*
================
dispCharBG
================
*/
static int dispCharBG(ttOT *otp)
{
    static int pcBgCnt;
    TEXTRENV *tp;
    TRIANGLE *pp;
    DVECTOR *pv;
    int bx;    // unused in the original as well
    int by;    // unused in the original as well
    int x;
    int y;
    int u1;
    int u;
    int v;
    int i;
    int j;    // unused in the original as well
    int k;    // unused in the original as well
    int n;

    tp = pcTexEnv;

    n = 0;

    u = (nxScroll.x & 0xFFF);
    v = (nxScroll.y & 0xFFF);

    SetTexture(otp, tp, 133, 0);

    u1 = pcBgWidth;

    pp = (TRIANGLE *) pcBgPkt;
    if (frameNo) {
        pp += 16;
    }

    pv = pcBgPos[0];
    x = (FB_CENTER_X << 4) - 5120;
    y = (FB_CENTER_Y << 4) - 2048;

    for (i = 16; i > 0; i--, pp++) {
        *(long *) &pp->uv0 = u | ((long) v << 16);
        *(long *) &pp->uv1 = (u + u1) | ((long) v << 16);
        *(long *) &pp->uv2 = u | ((long) (v + 4096) << 16);
        *(long *) &pp->xyz0 = (pv->x + x) | ((long) (pv->y + y) << 16) | 0x8500000000L;
        *(long *) &pp->xyz1 = (pv[1].x + x) | ((long) (pv[1].y + y) << 16) | 0x8500000000L;
        *(long *) &pp->xyz2 = (pv[2].x + x) | ((long) (pv[2].y + y) << 16) | 0x8500000000L;
        OT_REF(otp, pp, 5);
        n++;
        pv += 3;
    }
    ttAdd2OTZ(shadeOTZP, 133, 16);

    i = pcBgCnt++;
    u += sini(i + 1024) / 128;
    v += sini(i) / 128;

    nxScroll.x = u;
    nxScroll.y = v;
}

/*
================
initDispCharBG
================
*/
static void initDispCharBG(void)
{
    static DVECTOR vtxCharBG[] = {
        { 5376, -1 },
        { 10752, 0 }
    };
    DVECTOR vtx[3][8];
    DVECTOR *pv;
    TRIANGLE *pp0;
    TRIANGLE *pp1;
    DVECTOR *ss;    // unused in the original as well
    unsigned long gt;
    unsigned long pr;
    unsigned short x0;
    unsigned short y0;
    unsigned short x1;
    unsigned short y1;
    unsigned short x2;
    unsigned short y2;
    int deg;
    int s;
    int c;
    int i;
    int j;
    int a;
    int b;
    int n;

    i = vtxCharBG[0].x * 4096 / sini(1280);
    vtxCharBG[0].y = -sini(256) * i / 4096;

    for (i = 0; i < 2; i++) {
        a = vtxCharBG[i].x;
        b = vtxCharBG[i].y;

        deg = 256;

        for (j = 0; j < 8; j++) {
            c = sini(deg + 1024);
            s = sini(deg);
            deg += 512;

            vtx[i][j].x = a * c / 4096 - b * s / 4096;
            vtx[i][j].y = a * s / 4096 + b * c / 4096;
        }
    }

    pcBgWidth = vtx[0][1].y - vtx[0][0].y;

    pp0 = ttMalloc(2560);
    FlushCache(0);

    pcBgPkt = (char *) pp0;

    pp1 = &pp0[16];

    gt = 0x8400000000008001L;

    pr = 275;

    pv = pcBgPos[0];

    for (i = 0, n = 0; i < 16; i++, n++, pp0++, pp1++) {
        *(long *) &pp0->gt0 = gt;
        ((long *) &pp0->gt0)[1] = 0x53535310;
        *(long *) &pp1->gt0 = gt;
        ((long *) &pp1->gt0)[1] = 0x53535310;

        *(long *) &pp0->prim = pr;
        *(long *) &pp1->prim = pr;

        *(long *) &pp0->rgbaq0 = 0x80808080;
        *(long *) &pp1->rgbaq0 = 0x80808080;

        a = n & 7;
        b = (n + 1) & 7;

        x2 = 5120;
        y2 = 2048;

        if (n < 16) {
            if (n & 1) {
                j = a;
                a = b;
                b = j;
            }
            x0 = x2 + vtx[0][a].x;
            x1 = x2 + vtx[0][b].x;

            y0 = y2 + vtx[0][a].y / 2;
            y1 = y2 + vtx[0][b].y / 2;

            if (n >= 8) {
                j = n & 7;
                x2 += vtx[1][j].x;
                y2 += vtx[1][j].y / 2;
            }
        }

        pv->x = x0;
        pv->y = y0;
        pv[1].x = x1;
        pv[1].y = y1;
        pv[2].x = x2;
        pv[2].y = y2;
        pv += 3;
    }
}

static BBANM anmBubNormal[] = {
    { 0, 0, 32, 32, 300, 0 },
    { 32, 0, 64, 32, 3, 0 },
    { 64, 0, 96, 32, 3, 0 },
    { 0, 32, 32, 64, 3, 0 },
    { 32, 32, 64, 64, 3, 0 },
    { 64, 32, 96, 64, 3, 0 }
};

static BBANM anmBubJama[] = {
    { 0, 0, 32, 32, 300, 0 },
    { 32, 0, 64, 32, 2, 0 },
    { 64, 0, 96, 32, 2, 0 },
    { 0, 32, 32, 64, 2, 0 },
    { 32, 32, 64, 64, 2, 0 },
    { 64, 32, 96, 64, 2, 0 }
};

static BBANM anmBubStar[] = {
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 0, 32, 32, 2, 0 },
    { 32, 0, 64, 32, 1, 0 },
    { 0, 32, 32, 64, 3, 0 },
    { 32, 32, 64, 64, 3, 0 },
    { 64, 32, 96, 64, 3, 0 }
};

static BBANM anmBubRainbow[] = {
    { 0, 0, 32, 32, 6, 0 },
    { 32, 0, 64, 32, 6, 0 },
    { 0, 32, 32, 64, 6, 0 },
    { 32, 32, 64, 64, 6, 0 },
    { 0, 0, 32, 32, 6, 0 },
    { 32, 0, 64, 32, 6, 0 },
    { 0, 32, 32, 64, 6, 0 },
    { 32, 32, 64, 64, 6, 0 },
    { 0, 0, 32, 32, 6, 0 },
    { 32, 0, 64, 32, 6, 0 },
    { 0, 32, 32, 64, 6, 0 },
    { 32, 32, 64, 64, 6, 0 },
    { 0, 0, 32, 32, 2, 1 },
    { 32, 0, 64, 32, 2, 1 },
    { 64, 0, 96, 32, 2, 1 },
    { 0, 32, 32, 64, 2, 1 },
    { 32, 32, 64, 64, 2, 1 },
    { 64, 32, 96, 64, 2, 1 }
};

static unsigned int bubAnmTbl[][2] = {
    { (unsigned int) anmBubNormal, 6 },
    { (unsigned int) anmBubStar, 43 },
    { (unsigned int) anmBubRainbow, 18 },
    { (unsigned int) anmBubJama, 6 }
};

/*
================
putAttackBub

The bubbles that a character sends the other player.
================
*/
static int putAttackBub(ttOT *otp, SPRITEu *sp, ATKDAT *at, int px, int py, int pz, int pl)
{
    TEXTRENV *tp = &pcTexEnv[Rom_selprom_______ball_tim_bdbla000_tm2];
    BBANM *bb;
    DVECTOR *ac;
    unsigned long gt;
    unsigned long pr;
    int bx;
    int by;
    int bn;
    int x;
    int y;    // unused in the original as well
    int i;
    int j;
    int n;

    n = 0;

    gt = 0x6400000000008001L;

    pr = 342;

    ac = bubAnmCnt[pl];

    bx = 256;
    bn = 0;
    for (bn = 0, by = 128; by < 640; by += 256) {
        for (x = bx; x < 3840; x += 512, bn++, ac++) {
            i = at->rom[bn];
            j = ac->y - 1;
            if (j <= 0) {
                if (i < 0) {
                    bb = anmBubNormal;
                    j = bubAnmTbl[0][1];
                } else {
                    j = at->bub[bn];
                    bb = (BBANM *) bubAnmTbl[j][0];
                    j = bubAnmTbl[j][1];
                }

                if (j <= (short) ++ac->x) {
                    ac->x = 0;
                }
                bb = &bb[ac->x];
                j = bb->cnt;
            }
            ac->y = j;

            if (i < 0) {
                j = cycleBub;
                j = (bn % 7 + j) & 7;
                bb = anmBubNormal;
            } else {
                j = at->bub[bn];
                bb = (BBANM *) bubAnmTbl[j][0];
                j = i;
            }
            bb = &bb[ac->x];
            j += bb->ofs;
            SetTexture(otp, &tp[j], pz, 0);
            *(long *) &sp->gt0 = gt;
            ((long *) &sp->gt0)[1] = 0x535310;
            *(long *) &sp->prim = pr;
            *(long *) &sp->rgbaq0 = 0x80808080;
            *(long *) &sp->uv0 = (bb->u0 << 4) | ((long) (bb->v0 << 4) << 16);
            *(long *) &sp->uv1 = (bb->u1 << 4) | ((long) (bb->v1 << 4) << 16);
            i = px + x;
            j = py + by;
            *(long *) &sp->xyz0 = i | ((long) j << 16) | ((long) pz << 32);
            *(long *) &sp->xyz1 = (i + 512) | ((long) (j + 256) << 16) | ((long) pz << 32);
            OT_REF(otp, sp, 4);
            sp++;
            n++;
        }

        bx += 256;
    }

    ttAdd2OTZ(shadeOTZP, pz, n);

    return n;
}

static unsigned long panelScissorReg[][4] = {
    { 0x1000000000008001L, 14, 0xDF0000027F0000L, 64 },
    { 0x1000000000008001L, 14, 0xDF0000027F0000L, 64 },
    { 0x1000000000008001L, 14, 0xDF0000027F0000L, 64 }
};

/*
================
dispAttack
================
*/
static int dispAttack(ttOT *otp, SPRITEu *sp)
{
    static ATKDAT atkData[10] = {
        { 1, { 0 }, { 0, 1, 0, 4, 0, 6, 0, 0, 4, 0, 6, 0, 1 } },
        { 1, { 0 }, { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
        { 2, { 0 }, { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
        {
            1, { 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2 },
            { 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10 }
        },
        { 1, { 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3 }, { 8, 4, 4, 6, 6, 1, 1, 7, 7, 6, 6, 2, 2, 8 } },
        { 1, { 3, 2, 2, 1, 2, 2, 3, 3, 0, 0, 0, 0, 0, 3 }, { 8, 10, 10, 9, 10, 10, 8, 8, 4, 2, 1, 3, 6, 8 } },
        { 1, { 0 }, { 6, 2, 1, 4, 1, 2, 6, 1, 4, 6, 2, 6, 4, 1 } },
        { 3, { 0 }, { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 } },
        { 1, { 0 }, { 4, 6, 2, 4, 6, 2, 4, 2, 4, 6, 2, 4, 6, 2 } },
        { 1, { 0, 0, 0, 0, 0, 0, 0, 3, 2, 3, 1, 3, 2, 3 }, { 1, 4, 6, 2, 7, 3, 5, 8, 10, 8, 9, 8, 10, 8 } }
    };
    static int acnt;
    TEXTRENV *tp;
    ATKDAT *at;
    short *scp;
    unsigned long gt;
    unsigned long pr;
    int id;
    int pn;
    int pmax;
    int game;
    int scx;
    int scx0;
    int scx1;
    int x;
    int y;
    int z;
    int i;
    int j;
    int k;
    int l;
    int n;

    tp = &pcTexEnv[Rom_selprom_tim_plselpn0_tm2];

    n = 0;

    gt = 0x6400000000008001L;

    pr = 342;

    game = gameStatus.mode != FUTARI_DE_TAISEN;

    pmax = game ? 1 : 2;

    scx = panelScissor;

    for (pn = 0; pn < pmax; pn++) {
        id = charID[pn];

        at = &atkData[id & 0xF];

        if (pn == 0) {
            if (game) {
                x = (FB_CENTER_X << 4) + 640;
                y = (FB_CENTER_Y << 4) + -576u;
            } else {
                x = (FB_CENTER_X << 4) + -0x1300u;
                y = (FB_CENTER_Y << 4) + 896;
            }
        } else {
            x = (FB_CENTER_X << 4) + 512;
            y = (FB_CENTER_Y << 4) + -1152u;
        }
        z = pn ? 141 : 143;

        if (game == 0) {
            i = selpStatus[pn].y;
            j = selpStatus[pn].x;

            if (j >= 2) {
                continue;
            }
            if (j <= 0) {
                i = 30 - i;
                z++;
            }

            i = i * 1024 / 30;
            i = (4096 - sini(i)) * 5120 / 4096;

            if (pn) {
                x += i;
            } else {
                x -= i;
            }
        }

        if (scx > 0) {
            if ((pn | game) != 0) {
                scx0 = scx + 319;
                scx1 = 639;
            } else {
                scx0 = 0;
                scx1 = 320 - scx;
            }

            scx0 += gameConfig.screenOffsetX;
            if (scx0 < 0) {
                scx0 = 0;
            }
            if (scx0 >= 640) {
                scx0 = 639;
            }
            scx1 += gameConfig.screenOffsetX;
            if (scx1 < 0) {
                scx1 = 0;
            }
            if (scx1 >= 640) {
                scx1 = 639;
            }
            ((sceGsScissor *) &panelScissorReg[pn + 1][2])->SCAX0 = scx0;
            ((sceGsScissor *) &panelScissorReg[pn + 1][2])->SCAX1 = scx1;

            OT_REF(otp, &panelScissorReg[pn + 1], 2);
            ttAdd2OTZ(shadeOTZP, z, 1);
        }

        SetTexture(otp, tp, z, 0);
        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;
        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = 0x80808080;
        *(long *) &sp->uv0 = 0;
        *(long *) &sp->uv1 = 0x6001100;
        *(long *) &sp->xyz0 = x | ((long) y << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (x + 4352) | ((long) (y + 768) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        n++;
        ttAdd2OTZ(shadeOTZP, z, 1);

        i = putAttackBub(otp, sp, at, x, y, z, pn);
        sp = &sp[i];
        n += i;

        SetTexture(otp, &tp[1], z, 0);
        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;
        *(long *) &sp->prim = pr;
        i = acnt % 40;
        i = i >= 20 ? 40 - i : i;
        i = i * 128 / 20;
        *(long *) &sp->rgbaq0 = ((long) i << 24) | 0x808080;
        *(long *) &sp->uv0 = 0;
        *(long *) &sp->uv1 = 0x1000C00;
        *(long *) &sp->xyz0 = (x + 640) | ((long) (y + 320) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (x + 3712) | ((long) (y + 448) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        n++;
        ttAdd2OTZ(shadeOTZP, z, 1);

        SetTexture(otp, &tp[2], z, 0);
        for (i = 0; i < 2; i++) {
            if ((at->dir >> i) & 1) {
                *(long *) &sp->gt0 = gt;
                ((long *) &sp->gt0)[1] = 0x535310;
                *(long *) &sp->prim = pr;
                *(long *) &sp->rgbaq0 = 0x80808080;
                *(long *) &sp->uv0 = 0;
                *(long *) &sp->uv1 = 0x2000400;

                if (i == 0) {
                    j = 1792;
                    k = 576;
                } else {
                    j = 1536;
                    k = -64;
                }
                j += x;
                k += y;

                l = acnt % 30;
                l = l > 14 ? 30 - l : l;
                l <<= 2;
                if (i) {
                    k -= l;
                } else {
                    k += l;
                }

                if (i == 0) {
                    l = 256;
                } else {
                    l = -256;
                    k -= l;
                }
                *(long *) &sp->xyz0 = j | ((long) k << 16) | ((long) z << 32);
                *(long *) &sp->xyz1 = (j + 1024) | ((long) (k + l) << 16) | ((long) z << 32);
                OT_REF(otp, sp, 4);
                sp++;
                n++;
                ttAdd2OTZ(shadeOTZP, z, 1);
            }
        }

        if (scx > 0) {
            scp = (short *) adjustScissor(0, 639, 0, 223);
            ((sceGsScissor *) &panelScissorReg[0][2])->SCAX0 = scp[0];
            ((sceGsScissor *) &panelScissorReg[0][2])->SCAX1 = scp[1];
            ((sceGsScissor *) &panelScissorReg[0][2])->SCAY0 = scp[2];
            ((sceGsScissor *) &panelScissorReg[0][2])->SCAY1 = scp[3];
            OT_DATA(otp, panelScissorReg, 2);
            ttAdd2OTZ(shadeOTZP, z, 1);
        }
    }

    if ((i = panelScissorSpd) != 0) {
        i = scx - i;
        if (i < 0) {
            i = 0;
            panelScissorSpd = 0;
        }
        panelScissor = i;
    }

    acnt++;

    i = cycleBubCnt - 1;
    if (i <= 0) {
        cycleBub = (cycleBub + 1) & 7;
        i = 45;
    }
    cycleBubCnt = i;

    return n;
}

static DVECTOR pcCursorPos[] = {
    { 3264, 2944 },
    { 3136, 2432 }
};

/*
================
dispPcCursor

The cursors of the players.
================
*/
static int dispPcCursor(ttOT *otp, RSPRITEu *rp, SPRITEu *sp)
{
    static int pcDeg;
    static int pcRange;
    TEXTRENV *tp = &pcTexEnv[Rom_selprom_tim_plselw00_tm2];
    unsigned long gt;
    unsigned long pr;
    int game;
    int id;
    int pn;
    int pmax;
    int decide;    // unused in the original as well
    int bx;
    int by;
    int x;
    int y;
    int z;
    int w;
    int i;
    int j;
    int k;
    int n;

    n = 0;

    game = gameStatus.mode != FUTARI_DE_TAISEN;

    pmax = game ? 1 : 2;

    gt = 0x6400000000008001L;

    pr = 342;

    w = pcSize;

    for (pn = 0; pn < pmax; pn++) {
        i = game == 0;
        bx = pcCursorPos[i].x + 448;
        by = pcCursorPos[i].y + 448;

        z = 145;

        id = charID[pn];

        j = id % 5;
        x = j * 480 + (id > 4 ? 1152 : 0);
        y = j * 832;

        SetTexture(otp, tp, z, -1);

        *(long *) otp->otP = 0x10000000;
        ((long *) otp->otP)[1] = 0x11000000;
        otp->otP++;

        OT_REF(otp, &tp->gt3, 5);

        i = tp->sClut >> 4;
        j = (int) &tp[2].pPixel[(pn + 1) * 4];
        *(long *) otp->otP = ((long) (unsigned int) j << 32) | 0x30000000 | i;
        ((long *) otp->otP)[1] = (long) (unsigned int) (i | 0x51000000) << 32;
        otp->otP++;

        OT_REF(otp, tp, 3);

        OT_DATA(otp, &tex1Reg[1], 2);

        *(long *) &rp->gt0 = 0xA400000000008001L;
        ((long *) &rp->gt0)[1] = 0x5353535310L;

        *(long *) &rp->prim = 340;
        *(long *) &rp->rgbaq0 = 0x80808080;
        *(long *) &rp->uv0 = 0;
        *(long *) &rp->uv1 = 1024;
        *(long *) &rp->uv2 = 0x4000000;
        *(long *) &rp->uv3 = 0x4000400;

        i = w / 4;
        PutRSPRITE(otp, rp++, bx + x, by + y, z, 128, pcDeg, i / 2, i / 2, i, i);
        ttAdd2OTZ(shadeOTZP, z, 6);

        if (selpStatus[pn].x <= 0) {
            *(long *) otp->otP = 0x10000000;
            ((long *) otp->otP)[1] = 0x11000000;
            otp->otP++;

            OT_REF(otp, &tp[1].gt1, 6);

            i = tp[1].sPixel >> 4;
            *(long *) otp->otP = ((long) (unsigned int) tp[1].pPixel << 32) | 0x30000000 | i;
            ((long *) otp->otP)[1] = (long) (unsigned int) (i | 0x51000000) << 32;
            otp->otP++;

            OT_REF(otp, (tp + 1), 3);

            i = pcRange % 20;
            j = (20 - i) * 128 / 20;
            *(long *) &sp->gt0 = gt;
            ((long *) &sp->gt0)[1] = 0x535310;
            *(long *) &sp->prim = pr;
            *(long *) &sp->rgbaq0 = ((long) j << 24) | 0x808080;
            *(long *) &sp->uv0 = 0;
            *(long *) &sp->uv1 = 0x4000400;

            k = i * 1024 / 20 + 1024;
            k = w * k / 4096;
            i = (FB_CENTER_X << 4) - 5120u + bx + x - k / 2;
            j = (FB_CENTER_Y << 4) - 2048u + (by + y - k / 2) / 2;
            *(long *) &sp->xyz0 = i | ((long) j << 16) | ((long) z << 32);
            *(long *) &sp->xyz1 = (i + k) | ((long) (k / 2 + j) << 16) | ((long) z << 32);
            OT_REF(otp, sp, 4);
            sp++;
            n++;
            ttAdd2OTZ(shadeOTZP, z, 5);
        }

        OT_DATA(otp, tex1Reg, 2);
        ttAdd2OTZ(shadeOTZP, z, 1);

        if (pn == 0) {
            x -= 512;
            y += 512;
        } else {
            x += 512;
            y -= 512;
        }
        i = w / 32;
        j = selpStatus[pn].x < 1;
        i = dispMdCursor(otp, sp, pn + 2, bx + x, by + y, z, i, j, cursorCnt);
        sp = &sp[i];
        n += i;
    }

    if (char1st == 0) {
        w += 273;
        if (w > 4096) {
            w = 4096;
        }
        pcSize = w;
    }

    pcDeg -= 68;

    pcRange++;

    return n;
}

/*
================
dispBase
================
*/
static int dispBase(ttOT *otp, SPRITEu *sp, int z)
{
    static unsigned long baseScissorReg[3][4] __attribute__((aligned(16))) = {
        { 0x1000000000008001L, 14, 0xDF0000027F0000L, 64 },
        { 0x1000000000008001L, 14, 0xDF0000027F0000L, 64 },
        { 0x1000000000008001L, 14, 0xDF0000027F0000L, 64 }
    };
    static unsigned long baseRpkt[2][12] = {
        { 0xA400000000008001L, 0x5353535310L, 0x154, 0x80808080, 0x3C011C0, 0, 0x3C01740, 0, 0xDC01740, 0, 0xDC01BC0 },
        { 0xA400000000008001L, 0x5353535310L, 0x154, 0x80808080, 0x3C00C80, 0, 0x3C011C0, 0, 0xDC011C0, 0, 0xDC01740 }
    };
    static unsigned int baseUv[2][2] = {
        { 0, 0x03C02880 },
        { 0xDC00000, 0x11802880 }
    };
    static RSPRITEu basePkt[2];
    u_long128 *sc;
    TEXTRENV *tp;
    RSPRITEu *rp;
    unsigned int *uv;
    short *scp;
    unsigned long gt;
    unsigned long pr;
    int game;
    int scx;
    int scx0;
    int scx1;
    int pn;
    int x;
    int y;
    int i;
    int j;
    int k;
    int n;

    sc = (u_long128 *) baseScissorReg;
    tp = &pcTexEnv[Rom_selprom_tim_plselmg0_tm2];
    rp = (RSPRITEu *) baseRpkt;
    uv = baseUv[0];

    n = 0;

    gt = 0x6400000000008001L;

    pr = 342;

    game = gameStatus.mode != FUTARI_DE_TAISEN;

    scx = baseScissor;
    if (scx < 0) {
        scx = 0;
    }
    if (scx > 640) {
        scx = 640;
    }

    SetTexture(otp, tp, z, 0);

    if (game) {
        x = (FB_CENTER_X << 4) - 5120;
        y = (FB_CENTER_Y << 4) + -640u;
    } else {
        x = (FB_CENTER_X << 4) - 5248;
        y = (FB_CENTER_Y << 4) + -896u;
    }

    for (pn = 0; pn < 2; pn++) {
        if (scx > 0) {
            if (pn) {
                scx0 = scx - 1;
                scx1 = 639;
            } else {
                scx0 = 0;
                scx1 = 640 - scx;
            }

            scx0 += gameConfig.screenOffsetX;
            if (scx0 < 0) {
                scx0 = 0;
            }
            if (scx0 >= 640) {
                scx0 = 639;
            }
            scx1 += gameConfig.screenOffsetX;
            if (scx1 < 0) {
                scx1 = 0;
            }
            if (scx1 >= 640) {
                scx1 = 639;
            }
            ((sceGsScissor *) &sc[1])->SCAX0 = scx0;
            ((sceGsScissor *) &sc[1])->SCAX1 = scx1;

            OT_REF(otp, sc, 2);
            ttAdd2OTZ(shadeOTZP, z, 1);
            sc += 2;
        }

        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;
        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = 0x80808080;

        *(long *) &sp->uv0 = *uv;
        *(long *) &sp->uv1 = uv[1];
        uv += 2;

        if (pn) {
            i = 1760;
            j = 2240;
        } else {
            i = 0;
            j = 480;
        }
        *(long *) &sp->xyz0 = x | ((long) (y + i) << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (x + 10368) | ((long) (y + j) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        n++;
        ttAdd2OTZ(shadeOTZP, z, 1);

        if (pn) {
            i = 3200;
            j = 4544;
            k = 5952;
        } else {
            i = 4544;
            j = 5952;
            k = 7104;
        }
        *(long *) &rp->xyz0 = (x + i) | ((long) (y + 480) << 16) | ((long) z << 32);
        *(long *) &rp->xyz1 = (x + j) | ((long) (y + 480) << 16) | ((long) z << 32);
        *(long *) &rp->xyz2 = (x + j) | ((long) (y + 1760) << 16) | ((long) z << 32);
        *(long *) &rp->xyz3 = (x + k) | ((long) (y + 1760) << 16) | ((long) z << 32);
        OT_REF(otp, rp, 6);
        rp++;
        ttAdd2OTZ(shadeOTZP, z, 1);
    }

    if (scx > 0) {
        scp = (short *) adjustScissor(0, 639, 0, 223);
        ((sceGsScissor *) &sc[1])->SCAX0 = scp[0];
        ((sceGsScissor *) &sc[1])->SCAX1 = scp[1];
        ((sceGsScissor *) &sc[1])->SCAY0 = scp[2];
        ((sceGsScissor *) &sc[1])->SCAY1 = scp[3];
        OT_REF(otp, sc, 2);
        ttAdd2OTZ(shadeOTZP, z, 1);
    }

    if (tornadoSize <= 0) {
        i = baseScissor - 16;
        if (i < -640) {
            i = -640;
        }
        baseScissor = i;
    }

    return n;
}

/*
================
dispPcIcon
================
*/
static int dispPcIcon(ttOT *otp, SPRITEu *sp)
{
    TEXTRENV *tp = pcTexEnv;
    DVECTOR *cp = cursorID;
    unsigned long gt;
    unsigned long pr;
    int dx;
    int dy;
    int id;
    int side;
    int cnt;
    int range;    // unused in the original as well
    int bx;
    int by;
    int x;
    int y;
    int ox;
    int i;
    int j;
    int k;
    int n;

    n = 0;

    if (gameStatus.secretCharFg) {
        i = 44;
        j = 45;
    } else {
        i = j = -1;
    }
    cursorID[0].x = i;
    cursorID[9].x = j;

    i = gameStatus.mode == FUTARI_DE_TAISEN;
    bx = pcCursorPos[i].x + 448;
    by = (pcCursorPos[i].y + 448) / 2;

    gt = 0x6400000000008001L;

    pr = 342;

    side = 0;
    cnt = 10;
    for (x = 0; x < 2304; x += 1152, side++) {
        id = 0;
        for (y = 0, ox = 0; y < 2080; y += 416, cp++, id++) {
            switch (iconStatus) {
            case 3:
                i = (baseScissor + 16) << 4;
                j = 1920;

                if (x) {
                    dx = 10240 - i - bx - x + ox * 2 - j * 2;
                    if (dx > j) {
                        dx = j;
                        dy = 1664;
                        cnt--;
                    } else if (dx > 0) {
                        dy = dx * 1664 / j;
                    } else {
                        dy = 0;
                    }
                    dx += x;
                } else {
                    dx = i - bx + ox * 2;
                    if (dx < 0) {
                        dx = 0;
                        dy = 0;
                        cnt--;
                    } else if (dx < j) {
                        dy = dx * 1664 / j;
                    } else {
                        dy = 1664;
                    }
                }

                if (cnt <= 0) {
                    iconStatus--;
                    iconDeg = 2048;
                }
                break;
            case 2:
                i = sini(j = iconDeg);
                if (x) {
                    dx = x + 1920 + i * 240 / 4096;
                    dy = i * 208 / 4096 + 1664;
                } else {
                    dx = -(i * 240 / 4096);
                    dy = -(i * 208 / 4096);
                }

                if (--cnt <= 0) {
                    j -= 256;
                    if (j <= 0) {
                        iconStatus--;
                        j = 4096;
                        iconRange = 0;
                    }
                    iconDeg = j;
                }
                break;
            case 1:
                if (x) {
                    i = x + 1920;
                    j = 1664;
                } else {
                    i = j = 0;
                }
                dx = x + ox - i;
                dy = y - j;

                k = iconDeg;
                i = iconRange + sini(k / 2) / 16;
                dx = dx * i / 4096;
                dy = dy * i / 4096;

                j = sini(k * 2);
                i = j * 240 / 4096;
                j = j * 208 / 4096;

                i = i * k / 4096;
                j = j * k / 4096;
                if (x) {
                    dx = x + 1920 + dx + i;
                    dy = dy + 1664 + j;
                } else {
                    dx -= i;
                    dy -= j;
                }
                if (--cnt <= 0) {
                    i = iconRange + 512;
                    if (i > 4096) {
                        i = 4096;
                    }
                    iconRange = i;

                    j = iconDeg - 128;
                    if (j < 0) {
                        iconStatus--;
                    }
                    iconDeg = j;
                }

                break;
            default:
                dx = x + ox;
                dy = y;
                break;
            }

            j = cp->x;
            if (j < 0) {
                j = 46;
            }
            SetTexture(otp, &tp[j], 141, 0);

            *(long *) &sp->gt0 = gt;
            ((long *) &sp->gt0)[1] = 0x535310;
            *(long *) &sp->prim = pr;
            *(long *) &sp->rgbaq0 = 0x80808080;
            *(long *) &sp->uv0 = 0;
            *(long *) &sp->uv1 = 0x3800380;
            j = (FB_CENTER_X << 4) - 5120u + bx + dx;
            k = (FB_CENTER_Y << 4) - 2048u + by + dy;
            *(long *) &sp->xyz0 = (j - 448) | ((long) (k - 224) << 16) | 0x8D00000000L;
            *(long *) &sp->xyz1 = (j + 448) | ((long) (k + 224) << 16) | 0x8D00000000L;
            OT_REF(otp, sp, 4);
            sp++;
            n++;

            ox += 480;
        }
    }
    ttAdd2OTZ(shadeOTZP, 141, n);

    return n;
}

/*
================
dispHandicap
================
*/
static int dispHandicap(ttOT *otp, SPRITEu *sp)
{
    TEXTRENV *tp = &pcTexEnv[Rom_selprom_tim_plselpn1_tm2];
    unsigned long gt;
    unsigned long pr;
    int game;
    int pn;
    int id;
    int hd;
    int bx;
    int by;
    int x;
    int y;
    int z;
    int i;
    int j;
    int n;

    n = 0;

    game = gameStatus.mode != FUTARI_DE_TAISEN;

    gt = 0x6400000000008001L;

    pr = 342;

    for (pn = 0; pn < 2; pn++) {
        id = charID[pn];

        if (pn == 0) {
            bx = (FB_CENTER_X << 4) + -4960u;
            by = (FB_CENTER_Y << 4) + 896;
        } else {
            bx = (FB_CENTER_X << 4) + 448;
            by = (FB_CENTER_Y << 4) + -1088u;
        }

        z = pn ? 141 : 143;
        if (game == 0) {
            j = selpStatus[pn].x;
            if (j < 2) {
                i = selpStatus[pn].y;
                if (j > 0) {
                    i = 30 - i;
                    z++;
                }

                i = i * 1024 / 30;
                i = (4096 - sini(i)) * 5120 / 4096;

                if (pn) {
                    bx += i;
                } else {
                    bx -= i;
                }
            }
        }

        SetTexture(otp, tp, z, 0);

        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;
        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = 0x80808080;
        *(long *) &sp->uv0 = 0;
        *(long *) &sp->uv1 = 0x5801180;
        *(long *) &sp->xyz0 = bx | ((long) by << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (bx + 4480) | ((long) (by + 704) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        n++;
        ttAdd2OTZ(shadeOTZP, z, 1);

        SetTexture(otp, &tp[1], z, 0);

        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;
        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = 0x80808080;
        *(long *) &sp->uv0 = 0;
        *(long *) &sp->uv1 = 0x2000C00;
        x = bx + 832;
        y = by + 456;
        *(long *) &sp->xyz0 = x | ((long) y << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = (x + 3072) | ((long) (y + 256) << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        n++;
        ttAdd2OTZ(shadeOTZP, z, 1);

        hd = (handicap[pn] & 0xF);

        x = bx - ((FB_CENTER_X << 4) - 5120) + 1024 + hd * 640;
        y = (by - ((FB_CENTER_Y << 4) - 2048)) * 2 + 864;
        j = selpStatus[pn].x >= 1;
        i = dispMdCursor(otp, sp, pn, x, y, z, 128, j, cursorCnt);
        sp = &sp[i];
        n += i;

        SetTexture(otp, &tp[2], z, 0);
        x = bx + 96;
        y = by + 640;
        j = 0;

        for (i = 2; i > 0; i--) {
            *(long *) &sp->gt0 = gt;
            ((long *) &sp->gt0)[1] = 0x535310;
            *(long *) &sp->prim = pr;
            *(long *) &sp->rgbaq0 = 0x80808080;
            *(long *) &sp->uv0 = (long) j << 16;
            *(long *) &sp->uv1 = ((long) (j + 256) << 16) | 0x380;
            *(long *) &sp->xyz0 = x | ((long) y << 16) | ((long) z << 32);
            *(long *) &sp->xyz1 = (x + 896) | ((long) (y + 128) << 16) | ((long) z << 32);
            OT_REF(otp, sp, 4);
            sp++;
            n++;
            x += 3712;
            j += 256;
        }
        ttAdd2OTZ(shadeOTZP, z, 2);
    }

    return n;
}

/*
================
dispFaceIcon
================
*/
static int dispFaceIcon(ttOT *otp, SPRITEu *sp, int pn, int flag)
{
    static short faceIconID[2][11] = {
        { 65, 57, 58, 59, 60, 61, 62, 63, 64, 66, 67 },
        { 76, 68, 69, 70, 71, 72, 73, 74, 75, 77, 78 }
    };
    static DVECTOR faceSize[2];
    TEXTRENV *tp;
    unsigned long gt;
    unsigned long pr;
    int game;
    int bx;
    int by;
    int x;    // unused in the original as well
    int y;    // unused in the original as well
    int z;
    int a;
    int w;
    int h;
    int i;
    int j;
    int n;

    tp = pcTexEnv;

    n = 0;

    game = gameStatus.mode != FUTARI_DE_TAISEN;

    gt = 0x6400000000008001L;

    pr = 342;

    z = pn ? 143 : 141;

    i = faceStatus[pn].x;
    if (i < 0) {
        z = 141;

        j = faceStatus[pn].y;
        if (j > 0) {
            charStatus[pn].x = charStatus[pn].y = -1;

            if (--j <= 0) {
                j = 0;
                charStatus[pn].y = 0;
                ChangePlAnm(pn, -1);

                panelScissorSpd = 16;
            }
        }
        faceStatus[pn].y = j;

        w = j * 6144 / 30 + 2048;
        faceSize[pn].x = faceSize[pn].y = w;
    }
    if (i >= 2) {
        j = faceStatus[pn].y;
        w = j * 1024;
        if (w >= 4096) {
            w = 4096;
            j = 30;
            i--;
        } else {
            j++;
        }
        faceStatus[pn].y = j;

        faceSize[pn].x = faceSize[pn].y = w;
    } else if (i > 0) {
        j = faceStatus[pn].y;
        w = faceSize[pn].x;
        h = faceSize[pn].y;
        if (j >= 26) {
            h += 76;
        } else {
            h -= 76;
            if (h < 4096) {
                h = 4096;
            }
        }
        if (j < 23) {
            w -= 76;
            if (w < 4096) {
                w = 4096;
            }
        } else if (j < 28) {
            w += 76;
        }
        if (--j <= 0) {
            j = 0;
            i = 0;
        }
        faceSize[pn].x = w;
        faceSize[pn].y = h;

        faceStatus[pn].y = j;
    }
    faceStatus[pn].x = i;

    if (pn == 0) {
        if (game) {
            bx = (FB_CENTER_X << 4) + -3584u;
            by = (FB_CENTER_Y << 4) + -256u;
        } else {
            bx = (FB_CENTER_X << 4) + -3584u;
            by = (FB_CENTER_Y << 4) + -592u;
        }
    } else {
        bx = (FB_CENTER_X << 4) + 3584;
        by = (FB_CENTER_Y << 4) + 992;
    }
    w = faceSize[pn].x * 3072 / 8192;
    h = faceSize[pn].y * 1408 / 8192;

    if (i < 0) {
        if (pn) {
            by = by - (h / 2 - 192);
        } else {
            by = by - (h / 2 - 64);
        }
        a = 8192 - faceSize[pn].x;
        a /= 48;
        if (a < 0) {
            a = 0;
        }
        i = a < 128 ? (charID[pn] & 0xF) : 10;
    } else {
        a = 128;
        i = (charID[pn] & 0xF);
    }

    if (charInv[pn]) {
        j = (pn + 1) & 1;
        w = -w;
    } else {
        j = pn;
    }
    SetTexture(otp, &tp[faceIconID[j][i]], z, 0);
    *(long *) &sp->gt0 = gt;
    ((long *) &sp->gt0)[1] = 0x535310;
    *(long *) &sp->prim = pr;
    *(long *) &sp->rgbaq0 = ((long) a << 24) | 0x808080;
    *(long *) &sp->uv0 = 0;
    *(long *) &sp->uv1 = 0xB000C00;
    *(long *) &sp->xyz0 = (bx - w) | ((long) (by - h) << 16) | ((long) z << 32);
    *(long *) &sp->xyz1 = (bx + w) | ((long) (by + h) << 16) | ((long) z << 32);

    OT_REF(otp, sp, 4);

    sp++;
    n++;
    ttAdd2OTZ(shadeOTZP, z, 1);

    facePos[pn].x = bx;
    facePos[pn].y = by;

    return n;
}

/*
================
ChangePlAnm

Starts animation flag of the character that player pn has chosen.
================
*/
void ChangePlAnm(int pn, int flag)
{
    PLANM *p;
    int i;
    int id;

    id = (charID[pn] & 0xF);

    if (flag < 0) {
        i = 0;
    } else if (flag) {
        i = plAnmData[id][1];
    } else {
        i = 1;
    }
    p = (PLANM *) (plAnmData[id][0] + i * 8);

    charAnm[pn].x = i;
    charAnm[pn].y = p->cnt;

    charLoop[pn] = 0;

    if (flag > 0) {
        i = 5;
    }
    p = &p8pat1[i];

    tomyumAnm[pn].x = i;
    tomyumAnm[pn].y = p->cnt;

    tomyumLoop[pn] = 0;

    tomyumConfetti[pn].x = flag > 0 ? 3 : 0;
    tomyumConfetti[pn].y = 30;

    initConfetti(pl[pn].heart);

    katzeAnmCnt[pn] = flag <= 0 ? -1 : 0;
}

/*
================
SetCharacterColor
================
*/
void SetCharacterColor(int pn, int id, int col)
{
    charID[pn] = id;
    charInv[pn] = col;
}

/*
================
PutCharacter

Draws a character at (x, y).
================
*/
int PutCharacter(ttOT *otp, SPRITEu *sp, int id, int pn, int x, int y, int z, int a, int alt)
{
    TEXTRENV *tp = pcTexEnv;
    TEXTRENV *tc;
    PLANM *an;
    unsigned long gt;
    unsigned long pr;
    int lp;
    int lpm;
    int bx;
    int by;
    int w;
    int h;
    int i;
    int j;
    int k;
    int n;

    n = 0;

    gt = 0x6400000000008001L;

    pr = 342;

    SetTexture(otp, &tp[79], z, 0);
    *(long *) &sp->gt0 = gt;
    ((long *) &sp->gt0)[1] = 0x535310;
    *(long *) &sp->prim = pr;
    *(long *) &sp->rgbaq0 = ((long) a << 24) | 0x808080;
    *(long *) &sp->uv0 = 0;
    *(long *) &sp->uv1 = 0x2000800;
    if (alt < 0) {
        i = 0;
    } else if (pn && charStatus[pn].x < 0 && charStatus[pn].y < 15) {
        i = 0;
    } else {
        i = 1024 - alt;
    }
    if (i < 0) {
        i = 0;
    }
    w = i;
    h = i / 8;
    *(long *) &sp->xyz0 = (x - w) | ((long) (y - h) << 16) | ((long) z << 32);
    *(long *) &sp->xyz1 = (x + w) | ((long) (y + h) << 16) | ((long) z << 32);
    OT_REF(otp, sp, 4);
    sp++;
    n++;
    ttAdd2OTZ(shadeOTZP, z, 1);

    lpm = id != 8 ? 1 : 2;

    bx = x;
    by = y;

    for (lp = 0; lp < lpm; lp++) {
        if (lp) {
            an = p8pat1;
            i = tomyumAnm[pn].x;
            j = tomyumAnm[pn].y;
        } else {
            an = (PLANM *) plAnmData[id][0];
            i = charAnm[pn].x;
            j = charAnm[pn].y;
        }
        if (--j <= 0) {
            k = lp ? tomyumLoop[pn] : charLoop[pn];

            j = an[i].flag;
            switch (j & 0xC0) {
            case 0xC0:
                if (--k > 0) {
                case 64:
                    i -= j & 0x3F;
                    break;
                case 128:
                    if (k <= 0) {
                        k = (j & 0x3F) + 1;
                    }
                }
                // fall through
            case 0:
                i++;
                break;
            }
            j = an[i].cnt;
            if (j < 0) {
                j = -j;
            }
            if (lp) {
                tomyumAnm[pn].x = i;
                tomyumLoop[pn] = k;
            } else {
                charAnm[pn].x = i;
                charLoop[pn] = k;
            }
        }
        if (lp) {
            tomyumAnm[pn].y = j;
        } else {
            charAnm[pn].y = j;
        }
        an = &an[i];

        tc = &chTexEnv[an->rom];
        tc->pClut = NULL;
        SetTexture(otp, tc, z, -1);

        *(long *) otp->otP = 0x10000000;
        ((long *) otp->otP)[1] = 0x11000000;
        otp->otP++;

        OT_REF(otp, &tc->gt3, 5);

        j = charInv[pn] ? (pn + 1) & 1 : pn;
        j = (int) &plColTbl[cursorID[id].y][j];
        *(long *) otp->otP = ((long) (unsigned int) j << 32) | 0x30000004;
        ((long *) otp->otP)[1] = 0x5100000400000000L;
        otp->otP++;

        OT_REF(otp, tc, 3);
        ttAdd2OTZ(shadeOTZP, z, 4);

        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;
        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = ((long) a << 24) | 0x808080;
        w = an->w << 7;
        h = an->h << 7;
        *(long *) &sp->uv0 = 0;
        *(long *) &sp->uv1 = w | ((long) h << 16);

        x = bx;
        y = by;

        if (id == 9) {
            k = katzeAnmCnt[pn];
            if (k >= 0) {
                i = k < 32 ? k * k * 3 + 1024 : 4096;
                w = w * i / 4096;
                h = h * i / 4096;
                y += (i - 1024) / 2;
                if (k < 32) {
                    katzeAnmCnt[pn] = k + 1;
                }
            }
        }
        k = an->x << 4;
        if (pn) {
            i = j = x - k;
            w = -w / 2;
        } else {
            i = j = x + k;
            w /= 2;
        }
        if (an->cnt < 0) {
            i += w;
            j -= w;
        } else {
            i -= w;
            j += w;
        }
        y -= alt;
        k = y - h / 2 + (an->y << 3);
        h = y + (an->y << 3);

        *(long *) &sp->xyz0 = i | ((long) k << 16) | ((long) z << 32);
        *(long *) &sp->xyz1 = j | ((long) h << 16) | ((long) z << 32);
        OT_REF(otp, sp, 4);
        sp++;
        n++;
        ttAdd2OTZ(shadeOTZP, z, 1);
    }

    return n;
}

/*
================
ExecTomYumConfetti
================
*/
void ExecTomYumConfetti(int pn, int x, int y, int z)
{
    int i;
    int j;
    int k;

    i = tomyumConfetti[pn].x;
    if (i > 0) {
        j = tomyumConfetti[pn].y - 1;
        if (j <= 0) {
            x -= 5120;
            y = y * 2 - 4096;
            for (k = 100; k > 0; k--) {
                setConfetti(&pl[pn], pl[pn].heart, x, y - 1280, ((krand() * 480) >> 15) - 288,
                        -((krand() * 160) >> 15) - 80, y + 512);
            }
            tomyumConfetti[pn].x = i - 1;
            j = 30;
        }

        tomyumConfetti[pn].y = j;
    }

    goConfetti(&pl[pn], pl[pn].heart, z + 1);
}

static DVECTOR nameID[] = {
    { 55, 1920 },
    { 47, 1280 },
    { 48, 2048 },
    { 49, 1920 },
    { 50, 2176 },
    { 51, 1664 },
    { 52, 1408 },
    { 53, 1664 },
    { 54, 2176 },
    { 56, 1664 }
};

/*
================
dispCharacter
================
*/
static int dispCharacter(ttOT *otp, SPRITEu *sp)
{
    TEXTRENV *tp = pcTexEnv;
    PLANM *an;    // unused in the original as well
    DVECTOR *pc;
    unsigned long gt;
    unsigned long pr;
    int game;
    int pn;
    int pmax;
    int id;
    int old;    // unused in the original as well
    int x;
    int y;
    int z;
    int w;
    int h;
    int ox;
    int oy;
    int cx;
    int cy;
    int i;
    int j;
    int k;
    int n;

    n = 0;

    game = gameStatus.mode != FUTARI_DE_TAISEN;

    gt = 0x6400000000008001L;

    pr = 342;

    pc = charStatus;

    pmax = game ? 1 : 2;
    for (pn = 0; pn < pmax; pn++, pc++) {
        i = dispFaceIcon(shadeOTP, sp, pn, 0);
        sp = &sp[i];
        n += i;

        if (pn == 0) {
            if (game) {
                cx = 1664;
                cy = 3456;
            } else {
                cx = 1280;
                cy = 2912;
            }
        } else {
            cx = 8960;
            cy = 2496;
        }
        x = (FB_CENTER_X << 4) - 5120u + cx;
        y = (FB_CENTER_Y << 4) - 2048u + cy;
        z = 142;
        ox = oy = 0;

        if (pc->x > 0) {
            k = pc->y;
            i = pn ? 3840 : -3840;
            w = i * k / 30;

            ox = w;
            w = i - w;

            h = k * 2048 / 30;
            h = sini(h) / 4;

            oy = h;

            id = charOld[pn] & 0xF;
            i = k * 96 / 30 + 32;
            i = PutCharacter(otp, sp, id, pn, x + w, y, z, i, h / 2);
            sp = &sp[i];
            n += i;

            if (--k <= 0) {
                ChangePlAnm(pn, 0);
                pc->x = k = 0;
            }
            pc->y = k;
        }

        if (pc->x < 0) {
            if (pc->y < 0) {
                continue;
            }

            j = pc->y;
            k = (unsigned short) facePos[pn].x;
            w = x - k;
            w = w * j / 30 + k;
            ox = w - x;

            k = (unsigned short) facePos[pn].y;
            h = y - k;
            h = h * j / 30 + k;
            k = pc->y * 2048 / 30;
            k = sini(k) / 4;
            h -= k;
            oy = y - h;

            if ((short) ++pc->y >= 30) {
                pc->x = pc->y = 0;

                ChangePlAnm(pn, 0);

                faceStatus[pn].x = 2;
                faceStatus[pn].y = 0;

                char1st = 0;
            }
        }

        id = (charID[pn] & 0xF);
        i = PutCharacter(otp, sp, id, pn, x + ox, y, z, 128, oy);
        sp = &sp[i];
        n += i;

        if (id == 8) {
            ExecTomYumConfetti(pn, cx, cy, z);
        }

        k = nameData[pn].x;
        if (charAnm[pn].x > 0) {
            k += 512;
            if (k > 4096) {
                k = 4096;
            }
        } else {
            k = 0;
        }
        nameData[pn].x = k;

        if (pn) {
            i = -1024;
            j = -256;
        } else {
            i = 1024;
            j = -256;
        }
        i = i * k / 4096;
        j = j * k / 4096;
        x += i;
        y += j;

        i = nameData[pn].y;
        x += sini(i + 1024) / 32;
        y += sini(i * 3) / 64;
        nameData[pn].y += 17;

        k = nameID[id].x;
        SetTexture(otp, &tp[k], z + 1, 0);
        *(long *) &sp->gt0 = gt;
        ((long *) &sp->gt0)[1] = 0x535310;
        *(long *) &sp->prim = pr;
        *(long *) &sp->rgbaq0 = 0x80808080;
        w = nameID[id].y;
        *(long *) &sp->uv0 = 0;
        *(long *) &sp->uv1 = w | 0x2000000;
        k = nameData[pn].x;
        w = w * k / 8192;
        k /= 32;
        *(long *) &sp->xyz0 = (x - w) | ((long) (y - k) << 16) | ((long) (z + 1) << 32);
        *(long *) &sp->xyz1 = (x + w) | ((long) (y + k) << 16) | ((long) (z + 1) << 32);
        OT_REF(otp, sp, 4);
        sp++;
        n++;
        ttAdd2OTZ(shadeOTZP, z + 1, 1);
    }

    return n;
}

/*
================
dispTitle
================
*/
static int dispTitle(ttOT *otp, SPRITEu *sp, int z)
{
    static unsigned long titleScissorReg[2][4] __attribute__((aligned(16))) = {
        { 0x1000000000008001L, 14, 0xDF0000027F0000L, 64 },
        { 0x1000000000008001L, 14, 0xDF0000027F0000L, 64 }
    };
    TEXTRENV *tc;
    TEXTRENV *tp;
    short *scp;
    unsigned long gt;
    unsigned long pr;
    int game;
    int scx;
    int i;
    int j;
    int k;    // unused in the original as well
    int n;

    tc = cmTexEnv;
    tp = pcTexEnv;

    n = 0;

    gt = 0x6400000000008001L;

    pr = 342;

    game = gameStatus.mode != FUTARI_DE_TAISEN;

    scx = titleScissor;
    if (scx > 0) {
        i = scx + gameConfig.screenOffsetX;
        if (i < 0) {
            i = 0;
        }
        if (i >= 640) {
            i = 639;
        }
        ((sceGsScissor *) &titleScissorReg[1][2])->SCAX0 = i;

        OT_DATA(otp, &titleScissorReg[1], 2);
        ttAdd2OTZ(shadeOTZP, z, 1);

        if (tornadoSize <= 0) {
            i = scx - 16;
            if (i < 0) {
                i = 0;
            }
            titleScissor = i;
        }
    }

    SetTexture(otp, &tp[1], z, 0);
    *(long *) &sp->gt0 = gt;
    ((long *) &sp->gt0)[1] = 0x535310;
    *(long *) &sp->prim = pr;
    *(long *) &sp->rgbaq0 = 0x80808080;
    *(long *) &sp->uv0 = 0;
    *(long *) &sp->uv1 = 0x8002180;
    if (game) {
        i = (FB_CENTER_X << 4) + 4352;
        j = (FB_CENTER_X << 4) + -0x1080u;
    } else {
        i = (FB_CENTER_X << 4) + -0x1180u;
        j = (FB_CENTER_X << 4) + 4096;
    }
    *(long *) &sp->xyz0 = i | ((long) (unsigned int) ((FB_CENTER_Y << 4) + -1920u) << 16) | ((long) z << 32);
    *(long *) &sp->xyz1 = j | ((long) (unsigned int) ((FB_CENTER_Y << 4) + -896u) << 16) | ((long) z << 32);
    OT_REF(otp, sp, 4);
    sp++;
    n++;
    ttAdd2OTZ(shadeOTZP, z, 1);

    SetTexture(otp, tc, z, 0);
    if (game) {
        i = 1216;
    } else {
        i = 2528;
    }
    i = PrintFont32(otp, sp, "PLAYER SELECT", i, 896, z, 128);
    sp = &sp[i];
    n += i;

    if (scx > 0) {
        scp = (short *) adjustScissor(0, 639, 0, 223);
        ((sceGsScissor *) &titleScissorReg[0][2])->SCAX0 = scp[0];
        ((sceGsScissor *) &titleScissorReg[0][2])->SCAX1 = scp[1];
        ((sceGsScissor *) &titleScissorReg[0][2])->SCAY0 = scp[2];
        ((sceGsScissor *) &titleScissorReg[0][2])->SCAY1 = scp[3];
        OT_DATA(otp, titleScissorReg, 2);
        ttAdd2OTZ(shadeOTZP, z, 1);
    }

    return n;
}

/*
================
selChar

Returns when both players have chosen, or one went back.
================
*/
static int selChar(void)
{
    static int nameVoice[10] = { SE_EV2_FUNGILA, SE_EV2_MOG, SE_EV2_CATCH_KUN, SE_EV2_PINKY, SE_EV2_PUKADON,
            SE_EV2_MISST, SE_EV2_MR_A, SE_EV2_WOLO, SE_EV2_TOMYUM, SE_EV2_KATZE };
    TEXTRENV *tc;
    TEXTRENV *tp;
    RSPRITEu rpkt[2][2];
    SPRITEu *spTop;
    SPRITEu *sp;
    unsigned long gt;
    unsigned long pr;
    int bgm;
    int status;
    int statusCnt;
    int statusWait;
    int confettiFlag;
    int seVoice[2];
    int voiceWait[2];
    int dFlg;
    int cFlg;
    int pn;
    int pmax;
    int game;
    int id;
    int x;
    int y;
    int w;    // unused in the original as well
    int h;    // unused in the original as well
    int i;
    int j;
    int k;

    statusWait = 0;

    status = 0;

    tornadoFlag = 0;

    bgm = 30;

    *(int *) &selpStatus[0] = 0;
    *(int *) &selpStatus[1] = 0;

    faceStatus[1].x = -1;
    faceStatus[0].x = -1;

    faceStatus[1].y = 90;
    faceStatus[0].y = 90;

    iconStatus = 3;

    titleScissor = 592;
    baseScissor = 672;
    panelScissor = 320;
    panelScissorSpd = 0;

    pcSize = 0;
    pnumCnt[1] = 0;
    pnumCnt[0] = 0;

    nameData[0].y = krand() & 0xFFFF;
    nameData[1].y = krand() & 0xFFFF;

    char1st = 1;

    charInv[1] = 0;
    charInv[0] = 0;

    voiceWait[1] = 0;
    voiceWait[0] = 0;

    memset(bubAnmCnt, -1, sizeof(bubAnmCnt));

    confettiFlag = 1;

    tc = cmTexEnv;
    tp = pcTexEnv;

    initDispCharBG();

    spTop = ttMalloc(16384);
    FlushCache(0);

    gt = 0x6400000000008001L;

    pr = 342;

    do {
        RefugeFrame(shadeOTP);

        setDefaultEnv(shadeOTP);
        ttAdd2OTZ(shadeOTZP, 133, 1);

        OT_DATA(shadeOTP, &slTexDefEnv, 8);
        ttAdd2OTZ(shadeOTZP, 133, 1);

        game = gameStatus.mode != FUTARI_DE_TAISEN;

        sp = spTop + (frameNo ? 128 : 0);

        dispCharBG(shadeOTP);

        sp = &sp[dispTitle(shadeOTP, sp, 133)];

        sp = &sp[dispBase(shadeOTP, sp, 133)];

        sp = &sp[dispPcIcon(shadeOTP, sp)];

        sp = &sp[dispPcCursor(shadeOTP, rpkt[frameNo], sp)];

        if (gameStatus.mode) {
            sp = &sp[dispAttack(shadeOTP, sp)];

            if (game == 0) {
                sp = &sp[dispHandicap(shadeOTP, sp)];
            }
        }

        sp = &sp[dispCharacter(shadeOTP, sp)];

        i = game ? 8432 : 1680;
        x = tornadoPos.x;
        y = tornadoPos.y;

        if (tornadoFlag == 0) {
            if (tornadoSize <= 0) {
                tornadoFlag = -1;
            }
        } else if (y < 1376) {
            y += 256;
            if (y > 1376) {
                y = 1376;
            }
            tornadoPos.y = y;
        } else if (x > i) {
            x -= 256;
            if (x < i) {
                x = i;
            }
            tornadoPos.x = x;
        }
        i = tornadoSize > 4096 ? 181 : 137;
        sp = &sp[dispBub(shadeOTP, sp, x, y, i, 128, 0)];

        cursorCnt++;

        pmax = game ? 1 : 2;
        for (pn = 0; pn < pmax; pn++) {
            if (voiceWait[pn] > 0) {
                if (--voiceWait[pn] <= 0) {
                    SE_ON(seVoice[pn]);
                }
            }
        }

        if (statusWait > 0 || char1st) {
            statusWait--;
            goto divide;
        }
        if (status < 0) {
            if (tornadoFlag < 2) {
                nextStatus = 6;
            }
            goto divide;
        } else if (status) {
            if (nextLoadStatus < 0) {
                nextLoadStatus = 0;
            }
            if (status > 2) {
                transDelayFunc = nowLoading;
                goto divide;
            } else if (status >= 2) {
                if (gameID == 0) {
                    ChangeEnemyColor();

                    transDelayFunc = nowLoading;
                    goto divide;
                }
                statusCnt += 4;
                if (statusCnt >= 128) {
                    statusCnt = 128;
                    nextStatus = 6;
                }

                transDelayFunc = NULL;

                *(long *) &sp->gt0 = gt;
                ((long *) &sp->gt0)[1] = 0x535310;

                *(long *) &sp->prim = 326;
                *(long *) &sp->rgbaq0 = ((long) statusCnt << 24) | 0xC764FD;
                *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
                        | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | 0xA100000000L;
                *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
                        | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | 0xA100000000L;
                OT_REF(shadeOTP, sp, 4);
                sp++;
                ttAdd2OTZ(shadeOTZP, 181, 1);
                goto divide;
            }
        }

        pmax = game ? 1 : 2;
        dFlg = pmax;
        cFlg = 0;
        for (pn = 0; pn < pmax; pn++) {
            k = inkeyP[pn]->just;

            if (bgmStatus != BGM_SELECT) {
                k = 0;
            }

            if (tornadoSize > 4096) {
                continue;
            }

            i = selpStatus[pn].y;
            if (i > 0) {
                selpStatus[pn].y = i - 1;
            } else {
                i = selpStatus[pn].x;
                if (i <= 0) {
                    id = charID[pn];

                    if ((PADdetermine | 0x800) & k) {
                        if (game) {
                            j = 2;
                            dFlg--;
                        } else {
                            j = 1;
                        }
                        selpStatus[pn].x += j;
                        selpStatus[pn].y = 30;

                        pl[pn].type = cursorID[id].y;

                        k = (k >> 11) & 1;
                        charInv[pn] = k;
                        pl[pn].color = k ^ pn;

                        if (game) {
                            ChangePlAnm(pn, 1);
                            charStatus[pn].x = 0;

                            faceStatus[pn].x = 2;
                            faceStatus[pn].y = 30;
                        } else {
                            pnumCnt[pn] = 20;
                        }
                        SE_ON(SE_DETERMINE);

                        seVoice[pn] = nameVoice[id];
                        voiceWait[pn] = 10;
                    } else if (k & PADcancel) {
                        cFlg++;
                    } else if (k & 0xF000) {
                        if (k & 0x1000) {
                            j = -1;
                        } else if (k & 0x4000) {
                            j = 1;
                        } else if (k & 0x8000) {
                            j = -5;
                        } else if (k & 0x2000) {
                            j = 5;
                        }
                        i = id;

                        do {
                            id += j;
                            if (id < 0) {
                                id += 10;
                            }
                            if (id >= 10) {
                                id -= 10;
                            }
                        } while (cursorID[id].x < 0);

                        if (id != i) {
                            SE_ON(SE_CURSOR);

                            charStatus[pn].x = 1;
                            charStatus[pn].y = 30;
                            charOld[pn] = i;
                            ChangePlAnm(pn, -1);
                            faceStatus[pn].x = 2;
                            faceStatus[pn].y = 0;

                            memset(bubAnmCnt[pn], -1, sizeof(bubAnmCnt[pn]));
                        }
                    }

                    charID[pn] = id;
                } else if (i < 2) {
                    id = handicap[pn];

                    if (k & PADdetermine) {
                        selpStatus[pn].x++;
                        selpStatus[pn].y = 30;

                        ChangePlAnm(pn, 1);
                        charStatus[pn].x = 0;

                        faceStatus[pn].x = 2;
                        faceStatus[pn].y = 30;

                        pl[pn].handicap = id;

                        SE_ON(SE_DETERMINE);
                    } else if (k & PADcancel) {
                        selpStatus[pn].x--;
                        selpStatus[pn].y = 30;

                        pnumCnt[pn] = 20;

                        ChangePlAnm(pn, 0);

                        charInv[pn] = 0;

                        SE_ON(SE_CANCEL);
                    } else if (k & 0xA000) {
                        if (k & 0x8000) {
                            if (--id < 0) {
                                id = 0;
                                i = 0;
                            } else {
                                i = 1;
                            }
                        } else if (k & 0x2000) {
                            if (++id > 4) {
                                id = 4;
                                i = 0;
                            } else {
                                i = 1;
                            }
                        }
                        if (i) {
                            SE_ON(SE_CURSOR);
                        }
                    }
                    handicap[pn] = id;
                } else if (i < 3) {
                    if (k & PADcancel) {
                        SE_ON(SE_CANCEL);

                        ChangePlAnm(pn, 0);

                        selpStatus[pn].x--;
                        selpStatus[pn].y = 0;
                    } else {
                        dFlg--;
                    }
                }
            }
        }
        if (dFlg <= 0) {
            selpStatus[1].x = 3;
            selpStatus[0].x = 3;

            i = gameStatus.mode;

            if (i == 1) {
                ChangeEnemyColor();

                if (gameID == 0) {
                    goto startDivide;
                }

                InitNextDemo(pl);
                InitNext();

                statusCnt = 0;
                status = 2;
                statusWait = 120;
            } else {
            startDivide:
                divideSpd = 384;

                status = 3;
                statusWait = 30;
            }

            StopSelBgm();

            selectStatus = 1;
        }

        if (cFlg > 0 && gameID) {
            SE_ON(SE_CANCEL);

            status = -1;
            statusWait = 10;

            tornadoFlag = 2;
        }

    divide:
        DivideScreen();

        if (divide > 0 && confettiFlag) {
            initConfetti(pl[0].heart);
            initConfetti(pl[1].heart);
            confettiFlag = 0;
        }

        ttDelayTask(1);
    } while (nextStatus < 6);

    ttFree(spTop);
    ttFree(pcBgPkt);

    if (status == 2) {
        NextEnemy();
    }

    return status;
}

/*
================
selectCtrlTask
================
*/
static void selectCtrlTask(void)
{
    SPRITEu iconPkt[16];    // unused in the original as well
    int bgm = 6;
    int only1p;
    int cancel;
    int i;

    while (bubAlpha > 0) {
        ttDelayTask(1);
    }

    only1p = !(gameStatus.mode || gameID == 0);

    if (gameID) {
        InitNextEnemy();
    }

    divideSpd = 0;
    divide = 0;

    modeID = 0;

    if (gameID) {
        charID[0] = 1;
        charID[1] = 6;
    }

    handicap[1] = 2;
    handicap[0] = 2;

    ttDelayTask(10);
    StartSelBgm(bgm);

    transDelayFunc = NULL;

    tornadoPos.x = 8960;
    tornadoPos.y = 1280;
    tornadoFlag = 0;
    tornadoSize = 0;
    tornadoDeg.y = 0;

    bubAlpha = 0;

    do {
        setDefaultEnv(shadeOTP);
        ttAdd2OTZ(shadeOTZP, 181, 1);

        dispBub(shadeOTP, iconPkt, tornadoPos.x, tornadoPos.y, 181, bubAlpha, 0);
        ttDelayTask(1);
        bubAlpha += 12;
    } while (bubAlpha < 128);

    bubAlpha = 128;
    tornadoFlag = 4;
    tornadoMsize = 512;

    do {
        setDefaultEnv(shadeOTP);
        ttAdd2OTZ(shadeOTZP, 181, 1);

        dispBub(shadeOTP, iconPkt, tornadoPos.x, tornadoPos.y, 181, bubAlpha, 0);
        ttDelayTask(1);
    } while (tornadoFlag > 2);

    selectStatus = -1;

    if (gameID == 0) {
        nextStatus = 1;
        goto character;
    }

mode:
    nextStatus = 1;

    cancel = selMode();
    if (cancel < 0) {
        goto end;
    }

    if (only1p) {
        goto end;
    }

character:
    cancel = selChar();
    if (cancel < 0) {
        if (gameID) {
            goto mode;
        }
    }

end:
    transDelayFunc = nowLoading;

    if (cancel < 0) {
        selectStatus = -1;

        bubAlpha = 128;
        while (bubAlpha > 0) {
            setDefaultEnv(shadeOTP);
            ttAdd2OTZ(shadeOTZP, 181, 1);

            dispBub(shadeOTP, iconPkt, tornadoPos.x, tornadoPos.y, 181, bubAlpha, 0);

            i = tornadoSize;
            if (i <= 0) {
                bubAlpha -= 12;
            } else if (i <= 4096) {
                tornadoFlag = 0;
            }
            ttDelayTask(1);
        }
    } else {
        bubAlpha = 0;
    }
}

/*
================
StartSelect
================
*/
void StartSelect(int flag)
{
    gameID = flag;

    selectStatus = 0;

    nextStatus = 0;

    nextLoadStatus = -1;

    bgmStatus = 0;

    ttStartTask(TGROUP, selectCtrlTask, 0, 8192, TPRIO);
}

/*
================
PaintColor

Covers the screen with one colour.
================
*/
int PaintColor(ttOT *otp, int z, unsigned int col)
{
    static SPRITEu paintPkt;

    *(long *) &paintPkt.gt0 = 0x6400000000008001L;
    ((long *) &paintPkt.gt0)[1] = 0x535310;

    *(long *) &paintPkt.prim = 326;
    *(long *) &paintPkt.rgbaq0 = col;
    *(long *) &paintPkt.xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2048) << 16) | ((long) z << 32);
    *(long *) &paintPkt.xyz1 = (unsigned int) ((FB_CENTER_X << 4) + 5120)
            | ((long) (unsigned int) ((FB_CENTER_Y << 4) + 2048) << 16) | ((long) z << 32);
    OT_DATA(otp, &paintPkt, 4);

    return 1;
}

/*
================
readyGoTask

"Ready, go" at the start of a round.
================
*/
void readyGoTask(void)
{
    static short readyUvTbl[5][2] = {
        { 0, 1024 },
        { 1088, 1024 },
        { 2176, 1024 },
        { 3264, 1024 },
        { 4352, 1024 }
    };
    RSPRITEu readyGoPkt[32];
    RSPRITEu *rp;
    TEXTRENV *tb;
    TEXTRENV *tp;
    u_long128 *cp;
    unsigned long gt;
    unsigned long pr;
    int life;
    int cnt;
    int readyFlag;
    int x;
    int y;
    int z;
    int a;
    int w;
    int h;
    int deg;
    int range;
    int i;
    int j;
    int k;

    tb = &cmTexEnv[Rom_selcrom_______ball_tim_bdekaa00_tm2];
    tp = &cmTexEnv[Rom_selcrom_______disp_tim_gmfontx0_tm2];
    cp = cmTexEnv[Rom_selcrom_gmfontc0_tm2].pPixel;

    gt = 0xA400000000008001L;

    pr = 340;

    life = 0;

    z = PRIO_READYGO;

    tp->pClut = NULL;
    tp[1].pClut = NULL;

    readyFlag = SE_ON(SE_READY);

    do {
        setDefaultEnv(shadeOTP);
        ttAdd2OTZ(shadeOTZP, z, 1);

        OT_DATA(shadeOTP, &slTexDefEnv, 8);
        ttAdd2OTZ(shadeOTZP, z, 1);

        rp = readyGoPkt;

        SetTexture(shadeOTP, tb, z, -1);

        *(long *) shadeOTP->otP = 0x10000000;
        ((long *) shadeOTP->otP)[1] = 0x11000000;
        shadeOTP->otP++;

        OT_REF(shadeOTP, &tb->gt3, 5);

        j = (int) (tb->pClut + 24);
        *(long *) shadeOTP->otP = ((long) (unsigned int) j << 32) | 0x30000004;
        ((long *) shadeOTP->otP)[1] = 0x5100000400000000L;
        shadeOTP->otP++;

        OT_REF(shadeOTP, tb, 3);
        ttAdd2OTZ(shadeOTZP, z, 4);

        cnt = life;

        if (cnt < 14) {
            goto putReady;
        } else if (cnt <= 28) {
            j = cnt - 14;

            w = j * 1536 / 15 + 512;
            a = j * 64 / 15 + 64;
        } else if (cnt <= 48) {
            j = cnt - 29;

            w = j * 256 / 20 + 2048;
            a = 128;
        } else if (cnt < 78) {
            w = 2304;
            a = 128;
        } else if (cnt < 90) {
            j = cnt - 78;

            w = j * -288 / 12 + 2304;
            a = 128;
        } else if (cnt < 95) {
            j = cnt - 90;

            w = j * 9504 / 5 + 2016;
            a = 128 - j * 64 / 5;
        } else if (cnt < 98) {
            j = cnt - 95;

            w = j * 768 + 11520;
            a = 64 - j * 64 / 3;
        } else {
            goto putReady;
        }

        *(long *) &rp->gt0 = gt;
        ((long *) &rp->gt0)[1] = 0x5353535310L;
        *(long *) &rp->prim = pr;
        *(long *) &rp->rgbaq0 = ((long) a << 24) | 0x808080;
        *(long *) &rp->uv0 = 0;
        *(long *) &rp->uv1 = 1536;
        *(long *) &rp->uv2 = 0x6000000;
        *(long *) &rp->uv3 = 0x6000600;
        PutRSPRITE(shadeOTP, rp++, 5120, 3968, z, a, 0, w / 2, w / 2, w, w);
        ttAdd2OTZ(shadeOTZP, z, 1);

    putReady:
        SetTexture(shadeOTP, tp, z, -1);

        *(long *) shadeOTP->otP = 0x10000000;
        ((long *) shadeOTP->otP)[1] = 0x11000000;
        shadeOTP->otP++;

        OT_REF(shadeOTP, &tp->gt3, 5);

        j = (int) (cp + 4);
        *(long *) shadeOTP->otP = ((long) (unsigned int) j << 32) | 0x30000004;
        ((long *) shadeOTP->otP)[1] = 0x5100000400000000L;
        shadeOTP->otP++;

        OT_REF(shadeOTP, tp, 3);
        ttAdd2OTZ(shadeOTZP, z, 4);

        if (life < 40) {
            range = 5 - life / 8;
        } else {
            range = 2;
        }

        for (i = 0; i < 5; i++) {
            cnt = life - i * range;

            if (cnt < 8) {
                continue;
            } else if (cnt < 20) {
                j = cnt - 8;

                x = j * 320 - 1024;
                y = 3968;
                w = j * -1920 / 12 + 3072;
                a = j * 128 / 12;
                deg = 0;
            } else if (cnt < 48) {
                j = cnt - 20;

                x = j * 256 / 28 + 2816;
                y = 3968;
                w = -(j * 128) / 28 + 1152;
                a = 128;
                deg = 0;
            } else if (cnt < 86) {
                x = 3072;
                y = 3968;
                w = 1024;
                a = 128;
                deg = 0;
            } else if (cnt < 98) {
                j = cnt - 86;

                x = j * 1024 / 12 + 3072;
                y = 3968;
                w = -(j * 512) / 12 + 1024;
                a = 128;
                deg = 0;
            } else if (cnt < 104) {
                j = cnt - 98;

                x = j * -5120 / 6 + 4096;
                y = j * 640 / 6 + 3968;
                w = j * 256 + 512;
                a = 128;
                deg = -(j * 1024) / 6;
            } else {
                continue;
            }

            *(long *) &rp->gt0 = gt;
            ((long *) &rp->gt0)[1] = 0x5353535310L;
            *(long *) &rp->prim = pr;
            a = (128 - i * 24) * a / 128;
            *(long *) &rp->rgbaq0 = ((long) a << 24) | 0x808080;
            j = readyUvTbl[0][0];
            k = readyUvTbl[0][1];
            *(long *) &rp->uv0 = j;
            *(long *) &rp->uv1 = j + k;
            *(long *) &rp->uv2 = j | 0x4000000;
            *(long *) &rp->uv3 = (j + k) | 0x4000000;
            PutRSPRITE(shadeOTP, rp++, x, y, z, a, deg, w / 2, w / 2, w, w);
            ttAdd2OTZ(shadeOTZP, z, 1);
        }

        for (i = 0; i < 5; i++) {
            cnt = life - i * range;

            if (cnt < 4) {
                continue;
            } else if (cnt < 16) {
                j = cnt - 4;

                x = j * 160 + 2048;
                y = 3968;
                w = j * -1920 / 12 + 3072;
                a = j * 128 / 12;
                deg = 0;
            } else if (cnt < 44) {
                j = cnt - 16;

                x = j * 128 / 28 + 3968;
                y = 3968;
                w = -(j * 128) / 28 + 1152;
                a = 128;
                deg = 0;
            } else if (cnt < 82) {
                x = 4096;
                y = 3968;
                w = 1024;
                a = 128;
                deg = 0;
            } else if (cnt < 94) {
                j = cnt - 82;

                x = j * 512 / 12 + 4096;
                y = 3968;
                w = -(j * 512) / 12 + 1024;
                a = 128;
                deg = 0;
            } else if (cnt < 100) {
                j = cnt - 94;

                x = j * -4480 / 6 + 4608;
                y = j * -4384 / 6 + 3968;
                w = j * 256 + 512;
                a = 128;
                deg = -(j * 512) / 6;
            } else {
                continue;
            }

            *(long *) &rp->gt0 = gt;
            ((long *) &rp->gt0)[1] = 0x5353535310L;
            *(long *) &rp->prim = pr;
            a = (128 - i * 24) * a / 128;
            *(long *) &rp->rgbaq0 = ((long) a << 24) | 0x808080;
            j = readyUvTbl[1][0];
            k = readyUvTbl[1][1];
            *(long *) &rp->uv0 = j;
            *(long *) &rp->uv1 = j + k;
            *(long *) &rp->uv2 = j | 0x4000000;
            *(long *) &rp->uv3 = (j + k) | 0x4000000;
            PutRSPRITE(shadeOTP, rp++, x, y, z, a, deg, w / 2, w / 2, w, w);
            ttAdd2OTZ(shadeOTZP, z, 1);
        }

        for (i = 0; i < 5; i++) {
            cnt = life - i * range;

            if (cnt < 0) {
                continue;
            } else if (cnt < 12) {
                j = cnt;

                y = 3968;
                w = j * -1920 / 12 + 3072;
                a = j * 128 / 12;
                deg = 0;
            } else if (cnt < 40) {
                j = cnt - 12;

                y = 3968;
                w = -(j * 128) / 28 + 1152;
                a = 128;
                deg = 0;
            } else if (cnt < 78) {
                y = 3968;
                w = 1024;
                a = 128;
                deg = 0;
            } else if (cnt < 90) {
                j = cnt - 78;

                y = 3968;
                w = -(j * 512) / 12 + 1024;
                a = 128;
                deg = 0;
            } else if (cnt < 96) {
                j = cnt - 90;

                y = j * -5248 / 6 + 3968;
                w = j * 1024 / 6 + 1024;
                a = 128;
                deg = 0;
            } else {
                continue;
            }

            *(long *) &rp->gt0 = gt;
            ((long *) &rp->gt0)[1] = 0x5353535310L;
            *(long *) &rp->prim = pr;
            a = (128 - i * 24) * a / 128;
            *(long *) &rp->rgbaq0 = ((long) a << 24) | 0x808080;
            j = readyUvTbl[2][0];
            k = readyUvTbl[2][1];
            *(long *) &rp->uv0 = j;
            *(long *) &rp->uv1 = j + k;
            *(long *) &rp->uv2 = j | 0x4000000;
            *(long *) &rp->uv3 = (j + k) | 0x4000000;
            PutRSPRITE(shadeOTP, rp++, 5120, y, z, a, deg, w / 2, w / 2, w, w);
            ttAdd2OTZ(shadeOTZP, z, 1);
        }

        for (i = 0; i < 5; i++) {
            cnt = life - i * range;

            if (cnt < 4) {
                continue;
            } else if (cnt < 16) {
                j = cnt - 4;

                x = j * -1920 / 12 + 8192;
                y = 3968;
                w = j * -1920 / 12 + 3072;
                a = j * 128 / 12;
                deg = 0;
            } else if (cnt < 44) {
                j = cnt - 16;

                x = -(j * 128) / 28 + 6272;
                y = 3968;
                w = -(j * 128) / 28 + 1152;
                a = 128;
                deg = 0;
            } else if (cnt < 82) {
                x = 6144;
                y = 3968;
                w = 1024;
                a = 128;
                deg = 0;
            } else if (cnt < 94) {
                j = cnt - 82;

                x = -(j * 512) / 12 + 6144;
                y = 3968;
                w = -(j * 512) / 12 + 1024;
                a = 128;
                deg = 0;
            } else if (cnt < 100) {
                j = cnt - 94;

                x = j * 4480 / 6 + 5632;
                y = j * -4384 / 6 + 3968;
                w = j * 256 + 512;
                a = 128;
                deg = j * 512 / 6;
            } else {
                continue;
            }

            *(long *) &rp->gt0 = gt;
            ((long *) &rp->gt0)[1] = 0x5353535310L;
            *(long *) &rp->prim = pr;
            a = (128 - i * 24) * a / 128;
            *(long *) &rp->rgbaq0 = ((long) a << 24) | 0x808080;
            j = readyUvTbl[3][0];
            k = readyUvTbl[3][1];
            *(long *) &rp->uv0 = j;
            *(long *) &rp->uv1 = j + k;
            *(long *) &rp->uv2 = j | 0x4000000;
            *(long *) &rp->uv3 = (j + k) | 0x4000000;
            PutRSPRITE(shadeOTP, rp++, x, y, z, a, deg, w / 2, w / 2, w, w);
            ttAdd2OTZ(shadeOTZP, z, 1);
        }

        for (i = 0; i < 5; i++) {
            cnt = life - i * range;

            if (cnt < 8) {
                continue;
            } else if (cnt < 20) {
                j = cnt - 8;

                x = j * -3840 / 12 + 11264;
                y = 3968;
                w = j * -1920 / 12 + 3072;
                a = j * 128 / 12;
                deg = 0;
            } else if (cnt < 48) {
                j = cnt - 20;

                x = -(j * 256) / 28 + 7424;
                y = 3968;
                w = -(j * 128) / 28 + 1152;
                a = 128;
                deg = 0;
            } else if (cnt < 86) {
                x = 7168;
                y = 3968;
                w = 1024;
                a = 128;
                deg = 0;
            } else if (cnt < 98) {
                j = cnt - 86;

                x = -(j * 1024) / 12 + 7168;
                y = 3968;
                w = -(j * 512) / 12 + 1024;
                a = 128;
                deg = 0;
            } else if (cnt < 104) {
                j = cnt - 98;

                x = j * 5120 / 6 + 6144;
                y = j * 640 / 6 + 3968;
                w = j * 256 + 512;
                a = 128;
                deg = j * 1024 / 6;
            } else {
                continue;
            }

            *(long *) &rp->gt0 = gt;
            ((long *) &rp->gt0)[1] = 0x5353535310L;
            *(long *) &rp->prim = pr;
            a = (128 - i * 24) * a / 128;
            *(long *) &rp->rgbaq0 = ((long) a << 24) | 0x808080;
            j = readyUvTbl[4][0];
            k = readyUvTbl[4][1];
            *(long *) &rp->uv0 = j;
            *(long *) &rp->uv1 = j + k;
            *(long *) &rp->uv2 = j | 0x4000000;
            *(long *) &rp->uv3 = (j + k) | 0x4000000;
            PutRSPRITE(shadeOTP, rp++, x, y, z, a, deg, w / 2, w / 2, w, w);
            ttAdd2OTZ(shadeOTZP, z, 1);
        }

        cnt = life;

        if (cnt < 90) {
            goto countLife;
        } else if (cnt <= 92) {
            j = cnt - 90;

            w = j * 1408 / 3 + 2816;
            h = j * 512 / 3 + 1024;
        } else if (cnt < 103) {
            j = (cnt - 93) % 4;

            if (j < 2) {
                w = j * -352 / 2 + 4224;
                h = -(j * 128) / 2 + 1536;
            } else {
                j -= 2;
                w = j * 176 + 3872;
                h = j * 64 + 1408;
            }
        } else if (cnt <= 104) {
            j = cnt - 103;

            w = j * -704 / 2 + 3872;
            h = -(j * 256) / 2 + 1408;

            gameStatus.readyGoResult = 1;
        } else {
            goto countLife;
        }

        SetTexture(shadeOTP, &tp[1], z, -1);

        *(long *) shadeOTP->otP = 0x10000000;
        ((long *) shadeOTP->otP)[1] = 0x11000000;
        shadeOTP->otP++;

        OT_REF(shadeOTP, &tp[1].gt3, 5);

        j = (int) (cp + 8);
        *(long *) shadeOTP->otP = ((long) (unsigned int) j << 32) | 0x30000004;
        ((long *) shadeOTP->otP)[1] = 0x5100000400000000L;
        shadeOTP->otP++;

        OT_REF(shadeOTP, (tp + 1), 3);
        ttAdd2OTZ(shadeOTZP, z, 4);

        *(long *) &rp->gt0 = gt;
        ((long *) &rp->gt0)[1] = 0x5353535310L;
        *(long *) &rp->prim = pr;
        *(long *) &rp->rgbaq0 = ((long) a << 24) | 0x808080;
        *(long *) &rp->uv0 = 0;
        *(long *) &rp->uv1 = 2816;
        *(long *) &rp->uv2 = 0x4000000;
        *(long *) &rp->uv3 = 0x4000B00;
        PutRSPRITE(shadeOTP, rp++, 5120, 3968, z, 128, 0, w / 2, h / 2, w, h);
        ttAdd2OTZ(shadeOTZP, z, 1);

    countLife:
        life++;

        if (life >= 40 && life < 78) {
            if (readyFlag) {
                i = gameStatus.mode != FUTARI_DE_TAISEN ? 1 : 2;
                for (j = 0, k = 0; j < i; j++) {
                    k |= inkeyP[j]->just;
                }

                if (k & PADdetermine) {
                    se_off(0, readyFlag);
                    readyFlag = 0;
                    life = 78;
                }
            }
        }

        if (life == 90) {
            SE_ON(SE_GO);
        }
        ttDelayTask(1);
    } while (life < 120);
}

/*
================
wonLostTask

The signs for won and lost.
================
*/
void wonLostTask(void)
{
    static short wonLostUvTbl[9][2] = {
        { 160, 1280 },
        { 1504, 1024 },
        { 2592, 1024 },
        { 3680, 512 },
        { 3680, 512 },
        { 80, 1024 },
        { 1104, 1024 },
        { 2160, 1024 },
        { 3216, 1024 }
    };
    SPRITEu wonLostPkt[45];    // unused in the original as well
    SPRITEu *sp;
    TEXTRENV *tp;
    u_long128 *cp;
    unsigned long gt;
    unsigned long pr;
    static int life;
    static int cnt;
    int bx;
    int by;    // unused in the original as well
    int x;
    int y;
    int z;
    int a;    // unused in the original as well
    int w;
    int h;    // unused in the original as well
    int u;
    int deg;    // unused in the original as well
    int i;
    int j;
    int k;
    int m;
    int s;

    tp = &cmTexEnv[Rom_selcrom_______disp_tim_gmfontx2_tm2];
    cp = cmTexEnv[Rom_selcrom_gmfontc0_tm2].pPixel;

    gt = 0x6400000000008001L;

    pr = 342;

    life = 0;

    z = PRIO_WONLOST;

    tp->pClut = NULL;
    tp[1].pClut = NULL;

    do {
        if (gameStatus.wonlostResult == 3) {
            return;
        }

        setDefaultEnv(shadeOTP);
        ttAdd2OTZ(shadeOTZP, z, 1);

        OT_DATA(shadeOTP, &slTexDefEnv, 8);
        ttAdd2OTZ(shadeOTZP, z, 1);

        sp = wonLostPkt;

        SetTexture(shadeOTP, &tp[1], z, -1);

        *(long *) shadeOTP->otP = 0x10000000;
        ((long *) shadeOTP->otP)[1] = 0x11000000;
        shadeOTP->otP++;

        OT_REF(shadeOTP, &tp[1].gt3, 5);

        j = (int) (cp + 16);
        *(long *) shadeOTP->otP = ((long) (unsigned int) j << 32) | 0x30000004;
        ((long *) shadeOTP->otP)[1] = 0x5100000400000000L;
        shadeOTP->otP++;

        OT_REF(shadeOTP, (tp + 1), 3);
        ttAdd2OTZ(shadeOTZP, z, 4);

        bx = gameStatus.loser ? 4672 : 9792;

        for (m = 4; m >= 0; m--) {
            u = wonLostUvTbl[m][0];
            w = wonLostUvTbl[m][1];

            if (m) {
                bx -= w;
            } else {
                bx -= 1152;
            }
            for (s = 4; s >= 0; s--) {
                cnt = life - s * 2 - m * 6;

                if (cnt < 0) {
                    continue;
                } else if (cnt < 30) {
                    y = cnt * 2560 / 30 - 512;
                } else {
                    i = cnt - 30;

                    j = 12288 - i * 22;
                    if (j < 4096) {
                        j = 4096;
                    }
                    k = i % 120;
                    k = k * 4096 / 120;

                    j /= 8;
                    y = 2048 - sini(k & 0x7FF) * j / 4096;
                }

                *(long *) &sp->gt0 = gt;
                ((long *) &sp->gt0)[1] = 0x535310;
                *(long *) &sp->prim = pr;
                i = 128 - s * 30;
                *(long *) &sp->rgbaq0 = ((long) i << 24) | 0x808080;
                *(long *) &sp->uv0 = u;
                *(long *) &sp->uv1 = (u + w) | 0x4000000;
                *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + bx)
                        | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2304u + y) << 16) | ((long) z << 32);
                *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + w + bx)
                        | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 1792u + y) << 16) | ((long) z << 32);
                OT_REF(shadeOTP, sp, 4);
                sp++;
                ttAdd2OTZ(shadeOTZP, z, 1);
            }
        }

        SetTexture(shadeOTP, tp, z, -1);

        *(long *) shadeOTP->otP = 0x10000000;
        ((long *) shadeOTP->otP)[1] = 0x11000000;
        shadeOTP->otP++;

        OT_REF(shadeOTP, &tp->gt3, 5);

        j = (int) (cp + 4);
        *(long *) shadeOTP->otP = ((long) (unsigned int) j << 32) | 0x30000004;
        ((long *) shadeOTP->otP)[1] = 0x5100000400000000L;
        shadeOTP->otP++;

        OT_REF(shadeOTP, tp, 3);
        ttAdd2OTZ(shadeOTZP, z, 4);

        bx = gameStatus.loser ? 8704 : 3584;

        for (m = 3; m >= 0; m--) {
            u = wonLostUvTbl[m + 5][0];
            w = wonLostUvTbl[m + 5][1];

            for (s = 4; s >= 0; s--) {
                cnt = life - s * 2 - m * 5;

                i = ((cnt % 30) * 4096) / 30;
                x = sini(i) / 16;

                j = life - s * 2;
                j = ((j % 60) * 4096) / 60;
                y = sini(j) / 16 + 2048;

                *(long *) &sp->gt0 = gt;
                ((long *) &sp->gt0)[1] = 0x535310;
                *(long *) &sp->prim = pr;
                i = 128 - s * 30;
                *(long *) &sp->rgbaq0 = ((long) i << 24) | 0x808080;
                *(long *) &sp->uv0 = u;
                *(long *) &sp->uv1 = (u + w) | 0x4000000;
                *(long *) &sp->xyz0 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + bx + x)
                        | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 2304u + y) << 16) | ((long) z << 32);
                *(long *) &sp->xyz1 = (unsigned int) ((FB_CENTER_X << 4) - 5120u + w + bx + x)
                        | ((long) (unsigned int) ((FB_CENTER_Y << 4) - 1792u + y) << 16) | ((long) z << 32);
                OT_REF(shadeOTP, sp, 4);
                sp++;
                ttAdd2OTZ(shadeOTZP, z, 1);
            }

            bx -= w;
        }

        life++;

        ttDelayTask(1);
    } while (life < 180 || gameStatus.wonlostResult);

    gameStatus.wonlostResult = 1;
}
