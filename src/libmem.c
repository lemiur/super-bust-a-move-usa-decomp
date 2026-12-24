// libmem.c -- the heap: malloc behind a semaphore, with a list of who allocated what

#include "common.h"

static int heapStatus = 0;
int reservedBlock;
static int impureMallocSema;
static ALLOC allocTbl[4096];

/*
================
ttInitHeap
================
*/
void ttInitHeap(void)
{
    int i;    // unused in the original as well
    struct SemaParam sema;

    reservedBlock = 0;

    sema.initCount = 1;
    sema.maxCount = 1;
    impureMallocSema = CreateSema(&sema);
}

/*
================
ttMalloc

Notes in allocTbl the size and the address that it was called from.
================
*/
void *ttMalloc(size_t size)
{
    void *p;
    int i;
    int _ra;
    int *ra;

    ra = &_ra;

    SAVE_RA(ra);

    WaitSema(impureMallocSema);

    reservedBlock++;

    // the original calls malloc without a prototype, so that its result is an int; that saves a move
    p = (void *) (int) malloc(size);
    if (p) {
        for (i = 0; i < 4096; i++) {
            if (!allocTbl[i].p) {
                allocTbl[i].p = p;
                allocTbl[i].size = size;
                allocTbl[i].call = (void *) _ra;
                allocTbl[i].pad = 1;

                SignalSema(impureMallocSema);
                return p;
            }
        }
        printf("ttMalloc: Out of allocTbl.\n");
        SignalSema(impureMallocSema);
        return p;
    }

    printf("ttMalloc: Can't get memory. size=0x%x, called=0x%x\n", size, _ra);
    SignalSema(impureMallocSema);
    return p;
}

/*
================
ttMemalign
================
*/
void *ttMemalign(int align, size_t size)
{
    void *p;
    int i;
    int _ra;
    int *ra;

    ra = &_ra;

    SAVE_RA(ra);

    WaitSema(impureMallocSema);

    reservedBlock++;

    p = memalign(align, size);
    if (p) {
        for (i = 0; i < 4096; i++) {
            if (!allocTbl[i].p) {
                allocTbl[i].p = p;
                allocTbl[i].size = size;
                allocTbl[i].call = (void *) _ra;
                allocTbl[i].pad = 2;

                SignalSema(impureMallocSema);
                return p;
            }
        }
        printf("ttMemalign: Out of allocTbl.\n");
        SignalSema(impureMallocSema);
        return p;
    }

    printf("ttMemalign: Can't get memory. size=0x%x, called=0x%x\n", size, _ra);
    SignalSema(impureMallocSema);
    return p;
}

/*
================
ttFree
================
*/
void ttFree(void *memP)
{
    int i;
    int _ra;
    int *ra = &_ra;

    SAVE_RA(ra);

    WaitSema(impureMallocSema);

    reservedBlock--;

    for (i = 0; i < 4096; i++) {
        if (allocTbl[i].p == memP) {
            allocTbl[i].p = NULL;
            free(memP);
            SignalSema(impureMallocSema);
            return;
        }
    }

    printf("ttFree: Request pointer is not found.\n");

    free(memP);
    SignalSema(impureMallocSema);
}
