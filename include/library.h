// library.h -- the library functions the game calls: C library, Sony's libraries
//
// Written by hand: the debug info has no prototypes for them, and no SDK header was at hand. They are written down from
// knowledge of the libraries' public interfaces, with the types of types.h. What a matching call confirms is the number of
// parameters and which are int, 64-bit, float or pointer; not const, not signedness, not what a pointer points to.
// Add a function here when a new one turns up.

#ifndef HH_LIBRARY_H
#define HH_LIBRARY_H

#include "types.h"

// C library
int printf(const char *format, ...);
int sprintf(char *buf, const char *format, ...);
void *memcpy(void *dst, const void *src, size_t n);
void *memset(void *dst, int c, size_t n);
int memcmp(const void *a, const void *b, size_t n);
char *strcpy(char *dst, const char *src);
char *strncpy(char *dst, const char *src, size_t n);
char *strcat(char *dst, const char *src);
int strcmp(const char *a, const char *b);
int strncmp(const char *a, const char *b, size_t n);
size_t strlen(const char *s);
char *strrchr(const char *s, int c);
void *malloc(size_t size);
void *memalign(size_t alignment, size_t size);
void free(void *p);
int rand(void);
void exit(int status);
double sin(double x);
double cos(double x);
float sinf(float x);
float cosf(float x);
float tanf(float x);
float sqrtf(float x);
float atan2f(float y, float x);
double atan(double x);

// Sony kernel
int CreateSema(struct SemaParam *param);
int SignalSema(int id);
int WaitSema(int id);
int CreateThread(struct ThreadParam *param);
int StartThread(int id, void *arg);
int ChangeThreadPriority(int id, int priority);
int RotateThreadReadyQueue(int priority);
int GetThreadId(void);
extern int _gp;    // set by the linker; its address is a thread's $gp
int iSignalSema(int id);
int PollSema(int id);
int ReferSemaStatus(int id, struct SemaParam *param);
int ReferThreadStatus(int id, struct ThreadParam *param);
void LoadExecPS2(const char *name, int args, char **argv);
void FlushCache(int operation);

// Sony files, IOP and RPC
int sceOpen(const char *name, int flags, ...);
int sceClose(int fd);
int sceRead(int fd, void *buf, int size);
int sceWrite(int fd, const void *buf, int size);
int sceLseek(int fd, int offset, int where);
int sceFsReset(void);
void sceSifInitRpc(unsigned int mode);
unsigned int sceSifSetDma(sceSifDmaData *data, int n);
int sceSifDmaStat(unsigned int id);
int sceSifRebootIop(const char *image);
int sceSifSyncIop(void);
int sceSifInitIopHeap(void);
int sceSifLoadIopHeap(const char *name, void *addr);
void sceSifSetDChain(void);
void sceSifExitCmd(void);
void *sceSifAllocIopHeap(unsigned int size);
int sceSifFreeIopHeap(void *addr);
int sceSifLoadModule(const char *name, int args, const char *argp);

// Sony disc
int sceCdGetError(void);
int sceCdInit(int mode);
int sceCdMmode(int media);
int sceCdSearchFile(sceCdlFILE *file, const char *name);
int sceCdRead(unsigned int lbn, unsigned int sectors, void *buf, sceCdRMode *mode);
int sceCdSeek(unsigned int lbn);
int sceCdSync(int mode);

// Sony graphics and DMA
void sceGsResetGraph(short mode, short inter, short omode, short ffmode);
void sceGsResetPath(void);
int sceGsSyncPath(int mode, unsigned short timeout);
int sceGsSyncV(int mode);
void sceGsSetDefDBuff(sceGsDBuff *dp, short psm, short w, short h, short ztest, short zpsm, short clear);
int sceGsSwapDBuff(sceGsDBuff *dp, int id);
int sceGsSetHalfOffset(sceGsDrawEnv1 *draw, short centerx, short centery, short halfoff);
int sceGsSetDefLoadImage(sceGsLoadImage *lp, short dbp, short dbw, short dpsm, short x, short y, short w, short h);
int sceGsSetDefStoreImage(sceGsStoreImage *sp, short sbp, short sbw, short spsm, short x, short y, short w, short h);
int sceGsExecLoadImage(sceGsLoadImage *lp, u_long128 *srcaddr);
int sceGsExecStoreImage(sceGsStoreImage *sp, u_long128 *dstaddr);
sceDmaChan *sceDmaGetChan(int id);
sceDmaEnv *sceDmaGetEnv(sceDmaEnv *env);
int sceDmaPutEnv(sceDmaEnv *env);
int sceDmaSync(sceDmaChan *d, int mode, int timeout);
void *sceGsSyncVCallback(int (*function)(int));
int sceGsSetHalfOffset2(sceGsDrawEnv2 *draw, short centerx, short centery, short halfoff);
int sceGsSetDefTexEnv(sceGsTexEnv *tex, int flush, short tbp0, short tbw, short psm, short w, short h, short tfx, short cbp, short cpsm, short cld, short filter);
int sceGsSetDefAlphaEnv(sceGsAlphaEnv *alpha, short pabe);
int sceGsSetDefAlphaEnv2(sceGsAlphaEnv2 *alpha, short pabe);
void sceGsSetDefDBuffDc(sceGsDBuffDc *dp, short psm, short w, short h, short ztest, short zpsm, short clear);
int sceGsSwapDBuffDc(sceGsDBuffDc *dp, int id);
void sceVif1PkInit(sceVif1Packet *packet, u_long128 *base);
void sceVif1PkReset(sceVif1Packet *packet);
void sceVif1PkTerminate(sceVif1Packet *packet);
void sceVif1PkCnt(sceVif1Packet *packet, unsigned int flag);
void sceVif1PkEnd(sceVif1Packet *packet, unsigned int flag);
void sceVif1PkOpenDirectCode(sceVif1Packet *packet, int flag);
void sceVif1PkCloseDirectCode(sceVif1Packet *packet);
void sceVif1PkOpenDirectHLCode(sceVif1Packet *packet, int flag);
void sceVif1PkCloseDirectHLCode(sceVif1Packet *packet);
void sceVif1PkOpenGifTag(sceVif1Packet *packet, u_long128 giftag);
void sceVif1PkCloseGifTag(sceVif1Packet *packet);
unsigned int *sceVif1PkReserve(sceVif1Packet *packet, unsigned int n);
void sceVif1PkAddGsData(sceVif1Packet *packet, unsigned long data);
int sceDmaReset(int mode);
void sceDmaSend(sceDmaChan *d, void *tag);
void sceGifPkInit(sceGifPacket *packet, u_long128 *base);
void sceGifPkReset(sceGifPacket *packet);
void sceGifPkTerminate(sceGifPacket *packet);
void sceGifPkAddGsData(sceGifPacket *packet, unsigned long data);
void sceGifPkOpenGifTag(sceGifPacket *packet, u_long128 giftag);
void sceGifPkCloseGifTag(sceGifPacket *packet);
void sceGifPkEnd(sceGifPacket *packet, unsigned int word0, unsigned int word1, unsigned int flag);
unsigned int *sceGifPkReserve(sceGifPacket *packet, unsigned int n);

// Sony vectors and matrices
void sceVu0ApplyMatrix(sceVu0FVECTOR v0, sceVu0FMATRIX m, sceVu0FVECTOR v1);
void sceVu0MulMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2);
void sceVu0UnitMatrix(sceVu0FMATRIX m);
void sceVu0CopyVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1);
void sceVu0CopyMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1);
void sceVu0InversMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1);
void sceVu0RotMatrixX(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rx);
void sceVu0RotMatrixY(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float ry);
void sceVu0RotMatrixZ(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rz);
void sceVu0CameraMatrix(sceVu0FMATRIX m, sceVu0FVECTOR p, sceVu0FVECTOR zd, sceVu0FVECTOR yd);
void sceVu0RotMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR rot);
void sceVu0TransMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR tv);
void sceVu0ViewScreenMatrix(sceVu0FMATRIX m, float scrz, float ax, float ay, float cx, float cy, float zmin, float zmax, float nearz, float farz);

// Sony memory card
int sceMcInit(void);
int sceMcSync(int mode, int *cmd, int *result);
int sceMcOpen(int port, int slot, const char *name, int mode);
int sceMcClose(int fd);
int sceMcSeek(int fd, int offset, int mode);
int sceMcUnformat(int port, int slot);
int sceMcRead(int fd, void *buf, int size);
int sceMcWrite(int fd, const void *buf, int size);
int sceMcMkdir(int port, int slot, const char *name);
int sceMcFormat(int port, int slot);
int sceMcGetInfo(int port, int slot, int *type, int *free, int *format);
int sceMcGetDir(int port, int slot, const char *name, unsigned int mode, int maxent, sceMcTblGetDir *table);

// Sony pads, sound and fonts
int scePadInit(int mode);
int scePadPortOpen(int port, int slot, u_long128 *addr);
int scePadRead(int port, int slot, unsigned char *rdata);
int scePadGetState(int port, int slot);
int scePadGetReqState(int port, int slot);
int scePadGetSlotMax(int port);
int scePadInfoAct(int port, int slot, int actno, int term);
int scePadSetActAlign(int port, int slot, const unsigned char *data);
int scePadSetActDirect(int port, int slot, const unsigned char *data);
int sceSpu2RemoteInit(void);
int sceSpu2Remote(int mode, ...);
int scePadInfoMode(int port, int slot, int term, int offs);
int scePadSetMainMode(int port, int slot, int offs, int lock);
int scePadInfoPressMode(int port, int slot);
int scePadEnterPressMode(int port, int slot);

// The game's own task system. It was written in assembly, in task.s: the names are its symbols, the parameters' names are guesses
void ttInitTask(void);
int ttStartTask(int level, void (*function)(), int id, int stack, int priority);
void ttStopTask(int level, int id);
void ttDelayTask(int frames);
void ttControlTask(void);
extern int ttRunningNum;
extern char ttTaskDebugFlag;
extern int ttMotherP;

// The program of the vector unit, in the section .vudata: where it starts, and the address in the unit where it runs from. The linker has both
extern u_int lib_vu1_start[];
extern u_int lib_vu1_main[];

// Hardware registers, with the names of Sony's EE and GS User's Manuals
#define T0_MODE ((volatile u_int *) 0x10000010)                    // timer 0: what it counts, and flags
#define D1_CHCR ((volatile u_int *) 0x10009000)                    // DMA channel 1, to vector unit 1: control
#define D1_QWC ((volatile u_int *) 0x10009020)                     // its number of quadwords
#define D1_TADR ((volatile u_int *) 0x10009030)                    // the address of its next tag
#define D2_CHCR ((volatile u_int *) 0x1000A000)                    // DMA channel 2, to the GS: control
#define D_STAT ((volatile u_int *) 0x1000E010)                     // DMA interrupts
#define GS_CSR ((volatile u_long *) 0x12001000)                    // GS: status

// The values of the drawing registers, with the names and parameters of Sony's libgraph.h. Written down from knowledge of it, like the prototypes
#define SCE_GS_SET_RGBAQ(r, g, b, a, q) \
    ((u_long) (r) | ((u_long) (g) << 8) | ((u_long) (b) << 16) | ((u_long) (a) << 24) | ((u_long) (q) << 32))

// Macros of ours, for expressions that repeat so exactly that there must have been one. The names aren't recorded. MIN and MAX compare with
// <= and >=: drafts use these forms, and a matching function is what confirms one
#define MIN(a, b) ((a) <= (b) ? (a) : (b))
#define MAX(a, b) ((a) >= (b) ? (a) : (b))
#define SIGN(x) ((x) < 0 ? -1 : (x) > 0 ? 1 : 0)
#define ABS(x) ((x) > 0 ? (x) : -(x))
#define DEG2RAD(x) ((x) * 3.1415927f / 180.0f)
#define RAD2DEG(x) ((x) * 180.0f / 3.1415927f)
// Angles have 0x100000 to the full circle
#define ANG2RAD(a) (((((a) + 0x80000) & 0xFFFFF) - 0x80000) * 3.1415927f / 524288.0f)
// Adds the n quadwords at p, a packet for the drawing hardware, to an ordering table's list: a DMA tag "ref" that waits for what came before
// (VIF codes FLUSHE and DIRECTHL), and behind it a tag "end", which the next addition overwrites. Every use stands on one line of the original
#define OT_REF(otp, p, n) { \
    *(long *) (otp)->otP = ((long) (u_int) (p) << 32) | (0x30000000 | (n)); \
    ((long *) (otp)->otP)[1] = ((long) (0x51000000 | (n)) << 32) | 0x10000000; \
    ((long *) (otp)->otP)[2] = 0x70000000; \
    ((long *) (otp)->otP)[3] = 0; \
    (otp)->otP++; \
}
// The same; the original's code adds the count n to the tag after the address. It has this form for tables, the other one for sprites
#define OT_DATA(otp, p, n) { \
    *(long *) (otp)->otP = ((long) (u_int) (p) << 32) | 0x30000000 | (n); \
    ((long *) (otp)->otP)[1] = ((long) (0x51000000 | (n)) << 32) | 0x10000000; \
    ((long *) (otp)->otP)[2] = 0x70000000; \
    ((long *) (otp)->otP)[3] = 0; \
    (otp)->otP++; \
}
// Sets where the text goes: column x and line y of the font in use, counted from the top left corner of the screen
#define LOCATE(x, y) \
    if (resolution == 1) { \
        locate(((x) * (pFont->fx + pFont->px) - 320) << 4, ((y) * (pFont->fy + pFont->py) - 224) << 4); \
    } else { \
        locate(((x) * (pFont->fx + pFont->px) - 160) << 4, ((y) * (pFont->fy + pFont->py) - 112) << 4); \
    }
// Sets up a sprite for one part of a picture: p says where the part is in it and how big it is, in pixels. goVsCount has it twelve times,
// each on one line; the values that its assignments leave in registers show that it was in ({ })
#define SPRITE_PART(spr, p) ({ \
    (spr)->prim = 0; \
    (spr)->alpha = 128; \
    (spr)->u0 = (p)->u << 4; \
    (spr)->v0 = (p)->v << 4; \
    (spr)->u1 = ((p)->u + (p)->us) << 4; \
    (spr)->v1 = ((p)->v + (p)->vs) << 4; \
    (spr)->xSize = (p)->us << 4; \
    (spr)->ySize = (p)->vs << 4; \
})
// Gives the sprites that follow in the list palette n of the texture's palettes. Every use stands on one line of the original
#define PLURAL_CLUT(otp, env, n) { \
    setPluralClut(otp, plural, (env)->info.tex01.CBP, (env)->info.tex01.CBP, n); \
    plural++; \
    activePlural[frame & 1]++; \
}
// Notes the address that the function returns to, for debugging. A macro of ours: the original has this one instruction in six functions, and C doesn't give it:
// __builtin_return_address(0) reads the address back from the stack. It is allowed for these six only (AGENTS.md); `rules` checks that
#define SAVE_RA(p) __asm__ volatile("sw $31, 0(%0)" : : "r" (p))
// Plays sound n of secodeTbl, unless it was started in this frame already. Its value is what se_on returns, or 0. Every use stands on one line of
// the original and has an r of its own on the stack, which only an expression in ({ }) gives; the blocks of a do { } while (0) share theirs
#define SE_ON(n) ({ \
    int r = 0; \
    if (seOnTbl[n] == 0) { \
        seOnTbl[n] = 1; \
        r = se_on(1, secodeTbl[n].code, 0, &sound[secodeTbl[n].vab], n); \
    } \
    r; \
})

#endif
