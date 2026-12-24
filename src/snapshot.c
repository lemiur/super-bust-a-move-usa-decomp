// snapshot.c -- writes the picture on the screen to the host as a BMP file

#include "common.h"

int snapshotID = 0;
char bmpHeader[] = {
    66, 77, 0, 0, 0, 0, 0, 0, 0, 0, 54, 0, 0, 0, 40, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 19, 11, 0, 0, 19, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

/*
================
checkFrameBufferSize

How often each line has to be written: twice when the picture has only half the lines.
================
*/
static int checkFrameBufferSize(int size_x, int size_y)
{
    int frameTable[][2] = {
        { 640, 240 },
        { 640, 224 },
        { 512, 240 },
        { 512, 224 },
        { 640, 288 },
        { -1, -1 }
    };
    int multer;
    int i;

    multer = 0;

    for (i = 0; frameTable[i][0] < 0; i++) {    // BUG: never true, >= was meant
        if (frameTable[i][0] == size_x && frameTable[i][1] == size_y) {
            break;
        }
    }
    if (multer == 0) {
        if (size_x / size_y >= 2) {
            multer = 2;
        } else {
            multer = 1;
        }
    }

    return multer;
}

/*
================
makeBmpData

Returns the size of the file, and its contents in *bmpWorkPP.
================
*/
static int makeBmpData(char *readWorkP, int size_x, int size_y, char **bmpWorkPP, int adjustDB)
{
    char *bmpWorkBaseP;
    int size;
    int multer;
    int i;
    int j;

    multer = checkFrameBufferSize(size_x, size_y);
    size = size_x * size_y * multer * 3;

    j = size + 54;
    bmpHeader[2] = (char) ((j & 0x000000FF) >> 0);
    bmpHeader[3] = (char) ((j & 0x0000FF00) >> 8);
    bmpHeader[4] = (char) ((j & 0x00FF0000) >> 16);
    bmpHeader[5] = (char) ((j & 0xFF000000) >> 24);

    bmpHeader[34] = (char) ((size & 0x000000FF) >> 0);
    bmpHeader[35] = (char) ((size & 0x0000FF00) >> 8);
    bmpHeader[36] = (char) ((size & 0x00FF0000) >> 16);
    bmpHeader[37] = (char) ((size & 0xFF000000) >> 24);

    bmpHeader[18] = (char) ((size_x & 0x000000FF) >> 0);
    bmpHeader[19] = (char) ((size_x & 0x0000FF00) >> 8);
    bmpHeader[20] = (char) ((size_x & 0x00FF0000) >> 16);
    bmpHeader[21] = (char) ((size_x & 0xFF000000) >> 24);

    bmpHeader[22] = (char) (((size_y * multer) & 0x000000FF) >> 0);
    bmpHeader[23] = (char) (((size_y * multer) & 0x0000FF00) >> 8);
    bmpHeader[24] = (char) (((size_y * multer) & 0x00FF0000) >> 16);
    bmpHeader[25] = (char) (((size_y * multer) & 0xFF000000) >> 24);

    bmpHeader[28] = 24;

    FlushCache(0);
    sceGsSyncPath(0, 0);

    *bmpWorkPP = bmpWorkBaseP = memalign(64, size + 54);

    FlushCache(0);
    sceGsSyncPath(0, 0);

    for (i = 0; i < 54; i++) {
        *bmpWorkBaseP++ = bmpHeader[i];
    }
    FlushCache(0);
    sceGsSyncPath(0, 0);

    if (multer == 2) {
        for (i = size_y - 1; i >= 0; i--) {
            for (j = 0; j < size_x * 4; j += 4) {
                *bmpWorkBaseP++ = readWorkP[i * size_x * 4 + j + 2];
                *bmpWorkBaseP++ = readWorkP[i * size_x * 4 + j + 1];
                *bmpWorkBaseP++ = readWorkP[i * size_x * 4 + j];
            }
            for (j = 0; j < size_x * 4; j += 4) {
                *bmpWorkBaseP++ = readWorkP[i * size_x * 4 + j + 2];
                *bmpWorkBaseP++ = readWorkP[i * size_x * 4 + j + 1];
                *bmpWorkBaseP++ = readWorkP[i * size_x * 4 + j];
            }
        }
    } else if (adjustDB) {
        for (i = size_y - 1; i >= 0; i--) {
            for (j = 0; j < size_x * 4; j += 4) {
                *bmpWorkBaseP++ = readWorkP[i * size_x * 4 + j + 2];
                *bmpWorkBaseP++ = readWorkP[i * size_x * 4 + j + 1];
                *bmpWorkBaseP++ = readWorkP[i * size_x * 4 + j];
            }
            for (j = 0; j < size_x * 4; j += 4) {
                *bmpWorkBaseP++ = readWorkP[i * size_x * 4 + j + 2];
                *bmpWorkBaseP++ = readWorkP[i * size_x * 4 + j + 1];
                *bmpWorkBaseP++ = readWorkP[i * size_x * 4 + j];
            }
        }
    } else {
        for (i = size_y - 1; i >= 0; i--) {
            for (j = 0; j < size_x * 4; j += 4) {
                *bmpWorkBaseP++ = readWorkP[i * size_x * 4 + j + 2];
                *bmpWorkBaseP++ = readWorkP[i * size_x * 4 + j + 1];
                *bmpWorkBaseP++ = readWorkP[i * size_x * 4 + j];
            }
        }
    }

    FlushCache(0);
    sceGsSyncPath(0, 0);

    return size + 54;
}

/*
================
ttSnapShot

Knows only pictures with 32 bits for each pixel (bit 0).
================
*/
void ttSnapShot(int bit, int size_x, int size_y, int frame, int adjustDB)
{
    long d1ChcrKeep;
    sceGsStoreImage gs_simage;
    u_long128 *readWorkP;
    u_long128 *readWorkBaseP;
    char *bmpWorkP;
    char *bmpWorkBaseP;    // unused in the original as well
    int size;
    int loop;
    int i;
    int j;    // unused in the original as well
    int fd;
    char fn[256];
    short sbp;
    short sbw;
    short spsm;
    short x;
    short y;
    short w;
    short h;

    d1ChcrKeep = *D1_CHCR;

    switch (bit) {
    case 0:
        if (size_y & 0xF) {
            size_y = (size_y & 0xFFFFFFF0) + 16;
        }
        size = size_x * size_y * 4;
        readWorkBaseP = readWorkP = memalign(64, size);

        loop = size_y / 16;

        sbp = frame & 1 ? size_x * size_y / 64 : 0;

        sbw = size_x / 64;
        spsm = bit;
        x = 0;
        y = 0;
        w = size_x;
        h = 16;
        for (i = 0; i < loop; i++) {
            sceGsSetDefStoreImage(&gs_simage, sbp, sbw, spsm, x, y, w, h);

            FlushCache(0);
            sceGsExecStoreImage(&gs_simage, readWorkP);
            sceGsSyncPath(0, 0);
            readWorkP = &readWorkP[(unsigned int) (size / loop) >> 4];

            y += 16;
        }

        sprintf(fn, "host0:snap%d.bmp", snapshotID++);
        fd = sceOpen(fn, 0x602);
        if (fd < 0) {
            printf("Cannot Open %s\n", fn);
            exit(0);
        }

        size = makeBmpData((char *) readWorkBaseP, size_x, size_y, &bmpWorkP, adjustDB);

        sceWrite(fd, bmpWorkP, size);

        free(bmpWorkP);
        sceClose(fd);
        break;
    }

    free(readWorkBaseP);

    *D1_CHCR = d1ChcrKeep;
}
