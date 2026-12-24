// dumptag.c -- a hook for looking at the DMA list; it does nothing in the release

#include "common.h"

/*
================
printDmaTag

Leaves nothing: the debug build surely wrote the tags to the host's file.
================
*/
void printDmaTag(sceDmaChan *ch, void *pTag, char *file)
{
}
