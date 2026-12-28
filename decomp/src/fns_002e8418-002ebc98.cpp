// Hand-written game functions 0x2E8418 to 0x2EBC98 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x2E8418 Unpack2E8418
//   0x2E8490 AdpcmStep2E8490
//   0x2E8550 UnpackBlocks2E8550
//   0x2E8678 AdpcmEncodeStep
//   0x2E8790 PackBlocks2E8790
//   0x2E88C0 Return0_2E88C0
//   0x2E88C8 RegisterType708568
//   0x2E8938 Init708568With2DB230
//   0x2E8958 RegisterType708590
//   0x2E89C8 Init708590With2DB230
//   0x2E89F8 UnlinkAndRelease2E89F8
//   0x2E8A50 StartLink2E8A50
//   0x2E8C50 HandleReply2E8C50
//   0x2E8E00 RwaRPCTransfer
//   0x2E9080 InstallStreamHandler
//   0x2E9110 ShutdownStreaming
//   0x2E9190 GetGlobal73A0
//   0x2E91A0 PostStreamMessage
//   0x2E9220 PumpStreamQueue
//   0x2E92E0 SetUpCodecClassA
//   0x2E9450 OpenStreamChannel
//   0x2E96E0 TakeStreamReply
//   0x2E9868 ApplyConfig2E9868
//   0x2E99D0 QueryConfig2E99D0
//   0x2E9B80 Send70E400
//   0x2E9BB8 CreateStreamSoundType
//   0x2E9C60 Call2EDCD8At2C0
//   0x2E9C80 SetStreamInfo2E9C80
//   0x2E9D80 Call2EDCF0At2C0
//   0x2E9DA0 StreamState2E9DA0
//   0x2E9DD0 GetFieldF44_2E9DD0
//   0x2E9DD8 SetFixedVector
//   0x2E9E58 RequestAndSleep
//   0x2E9EB0 ClearTriple
//   0x2E9EC8 Apply2E9868ReturnSelf
//   0x2E9EF8 GetStreamProgress
//   0x2E9FB0 ApplyMember2C0_2EDCD8
//   0x2E9FE0 SetupStreamDevice
//   0x2EA0E8 ApplyMember2C0_2EDCF0
//   0x2EA118 GetStateF40
//   0x2EA150 GetPropF44_2EA150
//   0x2EA160 GetPropF48_2EA160
//   0x2EA170 SetFixedVectorFrom
//   0x2EA1E8 ClearOutArg2_2EA1E8
//   0x2EA1F8 SetFixedValue
//   0x2EA250 GetFixedF50
//   0x2EA270 IopStreamQueryA
//   0x2EA318 Apply2E99D0ReturnSelf
//   0x2EA348 IopStreamQueryB
//   0x2EA3F8 StartSubsystems
//   0x2EA470 StreamRpcCallback
//   0x2EA770 SetUpCodecClassB
//   0x2EA8F0 InitStreaming
//   0x2EABD0 SendStreamState
//   0x2EAD20 SetReverbProperties
//   0x2EAF70 AllocateSpuVoice
//   0x2EB240 ClaimChannels2EB240
//   0x2EB3B0 ReleaseChannel2EB3B0
//   0x2EB5A0 ClearMaskedStreamSlots
//   0x2EB630 Send70E700
//   0x2EB670 InitIfNeeded2EB670
//   0x2EB6B0 CreateSoundTypeG
//   0x2EB768 Run2E8E00Mode2A
//   0x2EB7C8 Run2E8E00Mode30
//   0x2EB818 SetupStream2EB818
//   0x2EB958 Run2E8E00Mode44
//   0x2EB9A8 Run2E8E00Mode46
//   0x2EB9F8 OpenStreamPort
//   0x2EBA88 ClearBit24AndNotify
//   0x2EBAE0 StopStreaming2EBAE0
//   0x2EBBE8 GetFormat30
//   0x2EBC08 SetModeBlock698
//   0x2EBC40 GetModeBlock698
//   0x2EBC78 SetScaledInt6A0
//   0x2EBC98 GetScaledInt6A0

// ===== 0x2E8418 Unpack2E8418 (was 002e8418_Unpack2E8418.cpp) =====
// 0x2E8418 Unpack2E8418 (fmt, src, dst): blocks = fmt->+8 / (channels * 0x24), channels = the byte at fmt+0xD (a 0 count
// divides by zero: break 7); 1 channel: 0x2E8550(src, dst, blocks), 2 channels: 0x2E7C18(src, dst, blocks), their
// result returned; any other count returns 2
#include "decomp_d.h"
namespace fn_002e8418 {
PS2X_DECOMP(0x2E8418, Unpack2E8418, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fmt = arg(ctx, 0), src = arg(ctx, 1), dst = arg(ctx, 2);
    const uint32_t ch = g.ld8(fmt + 0xD);
    const uint32_t blocks = divuLo(ctx, g.ld32(fmt + 8), ch * 0x24u);
    if (ch == 0)
        divZeroBreak(rdram, ctx, runtime);
    if (ch == 1)
    {
        jal(rdram, ctx, runtime, 0x2E8550u, {src, dst, blocks});
        retVoid(ctx);
        return;
    }
    if (ch == 2)
    {
        jal(rdram, ctx, runtime, 0x2E7C18u, {src, dst, blocks});
        retVoid(ctx);
        return;
    }
    ret(ctx, 2);
}
} // namespace fn_002e8418

// ===== 0x2E8490 AdpcmStep2E8490 (was 002e8490_AdpcmStep2E8490.cpp) =====
// 0x2E8490 AdpcmStep2E8490 (nib, &pred, &idx): one IMA ADPCM decode step: step = the 16-bit table at 0x685460[idx], pred +=
// or -= ((nib & 7) * 2 + 1) * step >> 3 (bit 8 = minus), clamped to -32768..32767; idx += the table at
// 0x685440[nib], kept in 0..0x58. Returns 0x58, or the negative idx when it went below 0
#include "decomp_d.h"
namespace fn_002e8490 {
PS2X_DECOMP(0x2E8490, AdpcmStep2E8490, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t nib = arg(ctx, 0), pred = arg(ctx, 1), idxp = arg(ctx, 2);
    const int32_t step = static_cast<int16_t>(g.ld16((g.ld32(idxp) << 1) + 0x685460u));
    const uint32_t delta = ((((nib & 7u) << 1) + 1) * static_cast<uint32_t>(step)) >> 3;
    if ((nib & 8u) != 0)
        g.st32(pred, g.ld32(pred) - delta);
    else
        g.st32(pred, g.ld32(pred) + delta);
    const int32_t p = static_cast<int32_t>(g.ld32(pred));
    if (p < -0x8000)
        g.st32(pred, 0xFFFF8000u);
    else if (p > 0x7FFF)
        g.st32(pred, 0x7FFF);
    const uint32_t idx = g.ld32(idxp) + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16((nib << 1) + 0x685440u))));
    g.st32(idxp, idx);
    if (static_cast<int32_t>(idx) < 0)
    {
        g.st32(idxp, 0);
        ret(ctx, idx);
        return;
    }
    if (static_cast<int32_t>(idx) >= 0x59)
        g.st32(idxp, 0x58);
    ret(ctx, 0x58);
}
} // namespace fn_002e8490

// ===== 0x2E8550 UnpackBlocks2E8550 (was 002e8550_UnpackBlocks2E8550.cpp) =====
// 0x2E8550 UnpackBlocks2E8550 (src, dst, n): n blocks of 9 words each to 64 16-bit values: the first word's low 16 bits (signed) and
// bits 16..22 make a 2-word state on the stack (bits 16..22 of 0x59 or more: returns 0); its low half is the first
// value, then the next 8 words give 8, 8, 8, 8, 8, 8, 8 and 7 nibbles (low first), each fed to 0x2E8490(nibble,
// &state[0], &state[1]) and followed by the state's low half. Returns 1
#include "decomp_d.h"
namespace fn_002e8550 {
PS2X_DECOMP(0x2E8550, UnpackBlocks2E8550, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t src = arg(ctx, 0), dst = arg(ctx, 1);
    if (reg64(ctx, 6) == 0)
    {
        ret(ctx, 1);
        return;
    }
    uint32_t k = arg(ctx, 2) - 1;
    const Frame frame(ctx, 0xB0);
    const uint32_t sp = frame.at(0);
    for (;;)
    {
        uint32_t w = g.ld32(src);
        src += 4;
        const uint32_t sh = (w >> 16) & 0x7Fu;
        g.st32(sp, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(w))));
        g.st32(sp + 4, sh);
        if (sh >= 0x59)
        {
            ret(ctx, 0);
            return;
        }
        g.st16(dst, g.ld16(sp));
        dst += 2;
        for (uint32_t word = 0; word < 8; ++word)
        {
            w = g.ld32(src);
            src += 4;
            const uint32_t count = word == 7 ? 7u : 8u;
            for (uint32_t i = 0; i < count; ++i)
            {
                const uint32_t nib = w & 0xFu;
                w >>= 4;
                jal(rdram, ctx, runtime, 0x2E8490u, {nib, sp, sp + 4});
                g.st16(dst, g.ld16(sp));
                dst += 2;
            }
        }
        if (--k == 0xFFFFFFFFu)
            break;
    }
    ret(ctx, 1);
}
} // namespace fn_002e8550

// ===== 0x2E8678 AdpcmEncodeStep (was 002e8678_AdpcmEncodeStep.cpp) =====
// 0x2E8678 AdpcmEncodeStep(sample, pred, index): one IMA ADPCM encoder step: the 4-bit code for sample (16-bit) given
// the predicted value *pred and step index *index (step table at 0x685460, index changes at 0x685440); updates
// *pred (clamped to 16 bits) and *index (0..88). Returns the code.
#include "ps2x_decomp.h"
namespace fn_002e8678 {
PS2X_DECOMP(0x2E8678, AdpcmEncodeStep, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int32_t sample = static_cast<int16_t>(arg(ctx, 0));
    const uint32_t predp = arg(ctx, 1), indexp = arg(ctx, 2);
    const int32_t s16 = static_cast<int32_t>(g.ld16(0x685460u + g.ld32(indexp) * 2) << 16); // step << 16
    int32_t diff = static_cast<int32_t>(static_cast<uint32_t>(sample) - g.ld32(predp));
    uint32_t code = 0;
    if (diff < 0)
    {
        code = 8;
        diff = static_cast<int32_t>(0u - static_cast<uint32_t>(diff));
    }
    for (int bit = 2; bit >= 0; --bit) // step, step / 2, step / 4
    {
        const int32_t part = s16 >> (18 - bit);
        if (!(diff < part))
        {
            diff -= part;
            code |= 1u << bit;
        }
    }
    const uint32_t eighth = static_cast<uint32_t>(s16 >> 19);
    const uint32_t p = (code & 8u) ? static_cast<uint32_t>(sample) + static_cast<uint32_t>(diff) - eighth
                                   : static_cast<uint32_t>(sample) - static_cast<uint32_t>(diff) + eighth;
    g.st32(predp, p);
    const int32_t q = static_cast<int32_t>(g.ld32(predp));
    if (q > 0x7FFF)
        g.st32(predp, 0x7FFF);
    else if (q < -0x8000)
        g.st32(predp, 0xFFFF8000u);
    const int32_t idx = static_cast<int32_t>(g.ld32(indexp) + static_cast<uint32_t>(static_cast<int16_t>(
                                                                  g.ld16(0x685440u + code * 2))));
    g.st32(indexp, static_cast<uint32_t>(idx));
    if (idx < 0)
        g.st32(indexp, 0);
    else if (!(idx < 0x59))
        g.st32(indexp, 0x58);
    ret(ctx, code);
}
} // namespace fn_002e8678

// ===== 0x2E8790 PackBlocks2E8790 (was 002e8790_PackBlocks2E8790.cpp) =====
// 0x2E8790 PackBlocks2E8790 (src, dst, n): packs n 16-bit samples into blocks of 64 ((n + 63) / 64 blocks, 0x24 bytes each, the
// returned size): a word of the first sample's low half | the stack state's +4 << 16, then 63 more samples through
// 0x2E8678(sample, &state[0], &state[1]) whose nibbles (<< 28 into a shifting word) make 8 words. Past the last sample
// (and for the 64th slot of each block, whose sample is never read) it feeds 0
#include "decomp_d.h"
namespace fn_002e8790 {
PS2X_DECOMP(0x2E8790, PackBlocks2E8790, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t src = arg(ctx, 0), dst = arg(ctx, 1);
    const uint32_t blocks = (arg(ctx, 2) + 0x3Fu) >> 6;
    const uint32_t size = blocks * 0x24u;
    int32_t left = static_cast<int32_t>(arg(ctx, 2));
    const Frame frame(ctx, 0xB0);
    const uint32_t sp = frame.at(0);
    g.st32(sp + 4, 0);
    auto lh = [&](uint32_t p) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(g.ld16(p)))); };
    for (uint32_t b = blocks; b != 0; --b)
    {
        g.st32(sp, static_cast<uint32_t>(lh(src)));
        src += 2;
        --left;
        g.st32(dst, g.ld16(sp) | (g.ld32(sp + 4) << 16));
        dst += 4;
        uint32_t bits = 0;
        for (uint32_t i = 0; i < 0x40; ++i)
        {
            bits >>= 4;
            if (left > 0 && i < 0x3F)
            {
                setReg64(ctx, 4, lh(src));
                --left;
                src += 2;
            }
            else
                setReg64(ctx, 4, 0);
            setReg64(ctx, 5, sp);
            setReg64(ctx, 6, sp + 4);
            bits |= jal(rdram, ctx, runtime, 0x2E8678u) << 28;
            if ((i & 7) == 7)
            {
                g.st32(dst, bits);
                dst += 4;
                bits = 0;
            }
        }
    }
    ret(ctx, size);
}
} // namespace fn_002e8790

// ===== 0x2E88C0 Return0_2E88C0 (was 002e88c0_Return0_2E88C0.cpp) =====
// 0x2E88C0 Return0_2E88C0(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_002e88c0 {
PS2X_DECOMP(0x2E88C0, Return0_2E88C0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_002e88c0

// ===== 0x2E88C8 RegisterType708568 (was 002e88c8_RegisterType708568.cpp) =====
// 0x2E88C8 RegisterType708568 (): sets up the type record at 0x708568 once: 0 when 0x2DB188(it) says it is done already; else
// 0x2DB148(it, 0x6AFB90, 0) and 0x2DB3F0(it, 0x6856B0, 14, 0x6857C8, t0 = 15) (its method tables) and returns it
#include "decomp_d.h"
namespace fn_002e88c8 {
PS2X_DECOMP(0x2E88C8, RegisterType708568, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t type = 0x708568u;
    jal(rdram, ctx, runtime, 0x2DB188u, {type});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2DB148u, {type, 0x6AFB90u, 0u});
    setReg(ctx, 8, 15u);
    jal(rdram, ctx, runtime, 0x2DB3F0u, {type, 0x6856B0u, 14u, 0x6857C8u});
    ret(ctx, type);
}
} // namespace fn_002e88c8

// ===== 0x2E8938 Init708568With2DB230 (was 002e8938_Init708568With2DB230.cpp) =====
// 0x2E8938 Init708568With2DB230 (...): returns 0x2DB230(0x708568) (a static object), the other arguments unchanged
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002e8938 {
PS2X_DECOMP(0x2E8938, Init708568With2DB230, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2DB230u, {0x708568u})), retVoid(ctx));
}
} // namespace fn_002e8938

// ===== 0x2E8958 RegisterType708590 (was 002e8958_RegisterType708590.cpp) =====
// 0x2E8958 RegisterType708590 (): sets up the type record at 0x708590 once: 0 when 0x2DB188(it) says it is done already; else
// 0x2DB148(it, 0x6AFBE0, 0) and 0x2DB3F0(it, 0x6858F8, 8, 0x685998, t0 = 9) (its method tables) and returns it
#include "decomp_d.h"
namespace fn_002e8958 {
PS2X_DECOMP(0x2E8958, RegisterType708590, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t type = 0x708590u;
    jal(rdram, ctx, runtime, 0x2DB188u, {type});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2DB148u, {type, 0x6AFBE0u, 0u});
    setReg(ctx, 8, 9u);
    jal(rdram, ctx, runtime, 0x2DB3F0u, {type, 0x6858F8u, 8u, 0x685998u});
    ret(ctx, type);
}
} // namespace fn_002e8958

// ===== 0x2E89C8 Init708590With2DB230 (was 002e89c8_Init708590With2DB230.cpp) =====
// 0x2E89C8 Init708590With2DB230 (...): returns 0x2DB230(0x708590) (a static object), the other arguments unchanged
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002e89c8 {
PS2X_DECOMP(0x2E89C8, Init708590With2DB230, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2DB230u, {0x708590u})), retVoid(ctx));
}
} // namespace fn_002e89c8

// ===== 0x2E89F8 UnlinkAndRelease2E89F8 (was 002e89f8_UnlinkAndRelease2E89F8.cpp) =====
// 0x2E89F8 UnlinkAndRelease2E89F8 (node): takes node out of its doubly linked list (+0x20 next, +0x24 prev: prev->next = next, next->prev = prev),
// calls 0x2DF5D8(node, prev) and then 0x2DC200(node)
#include "decomp_d.h"
namespace fn_002e89f8 {
PS2X_DECOMP(0x2E89F8, UnlinkAndRelease2E89F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0);
    const uint32_t prev = g.ld32(node + 0x24);
    g.st32(prev, g.ld32(node + 0x20));
    const uint32_t next = g.ld32(node + 0x20);
    g.st32(next + 4, g.ld32(node + 0x24));
    jal(rdram, ctx, runtime, 0x2DF5D8u, {node, prev});
    jal(rdram, ctx, runtime, 0x2DC200u, {node});
    retVoid(ctx);
}
} // namespace fn_002e89f8

// ===== 0x2E8A50 StartLink2E8A50 (was 002e8a50_StartLink2E8A50.cpp) =====
// 0x2E8A50 StartLink2E8A50 (hook, hookArg, priority): starts the link to the other processor. Keeps the hook / its argument (gp-0x73A4 /
// gp-0x739C), 0x3211B0(0x321210(), 0x32) at gp-0x73AC, clears gp-0x7390 / gp-0x738C, makes two semaphores (0x3120A0 at
// gp-0x6F88 / gp-0x6F84) and a thread (0x3120E8 on 0x708BC0, entry 0x2E9220, the priority, 0x800 bytes of stack at
// 0x708C00) that it starts (0x3121C8); a failure undoes what was made (0x312048 / 0x321330) and returns 0. Then it sends
// command 1 (0x2E8E00) and waits up to 600 rounds (0x3215A0(0), 0x294D28(0)) for the answer word gp-0x7394, which must be
// 0x116, then command 2 and the same wait on gp-0x7398. Returns 1; a timeout or a wrong answer ends with 0x2E9110 and 0
#include "decomp_d.h"
namespace fn_002e8a50 {
PS2X_DECOMP(0x2E8A50, StartLink2E8A50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28), priority = arg(ctx, 2);
    const uint32_t semA = gp - 0x6F88, semB = gp - 0x6F84, answer1 = gp - 0x7394, answer2 = gp - 0x7398;
    g.st32(gp - 0x73A4, arg(ctx, 0));
    g.st32(gp - 0x739C, arg(ctx, 1));
    const uint32_t state = jal(rdram, ctx, runtime, 0x321210u);
    const uint32_t r = jal(rdram, ctx, runtime, 0x3211B0u, {state, 0x32});
    g.st32(gp - 0x7390, 0);
    g.st32(gp - 0x73AC, r);
    g.st32(gp - 0x738C, 0);
    if (jal(rdram, ctx, runtime, 0x3120A0u, {semA, 0, 0x80}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (jal(rdram, ctx, runtime, 0x3120A0u, {semB, 1, 0x80}) == 0)
    {
        jal(rdram, ctx, runtime, 0x321330u, {g.ld32(semA)});
        ret(ctx, 0);
        return;
    }
    const uint32_t thread = 0x708BC0u;
    g.st32(thread + 0x10, 0x708C00u);
    bool ok = jal(rdram, ctx, runtime, 0x3120E8u, {thread, 0x2E9220u, priority, 0x800}) != 0;
    if (ok && jal(rdram, ctx, runtime, 0x3121C8u, {thread, 0}) == 0)
    {
        jal(rdram, ctx, runtime, 0x312048u, {thread});
        ok = false;
    }
    if (!ok)
    {
        jal(rdram, ctx, runtime, 0x321330u, {g.ld32(semB)});
        jal(rdram, ctx, runtime, 0x321330u, {g.ld32(semA)});
        ret(ctx, 0);
        return;
    }
    // sends a command and waits up to 600 rounds for its answer word; true when it came
    auto command = [&](uint32_t cmd, uint32_t word) {
        g.st32(word, 0);
        jal(rdram, ctx, runtime, 0x2E8E00u, {0, 0, 0, cmd, 0, 0, 0, 0});
        uint32_t rounds = 0;
        while (g.ld32(word) == 0)
        {
            jal(rdram, ctx, runtime, 0x3215A0u, {0});
            ++rounds;
            jal(rdram, ctx, runtime, 0x294D28u, {0});
            if (g.ld32(word) != 0 || rounds >= 600)
                break;
        }
        return rounds != 600;
    };
    g.st32(gp - 0x73A8, 1);
    if (!command(1, answer1))
    {
        jal(rdram, ctx, runtime, 0x2E9110u);
        ret(ctx, 0);
        return;
    }
    if (g.ld32(answer1) != 0x116)
    {
        jal(rdram, ctx, runtime, 0x2E9110u, {0});
        ret(ctx, 0);
        return;
    }
    if (!command(2, answer2))
    {
        jal(rdram, ctx, runtime, 0x2E9110u);
        ret(ctx, 0);
        return;
    }
    ret(ctx, 1);
}
} // namespace fn_002e8a50

// ===== 0x2E8C50 HandleReply2E8C50 (was 002e8c50_HandleReply2E8C50.cpp) =====
// 0x2E8C50 HandleReply2E8C50 (msg): handles a reply from the other processor by its type +0x10. 9: keeps +0x24 at gp-0x7394; 10: at gp-0x7398;
// 11-14 and 16: with +0x2C set (every type but 12 also clears the busy word gp-0x73A0) calls the +0x14 handler with (+0x24, +0x28); 15: the same, or with +0x2C clear it turns msg into a type 7
// request and sends it (0x324118(0, msg, 0x30, +0x18, gp-0x7398 word, min(+0x20, 0x8000))). Other types go to the hook
// at gp-0x73A4 (gp-0x739C word, type, +0x24, +0x28, +0x14). Then, for +0x2C set, nothing busy and a queued request
// left (gp-0x7384 below gp-0x7380), the next of the 128 64-byte requests at 0x70C400 is sent (type 7 marks busy) unless
// 0x3216C0(gp-0x6F8C word, it) takes it (answer >= 0); 0x324118's answer goes to gp-0x6F8C. Returns 1
#include "decomp_d.h"
namespace fn_002e8c50 {
PS2X_DECOMP(0x2E8C50, HandleReply2E8C50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t msg = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28), busy = gp - 0x73A0, last = gp - 0x6F8C;
    const uint32_t type = g.ld32(msg + 0x10);
    bool callHandler = false;
    switch (type)
    {
    case 9:
        g.st32(gp - 0x7394, g.ld32(msg + 0x24));
        break;
    case 10:
        g.st32(gp - 0x7398, g.ld32(msg + 0x24));
        break;
    case 11: case 12: case 13: case 14: case 16:
        if (g.ld32(msg + 0x2C) == 0)
        {
            ret(ctx, 1);
            return;
        }
        if (g.ld32(msg + 0x10) != 12)
            g.st32(busy, 0);
        callHandler = true;
        break;
    case 15:
        if (g.ld32(msg + 0x2C) != 0)
        {
            g.st32(busy, 0);
            callHandler = true;
        }
        else
        {
            const int32_t want = static_cast<int32_t>(g.ld32(msg + 0x20));
            const uint32_t stream = g.ld32(gp - 0x7398);
            g.st32(msg + 0x10, 7);
            jal(rdram, ctx, runtime, 0x324118u, {0, msg, 0x30, g.ld32(msg + 0x18), stream,
                                                 static_cast<uint32_t>(want > 0x8000 ? 0x8000 : want)});
        }
        break;
    default:
    {
        const uint32_t hook = g.ld32(gp - 0x73A4);
        if (hook != 0)
            jal(rdram, ctx, runtime, hook, {g.ld32(gp - 0x739C), type, g.ld32(msg + 0x24), g.ld32(msg + 0x28), g.ld32(msg + 0x14)});
        break;
    }
    }
    if (callHandler)
    {
        const uint32_t handler = g.ld32(msg + 0x14);
        if (handler != 0)
            jal(rdram, ctx, runtime, handler, {g.ld32(msg + 0x24), g.ld32(msg + 0x28)});
    }
    if (g.ld32(msg + 0x2C) != 0 && g.ld32(busy) == 0 && g.ld32(gp - 0x7384) < g.ld32(gp - 0x7380))
    {
        const uint32_t next = 0x70C400u + ((g.ld32(gp - 0x7384) & 0x7F) << 6);
        if (g.ld32(next + 0x10) == 7)
            g.st32(busy, 1);
        const uint32_t other = g.ld32(last);
        if (other != 0)
        {
            jal(rdram, ctx, runtime, 0x3216C0u, {other, next});
            if (static_cast<int64_t>(reg64(ctx, 2)) >= 0)
            {
                ret(ctx, 1);
                return;
            }
        }
        g.st32(last, jal(rdram, ctx, runtime, 0x324118u, {0, next, 0x30, g.ld32(next + 0x30), g.ld32(next + 0x34), g.ld32(next + 0x38)}));
        g.st32(gp - 0x7384, g.ld32(gp - 0x7384) + 1);
    }
    ret(ctx, 1);
}
} // namespace fn_002e8c50

// ===== 0x2E8E00 RwaRPCTransfer (was 002e8e00_RwaRPCTransfer.cpp) =====
// 0x2E8E00 RwaRPCTransfer(src, dst, size, command, unused, arg1, arg2, arg3): queues a transfer for the IOP side,
// with the queue's semaphore (gp-0x6F84) held (WaitSema 0x321360 / SignalSema 0x321340). The command picks how:
//   7: one piece of up to 0x8000 bytes (the rest is dropped) to dst from the address at gp-0x7398; 8: one empty
//      piece; both go to the second
//      queue when its flag (gp-0x73A0) is already set, else they set the flag and use the first queue;
//   3, 5, 6, 25: one empty piece on the first queue; anything else: pieces of up to 0xFFC00 bytes of src to dst
//      on the first queue.
// First queue: 0x30-byte records at 0x70AC00 (index gp-0x7388 & 0x7F), each sent with 0x324118(0, record, 0x30,
// dst, src, piece). Second queue: 0x40-byte records at 0x70C400 (index gp-0x7380 & 0x7F) that also keep dst / src /
// piece (+0x30..+0x38); when it is full (gp-0x7380 >= gp-0x7384 + 0x80) the game prints the "queue FULL" message
// (0x313C28) and drops the oldest (gp-0x7384 + 1). Each record: command +0x10, arg1 +0x14, dst +0x18, src +0x1C,
// size +0x20, arg2 +0x24, arg3 +0x28, 1 at +0x2C for the last piece. The index counts up once per piece.
// Returns what SignalSema returns.
// 0xD0-byte frame: src / dst / command / arg1-3 +0..+0x14, t2 +0x20 (kept across the send), ra +0x30, fp +0x40,
// s7..s0 +0x50..+0xC0.
#include "ps2x_decomp.h"
namespace fn_002e8e00 {
PS2X_DECOMP(0x2E8E00, RwaRPCTransfer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = reg(ctx, 4), dst = reg(ctx, 5), size = reg(ctx, 6), command = reg(ctx, 7);
    const uint32_t arg1 = reg(ctx, 9), arg2 = reg(ctx, 10), arg3 = reg(ctx, 11);
    Frame f(ctx, 0xD0);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    g.st32(sp, src);
    const int slotOf[9] = {0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st32(sp + 8u, command);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x30u, ra);
    g.st32(sp + 4u, dst);
    g.st32(sp + 0xCu, arg1);
    g.st32(sp + 0x10u, arg2);
    g.st32(sp + 0x14u, arg3);
    const uint32_t gp = reg(ctx, 28);
    setReg(ctx, 4, g.ld32(gp - 0x6F84u));
    call(rdram, ctx, runtime, 0x321360u);

    uint32_t left = 0, from = 0, to = 0, pieceMax = 0; // s1, s3, s4, s5
    int queue = 1;                                      // s6
    switch (command)
    {
    case 3: case 5: case 6: case 25:
        break;
    case 7:
        left = size < 0x8000u ? size : 0x8000u;
        pieceMax = 0x8000u;
        to = g.ld32(sp + 4u);
        from = g.ld32(gp - 0x7398u);
        if (g.ld32(gp - 0x73A0u) != 0)
            queue = 2;
        else
            g.st32(gp - 0x73A0u, 1);
        break;
    case 8:
        if (g.ld32(gp - 0x73A0u) != 0)
            queue = 2;
        else
            g.st32(gp - 0x73A0u, 1);
        break;
    default:
        pieceMax = 0xFFC00u;
        to = g.ld32(sp + 4u);
        from = g.ld32(sp);
        left = size;
        break;
    }
    if (queue == 2 && !(g.ld32(gp - 0x7380u) < g.ld32(gp - 0x7384u) + 0x80u))
    {
        setReg(ctx, 4, 0x6AFD20u); // "EE  RwaRPCTransfer : ERROR! DMA command queue FULL! Discarding o..."
        call(rdram, ctx, runtime, 0x313C28u);
        g.st32(gp - 0x7384u, g.ld32(gp - 0x7384u) + 1u);
    }
    const uint32_t counter = queue == 2 ? gp - 0x7380u : gp - 0x7388u; // s2
    setReg(ctx, 10, 2); // t2 (the game compares the queue with it)
    do
    {
        const uint32_t index = g.ld32(counter) & 0x7Fu;
        const uint32_t record = queue == 2 ? 0x70C400u + index * 0x40u : 0x70AC00u + index * 0x30u;
        const uint32_t piece = left < pieceMax ? left : pieceMax; // s0
        g.st32(record + 0x10u, g.ld32(sp + 8u));
        g.st32(record + 0x18u, g.ld32(sp + 4u));
        g.st32(record + 0x20u, size);
        g.st32(record + 0x1Cu, g.ld32(sp));
        g.st32(record + 0x24u, g.ld32(sp + 0x10u));
        g.st32(record + 0x28u, g.ld32(sp + 0x14u));
        g.st32(record + 0x14u, g.ld32(sp + 0xCu));
        g.st32(record + 0x2Cu, piece == left ? 1u : 0u);
        if (queue != 2)
        {
            uint64_t t2[2]; // sq / lq t2 around the call
            std::memcpy(t2, &ctx->r[10], sizeof t2);
            g.st64(sp + 0x20u, t2[0]);
            g.st64(sp + 0x28u, t2[1]);
            setReg(ctx, 4, 0);
            setReg(ctx, 5, record);
            setReg(ctx, 6, 0x30);
            setReg(ctx, 7, to);
            setReg(ctx, 8, from);
            setReg(ctx, 9, piece);
            call(rdram, ctx, runtime, 0x324118u);
            t2[0] = g.ld64(sp + 0x20u);
            t2[1] = g.ld64(sp + 0x28u);
            std::memcpy(&ctx->r[10], t2, sizeof t2);
        }
        else
        {
            g.st32(record + 0x30u, to);
            g.st32(record + 0x34u, from);
            g.st32(record + 0x38u, piece);
            setReg(ctx, 5, 0x70C434u); // a1 as the game leaves it (the base of the dst fields)
        }
        const uint32_t count = g.ld32(counter) + 1u;
        left -= piece;
        to += piece;
        from += piece;
        g.st32(counter, count);
    } while (left != 0);
    setReg(ctx, 4, g.ld32(gp - 0x6F84u));
    call(rdram, ctx, runtime, 0x321340u);
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
} // namespace fn_002e8e00

// ===== 0x2E9080 InstallStreamHandler (was 002e9080_InstallStreamHandler.cpp) =====
// 0x2E9080 InstallStreamHandler (): 0x323C48(), then with interrupts off when the state at gp-0x726C is 2 (0x326E90): 0x323F00(0x7085C0, 0x80) and
// 0x323F18(1, 0x2E91A0 (PostStreamMessage), 0); interrupts back on (0x326EE0) when they were; returns 1
#include "decomp_d.h"
namespace fn_002e9080 {
PS2X_DECOMP(0x2E9080, InstallStreamHandler, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    uint64_t wasOn = reg64(ctx, 16); // s0 as the caller left it, when the off step is skipped
    jal(rdram, ctx, runtime, 0x323C48u);
    if (g.ld32(gp - 0x726C) == 2)
    {
        jal(rdram, ctx, runtime, 0x326E90u);
        wasOn = reg64(ctx, 2);
    }
    jal(rdram, ctx, runtime, 0x323F00u, {0x7085C0u, 0x80u});
    jal(rdram, ctx, runtime, 0x323F18u, {1u, 0x2E91A0u, 0u});
    if (g.ld32(gp - 0x726C) == 2 && wasOn == 1)
    {
        jal(rdram, ctx, runtime, 0x326EE0u);
        retVoid(ctx);
        return;
    }
    ret(ctx, 1);
}
} // namespace fn_002e9080

// ===== 0x2E9110 ShutdownStreaming (was 002e9110_ShutdownStreaming.cpp) =====
// 0x2E9110 ShutdownStreaming (): clears gp-0x7398, 0x323F90(1), clears gp-0x6F90; when the state at gp-0x726C is 2, 0x321340(sema) and (if still
// 2) 0x321360(sema) with sema = the word at gp-0x6F88; then 0x312048(0x708BC0), 0x321330 on both semaphores (gp-0x6F88,
// gp-0x6F84) and clears gp-0x73A8
#include "decomp_d.h"
namespace fn_002e9110 {
PS2X_DECOMP(0x2E9110, ShutdownStreaming, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    g.st32(gp - 0x7398, 0);
    jal(rdram, ctx, runtime, 0x323F90u, {1u});
    g.st32(gp - 0x6F90, 0);
    const uint32_t state = g.ld32(gp - 0x726C);
    if (state == 2)
    {
        jal(rdram, ctx, runtime, 0x321340u, {g.ld32(gp - 0x6F88)});
        if (g.ld32(gp - 0x726C) == state)
            jal(rdram, ctx, runtime, 0x321360u, {g.ld32(gp - 0x6F88)});
    }
    jal(rdram, ctx, runtime, 0x312048u, {0x708BC0u});
    jal(rdram, ctx, runtime, 0x321330u, {g.ld32(gp - 0x6F88)});
    jal(rdram, ctx, runtime, 0x321330u, {g.ld32(gp - 0x6F84)});
    g.st32(gp - 0x73A8, 0);
    retVoid(ctx);
}
} // namespace fn_002e9110

// ===== 0x2E9190 GetGlobal73A0 (was 002e9190_GetGlobal73A0.cpp) =====
// 0x2E9190 GetGlobal73A0 (): returns the word at gp-0x73A0
#include "decomp_d.h"
namespace fn_002e9190 {
PS2X_DECOMP(0x2E9190, GetGlobal73A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(reg(ctx, 28) - 0x73A0));
}
} // namespace fn_002e9190

// ===== 0x2E91A0 PostStreamMessage (was 002e91a0_PostStreamMessage.cpp) =====
// 0x2E91A0 PostStreamMessage (msg): unless the queue is full (count at gp-0x738C not below the read index at gp-0x7390 + 128; then 0),
// copies the 0x30-byte msg into slot count % 128 of the ring at 0x709400 (memcpy 0x1D7F70, a3 = 0x709400), count += 1, and
// returns 0x321350(the semaphore at gp-0x6F88) (iSignalSema)
#include "decomp_d.h"
namespace fn_002e91a0 {
PS2X_DECOMP(0x2E91A0, PostStreamMessage, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28), msg = arg(ctx, 0);
    const int32_t limit = static_cast<int32_t>(g.ld32(gp - 0x7390)) + 0x80;
    if (!(static_cast<int32_t>(g.ld32(gp - 0x738C)) < limit))
    {
        ret(ctx, 0);
        return;
    }
    const int32_t count = static_cast<int32_t>(g.ld32(gp - 0x738C));
    g.st32(gp - 0x738C, g.ld32(gp - 0x738C) + 1);
    const int32_t slot = count - ((count < 0 ? count + 0x7F : count) >> 7 << 7);
    setReg(ctx, 7, 0x709400u);
    jal(rdram, ctx, runtime, 0x1D7F70u, {static_cast<uint32_t>(slot) * 0x30u + 0x709400u, msg, 0x30u});
    jal(rdram, ctx, runtime, 0x321350u, {g.ld32(gp - 0x6F88)});
    retVoid(ctx);
}
} // namespace fn_002e91a0

// ===== 0x2E9220 PumpStreamQueue (was 002e9220_PumpStreamQueue.cpp) =====
// 0x2E9220 PumpStreamQueue (): while the last step worked (gp-0x6F90, starting at 1): when the stream state (gp-0x726C) is 2, 0x321360(the
// semaphore at gp-0x6F88); then the entry at the read index (gp-0x7390, mod 128; 0x30 bytes each at 0x709400) goes to
// 0x2E8C50, whose result is the new gp-0x6F90, and the index moves on; returns the semaphore's address
#include "decomp_d.h"
namespace fn_002e9220 {
PS2X_DECOMP(0x2E9220, PumpStreamQueue, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x6BB070u - 0x6F90u, 1);
    for (;;)
    {
        if (g.ld32(0x6BB070u - 0x726Cu) == 2)
            jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x6BB070u - 0x6F88u)});
        if (g.ld32(0x6BB070u - 0x6F90u) == 0)
            break;
        const int32_t index = static_cast<int32_t>(g.ld32(0x6BB070u - 0x7390u));
        const int32_t slot = index % 128;
        const uint32_t done = jal(rdram, ctx, runtime, 0x2E8C50u, {static_cast<uint32_t>(slot) * 0x30u + 0x709400u});
        const uint32_t next = g.ld32(0x6BB070u - 0x7390u) + 1;
        g.st32(0x6BB070u - 0x6F90u, done);
        g.st32(0x6BB070u - 0x7390u, next);
        if (reg64(ctx, 2) == 0)
            break;
    }
    ret(ctx, 0x6BB070u - 0x6F88u);
}
} // namespace fn_002e9220

// ===== 0x2E92E0 SetUpCodecClassA (was 002e92e0_SetUpCodecClassA.cpp) =====
// 0x2E92E0 SetUpCodecClassA(codec): sets up a codec class record: its id (0x2E3E48(codec, the 16-byte id at
// 0x6AFDD0, 0)), flags +0x40 = 0x2040 with log2 of the lowest set bit of 0x40 in the top nibble (the game works that
// out with LowestBitIndex 0x2E1120(0x40) and the bit-length table at 0x5C0300, calling it again for every use, as
// an expanded macro does), the handlers +0x28 0x2E9450, +0x30 0x2E96E0, +0x34 0x2E9E58, +0x3C 0x2E9EB0, +0x2C = 0
// and the halfword +0x44 = 0xC. Returns 0xC.
// 0x50-byte frame: ra +0, s3..s0 +0x10..+0x40. Reached only through a pointer.
#include "ps2x_decomp.h"
namespace fn_002e92e0 {
PS2X_DECOMP(0x2E92E0, SetUpCodecClassA, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t codec = reg(ctx, 4);
    Frame f(ctx, 0x50);
    const uint32_t sp = f.at(0);
    uint64_t saved[8]; // s0-s3
    std::memcpy(saved, &ctx->r[16], 8 * sizeof(uint64_t));
    const int slotOf[4] = {0x40, 0x30, 0x20, 0x10}; // s0..s3
    for (int i = 0; i < 4; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);

    setReg(ctx, 5, 0x6AFDD0u);
    setReg(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x2E3E48u);
    const uint32_t flags = 0x2040u;
    g.st32(codec + 0x40u, flags);
    // 1 << LowestBitIndex(0x40), as a halfword (each use calls it again)
    const auto lowBit = [&]() {
        setReg(ctx, 4, 0x40);
        call(rdram, ctx, runtime, 0x2E1120u);
        return (1u << (reg(ctx, 2) & 31u)) & 0xFFFFu;
    };
    constexpr uint32_t kBitLength = 0x5C0300u; // bit length of each byte value
    const auto bitLength = [&](uint32_t x) { return static_cast<int32_t>(static_cast<int8_t>(g.ld8(kBitLength + x))); };
    if (lowBit() != 0)
        lowBit();
    int32_t log2;
    if (lowBit() != 0 && (lowBit() & 0xFF00u) != 0)
        log2 = bitLength(lowBit() == 0 ? 0u : lowBit() >> 8) + 7;
    else
        log2 = bitLength(lowBit() == 0 ? 1u : lowBit()) - 1;
    g.st32(codec + 0x40u, flags | static_cast<uint32_t>(log2) << 28);
    g.st32(codec + 0x28u, 0x2E9450u);
    g.st32(codec + 0x34u, 0x2E9E58u);
    g.st32(codec + 0x2Cu, 0);
    g.st32(codec + 0x30u, 0x2E96E0u);
    g.st32(codec + 0x3Cu, 0x2E9EB0u);
    g.st16(codec + 0x44u, 0xC);
    setReg(ctx, 2, 0xC);
    std::memcpy(&ctx->r[16], saved, 8 * sizeof(uint64_t));
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
} // namespace fn_002e92e0

// ===== 0x2E9450 OpenStreamChannel (was 002e9450_OpenStreamChannel.cpp) =====
// 0x2E9450 OpenStreamChannel(stream, a1, desc): 0x2EB768 (the arguments as they came) first; 0 from it returns 0.
// The first time (gp-0x737C still 0) commands 0x38 and 0x3A fetch the IOP-side ids into gp-0x737C / gp-0x7378 (each
// RwaRPCTransfer 0x2E8E00(0, 0, 0, command, 0, GetThreadId 0x321210(), the address, the buffer 0x70E480 /
// 0x70E540) followed by SleepThread 0x321240). Then 0x2EDC50(stream +0x2C0), the reply area is reset (with s =
// stream +0x40: +0x1F00 / +0x1F04 = 0 and +0xEC0 their doubleword, +0x1F58 = 3, +0x1F60 = 2, +0x1F40 = 9, +0x2004 = 1,
// +0x1008 / +0x1F08 / +0xEC8 / +0x1F50 / +0x1F54 / +0x1F5C / +0x1F44 / +0x1F48 / +0x1F4C and the byte +0x1F64 = 0) and
// its 0x100 bytes at stream +0x1F80 copied to stream +0xF40; s +0xE98 and s +0x2008 = 0x2DC640() - 1 (two calls), s
// +0x1004 = 0 and command 0x32 asks for the channel into s +0x1004 (t2 = stream +0x1044, t3 = stream +0x1F80).
// Without a channel 0 is returned. Otherwise the request at 0x70E480 = {channel, 4, desc +0, +4, +8} goes out
// (0x321B90(0x70E480, 0x70E53F); command 0x3C to gp-0x737C with 0xC0 bytes), command 0x36 fills s +0x1000 (t3 = the
// channel), s +8 = 0, s +4 = 1, s +0 = s +0x1000 + 0x24, s +0x1B4 = s +0x1000 + 0x1BC and 0x321B90(s, s +0x203F).
// Returns stream. 0x60-byte frame: ra +0, s4..s0 +0x10..+0x50. Reached only through a pointer.
#include "mpeg_mmi.h" // lq / sq
namespace fn_002e9450 {
PS2X_DECOMP(0x2E9450, OpenStreamChannel, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4), descReg = reg64(ctx, 6);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x60);
    const uint32_t sp = f.at(0);
    uint64_t saved[10]; // s0-s4
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[5] = {0x50u, 0x40u, 0x30u, 0x20u, 0x10u};
    for (int i = 0; i < 5; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp, reg64(ctx, 31));
    const uint32_t st = static_cast<uint32_t>(stream), s = st + 0x40u, desc = static_cast<uint32_t>(descReg);
    setReg64(ctx, 18, stream);
    setReg(ctx, 17, s);
    setReg64(ctx, 19, descReg);
    const auto finish = [&](uint64_t result) {
        setReg64(ctx, 2, result);
        for (int i = 0; i < 5; ++i)
        {
            saved[2 * i] = g.ld64(sp + slotOf[i]);
            saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
        }
        std::memcpy(&ctx->r[16], saved, sizeof saved);
        setReg64(ctx, 31, g.ld64(sp));
        retVoid(ctx);
    };
    call(rdram, ctx, runtime, 0x2EB768u);
    const uint32_t ids = g.ld32(gp - 0x737Cu);
    if (reg64(ctx, 2) == 0)
        return finish(0);
    // RwaRPCTransfer with this thread's id in t1
    const auto request = [&](uint32_t a0, uint32_t a1, uint32_t a2, uint32_t command, uint32_t t2, uint32_t t3) {
        call(rdram, ctx, runtime, 0x321210u);
        const uint64_t id = reg64(ctx, 2);
        setReg(ctx, 4, a0);
        setReg(ctx, 5, a1);
        setReg(ctx, 6, a2);
        setReg(ctx, 7, command);
        setReg(ctx, 8, 0);
        setReg64(ctx, 9, id);
        setReg(ctx, 10, t2);
        setReg(ctx, 11, t3);
        call(rdram, ctx, runtime, 0x2E8E00u);
        call(rdram, ctx, runtime, 0x321240u);
    };
    setReg(ctx, 4, st + 0x2C0u);
    if (ids == 0)
    {
        request(0, 0, 0, 0x38u, gp - 0x737Cu, 0x70E480u);
        request(0, 0, 0, 0x3Au, gp - 0x7378u, 0x70E540u);
    }
    setReg(ctx, 4, st + 0x2C0u);
    setReg(ctx, 20, st + 0x1044u);
    call(rdram, ctx, runtime, 0x2EDC50u);
    g.st32(s + 0x1F00u, 0);
    g.st32(s + 0x1F04u, 0);
    const uint64_t pair = g.ld64(s + 0x1F00u);
    g.st32(s + 0x1F58u, 3);
    g.st64(s + 0xEC0u, pair);
    g.st32(s + 0x1F60u, 2);
    setReg(ctx, 16, st + 0x1F80u);
    g.st32(s + 0x1F40u, 9);
    g.st32(s + 0x2004u, 1);
    for (uint32_t off : {0x1008u, 0x1F08u, 0xEC8u, 0x1F50u, 0x1F54u, 0x1F5Cu, 0x1F44u, 0x1F48u, 0x1F4Cu})
        g.st32(s + off, 0);
    g.st8(s + 0x1F64u, 0);
    mpeg_mmi::Quad q0, q1;
    for (uint32_t from = st + 0x1F80u, to = st + 0xF40u; from != st + 0x2080u; from += 0x20u, to += 0x20u)
    {
        q0 = mpeg_mmi::lq(g, from);
        q1 = mpeg_mmi::lq(g, from + 0x10u);
        mpeg_mmi::sq(g, to, q0);
        mpeg_mmi::sq(g, to + 0x10u, q1);
    }
    std::memcpy(&ctx->r[4], q0.b, 16);
    std::memcpy(&ctx->r[5], q1.b, 16);
    setReg(ctx, 6, 9);
    setReg(ctx, 7, st + 0x2080u);
    call(rdram, ctx, runtime, 0x2DC640u);
    g.st32(s + 0xE98u, reg(ctx, 2) - 1u);
    call(rdram, ctx, runtime, 0x2DC640u);
    g.st32(s + 0x1004u, 0);
    g.st32(s + 0x2008u, reg(ctx, 2) - 1u);
    request(0, 0, 0, 0x32u, st + 0x1044u, st + 0x1F80u);
    const uint32_t channel = g.ld32(s + 0x1004u);
    if (channel == 0)
        return finish(0);
    const uint32_t req = 0x70E480u;
    setReg(ctx, 16, req);
    g.st32(req, channel);
    g.st32(req + 4u, 4);
    g.st32(req + 8u, g.ld32(desc));
    g.st32(req + 0xCu, g.ld32(desc + 4u));
    g.st32(req + 0x10u, g.ld32(desc + 8u));
    setReg(ctx, 4, req);
    setReg(ctx, 5, req + 0xBFu);
    call(rdram, ctx, runtime, 0x321B90u);
    call(rdram, ctx, runtime, 0x321210u);
    {
        const uint64_t id = reg64(ctx, 2);
        setReg(ctx, 4, g.ld32(gp - 0x737Cu));
        setReg(ctx, 5, req);
        setReg(ctx, 6, 0xC0u);
        setReg(ctx, 7, 0x3Cu);
        setReg(ctx, 8, 0);
        setReg64(ctx, 9, id);
        setReg(ctx, 10, 0);
        setReg(ctx, 11, 0);
        call(rdram, ctx, runtime, 0x2E8E00u);
        call(rdram, ctx, runtime, 0x321240u);
    }
    call(rdram, ctx, runtime, 0x321210u);
    {
        const uint64_t id = reg64(ctx, 2);
        setReg(ctx, 4, 0);
        setReg(ctx, 5, 0);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, 0x36u);
        setReg(ctx, 8, 0);
        setReg64(ctx, 9, id);
        setReg(ctx, 10, s + 0x1000u);
        setReg(ctx, 11, g.ld32(s + 0x1004u));
        call(rdram, ctx, runtime, 0x2E8E00u);
        call(rdram, ctx, runtime, 0x321240u);
    }
    const uint32_t top = g.ld32(s + 0x1000u);
    g.st32(s + 8u, 0);
    g.st32(s + 4u, 1);
    g.st32(s, top + 0x24u);
    g.st32(s + 0x1B4u, top + 0x1BCu);
    setReg(ctx, 4, s);
    setReg(ctx, 5, s + 0x203Fu);
    setReg(ctx, 6, top + 0x1BCu);
    call(rdram, ctx, runtime, 0x321B90u);
    finish(stream);
}
} // namespace fn_002e9450

// ===== 0x2E96E0 TakeStreamReply (was 002e96e0_TakeStreamReply.cpp) =====
// 0x2E96E0 TakeStreamReply(stream): only when the reply's counter (stream +0x2048, read uncached) equals the one at
// stream +0xED8 (all offsets from stream; the reply area +0x1F40.. is read through the uncached mirror):
//   +0xF00 = the 8 bytes at +0x1F40 and +0xF08 = +0x1F48; the 0x100 reply bytes at +0x1F80 go to +0xF40;
//   when +0x1004 is 2 the 0xC00 bytes at +0x1318 go to +0x2D8 (doublewords) and +0x1048 = 0;
//   +0xED8 = 0x2DC640(), and when +0x2C0 has bit 2 set +0x1048 = it without that bit;
//   the 0xEC0 bytes at +0x40 are copied to +0x1080, +0x1300 gets +0x1048 or'ed in, 0x321B90(+0x1080, +0x1F3F) runs
//   and a 4-word request {+0x1080, +0x1040, 0xEC0, 0} on the frame goes to 0x3216E0(request, 1);
//   +0x2C0 = 0.
// Returns stream. 0x70-byte frame: the request +0, ra +0x10, s4..s0 +0x20..+0x60. Reached only through a pointer.
#include "mpeg_mmi.h" // lq / sq
namespace fn_002e96e0 {
PS2X_DECOMP(0x2E96E0, TakeStreamReply, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    Frame f(ctx, 0x70);
    const uint32_t sp = f.at(0);
    uint64_t saved[10]; // s0-s4
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[5] = {0x60u, 0x50u, 0x40u, 0x30u, 0x20u};
    for (int i = 0; i < 5; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x10u, reg64(ctx, 31));
    const uint32_t s = static_cast<uint32_t>(stream), base = s + 0x40u, uncached = 0x20000000u;
    const uint32_t reply = (s + 0x1F80u) | uncached;
    setReg64(ctx, 17, stream);
    setReg(ctx, 16, base);
    const auto copyQuads = [&](uint32_t from, uint32_t to, uint32_t end) {
        do
        {
            const mpeg_mmi::Quad q0 = mpeg_mmi::lq(g, from), q1 = mpeg_mmi::lq(g, from + 0x10u);
            mpeg_mmi::sq(g, to, q0);
            mpeg_mmi::sq(g, to + 0x10u, q1);
            from += 0x20u;
            to += 0x20u;
        } while (from != end);
    };
    if (g.ld32(reply + 0xC8u) == g.ld32(base + 0xE98u))
    {
        const uint32_t head = (s + 0x1F40u) | uncached, copy = s + 0x1080u;
        setReg(ctx, 18, copy);
        setReg(ctx, 19, s + 0xF00u);
        setReg(ctx, 20, s + 0x1F3Fu);
        g.st64(base + 0xEC0u, g.ld64(head));
        g.st32(base + 0xEC8u, g.ld32(head + 8u));
        copyQuads(reply, s + 0xF40u, reply + 0x100u);
        if (g.ld32(base + 0xFC4u) == 2u)
        {
            uint32_t from = base + 0x12D8u, to = base + 0x298u;
            uint64_t d[4];
            do
            {
                for (int i = 0; i < 4; ++i)
                    d[i] = g.ld64(from + i * 8u);
                for (int i = 0; i < 4; ++i)
                    g.st64(to + i * 8u, d[i]);
                from += 0x20u;
                to += 0x20u;
            } while (from != base + 0x1ED8u);
            setReg(ctx, 4, from);
            setReg64(ctx, 5, d[0]);
            setReg64(ctx, 6, d[1]);
            setReg64(ctx, 7, d[2]);
            setReg64(ctx, 8, d[3]);
            g.st32(base + 0x1008u, 0);
        }
        else
        {
            setReg(ctx, 4, reply + 0x100u);
            setReg(ctx, 5, s + 0x1040u);
            setReg(ctx, 6, reply + 0x100u);
        }
        call(rdram, ctx, runtime, 0x2DC640u);
        const uint32_t flags = g.ld32(base + 0x280u);
        g.st32(base + 0xE98u, reg(ctx, 2));
        if ((flags & 4u) != 0)
            g.st32(base + 0x1008u, flags & ~4u);
        copyQuads(base, copy, s + 0xF00u);
        g.st32(base + 0x12C0u, g.ld32(base + 0x12C0u) | g.ld32(base + 0x1008u));
        setReg(ctx, 4, copy);
        setReg(ctx, 5, s + 0x1F3Fu);
        call(rdram, ctx, runtime, 0x321B90u);
        g.st32(sp, copy);
        g.st32(sp + 8u, 0xEC0u);
        g.st32(sp + 4u, g.ld32(base + 0x1000u));
        g.st32(sp + 0xCu, 0);
        setReg64(ctx, 4, reg64(ctx, 29));
        setReg(ctx, 5, 1);
        call(rdram, ctx, runtime, 0x3216E0u);
        g.st32(base + 0x280u, 0);
    }
    setReg64(ctx, 2, stream);
    for (int i = 0; i < 5; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp + 0x10u));
    retVoid(ctx);
}
} // namespace fn_002e96e0

// ===== 0x2E9868 ApplyConfig2E9868 (was 002e9868_ApplyConfig2E9868.cpp) =====
// 0x2E9868 ApplyConfig2E9868 (obj, cfg): copies a config into obj +0x40's block: +0x1B8 cfg +4, and from the record cfg +0: +0x1C0 its kind +4,
// +0x1C8 its mode +0xC and +0x1C4 its rate +8 (as is, or for mode 1 packed from the float: 0x308DD8 splits it into a
// mantissa and an exponent word; then (int(exponent bits) << 10) | int(mantissa * 1024) through 0x1F8088). Kind 1:
// 0x3129C8 (strcpy) of the record's +0 into +0x1CC and +0x1BC points there (+0x1040 + 0x1CC); kind 2: 16 bytes from
// +0 to obj +0x28C, +0x1BC = +0x1040 + 0x24C; kind 3: +0x1BC = the record's +0. Then 0x2EDCC0(obj + 0x2C0, cfg) and
// obj +0x2CC = +0x1040 + 0x1B4, which it returns
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002e9868 {
PS2X_DECOMP(0x2E9868, ApplyConfig2E9868, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cfg = arg(ctx, 1);
    const uint32_t s = obj + 0x40;
    float *const f = ctx->f;
    const Frame frame(ctx, 0x70);
    uint32_t rec = g.ld32(cfg);
    if (g.ld32(rec + 0xC) == 1)
    {
        f[12] = g.ldf(rec + 8);
        jal(rdram, ctx, runtime, 0x308DD8u, {frame.at(0)});
        const float mantissa = f[0];
        f[12] = g.ldf(frame.at(0));
        const uint32_t high = jal(rdram, ctx, runtime, 0x1F8088u) << 10;
        f[12] = mul_s(mantissa, 1024.0f);
        g.st32(s + 0x1C4, high | jal(rdram, ctx, runtime, 0x1F8088u));
    }
    else
        g.st32(s + 0x1C4, g.ld32(rec + 8));
    g.st32(s + 0x1B8, g.ld32(cfg + 4));
    g.st32(s + 0x1C0, g.ld32(g.ld32(cfg) + 4));
    g.st32(s + 0x1C8, g.ld32(g.ld32(cfg) + 0xC));
    rec = g.ld32(cfg);
    const uint32_t kind = g.ld32(rec + 4);
    if (kind == 1)
    {
        jal(rdram, ctx, runtime, 0x3129C8u, {s + 0x1CC, g.ld32(rec)});
        g.st32(s + 0x1BC, g.ld32(obj + 0x1040) + 0x1CC);
    }
    else if (kind == 2)
    {
        const uint32_t from = g.ld32(rec);
        for (uint32_t k = 0; k < 16; ++k)
            g.st8(obj + 0x28C + k, g.ld8(from + k));
        g.st32(s + 0x1BC, g.ld32(obj + 0x1040) + 0x24C);
    }
    else if (kind == 3)
        g.st32(s + 0x1BC, g.ld32(rec));
    jal(rdram, ctx, runtime, 0x2EDCC0u, {obj + 0x2C0, cfg});
    const uint32_t v = g.ld32(obj + 0x1040) + 0x1B4;
    g.st32(obj + 0x2CC, v);
    ret(ctx, v);
}
} // namespace fn_002e9868

// ===== 0x2E99D0 QueryConfig2E99D0 (was 002e99d0_QueryConfig2E99D0.cpp) =====
// 0x2E99D0 QueryConfig2E99D0 (obj, cfg): asks the other processor about a config. Builds the request at 0x70E480 (+0 obj +0x1044, +4 = 2, +0x88
// the kind cfg +4; +8 the name / 16 bytes / pointer for kinds 1 / 2 / 3, like ApplyConfig2E9868), flushes it (0x321B90),
// sends 0xC0 bytes through 0x2E8E00(gp-0x737C word, request, 0xC0, 0x3C, 0, 0x321210's answer, 0, 0) with 0x321210 /
// 0x321240 around it, and reads the answer back uncached (0x2070E480). Answer +0x88 = 0: cfg +0x10, +4, +0xC cleared.
// Else cfg +0x10 = +0x8C, cfg +8 = +0x90, or for mode 1 (cfg +0xC) the float +0x90 / +0x94 (both unsigned)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002e99d0 {
PS2X_DECOMP(0x2E99D0, QueryConfig2E99D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cfg = arg(ctx, 1);
    const uint32_t request = 0x70E480u, answer = request | 0x20000000u; // the answer is read through the uncached mirror
    float *const f = ctx->f;
    g.st32(request + 0, g.ld32(obj + 0x1044));
    g.st32(request + 4, 2);
    g.st32(request + 0x88, g.ld32(cfg + 4));
    const uint32_t kind = g.ld32(cfg + 4);
    if (kind == 2)
    {
        const uint32_t from = g.ld32(cfg);
        for (uint32_t k = 0; k < 16; ++k)
            g.st8(request + 8 + k, g.ld8(from + k));
    }
    else if (kind == 1)
        jal(rdram, ctx, runtime, 0x3129C8u, {request + 8, g.ld32(cfg)});
    else if (kind == 3)
        g.st32(request + 8, g.ld32(cfg));
    jal(rdram, ctx, runtime, 0x321B90u, {request, request + 0xBF});
    const uint32_t state = jal(rdram, ctx, runtime, 0x321210u);
    jal(rdram, ctx, runtime, 0x2E8E00u, {g.ld32(reg(ctx, 28) - 0x737C), request, 0xC0, 0x3C, 0, state, 0, 0});
    jal(rdram, ctx, runtime, 0x321240u);
    if (g.ld32(answer + 0x88) == 0)
    {
        g.st32(cfg + 0x10, 0);
        g.st32(cfg + 4, 0);
        g.st32(cfg + 0xC, 0);
        retVoid(ctx); // 0x321240's v0
        return;
    }
    g.st32(cfg + 0x10, g.ld32(answer + 0x8C));
    const uint32_t mode = g.ld32(cfg + 0xC);
    uint32_t num = g.ld32(answer + 0x90);
    g.st32(cfg + 8, num);
    if (mode != 1)
    {
        ret(ctx, num);
        return;
    }
    // unsigned to float the way the compiler does it: halve (keeping the low bit) when the top bit is set, then double
    auto toFloat = [](uint32_t &v) {
        if (static_cast<int32_t>(v) >= 0)
            return cvtsw(static_cast<int32_t>(v));
        v = (v & 1) | (v >> 1);
        const float half = cvtsw(static_cast<int32_t>(v));
        return add_s(half, half);
    };
    f[1] = toFloat(num);
    uint32_t den = g.ld32(answer + 0x94);
    f[0] = toFloat(den);
    f[0] = div_s(f[1], f[0]);
    g.stf(cfg + 8, f[0]);
    ret(ctx, den); // v0 is the (maybe halved) denominator word
}
} // namespace fn_002e99d0

// ===== 0x2E9B80 Send70E400 (was 002e9b80_Send70E400.cpp) =====
// 0x2E9B80 Send70E400 (a, b, c, d, e): returns 0x2D9FD0(0x70E400, a, c, b, d, e) (t0 = d, t1 = e; t2 = d as the game leaves it)
// for the static object at 0x70E400
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002e9b80 {
PS2X_DECOMP(0x2E9B80, Send70E400, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2), d = arg(ctx, 3), e = reg(ctx, 8);
    setReg(ctx, 10, d);
    setReg(ctx, 9, e);
    setReg(ctx, 8, d);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2D9FD0u, {0x70E400u, a, c, b})), retVoid(ctx));
}
} // namespace fn_002e9b80

// ===== 0x2E9BB8 CreateStreamSoundType (was 002e9bb8_CreateStreamSoundType.cpp) =====
// 0x2E9BB8 CreateStreamSoundType (): t = 0x2E3E90(0, 0x6AFE00, 0); s = 0x2E3C58(t, 0xC, 0x70E400, 0x70E460, t0 = gp-0x6F80, t1 = 0x3080E) (0
// gives 0); 0x2E92E0(s); 0x2E39A0(s, 0x685A50, 6, 0x685AE0, t0 = 9) must work, else 0x2E37C0(s) and 0; returns s
#include "decomp_d.h"
namespace fn_002e9bb8 {
PS2X_DECOMP(0x2E9BB8, CreateStreamSoundType, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    jal(rdram, ctx, runtime, 0x2E3E90u, {0u, 0x6AFE00u, 0u});
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, 0xC);
    setReg(ctx, 6, 0x70E400u);
    setReg(ctx, 7, 0x70E460u);
    setReg(ctx, 8, 0x6BB070u - 0x6F80u);
    setReg(ctx, 9, 0x3080Eu);
    jal(rdram, ctx, runtime, 0x2E3C58u);
    const uint64_t s = reg64(ctx, 2);
    if (s == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 4, s);
    jal(rdram, ctx, runtime, 0x2E92E0u);
    setReg64(ctx, 4, s);
    setReg(ctx, 5, 0x685A50u);
    setReg(ctx, 6, 6);
    setReg(ctx, 7, 0x685AE0u);
    setReg(ctx, 8, 9);
    jal(rdram, ctx, runtime, 0x2E39A0u);
    if (reg64(ctx, 2) != 0)
    {
        setReg64(ctx, 2, s);
        retVoid(ctx);
        return;
    }
    setReg64(ctx, 4, s);
    jal(rdram, ctx, runtime, 0x2E37C0u);
    ret(ctx, 0);
}
} // namespace fn_002e9bb8

// ===== 0x2E9C60 Call2EDCD8At2C0 (was 002e9c60_Call2EDCD8At2C0.cpp) =====
// 0x2E9C60 Call2EDCD8At2C0 (obj): returns 0x2EDCD8(obj + 0x2C0)
#include "decomp_d.h"
namespace fn_002e9c60 {
PS2X_DECOMP(0x2E9C60, Call2EDCD8At2C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    jal(rdram, ctx, runtime, 0x2EDCD8u, {arg(ctx, 0) + 0x2C0});
    retVoid(ctx);
}
} // namespace fn_002e9c60

// ===== 0x2E9C80 SetStreamInfo2E9C80 (was 002e9c80_SetStreamInfo2E9C80.cpp) =====
// 0x2E9C80 SetStreamInfo2E9C80 (obj, src): no src: returns 0x2EDC80(obj + 0x2C0, 0). Else copies src's +4 +0x14 +0x18 +0x1C +0x20 into
// obj + 0x40 + the same, src->+0 into obj + 0x64 when src->+4 == 1 (strcpy), src->+0xC's 16 bytes into obj + 0x1E4
// (the +0xC pointer then = obj->+0x1040 + 0x1A4, or 0), src->+0x10's string into obj + 0x164 (pointer = obj->+0x1040
// + 0x124, or 0), then 0x2EDC80(obj + 0x2C0, src) and obj->+0x2C8 = obj->+0x1040, which it returns
#include "decomp_d.h"
namespace fn_002e9c80 {
PS2X_DECOMP(0x2E9C80, SetStreamInfo2E9C80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), src = arg(ctx, 1);
    if (src == 0)
    {
        jal(rdram, ctx, runtime, 0x2EDC80u, {obj + 0x2C0, 0u});
        retVoid(ctx);
        return;
    }
    const uint32_t d = obj + 0x40;
    g.st32(d + 4, g.ld32(src + 4));
    for (uint32_t o : {0x14u, 0x18u, 0x1Cu, 0x20u})
        g.st32(d + o, g.ld32(src + o));
    if (g.ld32(src + 4) == 1)
        jal(rdram, ctx, runtime, 0x3129C8u, {obj + 0x64, g.ld32(src)});
    if (const uint32_t id = g.ld32(src + 0xC))
    {
        const uint64_t lo = g.ldu64(id), hi = g.ldu64(id + 8);
        g.stu64(obj + 0x1E4, lo);
        g.stu64(obj + 0x1EC, hi);
        g.st32(d + 0xC, g.ld32(obj + 0x1040) + 0x1A4);
    }
    else
        g.st32(d + 0xC, 0);
    if (const uint32_t name = g.ld32(src + 0x10))
    {
        jal(rdram, ctx, runtime, 0x3129C8u, {d + 0x124, name});
        g.st32(d + 0x10, g.ld32(obj + 0x1040) + 0x124);
    }
    else
        g.st32(d + 0x10, 0);
    jal(rdram, ctx, runtime, 0x2EDC80u, {obj + 0x2C0, src});
    const uint32_t r = g.ld32(obj + 0x1040);
    g.st32(obj + 0x2C8, r);
    ret(ctx, r);
}
} // namespace fn_002e9c80

// ===== 0x2E9D80 Call2EDCF0At2C0 (was 002e9d80_Call2EDCF0At2C0.cpp) =====
// 0x2E9D80 Call2EDCF0At2C0 (obj): returns 0x2EDCF0(obj + 0x2C0)
#include "decomp_d.h"
namespace fn_002e9d80 {
PS2X_DECOMP(0x2E9D80, Call2EDCF0At2C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    jal(rdram, ctx, runtime, 0x2EDCF0u, {arg(ctx, 0) + 0x2C0});
    retVoid(ctx);
}
} // namespace fn_002e9d80

// ===== 0x2E9DA0 StreamState2E9DA0 (was 002e9da0_StreamState2E9DA0.cpp) =====
// 0x2E9DA0 StreamState2E9DA0 (obj): 2 when bit 4 of the word at obj + 0x1300 (read uncached, | 0x20000000) is set, else
// obj->+0xF40
#include "decomp_d.h"
namespace fn_002e9da0 {
PS2X_DECOMP(0x2E9DA0, StreamState2E9DA0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if ((g.ld32(((obj + 0x1080) | 0x20000000u) + 0x280) & 4u) != 0)
    {
        ret(ctx, 2);
        return;
    }
    ret(ctx, g.ld32(obj + 0xF40));
}
} // namespace fn_002e9da0

// ===== 0x2E9DD0 GetFieldF44_2E9DD0 (was 002e9dd0_GetFieldF44_2E9DD0.cpp) =====
// 0x2E9DD0 GetFieldF44_2E9DD0(obj): the word at +0xF44 of the object.
#include "ps2x_decomp.h"
namespace fn_002e9dd0 {
PS2X_DECOMP(0x2E9DD0, GetFieldF44_2E9DD0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0xF44));
}
} // namespace fn_002e9dd0

// ===== 0x2E9DD8 SetFixedVector (was 002e9dd8_SetFixedVector.cpp) =====
// 0x2E9DD8 SetFixedVector (obj, v): unless obj->+0xF40 is 9 (then returns 9): r = 0x1F8088(f12 = v.w * 2^24), then
// 0x2EDD38(obj + 0x2C0, obj + 0xF00, v.x, v.y, t0 = v.z, f12 = the bits of r & 0x1FFFFFF)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002e9dd8 {
PS2X_DECOMP(0x2E9DD8, SetFixedVector, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 1);
    if (g.ld32(obj + 0xF40) == 9)
    {
        ret(ctx, 9);
        return;
    }
    ctx->f[0] = g.ldf(v + 0xC);
    ctx->f[12] = mul_s(ctx->f[0], fbits(0x4B800000u));
    const uint32_t r = jal(rdram, ctx, runtime, 0x1F8088u);
    setReg(ctx, 8, g.ld32(v + 8));
    ctx->f[12] = fbits(r & 0x1FFFFFFu);
    jal(rdram, ctx, runtime, 0x2EDD38u, {obj + 0x2C0, obj + 0xF00, g.ld32(v), g.ld32(v + 4)});
    retVoid(ctx);
}
} // namespace fn_002e9dd8

// ===== 0x2E9E58 RequestAndSleep (was 002e9e58_RequestAndSleep.cpp) =====
// 0x2E9E58 RequestAndSleep(record): queues command 0x34 for the IOP side with this thread's id (GetThreadId
// 0x321210) and the record's +0x1040 / its word +0x1044 (RwaRPCTransfer 0x2E8E00(0, 0, 0, 0x34, 0, id, record +
// 0x1040, the word)), then sleeps (SleepThread 0x321240) and returns what that returns.
// 0x20-byte frame: ra +0, s0 +0x10. Reached only through a pointer; its funcs2 entry 0x2E9E50 starts with two dead
// instructions of the function before.
#include "ps2x_decomp.h"
namespace fn_002e9e58 {
PS2X_DECOMP(0x2E9E58, RequestAndSleep, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t record = reg64(ctx, 4);
    const uint32_t r = static_cast<uint32_t>(record);
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    g.st64(sp + 0x10u, s0[0]);
    g.st64(sp + 0x18u, s0[1]);
    g.st64(sp, reg64(ctx, 31));
    setReg64(ctx, 16, record);
    call(rdram, ctx, runtime, 0x321210u);
    setReg(ctx, 3, r + 0x40u);
    setReg(ctx, 10, r + 0x1040u);
    setReg(ctx, 11, g.ld32(r + 0x1044u));
    setReg64(ctx, 9, reg64(ctx, 2));
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, 0x34u);
    setReg(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x2E8E00u);
    call(rdram, ctx, runtime, 0x321240u);
    s0[0] = g.ld64(sp + 0x10u);
    s0[1] = g.ld64(sp + 0x18u);
    std::memcpy(&ctx->r[16], s0, sizeof s0);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_002e9e58

// ===== 0x2E9EB0 ClearTriple (was 002e9eb0_ClearTriple.cpp) =====
// 0x2E9EB0 ClearTriple (obj, t): t = {0, 0, 0} (+8, +0, +4 order); returns obj
#include "decomp_d.h"
namespace fn_002e9eb0 {
PS2X_DECOMP(0x2E9EB0, ClearTriple, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = arg(ctx, 1);
    g.st32(t + 8, 0);
    g.st32(t + 0, 0);
    g.st32(t + 4, 0);
    ret(ctx, arg(ctx, 0));
}
} // namespace fn_002e9eb0

// ===== 0x2E9EC8 Apply2E9868ReturnSelf (was 002e9ec8_Apply2E9868ReturnSelf.cpp) =====
// 0x2E9EC8 Apply2E9868ReturnSelf (obj, unused, value): calls 0x2E9868(obj, value, value); returns obj
#include "decomp_d.h"
namespace fn_002e9ec8 {
PS2X_DECOMP(0x2E9EC8, Apply2E9868ReturnSelf, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2E9868u, {obj, arg(ctx, 2)});
    ret(ctx, obj);
}
} // namespace fn_002e9ec8

// ===== 0x2E9EF8 GetStreamProgress (was 002e9ef8_GetStreamProgress.cpp) =====
// 0x2E9EF8 GetStreamProgress (dev, unused, info): info->+8 = the played count dev->+0xF5C, or with mode 1 (info->+0xC) that over the total
// +0xF4C as a float (0 when there is no total); info->+0 = dev->+0xF54, or the buffer dev + 0xF64 / + 0xFE4 for kind 1 / 2
// (info->+4); returns dev
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002e9ef8 {
PS2X_DECOMP(0x2E9EF8, GetStreamProgress, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dev = arg(ctx, 0), info = arg(ctx, 2);
    const uint32_t played = g.ld32(dev + 0xF5C);
    const uint32_t mode = g.ld32(info + 0xC);
    g.st32(info + 8, played);
    if (mode == 1)
    {
        const uint32_t total = g.ld32(dev + 0xF4C);
        if (total == 0)
            g.st32(info + 8, 0);
        else
        {
            float p, t;
            if (static_cast<int32_t>(played) >= 0)
                p = cvtsw(static_cast<int32_t>(played));
            else
            {
                const float half = cvtsw(static_cast<int32_t>((played >> 1) | (played & 1u)));
                p = add_s(half, half);
            }
            if (static_cast<int32_t>(total) >= 0)
                t = cvtsw(static_cast<int32_t>(total));
            else
            {
                const float half = cvtsw(static_cast<int32_t>((total >> 1) | (total & 1u)));
                t = add_s(half, half);
            }
            ctx->f[0] = div_s(p, t);
            g.stf(info + 8, ctx->f[0]);
        }
    }
    const uint32_t pos = g.ld32(dev + 0xF54);
    const uint32_t kind = g.ld32(info + 4);
    g.st32(info, pos);
    if (kind == 1)
        g.st32(info, dev + 0xF64);
    else if (kind == 2)
        g.st32(info, dev + 0xFE4);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_002e9ef8

// ===== 0x2E9FB0 ApplyMember2C0_2EDCD8 (was 002e9fb0_ApplyMember2C0_2EDCD8.cpp) =====
// 0x2E9FB0 ApplyMember2C0_2EDCD8 (obj, unused, &in): calls 0x2EDCD8(&obj->+0x2C0, *in); returns obj
#include "decomp_d.h"
namespace fn_002e9fb0 {
PS2X_DECOMP(0x2E9FB0, ApplyMember2C0_2EDCD8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2EDCD8u, {obj + 0x2C0, g.ld32(arg(ctx, 2))});
    ret(ctx, obj);
}
} // namespace fn_002e9fb0

// ===== 0x2E9FE0 SetupStreamDevice (was 002e9fe0_SetupStreamDevice.cpp) =====
// 0x2E9FE0 SetupStreamDevice (dev, unused, desc): with a description, copies its mode (+4) and four settings (+0x14..+0x20) into dev->+0x40..,
// the file name (+0) to dev + 0x64 for mode 1, its 16-byte key (+0xC) to dev + 0x1E4 and the second name (+0x10) to dev + 0x164
// (their IOP-side addresses dev->+0x1040 + 0x1A4 / + 0x124 are kept, or 0 when absent), then 0x2EDC80(dev + 0x2C0, desc) and
// +0x2C8 = dev->+0x1040; without one just 0x2EDC80(dev + 0x2C0, 0); returns dev
#include "decomp_d.h"
namespace fn_002e9fe0 {
PS2X_DECOMP(0x2E9FE0, SetupStreamDevice, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t dev64 = reg64(ctx, 4), desc64 = reg64(ctx, 6);
    const uint32_t dev = static_cast<uint32_t>(dev64), desc = static_cast<uint32_t>(desc64), s = dev + 0x40;
    if (desc64 == 0)
    {
        jal(rdram, ctx, runtime, 0x2EDC80u, {dev + 0x2C0, 0u});
        setReg64(ctx, 2, dev64);
        retVoid(ctx);
        return;
    }
    g.st32(s + 4, g.ld32(desc + 4));
    g.st32(s + 0x14, g.ld32(desc + 0x14));
    g.st32(s + 0x18, g.ld32(desc + 0x18));
    g.st32(s + 0x1C, g.ld32(desc + 0x1C));
    g.st32(s + 0x20, g.ld32(desc + 0x20));
    if (g.ld32(desc + 4) == 1)
        jal(rdram, ctx, runtime, 0x3129C8u, {dev + 0x64, g.ld32(desc)});
    const uint32_t key = g.ld32(desc + 0xC);
    if (key == 0)
        g.st32(s + 0xC, 0);
    else
    {
        const uint64_t k0 = g.ldu64(key), k1 = g.ldu64(key + 8);
        g.stu64(dev + 0x1E4, k0);
        g.stu64(dev + 0x1EC, k1);
        g.st32(s + 0xC, g.ld32(dev + 0x1040) + 0x1A4);
    }
    const uint32_t name2 = g.ld32(desc + 0x10);
    if (name2 == 0)
        g.st32(s + 0x10, 0);
    else
    {
        jal(rdram, ctx, runtime, 0x3129C8u, {s + 0x124, name2});
        g.st32(s + 0x10, g.ld32(dev + 0x1040) + 0x124);
    }
    setReg(ctx, 4, dev + 0x2C0);
    setReg64(ctx, 5, desc64);
    jal(rdram, ctx, runtime, 0x2EDC80u);
    g.st32(dev + 0x2C8, g.ld32(dev + 0x1040));
    setReg64(ctx, 2, dev64);
    retVoid(ctx);
}
} // namespace fn_002e9fe0

// ===== 0x2EA0E8 ApplyMember2C0_2EDCF0 (was 002ea0e8_ApplyMember2C0_2EDCF0.cpp) =====
// 0x2EA0E8 ApplyMember2C0_2EDCF0 (obj, unused, &in): calls 0x2EDCF0(&obj->+0x2C0, *in); returns obj
#include "decomp_d.h"
namespace fn_002ea0e8 {
PS2X_DECOMP(0x2EA0E8, ApplyMember2C0_2EDCF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2EDCF0u, {obj + 0x2C0, g.ld32(arg(ctx, 2))});
    ret(ctx, obj);
}
} // namespace fn_002ea0e8

// ===== 0x2EA118 GetStateF40 (was 002ea118_GetStateF40.cpp) =====
// 0x2EA118 GetStateF40 (obj, unused, &out): *out = 2 when bit 2 of obj->+0x1300 (read through the uncached mirror 0x20000000) is
// set, else obj->+0xF40; returns obj
#include "decomp_d.h"
namespace fn_002ea118 {
PS2X_DECOMP(0x2EA118, GetStateF40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t status = g.ld32(((obj + 0x1080) | 0x20000000u) + 0x280);
    const uint32_t value = (status & 4) ? 2u : g.ld32(obj + 0xF40);
    g.st32(arg(ctx, 2), value);
    ret(ctx, obj);
}
} // namespace fn_002ea118

// ===== 0x2EA150 GetPropF44_2EA150 (was 002ea150_GetPropF44_2EA150.cpp) =====
// 0x2EA150 GetPropF44_2EA150 (obj, unused, &out): *out = obj->+0xF44; returns obj
#include "decomp_d.h"
namespace fn_002ea150 {
PS2X_DECOMP(0x2EA150, GetPropF44_2EA150, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(arg(ctx, 2), g.ld32(obj + 0xF44));
    ret(ctx, obj);
}
} // namespace fn_002ea150

// ===== 0x2EA160 GetPropF48_2EA160 (was 002ea160_GetPropF48_2EA160.cpp) =====
// 0x2EA160 GetPropF48_2EA160 (obj, unused, &out): *out = obj->+0xF48; returns obj
#include "decomp_d.h"
namespace fn_002ea160 {
PS2X_DECOMP(0x2EA160, GetPropF48_2EA160, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(arg(ctx, 2), g.ld32(obj + 0xF48));
    ret(ctx, obj);
}
} // namespace fn_002ea160

// ===== 0x2EA170 SetFixedVectorFrom (was 002ea170_SetFixedVectorFrom.cpp) =====
// 0x2EA170 SetFixedVectorFrom (obj, unused, v): as SetFixedVector (0x2E9DD8) with v in a2, returning obj in both cases
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002ea170 {
PS2X_DECOMP(0x2EA170, SetFixedVectorFrom, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 2);
    if (g.ld32(obj + 0xF40) != 9)
    {
        ctx->f[0] = g.ldf(v + 0xC);
        ctx->f[12] = mul_s(ctx->f[0], fbits(0x4B800000u));
        const uint32_t r = jal(rdram, ctx, runtime, 0x1F8088u);
        setReg(ctx, 8, g.ld32(v + 8));
        ctx->f[12] = fbits(r & 0x1FFFFFFu);
        jal(rdram, ctx, runtime, 0x2EDD38u, {obj + 0x2C0, obj + 0xF00, g.ld32(v), g.ld32(v + 4)});
    }
    ret(ctx, obj);
}
} // namespace fn_002ea170

// ===== 0x2EA1E8 ClearOutArg2_2EA1E8 (was 002ea1e8_ClearOutArg2_2EA1E8.cpp) =====
// 0x2EA1E8 ClearOutArg2_2EA1E8 (obj, unused, &out): *out = 0; returns obj
#include "decomp_d.h"
namespace fn_002ea1e8 {
PS2X_DECOMP(0x2EA1E8, ClearOutArg2_2EA1E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 2), 0);
    ret(ctx, arg(ctx, 0));
}
} // namespace fn_002ea1e8

// ===== 0x2EA1F8 SetFixedValue (was 002ea1f8_SetFixedValue.cpp) =====
// 0x2EA1F8 SetFixedValue (obj, unused, &value): unless obj->+0xF40 is 9: r = 0x1F8088(f12 = value * 65536), then
// 0x2EDD08(obj + 0x2C0, obj + 0xF00, f12 = the bits of r); returns obj (f0 = value when it was 9)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002ea1f8 {
PS2X_DECOMP(0x2EA1F8, SetFixedValue, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float value = g.ldf(arg(ctx, 2));
    ctx->f[0] = value;
    if (g.ld32(obj + 0xF40) == 9)
    {
        ret(ctx, obj);
        return;
    }
    ctx->f[12] = mul_s(value, fbits(0x47800000u));
    const uint32_t r = jal(rdram, ctx, runtime, 0x1F8088u);
    ctx->f[12] = fbits(r);
    jal(rdram, ctx, runtime, 0x2EDD08u, {obj + 0x2C0, obj + 0xF00});
    ret(ctx, obj);
}
} // namespace fn_002ea1f8

// ===== 0x2EA250 GetFixedF50 (was 002ea250_GetFixedF50.cpp) =====
// 0x2EA250 GetFixedF50 (obj, unused, &out): *out = obj->+0xF50 / 65536 (multiplied by 2^-16); returns obj, f0 = the value
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002ea250 {
PS2X_DECOMP(0x2EA250, GetFixedF50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = mul_s(g.ldf(obj + 0xF50), fbits(0x37800000u));
    g.stf(arg(ctx, 2), ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_002ea250

// ===== 0x2EA270 IopStreamQueryA (was 002ea270_IopStreamQueryA.cpp) =====
// 0x2EA270 IopStreamQueryA (dev, unused, &out): sends the 0xC0-byte request {dev->+0x1044, 1} at 0x70E480 to the IOP and stores
// the reply word +8 (read uncached) in out->+0; the send flushes the buffer (0x321B90), then 0x2E8E00(gp-0x737C, buf, 0xC0, 0x3C,
// t0 = 0, t1 = 0x321210(), t2 = 0, t3 = 0) runs between 0x321210 and 0x321240; returns dev
#include "decomp_d.h"
namespace fn_002ea270 {
PS2X_DECOMP(0x2EA270, IopStreamQueryA, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t dev64 = reg64(ctx, 4);
    const uint32_t dev = static_cast<uint32_t>(dev64), out = arg(ctx, 2);
    const uint32_t buf = 0x70E480u, uncached = buf | 0x20000000u;
    g.st32(buf, g.ld32(dev + 0x1044));
    g.st32(buf + 4, 1u);
    jal(rdram, ctx, runtime, 0x321B90u, {buf, buf + 0xBF});
    jal(rdram, ctx, runtime, 0x321210u);
    setReg64(ctx, 9, reg64(ctx, 2));
    setReg(ctx, 8, 0);
    setReg(ctx, 10, 0);
    setReg(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x2E8E00u, {g.ld32(0x6BB070u - 0x737Cu), buf, 0xC0u, 0x3Cu});
    jal(rdram, ctx, runtime, 0x321240u);
    const uint32_t reply = g.ld32(uncached + 0x8);
    g.st32(out, reply);
    setReg64(ctx, 2, dev64);
    retVoid(ctx);
}
} // namespace fn_002ea270

// ===== 0x2EA318 Apply2E99D0ReturnSelf (was 002ea318_Apply2E99D0ReturnSelf.cpp) =====
// 0x2EA318 Apply2E99D0ReturnSelf (obj, unused, value): calls 0x2E99D0(obj, value, value); returns obj
#include "decomp_d.h"
namespace fn_002ea318 {
PS2X_DECOMP(0x2EA318, Apply2E99D0ReturnSelf, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2E99D0u, {obj, arg(ctx, 2)});
    ret(ctx, obj);
}
} // namespace fn_002ea318

// ===== 0x2EA348 IopStreamQueryB (was 002ea348_IopStreamQueryB.cpp) =====
// 0x2EA348 IopStreamQueryB (dev, unused, req): sends the 0xC0-byte request {dev->+0x1044, 3, req->+8} at 0x70E480 to the IOP and
// stores the reply word +0xC (read uncached) in req->+0xC; the send flushes the buffer (0x321B90), then 0x2E8E00(gp-0x737C, buf, 0xC0, 0x3C,
// t0 = 0, t1 = 0x321210(), t2 = 0, t3 = 0) runs between 0x321210 and 0x321240; returns dev
#include "decomp_d.h"
namespace fn_002ea348 {
PS2X_DECOMP(0x2EA348, IopStreamQueryB, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t dev64 = reg64(ctx, 4);
    const uint32_t dev = static_cast<uint32_t>(dev64), out = arg(ctx, 2);
    const uint32_t buf = 0x70E480u, uncached = buf | 0x20000000u;
    g.st32(buf, g.ld32(dev + 0x1044));
    g.st32(buf + 4, 3u);
    g.st32(buf + 8, g.ld32(out + 8));
    jal(rdram, ctx, runtime, 0x321B90u, {buf, buf + 0xBF});
    jal(rdram, ctx, runtime, 0x321210u);
    setReg64(ctx, 9, reg64(ctx, 2));
    setReg(ctx, 8, 0);
    setReg(ctx, 10, 0);
    setReg(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x2E8E00u, {g.ld32(0x6BB070u - 0x737Cu), buf, 0xC0u, 0x3Cu});
    jal(rdram, ctx, runtime, 0x321240u);
    const uint32_t reply = g.ld32(uncached + 0xC);
    g.st32(out + 0xC, reply);
    setReg64(ctx, 2, dev64);
    retVoid(ctx);
}
} // namespace fn_002ea348

// ===== 0x2EA3F8 StartSubsystems (was 002ea3f8_StartSubsystems.cpp) =====
// 0x2EA3F8 StartSubsystems (): starts four subsystems in order (0x2EB6B0, 0x2ECCB0, 0x2ED730, 0x2E9BB8); when one fails, shuts down the
// ones already started in reverse (0x2ED7E8, 0x2ECC70, 0x2EB670) and returns 0; returns 1 when all start
#include "decomp_d.h"
namespace fn_002ea3f8 {
PS2X_DECOMP(0x2EA3F8, StartSubsystems, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    jal(rdram, ctx, runtime, 0x2EB6B0u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    int started = 1;
    jal(rdram, ctx, runtime, 0x2ECCB0u);
    if (reg64(ctx, 2) != 0)
    {
        started = 2;
        jal(rdram, ctx, runtime, 0x2ED730u);
        if (reg64(ctx, 2) != 0)
        {
            started = 3;
            jal(rdram, ctx, runtime, 0x2E9BB8u);
            if (reg64(ctx, 2) != 0)
            {
                ret(ctx, 1);
                return;
            }
        }
    }
    if (started >= 3)
        jal(rdram, ctx, runtime, 0x2ED7E8u);
    if (started >= 2)
        jal(rdram, ctx, runtime, 0x2ECC70u);
    jal(rdram, ctx, runtime, 0x2EB670u);
    ret(ctx, 0);
}
} // namespace fn_002ea3f8

// ===== 0x2EA470 StreamRpcCallback (was 002ea470_StreamRpcCallback.cpp) =====
// 0x2EA470 StreamRpcCallback(stream, command, value, value2, thread): the EE side of the streaming RPC, by command
// (0x12..0x47 through the jump table at 0x6AFE10, others ignored):
//   0x12 / 0x1A: gp-0x7368 = 0 / 1; 0x1B: gp-0x7370 = value, gp-0x736C = value2; 0x1C: stream +0x13A4 = value;
//   0x1D: gp-0x7364 = 0; 0x19: 0x2EBF98(word gp-0x7350, value);
//   0x1E / 0x24: the request at 0x70E680 / 0x70E6C0 = {itself, value}, flushed (0x321B90(r, r + 0x3F)) and sent as
//     command 0x20 / 0x26 (t2 = value, t3 = the request);
//   0x1F: with the request r at 0x70E680, when 0x2EB240(r +0x14, r +0x10, r +0x18) holds r +0x24 = 0x2ED948(r +0xC) and,
//     when that is set, r +0x20 = 0x2EDA08(it), otherwise 0x2EB5A0(r +0x18); flushed and answered with command 0x21
//     (0x40 bytes from r to r +4);
//   0x22: 0x2EB5A0(r +0x18), 0x2ED9B0(r +0x24), flushed, command 0x23 (t2 = r +4, t3 = r);
//   0x25 / 0x28: with r at 0x70E6C0, r +0x14 = 0x2EDB40 / 0x2EDB80(r +0x10), flushed, then command 0x27 (0x40 bytes
//     to r +4) / 0x29 (t2 = r +4, t3 = r);
//   0x3E: with r at 0x70E540, when r +4 is 5 its callback r +0x18 runs (r + 8, r +0x1C, r + 0x20, 0); flushed (0x80
//     bytes) and sent back as command 0x3F to gp-0x7378 (t1 = thread);
//   the odd commands from 0x2B: *value = value2 when value is set, and 0x321250(thread) when thread is above 0.
// Each command goes out with RwaRPCTransfer 0x2E8E00. Returns what the last call returned, otherwise 0x6AFE10 (0 for a
// command out of range). 0x40-byte frame: ra +0, s2..s0 +0x10..+0x30. Reached only through a pointer; its funcs2 entry
// 0x2EA468 starts with two dead instructions of the function before.
#include "ps2x_decomp.h"
namespace fn_002ea470 {
PS2X_DECOMP(0x2EA470, StreamRpcCallback, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4), value = reg64(ctx, 6), value2 = reg64(ctx, 7), thread = reg64(ctx, 8);
    const uint32_t command = reg(ctx, 5), gp = reg(ctx, 28);
    Frame f(ctx, 0x40);
    const uint32_t sp = f.at(0);
    uint64_t saved[6]; // s0-s2
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    g.st64(sp + 0x20u, saved[2]);
    g.st64(sp + 0x28u, saved[3]);
    g.st64(sp + 0x10u, saved[4]);
    g.st64(sp + 0x18u, saved[5]);
    g.st64(sp + 0x30u, saved[0]);
    g.st64(sp + 0x38u, saved[1]);
    g.st64(sp, reg64(ctx, 31));
    setReg64(ctx, 5, stream);
    setReg64(ctx, 6, value2);
    const uint32_t table = 0x6AFE10u, index = command - 0x12u;
    uint64_t result = 0;
    const auto flush = [&](uint32_t r, uint32_t last) {
        setReg(ctx, 4, r);
        setReg(ctx, 5, r + last);
        call(rdram, ctx, runtime, 0x321B90u);
    };
    const auto transfer = [&](uint64_t a0, uint64_t a1, uint32_t a2, uint32_t cmd, uint64_t t1, uint64_t t2,
                              uint64_t t3) {
        setReg64(ctx, 4, a0);
        setReg64(ctx, 5, a1);
        setReg(ctx, 6, a2);
        setReg(ctx, 7, cmd);
        setReg(ctx, 8, 0);
        setReg64(ctx, 9, t1);
        setReg64(ctx, 10, t2);
        setReg64(ctx, 11, t3);
        call(rdram, ctx, runtime, 0x2E8E00u);
        result = reg64(ctx, 2);
    };
    if (index < 0x36u)
    {
        const uint32_t target = g.ld32(table + index * 4u);
        setReg(ctx, 4, target);
        result = table;
        switch (target)
        {
        case 0x2EA4BCu:
            g.st32(gp - 0x7368u, 1);
            result = 1;
            break;
        case 0x2EA4CCu:
            g.st32(gp - 0x7368u, 0);
            break;
        case 0x2EA4D8u:
            g.st32(gp - 0x7370u, static_cast<uint32_t>(value));
            g.st32(gp - 0x736Cu, static_cast<uint32_t>(value2));
            break;
        case 0x2EA4E8u:
            g.st32(static_cast<uint32_t>(stream) + 0x13A4u, static_cast<uint32_t>(value));
            break;
        case 0x2EA4F0u:
            setReg(ctx, 4, g.ld32(gp - 0x7350u));
            setReg64(ctx, 5, value);
            call(rdram, ctx, runtime, 0x2EBF98u);
            result = reg64(ctx, 2);
            break;
        case 0x2EA504u:
            g.st32(gp - 0x7364u, 0);
            break;
        case 0x2EA510u:
        case 0x2EA5FCu:
        {
            const uint32_t r = target == 0x2EA510u ? 0x70E680u : 0x70E6C0u;
            g.st32(r, r);
            g.st32(r + 4u, static_cast<uint32_t>(value));
            flush(r, 0x3Fu);
            transfer(0, 0, 0, target == 0x2EA510u ? 0x20u : 0x26u, 0, value, r);
            break;
        }
        case 0x2EA548u:
        {
            const uint32_t r = 0x70E680u;
            const uint32_t reply = g.ld32(r + 4u);
            setReg(ctx, 4, g.ld32(r + 0x14u));
            setReg(ctx, 5, g.ld32(r + 0x10u));
            setReg(ctx, 6, r + 0x18u);
            call(rdram, ctx, runtime, 0x2EB240u);
            if (reg64(ctx, 2) != 0)
            {
                setReg(ctx, 4, g.ld32(r + 0xCu));
                call(rdram, ctx, runtime, 0x2ED948u);
                const uint64_t buffer = reg64(ctx, 2);
                g.st32(r + 0x24u, static_cast<uint32_t>(buffer));
                if (buffer != 0)
                {
                    setReg64(ctx, 4, buffer);
                    call(rdram, ctx, runtime, 0x2EDA08u);
                    g.st32(r + 0x20u, reg(ctx, 2));
                }
                else
                {
                    // No buffer: give the stream slot back.
                    setReg(ctx, 4, r + 0x18u);
                    call(rdram, ctx, runtime, 0x2EB5A0u);
                }
            }
            flush(r, 0x3Fu);
            transfer(sext(reply), r, 0x40u, 0x21u, 0, sext(reply), r);
            break;
        }
        case 0x2EA5B8u:
        {
            const uint32_t r = 0x70E680u;
            const uint32_t reply = g.ld32(r + 4u);
            setReg(ctx, 4, r + 0x18u);
            call(rdram, ctx, runtime, 0x2EB5A0u);
            setReg(ctx, 4, g.ld32(r + 0x24u));
            call(rdram, ctx, runtime, 0x2ED9B0u);
            flush(r, 0x3Fu);
            transfer(0, 0, 0, 0x23u, 0, sext(reply), r);
            break;
        }
        case 0x2EA634u:
        case 0x2EA684u:
        {
            const uint32_t r = 0x70E6C0u;
            setReg(ctx, 4, g.ld32(r + 0x10u));
            const uint32_t reply = g.ld32(r + 4u);
            call(rdram, ctx, runtime, target == 0x2EA634u ? 0x2EDB40u : 0x2EDB80u);
            g.st32(r + 0x14u, reg(ctx, 2));
            flush(r, 0x3Fu);
            if (target == 0x2EA634u)
                transfer(sext(reply), r, 0x40u, 0x27u, 0, sext(reply), r);
            else
                transfer(0, 0, 0, 0x29u, 0, sext(reply), r);
            break;
        }
        case 0x2EA6D4u:
        {
            const uint32_t r = 0x70E540u;
            setReg(ctx, 4, 5);
            if (g.ld32(r + 4u) == 5u)
            {
                const uint32_t fn = g.ld32(r + 0x18u);
                setReg(ctx, 4, r + 8u);
                setReg(ctx, 5, g.ld32(r + 0x1Cu));
                setReg(ctx, 6, r + 0x20u);
                setReg(ctx, 7, 0);
                call(rdram, ctx, runtime, fn);
            }
            flush(r, 0x7Fu);
            transfer(sext(g.ld32(gp - 0x7378u)), r, 0x80u, 0x3Fu, thread, 0, 0);
            break;
        }
        case 0x2EA73Cu:
            if (value != 0)
                g.st32(static_cast<uint32_t>(value), static_cast<uint32_t>(value2));
            if (static_cast<int64_t>(thread) > 0)
            {
                setReg64(ctx, 4, thread);
                call(rdram, ctx, runtime, 0x321250u);
                result = reg64(ctx, 2);
            }
            break;
        default:
            break;
        }
    }
    setReg64(ctx, 2, result);
    saved[0] = g.ld64(sp + 0x30u);
    saved[1] = g.ld64(sp + 0x38u);
    saved[2] = g.ld64(sp + 0x20u);
    saved[3] = g.ld64(sp + 0x28u);
    saved[4] = g.ld64(sp + 0x10u);
    saved[5] = g.ld64(sp + 0x18u);
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_002ea470

// ===== 0x2EA770 SetUpCodecClassB (was 002ea770_SetUpCodecClassB.cpp) =====
// 0x2EA770 SetUpCodecClassB(codec): sets up a codec class record: its id (0x2E3E48(codec, the 16-byte id at
// 0x6AFE00, 0)), the halfword +0x46 = 1, flags +0x40 = 0x1400 with log2 of the lowest set bit of 0x40 in the top nibble (the game works that
// out with LowestBitIndex 0x2E1120(0x40) and the bit-length table at 0x5C0300, calling it again for every use, as
// an expanded macro does), the handlers +0x28 0x2EA8F0, +0x30 0x2EABD0, +0x34 0x2EBAE0, +0x3C 0x2EBBE8, +0x2C = 0
// and the halfword +0x44 = 0xC, then calls 0x2E9080 (a0 left as the last call left it). Returns what that returns.
// 0x50-byte frame: ra +0, s3..s0 +0x10..+0x40. Reached only through a pointer.
#include "ps2x_decomp.h"
namespace fn_002ea770 {
PS2X_DECOMP(0x2EA770, SetUpCodecClassB, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t codec = reg(ctx, 4);
    Frame f(ctx, 0x50);
    const uint32_t sp = f.at(0);
    uint64_t saved[8]; // s0-s3
    std::memcpy(saved, &ctx->r[16], 8 * sizeof(uint64_t));
    const int slotOf[4] = {0x40, 0x30, 0x20, 0x10}; // s0..s3
    for (int i = 0; i < 4; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);

    setReg(ctx, 5, 0x6AFE00u);
    setReg(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x2E3E48u);
    g.st16(codec + 0x46u, 1);
    const uint32_t flags = 0x1400u;
    g.st32(codec + 0x40u, flags);
    // 1 << LowestBitIndex(0x40), as a halfword (each use calls it again)
    const auto lowBit = [&]() {
        setReg(ctx, 4, 0x40);
        call(rdram, ctx, runtime, 0x2E1120u);
        return (1u << (reg(ctx, 2) & 31u)) & 0xFFFFu;
    };
    constexpr uint32_t kBitLength = 0x5C0300u; // bit length of each byte value
    const auto bitLength = [&](uint32_t x) { return static_cast<int32_t>(static_cast<int8_t>(g.ld8(kBitLength + x))); };
    if (lowBit() != 0)
        lowBit();
    int32_t log2;
    if (lowBit() != 0 && (lowBit() & 0xFF00u) != 0)
        log2 = bitLength(lowBit() == 0 ? 0u : lowBit() >> 8) + 7;
    else
        log2 = bitLength(lowBit() == 0 ? 1u : lowBit()) - 1;
    g.st32(codec + 0x40u, flags | static_cast<uint32_t>(log2) << 28);
    g.st32(codec + 0x28u, 0x2EA8F0u);
    g.st32(codec + 0x34u, 0x2EBAE0u);
    g.st32(codec + 0x2Cu, 0);
    g.st32(codec + 0x30u, 0x2EABD0u);
    g.st32(codec + 0x3Cu, 0x2EBBE8u);
    g.st16(codec + 0x44u, 0xC);
    call(rdram, ctx, runtime, 0x2E9080u);
    std::memcpy(&ctx->r[16], saved, 8 * sizeof(uint64_t));
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
} // namespace fn_002ea770

// ===== 0x2EA8F0 InitStreaming (was 002ea8f0_InitStreaming.cpp) =====
// 0x2EA8F0 InitStreaming(stream, unused, desc): resets the streaming globals (gp-0x6F68 / -0x6F64 / -0x6F74 = 0,
// gp-0x7350 = s = stream +0x40) and state (s +0x1380 / +0x1398 / +0x1384 / +0x1390 / +0x1394 = 0; +0x660 = 0xFFFF,
// +0x13A0 = desc +0, +0x664 = 1; +0x13D8 / +0x1370 / +0xCF0 / +0x670 and +0x630..+0x654 = 0), copies the 0x30 bytes at
// 0x6AFEE8 to the frame, sets gp-0x6F78 from desc +4 (bit 0) and desc +8 (bit 1) and clears the 48 words at 0x70E5C0
// and 48 bytes at stream +0x640. With either bit 0x2EAD20(stream, frame) runs. Then 0x2E8A50(0x2EA470, s, 0x16) and
// the IOP side is started: command 0x11 (t2 = s +0x13A0, t3 = gp-0x6F78) waiting (0x3215A0(0)) for gp-0x7368, command
// 0x13 after gp-0x7370 / -0x736C = -1 waiting for either to change, then s +0x13A4 = 0, 0x321B90(stream +0xD40,
// stream +0x13BF) and command 0x15 (t2 = stream +0xD40) waiting for s +0x13A4 (each RwaRPCTransfer 0x2E8E00).
// Last 0x2ED8B0(), 0x2ED850(0x1C0000 / 0x1E0000, 0x20000) for bits 0 / 1, the byte gp-0x7348 = 0 and s +0x1380 = 1.
// Returns stream. 0x90-byte frame: the copy +0, ra +0x30, s4..s0 +0x40..+0x80. Reached only through a pointer.
#include "ps2x_decomp.h"
namespace fn_002ea8f0 {
PS2X_DECOMP(0x2EA8F0, InitStreaming, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t streamReg = reg64(ctx, 4);
    const uint32_t desc = reg(ctx, 6), gp = reg(ctx, 28);
    Frame f(ctx, 0x90);
    const uint32_t sp = f.at(0);
    uint64_t saved[10]; // s0-s4
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[5] = {0x80u, 0x70u, 0x60u, 0x50u, 0x40u};
    const uint32_t stream = static_cast<uint32_t>(streamReg), s = stream + 0x40u;
    g.st32(gp - 0x6F68u, 0);
    g.st64(sp + 0x60u, saved[4]);
    g.st64(sp + 0x68u, saved[5]);
    g.st64(sp + 0x70u, saved[2]);
    g.st64(sp + 0x78u, saved[3]);
    g.st32(gp - 0x6F64u, 0);
    g.st64(sp + 0x80u, saved[0]);
    g.st64(sp + 0x88u, saved[1]);
    g.st64(sp + 0x50u, saved[6]);
    g.st64(sp + 0x58u, saved[7]);
    g.st64(sp + 0x40u, saved[8]);
    g.st64(sp + 0x48u, saved[9]);
    g.st64(sp + 0x30u, reg64(ctx, 31));
    setReg64(ctx, 18, streamReg);
    setReg(ctx, 17, s);
    g.st32(gp - 0x7350u, s);
    g.st32(gp - 0x6F74u, 0);
    for (uint32_t off : {0x1380u, 0x1398u, 0x1384u, 0x1390u, 0x1394u})
        g.st32(s + off, 0);
    const uint32_t from = 0x6AFEE8u;
    uint64_t last[3] = {};
    for (uint32_t half = 0; half < 0x30u; half += 0x18u)
    {
        uint8_t b[0x18];
        for (uint32_t i = 0; i < 0x18u; ++i)
            b[i] = g.ld8(from + half + i);
        for (uint32_t i = 0; i < 0x18u; ++i)
            g.st8(sp + half + i, b[i]);
        std::memcpy(last, b, sizeof b);
    }
    g.st32(s + 0x660u, 0xFFFFu);
    g.st32(s + 0x13A0u, g.ld32(desc));
    g.st32(s + 0x664u, 1);
    for (uint32_t off : {0x13D8u, 0x1370u, 0xCF0u, 0x670u, 0x634u, 0x630u, 0x63Cu, 0x638u, 0x644u, 0x640u, 0x64Cu,
                         0x648u, 0x654u, 0x650u})
        g.st32(s + off, 0);
    g.st32(gp - 0x6F78u, 0);
    if (g.ld32(desc + 4u) != 0)
        g.st32(gp - 0x6F78u, 1);
    if (g.ld32(desc + 8u) != 0)
        g.st32(gp - 0x6F78u, g.ld32(gp - 0x6F78u) | 2u);
    setReg(ctx, 19, stream + 0xD40u);
    setReg(ctx, 20, stream + 0x13BFu);
    for (uint32_t i = 0; i < 0x30u; ++i)
    {
        g.st32(0x70E5C0u + i * 4u, 0);
        g.st8(stream + 0x640u + i, 0);
    }
    setReg64(ctx, 7, last[1]);
    setReg64(ctx, 8, last[2]);
    setReg(ctx, 9, from);
    if (g.ld32(gp - 0x6F78u) != 0)
    {
        setReg64(ctx, 4, streamReg);
        setReg64(ctx, 5, reg64(ctx, 29));
        call(rdram, ctx, runtime, 0x2EAD20u);
    }
    setReg(ctx, 4, 0x2EA470u);
    setReg(ctx, 5, s);
    setReg(ctx, 6, 0x16u);
    call(rdram, ctx, runtime, 0x2E8A50u);
    const auto transfer = [&](uint32_t command, uint32_t t2, uint32_t t3) {
        setReg(ctx, 4, 0);
        setReg(ctx, 5, 0);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, command);
        setReg(ctx, 8, 0);
        setReg(ctx, 9, 0);
        setReg(ctx, 10, t2);
        setReg(ctx, 11, t3);
        call(rdram, ctx, runtime, 0x2E8E00u);
    };
    const auto wait = [&]() {
        setReg(ctx, 4, 0);
        call(rdram, ctx, runtime, 0x3215A0u);
    };
    {
        const uint32_t t2 = g.ld32(s + 0x13A0u), t3 = g.ld32(gp - 0x6F78u);
        g.st32(gp - 0x7368u, 0);
        transfer(0x11u, t2, t3);
    }
    while (g.ld32(gp - 0x7368u) == 0)
        wait();
    setReg(ctx, 16, 0xFFFFFFFFu);
    g.st32(gp - 0x7370u, 0xFFFFFFFFu);
    g.st32(gp - 0x736Cu, 0xFFFFFFFFu);
    transfer(0x13u, 0, 0);
    while (g.ld32(gp - 0x7370u) == 0xFFFFFFFFu && g.ld32(gp - 0x736Cu) == 0xFFFFFFFFu)
        wait();
    g.st32(s + 0x13A4u, 0);
    setReg(ctx, 4, stream + 0xD40u);
    setReg(ctx, 5, stream + 0x13BFu);
    call(rdram, ctx, runtime, 0x321B90u);
    transfer(0x15u, stream + 0xD40u, 0);
    while (g.ld32(s + 0x13A4u) == 0)
        wait();
    call(rdram, ctx, runtime, 0x2ED8B0u);
    setReg(ctx, 4, 0x1C0000u);
    if ((g.ld32(gp - 0x6F78u) & 1u) != 0)
    {
        setReg(ctx, 5, 0x20000u);
        call(rdram, ctx, runtime, 0x2ED850u);
    }
    setReg(ctx, 4, 0x1E0000u);
    if ((g.ld32(gp - 0x6F78u) & 2u) != 0)
    {
        setReg(ctx, 5, 0x20000u);
        call(rdram, ctx, runtime, 0x2ED850u);
    }
    g.st8(gp - 0x7348u, 0);
    g.st32(s + 0x1380u, 1);
    setReg64(ctx, 2, streamReg);
    for (int i = 0; i < 5; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp + 0x30u));
    retVoid(ctx);
}
} // namespace fn_002ea8f0

// ===== 0x2EABD0 SendStreamState (was 002eabd0_SendStreamState.cpp) =====
// 0x2EABD0 SendStreamState(stream): runs 0x2DA9C0(stream, 1); then, only when the word at stream +0x13B0 (read
// uncached) equals the counter at gp-0x6F74:
//   the 0x680 bytes at stream +0x40 are copied (a quadword pair at a time) to stream +0x6C0, the counter goes up and is
//   kept at stream +0xD30, 0x321B90(copy, stream +0xD3F) runs (a2 / a3 still holding the last quadwords) and the copy
//   goes out (RwaRPCTransfer 0x2E8E00(stream +0x13E4, copy, 0x680, 0x14, 0, 0, counter, 0));
//   for each of the +0x13E0 entries (0x20 each) at stream +0x40, with its reply at +0xD40 (read uncached):
//     a reply +0 of 1 makes the state (+0) 3 unless it is 2; then state 4 takes the reply's +0x14 into +0x14, state
//     2 becomes 4 with +0x14 = +0x18 and +0x18 = 0, any other state has +0x14 = +0x18.
// Returns stream. 0x40-byte frame: ra +0, s2..s0 +0x10..+0x30.
#include "ps2x_decomp.h"
namespace fn_002eabd0 {
PS2X_DECOMP(0x2EABD0, SendStreamState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x40);
    const uint32_t sp = f.at(0);
    uint64_t saved[6]; // s0-s2
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    g.st64(sp + 0x20u, saved[2]);
    g.st64(sp + 0x28u, saved[3]);
    g.st64(sp + 0x30u, saved[0]);
    g.st64(sp + 0x38u, saved[1]);
    g.st64(sp + 0x10u, saved[4]);
    g.st64(sp + 0x18u, saved[5]);
    g.st64(sp, reg64(ctx, 31));
    const uint32_t s = static_cast<uint32_t>(stream), entries = s + 0x40u;
    setReg64(ctx, 17, stream);
    setReg(ctx, 16, entries);
    setReg(ctx, 5, 1);
    call(rdram, ctx, runtime, 0x2DA9C0u);
    const uint32_t uncached = 0x20000000u;
    if (g.ld32((s + 0x13B0u) | uncached) == g.ld32(gp - 0x6F74u))
    {
        const uint32_t copy = s + 0x6C0u;
        setReg(ctx, 18, copy);
        uint64_t q[4] = {};
        uint32_t from = entries, to = copy;
        do
        {
            for (int i = 0; i < 4; ++i)
                q[i] = g.ld64((from & ~0xFu) + (i >> 1) * 0x10u + (i & 1) * 8u);
            for (int i = 0; i < 4; ++i)
                g.st64((to & ~0xFu) + (i >> 1) * 0x10u + (i & 1) * 8u, q[i]);
            from += 0x20u;
            to += 0x20u;
        } while (from != copy);
        const uint32_t counter = g.ld32(gp - 0x6F74u) + 1u;
        g.st32(gp - 0x6F74u, counter);
        g.st32(entries + 0xCF0u, counter);
        setReg(ctx, 4, copy);
        setReg(ctx, 5, s + 0xD3Fu);
        std::memcpy(&ctx->r[6], &q[0], 16);
        std::memcpy(&ctx->r[7], &q[2], 16);
        call(rdram, ctx, runtime, 0x321B90u);
        setReg(ctx, 4, g.ld32(entries + 0x13A4u));
        setReg(ctx, 5, copy);
        setReg(ctx, 6, 0x680u);
        setReg(ctx, 7, 0x14u);
        setReg(ctx, 8, 0);
        setReg(ctx, 9, 0);
        setReg(ctx, 10, g.ld32(gp - 0x6F74u));
        setReg(ctx, 11, 0);
        call(rdram, ctx, runtime, 0x2E8E00u);
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(entries + 0x13A0u)); ++i)
        {
            const uint32_t e = entries + static_cast<uint32_t>(i) * 0x20u;
            const uint32_t reply = (e + 0xD00u) | uncached;
            if (g.ld32(reply) == 1u && g.ld32(e) != 2u)
                g.st32(e, 3);
            const uint32_t state = g.ld32(e);
            if (state == 4u)
                g.st32(e + 0x14u, g.ld32(reply + 0x14u));
            else if (state == 2u)
            {
                const uint32_t next = g.ld32(e + 0x18u);
                g.st32(e, 4);
                g.st32(e + 0x14u, next);
                g.st32(e + 0x18u, 0);
            }
            else
                g.st32(e + 0x14u, g.ld32(e + 0x18u));
        }
    }
    setReg64(ctx, 2, stream);
    saved[0] = g.ld64(sp + 0x30u);
    saved[1] = g.ld64(sp + 0x38u);
    saved[2] = g.ld64(sp + 0x20u);
    saved[3] = g.ld64(sp + 0x28u);
    saved[4] = g.ld64(sp + 0x10u);
    saved[5] = g.ld64(sp + 0x18u);
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_002eabd0

// ===== 0x2EAD20 SetReverbProperties (was 002ead20_SetReverbProperties.cpp) =====
// 0x2EAD20 SetReverbProperties(state, props): takes a 0x30-byte reverb description (copied to state +0x13E8; room
// level +0 in millibels, -10000 = off) and picks the PS2 reverb mode for it (+0x658 from state + 0x40), with the
// delay (+0x668) and feedback (+0x66C) it needs, both cleared first:
//   off: mode 1;
//   diffusion +0x24 under 100 and a negative reflections level +0x14: mode 9 when the reverb delay +0x20 is under
//     gp-0x7D38, else mode 8 with feedback = 10^(reflections / 2000) * 127; either way delay = reflections delay
//     +0x18 / gp-0x7D3C * 127 (as a whole number);
//   otherwise from the decay time +0xC and decay ratio +0x10: over 4 s 7 (ratio over 0.5) or 6; over 3 s 6 (ratio
//     over 1) or 5; over 2 s 4 (reflections under 401) or 10; else 2 (ratio over 0.5) or 3.
// The depth (+0x65C and +0x65E, halfwords) = 10^(room / 2000) * gp-0x7D34, also returned (10^x: powf 0x26CFB0).
// Leaves f0 = the depth before it is made whole.
// 0x40-byte frame: ra +0, s1 +0x10, s0 +0x20, f20 +0x30.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002ead20 {
PS2X_DECOMP(0x2EAD20, SetReverbProperties, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t state = reg(ctx, 4), props = reg(ctx, 5);
    const uint32_t mode = state + 0x40u; // s0: the mode fields
    Frame f(ctx, 0x40);
    const uint32_t sp = f.at(0);
    uint64_t saved[4]; // s0, s1
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    g.st64(sp + 0x10u, saved[2]);
    g.st64(sp + 0x18u, saved[3]);
    g.st64(sp + 0x20u, saved[0]);
    g.st64(sp + 0x28u, saved[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    const float f20 = ctx->f[20];
    g.stf(sp + 0x30u, f20);
    const auto ld64u = [&](uint32_t a) { // ldl / ldr: any alignment
        uint64_t v = 0;
        for (uint32_t i = 0; i < 8; ++i)
            v |= static_cast<uint64_t>(g.ld8(a + i)) << (8 * i);
        return v;
    };
    // the description, copied as it is (the game's last two loads leave a1 / a2 holding its +0x10 / +0x18)
    // (in two goes, +0..+0x1F then +0x20..+0x2F, as the game loads and stores them)
    const auto st64u = [&](uint32_t a, uint64_t v) {
        for (uint32_t i = 0; i < 8; ++i)
            g.st8(a + i, static_cast<uint32_t>(v >> (8 * i)) & 0xFFu);
    };
    uint64_t part[4];
    for (uint32_t i = 0; i < 4; ++i)
        part[i] = ld64u(props + i * 8u);
    for (uint32_t i = 0; i < 4; ++i)
        st64u(state + 0x13E8u + i * 8u, part[i]);
    setReg64(ctx, 5, part[2]);
    setReg64(ctx, 6, part[3]);
    part[0] = ld64u(props + 0x20u);
    part[1] = ld64u(props + 0x28u);
    st64u(state + 0x1408u, part[0]);
    st64u(state + 0x1410u, part[1]);
    g.st32(mode + 0x66Cu, 0);
    g.st32(mode + 0x668u, 0);
    const auto powerOf10 = [&](float exponent) {
        ctx->f[12] = fbits(0x41200000u); // 10
        ctx->f[13] = exponent;
        call(rdram, ctx, runtime, 0x26CFB0u);
        return ctx->f[0];
    };
    const auto decimal = [&](uint32_t at) { return cvtsw(static_cast<int32_t>(g.ld32(at))); };
    const float kMillibels = fbits(0x44FA0000u); // 2000
    uint32_t pick;
    if (static_cast<int32_t>(g.ld32(props)) == -10000)
        pick = 1;
    else if (lt_s(g.ldf(props + 0x24u), fbits(0x42C80000u)) && static_cast<int32_t>(g.ld32(props + 0x14u)) < 0)
    {
        ctx->f[20] = fbits(0x42FE0000u); // 127
        const float delay = mul_s(div_s(g.ldf(props + 0x18u), g.ldf(reg(ctx, 28) - 0x7D3Cu)), ctx->f[20]);
        g.st32(mode + 0x668u, static_cast<uint32_t>(cvtws(delay)));
        if (lt_s(g.ldf(props + 0x20u), g.ldf(reg(ctx, 28) - 0x7D38u)))
            pick = 9;
        else
        {
            g.st32(mode + 0x658u, 8);
            const float level = powerOf10(div_s(decimal(props + 0x14u), kMillibels));
            g.st32(mode + 0x66Cu, static_cast<uint32_t>(cvtws(mul_s(level, ctx->f[20]))));
            pick = 0; // stored already
        }
    }
    else
    {
        const float decay = g.ldf(props + 0xCu);
        if (lt_s(fbits(0x40800000u), decay)) // 4
            pick = lt_s(fbits(0x3F000000u), g.ldf(props + 0x10u)) ? 7u : 6u;
        else if (lt_s(fbits(0x40400000u), decay)) // 3
            pick = lt_s(fbits(0x3F800000u), g.ldf(props + 0x10u)) ? 6u : 5u;
        else if (lt_s(fbits(0x40000000u), decay)) // 2
            pick = static_cast<int32_t>(g.ld32(props + 0x14u)) < 0x191 ? 4u : 10u;
        else
            pick = lt_s(fbits(0x3F000000u), g.ldf(props + 0x10u)) ? 2u : 3u;
    }
    if (pick != 0)
        g.st32(mode + 0x658u, pick);
    ctx->f[0] = mul_s(powerOf10(div_s(decimal(props), kMillibels)), g.ldf(reg(ctx, 28) - 0x7D34u));
    const uint32_t depth = static_cast<uint32_t>(cvtws(ctx->f[0]));
    g.st16(mode + 0x65Eu, depth);
    g.st16(mode + 0x65Cu, depth);
    ctx->f[20] = g.ldf(sp + 0x30u);
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, ra);
    setReg(ctx, 2, depth);
    retVoid(ctx);
}
} // namespace fn_002ead20

// ===== 0x2EAF70 AllocateSpuVoice (was 002eaf70_AllocateSpuVoice.cpp) =====
// 0x2EAF70 AllocateSpuVoice(voice): finds a free hardware voice for voice, with interrupts off (0x326E90 /
// 0x326EE0). Hardware voices 0-47 (two cores of 24) are owned through the table at 0x70E5C0 (0 = free); voice
// flags +0x54 bits 0-1 pick core 0 only (1), core 1 only (2) or either. The first free one gets voice as its owner;
// voice +0x30 = its block in the SPU state (gp-0x7350, 0x20 bytes each), the state's byte +0x600 + n = 1, +0x5A = its
// number on the core * 2 | core, +0x5C = its bit, and that bit is set in five of the state's per-core masks
// (+0x630, +0x638, +0x640, +0x648, +0x650; core 1 at +4). With flag 0x20 it also takes a second one (owner 1,
// voice +0x3C = its block), whose bit the game works out as 1 << (n - 24) even on core 0 (a shift of n + 8 there),
// and the flag becomes 0x10 when there is none. Returns voice, or 0 when no voice was free.
// 0x40-byte frame: ra +0, s2 +0x10, s1 +0x20, s0 +0x30.
#include "ps2x_decomp.h"
namespace fn_002eaf70 {
PS2X_DECOMP(0x2EAF70, AllocateSpuVoice, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t voice = reg(ctx, 4);
    Frame f(ctx, 0x40);
    const uint32_t sp = f.at(0);
    uint64_t saved[6]; // s0-s2
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const int slotOf[3] = {0x30, 0x20, 0x10}; // s0..s2
    for (int i = 0; i < 3; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    call(rdram, ctx, runtime, 0x326E90u);

    constexpr uint32_t kOwners = 0x70E5C0u;
    const uint32_t gp = reg(ctx, 28);
    const uint32_t fields = voice + 0x30u; // t2
    uint32_t flags = g.ld32(fields + 0x24u); // t3
    const int32_t first = (flags & 3u) == 2u ? 24 : 0;  // t4
    const int32_t end = (flags & 3u) == 1u ? 24 : 48;   // s1
    // the registers the game leaves for the last call (a0-a3, t0, t1)
    // (a1, a3, t0 and t1 keep what the first call left until the game sets them)
    uint32_t a0 = 0x18, a2 = static_cast<uint32_t>(first);
    uint64_t a1 = reg64(ctx, 5), a3 = reg64(ctx, 7), t0 = reg64(ctx, 8), t1 = reg64(ctx, 9);
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    uint32_t found = 0; // s2
    if (first < end)
    {
        a0 = static_cast<uint32_t>(first) * 2u - 0x30u;
        a1 = sx(kOwners + static_cast<uint32_t>(first) * 4u);
        t0 = 1;
        a3 = 1;
        for (int32_t n = first; n < end; ++n)
        {
            if (g.ld32(kOwners + static_cast<uint32_t>(n) * 4u) != 0)
            {
                a2 = static_cast<uint32_t>(n) + 1u;
                a0 += 2u;
                a1 += 4u;
                continue;
            }
            const uint32_t state = g.ld32(gp - 0x7350u);
            g.st32(kOwners + static_cast<uint32_t>(n) * 4u, voice);
            found = voice;
            g.st32(fields, state + static_cast<uint32_t>(n) * 0x20u);
            g.st8(state + static_cast<uint32_t>(n) + 0x600u, 1);
            if (n < 24)
            {
                g.st8(fields + 0x2Au, static_cast<uint32_t>(n) * 2u);
                g.st32(fields + 0x2Cu, 1u << n);
            }
            else
            {
                g.st8(fields + 0x2Au, (static_cast<uint32_t>(n) * 2u - 0x30u) | 1u);
                g.st32(fields + 0x2Cu, 1u << (n - 24));
            }
            const uint32_t base = g.ld32(gp - 0x7350u);
            const auto core = [&]() { return (g.ld8(fields + 0x2Au) & 1u) * 4u; };
            uint32_t at = base + 0x630u + core();
            t1 = sx(g.ld32(fields + 0x2Cu));
            g.st32(at, g.ld32(at) | static_cast<uint32_t>(t1));
            for (const uint32_t mask : {0x638u, 0x640u, 0x648u, 0x650u})
            {
                const uint32_t c = core();
                a0 = g.ld32(fields + 0x2Cu);
                at = base + mask + c;
                g.st32(at, g.ld32(at) | a0);
                if (mask == 0x638u) a2 = at;
                if (mask == 0x640u) a3 = sx(at);
                if (mask == 0x648u) t0 = sx(at);
                if (mask == 0x650u) a1 = sx(at);
            }
            break;
        }
    }
    if (found != 0 && (flags & 0x20u) != 0)
    {
        // a second voice
        bool second = false; // t3
        a2 = static_cast<uint32_t>(first);
        if (first < end)
        {
            a3 = 1;
            a0 = kOwners + static_cast<uint32_t>(first) * 4u;
            a1 = 4;
            for (int32_t n = first; n < end; ++n)
            {
                if (g.ld32(kOwners + static_cast<uint32_t>(n) * 4u) != 0)
                {
                    a2 = static_cast<uint32_t>(n) + 1u;
                    a0 += 4u;
                    continue;
                }
                g.st32(kOwners + static_cast<uint32_t>(n) * 4u, 1);
                second = true;
                const uint32_t state = g.ld32(gp - 0x7350u);
                g.st32(fields + 0xCu, state + static_cast<uint32_t>(n) * 0x20u);
                g.st8(state + static_cast<uint32_t>(n) + 0x600u, 1);
                const uint32_t base = g.ld32(gp - 0x7350u);
                const uint32_t c = n < 24 ? 0u : 4u; // the core's word
                a1 = c;
                a2 = 1u << ((static_cast<uint32_t>(n) - 24u) & 31u); // (the game's shift: n + 8 on core 0)
                a3 = sx(base + 0x638u + c);
                t1 = sx(base + 0x640u + c);
                t0 = sx(base + 0x648u + c);
                a0 = base + 0x650u + c;
                for (const uint32_t at : {base + 0x630u + c, base + 0x638u + c, base + 0x640u + c, base + 0x648u + c, a0})
                    g.st32(at, g.ld32(at) | a2);
                break;
            }
        }
        flags = second ? 1u : 0u;
        if (!second)
            g.st32(fields + 0x24u, (g.ld32(fields + 0x24u) & 0xFFFFFFDFu) | 0x10u);
    }
    else if (found != 0)
        a2 = static_cast<uint32_t>(first);
    setReg(ctx, 4, a0);
    setReg64(ctx, 5, a1);
    setReg(ctx, 6, a2);
    setReg64(ctx, 7, a3);
    setReg64(ctx, 8, t0);
    setReg64(ctx, 9, t1);
    setReg(ctx, 10, fields);
    setReg(ctx, 11, flags);
    call(rdram, ctx, runtime, 0x326EE0u);
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, ra);
    setReg(ctx, 2, found);
    retVoid(ctx);
}
} // namespace fn_002eaf70

// ===== 0x2EB240 ClaimChannels2EB240 (was 002eb240_ClaimChannels2EB240.cpp) =====
// 0x2EB240 ClaimChannels2EB240 (kind, count, mask): with interrupts off (0x326E90 / 0x326EE0), claims `count` free slots of the 48-word table at
// 0x70E5C0 (kind & 3 = 1: slots 0-23, 2: slots 24-47, else all), marking each 1 and setting its bit in mask[0] (0-23)
// or mask[1] (24-47). Returns 1, or (not enough free) gives back every slot it took, clears the mask and returns 0
#include "decomp_d.h"
namespace fn_002eb240 {
PS2X_DECOMP(0x2EB240, ClaimChannels2EB240, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kind = arg(ctx, 0) & 3, mask = arg(ctx, 2);
    uint32_t count = arg(ctx, 1);
    const uint32_t table = 0x70E5C0u;
    jal(rdram, ctx, runtime, 0x326E90u);
    uint32_t slot = kind != 2 ? 0 : 0x18;
    const uint32_t end = kind == 1 ? 0x18 : 0x30;
    g.st32(mask + 4, 0);
    g.st32(mask + 0, 0);
    uint32_t ok = 1;
    if (count != 0)
    {
        for (; slot < end && count != 0; ++slot)
            if (g.ld32(table + 4 * slot) == 0)
            {
                g.st32(table + 4 * slot, 1);
                if (slot < 0x18)
                    g.st32(mask + 0, g.ld32(mask + 0) | (1u << slot));
                else
                    g.st32(mask + 4, g.ld32(mask + 4) | (1u << (slot - 0x18)));
                --count;
            }
        if (count != 0) // not enough: give them back
        {
            for (uint32_t i = 0; i < 0x18; ++i)
            {
                if (g.ld32(mask + 0) & (1u << i))
                    g.st32(table + 4 * i, 0);
                if (g.ld32(mask + 4) & (1u << i))
                    g.st32(table + 4 * (i + 0x18), 0);
            }
            g.st32(mask + 0, 0);
            ok = 0;
            g.st32(mask + 4, 0);
        }
    }
    jal(rdram, ctx, runtime, 0x326EE0u);
    ret(ctx, ok);
}
} // namespace fn_002eb240

// ===== 0x2EB3B0 ReleaseChannel2EB3B0 (was 002eb3b0_ReleaseChannel2EB3B0.cpp) =====
// 0x2EB3B0 ReleaseChannel2EB3B0 (owner): with interrupts off (0x326E90 / 0x326EE0) finds owner in the 48-slot table at 0x70E5C0 (see
// ClaimChannels2EB240) and frees that slot: a sub-slot +0x3C (an address in the block at gp-0x7350, 32 bytes a slot) has its
// busy byte (+0x600) cleared and its bit taken out of the five mask words +0x630 ... +0x650 (core +4 for slots 24 and up;
// the bit is 1 << ((slot - 24) & 31), so slots below 24 use bits 8-31 as the game shifts). Then the slot's own busy byte
// is cleared, the table entry zeroed and owner +0x5C's bits cleared from the five mask words of core (+0x5A & 1).
// Returns owner, or 0 when it was not in the table
#include "decomp_d.h"
namespace fn_002eb3b0 {
PS2X_DECOMP(0x2EB3B0, ReleaseChannel2EB3B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28), base = gp - 0x7350;
    jal(rdram, ctx, runtime, 0x326E90u);
    uint32_t found = 0;
    for (uint32_t slot = 0; slot < 0x30; ++slot)
    {
        const uint32_t entry = 0x70E5C0u + 4 * slot;
        if (g.ld32(entry) != owner)
            continue;
        const uint32_t sub = g.ld32(owner + 0x3C);
        if (sub != 0)
        {
            const uint32_t block = g.ld32(base), index = (sub - block) >> 5;
            g.st8(block + index + 0x600, 0);
            g.st32(owner + 0x3C, 0);
            const uint32_t masks = g.ld32(base) + (index < 0x18 ? 0 : 4);
            const uint32_t keep = ~(1u << ((index - 0x18) & 31));
            for (uint32_t off = 0x630; off <= 0x650; off += 8)
                g.st32(masks + off, g.ld32(masks + off) & keep);
        }
        g.st8(g.ld32(base) + slot + 0x600, 0);
        g.st32(entry, 0);
        const uint32_t block = g.ld32(base);
        for (uint32_t off = 0x630; off <= 0x650; off += 8)
        {
            const uint32_t word = block + off + ((g.ld8(owner + 0x5A) & 1) << 2);
            g.st32(word, g.ld32(word) & ~g.ld32(owner + 0x5C));
        }
        found = owner;
        break;
    }
    jal(rdram, ctx, runtime, 0x326EE0u);
    ret(ctx, found);
}
} // namespace fn_002eb3b0

// ===== 0x2EB5A0 ClearMaskedStreamSlots (was 002eb5a0_ClearMaskedStreamSlots.cpp) =====
// 0x2EB5A0 ClearMaskedStreamSlots (mask): with interrupts off (0x326E90 .. 0x326EE0), clears each of the 48 words at 0x70E5C0
// whose bit is set in mask (bits 0-23 in mask[0], 24-47 in mask[1])
#include "decomp_d.h"
namespace fn_002eb5a0 {
PS2X_DECOMP(0x2EB5A0, ClearMaskedStreamSlots, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mask = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x326E90u, {mask});
    uint32_t i = 0;
    for (; i < 48; ++i)
    {
        const uint32_t bit = i < 24 ? (1u << i) & g.ld32(mask) : (1u << (i - 24)) & g.ld32(mask + 4);
        if (bit != 0)
            g.st32(0x70E5C0u + i * 4, 0);
    }
    // the loop leaves a0 = 48, a1 just past the table and a2 = 1 when it calls the interrupt switch back on
    jal(rdram, ctx, runtime, 0x326EE0u, {i, 0x70E5C0u + i * 4, 1u});
    retVoid(ctx);
}
} // namespace fn_002eb5a0

// ===== 0x2EB630 Send70E700 (was 002eb630_Send70E700.cpp) =====
// 0x2EB630 Send70E700 (a, b, c, d): returns 0x2D9FD0(0x70E700, 0, b, a, c, d) (t0 = c, t1 = d)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002eb630 {
PS2X_DECOMP(0x2EB630, Send70E700, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2), d = arg(ctx, 3);
    setReg(ctx, 8, c);
    setReg(ctx, 9, d);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2D9FD0u, {0x70E700u, 0u, b, a})), retVoid(ctx));
}
} // namespace fn_002eb630

// ===== 0x2EB670 InitIfNeeded2EB670 (was 002eb670_InitIfNeeded2EB670.cpp) =====
// 0x2EB670 InitIfNeeded2EB670 (): while the word at gp-0x7374 is set, asks 0x2EC0F0 (its own arguments passed through); a 0 answer is
// returned as is. Otherwise (or once it answers non-zero, which also clears the word) it calls 0x2E37C0 on 0x70E700
// and returns that
#include "decomp_d.h"
namespace fn_002eb670 {
PS2X_DECOMP(0x2EB670, InitIfNeeded2EB670, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t flag = reg(ctx, 28) - 0x7374;
    if (g.ld32(flag) != 0)
    {
        jal(rdram, ctx, runtime, 0x2EC0F0u);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        g.st32(flag, 0);
    }
    jal(rdram, ctx, runtime, 0x2E37C0u, {0x70E700u});
    retVoid(ctx); // its v0
}
} // namespace fn_002eb670

// ===== 0x2EB6B0 CreateSoundTypeG (was 002eb6b0_CreateSoundTypeG.cpp) =====
// 0x2EB6B0 CreateSoundTypeG (): t = 0x2E3C58(gp-0x6F98, 0xC, 0x70E700, 0x70E760, t0 = gp-0x6F70, t1 = 0x3080B) (0 gives 0); 0x2EA770(t);
// 0x2E39A0(t, 0x685BB8, 7, 0x685C60, t0 = 6) and h = 0x2EC080() must work (else 0x2E37C0(t) and 0); then 0x2E3DF0(t, h),
// gp-0x7374 = 1 and returns t
#include "decomp_d.h"
namespace fn_002eb6b0 {
PS2X_DECOMP(0x2EB6B0, CreateSoundTypeG, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 8, 0x6BB070u - 0x6F70u);
    setReg(ctx, 9, 0x3080Bu);
    jal(rdram, ctx, runtime, 0x2E3C58u, {g.ld32(0x6BB070u - 0x6F98u), 0xCu, 0x70E700u, 0x70E760u});
    const uint64_t t = reg64(ctx, 2);
    if (t == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 4, t);
    jal(rdram, ctx, runtime, 0x2EA770u);
    setReg64(ctx, 4, t);
    setReg(ctx, 5, 0x685BB8u);
    setReg(ctx, 6, 7);
    setReg(ctx, 7, 0x685C60u);
    setReg(ctx, 8, 6);
    jal(rdram, ctx, runtime, 0x2E39A0u);
    bool ok = reg64(ctx, 2) != 0;
    if (ok)
    {
        jal(rdram, ctx, runtime, 0x2EC080u);
        const uint64_t h = reg64(ctx, 2);
        ok = h != 0;
        setReg64(ctx, 5, h);
        if (ok)
        {
            setReg64(ctx, 4, t);
            jal(rdram, ctx, runtime, 0x2E3DF0u);
            g.st32(0x6BB070u - 0x7374u, 1);
            setReg64(ctx, 2, t);
            retVoid(ctx);
            return;
        }
    }
    setReg64(ctx, 4, t);
    jal(rdram, ctx, runtime, 0x2E37C0u);
    ret(ctx, 0);
}
} // namespace fn_002eb6b0

// ===== 0x2EB768 Run2E8E00Mode2A (was 002eb768_Run2E8E00Mode2A.cpp) =====
// 0x2EB768 Run2E8E00Mode2A (): 1 when the word at gp-0x7358 is already set; else r = 0x321210(), 0x2E8E00(0, 0, 0, 0x2A, t0 = 0,
// t1 = r, t2 = &that word, t3 = 0), 0x321240(), and returns whether the word is set now
#include "decomp_d.h"
namespace fn_002eb768 {
PS2X_DECOMP(0x2EB768, Run2E8E00Mode2A, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t word = reg(ctx, 28) - 0x7358;
    if (g.ld32(word) != 0)
    {
        ret(ctx, 1);
        return;
    }
    jal(rdram, ctx, runtime, 0x321210u);
    const uint64_t r = reg64(ctx, 2);
    setReg64(ctx, 8, 0);
    setReg64(ctx, 9, r);
    setReg(ctx, 10, word);
    setReg64(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x2E8E00u, {0u, 0u, 0u, 0x2Au});
    jal(rdram, ctx, runtime, 0x321240u);
    ret(ctx, g.ld32(word) != 0 ? 1u : 0u);
}
} // namespace fn_002eb768

// ===== 0x2EB7C8 Run2E8E00Mode30 (was 002eb7c8_Run2E8E00Mode30.cpp) =====
// 0x2EB7C8 Run2E8E00Mode30 (x): keeps x in the word at gp-0x7354, r = 0x321210(), then 0x2E8E00(0, 0, 0, 0x30, t0 = 0, t1 = r,
// t2 = x, t3 = 0) and 0x321240(); returns its v0
#include "decomp_d.h"
namespace fn_002eb7c8 {
PS2X_DECOMP(0x2EB7C8, Run2E8E00Mode30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    g.st32(reg(ctx, 28) - 0x7354, arg(ctx, 0));
    jal(rdram, ctx, runtime, 0x321210u);
    const uint64_t r = reg64(ctx, 2);
    setReg64(ctx, 8, 0);
    setReg64(ctx, 9, r);
    setReg64(ctx, 10, sext(g.ld32(reg(ctx, 28) - 0x7354)));
    setReg64(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x2E8E00u, {0u, 0u, 0u, 0x30u});
    jal(rdram, ctx, runtime, 0x321240u);
    retVoid(ctx);
}
} // namespace fn_002eb7c8

// ===== 0x2EB818 SetupStream2EB818 (was 002eb818_SetupStream2EB818.cpp) =====
// 0x2EB818 SetupStream2EB818 (obj, cfg): when obj +0x40 +0x1394 (the buffer) is set: with cfg +0 set, keeps cfg +8 / +4 (+0x1388 / +0x138C),
// allocates (count * 4 + 0x40) bytes through 0x2DC230(.., 1, 0x3080C) at +0x1394, its 64-byte aligned start at +0x1390,
// cfg +0 at +0x1384, then (when the allocation worked) 0x2E8E00(0, 0, 0, 0x16, 0, 0, count * 8, 0) and the busy word
// gp-0x7364 = 1, returning 1. With cfg +0 clear: 0x2E8E00(0, 0, 0, 0x17, 0, 0, 0, 0), waits (0x3215A0(0)) while the
// busy word is set, frees the buffer (0x2DC200) and clears the fields
#include "decomp_d.h"
namespace fn_002eb818 {
PS2X_DECOMP(0x2EB818, SetupStream2EB818, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0) + 0x40, cfg = arg(ctx, 1);
    const uint32_t busy = reg(ctx, 28) - 0x7364;
    if (g.ld32(obj + 0x1394) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(cfg) != 0)
    {
        g.st32(obj + 0x1388, g.ld32(cfg + 8));
        const uint32_t count = g.ld32(cfg + 4);
        g.st32(obj + 0x138C, count);
        const uint32_t buf = jal(rdram, ctx, runtime, 0x2DC230u, {(count << 2) + 0x40, 1, 0x3080Cu});
        g.st32(obj + 0x1394, buf);
        g.st32(obj + 0x1390, (buf + 0x3F) & 0xFFFFFFC0u);
        g.st32(obj + 0x1384, g.ld32(cfg));
        if (buf == 0)
        {
            ret(ctx, 0);
            return;
        }
        jal(rdram, ctx, runtime, 0x2E8E00u, {0, 0, 0, 0x16, 0, 0, g.ld32(obj + 0x138C) << 3, 0});
        g.st32(busy, 1);
        ret(ctx, 1);
        return;
    }
    jal(rdram, ctx, runtime, 0x2E8E00u, {0, 0, 0, 0x17, 0, 0, 0, 0});
    while (g.ld32(busy) != 0)
        jal(rdram, ctx, runtime, 0x3215A0u, {0});
    const uint32_t buf = g.ld32(obj + 0x1394);
    g.st32(obj + 0x1388, 0);
    g.st32(obj + 0x138C, 0);
    if (buf != 0)
        jal(rdram, ctx, runtime, 0x2DC200u, {buf});
    g.st32(obj + 0x1384, 0);
    g.st32(obj + 0x1394, 0);
    g.st32(obj + 0x1390, 0);
    if (buf != 0)
        retVoid(ctx); // 0x2DC200's v0
    else
        ret(ctx, 0); // the busy word just read
}
} // namespace fn_002eb818

// ===== 0x2EB958 Run2E8E00Mode44 (was 002eb958_Run2E8E00Mode44.cpp) =====
// 0x2EB958 Run2E8E00Mode44 (x): r = 0x321210(x), then 0x2E8E00(0, 0, 0, 0x44, t0 = 0, t1 = r,
// t2 = x, t3 = 0) and 0x321240(); returns its v0
#include "decomp_d.h"
namespace fn_002eb958 {
PS2X_DECOMP(0x2EB958, Run2E8E00Mode44, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint64_t x = reg64(ctx, 4);
    jal(rdram, ctx, runtime, 0x321210u);
    const uint64_t r = reg64(ctx, 2);
    setReg64(ctx, 8, 0);
    setReg64(ctx, 9, r);
    setReg64(ctx, 10, x);
    setReg64(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x2E8E00u, {0u, 0u, 0u, 0x44u});
    jal(rdram, ctx, runtime, 0x321240u);
    retVoid(ctx);
}
} // namespace fn_002eb958

// ===== 0x2EB9A8 Run2E8E00Mode46 (was 002eb9a8_Run2E8E00Mode46.cpp) =====
// 0x2EB9A8 Run2E8E00Mode46 (x): r = 0x321210(x), then 0x2E8E00(0, 0, 0, 0x46, t0 = 0, t1 = r,
// t2 = x, t3 = 0) and 0x321240(); returns its v0
#include "decomp_d.h"
namespace fn_002eb9a8 {
PS2X_DECOMP(0x2EB9A8, Run2E8E00Mode46, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint64_t x = reg64(ctx, 4);
    jal(rdram, ctx, runtime, 0x321210u);
    const uint64_t r = reg64(ctx, 2);
    setReg64(ctx, 8, 0);
    setReg64(ctx, 9, r);
    setReg64(ctx, 10, x);
    setReg64(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x2E8E00u, {0u, 0u, 0u, 0x46u});
    jal(rdram, ctx, runtime, 0x321240u);
    retVoid(ctx);
}
} // namespace fn_002eb9a8

// ===== 0x2EB9F8 OpenStreamPort (was 002eb9f8_OpenStreamPort.cpp) =====
// 0x2EB9F8 OpenStreamPort (port): the flags word at gp-0x6F68 + 4 * port; when its 0x1000000 bit is already set, -1; else
// 0x2EDB40(port == 1 ? 0xC : 3) must give that value back, then sets the bit and returns port (else -1)
#include "decomp_d.h"
namespace fn_002eb9f8 {
PS2X_DECOMP(0x2EB9F8, OpenStreamPort, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t port = reg64(ctx, 4);
    const uint32_t flags = 0x6BB070u - 0x6F68u + static_cast<uint32_t>(port) * 4;
    const uint32_t want = static_cast<uint32_t>(port) == 1 ? 0xCu : 3u;
    if ((g.ld32(flags) & 0x1000000u) != 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    jal(rdram, ctx, runtime, 0x2EDB40u, {want});
    if (reg64(ctx, 2) != want)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    g.st32(flags, g.ld32(flags) | 0x1000000u);
    setReg64(ctx, 2, port);
    retVoid(ctx);
}
} // namespace fn_002eb9f8

// ===== 0x2EBA88 ClearBit24AndNotify (was 002eba88_ClearBit24AndNotify.cpp) =====
// 0x2EBA88 ClearBit24AndNotify (i): clears bit 24 of the word i in the table at gp-0x6F68, then 0x2EDB80(n, &word, n, 3) with
// n = 12 for i == 1, else 3
#include "decomp_d.h"
namespace fn_002eba88 {
PS2X_DECOMP(0x2EBA88, ClearBit24AndNotify, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t word = reg(ctx, 28) - 0x6F68 + (arg(ctx, 0) << 2);
    const uint32_t n = (reg64(ctx, 4) ^ 1u) != 0 ? 3u : 12u;
    g.st32(word, g.ld32(word) & 0xFEFFFFFFu);
    jal(rdram, ctx, runtime, 0x2EDB80u, {n, word, n, 3u});
    retVoid(ctx);
}
} // namespace fn_002eba88

// ===== 0x2EBAE0 StopStreaming2EBAE0 (was 002ebae0_StopStreaming2EBAE0.cpp) =====
// 0x2EBAE0 StopStreaming2EBAE0(stream): clears the words at gp-0x7378 / gp-0x737C and three on the frame, sets the
// stream up (SetupStream2EB818 0x2EB818(stream, the three words)), clears stream+0x1418 and queues command 0x12
// (RwaRPCTransfer 0x2E8E00 with all 0). While gp-0x7368 is set it waits (0x3215A0(0)). Bits 0 / 1 of gp-0x6F78 each
// run Call2EE380Mode0 0x2ED880(0x1C0000 / 0x1E0000, 0x20000); then Reset70E890 0x2ED908(); with gp-0x7358 set
// command 0x2C goes out with this thread's id (GetThreadId 0x321210) and gp-0x7358 (RwaRPCTransfer(0, 0, 0, 0x2C, 0,
// id, gp-0x7358, 0)) and the thread sleeps (SleepThread 0x321240); last ShutdownStreaming 0x2E9110() and gp-0x7350 =
// 0. Returns what the last call returns.
// 0x30-byte frame: the words +0..+8, ra +0x10, s0 +0x20. Reached only through a pointer; its funcs2 entry 0x2EBAD8
// starts with two dead instructions of the function before.
#include "ps2x_decomp.h"
namespace fn_002ebae0 {
PS2X_DECOMP(0x2EBAE0, StopStreaming2EBAE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x30);
    const uint32_t sp = f.at(0);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    g.st32(gp - 0x7378u, 0);
    g.st64(sp + 0x20u, s0[0]);
    g.st64(sp + 0x28u, s0[1]);
    g.st64(sp + 0x10u, reg64(ctx, 31));
    setReg64(ctx, 16, stream);
    g.st32(sp, 0);
    g.st32(sp + 4u, 0);
    g.st32(sp + 8u, 0);
    g.st32(gp - 0x737Cu, 0);
    setReg64(ctx, 5, reg64(ctx, 29));
    call(rdram, ctx, runtime, 0x2EB818u);
    g.st32(static_cast<uint32_t>(stream) + 0x1418u, 0);
    const auto transfer = [&](uint32_t command, uint64_t id, uint32_t arg2) {
        setReg(ctx, 4, 0);
        setReg(ctx, 5, 0);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, command);
        setReg(ctx, 8, 0);
        setReg64(ctx, 9, id);
        setReg(ctx, 10, arg2);
        setReg(ctx, 11, 0);
        call(rdram, ctx, runtime, 0x2E8E00u);
    };
    transfer(0x12u, 0, 0);
    while (g.ld32(gp - 0x7368u) != 0)
    {
        setReg(ctx, 4, 0);
        call(rdram, ctx, runtime, 0x3215A0u);
    }
    setReg(ctx, 4, 0x1C0000u);
    if ((g.ld32(gp - 0x6F78u) & 1u) != 0)
    {
        setReg(ctx, 5, 0x20000u);
        call(rdram, ctx, runtime, 0x2ED880u);
    }
    setReg(ctx, 4, 0x1E0000u);
    if ((g.ld32(gp - 0x6F78u) & 2u) != 0)
    {
        setReg(ctx, 5, 0x20000u);
        call(rdram, ctx, runtime, 0x2ED880u);
    }
    call(rdram, ctx, runtime, 0x2ED908u);
    if (g.ld32(gp - 0x7358u) != 0)
    {
        call(rdram, ctx, runtime, 0x321210u);
        transfer(0x2Cu, reg64(ctx, 2), gp - 0x7358u);
        call(rdram, ctx, runtime, 0x321240u);
    }
    call(rdram, ctx, runtime, 0x2E9110u);
    s0[0] = g.ld64(sp + 0x20u);
    s0[1] = g.ld64(sp + 0x28u);
    std::memcpy(&ctx->r[16], s0, sizeof s0);
    setReg64(ctx, 31, g.ld64(sp + 0x10u));
    g.st32(gp - 0x7350u, 0);
    retVoid(ctx);
}
} // namespace fn_002ebae0

// ===== 0x2EBBE8 GetFormat30 (was 002ebbe8_GetFormat30.cpp) =====
// 0x2EBBE8 GetFormat30 (obj, desc): desc = {0x30, 1, 1} (+0, +8, +4 order); returns obj
#include "decomp_d.h"
namespace fn_002ebbe8 {
PS2X_DECOMP(0x2EBBE8, GetFormat30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t desc = arg(ctx, 1);
    g.st32(desc + 0, 0x30);
    g.st32(desc + 8, 1);
    g.st32(desc + 4, 1);
    ret(ctx, arg(ctx, 0));
}
} // namespace fn_002ebbe8

// ===== 0x2EBC08 SetModeBlock698 (was 002ebc08_SetModeBlock698.cpp) =====
// 0x2EBC08 SetModeBlock698 (obj, unused, in): copies a mode block in: obj->+0x698 = in->+0, halfwords +0x69C / +0x69E = in->+4 / +6,
// +0x6A8 = in->+8, +0x6AC = in->+0xC; returns obj
#include "decomp_d.h"
namespace fn_002ebc08 {
PS2X_DECOMP(0x2EBC08, SetModeBlock698, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), in = arg(ctx, 2);
    g.st32(obj + 0x698, g.ld32(in));
    g.st16(obj + 0x69C, g.ld16(in + 4));
    g.st16(obj + 0x69E, g.ld16(in + 6));
    g.st32(obj + 0x6A8, g.ld32(in + 8));
    g.st32(obj + 0x6AC, g.ld32(in + 0xC));
    ret(ctx, obj);
}
} // namespace fn_002ebc08

// ===== 0x2EBC40 GetModeBlock698 (was 002ebc40_GetModeBlock698.cpp) =====
// 0x2EBC40 GetModeBlock698 (obj, unused, out): the reverse of SetModeBlock698: copies the mode block at obj + 0x698 out; returns obj
#include "decomp_d.h"
namespace fn_002ebc40 {
PS2X_DECOMP(0x2EBC40, GetModeBlock698, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 2);
    g.st32(out, g.ld32(obj + 0x698));
    g.st16(out + 4, g.ld16(obj + 0x69C));
    g.st16(out + 6, g.ld16(obj + 0x69E));
    g.st32(out + 8, g.ld32(obj + 0x6A8));
    g.st32(out + 0xC, g.ld32(obj + 0x6AC));
    ret(ctx, obj);
}
} // namespace fn_002ebc40

// ===== 0x2EBC78 SetScaledInt6A0 (was 002ebc78_SetScaledInt6A0.cpp) =====
// 0x2EBC78 SetScaledInt6A0 (obj, unused, &in): obj->+0x6A0 = (int)(*in * scale at gp-0x7D28) (cvt.w.s); returns obj, f0 = the product
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002ebc78 {
PS2X_DECOMP(0x2EBC78, SetScaledInt6A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = mul_s(g.ldf(arg(ctx, 2)), g.ldf(reg(ctx, 28) - 0x7D28));
    g.st32(obj + 0x6A0, static_cast<uint32_t>(cvtws(ctx->f[0])));
    ret(ctx, obj);
}
} // namespace fn_002ebc78

// ===== 0x2EBC98 GetScaledInt6A0 (was 002ebc98_GetScaledInt6A0.cpp) =====
// 0x2EBC98 GetScaledInt6A0 (obj, unused, &out): *out = (float)obj->+0x6A0 / (scale at gp-0x7D24); returns obj, f0 = the value
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002ebc98 {
PS2X_DECOMP(0x2EBC98, GetScaledInt6A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float whole = cvtsw(static_cast<int32_t>(g.ld32(obj + 0x6A0)));
    ctx->f[0] = div_s(whole, g.ldf(reg(ctx, 28) - 0x7D24));
    g.stf(arg(ctx, 2), ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_002ebc98
