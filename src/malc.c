// malc.c -- a heap within one block of memory. Nothing in the game uses it

#include "common.h"

/*
================
setMemoryLeakChkArea

Fills the last 256 bytes of a block with '#'. chkMemoryLeak looks whether they are still there.
================
*/
inline void setMemoryLeakChkArea(MalcInfo *info)
{
    // the names of the two aren't recorded: the Korean release has no code here
    void *mem;
    BYTE *p;

    mem = info + 1;
    p = mem;
    p += info->blockSize - 256;
    memset(p, '#', 256);
}

/*
================
chkMemoryLeak

Says which block was written past its end, and from where it was allocated.
================
*/
void chkMemoryLeak(MalcSys *sys)
{
    // the names of the three aren't recorded: the Korean release has no code here
    MalcInfo *info;
    BYTE *p;
    int i;

    info = sys->malcInfo;
    while (1) {
        info = info->nextInfo;
        if (!info) {
            break;
        }

        p = (BYTE *) (info + 1);
        p += info->blockSize - 256;
        for (i = 0; i < 256; p++, i++) {
            if (*p != '#') {
                printf("%x[%p] %xMemory leak [%p]size[%x] call of [%p]\n", *p, p, '#', info, info->blockSize, info->infoPad);
                break;
            }
        }
    }
}

/*
================
initMalc
================
*/
int initMalc(MalcSys *sys, void *target, size_t size)
{
    MalcInfo *info;

    info = sys->malcInfo = target;
    if (!target) {
        return 0;
    }
    if (size < sizeof(MalcInfo)) {
        return 0;
    }
    sys->malcStartPtr = target;
    sys->malcEndPtr = ((size + 15) & 0xFFFFFFF0) + (BYTE *) target - 127;

    info->blockSize = ((size + 15) & 0xFFFFFFF0) - 416;
    setMemoryLeakChkArea(info);
    info->infoPad = (void *) 0xFFFFFFFF;

    info->nextInfo = NULL;
    info->usedFlg = 0;

    return 1;
}

/*
================
listPrint

Prints all blocks: where, the next one, the size, whether it is used, and who allocated it.
================
*/
static void listPrint(MalcSys *sys)
{
    MalcInfo *info;

    printf("$$$$$$$$$$$$$$\n");

    info = sys->malcInfo;
    while (1) {
        printf("%p %p %d %d  call %p\n", info, info->nextInfo, info->blockSize, info->usedFlg, info->infoPad);

        info = info->nextInfo;
        if (!info) {
            break;
        }
    }
}

/*
================
getAlighmentMalc

Takes size bytes, aligned to 2 to the power of alBit, from the end of the first block that is large enough. The word
before them points to the block's head, which also gets the address of the call.
================
*/
void *getAlighmentMalc(MalcSys *sys, size_t size, size_t alBit)
{
    MalcInfo *info;
    MalcInfo *next;
    MalcInfo *write;
    BYTE *p;
    u_int alMask;
    int tmp;
    register void *caller __asm__("$2");    // our name: the Korean release doesn't have it

    chkMemoryLeak(sys);
    size += 256;

    alMask = (unsigned int) -1 >> (32 - alBit);

    size = (size + alMask) & ~alMask;

    listPrint(sys);

    info = sys->malcInfo;
    while (1) {
        if (!info) {
            return NULL;
        }

        if (info->usedFlg == 1) {
            info = info->nextInfo;
            continue;
        }
        tmp = alMask + 1 + (((int) info + info->blockSize) & alMask) + 32;

        if (info->blockSize < size + tmp + 32) {
            tmp = (int) (info + 1);
            tmp = (tmp + alMask) & ~alMask;
            tmp = (int) (tmp - (int) (info + 1));

            if (info->blockSize >= size + tmp) {
                info->usedFlg = 1;
                p = (BYTE *) info;
                write = info;
                break;
            }

            info = info->nextInfo;
            continue;
        }
        next = (MalcInfo *) ((int) (info + 1) + (info->blockSize - (size + tmp + 32)));

        next->blockSize = size + tmp;
        next->usedFlg = 1;

        info->blockSize = info->blockSize - (size + tmp + 32);

        next->nextInfo = info->nextInfo;
        info->nextInfo = next;
        next->lastInfo = info;
        if (next->nextInfo) {
            next->nextInfo->lastInfo = next;
        }
        p = (BYTE *) next;
        write = next;

        tmp = 0;
        break;
    }

    // the return address in this function's own stack frame, and back to the jal. `addi` shows that the original was assembly
    __asm__ volatile("lw %0, 64($29)\n\taddi %0, %0, -8" : "=r" (caller));
    write->infoPad = caller;
    setMemoryLeakChkArea((MalcInfo *) p);

    p = &p[tmp + 32];
    *(int *) (p - 4) = (int) write;

    return p;
}

/*
================
addNextFreeBlock

Joins a free block with the next one, if that is free, too.
================
*/
static int addNextFreeBlock(MalcInfo *info)
{
    if (info->usedFlg == 1) {
        return 0;
    }
    if (info->nextInfo && info->nextInfo->usedFlg == 0) {
        info->blockSize = info->blockSize + (info->nextInfo->blockSize + 32);

        info->nextInfo = info->nextInfo->nextInfo;

        return 1;
    } else {
        return 0;
    }
}

/*
================
freeMalc

malcMem comes from getAlighmentMalc.
================
*/
int freeMalc(MalcSys *sys, void *malcMem)
{
    MalcInfo *info;
    MalcInfo *now;
    MalcInfo *last;

    chkMemoryLeak(sys);

    now = *((MalcInfo **) malcMem - 1);

    last = NULL;
    info = sys->malcInfo;
    while (1) {
        if (!info) {
            return 0;
        }
        if (info != now) {
            last = info;

            info = info->nextInfo;
            continue;
        }

        now->usedFlg = 0;

        addNextFreeBlock(now);
        if (last) {
            addNextFreeBlock(last);
        }
        break;
    }

    listPrint(sys);

    return 1;
}

/*
================
drawMalcStatus
================
*/
void drawMalcStatus(MalcSys *sys, MalcStatus *ms)
{
    MalcInfo *info;

    chkMemoryLeak(sys);

    info = sys->malcInfo;

    ms->free = 0;
    ms->used = 0;
    ms->maxFree = 0;
    ms->maxUsed = 0;
    ms->freeBlock = 0;
    ms->usedBlock = 0;

    while (1) {
        if (info->usedFlg == 0) {
            ms->free += info->blockSize;
            if (ms->maxFree < info->blockSize) {
                ms->maxFree = info->blockSize;
            }
            ms->freeBlock++;
            ms->used += 32;
        } else {
            ms->used += info->blockSize;
            if (ms->maxUsed < info->blockSize) {
                ms->maxUsed = info->blockSize;
            }
            ms->usedBlock++;
            ms->used += 32;
        }

        info = info->nextInfo;
        if (!info) {
            break;
        }
    }
}

/*
================
searchMalcUsed

The next used block after np, or the first one.
================
*/
void *searchMalcUsed(MalcSys *sys, void *np)
{
    MalcInfo *info;

    chkMemoryLeak(sys);

    if (!np) {
        info = sys->malcInfo;
    } else {
        info = (MalcInfo *) ((int) np - 32);

        info = info->nextInfo;
    }

    while (1) {
        if (!info) {
            break;
        }
        if (info->usedFlg == 1) {
            return info + 1;
        }
        info = info->nextInfo;
    }

    return NULL;
}
