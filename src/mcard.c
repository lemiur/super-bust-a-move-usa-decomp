// mcard.c -- the memory card: a layer above Sony's library. A job runs in steps, and ttMCardSync goes from one to the next

#include "common.h"

static int ttMCardChkCardDataCallBack(TTMCardSys *mp);
static int ttMCardUnFormatCallBack(TTMCardSys *mp);
static int ttMCardFormatCallBack(TTMCardSys *mp);
static int ttMCardMkdirCallBack(TTMCardSys *mp);
static int ttMCardGetDirCallBack(TTMCardSys *mp);
static int ttMCardCFOpenCallBack(TTMCardSys *mp);
static int ttMCardCFWriteCallBack(TTMCardSys *mp);
static int ttMCardCFCloseCallBack(TTMCardSys *mp);
static int ttMCardRFGetDirCallBack(TTMCardSys *mp);
static int ttMCardRFOpenCallBack(TTMCardSys *mp);
static int ttMCardRFReadCallBack(TTMCardSys *mp);
static int ttMCardRFCloseCallBack(TTMCardSys *mp);
static int ttMCardSumWFGetDirCallBack(TTMCardSys *mp);
static int ttMCardSumWFOpenCreateCallBack(TTMCardSys *mp);
static int ttMCardSumWFWriteCallBack(TTMCardSys *mp);
static int ttMCardSumWFCloseCallBack(TTMCardSys *mp);
static int ttMCardSumWFErrorCloseCallBack(TTMCardSys *mp);
static int ttMCardSumWFOpenRewriteCallBack(TTMCardSys *mp);
static int ttMCardSumWFReadRewriteCallBack(TTMCardSys *mp);
static int ttMCardSumWRSeekRewriteCallBack(TTMCardSys *mp);
static int ttMCardSumWFDataWriteRewriteCallBack(TTMCardSys *mp);
static int ttMCardSumWRIDSeekRewriteCallBack(TTMCardSys *mp);
static int ttMCardSumWFIDWriteRewriteCallBack(TTMCardSys *mp);
static int ttMCardSumRFGetDirCallBack(TTMCardSys *mp);
static int ttMCardSumRFOpenCallBack(TTMCardSys *mp);
static int ttMCardSumRFReadCallBack(TTMCardSys *mp);
static int ttMCardSumRFCloseCallBack(TTMCardSys *mp);
static int ttMCardMDGetDirCallBack(TTMCardSys *mp);
static int ttMCardMDMkdirCallBack(TTMCardSys *mp);
static int ttMCardMDOpenCallBack(TTMCardSys *mp);
static int ttMCardMDWriteCallBack(TTMCardSys *mp);
static int ttMCardMDCloseCallBack(TTMCardSys *mp);

static TTMCardSys msys;
static int chkCardType;
static int chkCardFree;
static int chkCardPort;
static int chkCardSlot;
static int chkCardFormat;

/*
================
chkPortSlot

Returns 1 when there is such a slot. func is the function that asks, for the message.
================
*/
static int chkPortSlot(int port, int slot, char *func)
{
    int n;

    if (port >= 2) {
        printf("error port Number [%d] func \"%s\"\n", port, func);
        return 0;
    }
    if (slot >= 4) {
        printf("error slot Number [%d] func \"%s\"\n", slot, func);
        return 0;
    }

    n = scePadGetSlotMax(port);
    if (slot >= n) {
        return 0;
    }

    return 1;
}

/*
================
initMCardHeap

Empties the list of what a job allocated.
================
*/
void initMCardHeap(void)
{
    TTMCardSys *mp = &msys;

    mp->tmpBuf = NULL;
    mp->sumFileData = NULL;
}

/*
================
freeMCardHeap

Frees what a job allocated.
================
*/
void freeMCardHeap(void)
{
    TTMCardSys *mp = &msys;

    if (mp->tmpBuf) {
        free(mp->tmpBuf);
        mp->tmpBuf = NULL;
    }
    if (mp->sumFileData) {
        free(mp->sumFileData);
        mp->sumFileData = NULL;
    }
}

/*
================
setErrorTypeMcOpen
================
*/
static void setErrorTypeMcOpen(TTMCardSys *mp)
{
    switch (mp->McResultParam) {
    case -2:
        printf("未フォーマットカードにファイルを作ろうとしました\n");

        mp->errorType = TTMC_ERROR_UNFORMAT;
        break;
    case -3:
        printf("ファイルを作るための空き容量が足りません\n");

        mp->errorType = TTMC_ERROR_SIZEOVER;
        break;
    case -4:
        printf("ファイル名が不正です\n");

        mp->errorType = TTMC_ERROR_BUTNAME;
        break;
    case -5:
        printf("既に開かれている等エラーです\n");

        mp->errorType = TTMC_ERROR_REOPEN;
        break;
    case -7:
        printf("同時に開けるファイル数を越えているので開けません\n");

        mp->errorType = TTMC_ERROR_OPENOVER;
        break;
    default:
        printf("メモリーカードが見付かりません(抜かれた可能性があります)[%d]\n", mp->McResultParam);

        mp->errorType = TTMC_ERROR_NOTFIND;
        break;
    }
}

/*
================
setErrorTypeMcWrite
================
*/
static void setErrorTypeMcWrite(TTMCardSys *mp)
{
    switch (mp->McResultParam) {
    case -2:
        printf("未フォーマットカードに書き込もうとしました\n");

        mp->errorType = TTMC_ERROR_UNFORMAT;
        break;
    case -3:
        printf("書き込むだけの空き容量が足りません\n");

        mp->errorType = TTMC_ERROR_SIZEOVER;
        break;
    case -4:
        printf("オープンされていないファイルハンドラです\n");

        mp->errorType = TTMC_ERROR_BUTFD;
        break;
    case -5:
        printf("書き込みモードファイルでありません\n");

        mp->errorType = TTMC_ERROR_NOTWRITEMODE;
        break;
    default:
        printf("メモリーカードが見付かりません(抜かれた可能性があります)[%d]\n", mp->McResultParam);

        mp->errorType = TTMC_ERROR_NOTFIND;
        break;
    }
}

/*
================
setErrorTypeMcRead
================
*/
static void setErrorTypeMcRead(TTMCardSys *mp)
{
    switch (mp->McResultParam) {
    case -2:
        printf("未フォーマットカードに書き込もうとしました\n");

        mp->errorType = TTMC_ERROR_UNFORMAT;
        break;
    case -3:
        printf("ファイルが壊れていて読み込めませんでした\n");

        mp->errorType = TTMC_ERROR_BUT_FILE;
        break;
    case -4:
        printf("オープンされていないファイルハンドラです\n");

        mp->errorType = TTMC_ERROR_BUTFD;
        break;
    case -5:
        printf("読みだしモードファイルでありません\n");

        mp->errorType = TTMC_ERROR_NOTREADMODE;
        break;
    default:
        printf("メモリーカードが見付かりません(抜かれた可能性があります)[%d]\n", mp->McResultParam);

        mp->errorType = TTMC_ERROR_NOTFIND;
        break;
    }
}

/*
================
setErrorTypeMcSeek
================
*/
static void setErrorTypeMcSeek(TTMCardSys *mp)
{
    switch (mp->McResultParam) {
    case -2:
        printf("未フォーマットカードでseekしました\n");

        mp->errorType = TTMC_ERROR_UNFORMAT;
        break;
    case -4:
        printf("オープンしていないファイルハンドラをシークしようとした\n");

        mp->errorType = TTMC_ERROR_BUTNAME;
        break;
    default:
        printf("メモリーカードが見付かりません(抜かれた可能性があります)[%d]\n", mp->McResultParam);

        mp->errorType = TTMC_ERROR_NOTFIND;
        break;
    }
}

/*
================
setErrorTypeMcGetDir
================
*/
static void setErrorTypeMcGetDir(TTMCardSys *mp)
{
    switch (mp->McResultParam) {
    case -2:
        printf("未フォーマットカードでした\n");

        mp->errorType = TTMC_ERROR_UNFORMAT;
        break;
    case -4:
        printf("存在しないパスが指定されました\n");

        mp->errorType = TTMC_ERROR_NOTPATH;
        break;
    default:
        printf("メモリーカードが見付かりません(抜かれた可能性があります)[%d]\n", mp->McResultParam);

        mp->errorType = TTMC_ERROR_NOTFIND;
        break;
    }
}

/*
================
setErrorTypeMcClose
================
*/
static void setErrorTypeMcClose(TTMCardSys *mp)
{
    switch (mp->McResultParam) {
    case -2:
        printf("未フォーマットカードのファイルを閉じようとしました\n");

        mp->errorType = TTMC_ERROR_UNFORMAT;
        break;
    case -4:
        printf("オープンされていないファイルでした\n");

        mp->errorType = TTMC_ERROR_BUTFD;
        break;
    default:
        printf("メモリーカードが見付かりません(抜かれた可能性があります)[%d]\n", mp->McResultParam);

        mp->errorType = TTMC_ERROR_NOTFIND;
        break;
    }
}

/*
================
setErrorTypeMcMkdir
================
*/
static void setErrorTypeMcMkdir(TTMCardSys *mp)
{
    switch (mp->McResultParam) {
    case -2:
        printf("アンフォーマットカードカードにディレクトリを作ろうとした\n");

        mp->errorType = TTMC_ERROR_UNFORMAT;
        break;
    case -3:
        printf("ディレクトリを作る容量ぶそく\n");

        mp->errorType = TTMC_ERROR_SIZEOVER;
        break;
    case -4:
        printf("同名のエントリが既に存在しているか、絶対パス指定で途中のパスが存在しませんでした\n");

        mp->errorType = TTMC_ERROR_NOTMAKE;
        break;
    default:
        printf("メモリーカードが見付かりません(抜かれた可能性があります)[%d]\n", mp->McResultParam);

        mp->errorType = TTMC_ERROR_NOTFIND;
        break;
    }
}

/*
================
ttMCardInit
================
*/
int ttMCardInit(int mtap)
{
    int r;
    int ct;
    TTMCardSys *mp;

    mp = &msys;

    r = sceMcInit();
    if (r) {
        switch (r) {
        case -120:
            printf("mcserv.irx のバージョンが古い\n");
            exit(0);
        case -121:
            printf("mcman.irx のバージョンが古い\n");
            exit(0);
        }
    }

    mp->mtap = mtap;

    mp->slotNum[0] = mtap & 1 ? 4 : 1;
    mp->slotNum[1] = mtap & 0x10 ? 4 : 1;

    for (ct = 0; ct < mp->slotNum[0]; ct++) {
        initCardDataMCard(&mp->cardData[0][ct]);
    }
    for (ct = 0; ct < mp->slotNum[1]; ct++) {
        initCardDataMCard(&mp->cardData[1][ct]);
    }

    initMCardHeap();

    return 0;
}

/*
================
initCardDataMCard
================
*/
void initCardDataMCard(TTMCardCardData *dp)
{
    dp->type = 0;
    dp->free = 0;
    dp->format = 0;
}

/*
================
ttMCardErrorType

What went wrong in the last job.
================
*/
int ttMCardErrorType(void)
{
    TTMCardSys *mp = &msys;

    return mp->errorType;
}

/*
================
ttMCardChkCardData
================
*/
int ttMCardChkCardData(int port, int slot)
{
    TTMCardSys *mp = &msys;
    TTMCardCardData *dp = &mp->cardData[port][slot];
    int r;

    if (!chkPortSlot(port, slot, "ttMCardUnFormat")) {
        return 0;
    }

    chkCardPort = port;
    chkCardSlot = slot;

    r = sceMcGetInfo(chkCardPort, chkCardSlot, &chkCardType, &chkCardFree, &chkCardFormat);
    if (r) {
        if (r > 0) {
            printf("%d func exec\n", r);
        } else {
            printf("error sceMcGetInfo %d\n", r);
        }

        return 0;
    }

    mp->callBackSync = ttMCardChkCardDataCallBack;

    dp->type = -1;
    dp->free = -1;
    dp->format = -1;

    return 1;
}

/*
================
ttMCardChkCardDataCallBack
================
*/
static int ttMCardChkCardDataCallBack(TTMCardSys *mp)
{
    TTMCardCardData *dp = &mp->cardData[chkCardPort][chkCardSlot];
    int r;

    if (dp->type == chkCardType && dp->free == chkCardFree && dp->format == chkCardFormat) {
        return 1;
    }

    dp->type = chkCardType;
    dp->free = chkCardFree;
    dp->format = chkCardFormat;

    r = sceMcGetInfo(chkCardPort, chkCardSlot, &chkCardType, &chkCardFree, &chkCardFormat);
    if (r) {
        if (r > 0) {
            printf("%d func exec\n", r);
        } else {
            printf("error sceMcGetInfo %d\n", r);
        }

        return 2;
    }

    mp->callBackSync = ttMCardChkCardDataCallBack;

    return 0;
}

/*
================
ttMCardSync

Calls the next step when Sony's library has finished one. Returns 0 while the job runs.
================
*/
int ttMCardSync(void)
{
    TTMCardSys *mp = &msys;
    int r;

    r = sceMcSync(1, NULL, &mp->McResultParam);

    if (r == 1) {
        if (mp->callBackSync) {
            r = mp->callBackSync(mp);
            if (r) {
                freeMCardHeap();
            }
            return r;
        }
        printf("no call back\n");

        freeMCardHeap();

        return 1;
    } else if (r == -1) {
        printf("関数登録無しで,非同期関数の終了を待っています\n");
    }

    return 0;
}

/*
================
ttMCardGetResultParam
================
*/
int ttMCardGetResultParam(void)
{
    TTMCardSys *mp = &msys;

    return mp->McResultParam;
}

/*
================
ttMCardGetCardData
================
*/
TTMCardCardData *ttMCardGetCardData(int port, int slot)
{
    TTMCardSys *mp = &msys;

    return &mp->cardData[port][slot];
}

/*
================
ttMCardUnFormat
================
*/
int ttMCardUnFormat(int port, int slot)
{
    TTMCardSys *mp = &msys;
    int r;

    if (!chkPortSlot(port, slot, "ttMCardUnFormat")) {
        return 0;
    }

    r = sceMcUnformat(port, slot);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error sceMcUnformat %d\n", r);
        }

        return 0;
    }

    mp->callBackSync = ttMCardUnFormatCallBack;

    return 1;
}

/*
================
ttMCardUnFormatCallBack
================
*/
static int ttMCardUnFormatCallBack(TTMCardSys *mp)
{
    if (mp->McResultParam < 0) {
        printf("アンフォーマットできませんでした\n");

        mp->errorType = TTMC_ERROR_DONOT_UNFORMAT;

        return 2;
    }

    return 1;
}

/*
================
ttMCardFormat
================
*/
int ttMCardFormat(int port, int slot)
{
    TTMCardSys *mp = &msys;
    int r;

    if (port >= 2) {
        printf("error prot Number [%d]\n", port);
        return 0;
    }
    if (slot >= 4) {
        printf("error slot Number [%d]\n", slot);
        return 0;
    }

    r = sceMcFormat(port, slot);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error sceMcFormat %d\n", r);
        }

        return 0;
    }

    chkCardPort = port;
    chkCardSlot = slot;

    mp->callBackSync = ttMCardFormatCallBack;

    return 1;
}

/*
================
ttMCardFormatCallBack
================
*/
static int ttMCardFormatCallBack(TTMCardSys *mp)
{
    TTMCardCardData *card;

    if (mp->McResultParam < 0) {
        printf("フォーマットできませんでした\n");

        mp->errorType = TTMC_ERROR_DONOT_FORMAT;

        return 2;
    }

    card = &mp->cardData[chkCardPort][chkCardSlot];

    card->free = card->type == 2 ? 8000 : 15;
    card->format = 1;

    return 1;
}

/*
================
ttMCardMkdir
================
*/
int ttMCardMkdir(int port, int slot, char *dirName)
{
    TTMCardSys *mp = &msys;
    int r;

    if (!chkPortSlot(port, slot, "ttMCardMkDir")) {
        return 0;
    }

    r = sceMcMkdir(port, slot, dirName);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error sceMcUnformat %d\n", r);
        }

        return 0;
    }

    mp->callBackSync = ttMCardMkdirCallBack;

    return 1;
}

/*
================
ttMCardMkdirCallBack
================
*/
static int ttMCardMkdirCallBack(TTMCardSys *mp)
{
    if (mp->McResultParam < 0) {
        setErrorTypeMcMkdir(mp);

        return 2;
    }

    return 1;
}

/*
================
ttMCardGetDir
================
*/
int ttMCardGetDir(int port, int slot, char *dirName, sceMcTblGetDir *getDirTbl, int flg, int max)
{
    TTMCardSys *mp = &msys;
    int r;

    if (!chkPortSlot(port, slot, "ttMCardGetDir")) {
        return 0;
    }

    r = sceMcGetDir(port, slot, dirName, flg, max, getDirTbl);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error sceMcUnformat %d\n", r);
        }

        return 0;
    }

    mp->callBackSync = ttMCardGetDirCallBack;

    return 1;
}

/*
================
ttMCardGetDirCallBack
================
*/
static int ttMCardGetDirCallBack(TTMCardSys *mp)
{
    if (mp->McResultParam < 0) {
        setErrorTypeMcGetDir(mp);
        return 2;
    }

    return 1;
}

/*
================
ttMCardCreateFile

Creates a file and writes it: open, write, close.
================
*/
int ttMCardCreateFile(int port, int slot, char *fileName, void *data, int size)
{
    TTMCardSys *mp = &msys;
    TTMCardCardData *card;
    int r;

    if (!chkPortSlot(port, slot, "ttMCardGetDir")) {
        return 0;
    }

    card = &mp->cardData[port][slot];

    if (card->type != 2) {
        switch (card->type) {
        case 1:
            printf("PS1のメモリーカードにファイルを作ろうとしました\n");

            mp->errorType = TTMC_ERROR_NR15CARD;
            break;
        case 3:
            printf("ポケットステーションにファイルを作ろうとしました\n");

            mp->errorType = TTMC_ERROR_PS15CARD;
            break;
        case 0:
            printf("何もつながってませんファイルを作ろうとしました\n");

            mp->errorType = TTMC_ERROR_NOTFIND;
            break;
        }
        return 0;
    }

    if (card->format == 0) {
        printf("未フォーマットカードにファイルを作ろうとしました\n");

        mp->errorType = TTMC_ERROR_UNFORMAT;
        return 0;
    }

    if (size > card->free * 1024) {
        printf("ファイルを作るための空き容量が足りません\n");

        mp->errorType = TTMC_ERROR_SIZEOVER;
        return 0;
    }

    r = sceMcOpen(port, slot, fileName, 514);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error sceMcUnformat %d\n", r);
        }

        return 0;
    }

    mp->outsideDataPtr = data;
    mp->outsideDataSize = size;

    mp->callBackSync = ttMCardCFOpenCallBack;

    return 1;
}

/*
================
ttMCardCFOpenCallBack
================
*/
static int ttMCardCFOpenCallBack(TTMCardSys *mp)
{
    int r;

    if (mp->McResultParam < 0) {
        setErrorTypeMcOpen(mp);

        return 2;
    }

    mp->fd = mp->McResultParam;

    r = sceMcWrite(mp->fd, mp->outsideDataPtr, mp->outsideDataSize);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error sceMcUnformat %d\n", r);
        }

        mp->errorType = TTMC_ERROR_BUTWRITE;
        return 2;
    }

    mp->callBackSync = ttMCardCFWriteCallBack;

    return 0;
}

/*
================
ttMCardCFWriteCallBack
================
*/
static int ttMCardCFWriteCallBack(TTMCardSys *mp)
{
    int r;

    if (mp->McResultParam < 0) {
        setErrorTypeMcWrite(mp);

        return 2;
    }

    r = sceMcClose(mp->fd);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error sceMcUnformat %d\n", r);
        }

        mp->errorType = TTMC_ERROR_BUTCLOSE;
        return 2;
    }

    mp->callBackSync = ttMCardCFCloseCallBack;

    return 0;
}

/*
================
ttMCardCFCloseCallBack
================
*/
static int ttMCardCFCloseCallBack(TTMCardSys *mp)
{
    if (mp->McResultParam < 0) {
        setErrorTypeMcClose(mp);
        return 2;
    }

    return 1;
}

/*
================
ttMCardReadFile

Reads a file: size, open, read, close.
================
*/
int ttMCardReadFile(int port, int slot, char *fileName, void *data, int size)
{
    TTMCardSys *mp = &msys;
    TTMCardCardData *card;
    int r;

    if (!chkPortSlot(port, slot, "ttMCardReadFile")) {
        return 0;
    }

    mp->nowPort = port;
    mp->nowSlot = slot;

    card = &mp->cardData[port][slot];

    if (card->type != 2) {
        switch (card->type) {
        case 0:
            printf("何もつながっていないところから、読み込みをしようとしました\n");

            mp->errorType = TTMC_ERROR_NOTFIND;
            break;
        }
        return 0;
    }

    if (card->format == 0) {
        printf("未フォーマットカードから読み込もうとしました\n");

        mp->errorType = TTMC_ERROR_UNFORMAT;
        return 0;
    }

    r = sceMcGetDir(port, slot, fileName, 0, 1, &mp->nowFileData);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error ttMCardReadFile %d\n", r);
        }

        return 0;
    }

    mp->outsideDataPtr = data;
    mp->outsideDataSize = size;

    if (strlen(fileName) > 66) {
        printf("FILE NAME は不正 [%s]\n", fileName);

        return 0;
    }
    strcpy(mp->nowName, fileName);

    mp->callBackSync = ttMCardRFGetDirCallBack;

    return 1;
}

/*
================
ttMCardRFGetDirCallBack
================
*/
static int ttMCardRFGetDirCallBack(TTMCardSys *mp)
{
    int r;

    if (mp->McResultParam < 0) {
        setErrorTypeMcGetDir(mp);

        return 2;
    }
    printf("#####%p %d %p#####\n", mp, mp->outsideDataSize, &mp->nowFileData);

    if (mp->outsideDataSize < mp->nowFileData.FileSizeByte) {
        printf("読み込みバッファの大きさが足りません\n指定したサイズ分しか読み込みを行ないません%d %d\n", mp->nowFileData.FileSizeByte, mp->outsideDataSize);
    } else {
        mp->outsideDataSize = mp->nowFileData.FileSizeByte;
    }

    r = sceMcOpen(mp->nowPort, mp->nowSlot, mp->nowName, 1);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error sceMcUnformat %d\n", r);
        }

        mp->errorType = TTMC_ERROR_NOTOPEN;
        return 2;
    }

    mp->callBackSync = ttMCardRFOpenCallBack;

    return 0;
}

/*
================
ttMCardRFOpenCallBack
================
*/
static int ttMCardRFOpenCallBack(TTMCardSys *mp)
{
    int r;

    if (mp->McResultParam < 0) {
        setErrorTypeMcOpen(mp);

        return 2;
    }

    mp->fd = mp->McResultParam;

    r = sceMcRead(mp->fd, mp->outsideDataPtr, mp->outsideDataSize);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error sceMcUnformat %d\n", r);
        }

        mp->errorType = TTMC_ERROR_BUTREAD;
        return 2;
    }

    mp->callBackSync = ttMCardRFReadCallBack;

    return 0;
}

/*
================
ttMCardRFReadCallBack
================
*/
static int ttMCardRFReadCallBack(TTMCardSys *mp)
{
    int r;

    if (mp->McResultParam < 0) {
        setErrorTypeMcRead(mp);

        return 2;
    }

    r = sceMcClose(mp->fd);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error sceMcUnformat %d\n", r);
        }

        mp->errorType = TTMC_ERROR_BUTCLOSE;
        return 2;
    }

    mp->callBackSync = ttMCardRFCloseCallBack;

    return 0;
}

/*
================
ttMCardRFCloseCallBack
================
*/
static int ttMCardRFCloseCallBack(TTMCardSys *mp)
{
    if (mp->McResultParam < 0) {
        setErrorTypeMcClose(mp);

        return 2;
    }

    return 1;
}

/*
================
setSumData

Makes a checksum of one byte for each KB of the data.
================
*/
int setSumData(void *data, int dataSize, void *sum)
{
    u_char *p;
    u_char *sp;
    int ct;
    int sumSize;
    int tmp;

    p = data;
    sp = sum;
    sumSize = (dataSize + 1023) / 1024;
    memset(sum, 0, sumSize);

    for (ct = 0; ct < dataSize; ct++) {
        tmp = ct / 1024;
        sp[tmp] += p[ct];
    }

    return 0;
}

/*
================
ttMCardSumWriteFile

Writes a file with checksums. It holds the data twice, and a rewrite changes only the older copy, so that pulling
the card out can't destroy both.
================
*/
int ttMCardSumWriteFile(int port, int slot, char *fileName, void *data, int size, int status)
{
    TTMCardSys *mp = &msys;
    TTMCardCardData *card;
    int r;
    int sumSize;

    if (!chkPortSlot(port, slot, "ttMCardGetDir")) {
        return 0;
    }

    mp->nowPort = port;
    mp->nowSlot = slot;

    card = &mp->cardData[port][slot];

    if (card->type != 2) {
        switch (card->type) {
        case 1:
            printf("PS1のメモリーカードにファイルを書こうとした\n");

            mp->errorType = TTMC_ERROR_NR15CARD;
            break;
        case 3:
            printf("ポケットステーションにファイルを書こうとした\n");

            mp->errorType = TTMC_ERROR_PS15CARD;
            break;
        case 0:
            printf("何もつながってなにものに、ファイルを書こうとした\n");

            mp->errorType = TTMC_ERROR_NOTFIND;
            break;
        }
        return 0;
    }

    if (card->format == 0) {
        printf("未フォーマットカードにファイルを作ろうとしました\n");

        mp->errorType = TTMC_ERROR_UNFORMAT;
        return 0;
    }

    mp->outsideDataPtr = data;
    mp->outsideDataSize = size;

    sumSize = (mp->outsideDataSize + 1023) / 1024;
    mp->sumFileSize = sumSize + mp->outsideDataSize;
    mp->sumFileData = malloc(mp->sumFileSize);
    if (!mp->sumFileData) {
        printf("メモリが確保できません");

        mp->errorType = TTMC_ERROR_MALLOC;
        return 0;
    }
    setSumData(mp->outsideDataPtr, mp->outsideDataSize, mp->sumFileData);
    memcpy(mp->sumFileData + sumSize, mp->outsideDataPtr, mp->outsideDataSize);

    r = sceMcGetDir(port, slot, fileName, 0, 1, &mp->nowFileData);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error sceMcUnformat %d\n", r);
        }

        return 0;
    }

    if (strlen(fileName) > 66) {
        printf("FILE NAME が 不正 [%s]\n", fileName);

        return 0;
    }
    strcpy(mp->nowName, fileName);

    mp->status = status;

    mp->callBackSync = ttMCardSumWFGetDirCallBack;

    return 1;
}

/*
================
ttMCardSumWFGetDirCallBack
================
*/
static int ttMCardSumWFGetDirCallBack(TTMCardSys *mp)
{
    int r;

    if (mp->McResultParam < 0) {
        setErrorTypeMcGetDir(mp);

        return 2;
    }

    if ((mp->status & 1) && mp->McResultParam) {
        printf("一応警告:同名ファイルを上書きしてしまいます\n");
    }

    if (!(mp->status & 1)) {
        if (mp->McResultParam == 0) {
            printf("一応警告:ファイルが存在しないので,新規作成モードに移行させます\n");

            mp->status |= 1;
        }

        if (mp->nowFileData.FileSizeByte < 8) {
            printf("ファイルが小さすぎるので,正常に書かれていないと想定 新規作成モードへ\n");

            mp->status |= 1;
        }
    }

    if (mp->status & 1) {
        r = sceMcOpen(mp->nowPort, mp->nowSlot, mp->nowName, 514);
        if (r) {
            if (r > 0) {
                printf("%x func exec\n", r);
            } else {
                printf("error sceMcUnformat %d\n", r);
            }

            mp->errorType = TTMC_ERROR_NOTOPEN;
            return 2;
        }

        mp->callBackSync = ttMCardSumWFOpenCreateCallBack;
    } else {
        r = sceMcOpen(mp->nowPort, mp->nowSlot, mp->nowName, 3);
        if (r) {
            if (r > 0) {
                printf("%x func exec\n", r);
            } else {
                printf("error sceMcUnformat %d\n", r);
            }

            mp->errorType = TTMC_ERROR_NOTOPEN;
            return 2;
        }

        mp->callBackSync = ttMCardSumWFOpenRewriteCallBack;
    }

    return 0;
}

/*
================
ttMCardSumWFOpenCreateCallBack
================
*/
static int ttMCardSumWFOpenCreateCallBack(TTMCardSys *mp)
{
    int r;
    u_char *buf;
    u_char *sumPtr[2];
    u_char *dataPtr[2];
    TTMCardSumFileHed *hedPtr;
    int sumSize;
    int fileSize;

    if (mp->McResultParam < 0) {
        setErrorTypeMcOpen(mp);
        return 2;
    }

    mp->fd = mp->McResultParam;

    sumSize = (mp->outsideDataSize + 1023) / 1024;
    fileSize = (sumSize + mp->outsideDataSize) * 2 + 8;
    buf = malloc(fileSize);
    if (!buf) {
        mp->errorType = TTMC_ERROR_MALLOC;

        r = sceMcClose(mp->fd);
        if (r) {
            if (r > 0) {
                printf("%x func exec\n", r);
            } else {
                printf("error sceMcUnformat %d\n", r);
            }

            mp->errorType = TTMC_ERROR_BUTCLOSE;
            return 2;
        }

        mp->callBackSync = ttMCardSumWFErrorCloseCallBack;
        return 0;
    }

    hedPtr = (TTMCardSumFileHed *) buf;

    sumPtr[0] = &buf[8];
    sumPtr[1] = sumPtr[0] + sumSize + mp->outsideDataSize;

    dataPtr[0] = &sumPtr[0][sumSize];
    dataPtr[1] = &sumPtr[1][sumSize];

    hedPtr->dataSize = mp->outsideDataSize;
    hedPtr->ID = 0;
    memcpy(sumPtr[0], mp->sumFileData, mp->sumFileSize);
    memcpy(sumPtr[1], mp->sumFileData, mp->sumFileSize);

    mp->tmpBuf = buf;
    mp->tmpBufSize = fileSize;

    r = sceMcWrite(mp->fd, mp->tmpBuf, mp->tmpBufSize);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error sceMcUnformat %d\n", r);
        }

        mp->errorType = TTMC_ERROR_BUTWRITE;
        return 2;
    }

    mp->callBackSync = ttMCardSumWFWriteCallBack;

    return 0;
}

/*
================
ttMCardSumWRSeekCreateCallBack
================
*/
static int ttMCardSumWRSeekCreateCallBack(TTMCardSys *mp)
{
    int r;
    u_char *buf;
    u_char *sumPtr[2];
    u_char *dataPtr[2];
    TTMCardSumFileHed *hedPtr;
    int sumSize;
    int fileSize;

    if (mp->McResultParam < 0) {
        setErrorTypeMcSeek(mp);

        return 2;
    }

    mp->fd = mp->McResultParam;

    sumSize = (mp->outsideDataSize + 1023) / 1024;
    fileSize = (sumSize + mp->outsideDataSize) * 2 + 8;
    buf = malloc(fileSize);
    if (!buf) {
        mp->errorType = TTMC_ERROR_MALLOC;

        r = sceMcClose(mp->fd);
        if (r) {
            if (r > 0) {
                printf("%x func exec\n", r);
            } else {
                printf("error sceMcUnformat %d\n", r);
            }

            mp->errorType = TTMC_ERROR_BUTCLOSE;
            return 2;
        }

        mp->callBackSync = ttMCardSumWFErrorCloseCallBack;
        return 0;
    }

    hedPtr = (TTMCardSumFileHed *) buf;

    sumPtr[0] = &buf[8];
    sumPtr[1] = sumPtr[0] + sumSize + mp->outsideDataSize;

    dataPtr[0] = &sumPtr[0][sumSize];
    dataPtr[1] = &sumPtr[1][sumSize];

    hedPtr->dataSize = mp->outsideDataSize;
    hedPtr->ID = 0;
    memcpy(sumPtr[0], mp->sumFileData, mp->sumFileSize);
    memcpy(sumPtr[1], mp->sumFileData, mp->sumFileSize);

    mp->tmpBuf = buf;
    mp->tmpBufSize = fileSize;

    r = sceMcWrite(mp->fd, mp->tmpBuf, mp->tmpBufSize);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error sceMcUnformat %d\n", r);
        }

        mp->errorType = TTMC_ERROR_BUTWRITE;
        return 2;
    }

    mp->callBackSync = ttMCardSumWFWriteCallBack;

    return 0;
}

/*
================
ttMCardSumWFWriteCallBack
================
*/
static int ttMCardSumWFWriteCallBack(TTMCardSys *mp)
{
    int r;

    if (mp->McResultParam < 0) {
        setErrorTypeMcWrite(mp);

        return 2;
    }

    r = sceMcClose(mp->fd);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error sceMcUnformat %d\n", r);
        }

        mp->errorType = TTMC_ERROR_BUTCLOSE;
        return 2;
    }

    mp->callBackSync = ttMCardSumWFCloseCallBack;

    return 0;
}

/*
================
ttMCardSumWFCloseCallBack
================
*/
static int ttMCardSumWFCloseCallBack(TTMCardSys *mp)
{
    if (mp->McResultParam < 0) {
        setErrorTypeMcClose(mp);
        return 2;
    }

    return 1;
}

/*
================
ttMCardSumWFErrorCloseCallBack
================
*/
static int ttMCardSumWFErrorCloseCallBack(TTMCardSys *mp)
{
    if (mp->McResultParam < 0) {
        setErrorTypeMcClose(mp);

        return 2;
    }

    return 2;
}

/*
================
ttMCardSumWFOpenRewriteCallBack
================
*/
static int ttMCardSumWFOpenRewriteCallBack(TTMCardSys *mp)
{
    int r;

    if (mp->McResultParam < 0) {
        setErrorTypeMcOpen(mp);

        return 2;
    }

    mp->fd = mp->McResultParam;

    r = sceMcRead(mp->fd, &mp->nowFileHed, 8);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error sceMcUnformat %d\n", r);
        }

        mp->errorType = TTMC_ERROR_BUTREAD;
        return 2;
    }

    mp->callBackSync = ttMCardSumWFReadRewriteCallBack;

    return 0;
}

/*
================
ttMCardSumWFReadRewriteCallBack
================
*/
static int ttMCardSumWFReadRewriteCallBack(TTMCardSys *mp)
{
    int r;
    int sumSize;
    TTMCardSumFileHed *hed;

    if (mp->McResultParam < 0) {
        setErrorTypeMcRead(mp);

        return 2;
    }

    hed = &mp->nowFileHed;
    sumSize = (hed->dataSize + 1023) / 1024;
    if (mp->nowFileData.FileSizeByte != (hed->dataSize + sumSize) * 2 + 8 || (hed->ID && hed->ID != 1)) {
        printf("ヘッダ情報が異常なため、新規作成へ移行します\n");

        r = sceMcSeek(mp->fd, 0, 0);
        if (r) {
            if (r > 0) {
                printf("%x func exec\n", r);
            } else {
                printf("error sceMcUnformat %d\n", r);
            }

            mp->errorType = TTMC_ERROR_SEEK;
            return 2;
        }
        mp->callBackSync = ttMCardSumWRSeekCreateCallBack;

        return 0;
    }

    if (mp->outsideDataSize != hed->dataSize) {
        printf("前回書き込んだものと,サイズが違います:新規作成へ移行\n");

        r = sceMcSeek(mp->fd, 0, 0);
        if (r) {
            if (r > 0) {
                printf("%x func exec\n", r);
            } else {
                printf("error sceMcUnformat %d\n", r);
            }

            mp->errorType = TTMC_ERROR_SEEK;
            return 2;
        }
        mp->callBackSync = ttMCardSumWRSeekCreateCallBack;

        return 0;
    }

    r = sceMcSeek(mp->fd, ((hed->dataSize + 1023) / 1024 + hed->dataSize) * hed->ID + 8, 0);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error sceMcUnformat %d\n", r);
        }

        mp->errorType = TTMC_ERROR_SEEK;
        return 2;
    }

    mp->callBackSync = ttMCardSumWRSeekRewriteCallBack;

    return 0;
}

/*
================
ttMCardSumWRSeekRewriteCallBack
================
*/
static int ttMCardSumWRSeekRewriteCallBack(TTMCardSys *mp)
{
    int r;

    if (mp->McResultParam < 0) {
        setErrorTypeMcSeek(mp);

        return 2;
    }

    r = sceMcWrite(mp->fd, mp->sumFileData, mp->sumFileSize);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error sceMcUnformat %d\n", r);
        }

        mp->errorType = TTMC_ERROR_BUTWRITE;
        return 2;
    }

    mp->callBackSync = ttMCardSumWFDataWriteRewriteCallBack;

    return 0;
}

/*
================
ttMCardSumWFDataWriteRewriteCallBack
================
*/
static int ttMCardSumWFDataWriteRewriteCallBack(TTMCardSys *mp)
{
    int r;

    if (mp->McResultParam < 0) {
        setErrorTypeMcWrite(mp);

        return 2;
    }

    r = sceMcSeek(mp->fd, 0, 0);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error sceMcUnformat %d\n", r);
        }

        mp->errorType = TTMC_ERROR_SEEK;
        return 2;
    }

    mp->nowFileHed.ID = mp->nowFileHed.ID == 0;

    mp->callBackSync = ttMCardSumWRIDSeekRewriteCallBack;

    return 0;
}

/*
================
ttMCardSumWRIDSeekRewriteCallBack

The first word of the file says which copy is the older one. It changes last.
================
*/
static int ttMCardSumWRIDSeekRewriteCallBack(TTMCardSys *mp)
{
    int r;

    if (mp->McResultParam < 0) {
        setErrorTypeMcSeek(mp);

        return 2;
    }

    r = sceMcWrite(mp->fd, &mp->nowFileHed, 8);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error sceMcUnformat %d\n", r);
        }

        mp->errorType = TTMC_ERROR_BUTWRITE;
        return 2;
    }

    mp->callBackSync = ttMCardSumWFIDWriteRewriteCallBack;

    return 0;
}

/*
================
ttMCardSumWFIDWriteRewriteCallBack
================
*/
static int ttMCardSumWFIDWriteRewriteCallBack(TTMCardSys *mp)
{
    int r;

    if (mp->McResultParam < 0) {
        setErrorTypeMcWrite(mp);
        return 2;
    }

    r = sceMcClose(mp->fd);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error sceMcUnformat %d\n", r);
        }

        mp->errorType = TTMC_ERROR_BUTCLOSE;
        return 2;
    }

    mp->callBackSync = ttMCardSumWFCloseCallBack;

    return 0;
}

/*
================
ttMCardSumReadFile

Reads the newer copy of the data, or the older one if the checksums of the newer are wrong.
================
*/
int ttMCardSumReadFile(int port, int slot, char *fileName, void *data, int size)
{
    TTMCardSys *mp = &msys;
    TTMCardCardData *card;
    int r;

    if (!chkPortSlot(port, slot, "ttMCardReadFile")) {
        return 0;
    }

    mp->nowPort = port;
    mp->nowSlot = slot;

    card = &mp->cardData[port][slot];

    if (card->type != 2) {
        switch (card->type) {
        case 0:
            printf("何もつながっていないところから、読み込みをしようとしました\n");

            mp->errorType = TTMC_ERROR_NOTFIND;
            break;
        }
        return 0;
    }

    if (card->format == 0) {
        printf("未フォーマットカードから読み込もうとしました\n");

        mp->errorType = TTMC_ERROR_UNFORMAT;
        return 0;
    }

    r = sceMcGetDir(port, slot, fileName, 0, 1, &mp->nowFileData);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error sceMcUnformat %d\n", r);
        }

        return 0;
    }

    mp->outsideDataPtr = data;
    mp->outsideDataSize = size;

    if (strlen(fileName) > 66) {
        printf("FILE NAME は不正 [%s]\n", fileName);

        return 0;
    }
    strcpy(mp->nowName, fileName);

    mp->callBackSync = ttMCardSumRFGetDirCallBack;

    return 1;
}

/*
================
ttMCardSumRFGetDirCallBack
================
*/
static int ttMCardSumRFGetDirCallBack(TTMCardSys *mp)
{
    int r;

    if (mp->McResultParam < 0) {
        setErrorTypeMcGetDir(mp);

        return 2;
    }

    mp->tmpBuf = malloc(mp->nowFileData.FileSizeByte);
    if (!mp->tmpBuf) {
        printf("メモリが確保できない\n");

        mp->errorType = TTMC_ERROR_MALLOC;
        return 2;
    }

    r = sceMcOpen(mp->nowPort, mp->nowSlot, mp->nowName, 1);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error sceMcUnformat %d\n", r);
        }

        mp->errorType = TTMC_ERROR_NOTOPEN;
        return 2;
    }

    mp->callBackSync = ttMCardSumRFOpenCallBack;

    return 0;
}

/*
================
ttMCardSumRFOpenCallBack
================
*/
static int ttMCardSumRFOpenCallBack(TTMCardSys *mp)
{
    int r;

    if (mp->McResultParam < 0) {
        setErrorTypeMcOpen(mp);

        return 2;
    }

    mp->fd = mp->McResultParam;

    mp->tmpBufSize = mp->nowFileData.FileSizeByte;
    r = sceMcRead(mp->fd, mp->tmpBuf, mp->tmpBufSize);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error sceMcUnformat %d\n", r);
        }

        mp->errorType = TTMC_ERROR_BUTREAD;
        return 2;
    }

    mp->callBackSync = ttMCardSumRFReadCallBack;

    return 0;
}

/*
================
ttMCardSumRFReadCallBack
================
*/
static int ttMCardSumRFReadCallBack(TTMCardSys *mp)
{
    int r;

    if (mp->McResultParam < 0) {
        setErrorTypeMcRead(mp);

        return 2;
    }

    r = sceMcClose(mp->fd);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error sceMcUnformat %d\n", r);
        }

        mp->errorType = TTMC_ERROR_BUTCLOSE;
        return 2;
    }

    mp->callBackSync = ttMCardSumRFCloseCallBack;

    return 0;
}

/*
================
ttMCardSumRFCloseCallBack
================
*/
static int ttMCardSumRFCloseCallBack(TTMCardSys *mp)
{
    int r;
    char *data;
    char *sumData;
    char *chkSum;
    TTMCardSumFileHed *hed;
    int ID;
    int sumSize;

    if (mp->McResultParam < 0) {
        setErrorTypeMcClose(mp);
        return 2;
    }

    hed = (TTMCardSumFileHed *) mp->tmpBuf;

    sumSize = (hed->dataSize + 1023) / 1024;
    if (mp->tmpBufSize != (hed->dataSize + sumSize) * 2 + 8) {
        printf("ファイルヘッダと、実際のファイルでサイズ整合性がとれないため,破損ファイルです\n");
        printf("[%x][%x]\n", hed->dataSize, hed->ID);

        mp->errorType = TTMC_ERROR_BUTSUM_HED;
        return 2;
    }
    if (hed->ID && hed->ID != 1) {
        printf("IDが不正なため,破損ファイルです\n");
        printf("[%x][%x]\n", hed->dataSize, hed->ID);

        mp->errorType = TTMC_ERROR_BUTSUM_ID;
        return 2;
    }

    if (mp->outsideDataSize < hed->dataSize) {
        printf("読み込みバッファのサイズが足りません(サイズぎりぎりまで続行します) %x < %x [%p]\n", mp->outsideDataSize, hed->dataSize, mp->tmpBuf);
    } else {
        mp->outsideDataSize = hed->dataSize;
    }

    chkSum = malloc(sumSize);
    if (!chkSum) {
        mp->errorType = TTMC_ERROR_MALLOC;
        return 2;
    }
    ID = hed->ID == 0;
    sumData = &mp->tmpBuf[(hed->dataSize + sumSize) * ID + 8];
    data = sumData + sumSize;
    setSumData(data, hed->dataSize, chkSum);
    r = memcmp(chkSum, sumData, sumSize);

    if (r) {
        printf("最新のデータとサムチェックエラーを起こしたので、旧データへアクセスします\n");

        ID = hed->ID;
        sumData = &mp->tmpBuf[(hed->dataSize + sumSize) * ID + 8];
        data = sumData + sumSize;
        setSumData(data, hed->dataSize, chkSum);
        r = memcmp(chkSum, sumData, sumSize);
        if (r) {
            printf("2重化データの両方の正当性が認められないため破損データと判断します\n");

            mp->errorType = TTMC_ERROR_BUTSUM_DATA;
            if (chkSum) {
                free(chkSum);
                chkSum = NULL;
            }
            return 2;
        }
    }

    memcpy(mp->outsideDataPtr, data, mp->outsideDataSize);

    if (chkSum) {
        free(chkSum);
        chkSum = NULL;
    }

    return 1;
}

/*
================
ttMCardSetMcIcon
================
*/
void ttMCardSetMcIcon(sceMcIconSys *sys, u_int transRate, int *bgcolor, float *lightdir, float *lightcolor,
        float *ambient, char *titleName, u_short offsLF, char **iconNames)
{
    int len;

    memcpy(sys->Head, "PS2D", sizeof(sys->Head));
    sys->OffsLF = offsLF;
    sys->TransRate = transRate;
    memcpy(sys->BgColor, bgcolor, sizeof(sys->BgColor));
    memcpy(sys->LightDir, lightdir, sizeof(sys->LightDir));
    memcpy(sys->LightColor, lightcolor, sizeof(sys->LightColor));
    memcpy(sys->Ambient, ambient, sizeof(sys->Ambient));
    memcpy(sys->TitleName, titleName, sizeof(sys->TitleName));

    strcpy((char *) &sys->FnameDel, iconNames[2]);
    len = strlen((char const *) &sys->FnameDel);
    memset(&sys->FnameDel[len], 0, 64 - len);

    strcpy((char *) &sys->FnameCopy, iconNames[1]);
    len = strlen((char const *) &sys->FnameCopy);
    memset(&sys->FnameCopy[len], 0, 64 - len);

    strcpy((char *) &sys->FnameView, iconNames[0]);
    len = strlen((char const *) &sys->FnameView);
    memset(&sys->FnameView[len], 0, 64 - len);

    sys->Reserv1 = 0;
    sys->Reserv2 = 0;
    memset(sys->Reserve3, 0, sizeof(sys->Reserve3));
}

/*
================
getFreeBlockMemoryCard

How many clusters fileNum files of these sizes take.
================
*/
int getFreeBlockMemoryCard(int fileNum, int *sizeTbl)
{
    int used;
    int ct;

    used = 2;

    for (ct = 0; ct < fileNum; ct++) {
        used += (sizeTbl[ct] + 1023) / 1024;
    }
    used += (fileNum + 1) / 2;

    return used;
}

/*
================
ttMCardMakeDataFile

Makes the directory of a game and its icon.sys.
================
*/
int ttMCardMakeDataFile(int port, int slot, sceMcIconSys *sys, char *dirName)
{
    int r;
    TTMCardSys *mp = &msys;

    if (!chkPortSlot(port, slot, "ttMCardMakeDataFile")) {
        return 0;
    }

    r = sceMcGetDir(port, slot, dirName, 0, 1, &mp->nowFileData);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error ttMCardMakeDataFile %d\n", r);
        }

        mp->errorType = TTMC_ERROR_GETDIR;
        return 0;
    }

    strcpy(mp->nowName, dirName);

    mp->writeIcon = sys;
    mp->nowPort = port;
    mp->nowSlot = slot;

    mp->callBackSync = ttMCardMDGetDirCallBack;

    return 1;
}

/*
================
ttMCardMDGetDirCallBack
================
*/
static int ttMCardMDGetDirCallBack(TTMCardSys *mp)
{
    int r;

    if (mp->McResultParam < 0) {
        setErrorTypeMcGetDir(mp);
        return 2;
    }

    if (mp->McResultParam == 0) {
        r = sceMcMkdir(mp->nowPort, mp->nowSlot, mp->nowName);
        if (r) {
            if (r > 0) {
                printf("%x func exec\n", r);
            } else {
                printf("error sceMcUnformat %d\n", r);
            }

            mp->errorType = TTMC_ERROR_MKDIR;
            return 0;
        }
        mp->callBackSync = ttMCardMDMkdirCallBack;
    } else {
        // nothing under this test in the release
    }

    return 0;
}

/*
================
ttMCardMDMkdirCallBack
================
*/
static int ttMCardMDMkdirCallBack(TTMCardSys *mp)
{
    int r;

    if (mp->McResultParam < 0) {
        setErrorTypeMcMkdir(mp);

        return 2;
    }

    strcat(mp->nowName, "/icon.sys");

    r = sceMcOpen(mp->nowPort, mp->nowSlot, mp->nowName, 514);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error sceMcUnformat %d\n", r);
        }

        mp->errorType = TTMC_ERROR_NOTOPEN;
        return 0;
    }

    mp->callBackSync = ttMCardMDOpenCallBack;

    return 0;
}

/*
================
ttMCardMDOpenCallBack
================
*/
static int ttMCardMDOpenCallBack(TTMCardSys *mp)
{
    int r;

    if (mp->McResultParam < 0) {
        setErrorTypeMcOpen(mp);

        return 2;
    }

    mp->fd = mp->McResultParam;

    r = sceMcWrite(mp->fd, mp->writeIcon, 964);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error sceMcUnformat %d\n", r);
        }

        mp->errorType = TTMC_ERROR_BUTWRITE;
        return 2;
    }

    mp->callBackSync = ttMCardMDWriteCallBack;

    return 0;
}

/*
================
ttMCardMDWriteCallBack
================
*/
static int ttMCardMDWriteCallBack(TTMCardSys *mp)
{
    int r;

    if (mp->McResultParam < 0) {
        setErrorTypeMcWrite(mp);

        return 2;
    }

    r = sceMcClose(mp->fd);
    if (r) {
        if (r > 0) {
            printf("%x func exec\n", r);
        } else {
            printf("error sceMcClose %d\n", r);
        }

        mp->errorType = TTMC_ERROR_BUTCLOSE;
        return 2;
    }

    mp->callBackSync = ttMCardMDCloseCallBack;

    return 0;
}

/*
================
ttMCardMDCloseCallBack
================
*/
static int ttMCardMDCloseCallBack(TTMCardSys *mp)
{
    if (mp->McResultParam < 0) {
        setErrorTypeMcClose(mp);
        return 2;
    }

    return 1;
}

/*
================
ttMCardGetSumFileSize
================
*/
int ttMCardGetSumFileSize(int size)
{
    int sumSize;

    sumSize = (size + 1023) / 1024;
    return (sumSize + size) * 2 + 8;
}
