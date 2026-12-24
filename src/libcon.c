// libcon.c -- reads the pads

#include "common.h"

CONTROLLER controller[2];
CONTROLLER *inkeyP[2];
static u_long128 pad_dma_buf0[16];
static u_long128 pad_dma_buf1[16];

/*
================
clearPadData
================
*/
static void clearPadData(CONTROLLER *contP)
{
    int i;

    contP->rawData = contP->button = contP->oldButton = contP->just = contP->repeat = 0;

    for (i = 0; i < 16; i++) {
        contP->repeatCount[i] = 0;
    }

    for (i = 0; i < 16; i++) {
        contP->presser[i] = 0;
    }

    contP->r3h = contP->r3v = contP->l3h = contP->l3v = 128;

    for (i = 0; i < 6; i++) {
        contP->act_direct[i] = 0;
    }
}

/*
================
ttInitPad
================
*/
void ttInitPad(int padNum)
{
    CONTROLLER *contP;
    int port;
    int slot;
    int i;    // unused in the original as well

    slot = 0;
    for (port = 0, contP = controller; port < 2; port++, contP++) {
        inkeyP[port] = &controller[port];
    }

    scePadInit(0);

    scePadPortOpen(0, 0, pad_dma_buf0);
    scePadPortOpen(1, 0, pad_dma_buf1);

    for (port = 0, contP = controller; port < 2; port++, contP++) {
        clearPadData(contP);

        contP->phase = 0;
        contP->term_id = 0;
        contP->rterm_id = 0;

        contP->errorCount = 0;
    }
}

/*
================
pad_button_read

Returns the kind of the pad, or 0 when nothing could be read.
================
*/
static int pad_button_read(int port, int slot, CONTROLLER *contP)
{
    int i;    // unused in the original as well
    int term_id;
    unsigned char *rdata;
    static unsigned short rpad = 0;

    rdata = contP->rdata;

    term_id = 0;

    if (!scePadRead(port, slot, rdata)) {
        contP->r3h = contP->r3v = contP->l3h = contP->l3v = 128;

        return 0;
    }

    if (rdata[0] == 0) {
        contP->rawData = ((rdata[2] << 8) | rdata[3]) ^ 0xFFFF;

        term_id = (rdata[1] >> 4) & 0xFF;

        if (term_id == 7) {
            scePadSetActDirect(port, slot, contP->act_direct);

            contP->r3h = rdata[4];
            contP->r3v = rdata[5];
            contP->l3h = rdata[6];
            contP->l3v = rdata[7];
            {
                unsigned char *souP;
                unsigned char *desP;
                int i;

                souP = &rdata[8];
                desP = contP->presser;
                for (i = 0; i < 12; i++) {
                    *desP++ = *souP++;
                }
            }
        } else {
            contP->r3h = contP->r3v = contP->l3h = contP->l3v = 128;
        }
    } else {
        contP->r3h = contP->r3v = contP->l3h = contP->l3v = 128;
    }

    return term_id;
}

/*
================
ttReadPad

Brings a new pad into its best mode, step by step, one call for each step; then reads the buttons and finds out
which are new and which repeat.
================
*/
void ttReadPad(void)
{
    CONTROLLER *contP;
    int port;
    int slot;
    int i;
    int j;
    unsigned int raw;
    unsigned int old;
    unsigned int repeat;
    unsigned int seed;
    unsigned char *rdata;
    unsigned char *act_align;

    slot = 0;
    for (port = 0, contP = controller; port < 2; port++, contP++) {
        rdata = contP->rdata;

        contP->oldState = contP->state;
        contP->state = scePadGetState(port, slot);

        act_align = contP->act_align;

        if (contP->state == 0) {
            clearPadData(contP);
            contP->phase = 0;
        }

        switch (contP->phase) {
        case 0:
            if (contP->state != 6 && contP->state != 2) {
                break;
            }

            contP->id = scePadInfoMode(port, slot, 1, 0);
            if (contP->id == 0) {
                break;
            }
            contP->exid = scePadInfoMode(port, slot, 2, 0);
            if (contP->exid) {
                contP->id = contP->exid;
            }
            switch (contP->id) {
            case 2:
                contP->phase = 99;
                break;
            case 3:
                contP->phase = 99;
                break;
            case 4:
                contP->phase = 40;
                break;
            case 5:
                contP->phase = 99;
                break;
            case 6:
                contP->phase = 99;
                break;
            case 7:
                contP->phase = 70;
                break;
            case 256:
                contP->phase = 99;
                break;
            case 768:
                contP->phase = 99;
                break;
            default:
                contP->phase = 99;
                break;
            }
            break;
        case 40:
            if (!scePadInfoMode(port, slot, 2, 0)) {
                contP->phase = 99;
                break;
            }

            contP->phase++;
            // fall through
        case 41:
            if (scePadSetMainMode(port, slot, 1, 1) == 1) {
                contP->phase++;
            }
            break;
        case 42:
            if (scePadGetReqState(port, slot) == 1) {
                contP->phase--;
            }
            if (!scePadGetReqState(port, slot)) {
                contP->phase = 0;
            }
            break;
        case 70:
            if (scePadInfoPressMode(port, slot) == 1) {
                contP->phase = 74;
                break;
            }
            if (!scePadInfoAct(port, slot, -1, 0)) {
                contP->phase = 99;
            }

            act_align[0] = 0;
            act_align[1] = 1;
            for (i = 2; i < 6; i++) {
                act_align[i] = 255;
            }
            if (scePadSetActAlign(port, slot, act_align)) {
                contP->phase++;
            }
            break;
        case 71:
            if (scePadGetState(port, slot) == 5) {
                break;
            }
            contP->phase = 99;
            break;
        case 74:
            act_align[0] = 0;
            act_align[1] = 1;
            for (i = 2; i < 6; i++) {
                act_align[i] = 255;
            }
            if (scePadSetActAlign(port, slot, act_align)) {
                contP->phase++;
            }
            break;
        case 75:
            if (scePadGetState(port, slot) == 5) {
                break;
            }
            contP->phase++;
            break;
        case 76:
            if (scePadEnterPressMode(port, slot) == 1) {
                contP->phase++;
            }
            break;
        case 77:
            if (scePadGetReqState(port, slot) == 1) {
                contP->phase--;
            }
            if (!scePadGetReqState(port, slot)) {
                contP->phase = 99;
            }
            break;
        default:
            if (contP->state == 7) {
                contP->errorCount++;
            }
            if (contP->state == 6 || contP->state == 2) {
                if ((contP->term_id = pad_button_read(port, slot, contP)) == 0) {
                    break;
                }
                if (contP->rterm_id && contP->term_id != contP->rterm_id) {
                    contP->rterm_id = 0;
                    contP->phase = 0;
                    clearPadData(contP);
                }
                contP->rterm_id = contP->term_id;
            }
            break;
        }
    }

    checkPadConnection();

    slavePad();

    if (servePadMode == SERVEPAD_STORE) {
        savePad();
    } else if (servePadMode == SERVEPAD_LOAD) {
        loadPad();
    }

    for (i = 0, contP = controller; i < 2; i++, contP++) {
        old = contP->oldButton = contP->button;
        raw = contP->button = contP->rawData;

        contP->just = ~contP->oldButton & contP->button;

        repeat = 0;
        seed = 1;
        for (j = 0; j < 16; j++) {
            if ((raw & 1) && old) {
                contP->repeatCount[j]++;
            } else {
                contP->repeatCount[j] = 0;
            }
            if (contP->repeatCount[j] > 20) {
                repeat |= seed;
                contP->repeatCount[j] -= 1;
            }
            seed <<= 1;
            raw >>= 1;
            old >>= 1;
        }
        contP->repeat = repeat;
    }
}
