// libdevice.c -- starts the DMA and drawing hardware

#include "common.h"

sceDmaChan *dmaVif;
sceDmaChan *dmaGif;
sceDmaChan *dmaFromSPR;
static unsigned int masterID;

/*
================
ttClearFrameBuffer

Clears the drawing hardware's whole memory.
================
*/
void ttClearFrameBuffer(void)
{
    sceGsLoadImage tp;    // unused in the original as well
    u_long128 *zero;
    u_int *pz;
    u_int i;

    zero = malloc(0x40000);
    pz = (u_int *) zero;
    for (i = 0; i < 0x10000; i++) {
        zero[i] = 0;    // BUG: this clears four times as much as was allocated, pz[i] was meant
    }
    for (i = 0; i < 16; i++) {
        sceGsSetDefLoadImage(&tp, i * 1024, 4, 0, 0, 0, 256, 256);
        FlushCache(0);
        sceGsExecLoadImage(&tp, zero);
        sceGsSyncPath(0, 0);
    }

    free(zero);
}

/*
================
ttInitDevice
================
*/
void ttInitDevice(void)
{
    sceDmaEnv denv;

    sceDmaReset(1);
    sceDmaGetEnv(&denv);
    denv.notify = 256;
    sceDmaPutEnv(&denv);

    sceGsResetPath();

    dmaVif = sceDmaGetChan(1);
    dmaGif = sceDmaGetChan(2);
    dmaFromSPR = sceDmaGetChan(8);

    masterID = 0;

    ttClearFrameBuffer();
}

/*
================
ttWaitDMA

Waits for the DMA channels that are selected in D_PCR.
================
*/
void ttWaitDMA(void)
{
    __asm__ volatile(
            ".set noreorder\n"
            "1:\n"
            "nop\n"
            "nop\n"
            "nop\n"
            "nop\n"
            "nop\n"
            "bc0f 1b\n"
            "nop\n"
            "nop\n"
            ".set reorder\n");
}

/*
================
ttWaitVU1

Waits for vector unit 1.
================
*/
void ttWaitVU1(void)
{
    __asm__ volatile(
            ".set noreorder\n"
            "1:\n"
            "nop\n"
            "nop\n"
            "nop\n"
            "nop\n"
            "nop\n"
            "bc2t 1b\n"
            "nop\n"
            "nop\n"
            ".set reorder\n");
}

/*
================
ttGetSPR

Returns one half of the scratchpad, in turns.
================
*/
unsigned int *ttGetSPR(void)
{
    unsigned int *pResult;

    if (masterID) {
        pResult = (unsigned int *) 0x70002000;
    } else {
        pResult = (unsigned int *) 0x70000000;
    }

    masterID ^= 1;
    return pResult;
}
