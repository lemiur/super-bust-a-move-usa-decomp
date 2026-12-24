// sound_fx.c -- sound effects and music through the sound driver on the I/O processor

#include "common.h"

unsigned int sound_alloc_p;
unsigned int sound_alloc_p2;
unsigned char seOnTbl[SE_Q];
Vol vol;
int seqTaskPauseFg;
SpuCommonAttr common_attr __attribute__((aligned(128)));
SpuReverbAttr reverb_attr __attribute__((aligned(128)));
SpuVoiceAttr voice_attr __attribute__((aligned(128)));
char voice_state[64] __attribute__((aligned(128)));

/*
================
se_start
================
*/
void se_start(void)
{
    int loop;
    int seq_table;

    sceSpu2RemoteInit();
    sceSpu2Remote(1, 16392);
    sceSpu2Remote(1, 25);
    sceSpu2Remote(1, 4132, 1, 0);
    seq_table = (int) sceSifAllocIopHeap(5632);
    if (seq_table < 0) {
        printf("\nCan't alloc heap \n");
    }
    sceSpu2Remote(1, 16407, seq_table, 32, 1);
    sceSpu2Remote(1, 16408, 4096);

    for (loop = 0; loop < 2; loop++) {
        sceSpu2Remote(1, 2, loop);
        common_attr.mask = 3;
        common_attr.mvol.left = 0;
        common_attr.mvol.right = 0;
        sceSpu2Remote(1, 28968, &common_attr);
        sceSpu2Remote(1, 8, 0x1FFFFF - loop * 0x20000);
        sceSpu2Remote(1, 6, 0);

        reverb_attr.mask = 1;
        reverb_attr.mode = 0;
        sceSpu2Remote(1, 29460, &reverb_attr);
    }

    sound_alloc_p = 24576;
}

/*
================
se_end
================
*/
void se_end(void)
{
    int loop;

    for (loop = 0; loop < 2; loop++) {
        sceSpu2Remote(1, 2, loop);
        common_attr.mask = 3;
        common_attr.mvol.left = 0;
        common_attr.mvol.right = 0;
        sceSpu2Remote(1, 28968, &common_attr);
        sceSpu2Remote(1, 6, 0);
        reverb_attr.mask = 1;
        reverb_attr.mode = 0;
        sceSpu2Remote(1, 29460, &reverb_attr);
    }

    sceSpu2Remote(1, 20);
}

/*
================
se_malloc

Loads a bank of sounds. snd_p keeps where it is.
================
*/
void se_malloc(int no, SOUND_TYPE *snd_p, int (*sa)[6], RomCtrl *rc)
{
    int loop;
    int iop_vh;
    int iop_vb;
    int vab_id;
    VagAtr *vag_p;
    int junk;    // unused in the original as well
    RomFile *rf = (RomFile *) sa[no][0];

    if (sa[no][5] == 0) {
        sceSpu2Remote(1, 2, 0);
    } else {
        sceSpu2Remote(1, 2, 1);
    }
    snd_p->sound_tbl = sa[no][4];
    snd_p->ee_vh = rc[sa[no][2]].param[0];

    iop_vh = file_trans_iop(rc[sa[no][2]].param[0], rf->romList[sa[no][2]].size);

    iop_vb = file_trans_iop(rc[sa[no][3]].param[0], rf->romList[sa[no][3]].size);
    snd_p->vab_id = vab_id = sceSpu2Remote(1, 16496, iop_vh, -1, sound_alloc_p);

    sceSpu2Remote(1, 16486, iop_vb, vab_id);
    while (!sceSpu2Remote(1, 16485, 0)) {
        if (transDelayFunc) {
            transDelayFunc();
        }
        ttDelayTask(1);
    }
    vag_p = (VagAtr *) (snd_p->ee_vh + 2080);

    for (loop = 0; loop < sa[no][1]; loop++, vag_p += 16) {
        *(int *) &vag_p->reserved = sceSpu2Remote(1, 16480, vab_id, loop + 1, 0);
    }

    sceSifFreeIopHeap((void *) iop_vb);

    if (sa[no][5] == 0) {
        sceSpu2Remote(1, 16482, vab_id);
        sceSifFreeIopHeap((void *) iop_vh);

        snd_p->iop_vh = 0;
    } else {
        snd_p->iop_vh = iop_vh;
    }

    sound_alloc_p = (sound_alloc_p + rf->romList[sa[no][3]].size + 63) & 0xFFFFFFC0;
}

/*
================
se_free
================
*/
void se_free(SOUND_TYPE *snd_p)
{
    if (snd_p->iop_vh) {
        sceSifFreeIopHeap((void *) snd_p->iop_vh);
    }
}

/*
================
se_reverb_kind
================
*/
void se_reverb_kind(int core, int kind, int delay, int back)
{
    sceSpu2Remote(1, 2, core);
    reverb_attr.mask = 25;

    reverb_attr.mode = kind;
    reverb_attr.delay = delay;
    reverb_attr.feedback = back;
    sceSpu2Remote(1, 29460, &reverb_attr);
    sceSpu2Remote(1, 7, kind);
}

/*
================
se_reverb_depth
================
*/
void se_reverb_depth(int core, int left, int right)
{
    sceSpu2Remote(1, 2, core);
    sceSpu2Remote(1, 10, left, right);
}

/*
================
se_reverb_on
================
*/
void se_reverb_on(int core)
{
    sceSpu2Remote(1, 2, core);
    sceSpu2Remote(1, 6, 1);
}

/*
================
se_reverb_off
================
*/
void se_reverb_off(int core)
{
    sceSpu2Remote(1, 2, core);
    sceSpu2Remote(1, 6, 0);
}

/*
================
se_vol
================
*/
void se_vol(int core, int left, int right)
{
    sceSpu2Remote(1, 2, core);
    common_attr.mask = 3;
    common_attr.mvol.left = left;
    common_attr.mvol.right = right;
    sceSpu2Remote(1, 28968, &common_attr);
}

/*
================
se_on

code is the number under which se_off finds the voice again.
================
*/
int se_on(int core, int no, int reverb, SOUND_TYPE *snd_p, int code)
{
    int loop;
    int voice_bit;
    int *snd_tbl_p;
    VagAtr *vag_p;

    if (no == 0) {
        return 0;
    }
    sceSpu2Remote(1, 2, 0);
    sceSpu2Remote(1, 25624, voice_state);

    for (loop = 0; loop < 24; loop++) {
        if (voice_state[loop] != 1) {
            break;
        }
    }
    if (loop == 24) {
        return 0;
    }
    voice_bit = 1 << loop;
    sceSpu2Remote(1, 11, reverb, voice_bit);

    snd_tbl_p = (int *) (snd_p->sound_tbl + no * 28 + 8);
    vag_p = (VagAtr *) (snd_p->ee_vh + 2080 + (no - 1) * 512);

    voice_attr.voice = voice_bit;
    voice_attr.mask = 0x600F3;

    if (code >= SE_VOICE && no < SE_VOICE_END) {
        voice_attr.volume.left = (snd_tbl_p[2] * vol.voice.l) >> 1;
        voice_attr.volume.right = (snd_tbl_p[3] * vol.voice.r) >> 1;
    } else {
        voice_attr.volume.left = (snd_tbl_p[2] * vol.se.l) >> 1;
        voice_attr.volume.right = (snd_tbl_p[3] * vol.se.r) >> 1;
    }
    voice_attr.pitch = 4096;
    voice_attr.note = (snd_tbl_p[0] << 8) | snd_tbl_p[1];
    voice_attr.sample_note = 23040;
    voice_attr.addr = *(unsigned int *) &vag_p->reserved;
    voice_attr.adsr1 = vag_p->adsr1;
    voice_attr.adsr2 = vag_p->adsr2;
    sceSpu2Remote(1, 29760, &voice_attr);

    return voice_bit;
}

/*
================
se_off
================
*/
void se_off(int core, int voice)
{
    sceSpu2Remote(1, 2, core);
    sceSpu2Remote(1, 5, 0, voice);
}

/*
================
se_off_all
================
*/
void se_off_all(int core)
{
    sceSpu2Remote(1, 2, core);
    sceSpu2Remote(1, 5, 0, 0xFFFFFF);
}

/*
================
file_read_iop
================
*/
int file_read_iop(u_char *f_name)
{
    int fd;
    int f_size;
    void *r_buff;

    while ((fd = sceOpen(f_name, 1)) == -1) {
    }
    while ((f_size = sceLseek(fd, 0, 2)) == -1) {
    }
    r_buff = sceSifAllocIopHeap(f_size);
    if ((int) r_buff == -1) {
        printf("cannot allocate IOP memory.\n");
    }
    while (sceSifLoadIopHeap(f_name, r_buff) == -1) {
    }
    sceClose(fd);
    return (int) r_buff;
}

/*
================
file_trans_iop

Copies size bytes to the I/O processor and returns their address there.
================
*/
int file_trans_iop(unsigned int addr, unsigned int size)
{
    int i;
    int dmaID;
    int dma_num;
    void *r_buff;
    sceSifDmaData _sdd;
    sceSifDmaData *sdd;

    sdd = &_sdd;

    size = (size + 15) & 0xFFFFFFF0;

    r_buff = sceSifAllocIopHeap(size);
    if ((int) r_buff == -1) {
        // nothing under this test in the release
    }

    dma_num = size / 65536;
    sceSifSetDChain();

    for (i = 0; i <= dma_num; i++) {
        sdd->data = addr + i * 0x10000;
        sdd->addr = (int) r_buff + i * 0x10000;
        sdd->size = 0x10000;
        sdd->mode = 0;

        FlushCache(0);
        while ((dmaID = sceSifSetDma(sdd, 1)) == 0) {
        }
        while (sceSifDmaStat(dmaID) >= 0) {
            if (transDelayFunc) {
                transDelayFunc();
            }
            ttDelayTask(1);
        }
    }

    return (int) r_buff;
}

/*
================
seq_malloc

Loads a piece of music for the sound bank snd_p.
================
*/
void seq_malloc(int no, SEQ_CONTROL *seq_p, SOUND_TYPE *snd_p, RomCtrl *rc)
{
    int romNo = seqTbl[no][1];
    RomFile *rf = (RomFile *) seqTbl[no][0];

    seq_p->iop_seq = file_trans_iop(rc[romNo].param[0], rf->romList[romNo].size);
    seq_p->snd_p = &snd_p[seqTbl[no][2]];
}

/*
================
seq_free
================
*/
void seq_free(SEQ_CONTROL *seq_p)
{
    sceSpu2Remote(1, 16482, seq_p->snd_p->vab_id);
    sceSifFreeIopHeap((void *) seq_p->iop_seq);
}

/*
================
seq_on
================
*/
void seq_on(int no, int rept, SeqCtrl *ctrl, SEQ_CONTROL *seq_p)
{
    ctrl->no = no;
    ctrl->repeat_n = rept;
    ctrl->exit_req = ctrl->exit_note = 0;
    ctrl->seq_p = seq_p;
    ctrl->vol = seqTbl[no][3];
    ctrl->defaultTempo = seqTbl[no][4];
    seqTaskPauseFg = 0;
    ttStartTask(TGROUP_SYS, sequenceTask, (int) ctrl, 4096, TPRIO_PAUSEAFTER);
}

/*
================
seq_tempo
================
*/
void seq_tempo(SeqCtrl *ctrl, int tempo, int time)
{
    if (tempo == 0) {
        tempo = ctrl->defaultTempo;
    }
    sceSpu2Remote(1, 16437, ctrl->access_num, tempo, time);
}

/*
================
seq_pause

Turns the music down to nothing.
================
*/
void seq_pause(SeqCtrl *ctrl)
{
    seq_volume(ctrl, -2048, 1);
}

/*
================
seq_restart
================
*/
void seq_restart(SeqCtrl *ctrl)
{
    seq_volume(ctrl, 2048, 1);
}

/*
================
seq_volume
================
*/
void seq_volume(SeqCtrl *ctrl, int volume, int time)
{
    int volf;

    if (volume < 0) {
        volf = 1;
        volume = -volume;
    } else {
        volf = 0;
    }

    volume = (((ctrl->vol * volume) >> 12) * gameConfig.bgmVolume) >> 8;

    if (volf == 0) {
        sceSpu2Remote(1, 16438, ctrl->access_num, volume, time);
    } else {
        sceSpu2Remote(1, 16439, ctrl->access_num, volume, time);
    }
}

/*
================
sequenceTask

Plays a piece of music, and starts it again at its end when it was asked for.
================
*/
void sequenceTask(int param)
{
    int seq;
    int vab;    // unused in the original as well
    SeqCtrl *ctrl = (SeqCtrl *) param;

    sceSpu2Remote(1, 2, 1);

    ctrl->access_num = seq = sceSpu2Remote(1, 0x4031, ctrl->seq_p->iop_seq, ctrl->seq_p->snd_p->vab_id);
    sceSpu2Remote(1, 0x4055);
    sceSpu2Remote(1, 0x4043, seq, (ctrl->vol * vol.seq.l) >> 8, (ctrl->vol * vol.seq.r) >> 8);
    sceSpu2Remote(1, 0x4042, seq, 1, ctrl->repeat_n ? ctrl->repeat_n : 0);

    while (1) {
        if (seqTaskPauseFg == 0) {
            if (!(sceSpu2Remote(1, 0x4009, seq, 0) && ctrl->exit_req == 0)) {
                break;
            }
            sceSpu2Remote(1, 2, 1);
            sceSpu2Remote(0, 0x4040);
        }
        ttDelayTask(1);
    }

    se_off_all(1);
    sceSpu2Remote(1, 0x4045, seq);
    sceSpu2Remote(1, 0x4041, seq);

    ctrl->exit_note = 1;
}

/*
================
initSeOnTbl

SE_ON starts a sound only once until this is called again.
================
*/
void initSeOnTbl(void)
{
    int i;

    for (i = 0; i < SE_Q; i++) {
        seOnTbl[i] = 0;
    }
}

/*
================
soundMono
================
*/
void soundMono(void)
{
    sceSpu2Remote(1, 16457, 0);
}

/*
================
soundStereo
================
*/
void soundStereo(void)
{
    sceSpu2Remote(1, 16466, 0);
}
