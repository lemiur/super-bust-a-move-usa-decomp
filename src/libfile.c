// libfile.c -- reads a file from the host or the disc whole

#include "common.h"

/*
================
ttReadFile

Some callers leave size out.
================
*/
u_long128 *ttReadFile(unsigned char *fileNameP, int *size)
{
    int dummySize;

    return ttReadFile2(fileNameP, &dummySize);
}

/*
================
ttReadFile2

Returns memory from ttMalloc with the file in it. Any error ends the program.
================
*/
u_long128 *ttReadFile2(unsigned char *fileNameP, int *size)
{
    int fd;
    int filesize;
    int memSize;
    int ret;
    int readcount;
    u_long128 *buffP;

    ret = 1;

    for (;;) {
        fd = sceOpen(fileNameP, 1);
        if (fd >= 0) {
            break;
        }
    }
    if (fd < 0) {
        printf("Cannot open %s\n", fileNameP);
        exit(1);
    }

    filesize = sceLseek(fd, 0, 2);

    if (filesize < 0) {
        printf("sceLseek() fails (%s)\n", fileNameP);

        sceClose(fd);
        exit(1);
    }

    ret = sceLseek(fd, 0, 0);
    if (ret < 0) {
        printf("sceLseek() fails (%s)\n", fileNameP);

        sceClose(fd);
        exit(1);
    }

    memSize = filesize - ((filesize & 0xF) - 16);

    printf("read %s(%08x bytes --> %08x bytes)\n", fileNameP, filesize, memSize);

    buffP = ttMalloc(memSize);

    for (;;) {
        readcount = sceRead(fd, buffP, memSize);
        if (readcount == filesize) {
            break;
        }
    }
    if (readcount != filesize) {
        printf("can not read %s\n", fileNameP);

        sceClose(fd);
        exit(1);
    }

    printf("done.\n");

    sceClose(fd);

    *size = filesize;
    return buffP;
}
