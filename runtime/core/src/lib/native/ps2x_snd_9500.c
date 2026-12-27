/* port 9500: NATIVE SOUND. See ps2x_snd_9500.h for what this is and why.
 *
 * Map of this file (RWA / LIBSD / SDRDRV addresses are the IOP modules' own, from decomp/iop/rwa):
 *   1. answers to the game        EeRequest 0x10EA0 (SIF command 1 to the EE)
 *   2. the chip library           sceSdSetParam / SetSwitch / SetAddr / SetCoreAttr / SetEffectAttr (LIBSD)
 *   3. the sound effect device    SpuOpen 0xA3F0, VoiceInit 0xBA88, VoiceSync 0xBB60, SpuUpdate 0xA8EC ... (RWA)
 *   4. music streams              StreamUpdate 0x1B260, StreamPrepare 0x1D07C, StreamQuery 0x1B190, EeLinkResume
 *                                 0x16C98, the sample streamer (RWA) - here: the RWS file read into a ring on the
 *                                 chip's own voices, which the EE hands out (commands 0x1E..0x23 as on the PS2)
 *   5. the game's commands        RpcCommand 0x10768, RpcDispatch 0x17A40 (RWA)
 *   6. the sound remote           SDRDRV's sceSdRemote (the movie code's calls)
 */
#include "ps2x_hwuse_12400.h" /* port 12400 (log) */
#include "ps2x_snd_9500.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static Snd9500Host H;
static int g_ready;

static void sndLog(const char *fmt, ...)
{
    char line[512];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(line, sizeof line, fmt, ap);
    va_end(ap);
    if (H.log)
        H.log(line);
}

/* at most `n` lines of one kind */
#define LOG_LIMITED(counter, n, ...)                                                                                   \
    do                                                                                                                 \
    {                                                                                                                  \
        static int counter = 0;                                                                                        \
        if (counter < (n))                                                                                             \
        {                                                                                                              \
            ++counter;                                                                                                 \
            sndLog(__VA_ARGS__);                                                                                       \
        }                                                                                                              \
    } while (0)

static uint32_t rd32(const uint8_t *p) { return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }
static uint16_t rd16(const uint8_t *p) { return (uint16_t)(p[0] | p[1] << 8); }
static void wr32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}
static void wr16(uint8_t *p, uint16_t v)
{
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
}

static void lock(void)
{
    if (H.chipLock)
        H.chipLock(1);
}
static void unlock(void)
{
    if (H.chipLock)
        H.chipLock(0);
}

/* ======================================================================================== 1. answers to the game */

/* EeRequest 0x10EA0: kind +0x10, v5 +0x14, b +0x18, a +0x1C, bytes +0x20, v6 +0x24, v7 +0x28, last +0x2C. With data,
 * the bytes go from IOP b to EE a. Kind 3 goes out as 0xB. The answers are sent once the chip's lock is let go (the
 * game's handler only runs later, as a queued call, like the IOP's command did). */
typedef struct
{
    uint32_t packet[12];
    uint32_t eeDst;
    uint32_t bytes;
    uint8_t *data;
} Answer;

#define ANSWERS 512u
static Answer g_answers[ANSWERS];
static unsigned g_answerHead, g_answerTail;

static void answerRaw(const uint32_t packet[12], uint32_t eeDst, const void *data, uint32_t bytes)
{
    if (g_answerTail - g_answerHead >= ANSWERS)
    {
        LOG_LIMITED(s_full, 4, "[audio] port 9500: answer queue full, one dropped (kind 0x%X)", packet[4]);
        return;
    }
    Answer *a = &g_answers[g_answerTail % ANSWERS];
    memcpy(a->packet, packet, sizeof a->packet);
    a->eeDst = eeDst;
    a->bytes = 0;
    a->data = 0;
    if (data && bytes)
    {
        a->data = (uint8_t *)malloc(bytes);
        if (a->data)
        {
            memcpy(a->data, data, bytes);
            a->bytes = bytes;
        }
    }
    ++g_answerTail;
}

static void answerFull(uint32_t kind, uint32_t v5, uint32_t b, uint32_t a, uint32_t bytes, uint32_t v6, uint32_t v7,
                       const void *data)
{
    uint32_t p[12] = {0};
    p[4] = kind == 3 ? 0xBu : kind;
    p[5] = v5;
    p[6] = b;
    p[7] = a;
    p[8] = bytes;
    p[9] = v6;
    p[10] = v7;
    p[11] = 1;
    answerRaw(p, a, data, data ? bytes : 0);
}

/* Answer(c, kind, w5, w6, w7) of RpcDispatch: no data */
static void answer(uint32_t kind, uint32_t r, uint32_t p, uint32_t q)
{
    answerFull(kind, r, 0, 0, 0, p, q, 0);
}

static void flushAnswers(void)
{
    for (;;)
    {
        Answer a;
        lock();
        if (g_answerHead == g_answerTail)
        {
            unlock();
            return;
        }
        a = g_answers[g_answerHead % ANSWERS];
        ++g_answerHead;
        unlock();
        if (H.answer)
            H.answer(a.packet, a.eeDst, a.data, a.bytes);
        free(a.data);
    }
}

/* ======================================================================================== 2. the chip library (LIBSD) */

/* sceSdSetParam's register table, by entry >> 8 */
static const uint16_t kParamReg[0x29] = {
    0x000, 0x002, 0x004, 0x006, 0x008, 0x00A, 0x00C, 0x00E, /* VOLL VOLR PITCH ADSR1 ADSR2 ENVX VOLXL VOLXR */
    0x198, 0x760, 0x762, 0x764, 0x766, 0x768, 0x76A, 0x76C, /* MMIX MVOLL MVOLR EVOLL EVOLR AVOLL AVOLR BVOLL */
    0x76E, 0x770, 0x772, 0x180, 0x184, 0x1A0, 0x1A4, 0x340, /* BVOLR MVOLXL MVOLXR PMON NON KON KOFF ENDX */
    0x188, 0x18C, 0x190, 0x194, 0x2E0, 0x33C, 0x1A8, 0x19C, /* VMIXL VMIXEL VMIXR VMIXER ESA EEA TSA IRQA */
    0x1C0, 0x1C4, 0x1C8, 0x19A, 0x1A8, 0x1AC, 0x1AE, 0x1B0, /* SSA LSAX NAX ATTR ... */
    0x344};

/* port 9502: 12-17 12:54 AM CT, the game froze when he paused (to skip) the Lisa cutscene in the sanitarium.
 * The pause (0x1813C8) stops the cutscene stream and asks for VoiceTrans (sound remote 0x80D0), which read IOP memory
 * through the runtime's readIopMemory, so it took the IOP's lock while holding the sound chip's lock. The IOP thread
 * takes them the other way round (a SIF DMA into IOP memory notes it to the chip, 4816): each waited for the other.
 * Now IOP memory is read straight from the chip's view of it (as the AutoDMA reads it, 9501), no IOP lock. */
static int iopCopy(uint32_t addr, void *dst, uint32_t bytes)
{
    if (H.iopPtr)
    {
        const uint8_t *p = H.iopPtr(addr, bytes);
        if (!p)
            return 0;
        memcpy(dst, p, bytes);
        return 1;
    }
    return 0; /* (never H.iopRead under the chip's lock: see above) */
}

static void W(uint32_t off, uint16_t v)
{
    if (H.spuWrite)
        H.spuWrite(off & 0x7FEu, v);
}
static uint16_t R(uint32_t off) { return H.spuRead ? H.spuRead(off & 0x7FEu) : 0u; }

static uint32_t paramOffset(uint32_t entry)
{
    const uint32_t idx = (entry >> 8) & 0xFFu;
    if (idx > 0x28u)
        return 0xFFFFFFFFu;
    return kParamReg[idx] + (entry & 1u) * ((entry & 0x80u) ? 0x28u : 0x400u) + (entry & 0x3Eu) * 8u;
}

static void sdSetParam(uint32_t entry, uint32_t value)
{
    const uint32_t off = paramOffset(entry);
    if (off != 0xFFFFFFFFu)
        W(off, (uint16_t)value);
}

static uint32_t sdGetParam(uint32_t entry)
{
    const uint32_t off = paramOffset(entry);
    return off != 0xFFFFFFFFu ? R(off) : 0u;
}

static uint32_t switchOffset(uint32_t entry)
{
    const uint32_t idx = (entry >> 8) & 0xFFu;
    if (idx > 0x28u)
        return 0xFFFFFFFFu;
    return kParamReg[idx] + ((entry & 1u) << 10);
}

static void sdSetSwitch(uint32_t entry, uint32_t value)
{
    const uint32_t off = switchOffset(entry);
    if (off == 0xFFFFFFFFu)
        return;
    W(off, (uint16_t)value);
    W(off + 2u, (uint16_t)((value >> 16) & 0xFFu));
}

static uint32_t sdGetSwitch(uint32_t entry)
{
    const uint32_t off = switchOffset(entry);
    if (off == 0xFFFFFFFFu)
        return 0;
    return R(off) | ((uint32_t)(R(off + 2u) & 0xFFu) << 16);
}

static uint32_t addrOffset(uint32_t entry)
{
    const uint32_t idx = (entry >> 8) & 0xFFu;
    if (idx > 0x28u)
        return 0xFFFFFFFFu;
    return kParamReg[idx] + ((entry & 1u) << 10) + (entry & 0x3Eu) * 6u;
}

static void sdSetAddr(uint32_t entry, uint32_t addr)
{
    const uint32_t off = addrOffset(entry);
    if (off == 0xFFFFFFFFu)
        return;
    W(off, (uint16_t)(addr >> 17));
    if (((entry >> 8) & 0xFFu) != 0x1Du) /* EEA: the high half only */
        W(off + 2u, (uint16_t)((addr >> 1) & 0xFFF8u));
}

static uint32_t sdGetAddr(uint32_t entry)
{
    const uint32_t off = addrOffset(entry);
    if (off == 0xFFFFFFFFu)
        return 0;
    if (((entry >> 8) & 0xFFu) == 0x1Du)
        return ((uint32_t)R(off) << 17) | 0x1FFFFu;
    return ((uint32_t)R(off) << 17) | ((uint32_t)R(off + 2u) << 1);
}

static uint32_t g_spdifMode;
static const uint8_t kAttrBit[4] = {0, 7, 6, 14};

static void sdSetCoreAttr(uint32_t entry, uint32_t value)
{
    const uint32_t core = entry & 1u, sel = entry & 0xEu, attr = 0x19Au + core * 0x400u;
    if (sel == 0xAu)
    {
        g_spdifMode = value; /* the digital output: nothing on the PC */
        return;
    }
    if (sel == 8u)
    {
        W(attr, (uint16_t)((R(attr) & ~0x3F00u) | ((value & 0x3Fu) << 8)));
        return;
    }
    if (sel == 0u || (sel >> 1) >= 4u)
        return;
    {
        const uint16_t bit = (uint16_t)(1u << kAttrBit[sel >> 1]);
        const uint16_t now = R(attr);
        W(attr, value ? (uint16_t)(now | bit) : (uint16_t)(now & ~bit));
    }
}

static uint32_t sdGetCoreAttr(uint32_t entry)
{
    const uint32_t core = entry & 1u, sel = entry & 0xEu;
    const uint16_t a = R(0x19Au + core * 0x400u);
    switch (sel)
    {
    case 2: return (a >> 7) & 1u;
    case 4: return (a >> 6) & 1u;
    case 6: return (a >> 14) & 1u;
    case 8: return (a >> 8) & 0x3Fu;
    case 0xA: return g_spdifMode;
    default: return 0;
    }
}

/* sceSdSetEffectAttr: the reverb presets (32 halfwords each) and their work area sizes (in 8-byte units) */
static const uint16_t kEffectBlocks[10] = {0x2, 0x4D8, 0x3E8, 0x908, 0xDFC, 0x15BC, 0x1ED8, 0x3008, 0x3008, 0x780};
static const uint16_t kPreset[10][32] = {
    {0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0001, 0x0001, 0x0000, 0x0000,
     0x0000, 0x0000, 0x0000, 0x0000, 0x0001, 0x0001, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
     0x0000, 0x0000, 0x0000, 0x0000},
    {0x007D, 0x005B, 0x6D80, 0x54B8, 0xBED0, 0x0000, 0x0000, 0xBA80, 0x5800, 0x5300, 0x04D6, 0x0333, 0x03F0, 0x0227,
     0x0374, 0x01EF, 0x0336, 0x01B7, 0x0335, 0x01B6, 0x0334, 0x01B5, 0x0334, 0x01B5, 0x0334, 0x01B5, 0x01B4, 0x0136,
     0x00B8, 0x005C, 0x8000, 0x8000},
    {0x0033, 0x0025, 0x70F0, 0x4FA8, 0xBCE0, 0x4410, 0xC0F0, 0x9C00, 0x5280, 0x4EC0, 0x03E4, 0x031B, 0x03A4, 0x02AF,
     0x0372, 0x0266, 0x031C, 0x025D, 0x025C, 0x018E, 0x022F, 0x0135, 0x01D2, 0x00B7, 0x018F, 0x00B5, 0x00B4, 0x0080,
     0x004C, 0x0026, 0x8000, 0x8000},
    {0x00B1, 0x007F, 0x70F0, 0x4FA8, 0xBCE0, 0x4510, 0xBEF0, 0xB4C0, 0x5280, 0x4EC0, 0x0904, 0x076B, 0x0824, 0x065F,
     0x07A2, 0x0616, 0x076C, 0x05ED, 0x05EC, 0x042E, 0x050F, 0x0305, 0x0462, 0x02B7, 0x042F, 0x0265, 0x0264, 0x01B2,
     0x0100, 0x0080, 0x8000, 0x8000},
    {0x00E3, 0x00A9, 0x6F60, 0x4FA8, 0xBCE0, 0x4510, 0xBEF0, 0xA680, 0x5680, 0x52C0, 0x0DFB, 0x0B58, 0x0D09, 0x0A3C,
     0x0BD9, 0x0973, 0x0B59, 0x08DA, 0x08D9, 0x05E9, 0x07EC, 0x04B0, 0x06EF, 0x03D2, 0x05EA, 0x031D, 0x031C, 0x0238,
     0x0154, 0x00AA, 0x8000, 0x8000},
    {0x01A5, 0x0139, 0x6000, 0x5000, 0x4C00, 0xB800, 0xBC00, 0xC000, 0x6000, 0x5C00, 0x15BA, 0x11BB, 0x14C2, 0x10BD,
     0x11BC, 0x0DC1, 0x11C0, 0x0DC3, 0x0DC0, 0x09C1, 0x0BC4, 0x07C1, 0x0A00, 0x06CD, 0x09C2, 0x05C1, 0x05C0, 0x041A,
     0x0274, 0x013A, 0x8000, 0x8000},
    {0x033D, 0x0231, 0x7E00, 0x5000, 0xB400, 0xB000, 0x4C00, 0xB000, 0x6000, 0x5400, 0x1ED6, 0x1A31, 0x1D14, 0x183B,
     0x1BC2, 0x16B2, 0x1A32, 0x15EF, 0x15EE, 0x1055, 0x1334, 0x0F2D, 0x11F6, 0x0C5D, 0x1056, 0x0AE1, 0x0AE0, 0x07A2,
     0x0464, 0x0232, 0x8000, 0x8000},
    {0x0003, 0x0003, 0x7FFF, 0x7FFF, 0x0000, 0x0000, 0x0000, 0x8100, 0x0000, 0x0000, 0x1FFD, 0x0FFD, 0x1009, 0x0009,
     0x0000, 0x0000, 0x1009, 0x0009, 0x1FFF, 0x1FFF, 0x1FFE, 0x1FFE, 0x1FFE, 0x1FFE, 0x1FFE, 0x1FFE, 0x1008, 0x1004,
     0x0008, 0x0004, 0x8000, 0x8000},
    {0x0003, 0x0003, 0x7FFF, 0x7FFF, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x1FFD, 0x0FFD, 0x1009, 0x0009,
     0x0000, 0x0000, 0x1009, 0x0009, 0x1FFF, 0x1FFF, 0x1FFE, 0x1FFE, 0x1FFE, 0x1FFE, 0x1FFE, 0x1FFE, 0x1008, 0x1004,
     0x0008, 0x0004, 0x8000, 0x8000},
    {0x0017, 0x0013, 0x70F0, 0x4FA8, 0xBCE0, 0x4510, 0xBEF0, 0x8500, 0x5F80, 0x54C0, 0x0371, 0x02AF, 0x02E5, 0x01DF,
     0x02B0, 0x01D7, 0x0358, 0x026A, 0x01D6, 0x011E, 0x012D, 0x00B1, 0x011F, 0x0059, 0x01A0, 0x00E3, 0x0058, 0x0040,
     0x0028, 0x0014, 0x8000, 0x8000},
};

static void ramZero(uint32_t addr, uint32_t bytes)
{
    static const uint8_t zero[0x800] = {0};
    while (bytes)
    {
        const uint32_t n = bytes < sizeof zero ? bytes : (uint32_t)sizeof zero;
        if (H.ramWrite)
            H.ramWrite(addr, zero, n);
        addr += n;
        bytes -= n;
    }
}

static void effectPair(uint32_t off, uint16_t value)
{
    const uint32_t v = (uint32_t)value << 2;
    W(off, (uint16_t)(v >> 16));
    W(off + 2u, (uint16_t)v);
}

static int sdSetEffectAttr(uint32_t core, uint32_t mode, int16_t depthL, int16_t depthR, uint32_t delay, uint32_t feedback)
{
    const int clear = (mode & 0x100u) != 0;
    uint16_t h[32];
    uint32_t i, start, size;
    const uint32_t attr = 0x19Au + core * 0x400u;
    int wasOn;
    mode &= 0xFFu;
    if (mode >= 10u)
        return -100;
    size = (uint32_t)kEffectBlocks[mode] << 3;
    start = (((uint32_t)R(0x33Cu + core * 0x400u) << 17) | 0x1FFFFu) - (size - 1u);
    memcpy(h, kPreset[mode], sizeof h);
    if (mode == 7u || mode == 8u)
    {
        const uint32_t d = delay + 1u;
        h[10] = (uint16_t)((d << 6) - h[0]);
        h[11] = (uint16_t)((d << 5) - h[1]);
        h[16] = (uint16_t)(h[17] + (d << 5));
        h[12] = (uint16_t)(h[13] + (d << 5));
        h[27] = (uint16_t)(h[29] + (d << 5));
        h[26] = (uint16_t)(h[28] + (d << 5));
        h[7] = (uint16_t)(feedback * 258u);
    }
    wasOn = (R(attr) & 0x80u) != 0;
    W(attr, (uint16_t)(R(attr) & ~0x80u));
    W(0x764u + core * 0x28u, (uint16_t)depthL);
    W(0x766u + core * 0x28u, (uint16_t)depthR);
    for (i = 0; i < 32u; ++i)
    {
        if (i < 2u)
            effectPair(core * 0x400u + (0x172u + 2u * i) * 2u, h[i]);
        else if (i < 10u)
            W(0x774u + core * 0x28u + 2u * (i - 2u), h[i]);
        else if (i < 30u)
            effectPair(core * 0x400u + (0x176u + 2u * (i - 10u)) * 2u, h[i]);
        else
            W(0x784u + core * 0x28u + 2u * (i - 30u), h[i]);
    }
    W(0x2E0u + core * 0x400u, (uint16_t)(start >> 17));
    W(0x2E2u + core * 0x400u, (uint16_t)(start >> 1));
    if (clear)
        ramZero(start, size);
    if (wasOn)
        W(attr, (uint16_t)(R(attr) | 0x80u));
    return 0;
}

/* ======================================================================================== 3. the sound effect device */

#define DEVICE_ADDR 0x53AF0u /* where RWA's device was (the game only passes it back) */
#define TABLE_BYTES 0x680u
#define VOICES 48u

static uint8_t g_dev[TABLE_BYTES]; /* the game's voice table (48 x 32 bytes + mix/effect words), sent with 0x14 */
static struct
{
    uint32_t open, voiceCount, cores, frameCallback;
    uint32_t keyOn[2], keyOff[2];
    uint32_t mixSent[8], mixMaskSent[2];
    uint32_t masterSent, effectSent, delaySent, feedbackSent, outputModeSent;
    int16_t effectVolumeSent[2];
    /* sceSdEffectAttr as SpuSetEffect leaves it */
    uint32_t attrMode, attrDelay, attrFeedback;
    int16_t attrDepth[2];
    /* SpuSuspend's saves */
    uint16_t saveMain[2][2], save800[2], saveMaster[2][2], saveAttr2[2], saveAttr6[2], saveAttrA;
} D;

typedef struct
{
    uint32_t index, sdv, pitchSent, sent0C, volL, volR, volLSent, volRSent, flags;
} VoiceState;
static VoiceState g_vs[VOICES];

/* the game's slot fields */
enum
{
    S_STATE = 0,
    S_START = 4,
    S_LOOP = 8,
    S_RATE = 0xC,
    S_VOLUME = 0x10,
    S_POSITION = 0x14,
    S_SIZE = 0x18,
    S_FLAGS = 0x1C
};
enum
{
    T_MIX = 0x630,
    T_MIXMASK = 0x650,
    T_EFFECT = 0x658,
    T_EFFECTVOL = 0x65C,
    T_MASTER = 0x660,
    T_OUTPUT = 0x664,
    T_DELAY = 0x668,
    T_FEEDBACK = 0x66C
};

static uint8_t *slot(const VoiceState *v) { return g_dev + (v->index % VOICES) * 32u; }
static uint32_t slotGet(const VoiceState *v, uint32_t off) { return rd32(slot(v) + off); }
static void slotSet(const VoiceState *v, uint32_t off, uint32_t value) { wr32(slot(v) + off, value); }

static void voiceKeyOff(const VoiceState *v) { D.keyOff[v->sdv & 1u] |= 1u << (v->sdv >> 1); }

static void voiceSetPitch(VoiceState *v) /* 0xBDF4 */
{
    const int32_t rate = (int32_t)(slotGet(v, S_RATE) << 12);
    sdSetParam((v->sdv | 0x200u) & 0xFFFFu, (uint32_t)(rate / 48000) & 0xFFFFu);
}

static void voiceStart(VoiceState *v) /* 0xBCF8 */
{
    const uint32_t start = slotGet(v, S_START), size = slotGet(v, S_SIZE);
    if (start < 0x5010u)
        return;
    sdSetAddr((v->sdv | 0x2040u) & 0xFFFFu, start + (size << 4) / 0x1Cu);
    sdSetParam((v->sdv | 0x300u) & 0xFFFFu, ((size ? 0x1Bu : 0u) & 0x7Fu) << 8 | 0xFFu);
    sdSetParam((v->sdv | 0x400u) & 0xFFFFu, 7u);
    D.keyOn[v->sdv & 1u] |= 1u << (v->sdv >> 1);
    if (!(slotGet(v, S_FLAGS) & 1u))
        slotSet(v, S_LOOP, 0x5000u);
}

static void voiceSetVolume(VoiceState *v) /* 0xBEB4 (RWA's "key on": volumes as the voice starts) */
{
    uint32_t left = v->volL, right = v->volR;
    if (slotGet(v, S_FLAGS) & 4u)
    {
        left = 0u - left;
        v->flags |= 4u;
    }
    else
        v->flags &= ~4u;
    sdSetParam(v->sdv & 0xFFFFu, (uint32_t)((int32_t)left >> 1) & 0x7FFFu);
    v->volLSent = v->volL;
    v->flags &= ~8u;
    if (slotGet(v, S_FLAGS) & 2u)
    {
        right = 0u - right;
        v->flags |= 2u;
    }
    else
        v->flags &= ~2u;
    sdSetParam((v->sdv | 0x100u) & 0xFFFFu, (uint32_t)((int32_t)right >> 1) & 0x7FFFu);
    v->volRSent = v->volR;
    v->flags &= ~0x10u;
}

static uint32_t voiceGetPosition(const VoiceState *v) /* 0xBE28 */
{
    int32_t played;
    if (slotGet(v, S_STATE) == 2u)
        return slotGet(v, S_SIZE);
    played = (int32_t)(sdGetAddr((v->sdv | 0x2240u) & 0xFFFFu) - slotGet(v, S_START));
    if (played < 0)
        played = 0;
    return (uint32_t)((int32_t)((uint32_t)played * 28u) / 16);
}

static int voiceSounding(const VoiceState *v)
{
    /* RWA reads ENVX here; the chip runs only when the sound card asks for samples (every ~20 ms), so a voice keyed
     * on this frame may still read 0: it counts as sounding while its envelope runs */
    return H.voiceSounding ? H.voiceSounding((int)(v->sdv & 1u), (int)(v->sdv >> 1)) : (sdGetParam((v->sdv | 0x500u) & 0xFFFFu) & 0xFFFFu) != 0;
}

static void voiceSync(VoiceState *v) /* 0xBB60 */
{
    uint32_t left, right;
    if (slotGet(v, S_START) == 0u && slotGet(v, S_STATE) == 2u)
        slotSet(v, S_STATE, 1u);
    if (slotGet(v, S_STATE) == 2u)
        voiceKeyOff(v);
    if (slotGet(v, S_STATE) == 1u)
        voiceKeyOff(v);
    if (v->pitchSent != slotGet(v, S_RATE))
        voiceSetPitch(v);
    v->pitchSent = slotGet(v, S_RATE);
    left = (uint32_t)((int32_t)slotGet(v, S_VOLUME) >> 16);
    v->volL = left;
    right = rd16(slot(v) + S_VOLUME);
    v->volR = right;
    if (slotGet(v, S_STATE) == 2u)
    {
        voiceStart(v);
        return;
    }
    if (slotGet(v, S_STATE) != 4u)
        return;
    if (!voiceSounding(v))
    {
        voiceKeyOff(v);
        slotSet(v, S_STATE, 1u);
        return;
    }
    if (!(slotGet(v, S_FLAGS) & 1u))
        sdSetAddr((v->sdv | 0x2140u) & 0xFFFFu, 0x5010u);
}

static void voiceInit(uint32_t i) /* 0xBA88 */
{
    VoiceState *v = &g_vs[i];
    memset(v, 0, sizeof *v);
    v->index = i;
    slotSet(v, S_START, 0x5000u);
    slotSet(v, S_LOOP, 0x5000u);
    slotSet(v, S_STATE, 3u);
    slotSet(v, S_RATE, 0x5622u);
    slotSet(v, S_FLAGS, 0u);
    v->pitchSent = 0x5622u;
    v->sdv = (i >= 24u ? 1u : 0u) | (i % 24u) << 1;
    v->volL = v->volR = 0x7FFFu;
    sdSetAddr((v->sdv | 0x2040u) & 0xFFFFu, slotGet(v, S_START));
    voiceSetPitch(v);
    voiceSetVolume(v);
}

/* port 9506: RWA's volume slide (0xBFB4), the missing half of a voice's volume (12-19: the radio static is
 * missing on every renderer). RWA sets a voice's volume as it starts (0xBEB4, voiceSetVolume above) and from then on
 * a thread of its own (0xA348, woken by RWA's sound-card alarm) moves every voice the game has taken (the table's
 * byte +0x600 + n, set by the game's AllocateSpuVoice 0x2EAF70) towards the volume the game asks for now, with the
 * chip's linear volume sweeps, and sets it exactly once the chip is within 0x180 of it. 9500 had only the first half,
 * so a sound that starts quiet and is faded up kept its starting volume: the radio static and the heartbeat start at
 * 0 and follow the nearest monster (StepBlend_133068), 3D sounds follow their distance, fades out. Same steps and the
 * same sweep table as RWA (rwa.irx data 0x1E284); run once per sound card block, before it plays.
 * PS2X_9506_OFF=1: volumes only as a voice starts, as before. */
static const uint8_t kSweep9506[256] = {
    0x00, 0x43, 0x3D, 0x3A, 0x38, 0x37, 0x35, 0x34, 0x33, 0x33, 0x32, 0x32, 0x31, 0x31, 0x30, 0x2F,
    0x2F, 0x2F, 0x2F, 0x2E, 0x2E, 0x2E, 0x2E, 0x2E, 0x2D, 0x2D, 0x2C, 0x2C, 0x2C, 0x2C, 0x2B, 0x2B,
    0x2B, 0x2B, 0x2B, 0x2B, 0x2B, 0x2B, 0x2A, 0x2A, 0x2A, 0x2A, 0x2A, 0x2A, 0x2A, 0x29, 0x29, 0x29,
    0x29, 0x29, 0x29, 0x29, 0x28, 0x28, 0x28, 0x28, 0x28, 0x28, 0x28, 0x28, 0x27, 0x27, 0x27, 0x27,
    0x27, 0x27, 0x27, 0x27, 0x27, 0x27, 0x27, 0x27, 0x27, 0x27, 0x27, 0x26, 0x26, 0x26, 0x26, 0x26,
    0x26, 0x26, 0x26, 0x26, 0x26, 0x26, 0x26, 0x26, 0x26, 0x25, 0x25, 0x25, 0x25, 0x25, 0x25, 0x25,
    0x25, 0x25, 0x25, 0x25, 0x25, 0x25, 0x24, 0x24, 0x24, 0x24, 0x24, 0x24, 0x24, 0x24, 0x24, 0x24,
    0x24, 0x24, 0x24, 0x24, 0x24, 0x24, 0x24, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23,
    0x23, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23,
    0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22,
    0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22,
    0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21,
    0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21,
    0x21, 0x21, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
    0x20, 0x20, 0x20, 0x20, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F,
    0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F,
};

static int g_slide9506 = -1;

static uint32_t sweep9506(int32_t steps, int inverted)
{
    uint32_t value;
    if (steps < 0)
    {
        steps = -steps;
        value = ((uint32_t)kSweep9506[steps > 255 ? 255 : steps] + 1u) | 0xA000u; /* linear down */
    }
    else
        value = (uint32_t)kSweep9506[steps > 255 ? 255 : steps] | 0x8000u; /* linear up */
    if (inverted)
        value |= 0x1000u; /* phase inverted */
    return value & 0xFFFFu;
}

/* the volume the chip is at now (VOLXL / VOLXR) as a positive value; a negative one is held there first unless the
 * voice is meant to be inverted, as RWA does */
static int32_t chipVolume9506(VoiceState *v, uint32_t readParam, uint32_t setParam, uint32_t invertFlag)
{
    int32_t now = (int16_t)(sdGetParam((v->sdv | readParam) & 0xFFFFu) & 0xFFFFu);
    if (now < 0)
    {
        now = now == -0x8000 ? 0x7FFF : -now;
        if (!(v->flags & invertFlag))
            sdSetParam((v->sdv | setParam) & 0xFFFFu, (uint32_t)(now >> 1) & 0xFFFFu);
    }
    else if (v->flags & invertFlag)
        sdSetParam((v->sdv | setParam) & 0xFFFFu, (uint32_t)(-now >> 1) & 0x7FFFu);
    return now;
}

/* the exact volume, with the phase the game's slot asks for */
static void setExact9506(VoiceState *v, int32_t volume, uint32_t setParam, uint32_t invertFlag)
{
    if (slotGet(v, S_FLAGS) & invertFlag)
    {
        v->flags |= invertFlag;
        volume = -volume;
    }
    else
        v->flags &= ~invertFlag;
    sdSetParam((v->sdv | setParam) & 0xFFFFu, (uint32_t)(volume >> 1) & 0x7FFFu);
}

static void voiceSlide9506(VoiceState *v) /* 0xBFB4 */
{
    int32_t stepsL, stepsR;
    if ((v->flags & 4u) != (slotGet(v, S_FLAGS) & 4u))
        v->volL = 0u;
    if ((v->flags & 2u) != (slotGet(v, S_FLAGS) & 2u))
        v->volR = 0u;
    /* a sweep running: once the chip is near the asked volume, set it exactly and end the sweep */
    if (v->flags & 8u)
    {
        const int32_t now = chipVolume9506(v, 0x600u, 0x000u, 4u), off = (int32_t)v->volL - now;
        if (off > 0x180 || off < -0x180)
            v->volLSent = (uint32_t)now;
        else
        {
            setExact9506(v, (int32_t)v->volL, 0x000u, 4u);
            v->volLSent = v->volL;
            v->flags &= ~8u;
        }
    }
    if (v->flags & 0x10u)
    {
        const int32_t now = chipVolume9506(v, 0x700u, 0x100u, 2u), off = (int32_t)v->volR - now;
        if (off > 0x180 || off < -0x180)
            v->volRSent = (uint32_t)now;
        else
        {
            setExact9506(v, (int32_t)v->volR, 0x100u, 2u);
            v->volRSent = v->volR;
            v->flags &= ~0x10u;
        }
    }
    /* a new difference: a sweep towards it (128 volume units a step in RWA's table), or only the phase when that
     * changed */
    stepsL = ((int32_t)v->volL - (int32_t)v->volLSent) >> 7;
    stepsR = ((int32_t)v->volR - (int32_t)v->volRSent) >> 7;
    if (stepsL != 0)
    {
        sdSetParam(v->sdv & 0xFFFFu, sweep9506(stepsL, (v->flags & 4u) != 0u));
        v->flags |= 8u;
    }
    else if ((v->flags & 4u) != (slotGet(v, S_FLAGS) & 4u))
    {
        setExact9506(v, (int32_t)v->volL, 0x000u, 4u);
        v->volLSent = v->volL;
        v->flags &= ~8u;
    }
    if (stepsR != 0)
    {
        sdSetParam((v->sdv | 0x100u) & 0xFFFFu, sweep9506(stepsR, (v->flags & 2u) != 0u));
        v->flags |= 0x10u;
    }
    else if ((v->flags & 2u) != (slotGet(v, S_FLAGS) & 2u))
    {
        setExact9506(v, (int32_t)v->volR, 0x100u, 2u);
        v->volRSent = v->volR;
        v->flags &= ~0x10u;
    }
    if (stepsL != 0 || stepsR != 0)
        LOG_LIMITED(s_slides9506, 30, "[audio] port 9506: voice %u volume slides to %u / %u (it started at %d / %d steps away)",
                    v->index, v->volL, v->volR, stepsL, stepsR);
}

/* RWA's slide thread: every voice the game has taken (byte +0x600 + n of the table) */
static void slideAll9506(void)
{
    uint32_t i;
    if (g_slide9506 < 0)
    {
        const char *e = getenv("PS2X_9506_OFF");
        g_slide9506 = (e && *e == '1') ? 0 : 1;
        sndLog("[audio] port 9506: sound volumes follow the game while a sound plays (RWA's volume slide) %s",
               g_slide9506 ? "on (PS2X_9506_OFF=1: off)" : "OFF (PS2X_9506_OFF=1)");
    }
    if (D.open) /* port 12400 (log): how many of the 48 voices the game holds */
    {
        uint32_t held12400 = 0;
        for (i = 0; i < VOICES; ++i)
            held12400 += g_dev[0x600u + i] != 0u;
        ps2xUse12400Voices(held12400);
    }
    if (!g_slide9506 || !D.open)
        return;
    for (i = 0; i < D.voiceCount && i < VOICES; ++i)
        if (g_dev[0x600u + i] != 0u)
            voiceSlide9506(&g_vs[i]);
}

static void spuSetMasterVolume(uint32_t volume) /* 0xAE70 */
{
    D.masterSent = volume;
    sdSetParam(0x981u, (volume >> 2) & 0xFFFFu);
    sdSetParam(0xA81u, (volume >> 2) & 0xFFFFu);
}

static void spuSetEffectVolume(int16_t left, int16_t right) /* 0xB45C */
{
    uint32_t core;
    D.effectVolumeSent[0] = left;
    D.effectVolumeSent[1] = right;
    for (core = 0; core < 2u; ++core)
        if (D.cores & (1u << core))
        {
            sdSetParam((core | 0xB80u) & 0xFFFFu, (uint16_t)left);
            sdSetParam((core | 0xC80u) & 0xFFFFu, (uint16_t)right);
        }
}

static void spuApplyEffect(void) /* 0xB3C4 */
{
    uint32_t core;
    for (core = 0; core < 2u; ++core)
        if (D.cores & (1u << core))
        {
            sdSetEffectAttr(core, D.attrMode, D.attrDepth[0], D.attrDepth[1], D.attrDelay, D.attrFeedback);
            sdSetCoreAttr((core | 2u) & 0xFFFFu, D.attrMode + 2u != 1u ? 1u : 0u);
        }
}

static void spuSetEffect(uint32_t mode) /* 0xB1F4, with the work area cleared at once (on the PS2 a DMA, then 0xB3C4) */
{
    uint32_t core;
    if ((D.cores & 3u) == 0)
        return;
    D.effectSent = rd32(g_dev + T_EFFECT);
    D.attrMode = mode - 1u;
    D.attrDepth[0] = D.effectVolumeSent[0];
    D.attrDepth[1] = D.effectVolumeSent[1];
    D.attrDelay = D.delaySent;
    D.attrFeedback = D.feedbackSent;
    for (core = 0; core < 2u; ++core)
        if (D.cores & (1u << core))
        {
            sdSetParam((core | 0xB80u) & 0xFFFFu, 0);
            sdSetParam((core | 0xC80u) & 0xFFFFu, 0);
        }
    for (core = 0; core < 2u; ++core)
        if (D.cores & (1u << core))
            sdSetCoreAttr((core | 2u) & 0xFFFFu, 0);
    ramZero((D.cores & 1u) ? 0x1C0000u : 0x1E0000u, (D.cores & 3u) == 3u ? 0x40000u : 0x20000u);
    spuApplyEffect();
}

static void spuSetOutputMode(uint32_t mode) /* 0xB4F4 */
{
    D.outputModeSent = mode;
    sdSetCoreAttr(0xAu, mode == 5u ? 1u : 0u);
}

static void spuOpen(uint32_t voiceCount, uint32_t cores) /* 0xA3F0 */
{
    /* the silent block at 0x5010 every unused voice loops on (s_defaultBlock 0x1E240) */
    static const uint16_t kDefaultBlock[32] = {0x010C, 0, 0, 0, 0, 0, 0, 0, 0x0007, 0x7777, 0x7777, 0x7777, 0x7777, 0x7777,
                                               0x7777, 0x7777, 0x0007, 0x7777, 0x7777, 0x7777, 0x7777, 0x7777, 0x7777, 0x7777,
                                               0x0007, 0x7777, 0x7777, 0x7777, 0x7777, 0x7777, 0x7777, 0x7777};
    uint8_t block[64];
    uint32_t i;
    memset(&D, 0, sizeof D);
    D.open = 1;
    D.voiceCount = voiceCount > VOICES ? VOICES : voiceCount;
    D.cores = cores;
    sdSetParam(0x980u, 0x3FFFu);
    sdSetParam(0xA80u, 0x3FFFu);
    spuSetMasterVolume(0);
    ramZero(0x4000u, 0x800u);
    ramZero(0x4800u, 0x800u);
    for (i = 0; i < 32u; ++i)
        wr16(block + 2u * i, kDefaultBlock[i]);
    if (H.ramWrite)
        H.ramWrite(0x5010u, block, sizeof block);
    sdSetParam(0xF80u, 0x7FFFu);
    sdSetParam(0x1080u, 0x7FFFu);
    sdSetParam(0xF81u, 0x7FFFu);
    sdSetParam(0x1081u, 0x7FFFu);
    for (i = 0; i < VOICES; ++i)
    {
        const uint32_t v = (i >= 24u ? 1u : 0u) | (i % 24u) << 1;
        sdSetParam((v | 0x200u) & 0xFFFFu, 0);
        sdSetAddr((v | 0x2040u) & 0xFFFFu, 0x5000u);
        sdSetAddr((v | 0x2140u) & 0xFFFFu, 0x5000u);
        sdSetParam((v | 0x300u) & 0xFFFFu, 0xFu);
        sdSetParam((v | 0x400u) & 0xFFFFu, 5u);
    }
    sdSetAddr(0x1C00u, 0x1C0000u);
    sdSetAddr(0x1D00u, 0x1DFFFFu);
    sdSetAddr(0x1C01u, 0x1E0000u);
    sdSetAddr(0x1D01u, 0x1FFFFFu);
    sdSetParam(0xB80u, 0);
    sdSetParam(0xC80u, 0);
    sdSetParam(0xB81u, 0);
    sdSetParam(0xC81u, 0);
    spuSetEffect(1u);
    spuSetOutputMode(1u);
    spuSetMasterVolume(0xFFFFu);
}

static void spuUpdate(void) /* 0xA8EC */
{
    static const uint32_t kMix[4][2] = {{0x0, 0x1800}, {0x8, 0x1A00}, {0x10, 0x1900}, {0x18, 0x1B00}};
    const uint32_t keyOn0 = D.keyOn[0], keyOn1 = D.keyOn[1], keyOff0 = D.keyOff[0], keyOff1 = D.keyOff[1];
    uint32_t i, core, m;
    if (D.masterSent != rd32(g_dev + T_MASTER))
        spuSetMasterVolume(rd32(g_dev + T_MASTER));
    if (D.effectVolumeSent[0] != (int16_t)rd16(g_dev + T_EFFECTVOL) || D.effectVolumeSent[1] != (int16_t)rd16(g_dev + T_EFFECTVOL + 2))
        spuSetEffectVolume((int16_t)rd16(g_dev + T_EFFECTVOL), (int16_t)rd16(g_dev + T_EFFECTVOL + 2));
    if (D.effectSent != rd32(g_dev + T_EFFECT) || D.delaySent != rd32(g_dev + T_DELAY) || D.feedbackSent != rd32(g_dev + T_FEEDBACK))
    {
        D.delaySent = rd32(g_dev + T_DELAY);
        D.feedbackSent = rd32(g_dev + T_FEEDBACK);
        spuSetEffect(rd32(g_dev + T_EFFECT));
    }
    if (D.outputModeSent != rd32(g_dev + T_OUTPUT))
        spuSetOutputMode(rd32(g_dev + T_OUTPUT));
    for (core = 0; core < 2u; ++core)
    {
        const uint32_t mask = rd32(g_dev + T_MIXMASK + 4u * core);
        for (m = 0; m < 4u; ++m)
        {
            const uint32_t want = rd32(g_dev + T_MIX + kMix[m][0] + 4u * core);
            uint32_t *sent = &D.mixSent[kMix[m][0] / 4u + core];
            uint32_t reg, now;
            if (*sent == want)
                continue;
            *sent = want;
            reg = (core | kMix[m][1]) & 0xFFFFu;
            now = sdGetSwitch(reg);
            sdSetSwitch(reg, want | (~mask & now));
        }
    }
    D.mixMaskSent[0] = rd32(g_dev + T_MIXMASK);
    D.mixMaskSent[1] = rd32(g_dev + T_MIXMASK + 4);
    /* SpuSetKeys 0xA7CC (KOFF); the PS2 then waits 6 ms when a voice is keyed off and on in one go (not here: the
     * chip takes the key-off at once) */
    sdSetSwitch(0x1600u, D.keyOff[0]);
    sdSetSwitch(0x1601u, D.keyOff[1]);
    D.keyOff[0] = D.keyOff[1] = 0;
    for (i = 0; i < 24u; ++i)
    {
        const uint32_t bit = 1u << i;
        if ((keyOff0 & bit) && !(keyOn0 & bit))
        {
            wr32(g_dev + i * 32u + S_LOOP, 0x5000u);
            sdSetAddr((i << 1 | 0x2140u) & 0xFFFFu, 0x5000u);
        }
        if ((keyOff1 & bit) && !(keyOn1 & bit))
        {
            wr32(g_dev + (i + 24u) * 32u + S_LOOP, 0x5000u);
            sdSetAddr((i << 1 | 0x2141u) & 0xFFFFu, 0x5000u);
        }
    }
    for (i = 0; i < 24u; ++i)
        if (keyOn0 & (1u << i))
            voiceSetVolume(&g_vs[i]);
    for (i = 0; i < 24u; ++i)
        if (keyOn1 & (1u << i))
            voiceSetVolume(&g_vs[i + 24u]);
    sdSetSwitch(0x1500u, D.keyOn[0]);
    sdSetSwitch(0x1501u, D.keyOn[1]);
    D.keyOn[0] = D.keyOn[1] = 0;
    for (i = 0; i < D.voiceCount; ++i)
    {
        VoiceState *v = &g_vs[i];
        if (slotGet(v, S_STATE) == 3u)
            continue;
        slotSet(v, S_POSITION, voiceGetPosition(v));
        if (slotGet(v, S_STATE) == 2u)
            slotSet(v, S_STATE, 4u);
    }
    if (D.frameCallback)
        answerFull(0x14u, 0, DEVICE_ADDR, D.frameCallback, TABLE_BYTES, 0, 0, g_dev);
    /* (the PS2 waits 284 us here) */
    for (i = 0; i < 24u; ++i)
    {
        const uint32_t bit = 1u << i;
        if (keyOn0 & bit)
            sdSetAddr((i << 1 | 0x2140u) & 0xFFFFu,
                      (rd32(g_dev + i * 32u + S_FLAGS) & 1u) ? rd32(g_dev + i * 32u + S_LOOP) : 0x5010u);
        if (keyOn1 & bit)
            sdSetAddr((i << 1 | 0x2141u) & 0xFFFFu,
                      (rd32(g_dev + (i + 24u) * 32u + S_FLAGS) & 1u) ? rd32(g_dev + (i + 24u) * 32u + S_LOOP) : 0x5010u);
    }
}

static void spuSuspend(const uint32_t flags[2]) /* 0xB558 */
{
    uint32_t core;
    for (core = 0; core < 2u; ++core)
    {
        if (!(flags[core] & 0x1000000u))
        {
            D.saveMain[core][0] = (uint16_t)sdGetParam((core | 0xF80u) & 0xFFFFu);
            D.saveMain[core][1] = (uint16_t)sdGetParam((core | 0x1080u) & 0xFFFFu);
        }
        D.save800[core] = (uint16_t)sdGetParam((core | 0x800u) & 0xFFFFu);
        D.saveMaster[core][0] = (uint16_t)sdGetParam((core | 0x980u) & 0xFFFFu);
        D.saveMaster[core][1] = (uint16_t)sdGetParam((core | 0xA80u) & 0xFFFFu);
        D.saveAttr2[core] = (uint16_t)sdGetCoreAttr((core | 2u) & 0xFFFFu);
        D.saveAttr6[core] = (uint16_t)sdGetCoreAttr((core | 6u) & 0xFFFFu);
    }
    D.saveAttrA = (uint16_t)sdGetCoreAttr(0xAu);
}

static void spuResume(const uint32_t flags[2]) /* 0xB680 */
{
    uint32_t i, core;
    D.effectSent += 1u;
    D.effectVolumeSent[0] = (int16_t)(D.effectVolumeSent[0] + 1);
    D.effectVolumeSent[1] = (int16_t)(D.effectVolumeSent[1] + 1);
    D.delaySent += 1u;
    D.feedbackSent += 1u;
    for (i = 0; i < D.voiceCount; ++i)
    {
        VoiceState *v = &g_vs[i];
        const uint32_t c = i >= 24u ? 1u : 0u, bit = i < 24u ? i : i - 24u;
        if (flags[c] & (1u << bit))
            continue;
        v->pitchSent += 1u;
        v->sent0C += 1u;
        v->volLSent += 1u;
        v->volRSent += 1u;
        voiceSync(v);
    }
    for (core = 0; core < 2u; ++core)
    {
        if (!(flags[core] & 0x1000000u))
        {
            sdSetParam((core | 0xF80u) & 0xFFFFu, D.saveMain[core][0]);
            sdSetParam((core | 0x1080u) & 0xFFFFu, D.saveMain[core][1]);
        }
        sdSetParam((core | 0x800u) & 0xFFFFu, D.save800[core]);
        sdSetParam((core | 0x980u) & 0xFFFFu, D.saveMaster[core][0]);
        sdSetParam((core | 0xA80u) & 0xFFFFu, D.saveMaster[core][1]);
        sdSetCoreAttr((core | 2u) & 0xFFFFu, D.saveAttr2[core]);
        sdSetCoreAttr((core | 6u) & 0xFFFFu, D.saveAttr6[core]);
    }
    sdSetCoreAttr(0xAu, D.saveAttrA);
}

/* ======================================================================================== 4. music streams */

#define STREAMS 8u
#define CHANNELS 8u
#define RING 0x4000u /* sound RAM per channel: two halves */
#define HALF 0x2000u
#define HANDLE_BASE 0x001F0000u /* made-up IOP addresses the game only passes back */
#define REQUEST_EE 0x70E680u    /* the EE's voice/buffer request block (StreamRpcCallback 0x1E / 0x1F / 0x22) */

typedef struct
{
    int used;
    uint32_t handle, top, q;   /* q: the EE's status block (stream + 0x1F80) */
    uint32_t state, mode;      /* RWA's: state 2 closed, 3 opening, 4 building, 5 open, 6 nothing / failed */
    uint32_t rate16;           /* st[0x34]: playback rate, 16.16 */
    uint32_t lastCounter;
    int haveCounter;
    uint8_t img[0x1000];       /* the EE's image (0xEC0), our desc (+0xEC0) and status (+0xF00), as RWA's l + 0xF40 */
    char name[0x80];
    /* the RWS file */
    void *file;
    uint32_t fileSize, dataStart, blockSize, rowSize, channels, rate, validPerChannel;
    /* the voices and sound RAM the game gave us */
    int claim;                 /* 0 none, 1 asked, 2 have, 3 refused */
    uint32_t token, mask[2], spu, id;
    int vcore[CHANNELS], vvoice[CHANNELS];
    uint32_t level[CHANNELS][4]; /* left dry, right dry, left wet, right wet (0x1000000 = full) */
    /* playing */
    int playing, paused, ended, finished, fillHalf;
    uint32_t readPos;          /* bytes per channel put in the ring so far */
} Stream;

static Stream g_streams[STREAMS];

/* the shared request block at 0x70E680 carries one claim or release at a time */
typedef struct
{
    int release;
    uint32_t token, size, count, mask0, mask1, spu, id;
} VoiceOp;
#define OPS 32u
static VoiceOp g_ops[OPS];
static unsigned g_opHead, g_opTail;
static int g_opBusy;

static Stream *streamByToken(uint32_t token)
{
    unsigned i;
    for (i = 0; i < STREAMS; ++i)
        if (g_streams[i].used && g_streams[i].token == token)
            return &g_streams[i];
    return 0;
}

static Stream *streamByHandle(uint32_t handle)
{
    unsigned i;
    for (i = 0; i < STREAMS; ++i)
        if (g_streams[i].used && g_streams[i].handle == handle)
            return &g_streams[i];
    return 0;
}

static void opStart(void)
{
    const VoiceOp *op;
    if (g_opBusy || g_opHead == g_opTail)
        return;
    op = &g_ops[g_opHead % OPS];
    g_opBusy = 1;
    if (!op->release)
        answer(0x1Eu, 0, op->token, 0); /* the EE answers with command 0x20 (its request block) */
    else
    {
        uint8_t req[0x40] = {0};
        wr32(req + 0x00, REQUEST_EE);
        wr32(req + 0x04, op->token);
        wr32(req + 0x0C, op->size);
        wr32(req + 0x10, op->count);
        wr32(req + 0x18, op->mask0);
        wr32(req + 0x1C, op->mask1);
        wr32(req + 0x20, op->spu);
        wr32(req + 0x24, op->id);
        answerFull(0x22u, 0, op->token, REQUEST_EE, 0x40u, 0, 0, req); /* the EE frees them, answers 0x23 */
    }
}

static void opQueue(const VoiceOp *op)
{
    if (g_opTail - g_opHead >= OPS)
    {
        LOG_LIMITED(s_opFull, 4, "[audio] port 9500: voice request queue full");
        return;
    }
    g_ops[g_opTail % OPS] = *op;
    ++g_opTail;
    opStart();
}

static void opDone(void)
{
    if (g_opHead != g_opTail)
        ++g_opHead;
    g_opBusy = 0;
    opStart();
}

static uint32_t ringStart(const Stream *s, uint32_t ch) { return s->spu + ch * RING; }

static void switchBit(uint32_t core, uint32_t reg, uint32_t voice, int on)
{
    const uint32_t entry = (core | reg) & 0xFFFFu;
    const uint32_t now = sdGetSwitch(entry);
    sdSetSwitch(entry, on ? (now | 1u << voice) : (now & ~(1u << voice)));
}

static uint32_t streamPitch(const Stream *s)
{
    uint64_t p = ((uint64_t)s->rate * 4096u) / 48000u;
    p = (p * s->rate16) >> 16;
    return p > 0x3FFFu ? 0x3FFFu : (uint32_t)p;
}

/* SampleVoiceParam 0x12EA8, both sides of one channel */
static void channelVolume(Stream *s, uint32_t ch)
{
    const uint32_t core = (uint32_t)s->vcore[ch], voice = (uint32_t)s->vvoice[ch], sdv = core | voice << 1;
    uint32_t side;
    for (side = 0; side < 2u; ++side)
    {
        const uint32_t dry = s->level[ch][side], wet = s->level[ch][side + 2u];
        uint32_t volume = (dry ? dry : wet) >> 10;
        if (volume)
            --volume;
        switchBit(core, side ? 0x1A00u : 0x1800u, voice, dry != 0);
        switchBit(core, side ? 0x1B00u : 0x1900u, voice, wet != 0);
        if (!s->paused)
            sdSetParam(side ? ((sdv | 0x100u) & 0xFFFFu) : sdv, volume & 0xFFFFu);
    }
}

static void streamReadChannel(Stream *s, uint32_t ch, uint32_t pos, uint8_t *out, uint32_t bytes)
{
    while (bytes)
    {
        const uint32_t block = pos / s->rowSize, off = pos % s->rowSize;
        uint32_t n = s->rowSize - off, got = 0;
        if (n > bytes)
            n = bytes;
        if (s->file && H.fileRead)
            got = H.fileRead(s->file, s->dataStart + block * s->blockSize + ch * s->rowSize + off, out, n);
        if (got < n)
            memset(out + got, 0, n - got);
        out += n;
        pos += n;
        bytes -= n;
    }
}

/* one half of every channel's ring from the file (RWA's sample streamer did the same with the disc) */
static void streamFillHalf(Stream *s, int half)
{
    static uint8_t buf[HALF];
    const uint32_t valid = s->validPerChannel & ~15u;
    uint32_t ch, f, have;
    have = s->readPos < valid ? valid - s->readPos : 0u;
    if (have > HALF)
        have = HALF;
    for (ch = 0; ch < s->channels; ++ch)
    {
        memset(buf, 0, HALF);
        if (have)
            streamReadChannel(s, ch, s->readPos, buf, have);
        for (f = 0; f < HALF; f += 16u)
        {
            if (f < have)
                buf[f + 1] = 2; /* data frames: no end, no loop start */
            else
            {
                buf[f] = 0;
                buf[f + 1] = (f == have) ? 1u : 0u; /* the first frame after the music: end (the voice stops) */
            }
        }
        if (have == 0)
            buf[1] = 1;
        if (half == 1 && have == HALF)
            buf[HALF - 15] |= 3u; /* the ring's last frame: end + repeat, back to the ring's start (LSAX) */
        if (H.ramWrite)
            H.ramWrite(ringStart(s, ch) + (uint32_t)half * HALF, buf, HALF);
    }
    if (have < HALF)
        s->ended = 1;
    s->readPos += HALF;
}

static void streamKey(Stream *s, uint32_t reg)
{
    uint32_t mask[2] = {0, 0}, ch;
    for (ch = 0; ch < s->channels; ++ch)
        mask[s->vcore[ch] & 1] |= 1u << s->vvoice[ch];
    if (mask[0])
        sdSetSwitch(reg, mask[0]);
    if (mask[1])
        sdSetSwitch(reg | 1u, mask[1]);
}

static void streamStopVoices(Stream *s)
{
    if (s->claim == 2 && s->playing)
        streamKey(s, 0x1600u);
    s->playing = 0;
    s->paused = 0;
}

static void streamStartPlay(Stream *s)
{
    uint32_t ch;
    if (s->claim != 2 || !s->channels)
        return;
    s->ended = 0;
    s->finished = 0;
    streamFillHalf(s, 0);
    streamFillHalf(s, 1);
    s->fillHalf = 0;
    for (ch = 0; ch < s->channels; ++ch)
    {
        const uint32_t sdv = (uint32_t)s->vcore[ch] | (uint32_t)s->vvoice[ch] << 1;
        sdSetAddr((sdv | 0x2040u) & 0xFFFFu, ringStart(s, ch));
        sdSetParam((sdv | 0x300u) & 0xFFFFu, 0x1BFFu);
        sdSetParam((sdv | 0x400u) & 0xFFFFu, 7u);
        sdSetParam((sdv | 0x200u) & 0xFFFFu, streamPitch(s));
        channelVolume(s, ch);
    }
    streamKey(s, 0x1500u);
    for (ch = 0; ch < s->channels; ++ch)
    {
        const uint32_t sdv = (uint32_t)s->vcore[ch] | (uint32_t)s->vvoice[ch] << 1;
        sdSetAddr((sdv | 0x2140u) & 0xFFFFu, ringStart(s, ch));
    }
    s->playing = 1;
    LOG_LIMITED(s_play, 40, "[audio] port 9500: music %s plays (%u ch, %u Hz, voices core %d voice %d.., sound RAM 0x%X)",
                s->name, s->channels, s->rate, s->vcore[0], s->vvoice[0], s->spu);
}

static void streamPause(Stream *s, int pause)
{
    uint32_t ch;
    if (!s->playing || s->paused == pause)
    {
        s->paused = pause;
        return;
    }
    s->paused = pause;
    for (ch = 0; ch < s->channels; ++ch)
    {
        const uint32_t sdv = (uint32_t)s->vcore[ch] | (uint32_t)s->vvoice[ch] << 1;
        if (pause)
        {
            sdSetParam(sdv, 0);
            sdSetParam((sdv | 0x100u) & 0xFFFFu, 0);
            sdSetParam((sdv | 0x200u) & 0xFFFFu, 0);
        }
        else
        {
            sdSetParam((sdv | 0x200u) & 0xFFFFu, streamPitch(s));
            channelVolume(s, ch);
        }
    }
}

static void streamClose(Stream *s)
{
    streamStopVoices(s);
    if (s->claim == 2)
    {
        VoiceOp op;
        memset(&op, 0, sizeof op);
        op.release = 1;
        op.token = s->token;
        op.size = s->channels * RING;
        op.count = s->channels;
        op.mask0 = s->mask[0];
        op.mask1 = s->mask[1];
        op.spu = s->spu;
        op.id = s->id;
        opQueue(&op);
    }
    s->claim = 0;
    s->mask[0] = s->mask[1] = 0;
    if (s->file && H.fileClose)
        H.fileClose(s->file);
    s->file = 0;
    s->channels = 0;
    s->readPos = 0;
    s->ended = s->finished = 0;
}

/* the RWS header: chunk 0x80D holds 0x80E (the header) then 0x80F (the data); the codec GUID d9ea9798-... marks the
 * format (rate, data bytes, bits, channels) 0x1C bytes before it, and the bytes per channel in a block 0x10 before that */
static int streamOpenFile(Stream *s)
{
    static const uint32_t kGuid[4] = {0xD9EA9798u, 0x447BBBBCu, 0x4765B296u, 0x162E1059u};
    uint8_t head[0x800];
    uint32_t size = 0, got, headerSize, i, fmt = 0;
    if (!H.fileOpen || !(s->file = H.fileOpen(s->name, &size)))
    {
        LOG_LIMITED(s_missing, 20, "[audio] port 9500: music file %s not found", s->name);
        return 0;
    }
    s->fileSize = size;
    memset(head, 0, sizeof head);
    got = H.fileRead(s->file, 0, head, sizeof head);
    if (got < 0x100u || rd32(head) != 0x80Du || rd32(head + 0xC) != 0x80Eu)
    {
        LOG_LIMITED(s_bad, 20, "[audio] port 9500: %s is not an RWS stream", s->name);
        return 0;
    }
    headerSize = rd32(head + 0x10);
    s->dataStart = 0x18u + headerSize + 0xCu;
    for (i = 0x20; i + 16u <= got && i < 0x18u + headerSize; i += 4)
        if (rd32(head + i) == kGuid[0] && rd32(head + i + 4) == kGuid[1] && rd32(head + i + 8) == kGuid[2] &&
            rd32(head + i + 12) == kGuid[3])
        {
            fmt = i - 0x1Cu;
            break;
        }
    if (!fmt || fmt < 0x40u)
    {
        LOG_LIMITED(s_noFmt, 20, "[audio] port 9500: %s: no PS2 ADPCM format in the header", s->name);
        return 0;
    }
    s->rate = rd32(head + fmt);
    s->channels = head[fmt + 0xD];
    s->rowSize = rd16(head + fmt - 0x10u);
    s->blockSize = rd32(head + 0x48);
    s->validPerChannel = s->channels ? rd32(head + fmt + 8) / s->channels : 0u;
    if (s->blockSize < s->channels * s->rowSize)
        s->blockSize = s->channels * s->rowSize;
    if (!s->channels || s->channels > CHANNELS || !s->rowSize || (s->rowSize & 15u) || !s->rate || head[fmt + 0xC] != 4)
    {
        LOG_LIMITED(s_odd, 20, "[audio] port 9500: %s: format not played (%u ch, %u Hz, %u bits, row 0x%X)", s->name,
                    s->channels, s->rate, head[fmt + 0xC], s->rowSize);
        s->channels = 0;
        return 0;
    }
    if (s->dataStart - 0xCu + 4u > got || rd32(head + s->dataStart - 0xCu) != 0x80Fu)
        LOG_LIMITED(s_data, 20, "[audio] port 9500: %s: data chunk not where expected (0x%X)", s->name, s->dataStart);
    LOG_LIMITED(s_opened, 60, "[audio] port 9500: music %s opened: %u ch, %u Hz, %u bytes a channel, rows of 0x%X", s->name,
                s->channels, s->rate, s->validPerChannel, s->rowSize);
    return 1;
}

static void streamSetLevelsDefault(Stream *s)
{
    uint32_t ch;
    memset(s->level, 0, sizeof s->level);
    for (ch = 0; ch < s->channels; ++ch)
    {
        if (s->channels == 1u)
            s->level[ch][0] = s->level[ch][1] = 0x1000000u;
        else
            s->level[ch][ch & 1u] = 0x1000000u;
    }
}

/* StreamPrepare 0x1D07C: towards open. Returns 1 when it was just opened. */
static int streamPrepare(Stream *s, uint8_t *cmd)
{
    uint8_t *desc = s->img + 0xEC0;
    if (s->state == 2u)
    {
        const uint32_t info = rd32(cmd + 8);
        uint32_t namePtr, k;
        if (!info)
        {
            s->state = 6;
            return 0;
        }
        s->mode = 1;
        if (info - s->top >= 0xEC0u - 8u || (namePtr = rd32(s->img + (info - s->top))) - s->top >= 0xEC0u)
        {
            LOG_LIMITED(s_name, 10, "[audio] port 9500: stream name outside the image (0x%X)", info);
            s->state = 6;
            return 0;
        }
        for (k = 0; k + 1u < sizeof s->name && namePtr - s->top + k < 0xEC0u; ++k)
        {
            s->name[k] = (char)s->img[namePtr - s->top + k];
            if (!s->name[k])
                break;
        }
        s->name[k] = 0;
        if (!streamOpenFile(s))
        {
            streamClose(s);
            s->state = 6;
            return 0;
        }
        s->state = 3;
    }
    if (s->state == 3u)
    {
        VoiceOp op;
        streamSetLevelsDefault(s);
        memset(&op, 0, sizeof op);
        op.token = s->token;
        op.size = s->channels * RING;
        op.count = s->channels;
        s->claim = 1;
        opQueue(&op);
        wr32(desc + 8, 1); /* one track */
        s->state = 4;
    }
    if (s->state == 4u)
    {
        uint32_t ch, sp, k = 0;
        if (s->claim == 1)
            return 0;
        if (s->claim != 2)
        {
            streamClose(s);
            s->state = 6;
            return 0;
        }
        /* VolumeTableFill 0x1D57C into cmd + 0x18 */
        for (ch = 0; ch < s->channels; ++ch)
            for (sp = 0; sp < 4u; ++sp, ++k)
            {
                uint8_t *e = cmd + 0x18 + k * 16u;
                wr32(e + 0, 0);
                wr32(e + 4, ch);
                wr32(e + 8, sp);
                wr32(e + 0xC, 0x1000000u);
            }
        wr32(desc + 4, k);
        s->state = 5;
        return 1;
    }
    return 0;
}

/* StreamUpdate 0x1B260 on the image's command block */
static int streamUpdate(Stream *s)
{
    uint8_t *cmd = s->img + 0x280;
    const uint8_t *desc = s->img + 0xEC0;
    int opened = 0;
    uint32_t flags = rd32(cmd);
    if (flags & 4u)
    {
        streamClose(s);
        s->state = 2;
        flags &= ~4u;
        wr32(cmd, flags);
    }
    if (s->state < 5u)
    {
        opened = streamPrepare(s, cmd);
        if (s->state < 5u)
            return 0;
    }
    if (s->state == 6u)
        return opened;
    if (flags & 8u)
    {
        LOG_LIMITED(s_seek, 10, "[audio] port 9500: music seek asked (not done) on %s", s->name);
        flags &= ~8u;
    }
    if (flags & 0x20u)
    {
        s->rate16 = rd32(cmd + 0x10);
        if (s->playing && !s->paused)
        {
            uint32_t ch;
            for (ch = 0; ch < s->channels; ++ch)
                sdSetParam((((uint32_t)s->vcore[ch] | (uint32_t)s->vvoice[ch] << 1) | 0x200u) & 0xFFFFu, streamPitch(s));
        }
        flags &= ~0x20u;
    }
    if (flags & 0x10u)
    {
        uint32_t i;
        for (i = 0; i < rd32(desc + 4) && i < 0xC0u; ++i)
        {
            uint8_t *e = cmd + 0x18 + i * 16u;
            const uint32_t ch = rd32(e + 4), kind = rd32(e + 8);
            if (!(rd32(e) & 0x80000000u))
                continue;
            wr32(e, rd32(e) & 0x7FFFFFFFu);
            if (ch < s->channels && kind < 4u)
            {
                s->level[ch][kind] = rd32(e + 0xC);
                if (s->playing)
                    channelVolume(s, ch);
            }
        }
        flags &= ~0x10u;
    }
    if (flags & 0x40u)
    {
        if (rd32(cmd + 0x14))
            LOG_LIMITED(s_pitch, 10, "[audio] port 9500: music pitch 0x%X asked (not done) on %s", rd32(cmd + 0x14), s->name);
        flags &= ~0x40u;
    }
    if (flags & 0x80u)
    {
        const uint32_t mode = rd32(cmd + 4);
        if (mode != s->mode)
        {
            if (mode == 2u)
            {
                if (!s->playing)
                    streamStartPlay(s);
                else
                    streamPause(s, 0);
            }
            else if (mode == 3u)
                streamPause(s, 1);
            else if (mode == 1u)
            {
                streamStopVoices(s);
                s->readPos = 0;
                s->ended = s->finished = 0;
            }
            s->mode = mode;
        }
        flags &= ~0x80u;
    }
    wr32(cmd, flags);
    return opened;
}

static int streamVoicesSounding(const Stream *s)
{
    uint32_t ch;
    if (s->claim != 2 || !H.voiceSounding)
        return 0;
    for (ch = 0; ch < s->channels; ++ch)
        if (H.voiceSounding(s->vcore[ch], s->vvoice[ch]))
            return 1;
    return 0;
}

/* StreamChildrenState 0x1AE48 and StreamStatus 0x1B004 */
static void streamQuery(Stream *s, uint8_t *out)
{
    uint32_t status = 0, v = 0, children = 0;
    if (s->state != 5u)
    {
        status = s->state == 6u ? 9u : (s->state >= 2u && s->state <= 4u) ? 2u : 0u;
        children = (s->state >= 2u && s->state <= 4u) ? 2u : 0u;
    }
    else
    {
        switch (s->mode)
        {
        case 1:
            children = streamVoicesSounding(s) ? 8u : 3u;
            v = 3;
            status = (v == 3u && children == 3u) ? 3u : 8u;
            break;
        case 2:
            children = s->finished ? 3u : 6u;
            v = 6;
            status = children;
            break;
        case 3:
            children = 5;
            v = 5;
            status = 5;
            break;
        default: break;
        }
    }
    memset(out, 0, 0xC4);
    wr32(out + 0, status);
    wr32(out + 4, v);
    wr32(out + 8, children);
    wr32(out + 0xC, s->rate);
    wr32(out + 0x10, s->rate16);
    wr32(out + 0x1C, s->readPos);
    memcpy(out + 0x24, s->name, 0x7F);
}

/* ======================================================================================== 5. the game's commands */

static uint32_t g_queryEe = 0x70E480u, g_query3AEe = 0x70E540u; /* 0x38 / 0x3A tell us where their answers go */

static void dispatch(uint32_t cmd, uint32_t p, uint32_t q, uint32_t r, const uint8_t *data, uint32_t dataBytes)
{
    uint32_t i;
    switch (cmd)
    {
    case 0x11:
        spuOpen(p, q);
        for (i = 0; i < p && i < VOICES; ++i)
            voiceInit(i);
        answer(0x1Au, 0, 0, 0);
        sndLog("[audio] port 9500: sound device opened natively: %u voices, cores %u (RWA / LIBSD not on the IOP)", p, q);
        break;
    case 0x12:
        D.open = 0;
        answer(0x12u, 0, 0, 0);
        break;
    case 0x13:
        answer(0x1Bu, 0, 0x118C20u, 0x100000u);
        break;
    case 0x14:
        if (data && dataBytes)
            memcpy(g_dev, data, dataBytes < TABLE_BYTES ? dataBytes : TABLE_BYTES);
        for (i = 0; i < D.voiceCount; ++i)
            voiceSync(&g_vs[i]);
        spuUpdate();
        break;
    case 0x15:
        D.frameCallback = p;
        answer(0x1Cu, 0, DEVICE_ADDR, 0);
        break;
    case 0x16:
        LOG_LIMITED(s_out, 4, "[audio] port 9500: RWA output buffer asked (0x%X bytes): not used by this game", p);
        break;
    case 0x17:
        answer(0x1Du, 0, 0, 0);
        break;
    case 0x20: /* the EE's request block for our voice claim */
    {
        Stream *s = streamByToken(p);
        uint8_t req[0x40] = {0};
        if (!g_opBusy || g_opHead == g_opTail || g_ops[g_opHead % OPS].release || g_ops[g_opHead % OPS].token != p)
        {
            LOG_LIMITED(s_stray20, 10, "[audio] port 9500: command 0x20 for 0x%X without a claim waiting", p);
            break;
        }
        wr32(req + 0x00, q);
        wr32(req + 0x04, p);
        wr32(req + 0x0C, g_ops[g_opHead % OPS].size);
        wr32(req + 0x10, g_ops[g_opHead % OPS].count);
        wr32(req + 0x14, 0); /* any core */
        answerFull(0x1Fu, 0, p, q, 0x40u, 0, 0, req);
        (void)s;
        break;
    }
    case 0x21: /* the EE's answer: voices, sound RAM */
    {
        Stream *s = streamByToken(p);
        if (s && data && dataBytes >= 0x28u && s->claim == 1)
        {
            uint32_t ch = 0, core, voice;
            s->mask[0] = rd32(data + 0x18);
            s->mask[1] = rd32(data + 0x1C);
            s->spu = rd32(data + 0x20);
            s->id = rd32(data + 0x24);
            for (core = 0; core < 2u; ++core)
                for (voice = 0; voice < 24u && ch < s->channels; ++voice)
                    if (s->mask[core] & (1u << voice))
                    {
                        s->vcore[ch] = (int)core;
                        s->vvoice[ch] = (int)voice;
                        ++ch;
                    }
            s->claim = (ch == s->channels && s->id && s->spu) ? 2 : 3;
            if (s->claim == 3)
            {
                sndLog("[audio] port 9500: the game gave no voices/sound RAM for %s (voices %u of %u, buffer 0x%X)", s->name, ch,
                       s->channels, s->id);
                if (s->mask[0] || s->mask[1] || s->id) /* give back what it did give */
                {
                    VoiceOp op;
                    memset(&op, 0, sizeof op);
                    op.release = 1;
                    op.token = s->token;
                    op.mask0 = s->mask[0];
                    op.mask1 = s->mask[1];
                    op.spu = s->spu;
                    op.id = s->id;
                    g_opBusy = 0;
                    if (g_opHead != g_opTail)
                        ++g_opHead;
                    opQueue(&op);
                    break;
                }
            }
        }
        opDone();
        break;
    }
    case 0x23:
        opDone();
        break;
    case 0x26:
    case 0x27:
    case 0x29:
        LOG_LIMITED(s_other, 10, "[audio] port 9500: command 0x%X not expected (no native request of that kind)", cmd);
        break;
    case 0x2A:
        answer(0x2Bu, r, p, 1);
        break;
    case 0x2C:
        answer(0x2Du, r, p, q);
        break;
    case 0x30:
        answer(0x31u, r, 0, 0);
        break;
    case 0x32: /* a new stream link */
    {
        Stream *s = 0;
        for (i = 0; i < STREAMS; ++i)
            if (!g_streams[i].used)
            {
                s = &g_streams[i];
                break;
            }
        if (!s)
        {
            LOG_LIMITED(s_noStream, 10, "[audio] port 9500: no free stream (of %u)", STREAMS);
            answer(0x33u, r, p, 0);
            break;
        }
        memset(s, 0, sizeof *s);
        s->used = 1;
        s->handle = HANDLE_BASE + (uint32_t)(s - g_streams) * 0x2000u;
        s->top = s->handle + 0x1360u;
        s->token = s->handle + 0x1000u;
        s->q = q;
        s->state = 6;
        s->mode = 1;
        s->rate16 = 0x10000u;
        answer(0x33u, r, p, s->handle);
        break;
    }
    case 0x34: /* the stream link let go */
    {
        Stream *s = streamByHandle(q);
        if (s)
        {
            streamClose(s);
            s->used = 0;
        }
        answer(0x35u, r, p, q);
        break;
    }
    case 0x36:
    {
        const Stream *s = streamByHandle(q);
        answer(0x37u, r, p, s ? s->top : 0u);
        break;
    }
    case 0x38:
        g_queryEe = q;
        answer(0x39u, r, p, 0x5399Cu);
        break;
    case 0x3A:
        g_query3AEe = q;
        answer(0x3Bu, r, p, 0x5391Cu);
        break;
    case 0x3C: /* EeFormatQuery 0x16404: 4 = keep the settings (echoed); 1-3 = questions: no answer */
    {
        uint8_t block[0xC0] = {0};
        if (data)
            memcpy(block, data, dataBytes < sizeof block ? dataBytes : sizeof block);
        if (rd32(block + 4) != 4u)
            memset(block + 8, 0, sizeof block - 8u);
        answerFull(0x3Du, r, 0x5399Cu, g_queryEe, sizeof block, 0, 0, block);
        break;
    }
    case 0x3F:
        break;
    case 0x40:
    {
        const uint32_t flags[2] = {p, q};
        spuSuspend(flags);
        answer(0x41u, r, 0, 0);
        break;
    }
    case 0x42:
    {
        const uint32_t flags[2] = {p, q};
        spuResume(flags);
        answer(0x43u, r, 0, 0);
        break;
    }
    case 0x44:
        answer(0x45u, r, 0, 0);
        break;
    case 0x46:
        answer(0x47u, r, 0, 0);
        break;
    default:
        LOG_LIMITED(s_unknown, 20, "[audio] port 9500: sound command 0x%X (p 0x%X q 0x%X) not known: ignored", cmd, p, q);
        break;
    }
    (void)g_query3AEe;
}

/* RpcCommand 0x10768 */
static void command(uint32_t rec[12], const uint8_t *data, uint32_t dataBytes)
{
    const uint32_t kind = rec[4];
    switch (kind)
    {
    case 1:
        answerFull(9u, 0, 0, 0, 0, 0x116u, 0, 0);
        break;
    case 2:
        answerFull(0xAu, 0, 0, 0, 0, 0x78190u, 0, 0);
        break;
    case 3: /* IOP memory back to the EE */
    {
        const uint32_t bytes = rec[8] < 0x100000u ? rec[8] : 0x100000u;
        uint8_t *tmp = bytes ? (uint8_t *)calloc(1, bytes) : 0;
        if (tmp)
            iopCopy(rec[6], tmp, bytes);
        answerFull(3u, rec[5], rec[6], rec[7], bytes, rec[9], rec[10], tmp);
        free(tmp);
        break;
    }
    case 4:
        if (rec[11])
            answer(0xCu, rec[5], rec[9], rec[10]);
        break;
    case 5:
        if (rec[11])
            answer(0xDu, rec[5], rec[9], rec[10]);
        break;
    case 6:
        LOG_LIMITED(s_k6, 4, "[audio] port 9500: IOP-to-sound-RAM copy asked (0x%X bytes)", rec[8]);
        if (H.ramWrite && rec[8] && rec[8] <= 0x200000u)
        {
            uint8_t *tmp = (uint8_t *)malloc(rec[8]);
            if (tmp && iopCopy(rec[7], tmp, rec[8]))
                H.ramWrite(rec[6], tmp, rec[8]);
            free(tmp);
        }
        if (rec[11])
            answer(0xEu, rec[5], rec[9], rec[10]);
        break;
    case 7: /* game sound data into sound RAM, up to 32 KB a piece; the EE sends the rest */
    {
        const int32_t left = (int32_t)rec[8];
        uint32_t n = (uint32_t)(left < 0x8000 ? left : 0x8000);
        if (n > dataBytes)
            n = dataBytes;
        if (n && data && H.ramWrite)
            H.ramWrite(rec[7], data, n);
        rec[4] = 0xFu;
        rec[8] -= n;
        rec[7] += n;
        rec[6] += n;
        rec[11] = rec[8] == 0u ? 1u : 0u;
        answerRaw(rec, 0, 0, 0);
        break;
    }
    case 8: /* sound RAM back to the EE */
    {
        uint32_t left = rec[8];
        static uint8_t tmp[0x8000];
        while (left)
        {
            const uint32_t n = left < 0x8000u ? left : 0x8000u;
            uint8_t *dst = H.ee ? H.ee(rec[7], n) : 0;
            if (H.ramRead)
                H.ramRead(rec[6], tmp, n);
            if (dst)
                memcpy(dst, tmp, n);
            rec[7] += n;
            rec[6] += n;
            left -= n;
        }
        rec[8] = 0;
        answer(0x10u, rec[5], rec[9], rec[10]);
        break;
    }
    default:
        dispatch(kind, rec[9], rec[10], rec[5], data, dataBytes);
        break;
    }
}

/* ======================================================================================== 6. the sound remote (SDRDRV) */

/* port 9501: block (streaming) transfers, as libsd's sceSdBlockTrans 0x1C70 / BlockTransWrite 0x2F4C /
 * TransIntrHandler 0x29EC / BlockTransStatus 0x2EB8. The cutscene sound (FeedMcStream 0x181130) is a ring in IOP
 * memory played as two halves in turn (mode 0x10) on core 1's AutoDMA. 9500 only counted time here and never played
 * it, and kept answering an address after the stop, so StopMcStream 0x181530 (waits for 0) never finished: the grey
 * screen after the first cutscene. PS2X_9501_OFF=1: nothing played (the status still ends at 0). */
static struct
{
    int on, loop;
    uint32_t buf, half, idx; /* the buffer, one half's bytes, the half last queued */
    uint64_t t0;             /* (9501 off: the time it started, for the counted position as 9500) */
    uint32_t start;
} g_adma[2];

static int adma9501On(void)
{
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_9501_OFF");
        v = (e && e[0] == '1') ? 0 : 1;
    }
    return v && H.admaPush && H.admaQueued && H.admaReached;
}

static void admaSwitch(uint32_t ch, int on)
{
    W(0x1B0u + ch * 0x400u, 0); /* off first: the chip drops what it had queued */
    if (on)
        W(0x1B0u + ch * 0x400u, (uint16_t)(1u << ch));
}

/* BlockTransStatus: the IOP address reached (low 24 bits) with the half playing in the top byte; 0 when stopped */
static uint32_t admaPosition(uint32_t ch)
{
    uint32_t at;
    if (!g_adma[ch].on || !g_adma[ch].half)
        return 0;
    if (adma9501On())
    {
        if (!H.admaReached((int)ch, &at))
            at = g_adma[ch].buf + g_adma[ch].idx * g_adma[ch].half;
    }
    else
    {
        const uint64_t played = (H.played ? H.played() : 0u) - g_adma[ch].t0;
        const uint32_t span = g_adma[ch].half * (g_adma[ch].loop ? 2u : 1u);
        at = g_adma[ch].buf + (uint32_t)((g_adma[ch].start + played * 4u) % span);
    }
    {
        const uint32_t half = g_adma[ch].loop && at - g_adma[ch].buf >= g_adma[ch].half ? 1u : 0u;
        return half << 24 | (at & 0xFFFFFFu);
    }
}

static uint32_t admaStop(uint32_t ch)
{
    const uint32_t at = admaPosition(ch) & 0xFFFFFFu;
    if (g_adma[ch].on)
        admaSwitch(ch, 0);
    g_adma[ch].on = 0;
    return at;
}

/* BlockTrans write (mode & 3 = 0, or 3 with a start address): returns the size of one transfer, or -100 */
static uint32_t admaStart(uint32_t ch, uint32_t mode, uint32_t iop, uint32_t size, uint32_t start)
{
    uint32_t from, bytes, idx = 0;
    const int loop = (mode & 0x80u) == 0 && (mode & 0x10u) != 0;
    if (!size)
        return (uint32_t)-100;
    if (mode & 0x80u)
        LOG_LIMITED(s_cb, 4, "[audio] port 9501: BlockTrans ch %u with a callback (mode 0x%X): played once", ch, mode);
    if (loop)
        size >>= 1;
    if (!size)
        return (uint32_t)-100;
    from = start ? start : iop;
    bytes = size;
    if (start)
    {
        uint32_t offset = start - iop;
        bytes = size - offset;
        if (!(offset < size))
        {
            offset -= size;
            if (!loop || !(offset < size))
                return (uint32_t)-100;
            idx = 1;
            bytes = size - offset;
        }
        if ((int32_t)bytes % 1024 > 0)
        {
            bytes = (uint32_t)((int32_t)bytes / 1024 + 1) << 10;
            from = iop + idx * size + (size - bytes);
        }
    }
    if (g_adma[ch].on)
        admaStop(ch);
    g_adma[ch].on = 1;
    g_adma[ch].loop = loop;
    g_adma[ch].buf = iop;
    g_adma[ch].half = size;
    g_adma[ch].idx = idx;
    g_adma[ch].start = from - iop;
    g_adma[ch].t0 = H.played ? H.played() : 0u;
    if (adma9501On())
    {
        admaSwitch(ch, 1);
        if (!H.admaPush((int)ch, from, bytes))
            LOG_LIMITED(s_push, 6, "[audio] port 9501: BlockTrans ch %u: IOP 0x%X (0x%X bytes) could not be queued", ch, from, bytes);
        LOG_LIMITED(s_bt, 12, "[audio] port 9501: BlockTrans ch %u mode 0x%X: streamed sound played natively from IOP 0x%X, %s0x%X bytes, from 0x%X",
                    ch, mode, iop, loop ? "2 halves of " : "", size, from);
    }
    else
        LOG_LIMITED(s_bt0, 6, "[audio] port 9501 off: BlockTrans ch %u mode 0x%X not played (PS2X_9501_OFF=1)", ch, mode);
    return size;
}

/* the sound card's thread: the next half queued when the one playing is nearly done (the DMA interrupt's job) */
static void admaFeed(uint32_t frames)
{
    uint32_t ch;
    if (!adma9501On())
        return;
    for (ch = 0; ch < 2; ++ch)
    {
        int n;
        if (!g_adma[ch].on)
            continue;
        for (n = 0; n < 2 && H.admaQueued((int)ch) < frames + 512u; ++n)
        {
            if (!g_adma[ch].loop)
            {
                if (H.admaQueued((int)ch) == 0)
                {
                    admaSwitch(ch, 0); /* a one-shot transfer ended (AutoDmaOff) */
                    g_adma[ch].on = 0;
                }
                break;
            }
            g_adma[ch].idx ^= 1u;
            if (!H.admaPush((int)ch, g_adma[ch].buf + g_adma[ch].idx * g_adma[ch].half, g_adma[ch].half))
                break;
        }
    }
}

static uint32_t remote(uint32_t cmd, const uint32_t a[6])
{
    switch (cmd)
    {
    case 0x8000:
        LOG_LIMITED(s_init, 2, "[audio] port 9500: sound remote ready (SDRDRV not on the IOP)");
        return 0;
    case 0x8010: sdSetParam(a[0] & 0xFFFFu, a[1]); return 0;
    case 0x8020: return sdGetParam(a[0] & 0xFFFFu);
    case 0x8030: sdSetSwitch(a[0] & 0xFFFFu, a[1]); return 0;
    case 0x8040: return sdGetSwitch(a[0] & 0xFFFFu);
    case 0x8050: sdSetAddr(a[0] & 0xFFFFu, a[1]); return 0;
    case 0x8060: return sdGetAddr(a[0] & 0xFFFFu);
    case 0x8070: sdSetCoreAttr(a[0] & 0xFFFFu, a[1]); return 0;
    case 0x8080: return sdGetCoreAttr(a[0] & 0xFFFFu);
    case 0x80D0: /* VoiceTrans(channel, mode, IOP address, sound RAM address, bytes) */
        if ((a[1] & 3u) == 0u && a[4] && a[4] <= 0x200000u && H.ramWrite)
        {
            uint8_t *tmp = (uint8_t *)malloc(a[4]);
            if (tmp && iopCopy(a[2], tmp, a[4]))
                H.ramWrite(a[3], tmp, a[4]);
            free(tmp);
            return a[4];
        }
        LOG_LIMITED(s_vt, 6, "[audio] port 9500: VoiceTrans mode %u (0x%X bytes) not done", a[1], a[4]);
        return 0;
    case 0x80E0: /* BlockTrans(channel, mode, address, bytes, start): cutscene sound (port 9501) */
    {
        const uint32_t ch = a[0] & 1u;
        switch (a[1] & 3u)
        {
        case 2u: return admaStop(ch);
        case 0u: return admaStart(ch, a[1], a[2], a[3], 0u);
        case 3u: return admaStart(ch, a[1], a[2], a[3], a[4]);
        default:
            LOG_LIMITED(s_btr, 4, "[audio] port 9501: BlockTrans read (mode 0x%X) not done", a[1]);
            return (uint32_t)-100;
        }
    }
    case 0x80F0: return 1;
    case 0x8100: return admaPosition(a[0] & 1u);
    case 0x8180: /* StopTrans(channel) */
        admaStop(a[0] & 1u);
        return 0;
    default:
        LOG_LIMITED(s_rem, 20, "[audio] port 9500: sound remote command 0x%X not done", cmd);
        return 0;
    }
}

/* ======================================================================================== entry points */

void snd9500Init(const Snd9500Host *host)
{
    if (!host)
        return;
    H = *host;
    g_ready = 1;
}

int snd9500Command(const uint32_t record[12], uint32_t eeData, uint32_t dataBytes)
{
    uint32_t rec[12];
    const uint8_t *data = 0;
    if (!g_ready)
        return 0;
    memcpy(rec, record, sizeof rec);
    if (eeData && dataBytes && H.ee)
        data = H.ee(eeData, dataBytes);
    lock();
    command(rec, data, data ? dataBytes : 0u);
    unlock();
    flushAnswers();
    return 1;
}

int snd9500SetDma(uint32_t eeSrc, uint32_t iopDst, uint32_t bytes)
{
    Stream *s;
    const uint8_t *src;
    uint32_t counter;
    int opened;
    if (!g_ready)
        return 0;
    lock();
    s = 0;
    {
        unsigned i;
        for (i = 0; i < STREAMS; ++i)
            if (g_streams[i].used && g_streams[i].top == iopDst)
                s = &g_streams[i];
    }
    if (!s)
    {
        unlock();
        return 0;
    }
    src = H.ee ? H.ee(eeSrc, 0xEC0u) : 0;
    if (!src || bytes < 0xEC0u)
    {
        unlock();
        LOG_LIMITED(s_badDma, 10, "[audio] port 9500: stream image not readable (0x%X, 0x%X bytes)", eeSrc, bytes);
        return 1;
    }
    /* EeLinkResume 0x16C98 */
    counter = rd32(src + 0xE98);
    if (s->haveCounter && counter == s->lastCounter)
    {
        unlock();
        return 1;
    }
    memcpy(s->img, src, 0xEC0u);
    opened = streamUpdate(s);
    streamQuery(s, s->img + 0xF00);
    wr32(s->img + 0xF00 + 0xC4, opened ? 2u : 1u);
    wr32(s->img + 0xF00 + 0xC8, counter);
    s->lastCounter = counter;
    s->haveCounter = 1;
    {
        uint8_t *dst = H.ee ? H.ee(opened ? s->q - 0xF00u : s->q, opened ? 0x1000u : 0x100u) : 0;
        if (dst)
            memcpy(dst, opened ? s->img : s->img + 0xF00, opened ? 0x1000u : 0x100u);
    }
    unlock();
    flushAnswers();
    return 1;
}

uint32_t snd9500Remote(uint32_t cmd, const uint32_t args[6])
{
    uint32_t result;
    if (!g_ready)
        return 0;
    lock();
    result = remote(cmd, args);
    unlock();
    return result;
}

void snd9500BeforeRender(uint32_t frames)
{
    unsigned i;
    if (!g_ready)
        return;
    lock();
    admaFeed(frames); /* port 9501 */
    slideAll9506(); /* port 9506: volumes follow the game while a sound plays */
    for (i = 0; i < STREAMS; ++i)
    {
        Stream *s = &g_streams[i];
        uint32_t sdv, nax, pos;
        int half;
        if (!s->used || !s->playing || s->claim != 2 || !s->channels)
            continue;
        if (s->ended && !s->finished && !streamVoicesSounding(s))
        {
            s->finished = 1;
            LOG_LIMITED(s_end, 40, "[audio] port 9500: music %s played to its end", s->name);
            continue;
        }
        if (s->paused || s->finished)
            continue;
        sdv = (uint32_t)s->vcore[0] | (uint32_t)s->vvoice[0] << 1;
        nax = sdGetAddr((sdv | 0x2240u) & 0xFFFFu);
        pos = nax - ringStart(s, 0);
        if (pos >= RING)
            continue;
        half = pos >= HALF ? 1 : 0;
        if (half != s->fillHalf)
        {
            streamFillHalf(s, s->fillHalf); /* the half just played gets the next piece */
            s->fillHalf = half;
        }
    }
    unlock();
}

/* port 12501: MUSIC VOLUME: the voices the music streams hold now (the chip scales them by MUSIC, the rest by EFFECTS) */
void snd9500MusicVoices12501(uint32_t mask[2])
{
    unsigned i, ch;
    mask[0] = mask[1] = 0u;
    if (!g_ready)
        return;
    lock();
    for (i = 0; i < STREAMS; ++i)
    {
        const Stream *s = &g_streams[i];
        if (!s->used || s->claim != 2)
            continue;
        for (ch = 0; ch < s->channels && ch < CHANNELS; ++ch)
            if (s->vcore[ch] >= 0 && s->vcore[ch] <= 1 && s->vvoice[ch] >= 0 && s->vvoice[ch] < 24)
                mask[s->vcore[ch]] |= 1u << s->vvoice[ch];
    }
    unlock();
}
