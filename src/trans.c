// trans.c -- loads the files of a collection from the disc, and sends their textures

#include "common.h"

void (*transDelayFunc)() = NULL;
static const int psmtbl[] = { 2, 1, 0, 20, 19 };

/*
================
initRomCtrl
================
*/
int initRomCtrl(RomFile *rf, RomCtrl **rc)
{
    return initRomCtrl0(rc, rf->fileNum);
}

/*
================
initRomCtrl0

Makes the table of what is loaded, with num entries. Returns 1 when there is no memory.
================
*/
int initRomCtrl0(RomCtrl **rc, int num)
{
    int i;
    RomCtrl *tmpRc;

    if ((*rc = ttMalloc(num * 16)) == NULL) {
        return 1;
    }
    tmpRc = *rc;

    for (i = 0; i < num; i++, tmpRc++) {
        tmpRc->w = NULL;
        tmpRc->param[0] = tmpRc->param[1] = tmpRc->param[2] = 0;
    }

    return 0;
}

/*
================
freeRomCtrl
================
*/
void freeRomCtrl(RomFile *rf, RomCtrl **rc)
{
    int _ra;
    int *ra = &_ra;

    SAVE_RA(ra);

    freeRomCtrl0(rf, rc, rf->fileNum);
}

/*
================
freeRomCtrl0
================
*/
void freeRomCtrl0(RomFile *rf, RomCtrl **rc, int num)
{
    int i;
    RomCtrl *tmpRc;
    int _ra;
    int *ra;

    ra = &_ra;

    SAVE_RA(ra);

    tmpRc = *rc;

    for (i = 0; i < num; i++, tmpRc++) {
        if (tmpRc->w) {
            ttFree(tmpRc->w);
        }
    }
    ttFree(*rc);

    freeAllRacFile(rf);
}

/*
================
loadRomFile

Loads all files of a collection.
================
*/
int loadRomFile(RomFile *rf, unsigned int *baseP, RomCtrl *rc)
{
    int i;
    int num;
    int result;

    initRacFile(rf);

    num = rf->fileNum;

    for (i = 0; num-- > 0; i++, rc++) {
        result = loadRomFile0(rf, i, baseP, rc);
        if (result) {
            closeRacFile(rf);
            return 1;
        }
    }

    closeRacFile(rf);
    return 0;
}

/*
================
loadRomFile1
================
*/
int loadRomFile1(RomFile *rf, int id, unsigned int *baseP, RomCtrl *rc)
{
    int result;

    initRacFile(rf);

    result = loadRomFile0(rf, id, baseP, rc);

    closeRacFile(rf);
    return result;
}

/*
================
loadRomFile0

Loads file id of the collection. A TIM2 file goes to the drawing hardware's memory at *baseP. transDelayFunc keeps
the picture going meanwhile.
================
*/
int loadRomFile0(RomFile *rf, int id, unsigned int *baseP, RomCtrl *rc)
{
    RomList *rl = &rf->romList[id];

    switch (rl->id) {
    case RType_tm2:
        {
            u_long128 *dataP;
            u_int fa_bit;    // BUG: the first loop reads it before it is set

            while (!readRacFileDirectNoWait(rf, id, (void **) &dataP, 1)) {
                if (transDelayFunc) {
                    transDelayFunc();
                }
                if (ascii_ready && (fa_bit & 0x10)) {
                    transRetryFunc();
                }
                ttDelayTask(1);
            }

            while (!((fa_bit = chkNoWaitFileAccess()) & 0x80)) {
                if (transDelayFunc) {
                    transDelayFunc();
                }
                if (ascii_ready && (fa_bit & 0x10)) {
                    transRetryFunc();
                }
                ttDelayTask(1);
            }

            rc->param[0] = (unsigned int) dataP;

            if (dataP) {
                FlushCache(0);

                rc->param[0] = (unsigned int) dataP;
                if (rc->w) {
                    ttFree(rc->w);
                }
                if ((rc->w = ttMalloc(((TIM2_FILEHEADER *) rc->param[0])->Pictures * 208)) == NULL) {
                    return 1;
                }
                if (baseP) {
                    rc->param[1] = *baseP;
                    loadTim20(dataP, baseP, rc->w);
                }
            }
        }
        break;
    case RType_seq:
    case RType_vh:
    case RType_vb:
    case RType_ico:
        {
            u_int fa_bit;
            u_long128 *dataP;

            while (!readRacFileDirectNoWait(rf, id, (void **) &dataP, 1)) {
                if (transDelayFunc) {
                    transDelayFunc();
                }
                if (ascii_ready && (fa_bit & 0x10)) {
                    transRetryFunc();
                }
                ttDelayTask(1);
            }

            while (!((fa_bit = chkNoWaitFileAccess()) & 0x80)) {
                if (transDelayFunc) {
                    transDelayFunc();
                }
                if (ascii_ready && (fa_bit & 0x10)) {
                    transRetryFunc();
                }
                ttDelayTask(1);
            }

            rc->param[0] = (unsigned int) dataP;
            rc->w = NULL;
        } break;
    default:
        printf("illegal ROM ID: %d\n", rl->id);
        break;
    }

    return 0;
}

/*
================
loadTim2
================
*/
int loadTim2(char *fileName, unsigned int *baseP, ttTIM2_INFO **info)
{
    unsigned int clutP;    // unused in the original as well
    int tim_q;
    u_long128 *dataP;

    dataP = ttReadFile(fileName);    // RULE-EXCEPTION: R25, the original calls ttReadFile without its second argument
    tim_q = ((TIM2_FILEHEADER *) dataP)->Pictures;
    *info = ttMalloc(tim_q * 208);
    loadTim20(dataP, baseP, *info);
    ttFree(dataP);

    return tim_q;
}

/*
================
loadTim2Kept

The same as loadTim2, but the file stays in memory: its address is the result.
================
*/
unsigned int loadTim2Kept(char *fileName, unsigned int *baseP, ttTIM2_INFO **info)
{
    unsigned int clutP;    // unused in the original as well
    int tim_q;
    u_long128 *dataP;

    dataP = ttReadFile(fileName);    // RULE-EXCEPTION: R25, the original calls ttReadFile without its second argument
    tim_q = ((TIM2_FILEHEADER *) dataP)->Pictures;
    *info = ttMalloc(tim_q * 208);
    loadTim20(dataP, baseP, *info);

    return (unsigned int) dataP;
}

/*
================
loadTim20
================
*/
void loadTim20(u_long128 *dataP, unsigned int *baseP, ttTIM2_INFO *info)
{
    unsigned int clutP;
    int i;    // unused in the original as well
    int tim_q;
    TIM2_PICTUREHEADER *ph;
    int psm;
    int bs;

    ph = Tim2GetPictureHeader(dataP, 0);
    psm = psmtbl[ph->ImageType - 1];
    clutP = *baseP + (bs = Tim2CalcBufSize(psm, ph->ImageWidth, ph->ImageHeight));

    tim_q = ttSendTIM2S(dataP, baseP, &clutP, info);

    *baseP = clutP;
}

/*
================
freeRomFile
================
*/
int freeRomFile(RomFile *rf)
{
    int i;
    int num;

    num = rf->fileNum;

    for (i = 0; num-- > 0; i++) {
        freeRacFile(rf, i);
    }
}

/*
================
transRetryFunc

Empty in the release.
================
*/
void transRetryFunc(void)
{
}
