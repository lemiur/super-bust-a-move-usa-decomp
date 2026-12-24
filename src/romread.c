// romread.c -- reads collections of files from the disc: whole, one file at a time, or in a thread while the game goes on

#include "common.h"

static void addRomreadProccessNoWait(FileAccessSys *dp, int (*func)());
static void initRomreadNoWait(void);
static int goCmpThread(FileAccessSys *dp);
static void cmpThreadMain(void *p);
static void initRefineSceOpen(void);

static CMP3Data cdata;
static FileAccessSys fSys __attribute__((aligned(16)));

/*
================
RomMalloc
================
*/
inline void *RomMalloc(int size)
{
    void *p;

    p = memalign(128, size);

    return p;
}

/*
================
RomFree
================
*/
inline void RomFree(void *p)
{
    free(p);
}

static sceCdRMode cdRMode = { 5, 1, 0, 0 };

/*
================
getRomSectors

Which sectors hold a part of a file that starts at offset and has size bytes.
================
*/
static RomSectors *getRomSectors(RomSectors *sp)
{
    int amari;
    int sizeamari;
    int tmp;

    sp->lsnTarget = sp->offset / 2048 + sp->lsn;
    amari = sp->offset % 2048;
    sizeamari = sp->size % 2048;
    sp->subOffset = amari;
    tmp = sizeamari - (2048 - sp->subOffset);

    if (tmp > 0) {
        sp->readSectorSize = sp->size / 2048 + 2;
    } else if (tmp == -2048) {
        sp->readSectorSize = sp->size / 2048;
    } else {
        sp->readSectorSize = sp->size / 2048 + 1;
    }

    return sp;
}

/*
================
setRomLsnTop
================
*/
int setRomLsnTop(RomFile *rp, RomSectors *romsecPtr)
{
    if (rp->lsn == 0xFFFFFFFF) {
        sceCdlFILE file;

        if (!ttCdSearchFile(&file, (char *) rp)) {
            return 0;
        }
        rp->lsn = file.lsn;
    }

    romsecPtr->lsn = rp->lsn;
    romsecPtr->offset = 0;
    romsecPtr->size = rp->size;

    getRomSectors(romsecPtr);
    return 1;
}

/*
================
setRomLsn
================
*/
int setRomLsn(RomFile *rp, int offset, RomSectors *romsecPtr)
{
    if (rp->lsn == 0xFFFFFFFF) {
        sceCdlFILE file;

        if (!ttCdSearchFile(&file, (char *) rp)) {
            return 0;
        }
        rp->lsn = file.lsn;
    }

    romsecPtr->lsn = rp->lsn;
    romsecPtr->offset = rp->romList[offset].offset;
    romsecPtr->size = rp->romList[offset].arcSize;

    getRomSectors(romsecPtr);
    return 1;
}

/*
================
initRomread
================
*/
void initRomread(void)
{
    initRomreadNoWait();
    initRefineSceOpen();
}

/*
================
getdata

The next byte of the packed file.
================
*/
static inline int getdata(CMP3Data *cp)
{
    return *cp->inbuf++;
}

/*
================
putdata

Adds a byte to the unpacked file. Returns 0 when that is full.
================
*/
static inline int putdata(CMP3Data *cp, int put)
{
    cp->outbuf[cp->outsize] = put;
    cp->outsize++;

    if (cp->outsize >= cp->outsizeMax) {
        return 0;
    }
    return 1;
}

/*
================
unfoldCmp

Unpacks a file: a mix of plain bytes and copies of what came before.
================
*/
static void unfoldCmp(void *in, void *out, size_t insize)
{
    int i;
    int j;
    int k;
    int r;
    register int c;
    register unsigned int flags;
    register CMP3Data *cp = &cdata;

    cp->inbuf = (BYTE *) ((int) in + 8);
    cp->insize = insize - 8;
    cp->insizeNow = 0;
    cp->outsize = 0;
    memcpy(&cp->outsizeMax, (void *) ((int) in + 4), 4);

    cp->outbuf = out;

    for (i = 0; i < 4078; i++) {
        cp->text[i] = 0;
    }
    r = 4078;
    flags = 0;
    for (;;) {
        if (((flags >>= 1) & 0x100) == 0) {
            c = getdata(cp);
            flags = c | 0xFF00;
        }
        if (flags & 1) {
            c = getdata(cp);
            if (!putdata(cp, c)) {
                return;
            }
            cp->text[r++] = c;
            r &= 0xFFF;
        } else {
            i = getdata(cp);
            j = getdata(cp);
            i |= (j & 0xF0) << 4;
            j = (j & 0xF) + 2;
            for (k = 0; k <= j; k++) {
                c = cp->text[(i + k) & 0xFFF];
                if (!putdata(cp, c)) {
                    return;
                }
                cp->text[r++] = c;
                r &= 0xFFF;
            }
        }
    }
}

static char CMP_HED_TYPE_NOCM[4] = { 78, 79, 67, 77 };

/*
================
readCmp2

Unpacks a file if it is packed, else copies it.
================
*/
static void *readCmp2(void *in, void *out, size_t insize)
{
    if (!memcmp(in, CMP_HED_TYPE_NOCM, 4)) {
        memcpy(out, (void const *) ((int) in + 4), insize);
        return out;
    }

    unfoldCmp(in, out, insize);

    return out;
}

/*
================
chkSectorsNOCMData

Whether file offset isn't packed and starts with a sector.
================
*/
static int chkSectorsNOCMData(RomFile *rp, unsigned int offset)
{
    if (rp->romList[offset].arcSize == rp->romList[offset].size) {
        if (!(rp->romList[offset].offset & 0x7FF)) {
            return 1;
        }
    }

    return 0;
}

/*
================
initRacFile
================
*/
void initRacFile(RomFile *rp)
{
    int ct;
    RomList *rl;

    rl = rp->romList;
    for (ct = 0; ct < rp->fileNum; ct++) {
        if (rl->address) {
            RomFree(rl->address);
        }
        rl->address = NULL;
        rl++;
    }

    if (rp->address) {
        RomFree(rp->address);
    }
    rp->address = NULL;

    closeRacFile(rp);
}

/*
================
openRacFile

Reads the whole collection into memory.
================
*/
OpenRacFileStatus openRacFile(RomFile *rp)
{
    int error;
    size_t size;
    RomSectors romsec;

    while (sceCdSync(0)) {
    }

    if (rp->address) {
        return O_RAC_OK;
    }

    if (!setRomLsnTop(rp, &romsec)) {
        return O_RAC_ERROR_ETC;
    }

    size = romsec.readSectorSize * 2048;
    rp->address = RomMalloc(size);
    if (!rp->address) {
        return O_RAC_ERROR_MALLOC;
    }

    if (!sceCdRead(romsec.lsnTarget, romsec.readSectorSize, rp->address, &cdRMode)) {
        RomFree(rp->address);
        rp->address = NULL;

        return O_RAC_ERROR_DONOT_READ;
    }

    while (sceCdSync(0)) {
    }
    error = sceCdGetError();
    if (error) {
        RomFree(rp->address);
        rp->address = NULL;

        return O_RAC_ERROR_DONOT_READ;
    }

    return O_RAC_OK;
}

/*
================
getRacFileSize
================
*/
size_t getRacFileSize(RomFile *rp, int offset)
{
    RomSectors romsec;

    if (!chkSectorsNOCMData(rp, offset)) {
        return rp->romList[offset].size;
    }

    romsec.lsn = rp->lsn;
    romsec.offset = rp->romList[offset].offset;
    romsec.size = rp->romList[offset].arcSize;
    getRomSectors(&romsec);

    return romsec.readSectorSize * 2048;
}

/*
================
closeRacFile
================
*/
void closeRacFile(RomFile *rp)
{
    if (!rp->address) {
        return;
    }

    RomFree(rp->address);
    rp->address = NULL;
}

/*
================
readKeepFile

Finds a file in a collection that is in memory.
================
*/
static void *readKeepFile(RomFile *rp, unsigned int offset, size_t *sizePtr)
{
    if (sizePtr) {
        *sizePtr = rp->romList[offset].arcSize;
    }
    return (void *) ((int) rp->address + rp->romList[offset].offset);
}

/*
================
readKeepFileDirect

Reads the sectors of a file from the disc into memory of its own.
================
*/
static void *readKeepFileDirect(RomFile *rp, unsigned int offset, size_t *sizePtr, RomSectors *romsecPtr)
{
    void *buf;
    int error;

    while (sceCdSync(0)) {
    }

    buf = RomMalloc(romsecPtr->readSectorSize * 2048);
    if (!buf) {
        return NULL;
    }

    if (!sceCdRead(romsecPtr->lsnTarget, romsecPtr->readSectorSize, buf, &cdRMode)) {
        RomFree(buf);
        return NULL;
    }

    while (sceCdSync(0)) {
    }
    error = sceCdGetError();
    if (error) {
        RomFree(buf);

        return NULL;
    }

    if (sizePtr) {
        *sizePtr = rp->romList[offset].arcSize;
    }
    return buf;
}

/*
================
readKeepFileDirectSoonNOCM
================
*/
static void *readKeepFileDirectSoonNOCM(RomFile *rp, unsigned int offset, void *buf, size_t *sizePtr,
        RomSectors *romsecPtr)
{
    int error;

    while (sceCdSync(0)) {
    }

    if (!sceCdRead(romsecPtr->lsnTarget, romsecPtr->readSectorSize, buf, &cdRMode)) {
        return NULL;
    }

    while (sceCdSync(0)) {
    }
    error = sceCdGetError();
    if (error) {
        return NULL;
    }

    if (sizePtr) {
        *sizePtr = rp->romList[offset].size;
    }
    return buf;
}

/*
================
freeRacFile
================
*/
void freeRacFile(RomFile *rp, unsigned int offset)
{
    if (rp->romList[offset].address) {
        RomFree(rp->romList[offset].address);
        rp->romList[offset].address = NULL;
    }
}

/*
================
freeAllRacFile
================
*/
void freeAllRacFile(RomFile *rp)
{
    int ct;

    for (ct = 0; ct < rp->fileNum; ct++) {
        freeRacFile(rp, ct);
    }
}

/*
================
readRacFile

Returns the file unpacked in memory of its own; the collection has to be open.
================
*/
void *readRacFile(RomFile *rp, unsigned int offset, size_t *sizePtr)
{
    size_t size;
    void *p;
    void *unpac;

    if (offset >= rp->fileNum) {
        return NULL;
    }

    if (rp->romList[offset].address) {
        if (sizePtr) {
            *sizePtr = rp->romList[offset].size;
        }
        return rp->romList[offset].address;
    }

    if (!rp->address) {
        if (openRacFile(rp)) {
            return NULL;
        }
    }

    unpac = RomMalloc(getRacFileSize(rp, offset));
    if (!unpac) {
        return NULL;
    }

    p = readKeepFile(rp, offset, &size);
    if (!p) {
        RomFree(unpac);
        return NULL;
    }

    if (chkSectorsNOCMData(rp, offset)) {
        memcpy(unpac, p, getRacFileSize(rp, offset));
        rp->romList[offset].address = unpac;
    } else {
        rp->romList[offset].address = readCmp2(p, unpac, size);
    }

    if (sizePtr) {
        *sizePtr = rp->romList[offset].size;
    }
    return rp->romList[offset].address;
}

/*
================
readRacFile2

The same, but unpacks to out.
================
*/
void *readRacFile2(RomFile *rp, unsigned int offset, void *out, size_t *sizePtr)
{
    size_t size;
    void *p;

    if (offset >= rp->fileNum) {
        return NULL;
    }

    if (!rp->address) {
        if (openRacFile(rp)) {
            return NULL;
        }
    }

    p = readKeepFile(rp, offset, &size);
    if (!p) {
        return NULL;
    }
    if (chkSectorsNOCMData(rp, offset)) {
        memcpy(out, p, getRacFileSize(rp, offset));
    } else {
        readCmp2(p, out, size);
    }

    if (sizePtr) {
        *sizePtr = rp->romList[offset].size;
    }
    return out;
}

/*
================
readRacFileDirect

The same as readRacFile for a collection that isn't open: it reads from the disc.
================
*/
void *readRacFileDirect(RomFile *rp, unsigned int offset, size_t *sizePtr)
{
    size_t size;
    char *p;
    void *unpac;
    RomSectors romsec;

    p = NULL;

    if (rp->romList[offset].address) {
        if (sizePtr) {
            *sizePtr = rp->romList[offset].size;
        }
        return rp->romList[offset].address;
    }

    if (!setRomLsn(rp, offset, &romsec)) {
        return NULL;
    }

    if (chkSectorsNOCMData(rp, offset)) {
        p = readKeepFileDirect(rp, offset, &size, &romsec);
        if (!p) {
            return NULL;
        }

        rp->romList[offset].address = p;
    } else {
        unpac = RomMalloc(getRacFileSize(rp, offset));
        if (!unpac) {
            return NULL;
        }

        p = readKeepFileDirect(rp, offset, &size, &romsec);
        if (!p) {
            RomFree(unpac);
            return NULL;
        }

        rp->romList[offset].address = readCmp2(p + romsec.subOffset, unpac, size);

        RomFree(p);
    }
    if (sizePtr) {
        *sizePtr = rp->romList[offset].size;
    }
    return rp->romList[offset].address;
}

/*
================
readRacFile2Direct
================
*/
void *readRacFile2Direct(RomFile *rp, unsigned int offset, void *out, size_t *sizePtr)
{
    size_t size;
    char *p;
    RomSectors romsec;

    if (!setRomLsn(rp, offset, &romsec)) {
        return NULL;
    }

    if (chkSectorsNOCMData(rp, offset)) {
        if (!readKeepFileDirectSoonNOCM(rp, offset, out, &size, &romsec)) {
            return NULL;
        }
    } else {
        p = readKeepFileDirect(rp, offset, &size, &romsec);
        if (!p) {
            return NULL;
        }

        if (!readCmp2(p + romsec.subOffset, out, size)) {
            RomFree(p);
            return NULL;
        }
        RomFree(p);
    }

    if (sizePtr) {
        *sizePtr = rp->romList[offset].size;
    }
    return out;
}

/*
================
getRacFileAddress
================
*/
void *getRacFileAddress(RomFile *rp, unsigned int offset, size_t *sizePtr)
{
    if (rp->romList[offset].address) {
        if (sizePtr) {
            *sizePtr = rp->romList[offset].size;
        }
        return rp->romList[offset].address;
    }

    return NULL;
}

/*
================
fastRacSeek
================
*/
int fastRacSeek(RomFile *rp, int offset)
{
    RomSectors romsec;

    if (offset == -1) {
        if (!setRomLsnTop(rp, &romsec)) {
            return 0;
        }
    } else if (!setRomLsn(rp, offset, &romsec)) {
        return 0;
    }

    sceCdSeek(romsec.lsnTarget);
    return 1;
}

/*
================
idleFileAccess
================
*/
static int idleFileAccess(FileAccessSys *dp)
{
    dp->information |= 1;
    dp->information &= ~0x10;

    dp->readCounter += dp->aboutOpenLastInter;
    dp->aboutOpenLastInter = 0;
    dp->aboutOpenResetInter = 0;

    SignalSema(dp->resourceSema);

    return 0;
}

/*
================
racOpenFileAccess
================
*/
static int racOpenFileAccess(FileAccessSys *dp)
{
    int r;

    r = openRacFile(dp->rp);

    if (r) {
        switch (r) {
        case 1:
        case 4:
        default:
            dp->information |= 2;

            if (dp->request & 1) {
                dp->information |= 0x10;

                return 1;
            }
            dp->func = idleFileAccess;
            return 1;
        case 2:
            dp->information |= 0x20;

            if (dp->request & 1) {
                dp->information |= 0x10;
                return 1;
            }
            dp->func = idleFileAccess;
            return 1;
        case 3:
            if (dp->request & 1) {
                dp->information |= 0x10;

                return 1;
            }
            dp->information |= 2;
            dp->func = idleFileAccess;
            return 1;
        }
    } else {
        dp->information &= ~0x62;

        dp->information |= 8;
    }

    dp->func = idleFileAccess;
    return 1;
}

/*
================
readRacFileAccess
================
*/
static int readRacFileAccess(FileAccessSys *dp)
{
    int offset;
    void **addressHdl;
    void *p;

    offset = dp->param;

    addressHdl = dp->outPtr;

    p = readRacFile(dp->rp, offset, NULL);
    if (!p) {
        dp->information |= 0x40;

        if (dp->request & 1) {
            dp->information |= 0x10;
            return 1;
        }
    } else {
        dp->information &= ~0x62;
        dp->information |= 0x80;

        dp->readCounter++;
    }
    *(int *) dp->outPtr = (int) p;
    dp->func = idleFileAccess;
    return 1;
}

/*
================
readRac2FileAccess
================
*/
static int readRac2FileAccess(FileAccessSys *dp)
{
    int offset;
    void *addressPtr;

    offset = dp->param;

    addressPtr = dp->outPtr;

    if (!readRacFile2(dp->rp, offset, addressPtr, NULL)) {
        dp->information |= 0x40;

        if (dp->request & 1) {
            dp->information |= 0x10;
            return 1;
        }
    } else {
        dp->information &= ~0x62;

        dp->information |= 0x80;

        dp->readCounter++;
    }
    dp->func = idleFileAccess;
    return 1;
}

/*
================
readAllRac2FileAccess
================
*/
static int readAllRac2FileAccess(FileAccessSys *dp)
{
    int offset;
    void *addressPtr;

    offset = dp->offset;

    if (offset == dp->rp->fileNum) {
        dp->information |= 0x80;
        dp->func = idleFileAccess;
        return 1;
    }

    addressPtr = ((void **) dp->outPtr)[dp->offset];

    if (!readRacFile2(dp->rp, offset, addressPtr, NULL)) {
        dp->information |= 0x40;

        if (dp->request & 1) {
            dp->information |= 0x10;
            return 1;
        }
    } else {
        dp->offset++;

        dp->information &= ~0x62;

        dp->readCounter++;
    }

    return 1;
}

/*
================
readRacDirectFileAccess
================
*/
static int readRacDirectFileAccess(FileAccessSys *dp)
{
    int offset;
    void **addressHdl;
    void *p;

    offset = dp->param;

    addressHdl = dp->outPtr;

    p = readRacFileDirect(dp->rp, offset, NULL);
    if (!p) {
        dp->information |= 0x40;

        if (dp->request & 1) {
            dp->information |= 0x10;
            return 1;
        }
    } else {
        dp->information &= ~0x62;

        dp->information |= 0x80;

        dp->readCounter++;
    }
    *(int *) dp->outPtr = (int) p;
    dp->func = idleFileAccess;
    return 1;
}

/*
================
readRac2DirectFileAccess
================
*/
static int readRac2DirectFileAccess(FileAccessSys *dp)
{
    int offset;
    void **addressPtr;

    offset = dp->param;

    addressPtr = dp->outPtr;

    if (!readRacFile2Direct(dp->rp, offset, addressPtr, NULL)) {
        dp->information |= 0x40;

        if (dp->request & 1) {
            dp->information |= 0x10;
            return 1;
        }
    } else {
        dp->information &= ~0x62;

        dp->information |= 0x80;

        dp->readCounter++;
    }
    dp->func = idleFileAccess;
    return 1;
}

/*
================
readAllRac2DirectFileAccess
================
*/
static int readAllRac2DirectFileAccess(FileAccessSys *dp)
{
    int offset;
    void **addressPtr;

    offset = dp->offset;

    if (offset == dp->rp->fileNum) {
        dp->information |= 0x80;
        dp->func = idleFileAccess;
        return 1;
    }

    addressPtr = ((void ***) dp->outPtr)[dp->offset];

    if (!readRacFile2Direct(dp->rp, offset, addressPtr, NULL)) {
        dp->information |= 0x40;

        if (dp->request & 1) {
            dp->information |= 0x10;
            return 1;
        }
    } else {
        dp->information &= ~0x62;
        dp->offset++;

        dp->readCounter++;
    }

    return 1;
}

/*
================
readRacFileNoWait

The functions with NoWait give the work to the thread. They return 0 when it is busy.
================
*/
int readRacFileNoWait(RomFile *rp, int offset, void **outPtr, u_int request)
{
    FileAccessSys *dp;

    dp = &fSys;

    if (PollSema(dp->resourceSema) != dp->resourceSema) {
        return 0;
    }

    dp->rp = rp;

    dp->request = request;

    dp->outPtr = outPtr;
    dp->param = offset;

    addRomreadProccessNoWait(dp, readRacFileAccess);

    return 1;
}

/*
================
readRacFileDirectNoWait
================
*/
int readRacFileDirectNoWait(RomFile *rp, int offset, void **outPtr, u_int request)
{
    FileAccessSys *dp;

    dp = &fSys;

    if (PollSema(dp->resourceSema) != dp->resourceSema) {
        return 0;
    }

    dp->rp = rp;

    dp->request = request;

    dp->outPtr = outPtr;
    dp->param = offset;

    addRomreadProccessNoWait(dp, readRacDirectFileAccess);

    return 1;
}

/*
================
readRacFile2NoWait
================
*/
int readRacFile2NoWait(RomFile *rp, int offset, void *out, u_int request)
{
    FileAccessSys *dp;

    dp = &fSys;

    if (PollSema(dp->resourceSema) != dp->resourceSema) {
        return 0;
    }

    dp->rp = rp;

    dp->request = request;

    dp->outPtr = out;
    dp->param = offset;

    addRomreadProccessNoWait(dp, readRac2FileAccess);

    return 1;
}

/*
================
readAllRacFile2NoWait
================
*/
int readAllRacFile2NoWait(RomFile *rp, void **out, u_int request)
{
    FileAccessSys *dp;

    dp = &fSys;

    if (PollSema(dp->resourceSema) != dp->resourceSema) {
        return 0;
    }

    dp->rp = rp;

    dp->request = request;

    dp->outPtr = out;

    dp->offset = 0;

    addRomreadProccessNoWait(dp, readAllRac2FileAccess);

    return 1;
}

/*
================
readRacFile2DirectNoWait
================
*/
int readRacFile2DirectNoWait(RomFile *rp, int offset, void *out, u_int request)
{
    FileAccessSys *dp;

    dp = &fSys;

    if (PollSema(dp->resourceSema) != dp->resourceSema) {
        return 0;
    }

    dp->rp = rp;

    dp->request = request;

    dp->outPtr = out;
    dp->param = offset;

    addRomreadProccessNoWait(dp, readRac2DirectFileAccess);

    return 1;
}

/*
================
readAllRacFile2DirectNoWait
================
*/
int readAllRacFile2DirectNoWait(RomFile *rp, void **out, u_int request)
{
    FileAccessSys *dp;

    dp = &fSys;

    if (PollSema(dp->resourceSema) != dp->resourceSema) {
        return 0;
    }

    dp->rp = rp;

    dp->request = request;

    dp->outPtr = out;

    dp->offset = 0;

    addRomreadProccessNoWait(dp, readAllRac2DirectFileAccess);

    return 1;
}

/*
================
addRomreadProccessNoWait

Wakes the thread for func.
================
*/
static void addRomreadProccessNoWait(FileAccessSys *dp, int (*func)())
{
    dp->func = func;
    dp->information = 0;

    SignalSema(dp->romreadSema);
}

/*
================
openRacFileNoWait
================
*/
OpenRacFileStatus openRacFileNoWait(RomFile *rp, u_int request)
{
    FileAccessSys *dp;

    dp = &fSys;

    if (PollSema(dp->resourceSema) != dp->resourceSema) {
        return O_RAC_OK;
    }

    dp->rp = rp;

    dp->request = request;

    addRomreadProccessNoWait(dp, racOpenFileAccess);

    dp->aboutOpenLastInter = rp->size / 20000;
    dp->aboutOpenResetInter = dp->aboutOpenLastInter;

    return O_RAC_ERROR_DONOT_OPEN;
}

/*
================
initRomreadNoWait
================
*/
static void initRomreadNoWait(void)
{
    FileAccessSys *dp;
    struct SemaParam sema;

    dp = &fSys;

    dp->func = idleFileAccess;

    dp->rp = NULL;

    dp->information = 1;

    sema.initCount = 0;
    sema.maxCount = 1;
    dp->romreadSema = CreateSema(&sema);

    sema.initCount = 1;
    sema.maxCount = 1;
    dp->resourceSema = CreateSema(&sema);

    goCmpThread(dp);
}

/*
================
chkNoWaitFileAccess

The state of the thread's work, as bits. 0x80: done.
================
*/
u_int chkNoWaitFileAccess(void)
{
    FileAccessSys *dp;
    int rInfo;
    struct SemaParam sema;

    dp = &fSys;

    rInfo = dp->information;
    ReferSemaStatus(dp->resourceSema, &sema);

    if (sema.currentCount == 0) {
        if (!(rInfo & 0x10)) {
            rInfo &= ~0x8D;
        }
    }

    return rInfo;
}

/*
================
goCmpThread

Starts the thread at a low priority.
================
*/
static int goCmpThread(FileAccessSys *dp)
{
    CmpThreadData *tp;
    struct ThreadParam cmpThreadParam;
    struct ThreadParam test;

    tp = &dp->thread;

    cmpThreadParam.entry = cmpThreadMain;
    cmpThreadParam.stack = &dp->stack;
    cmpThreadParam.stackSize = 0x8000;

    cmpThreadParam.initPriority = 1;
    cmpThreadParam.gpReg = &_gp;
    cmpThreadParam.option = 0;
    tp->ID = CreateThread(&cmpThreadParam);
    if (tp->ID <= 0) {
        return tp->ID;
    }

    ReferThreadStatus(GetThreadId(), &test);

    ChangeThreadPriority(GetThreadId(), 0);

    return StartThread(tp->ID, dp);
}

/*
================
initAboutCounterFileAccess
================
*/
void initAboutCounterFileAccess(void)
{
    FileAccessSys *dp;

    dp = &fSys;

    dp->readCounter = 0;
    dp->aboutOpenLastInter = 0;
    dp->aboutOpenResetInter = 0;
}

/*
================
getAboutCounterFileAccess
================
*/
u_int getAboutCounterFileAccess(void)
{
    FileAccessSys *dp;

    dp = &fSys;

    if (dp->aboutOpenLastInter > 0) {
        if (dp->information & 0x10) {
            dp->readCounter -= dp->aboutOpenResetInter - dp->aboutOpenLastInter;

            dp->aboutOpenLastInter = dp->aboutOpenResetInter;
        } else {
            dp->readCounter++;
            dp->aboutOpenLastInter--;
        }
    }

    return dp->readCounter;
}

/*
================
cmpThreadMain

Waits for work and does it, for ever.
================
*/
static void cmpThreadMain(void *p)
{
    FileAccessSys *dp;

    dp = p;

    RotateThreadReadyQueue(0);
    while (1) {
        WaitSema(dp->romreadSema);

        dp->information = 0;

        while (dp->func(dp)) {
        }
    }
}

/*
================
initRefineSceOpen
================
*/
static void initRefineSceOpen(void)
{
    struct SemaParam sema;

    sema.initCount = 1;
    sema.maxCount = 1;
    chkSceOpenSema = CreateSema(&sema);
}

/*
================
refineSceClose
================
*/
int refineSceClose(int fd)
{
    int r;

    if (PollSema(chkSceOpenSema) != chkSceOpenSema) {
        return -1;
    }
    r = sceClose(fd);
    SignalSema(chkSceOpenSema);
    return r;
}

/*
================
refineSceLseek
================
*/
int refineSceLseek(int fd, int offset, int where)
{
    int r;

    if (PollSema(chkSceOpenSema) != chkSceOpenSema) {
        return -1;
    }
    r = sceLseek(fd, offset, where);
    SignalSema(chkSceOpenSema);
    return r;
}

/*
================
refineSceOpen

The functions with refineSce return -1 while another of them runs in the other thread.
================
*/
int refineSceOpen(char *finename, int mode)
{
    int r;

    if (PollSema(chkSceOpenSema) != chkSceOpenSema) {
        return -1;
    }
    r = sceOpen(finename, mode);
    SignalSema(chkSceOpenSema);
    return r;
}

/*
================
refineSceRead
================
*/
int refineSceRead(int fd, void *buffer, int size)
{
    int r;

    if (PollSema(chkSceOpenSema) != chkSceOpenSema) {
        return -1;
    }
    r = sceRead(fd, buffer, size);
    SignalSema(chkSceOpenSema);
    return r;
}

/*
================
refineSceWrite
================
*/
int refineSceWrite(int fd, void *buffer, int size)
{
    int r;

    if (PollSema(chkSceOpenSema) != chkSceOpenSema) {
        return -1;
    }
    r = sceWrite(fd, buffer, size);
    SignalSema(chkSceOpenSema);
    return r;
}

int chkSceOpenSema;
