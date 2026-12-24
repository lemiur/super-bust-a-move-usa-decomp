// scc.c -- secret commands: recognises sequences of buttons

#include "common.h"

/*
================
initSCC

Returns 1 when there is no memory. The table ends with an entry without a string.
================
*/
int initSCC(SCC *scc, SCCTbl *stbl)
{
    int i;
    int q;

    scc->tbl = stbl;

    q = 0;
    while (stbl->s) {
        q++;
        stbl++;
    }
    scc->q = q;

    if ((scc->buffer = ttMalloc(q * 2)) == NULL) {
        return 1;
    }
    for (i = 0; i < q; i++) {
        scc->buffer[i].n = scc->buffer[i].completed = 0;
    }

    return 0;
}

static const unsigned int SCCdtChar2Mask[] = {
    64, 32, 128, 16, 0, 0, 0, 0, 0, 0, 0, 256, 0, 0, 0, 0, 0, 2048, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 16384, 0, 0, 0, 0, 0, 0, 0, 32768, 0, 0, 0, 0, 0, 8192, 2048, 256, 4096, 0, 0, 0, 0, 0
};

/*
================
checkSCC

Goes one button further. A command is a string of letters, one for each button. The result has a bit set for a
command that was entered whole; it counts only once.
================
*/
int checkSCC(SCC *scc, unsigned int k)
{
    int i;
    int j;
    int result = 0;
    SCCTbl *tbl = scc->tbl;
    SCCBuffer *buffer = scc->buffer;

    for (i = 0; scc->q > i; i++, tbl++, buffer++, result <<= 1) {
        if (!(k && buffer->completed == 0)) {
            continue;
        }
        if (k == SCCdtChar2Mask[tbl->s[buffer->n] - 'A']) {
            buffer->n++;
            if (tbl->s[buffer->n] == 0) {
                buffer->completed = 1;
                for (j = 0; scc->q > j; j++) {
                    scc->buffer[j].n = 0;
                }
                result |= 1;
                return result;
            }
        } else {
            buffer->n = 0;
        }
    }

    return result;
}

/*
================
exitSCC
================
*/
void exitSCC(SCC *scc)
{
    ttFree(scc->buffer);
}
