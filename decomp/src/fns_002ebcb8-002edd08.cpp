// Hand-written game functions 0x2EBCB8 to 0x2EDD08 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x2EBCB8 SetField1418
//   0x2EBCC8 GetProp1418_2EBCC8
//   0x2EBCD8 Apply2EAD20ReturnSelf
//   0x2EBD08 GetState13E8
//   0x2EBD78 SetProp6A4_2EBD78
//   0x2EBD88 GetProp6A4_2EBD88
//   0x2EBD98 SetStreamBuffer
//   0x2EBED8 SetGlobalPair735C
//   0x2EBF08 ClaimFreeStream
//   0x2EBF98 SendThroughHooks2EBF98
//   0x2EC080 RegisterType70E778
//   0x2EC0F0 Init70E778With2DB230
//   0x2EC110 SetUpCodecClassC
//   0x2EC288 UpdateVoice
//   0x2ECA28 SetVoiceVolume2ECA28
//   0x2ECC38 Send70E7A0
//   0x2ECC70 InitIfNeeded2ECC70
//   0x2ECCB0 CreateSoundTypeH
//   0x2ECDB8 SetHalfRange88
//   0x2ECDF0 InitStreamVoice
//   0x2ECF20 Forward2ECF20To2EB3B0
//   0x2ECF40 GetTypeId17
//   0x2ECF50 SetSubAligned8
//   0x2ECF80 GetSubSize
//   0x2ECFB8 SetVectorProp64_2ECFB8
//   0x2ECFE0 GetVectorProp64_2ECFE0
//   0x2ED008 SetVectorProp70_2ED008
//   0x2ED030 GetVectorProp70_2ED030
//   0x2ED058 SetFloatProp98_2ED058
//   0x2ED068 GetFloatProp98_2ED068
//   0x2ED078 SetFloatProp9C_2ED078
//   0x2ED088 GetFloatProp9C_2ED088
//   0x2ED098 SetFloatProp7CFlag58
//   0x2ED0B8 GetFloatProp7C_2ED0B8
//   0x2ED0C8 SetFloatProp84Flag58
//   0x2ED0E8 GetFloatProp84_2ED0E8
//   0x2ED0F8 SetSubModeFromBool
//   0x2ED118 GetSubModeIsOther
//   0x2ED148 SetSubField18
//   0x2ED168 GetSubField14
//   0x2ED180 SetObjectFlagCallback
//   0x2ED1C0 GetSubFlag1C
//   0x2ED1D8 SetOwner38
//   0x2ED220 GetProp38_2ED220
//   0x2ED230 SetHalfRangeProp88
//   0x2ED260 GetFloatProp88_2ED260
//   0x2ED270 IsFieldA0Zero
//   0x2ED288 SetFloatProp80Flag58
//   0x2ED2A8 GetFloatProp80_2ED2A8
//   0x2ED2B8 RegisterType70E818
//   0x2ED328 Init70E818With2DB230
//   0x2ED348 OpenSoundBuffer
//   0x2ED4C0 WriteSoundData
//   0x2ED730 CreateStreamVoiceType
//   0x2ED7E8 Check70E840With2DDFC8
//   0x2ED828 Save12At686280
//   0x2ED850 Call2EE380Mode1
//   0x2ED880 Call2EE380Mode0
//   0x2ED8B0 InitBuffers70E890
//   0x2ED908 Reset70E890
//   0x2ED948 LookupWithOverride
//   0x2ED9B0 ReleaseWithOverride
//   0x2EDA08 PoolBlockAddress
//   0x2EDA50 SampleCount2EDA50
//   0x2EDB40 ClaimFlagBits
//   0x2EDB80 ReleaseFlagBits
//   0x2EDBC8 ReleaseResource4C
//   0x2EDC28 ReturnFalse2EDC28
//   0x2EDC30 Forward2EDC30To2E9190
//   0x2EDC50 ResetFader
//   0x2EDC80 InitTimer
//   0x2EDCC0 SetFieldCFlag8
//   0x2EDCD8 SetField14Flag40
//   0x2EDCF0 SetField4Flag80
//   0x2EDD08 SetFloat10Unless1

// ===== 0x2EBCB8 SetField1418 (was 002ebcb8_SetField1418.cpp) =====
// 0x2EBCB8 SetField1418 (obj, unused, value): obj->+0x1418 = value; returns obj
#include "decomp_d.h"
namespace fn_002ebcb8 {
PS2X_DECOMP(0x2EBCB8, SetField1418, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 0x1418, arg(ctx, 2));
    ret(ctx, arg(ctx, 0));
}
} // namespace fn_002ebcb8

// ===== 0x2EBCC8 GetProp1418_2EBCC8 (was 002ebcc8_GetProp1418_2EBCC8.cpp) =====
// 0x2EBCC8 GetProp1418_2EBCC8 (obj, unused, &out): *out = obj->+0x1418; returns obj
#include "decomp_d.h"
namespace fn_002ebcc8 {
PS2X_DECOMP(0x2EBCC8, GetProp1418_2EBCC8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(arg(ctx, 2), g.ld32(obj + 0x1418));
    ret(ctx, obj);
}
} // namespace fn_002ebcc8

// ===== 0x2EBCD8 Apply2EAD20ReturnSelf (was 002ebcd8_Apply2EAD20ReturnSelf.cpp) =====
// 0x2EBCD8 Apply2EAD20ReturnSelf (obj, unused, value): calls 0x2EAD20(obj, value, value); returns obj
#include "decomp_d.h"
namespace fn_002ebcd8 {
PS2X_DECOMP(0x2EBCD8, Apply2EAD20ReturnSelf, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2EAD20u, {obj, arg(ctx, 2)});
    ret(ctx, obj);
}
} // namespace fn_002ebcd8

// ===== 0x2EBD08 GetState13E8 (was 002ebd08_GetState13E8.cpp) =====
// 0x2EBD08 GetState13E8 (obj, unused, out): copies the 0x30 bytes at obj + 0x13E8 to out (doublewords, any alignment); returns obj
#include "decomp_d.h"
namespace fn_002ebd08 {
PS2X_DECOMP(0x2EBD08, GetState13E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0) + 0x13E8, out = arg(ctx, 2);
    uint64_t w[4];
    for (uint32_t i = 0; i < 4; ++i)
        w[i] = g.ldu64(obj + 8 * i);
    for (uint32_t i = 0; i < 4; ++i)
        g.stu64(out + 8 * i, w[i]);
    const uint64_t w4 = g.ldu64(obj + 0x20), w5 = g.ldu64(obj + 0x28);
    g.stu64(out + 0x20, w4);
    g.stu64(out + 0x28, w5);
    ret(ctx, arg(ctx, 0));
}
} // namespace fn_002ebd08

// ===== 0x2EBD78 SetProp6A4_2EBD78 (was 002ebd78_SetProp6A4_2EBD78.cpp) =====
// 0x2EBD78 SetProp6A4_2EBD78 (obj, unused, &in): obj->+0x6A4 = *in; returns obj
#include "decomp_d.h"
namespace fn_002ebd78 {
PS2X_DECOMP(0x2EBD78, SetProp6A4_2EBD78, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x6A4, g.ld32(arg(ctx, 2)));
    ret(ctx, obj);
}
} // namespace fn_002ebd78

// ===== 0x2EBD88 GetProp6A4_2EBD88 (was 002ebd88_GetProp6A4_2EBD88.cpp) =====
// 0x2EBD88 GetProp6A4_2EBD88 (obj, unused, &out): *out = obj->+0x6A4; returns obj
#include "decomp_d.h"
namespace fn_002ebd88 {
PS2X_DECOMP(0x2EBD88, GetProp6A4_2EBD88, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(arg(ctx, 2), g.ld32(obj + 0x6A4));
    ret(ctx, obj);
}
} // namespace fn_002ebd88

// ===== 0x2EBD98 SetStreamBuffer (was 002ebd98_SetStreamBuffer.cpp) =====
// 0x2EBD98 SetStreamBuffer(stream, unused, desc): only when the stream already has a buffer (+0x13D4) is anything done.
//   desc +0 set: the record size +0x13C8 = desc +8, the count +0x13CC = desc +4, a new buffer of count * 4 + 0x40
//     bytes from 0x2DC230(size, 1, 0x3080C) at +0x13D4 and 64-aligned at +0x13D0, desc +0 at +0x13C4; when the buffer
//     came back command 0x16 goes out (RwaRPCTransfer 0x2E8E00(0, 0, 0, 0x16, 0, 0, count * 8, 0)) and gp-0x7364 = 1.
//   desc +0 clear: command 0x17 goes out (all 0), it waits while gp-0x7364 is set (0x3215A0(0)), the size and count
//     are cleared, the buffer freed (0x2DC200) when there is one and +0x13C4 / +0x13D4 / +0x13D0 cleared.
// Returns stream. 0x40-byte frame: ra +0, s2..s0 +0x10..+0x30. Reached only through a pointer.
#include "ps2x_decomp.h"
namespace fn_002ebd98 {
PS2X_DECOMP(0x2EBD98, SetStreamBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4), desc = reg64(ctx, 6);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x40);
    const uint32_t sp = f.at(0);
    uint64_t saved[6]; // s0-s2
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    g.st64(sp + 0x20u, saved[2]);
    g.st64(sp + 0x28u, saved[3]);
    g.st64(sp + 0x10u, saved[4]);
    g.st64(sp + 0x18u, saved[5]);
    g.st64(sp + 0x30u, saved[0]);
    g.st64(sp, reg64(ctx, 31));
    const uint32_t s = static_cast<uint32_t>(stream) + 0x40u, d = static_cast<uint32_t>(desc);
    setReg64(ctx, 18, stream);
    setReg(ctx, 16, s);
    const auto finish = [&]() {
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
    };
    if (g.ld32(s + 0x1394u) == 0)
        return finish();
    setReg64(ctx, 17, desc);
    const auto transfer = [&](uint32_t command, uint32_t t2) {
        setReg(ctx, 4, 0);
        setReg(ctx, 5, 0);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, command);
        setReg(ctx, 8, 0);
        setReg(ctx, 9, 0);
        setReg(ctx, 10, t2);
        setReg(ctx, 11, 0);
        call(rdram, ctx, runtime, 0x2E8E00u);
    };
    if (g.ld32(d) != 0)
    {
        g.st32(s + 0x1388u, g.ld32(d + 8u));
        const uint32_t count = g.ld32(d + 4u);
        g.st32(s + 0x138Cu, count);
        setReg(ctx, 4, count * 4u + 0x40u);
        setReg(ctx, 5, 1);
        setReg(ctx, 6, 0x3080Cu);
        call(rdram, ctx, runtime, 0x2DC230u);
        const uint32_t buffer = reg(ctx, 2);
        g.st32(s + 0x1394u, buffer);
        g.st32(s + 0x1390u, (buffer + 0x3Fu) & ~0x3Fu);
        g.st32(s + 0x1384u, g.ld32(d));
        if (buffer == 0)
            return finish();
        transfer(0x16u, g.ld32(s + 0x138Cu) << 3);
        g.st32(gp - 0x7364u, 1);
        return finish();
    }
    transfer(0x17u, 0);
    while (g.ld32(gp - 0x7364u) != 0)
    {
        setReg(ctx, 4, 0);
        call(rdram, ctx, runtime, 0x3215A0u);
    }
    const uint32_t buffer = g.ld32(s + 0x1394u);
    g.st32(s + 0x1388u, 0);
    g.st32(s + 0x138Cu, 0);
    if (buffer != 0)
    {
        setReg(ctx, 4, buffer);
        call(rdram, ctx, runtime, 0x2DC200u);
    }
    g.st32(s + 0x1384u, 0);
    g.st32(s + 0x1394u, 0);
    g.st32(s + 0x1390u, 0);
    finish();
}
} // namespace fn_002ebd98

// ===== 0x2EBED8 SetGlobalPair735C (was 002ebed8_SetGlobalPair735C.cpp) =====
// 0x2EBED8 SetGlobalPair735C (obj, unused, pair): the words at gp-0x735C / gp-0x7360 = pair[0] / pair[1], or both 0 for no pair; returns obj
#include "decomp_d.h"
namespace fn_002ebed8 {
PS2X_DECOMP(0x2EBED8, SetGlobalPair735C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28), pair = arg(ctx, 2);
    if (pair == 0)
    {
        g.st32(gp - 0x7360, 0);
        g.st32(gp - 0x735C, 0);
    }
    else
    {
        const uint32_t first = g.ld32(pair), second = g.ld32(pair + 4);
        g.st32(gp - 0x735C, first);
        g.st32(gp - 0x7360, second);
    }
    ret(ctx, arg(ctx, 0));
}
} // namespace fn_002ebed8

// ===== 0x2EBF08 ClaimFreeStream (was 002ebf08_ClaimFreeStream.cpp) =====
// 0x2EBF08 ClaimFreeStream (x, unused, &out): the first of the gp-0x735C entries in the table at gp-0x7360 that is set and whose
// stream e->+0->+0x20 is of kind 1 or 3 (its +0->+0) and not in use (+0x20 is 0) gets +0x20 = 1; out = that entry (or 0);
// returns x
#include "decomp_d.h"
namespace fn_002ebf08 {
PS2X_DECOMP(0x2EBF08, ClaimFreeStream, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 4);
    const uint32_t out = arg(ctx, 2);
    const uint32_t table = g.ld32(0x6BB070u - 0x7360u);
    const int32_t n = static_cast<int32_t>(g.ld32(0x6BB070u - 0x735Cu));
    uint32_t found = 0;
    for (int32_t i = 0; i < n; ++i)
    {
        const uint32_t e = g.ld32(table + i * 4);
        if (e == 0)
            continue;
        const uint32_t s = g.ld32(g.ld32(e) + 0x20);
        const uint32_t kind = g.ld32(g.ld32(s));
        if ((kind == 3 || kind == 1) && g.ld32(s + 0x20) == 0)
        {
            found = e;
            break;
        }
    }
    if (found != 0)
        g.st32(g.ld32(g.ld32(found) + 0x20) + 0x20, 1);
    g.st32(out, found);
    setReg64(ctx, 2, x);
    retVoid(ctx);
}
} // namespace fn_002ebf08

// ===== 0x2EBF98 SendThroughHooks2EBF98 (was 002ebf98_SendThroughHooks2EBF98.cpp) =====
// 0x2EBF98 SendThroughHooks2EBF98 (hooks, dst, value): when hooks is set, a lookup hook gives a record whose +4 points at a source pointer; when that
// is set, 0x2E8E00(dst, source, value, 4, 0, 0, 0, 0) copies through it. Hook 1: +0x1398 called with (value, +0x139C).
// Without it, hook 2: +0x1384 (only when +0x1390 is set too) called with (value / 4, +0x1388), and then dst must be
// set and 0x3215A0(0) runs first. a2 and the rest go to the hooks as they came in
#include "decomp_d.h"
namespace fn_002ebf98 {
PS2X_DECOMP(0x2EBF98, SendThroughHooks2EBF98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t hooks = arg(ctx, 0), dst = arg(ctx, 1), value = arg(ctx, 2);
    if (hooks == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t first = g.ld32(hooks + 0x1398);
    if (first != 0)
    {
        const uint32_t rec = jal(rdram, ctx, runtime, first, {value, g.ld32(hooks + 0x139C)});
        const uint32_t source = g.ld32(g.ld32(rec + 4));
        if (source != 0)
            jal(rdram, ctx, runtime, 0x2E8E00u, {dst, source, value, 4, 0, 0, 0, 0});
        retVoid(ctx);
        return;
    }
    const uint32_t second = g.ld32(hooks + 0x1384);
    if (second == 0 || g.ld32(hooks + 0x1390) == 0)
    {
        ret(ctx, 0); // v0 is the hook word just read, 0
        return;
    }
    const uint32_t rec = jal(rdram, ctx, runtime, second, {value >> 2, g.ld32(hooks + 0x1388)});
    const uint32_t source = g.ld32(g.ld32(rec + 4));
    if (source != 0 && dst != 0)
    {
        jal(rdram, ctx, runtime, 0x3215A0u, {0});
        jal(rdram, ctx, runtime, 0x2E8E00u, {dst, source, value, 4, 0, 0, 0, 0});
    }
    retVoid(ctx);
}
} // namespace fn_002ebf98

// ===== 0x2EC080 RegisterType70E778 (was 002ec080_RegisterType70E778.cpp) =====
// 0x2EC080 RegisterType70E778 (): sets up the type record at 0x70E778 once: 0 when 0x2DB188(it) says it is done already; else
// 0x2DB148(it, 0x6AFF18, 0) and 0x2DB3F0(it, 0x685CF0, 7, 0x685D80, t0 = 6) (its method tables) and returns it
#include "decomp_d.h"
namespace fn_002ec080 {
PS2X_DECOMP(0x2EC080, RegisterType70E778, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t type = 0x70E778u;
    jal(rdram, ctx, runtime, 0x2DB188u, {type});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2DB148u, {type, 0x6AFF18u, 0u});
    setReg(ctx, 8, 6u);
    jal(rdram, ctx, runtime, 0x2DB3F0u, {type, 0x685CF0u, 7u, 0x685D80u});
    ret(ctx, type);
}
} // namespace fn_002ec080

// ===== 0x2EC0F0 Init70E778With2DB230 (was 002ec0f0_Init70E778With2DB230.cpp) =====
// 0x2EC0F0 Init70E778With2DB230 (...): returns 0x2DB230(0x70E778) (a static object), the other arguments unchanged
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002ec0f0 {
PS2X_DECOMP(0x2EC0F0, Init70E778With2DB230, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2DB230u, {0x70E778u})), retVoid(ctx));
}
} // namespace fn_002ec0f0

// ===== 0x2EC110 SetUpCodecClassC (was 002ec110_SetUpCodecClassC.cpp) =====
// 0x2EC110 SetUpCodecClassC(codec): sets up a codec class record: its id (0x2E3E48(codec, the 16-byte id at
// 0x6AFF50, 0)), the halfword +0x46 = 8, flags +0x40 = 0x80 with log2 of the lowest set bit of 0x30 in the top nibble (the game works that
// out with LowestBitIndex 0x2E1120(0x30) and the bit-length table at 0x5C0300, calling it again for every use, as
// an expanded macro does), the handlers +0x28 0x2ECDF0, +0x30 0x2EC288, +0x34 0x2ECF20, +0x3C 0x2ECF40, +0x2C = 0
// and the halfword +0x44 = 4. Returns 4.
// 0x50-byte frame: ra +0, s3..s0 +0x10..+0x40. Reached only through a pointer.
#include "ps2x_decomp.h"
namespace fn_002ec110 {
PS2X_DECOMP(0x2EC110, SetUpCodecClassC, ps2x_decomp::Calls)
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

    setReg(ctx, 5, 0x6AFF50u);
    setReg(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x2E3E48u);
    g.st16(codec + 0x46u, 8);
    const uint32_t flags = 0x80u;
    g.st32(codec + 0x40u, flags);
    // 1 << LowestBitIndex(0x30), as a halfword (each use calls it again)
    const auto lowBit = [&]() {
        setReg(ctx, 4, 0x30);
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
    g.st32(codec + 0x28u, 0x2ECDF0u);
    g.st32(codec + 0x34u, 0x2ECF20u);
    g.st32(codec + 0x2Cu, 0);
    g.st32(codec + 0x30u, 0x2EC288u);
    g.st32(codec + 0x3Cu, 0x2ECF40u);
    g.st16(codec + 0x44u, 4);
    setReg(ctx, 2, 4);
    std::memcpy(&ctx->r[16], saved, 8 * sizeof(uint64_t));
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
} // namespace fn_002ec110

// ===== 0x2EC288 UpdateVoice (was 002ec288_UpdateVoice.cpp) =====
// 0x2EC288 UpdateVoice(voice): applies a sound voice's pending changes to its hardware record. The voice state
// st = voice + 0x30 (st+0 the hardware record hw, +4 the owner whose +0x20 is the sound system sys, +8 the sound,
// +0xC a second hardware record, +0x14 the pan mode, +0x28 the pending flags).
// With pending flags:
// - 0x40 and a sound: hw+4 = 0x2EDA08(sound+0x4C) (also hw+8 unless 0x200); hw+0x18 = 0 unless 0x80; hw+0x14 =
//   hw+0x18. Unless 1: st+0x4C = the sound's rate (+0x2C, as an unsigned float) and flag 1 is added. st+0x5C =
//   st+0x60 = 1, st+0x64 = 0.5, st+0x70 = bit 1 of sound+0x54. With that bit clear: st+0x68 = 1, st+0x6C =
//   gp-0x7D20, st+0x18 = st+0x1C = 1, st+0x14 = 0, voice+0x58 |= 3, voice+0x7C = st+0x4C, voice+0x84 = st+0x54
//   and 0x2ECDB8(voice) unless flag 4; then st+0x14 = 0 (also with the bit set while sys+0x664 < 4 or st+0x10 is
//   0), else 0x10, or 0x20 when st+0x10 has 0x20 and st+0xC is set (clearing bits 1-2 of its +0x1C);
//   hw+0x1C loses bits 1-2.
// - 0x200: hw+8 += hw+4. 0x100: bit (st+0x2C) set in sys+0x640/+0x648 [st+0x2A & 1] when st+0x50 > 0, else
//   cleared. 1: hw+0xC = (int)(st+0x4C * st+0x5C). 2 or 4: 0x2ECA28(voice).
// - pan mode 0x20: the second record gets hw's +0 / +0xC / +0x10 / +0x1C, and +4 / +8 / +0x14 / +0x18 moved by
//   0x80 when the sound's length (0x2EDA50(sound+0x2C)) is over 0x8C (hw+0x18 capped at length - 0x8C; +0x14
//   wrapped by the length, or length - 0x1C, when it would pass it), else the same values.
// Then (flags cleared, st+0x20 = 0), unless hw+0 is 3 or 1 or st+0x70 is 0: 0x2E27D8(sys+0x13D8, 1, frame,
// frame+0x20, 1) with st+0x34 / +0x40 / +0x68 / +0x6C / 1 gives volume (+0x60, and +0x5C when st+0x24 has 4), pan
// (+0x64) and two more levels. With a pan mode the 0x684600 table (256 floats) gives the left / right levels
// st+0x18 / +0x1C; mode 0x20 also writes the pitch and the packed volumes (level * st+0x54 * st+0x60 *
// gp-0x7D14) of both records; otherwise hw+0x1C bits 1-2 are set from the two levels. Unless mode 0x20:
// voice+0x58 |= 1, voice+0x7C = st+0x4C, 0x2ECA28(voice). Returns voice.
// 0xC0-byte frame: the 0x2E27D8 input +0 and output +0x20, ra +0x40, s6..s0 +0x50..+0xB0.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002ec288 {
namespace
{
void copy12(const ps2x_decomp::Guest &g, uint32_t to, uint32_t from)
{
    const uint64_t xy = g.ld64(from);
    const uint32_t z = g.ld32(from + 8u);
    g.st64(to, xy);
    g.st32(to + 8u, z);
}
}

PS2X_DECOMP(0x2EC288, UpdateVoice, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t voiceReg = reg64(ctx, 4);
    const uint32_t voice = static_cast<uint32_t>(voiceReg);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0xC0);
    const uint32_t sp = f.at(0);
    uint64_t saved[14]; // s0-s6
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[7] = {0xB0u, 0xA0u, 0x90u, 0x80u, 0x70u, 0x60u, 0x50u}; // s0..s6
    for (int i = 0; i < 7; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x40u, reg64(ctx, 31));
    const uint32_t st = voice + 0x30u;
    setReg64(ctx, 20, voiceReg);
    setReg(ctx, 17, st);
    const auto ufloat = [](uint32_t v) {
        if (static_cast<int32_t>(v) >= 0)
            return cvtsw(static_cast<int32_t>(v));
        const float h = cvtsw(static_cast<int32_t>((v >> 1) | (v & 1u)));
        return add_s(h, h);
    };

    const uint32_t owner = g.ld32(st + 4u);
    uint32_t flags = g.ld16(st + 0x28u);
    const uint32_t hw = g.ld32(voice + 0x30u);
    const uint32_t sys = g.ld32(owner + 0x20u);
    setReg(ctx, 18, hw);
    setReg(ctx, 21, sys);
    if (flags != 0)
    {
        const uint32_t sound = g.ld32(st + 8u);
        const uint32_t soundLen = sound + 0x2Cu;
        setReg(ctx, 16, sound);
        setReg(ctx, 22, soundLen);
        setReg(ctx, 19, flags);
        if ((flags & 0x40u) != 0 && sound != 0)
        {
            setReg(ctx, 4, g.ld32(sound + 0x4Cu));
            call(rdram, ctx, runtime, 0x2EDA08u);
            const uint32_t addr = reg(ctx, 2);
            setReg(ctx, 4, addr);
            g.st32(g.ld32(voice + 0x30u) + 4u, addr);
            if ((flags & 0x200u) == 0)
                g.st32(g.ld32(voice + 0x30u) + 8u, addr);
            if ((flags & 0x80u) == 0)
                g.st32(g.ld32(voice + 0x30u) + 0x18u, 0);
            {
                const uint32_t h = g.ld32(voice + 0x30u);
                g.st32(h + 0x14u, g.ld32(h + 0x18u));
            }
            if ((flags & 1u) == 0)
            {
                ctx->f[0] = ufloat(g.ld32(sound + 0x2Cu));
                g.stf(st + 0x4Cu, ctx->f[0]);
                flags |= 1u;
                setReg(ctx, 19, flags);
            }
            ctx->f[12] = 0.5f;
            g.stf(st + 0x5Cu, 1.0f);
            g.stf(st + 0x60u, 1.0f);
            g.stf(st + 0x64u, 0.5f);
            const uint32_t looped = (static_cast<int32_t>(g.ld32(sound + 0x54u)) >> 1) & 1u;
            g.st32(st + 0x70u, looped);
            bool panCheck = true;
            if (looped == 0)
            {
                ctx->f[0] = g.ldf(gp - 0x7D20u);
                g.stf(st + 0x68u, 1.0f);
                g.stf(st + 0x6Cu, ctx->f[0]);
                g.stf(st + 0x18u, 1.0f);
                g.stf(st + 0x1Cu, 1.0f);
                g.st32(st + 0x14u, 0);
                const uint16_t bits = static_cast<uint16_t>(g.ld16(voice + 0x58u) | 1u);
                g.st16(voice + 0x58u, bits);
                ctx->f[0] = g.ldf(st + 0x4Cu);
                g.stf(voice + 0x7Cu, ctx->f[0]);
                g.st16(voice + 0x58u, static_cast<uint16_t>(bits | 2u));
                ctx->f[0] = g.ldf(st + 0x54u);
                g.stf(voice + 0x84u, ctx->f[0]);
                if ((flags & 4u) == 0)
                {
                    setReg64(ctx, 4, voiceReg);
                    call(rdram, ctx, runtime, 0x2ECDB8u);
                }
                panCheck = g.ld32(st + 0x70u) != 0;
            }
            if (!panCheck || static_cast<int32_t>(g.ld32(sys + 0x664u)) < 4)
            {
                g.st32(st + 0x14u, 0);
            }
            else
            {
                const uint32_t mode = g.ld32(st + 0x10u);
                if (mode == 0)
                {
                    g.st32(st + 0x14u, 0);
                }
                else
                {
                    g.st32(st + 0x14u, 0x10u);
                    if ((mode & 0x20u) != 0)
                    {
                        const uint32_t other = g.ld32(st + 0xCu);
                        setReg(ctx, 4, other);
                        if (other != 0)
                        {
                            g.st32(st + 0x14u, 0x20u);
                            g.st32(other + 0x1Cu, g.ld32(other + 0x1Cu) & 0xFFFFFFF9u);
                        }
                    }
                }
            }
            g.st32(hw + 0x1Cu, g.ld32(hw + 0x1Cu) & 0xFFFFFFF9u);
        }
        if ((flags & 0x200u) != 0)
        {
            const uint32_t h = g.ld32(st);
            g.st32(h + 8u, g.ld32(h + 8u) + g.ld32(h + 4u));
        }
        if ((flags & 0x100u) != 0)
        {
            ctx->f[0] = g.ldf(st + 0x50u);
            const uint32_t half = (g.ld8(st + 0x2Au) & 1u) * 4u;
            const uint32_t mask = g.ld32(st + 0x2Cu);
            if (lt_s(0.0f, ctx->f[0]))
            {
                const uint32_t a = sys + 0x640u + half, b = sys + 0x648u + half;
                g.st32(a, g.ld32(a) | mask);
                g.st32(b, g.ld32(b) | mask);
                setReg(ctx, 4, a);
                setReg(ctx, 5, b);
                setReg(ctx, 6, mask);
            }
            else
            {
                const uint32_t a = sys + 0x640u + half, b = sys + 0x648u + half;
                g.st32(a, g.ld32(a) & ~mask);
                g.st32(b, g.ld32(b) & ~mask);
                setReg(ctx, 5, a);
                setReg(ctx, 4, b);
                setReg(ctx, 6, ~mask);
            }
        }
        if ((flags & 1u) != 0)
        {
            ctx->f[0] = mul_s(g.ldf(st + 0x4Cu), g.ldf(st + 0x5Cu));
            g.st32(g.ld32(st) + 0xCu, static_cast<uint32_t>(cvtws(ctx->f[0])));
        }
        if ((flags & 6u) != 0)
        {
            setReg64(ctx, 4, voiceReg);
            call(rdram, ctx, runtime, 0x2ECA28u);
        }
        if (g.ld32(st + 0x14u) == 0x20u)
        {
            const uint32_t other = g.ld32(st + 0xCu);
            setReg(ctx, 16, other);
            setReg(ctx, 4, soundLen);
            call(rdram, ctx, runtime, 0x2EDA50u);
            const uint32_t length = reg(ctx, 2);
            g.st32(other, g.ld32(hw));
            g.st32(other + 0xCu, g.ld32(hw + 0xCu));
            g.st32(other + 0x10u, g.ld32(hw + 0x10u));
            g.st32(other + 0x1Cu, g.ld32(hw + 0x1Cu));
            if (length < 0x8Du)
            {
                g.st32(other + 4u, g.ld32(hw + 4u));
                g.st32(other + 8u, g.ld32(hw + 8u));
                g.st32(other + 0x14u, g.ld32(hw + 0x14u));
                g.st32(other + 0x18u, g.ld32(hw + 0x18u));
            }
            else
            {
                g.st32(other + 4u, g.ld32(hw + 4u) + 0x80u);
                const uint32_t limit = length - 0x8Cu;
                g.st32(other + 8u, g.ld32(hw + 8u) + 0x80u);
                if (limit < g.ld32(hw + 0x18u))
                    g.st32(hw + 0x18u, limit);
                g.st32(other + 0x18u, g.ld32(hw + 0x18u) + 0x80u);
                const uint32_t pos = g.ld32(hw + 0x14u) + 0x80u;
                g.st32(other + 0x14u, pos);
                if (!(pos < length))
                    g.st32(other + 0x14u, (g.ld32(hw + 0x1Cu) & 1u) != 0 ? pos - length : length - 0x1Cu);
            }
        }
        g.st16(st + 0x28u, 0);
    }

    // Volume and pan.
    g.st32(st + 0x20u, 0);
    const uint32_t state = g.ld32(hw);
    if (state != 3u && state != 1u && g.ld32(st + 0x70u) != 0)
    {
        const float level0 = g.ldf(st + 0x68u), level1 = g.ldf(st + 0x6Cu);
        copy12(g, sp, st + 0x34u);
        copy12(g, sp + 0xCu, st + 0x40u);
        g.stf(sp + 0x18u, level0);
        g.stf(sp + 0x1Cu, level1);
        g.stf(sp + 0x24u, 1.0f);
        setReg(ctx, 4, sys + 0x13D8u);
        setReg(ctx, 5, 1);
        setReg(ctx, 6, sp);
        setReg(ctx, 7, sp + 0x20u);
        setReg(ctx, 8, 1);
        call(rdram, ctx, runtime, 0x2E27D8u);
        ctx->f[0] = g.ldf(sp + 0x20u);
        g.stf(st + 0x60u, ctx->f[0]);
        if ((g.ld32(st + 0x24u) & 4u) != 0)
        {
            ctx->f[0] = g.ldf(sp + 0x24u);
            g.stf(st + 0x5Cu, ctx->f[0]);
        }
        const float pan = g.ldf(sp + 0x28u);
        const uint32_t mode = g.ld32(st + 0x14u);
        g.stf(st + 0x64u, pan);
        ctx->f[0] = g.ldf(sp + 0x2Cu);
        const float other1 = g.ldf(sp + 0x34u);
        if (mode != 0)
        {
            const float k255 = fbits(0x437F0000u);
            const int32_t i0 = cvtws(mul_s(ctx->f[0], k255));
            const int32_t i1 = cvtws(mul_s(other1, k255));
            const int32_t i2 = cvtws(mul_s(pan, k255));
            const uint32_t table = 0x684600u;
            const auto T = [&](int32_t i) { return g.ldf(table + static_cast<uint32_t>(i) * 4u); };
            if ((mode & 0x20u) != 0)
            {
                const float shifted = mul_s(add_s(mul_s(pan, g.ldf(gp - 0x7D1Cu)), g.ldf(gp - 0x7D18u)), k255);
                const float left = mul_s(T(i2), T(i0));
                const float far0 = T(0xFF - i0);
                const int32_t idx = cvtws(shifted);
                const uint32_t other = g.ld32(st + 0xCu);
                const float pitchF = mul_s(g.ldf(st + 0x4Cu), g.ldf(st + 0x5Cu));
                const float backR = T(0xFF - idx), backL = T(idx);
                g.stf(st + 0x18u, left);
                const int32_t pitch = cvtws(pitchF);
                const float scale = g.ldf(gp - 0x7D14u);
                const float right = mul_s(T(0xFF - i2), T(i0));
                const float l2 = mul_s(backL, far0);
                const float r2 = mul_s(neg_s(backR), far0);
                g.stf(st + 0x1Cu, right);
                g.st32(hw + 0xCu, static_cast<uint32_t>(pitch));
                g.st32(other + 0xCu, static_cast<uint32_t>(pitch));
                const float gain = mul_s(g.ldf(st + 0x54u), g.ldf(st + 0x60u));
                const float vl = mul_s(mul_s(g.ldf(st + 0x18u), gain), scale);
                const float vr = mul_s(mul_s(g.ldf(st + 0x1Cu), gain), scale);
                const float vl2 = mul_s(mul_s(l2, gain), scale);
                const float vr2 = mul_s(mul_s(r2, gain), scale);
                const int32_t il = cvtws(vl), ir = cvtws(vr), il2 = cvtws(vl2), ir2 = cvtws(vr2);
                g.st32(hw + 0x10u, static_cast<uint32_t>(ir) | (static_cast<uint32_t>(il) << 16));
                g.st32(other + 0x10u, static_cast<uint32_t>(ir2) | (static_cast<uint32_t>(il2) << 16));
                std::memcpy(&ctx->f[0], &ir2, 4);
            }
            else
            {
                const bool near0 = i0 < 0x80;
                const int32_t j = near0 ? i0 : 0xFF - i0;
                g.stf(st + 0x18u, mul_s(T(i2), T(j)));
                ctx->f[0] = mul_s(T(0xFF - i2), T(j));
                g.stf(st + 0x1Cu, ctx->f[0]);
                const uint32_t bits = g.ld32(hw + 0x1Cu);
                const uint32_t m = bits & 6u;
                const uint32_t a0 = (m == 4u || m == 2u) ? 1u : m;
                uint32_t t0 = 0, t1 = 0;
                if (i1 < 0x80)
                {
                    if (near0)
                        t1 = a0 != 0 ? 1u : 0u;
                    else
                        t0 = 1;
                }
                else
                {
                    if (near0)
                        t1 = 1;
                    else
                        t0 = a0 == 0 ? 1u : 0u;
                }
                const bool leftLess = t0 != 0 || t1 != 0 ? lt_s(g.ldf(st + 0x18u), g.ldf(st + 0x1Cu)) : false;
                if (t0 != 0)
                {
                    if (leftLess)
                        g.st32(hw + 0x1Cu, (bits & 2u) == 0 ? (bits | 4u) : (bits & 0xFFFFFFFBu));
                    else
                        g.st32(hw + 0x1Cu, (bits & 4u) != 0 ? (bits & 0xFFFFFFFDu) : (bits | 2u));
                }
                else if (t1 != 0)
                {
                    if (leftLess)
                        g.st32(hw + 0x1Cu, (bits & 2u) == 0 ? (bits & 0xFFFFFFFBu) : (bits | 4u));
                    else
                        g.st32(hw + 0x1Cu, (bits & 4u) != 0 ? (bits | 2u) : (bits & 0xFFFFFFFDu));
                }
                setReg(ctx, 5, bits);
                setReg(ctx, 6, near0 ? 1u : 0u);
                setReg(ctx, 7, static_cast<uint32_t>(i2));
                setReg(ctx, 8, t0);
                setReg(ctx, 9, t1);
                setReg(ctx, 10, static_cast<uint32_t>(i1));
            }
        }
        if ((g.ld32(st + 0x14u) & 0x20u) == 0)
        {
            g.st16(voice + 0x58u, static_cast<uint16_t>(g.ld16(voice + 0x58u) | 1u));
            ctx->f[0] = g.ldf(st + 0x4Cu);
            g.stf(voice + 0x7Cu, ctx->f[0]);
            setReg64(ctx, 4, voiceReg);
            call(rdram, ctx, runtime, 0x2ECA28u);
        }
    }
    setReg64(ctx, 2, voiceReg);
    for (int i = 0; i < 7; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp + 0x40u));
    retVoid(ctx);
}
} // namespace fn_002ec288

// ===== 0x2ECA28 SetVoiceVolume2ECA28 (was 002eca28_SetVoiceVolume2ECA28.cpp) =====
// 0x2ECA28 SetVoiceVolume2ECA28 (sound): writes the left / right volume word of a voice (sound +0x20 -> the voice v; v +0 the channel, whose +0x10
// gets (right) | (left << 16)). The level is v +0x54 * v +0x60. With +0x14 bits 3-4 the two levels +0x18 / +0x1C are used
// as they are (scaled by the float at gp-0x7D10); with bit 5 nothing is written; else the pan (+0x64 when +0x70 is set,
// else +0x58) is centred, scaled by the output mode (+4 -> +0x20 -> +0x664: 2 none, 3 by gp-0x7D0C) and split into right
// = pan + 0.5 and left = 1 - right, each through the game's table square root (exponent halved, mantissa from the s16
// table at 0x684400), scaled by gp-0x7D08. The float to int conversions truncate
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002eca28 {
PS2X_DECOMP(0x2ECA28, SetVoiceVolume2ECA28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t voice = g.ld32(arg(ctx, 0) + 0x20), gp = reg(ctx, 28);
    const uint32_t flags = g.ld32(voice + 0x14), channel = g.ld32(voice + 0);
    float *const f = ctx->f;
    f[0] = g.ldf(voice + 0x54);
    const float level = mul_s(f[0], g.ldf(voice + 0x60));
    uint32_t left, right;
    if (flags & 0x18)
    {
        const float k = g.ldf(gp - 0x7D10);
        left = static_cast<uint32_t>(cvtws(mul_s(mul_s(g.ldf(voice + 0x18), level), k)));
        right = static_cast<uint32_t>(cvtws(mul_s(mul_s(g.ldf(voice + 0x1C), level), k)));
        f[0] = std::bit_cast<float>(right);
    }
    else if (flags & 0x20)
    {
        ret(ctx, flags & 0x20);
        return;
    }
    else
    {
        float pan = sub_s(g.ldf(voice + (g.ld32(voice + 0x70) != 0 ? 0x64 : 0x58)), 0.5f);
        const uint32_t mode = g.ld32(g.ld32(g.ld32(voice + 4) + 0x20) + 0x664);
        if (mode == 2)
            pan = mul_s(pan, 0.0f);
        else if (mode == 3)
            pan = mul_s(pan, g.ldf(gp - 0x7D0C));
        const float r = add_s(pan, 0.5f), l = sub_s(1.0f, r);
        // the game's square root: halve the exponent, take the mantissa's root from the table at 0x684400
        auto root = [&](uint32_t bits) {
            const uint32_t e = (bits >> 23) - 0x7F;
            uint32_t m = bits & 0x7FFFFF;
            const int32_t eh = static_cast<int32_t>(e << 16);
            if (e & 1)
                m |= 0x800000;
            const uint32_t t = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(0x684400u + ((m >> 16) << 1)))));
            return (t << 16) | (static_cast<uint32_t>((eh >> 17) + 0x7F) << 23);
        };
        const uint32_t lb = eq_s(l, 0.0f) ? std::bit_cast<uint32_t>(l) : root(std::bit_cast<uint32_t>(l));
        const uint32_t rb = eq_s(r, 0.0f) ? std::bit_cast<uint32_t>(r) : root(std::bit_cast<uint32_t>(r));
        const float k = g.ldf(gp - 0x7D08);
        const float lv = mul_s(mul_s(std::bit_cast<float>(lb), level), k);
        f[0] = mul_s(mul_s(std::bit_cast<float>(rb), level), k);
        left = static_cast<uint32_t>(cvtws(lv));
        right = static_cast<uint32_t>(cvtws(f[0]));
    }
    g.st32(channel + 0x10, right | (left << 16));
    ret(ctx, left << 16);
}
} // namespace fn_002eca28

// ===== 0x2ECC38 Send70E7A0 (was 002ecc38_Send70E7A0.cpp) =====
// 0x2ECC38 Send70E7A0 (a, b, c, d, e): returns 0x2D9FD0(0x70E7A0, a, c, b, d, e) (t0 = d, t1 = e; t2 = d as the game leaves it)
// for the static object at 0x70E7A0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002ecc38 {
PS2X_DECOMP(0x2ECC38, Send70E7A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2), d = arg(ctx, 3), e = reg(ctx, 8);
    setReg(ctx, 10, d);
    setReg(ctx, 9, e);
    setReg(ctx, 8, d);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2D9FD0u, {0x70E7A0u, a, c, b})), retVoid(ctx));
}
} // namespace fn_002ecc38

// ===== 0x2ECC70 InitIfNeeded2ECC70 (was 002ecc70_InitIfNeeded2ECC70.cpp) =====
// 0x2ECC70 InitIfNeeded2ECC70 (): while the word at gp-0x734C is set, asks 0x2ED328 (its own arguments passed through); a 0 answer is
// returned as is. Otherwise (or once it answers non-zero, which also clears the word) it calls 0x2E37C0 on 0x70E7A0
// and returns that
#include "decomp_d.h"
namespace fn_002ecc70 {
PS2X_DECOMP(0x2ECC70, InitIfNeeded2ECC70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t flag = reg(ctx, 28) - 0x734C;
    if (g.ld32(flag) != 0)
    {
        jal(rdram, ctx, runtime, 0x2ED328u);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        g.st32(flag, 0);
    }
    jal(rdram, ctx, runtime, 0x2E37C0u, {0x70E7A0u});
    retVoid(ctx); // its v0
}
} // namespace fn_002ecc70

// ===== 0x2ECCB0 CreateSoundTypeH (was 002eccb0_CreateSoundTypeH.cpp) =====
// 0x2ECCB0 CreateSoundTypeH (): t = 0x2E3C58(0x2E3E90(0, 0x6AFE00, 0), 0xC, 0x70E7A0, 0x70E800, t0 = gp-0x6F60, t1 = 0x3080D) (0 gives 0);
// 0x2EC110(t); 0x2E39A0(t, 0x685DF8, 13, 0x685F30, t0 = 14) and h = 0x2ED2B8() must work (else 0x2E37C0(t) and 0); then
// 0x2E3DF0(t, h), gp-0x734C = 1 and returns t
#include "decomp_d.h"
namespace fn_002eccb0 {
PS2X_DECOMP(0x2ECCB0, CreateSoundTypeH, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    jal(rdram, ctx, runtime, 0x2E3E90u, {0u, 0x6AFE00u, 0u});
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, 0xC);
    setReg(ctx, 6, 0x70E7A0u);
    setReg(ctx, 7, 0x70E800u);
    setReg(ctx, 8, 0x6BB070u - 0x6F60u);
    setReg(ctx, 9, 0x3080Du);
    jal(rdram, ctx, runtime, 0x2E3C58u);
    const uint64_t t = reg64(ctx, 2);
    if (t == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 4, t);
    jal(rdram, ctx, runtime, 0x2EC110u);
    setReg64(ctx, 4, t);
    setReg(ctx, 5, 0x685DF8u);
    setReg(ctx, 6, 0xD);
    setReg(ctx, 7, 0x685F30u);
    setReg(ctx, 8, 0xE);
    jal(rdram, ctx, runtime, 0x2E39A0u);
    bool ok = reg64(ctx, 2) != 0;
    if (ok)
    {
        jal(rdram, ctx, runtime, 0x2ED2B8u);
        const uint64_t h = reg64(ctx, 2);
        ok = h != 0;
        setReg64(ctx, 5, h);
        if (ok)
        {
            setReg64(ctx, 4, t);
            jal(rdram, ctx, runtime, 0x2E3DF0u);
            g.st32(0x6BB070u - 0x734Cu, 1);
            setReg64(ctx, 2, t);
            retVoid(ctx);
            return;
        }
    }
    setReg64(ctx, 4, t);
    jal(rdram, ctx, runtime, 0x2E37C0u);
    ret(ctx, 0);
}
} // namespace fn_002eccb0

// ===== 0x2ECDB8 SetHalfRange88 (was 002ecdb8_SetHalfRange88.cpp) =====
// 0x2ECDB8 SetHalfRange88 (obj, x f12): obj->+0x88 = x * 0.5 + 0.5 (a -1..1 value mapped to 0..1) and flag 4 set in the halfword
// obj->+0x58; v0 = the new flags, f0 = 0.5
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002ecdb8 {
PS2X_DECOMP(0x2ECDB8, SetHalfRange88, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float half = fbits(0x3F000000u);
    ctx->f[0] = half;
    const uint32_t flags = g.ld16(obj + 0x58) | 4u;
    const float scaled = mul_s(farg(ctx, 0), half);
    g.st16(obj + 0x58, static_cast<uint16_t>(flags));
    ctx->f[12] = add_s(scaled, half);
    g.stf(obj + 0x88, ctx->f[12]);
    ret(ctx, flags);
}
} // namespace fn_002ecdb8

// ===== 0x2ECDF0 InitStreamVoice (was 002ecdf0_InitStreamVoice.cpp) =====
// 0x2ECDF0 InitStreamVoice(object, a1, desc): object +0x34 = a1, +0x3C = 0 and +0x54 = desc +0, then 0x2EAF70 (the
// arguments as they came). When it returns 0 so does this. Otherwise with the record at object +0x30:
//   +0x38 / +0xA0 / +0x44 / +0x50 = 0, the half +0x58 = 0, +0x40 = desc +0 & 0x38, +0x7C = gp-0x7D04, +0x94 / +0x88 =
//   0.5, +0x98 / +0x84 / +0x80 / +0x8C / +0x90 / +0x48 / +0x4C = 1.0, +0x9C = gp-0x7D00;
//   12 bytes on the frame cleared (0x3124F4(frame, 0, 12)) and copied to +0x64 and +0x70;
//   the record: +0 = 3, +0xC = 0x5622, +0x10 = 0x40004000, +4 / +8 / +0x14 / +0x18 / +0x1C = 0.
// Returns object. 0x50-byte frame: the 12 bytes +0, ra +0x10, s2..s0 +0x20..+0x40. Reached only through a pointer;
// its funcs2 entry 0x2ECDE0 starts with four dead instructions of the function before.
#include "ps2x_decomp.h"
namespace fn_002ecdf0 {
PS2X_DECOMP(0x2ECDF0, InitStreamVoice, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4);
    const uint32_t a1 = reg(ctx, 5), desc = reg(ctx, 6), gp = reg(ctx, 28);
    Frame f(ctx, 0x50);
    const uint32_t sp = f.at(0);
    uint64_t saved[6]; // s0-s2
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    g.st64(sp + 0x20u, saved[4]);
    g.st64(sp + 0x28u, saved[5]);
    g.st64(sp + 0x30u, saved[2]);
    g.st64(sp + 0x38u, saved[3]);
    g.st64(sp + 0x40u, saved[0]);
    g.st64(sp + 0x48u, saved[1]);
    g.st64(sp + 0x10u, reg64(ctx, 31));
    const uint32_t o = static_cast<uint32_t>(object), v = o + 0x30u;
    setReg64(ctx, 18, object);
    setReg(ctx, 17, v);
    g.st32(v + 4u, a1);
    const uint32_t kind = g.ld32(desc);
    g.st32(v + 0xCu, 0);
    g.st32(v + 0x24u, kind);
    call(rdram, ctx, runtime, 0x2EAF70u);
    const auto finish = [&](uint64_t result) {
        setReg64(ctx, 2, result);
        saved[0] = g.ld64(sp + 0x40u);
        saved[1] = g.ld64(sp + 0x48u);
        saved[2] = g.ld64(sp + 0x30u);
        saved[3] = g.ld64(sp + 0x38u);
        saved[4] = g.ld64(sp + 0x20u);
        saved[5] = g.ld64(sp + 0x28u);
        std::memcpy(&ctx->r[16], saved, sizeof saved);
        setReg64(ctx, 31, g.ld64(sp + 0x10u));
        retVoid(ctx);
    };
    if (reg(ctx, 2) == 0)
    {
        setReg64(ctx, 4, reg64(ctx, 29));
        return finish(0);
    }
    const uint32_t flags = g.ld32(v + 0x24u);
    const uint32_t record = g.ld32(o + 0x30u);
    setReg(ctx, 16, record);
    const uint32_t one = 0x3F800000u, half = 0x3F000000u;
    g.st32(v + 8u, 0);
    g.st32(v + 0x70u, 0);
    g.st32(v + 0x14u, 0);
    g.st32(v + 0x20u, 0);
    g.st16(v + 0x28u, 0);
    g.st32(v + 0x10u, flags & 0x38u);
    g.st32(v + 0x4Cu, g.ld32(gp - 0x7D04u));
    g.st32(v + 0x64u, half);
    g.st32(v + 0x68u, one);
    g.st32(v + 0x6Cu, g.ld32(gp - 0x7D00u));
    g.st32(v + 0x54u, one);
    g.st32(v + 0x50u, one);
    g.st32(v + 0x58u, half);
    g.st32(v + 0x5Cu, one);
    g.st32(v + 0x60u, one);
    g.st32(v + 0x18u, one);
    g.st32(v + 0x1Cu, one);
    setReg64(ctx, 4, reg64(ctx, 29));
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 12);
    call(rdram, ctx, runtime, 0x3124F4u);
    for (uint32_t to : {o + 0x64u, o + 0x70u})
    {
        for (uint32_t i = 0; i < 8u; ++i)
            g.st8(to + i, g.ld8(sp + i));
        g.st32(to + 8u, g.ld32(sp + 8u));
    }
    g.st32(record, 3);
    g.st32(record + 0xCu, 0x5622u);
    g.st32(record + 0x10u, 0x40004000u);
    g.st32(record + 0x1Cu, 0);
    g.st32(record + 4u, 0);
    g.st32(record + 8u, 0);
    g.st32(record + 0x14u, 0);
    g.st32(record + 0x18u, 0);
    finish(object);
}
} // namespace fn_002ecdf0

// ===== 0x2ECF20 Forward2ECF20To2EB3B0 (was 002ecf20_Forward2ECF20To2EB3B0.cpp) =====
// 0x2ECF20 Forward2ECF20To2EB3B0 (...): calls 0x2EB3B0 with the same arguments and returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002ecf20 {
PS2X_DECOMP(0x2ECF20, Forward2ECF20To2EB3B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2EB3B0u)), retVoid(ctx));
}
} // namespace fn_002ecf20

// ===== 0x2ECF40 GetTypeId17 (was 002ecf40_GetTypeId17.cpp) =====
// 0x2ECF40 GetTypeId17 (obj, &out): *out = 0x17 (a type id); returns obj
#include "decomp_d.h"
namespace fn_002ecf40 {
PS2X_DECOMP(0x2ECF40, GetTypeId17, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 1), 0x17);
    ret(ctx, arg(ctx, 0));
}
} // namespace fn_002ecf40

// ===== 0x2ECF50 SetSubAligned8 (was 002ecf50_SetSubAligned8.cpp) =====
// 0x2ECF50 SetSubAligned8 (obj, unused, &in): obj->+0x30->+8 = *in rounded down to 16, then flag 0x200 set in the halfword
// obj->+0x58; returns obj
#include "decomp_d.h"
namespace fn_002ecf50 {
PS2X_DECOMP(0x2ECF50, SetSubAligned8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t value = g.ld32(arg(ctx, 2)) & ~0xFu;
    const uint32_t sub = g.ld32(obj + 0x30);
    g.st32(sub + 8, value);
    g.st16(obj + 0x58, g.ld16(obj + 0x58) | 0x200);
    ret(ctx, obj);
}
} // namespace fn_002ecf50

// ===== 0x2ECF80 GetSubSize (was 002ecf80_GetSubSize.cpp) =====
// 0x2ECF80 GetSubSize (obj, unused, &out): sub = obj->+0x30; *out = sub->+8 when flag 0x200 of the halfword obj->+0x58 is set,
// else sub->+8 - sub->+4; returns obj
#include "decomp_d.h"
namespace fn_002ecf80 {
PS2X_DECOMP(0x2ECF80, GetSubSize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const bool aligned = (g.ld16(obj + 0x58) & 0x200) != 0;
    const uint32_t sub = g.ld32(obj + 0x30);
    uint32_t size;
    if (aligned)
        size = g.ld32(sub + 8);
    else
    {
        const uint32_t start = g.ld32(sub + 4);
        size = g.ld32(sub + 8) - start;
    }
    g.st32(arg(ctx, 2), size);
    ret(ctx, obj);
}
} // namespace fn_002ecf80

// ===== 0x2ECFB8 SetVectorProp64_2ECFB8 (was 002ecfb8_SetVectorProp64_2ECFB8.cpp) =====
// 0x2ECFB8 SetVectorProp64_2ECFB8 (obj, unused, in): copies the 12-byte vector at in to obj + 0x64 (8 unaligned, then a word); returns obj
#include "decomp_d.h"
namespace fn_002ecfb8 {
PS2X_DECOMP(0x2ECFB8, SetVectorProp64_2ECFB8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), in = arg(ctx, 2);
    const uint64_t head = g.ldu64(in);
    const uint32_t tail = g.ld32(in + 8);
    g.stu64(obj + 0x64, head);
    g.st32(obj + 0x6C, tail);
    ret(ctx, obj);
}
} // namespace fn_002ecfb8

// ===== 0x2ECFE0 GetVectorProp64_2ECFE0 (was 002ecfe0_GetVectorProp64_2ECFE0.cpp) =====
// 0x2ECFE0 GetVectorProp64_2ECFE0 (obj, unused, out): copies the 12-byte vector at obj + 0x64 to out (8 unaligned, then a word); returns obj
#include "decomp_d.h"
namespace fn_002ecfe0 {
PS2X_DECOMP(0x2ECFE0, GetVectorProp64_2ECFE0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 2);
    const uint64_t head = g.ldu64(obj + 0x64);
    const uint32_t tail = g.ld32(obj + 0x6C);
    g.stu64(out, head);
    g.st32(out + 8, tail);
    ret(ctx, obj);
}
} // namespace fn_002ecfe0

// ===== 0x2ED008 SetVectorProp70_2ED008 (was 002ed008_SetVectorProp70_2ED008.cpp) =====
// 0x2ED008 SetVectorProp70_2ED008 (obj, unused, in): copies the 12-byte vector at in to obj + 0x70 (8 unaligned, then a word); returns obj
#include "decomp_d.h"
namespace fn_002ed008 {
PS2X_DECOMP(0x2ED008, SetVectorProp70_2ED008, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), in = arg(ctx, 2);
    const uint64_t head = g.ldu64(in);
    const uint32_t tail = g.ld32(in + 8);
    g.stu64(obj + 0x70, head);
    g.st32(obj + 0x78, tail);
    ret(ctx, obj);
}
} // namespace fn_002ed008

// ===== 0x2ED030 GetVectorProp70_2ED030 (was 002ed030_GetVectorProp70_2ED030.cpp) =====
// 0x2ED030 GetVectorProp70_2ED030 (obj, unused, out): copies the 12-byte vector at obj + 0x70 to out (8 unaligned, then a word); returns obj
#include "decomp_d.h"
namespace fn_002ed030 {
PS2X_DECOMP(0x2ED030, GetVectorProp70_2ED030, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 2);
    const uint64_t head = g.ldu64(obj + 0x70);
    const uint32_t tail = g.ld32(obj + 0x78);
    g.stu64(out, head);
    g.st32(out + 8, tail);
    ret(ctx, obj);
}
} // namespace fn_002ed030

// ===== 0x2ED058 SetFloatProp98_2ED058 (was 002ed058_SetFloatProp98_2ED058.cpp) =====
// 0x2ED058 SetFloatProp98_2ED058 (obj, unused, &in): obj->+0x98 = *in (a float); returns obj, f0 = the value
#include "decomp_d.h"
namespace fn_002ed058 {
PS2X_DECOMP(0x2ED058, SetFloatProp98_2ED058, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(arg(ctx, 2));
    g.stf(obj + 0x98, ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_002ed058

// ===== 0x2ED068 GetFloatProp98_2ED068 (was 002ed068_GetFloatProp98_2ED068.cpp) =====
// 0x2ED068 GetFloatProp98_2ED068 (obj, unused, &out): *out = obj->+0x98 (a float); returns obj, f0 = the value
#include "decomp_d.h"
namespace fn_002ed068 {
PS2X_DECOMP(0x2ED068, GetFloatProp98_2ED068, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x98);
    g.stf(arg(ctx, 2), ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_002ed068

// ===== 0x2ED078 SetFloatProp9C_2ED078 (was 002ed078_SetFloatProp9C_2ED078.cpp) =====
// 0x2ED078 SetFloatProp9C_2ED078 (obj, unused, &in): obj->+0x9C = *in (a float); returns obj, f0 = the value
#include "decomp_d.h"
namespace fn_002ed078 {
PS2X_DECOMP(0x2ED078, SetFloatProp9C_2ED078, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(arg(ctx, 2));
    g.stf(obj + 0x9C, ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_002ed078

// ===== 0x2ED088 GetFloatProp9C_2ED088 (was 002ed088_GetFloatProp9C_2ED088.cpp) =====
// 0x2ED088 GetFloatProp9C_2ED088 (obj, unused, &out): *out = obj->+0x9C (a float); returns obj, f0 = the value
#include "decomp_d.h"
namespace fn_002ed088 {
PS2X_DECOMP(0x2ED088, GetFloatProp9C_2ED088, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x9C);
    g.stf(arg(ctx, 2), ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_002ed088

// ===== 0x2ED098 SetFloatProp7CFlag58 (was 002ed098_SetFloatProp7CFlag58.cpp) =====
// 0x2ED098 SetFloatProp7CFlag58 (obj, unused, &in): sets flag 0x1 in the halfword obj->+0x58, then obj->+0x7C = *in (float);
// returns obj, f0 = the value
#include "decomp_d.h"
namespace fn_002ed098 {
PS2X_DECOMP(0x2ED098, SetFloatProp7CFlag58, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st16(obj + 0x58, g.ld16(obj + 0x58) | 0x1);
    ctx->f[0] = g.ldf(arg(ctx, 2));
    g.stf(obj + 0x7C, ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_002ed098

// ===== 0x2ED0B8 GetFloatProp7C_2ED0B8 (was 002ed0b8_GetFloatProp7C_2ED0B8.cpp) =====
// 0x2ED0B8 GetFloatProp7C_2ED0B8 (obj, unused, &out): *out = obj->+0x7C (a float); returns obj, f0 = the value
#include "decomp_d.h"
namespace fn_002ed0b8 {
PS2X_DECOMP(0x2ED0B8, GetFloatProp7C_2ED0B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x7C);
    g.stf(arg(ctx, 2), ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_002ed0b8

// ===== 0x2ED0C8 SetFloatProp84Flag58 (was 002ed0c8_SetFloatProp84Flag58.cpp) =====
// 0x2ED0C8 SetFloatProp84Flag58 (obj, unused, &in): sets flag 0x2 in the halfword obj->+0x58, then obj->+0x84 = *in (float);
// returns obj, f0 = the value
#include "decomp_d.h"
namespace fn_002ed0c8 {
PS2X_DECOMP(0x2ED0C8, SetFloatProp84Flag58, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st16(obj + 0x58, g.ld16(obj + 0x58) | 0x2);
    ctx->f[0] = g.ldf(arg(ctx, 2));
    g.stf(obj + 0x84, ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_002ed0c8

// ===== 0x2ED0E8 GetFloatProp84_2ED0E8 (was 002ed0e8_GetFloatProp84_2ED0E8.cpp) =====
// 0x2ED0E8 GetFloatProp84_2ED0E8 (obj, unused, &out): *out = obj->+0x84 (a float); returns obj, f0 = the value
#include "decomp_d.h"
namespace fn_002ed0e8 {
PS2X_DECOMP(0x2ED0E8, GetFloatProp84_2ED0E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x84);
    g.stf(arg(ctx, 2), ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_002ed0e8

// ===== 0x2ED0F8 SetSubModeFromBool (was 002ed0f8_SetSubModeFromBool.cpp) =====
// 0x2ED0F8 SetSubModeFromBool (obj, unused, &in): obj->+0x30->+0 = 2 if *in is non-zero, else 1; returns obj
#include "decomp_d.h"
namespace fn_002ed0f8 {
PS2X_DECOMP(0x2ED0F8, SetSubModeFromBool, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t sub = g.ld32(obj + 0x30);
    g.st32(sub, g.ld32(arg(ctx, 2)) != 0 ? 2u : 1u);
    ret(ctx, obj);
}
} // namespace fn_002ed0f8

// ===== 0x2ED118 GetSubModeIsOther (was 002ed118_GetSubModeIsOther.cpp) =====
// 0x2ED118 GetSubModeIsOther (obj, unused, &out): mode = obj->+0x30->+0; *out = 0 for mode 3 or 1, else 1; returns obj
#include "decomp_d.h"
namespace fn_002ed118 {
PS2X_DECOMP(0x2ED118, GetSubModeIsOther, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t mode = g.ld32(g.ld32(obj + 0x30));
    g.st32(arg(ctx, 2), (mode == 3 || mode == 1) ? 0u : 1u);
    ret(ctx, obj);
}
} // namespace fn_002ed118

// ===== 0x2ED148 SetSubField18 (was 002ed148_SetSubField18.cpp) =====
// 0x2ED148 SetSubField18 (obj, unused, &in): sets flag 0x80 in the halfword obj->+0x58, then obj->+0x30->+0x18 = *in
// (the sub pointer read before the flag store); returns obj
#include "decomp_d.h"
namespace fn_002ed148 {
PS2X_DECOMP(0x2ED148, SetSubField18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint16_t flags = g.ld16(obj + 0x58) | 0x80;
    const uint32_t sub = g.ld32(obj + 0x30);
    g.st16(obj + 0x58, flags);
    g.st32(sub + 0x18, g.ld32(arg(ctx, 2)));
    ret(ctx, obj);
}
} // namespace fn_002ed148

// ===== 0x2ED168 GetSubField14 (was 002ed168_GetSubField14.cpp) =====
// 0x2ED168 GetSubField14 (obj, unused, &out): *out = obj->+0x30->+0x14; returns obj
#include "decomp_d.h"
namespace fn_002ed168 {
PS2X_DECOMP(0x2ED168, GetSubField14, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(arg(ctx, 2), g.ld32(g.ld32(obj + 0x30) + 0x14));
    ret(ctx, obj);
}
} // namespace fn_002ed168

// ===== 0x2ED180 SetObjectFlagCallback (was 002ed180_SetObjectFlagCallback.cpp) =====
// 0x2ED180 SetObjectFlagCallback(object, unused, on): sets bit 0 of the flags +0x1C of object's record (+0x30) when
// the word *on is not 0, clears it otherwise. Returns object (all of a0).
// Reached only through a pointer.
#include "ps2x_decomp.h"
namespace fn_002ed180 {
PS2X_DECOMP(0x2ED180, SetObjectFlagCallback, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4);
    const uint32_t record = g.ld32(static_cast<uint32_t>(object) + 0x30u);
    if (g.ld32(reg(ctx, 6)) != 0)
        g.st32(record + 0x1Cu, g.ld32(record + 0x1Cu) | 1u);
    else
        g.st32(record + 0x1Cu, g.ld32(record + 0x1Cu) & ~1u);
    setReg64(ctx, 2, object);
    retVoid(ctx);
}
} // namespace fn_002ed180

// ===== 0x2ED1C0 GetSubFlag1C (was 002ed1c0_GetSubFlag1C.cpp) =====
// 0x2ED1C0 GetSubFlag1C (obj, unused, &out): *out = bit 0 of obj->+0x30->+0x1C; returns obj
#include "decomp_d.h"
namespace fn_002ed1c0 {
PS2X_DECOMP(0x2ED1C0, GetSubFlag1C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(arg(ctx, 2), g.ld32(g.ld32(obj + 0x30) + 0x1C) & 1);
    ret(ctx, obj);
}
} // namespace fn_002ed1c0

// ===== 0x2ED1D8 SetOwner38 (was 002ed1d8_SetOwner38.cpp) =====
// 0x2ED1D8 SetOwner38 (obj, unused, owner): when obj had an owner, sets the word obj->+0x30 points at to 1; when owner != 0,
// obj->+0xA0 = bit 1 of owner->+0x54; then obj->+0x38 = owner and sets bit 0x40 of the halfword obj->+0x58; returns obj
#include "decomp_d.h"
namespace fn_002ed1d8 {
PS2X_DECOMP(0x2ED1D8, SetOwner38, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), owner = arg(ctx, 2);
    if (g.ld32(obj + 0x38) != 0)
        g.st32(g.ld32(obj + 0x30), 1);
    if (reg64(ctx, 6) != 0)
        g.st32(obj + 0xA0, (g.ld32(owner + 0x54) >> 1) & 1u);
    g.st32(obj + 0x38, owner);
    g.st16(obj + 0x58, static_cast<uint16_t>(g.ld16(obj + 0x58) | 0x40u));
    ret(ctx, obj);
}
} // namespace fn_002ed1d8

// ===== 0x2ED220 GetProp38_2ED220 (was 002ed220_GetProp38_2ED220.cpp) =====
// 0x2ED220 GetProp38_2ED220 (obj, unused, &out): *out = obj->+0x38; returns obj
#include "decomp_d.h"
namespace fn_002ed220 {
PS2X_DECOMP(0x2ED220, GetProp38_2ED220, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(arg(ctx, 2), g.ld32(obj + 0x38));
    ret(ctx, obj);
}
} // namespace fn_002ed220

// ===== 0x2ED230 SetHalfRangeProp88 (was 002ed230_SetHalfRangeProp88.cpp) =====
// 0x2ED230 SetHalfRangeProp88 (obj, unused, &in): obj->+0x88 = *in * 0.5 + 0.5 and flag 4 set in the halfword obj->+0x58;
// returns obj, f0 = the stored value
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002ed230 {
PS2X_DECOMP(0x2ED230, SetHalfRangeProp88, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float half = fbits(0x3F000000u);
    const float in = g.ldf(arg(ctx, 2));
    const uint32_t flags = g.ld16(obj + 0x58) | 4u;
    const float scaled = mul_s(in, half);
    g.st16(obj + 0x58, static_cast<uint16_t>(flags));
    ctx->f[0] = add_s(scaled, half);
    g.stf(obj + 0x88, ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_002ed230

// ===== 0x2ED260 GetFloatProp88_2ED260 (was 002ed260_GetFloatProp88_2ED260.cpp) =====
// 0x2ED260 GetFloatProp88_2ED260 (obj, unused, &out): *out = obj->+0x88 (a float); returns obj, f0 = the value
#include "decomp_d.h"
namespace fn_002ed260 {
PS2X_DECOMP(0x2ED260, GetFloatProp88_2ED260, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x88);
    g.stf(arg(ctx, 2), ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_002ed260

// ===== 0x2ED270 IsFieldA0Zero (was 002ed270_IsFieldA0Zero.cpp) =====
// 0x2ED270 IsFieldA0Zero (obj, unused, &out): *out = 1 if obj->+0xA0 is 0, else 0; returns obj
#include "decomp_d.h"
namespace fn_002ed270 {
PS2X_DECOMP(0x2ED270, IsFieldA0Zero, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(arg(ctx, 2), g.ld32(obj + 0xA0) == 0 ? 1u : 0u);
    ret(ctx, obj);
}
} // namespace fn_002ed270

// ===== 0x2ED288 SetFloatProp80Flag58 (was 002ed288_SetFloatProp80Flag58.cpp) =====
// 0x2ED288 SetFloatProp80Flag58 (obj, unused, &in): sets flag 0x100 in the halfword obj->+0x58, then obj->+0x80 = *in (float);
// returns obj, f0 = the value
#include "decomp_d.h"
namespace fn_002ed288 {
PS2X_DECOMP(0x2ED288, SetFloatProp80Flag58, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st16(obj + 0x58, g.ld16(obj + 0x58) | 0x100);
    ctx->f[0] = g.ldf(arg(ctx, 2));
    g.stf(obj + 0x80, ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_002ed288

// ===== 0x2ED2A8 GetFloatProp80_2ED2A8 (was 002ed2a8_GetFloatProp80_2ED2A8.cpp) =====
// 0x2ED2A8 GetFloatProp80_2ED2A8 (obj, unused, &out): *out = obj->+0x80 (a float); returns obj, f0 = the value
#include "decomp_d.h"
namespace fn_002ed2a8 {
PS2X_DECOMP(0x2ED2A8, GetFloatProp80_2ED2A8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x80);
    g.stf(arg(ctx, 2), ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_002ed2a8

// ===== 0x2ED2B8 RegisterType70E818 (was 002ed2b8_RegisterType70E818.cpp) =====
// 0x2ED2B8 RegisterType70E818 (): sets up the type record at 0x70E818 once: 0 when 0x2DB188(it) says it is done already; else
// 0x2DB148(it, 0x6AFF78, 0) and 0x2DB3F0(it, 0x686080, 12, 0x686170, t0 = 13) (its method tables) and returns it
#include "decomp_d.h"
namespace fn_002ed2b8 {
PS2X_DECOMP(0x2ED2B8, RegisterType70E818, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t type = 0x70E818u;
    jal(rdram, ctx, runtime, 0x2DB188u, {type});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2DB148u, {type, 0x6AFF78u, 0u});
    setReg(ctx, 8, 13u);
    jal(rdram, ctx, runtime, 0x2DB3F0u, {type, 0x686080u, 12u, 0x686170u});
    ret(ctx, type);
}
} // namespace fn_002ed2b8

// ===== 0x2ED328 Init70E818With2DB230 (was 002ed328_Init70E818With2DB230.cpp) =====
// 0x2ED328 Init70E818With2DB230 (...): returns 0x2DB230(0x70E818) (a static object), the other arguments unchanged
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002ed328 {
PS2X_DECOMP(0x2ED328, Init70E818With2DB230, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2DB230u, {0x70E818u})), retVoid(ctx));
}
} // namespace fn_002ed328

// ===== 0x2ED348 OpenSoundBuffer (was 002ed348_OpenSoundBuffer.cpp) =====
// 0x2ED348 OpenSoundBuffer(object): with the header at object +0x10 and the descriptor at object +0x2C:
//   unless 0x2DDD08(0x6AF6E0, descriptor) or bit 0 of header +0x19 is set, returns 0 at once;
//   when 0x2DF450(header +4, 0x6AF0F0) and bit 0 and 0x2DF450(header +4, 0x6AF100) all hold, the buffer is
//     0x2DC230(header +8 size, 1, 0x30806) with +0x50 = 1 and +0x48 = the size; when the last check fails it is
//     0x2DC230(size * 2, 1, 0x30806) with +0x50 = 4 and +0x48 = size * 8;
//   otherwise the buffer is 0x2ED948(descriptor +8) with +0x50 = 1, and +0x48 is what 0x2E7DD0(descriptor, buffer,
//     copy, 0x6AF100) returns, copy being the descriptor's 0x1C bytes with +4 = 0x6AF100, +0xC = 0x10, +0x18 = 0.
// The buffer goes to +0x4C. Returns object when it is not 0, otherwise 0.
// 0x60-byte frame: the copy +0, ra +0x20, s2..s0 +0x30..+0x50. Reached only through a pointer.
#include "ps2x_decomp.h"
namespace fn_002ed348 {
PS2X_DECOMP(0x2ED348, OpenSoundBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4);
    Frame f(ctx, 0x60);
    const uint32_t sp = f.at(0);
    uint64_t saved[6]; // s0-s2
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    g.st64(sp + 0x40u, saved[2]);
    g.st64(sp + 0x48u, saved[3]);
    g.st64(sp + 0x30u, saved[4]);
    g.st64(sp + 0x38u, saved[5]);
    g.st64(sp + 0x50u, saved[0]);
    g.st64(sp + 0x58u, saved[1]);
    g.st64(sp + 0x20u, reg64(ctx, 31));
    const uint32_t o = static_cast<uint32_t>(object), header = o + 0x10u, desc = o + 0x2Cu;
    setReg64(ctx, 17, object);
    setReg(ctx, 18, desc);
    setReg(ctx, 16, header);
    const auto finish = [&](uint64_t result) {
        setReg64(ctx, 2, result);
        saved[0] = g.ld64(sp + 0x50u);
        saved[1] = g.ld64(sp + 0x58u);
        saved[2] = g.ld64(sp + 0x40u);
        saved[3] = g.ld64(sp + 0x48u);
        saved[4] = g.ld64(sp + 0x30u);
        saved[5] = g.ld64(sp + 0x38u);
        std::memcpy(&ctx->r[16], saved, sizeof saved);
        setReg64(ctx, 31, g.ld64(sp + 0x20u));
        retVoid(ctx);
    };
    const auto flagged = [&]() { return (g.ld8(header + 0x19u) & 1u) != 0; };
    setReg(ctx, 4, 0x6AF6E0u);
    setReg(ctx, 5, desc);
    call(rdram, ctx, runtime, 0x2DDD08u);
    if (reg64(ctx, 2) == 0 && !flagged())
        return finish(0);
    setReg(ctx, 4, g.ld32(header + 4u));
    setReg(ctx, 5, 0x6AF0F0u);
    call(rdram, ctx, runtime, 0x2DF450u);
    bool viaStream = reg64(ctx, 2) == 0;
    if (!viaStream && !flagged())
    {
        setReg(ctx, 5, 0x6B0000u);
        viaStream = true;
    }
    uint32_t size;
    if (viaStream)
    {
        setReg(ctx, 4, g.ld32(desc + 8u));
        call(rdram, ctx, runtime, 0x2ED948u);
        const uint64_t buffer = reg64(ctx, 2);
        g.st32(o + 0x4Cu, static_cast<uint32_t>(buffer));
        g.st32(o + 0x50u, 1);
        uint8_t copy[0x1C];
        for (uint32_t i = 0; i < 0x18u; ++i)
            copy[i] = g.ld8(desc + i);
        const uint32_t last = g.ld32(desc + 0x18u);
        for (uint32_t i = 0; i < 0x18u; ++i)
            g.st8(sp + i, copy[i]);
        g.st32(sp + 0x18u, last);
        g.st8(sp + 0xCu, 0x10u);
        g.st32(sp + 4u, 0x6AF100u);
        g.st8(sp + 0x18u, 0);
        uint64_t t0;
        std::memcpy(&t0, copy + 0x10, 8);
        setReg(ctx, 4, desc);
        setReg64(ctx, 5, buffer);
        setReg(ctx, 6, sp);
        setReg(ctx, 7, 0x6AF100u);
        setReg64(ctx, 8, t0);
        setReg(ctx, 9, last);
        call(rdram, ctx, runtime, 0x2E7DD0u);
        size = reg(ctx, 2);
    }
    else
    {
        setReg(ctx, 4, g.ld32(header + 4u));
        setReg(ctx, 5, 0x6AF100u);
        call(rdram, ctx, runtime, 0x2DF450u);
        const bool plain = reg64(ctx, 2) != 0;
        setReg(ctx, 4, plain ? g.ld32(header + 8u) : g.ld32(header + 8u) << 1);
        setReg(ctx, 5, 1);
        setReg(ctx, 6, 0x30806u);
        call(rdram, ctx, runtime, 0x2DC230u);
        g.st32(o + 0x4Cu, reg(ctx, 2));
        g.st32(o + 0x50u, plain ? 1u : 4u);
        size = plain ? g.ld32(header + 8u) : g.ld32(header + 8u) << 3;
    }
    g.st32(o + 0x48u, size);
    finish(g.ld32(o + 0x4Cu) != 0 ? object : 0);
}
} // namespace fn_002ed348

// ===== 0x2ED4C0 WriteSoundData (was 002ed4c0_WriteSoundData.cpp) =====
// 0x2ED4C0 WriteSoundData(sound, offset, data, size): puts size bytes of data at offset of the sound's buffer, by
// the sound's mode (+0x50):
//   bit 0 (SPU ADPCM): the loop flags are patched in data first: with offset 0 or 1 and data ending past 0, the
//     byte at data + 1 - offset becomes 6 (when offset is 0 or 1 and byte data +1 was 0 a second patch is allowed);
//     with p = +0x34 - 0xF (and, when allowed, again with +0x34 - 0x1F) inside [offset, offset + size] the byte at
//     data + size - (offset + size - p) becomes 3. Then 0x321B90(data, data + size - 1) and the data goes out
//     (RwaRPCTransfer 0x2E8E00(0x2EDA08(+0x4C) + offset, data, size rounded up to 64, 7, 0, 0, 0, 0));
//   bit 1: copied with 0x1D7F70(+0x4C + offset, data, size);
//   bit 2: copied in 0x200-byte blocks to +0x4C + offset * 2, the destination moving 0x400 a block (every other
//     block of an interleaved buffer), doublewords or unaligned doublewords by the block's alignment.
// Returns sound, or 0 when no mode bit is set. 0x50-byte frame: ra +0, s3..s0 +0x10..+0x40. Reached only through a
// pointer.
#include "ps2x_decomp.h"
namespace fn_002ed4c0 {
PS2X_DECOMP(0x2ED4C0, WriteSoundData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t sound = reg64(ctx, 4);
    const uint32_t offset = reg(ctx, 5), data = reg(ctx, 6), size = reg(ctx, 7);
    Frame f(ctx, 0x50);
    const uint32_t sp = f.at(0);
    uint64_t saved[8]; // s0-s3
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[4] = {0x40u, 0x30u, 0x20u, 0x10u};
    for (int i = 0; i < 4; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp, reg64(ctx, 31));
    setReg64(ctx, 16, reg64(ctx, 6));
    setReg64(ctx, 17, reg64(ctx, 5));
    setReg64(ctx, 18, reg64(ctx, 7));
    setReg64(ctx, 19, sound);
    const uint32_t s = static_cast<uint32_t>(sound);
    const uint32_t mode = g.ld32(s + 0x50u);
    setReg(ctx, 8, s + 0x2Cu);
    uint64_t result = sound;
    if ((mode & 1u) != 0)
    {
        const uint32_t end = offset + size;
        uint32_t again = 0;
        if (offset < 2u && end != 0)
            again = g.ld8(data + 1u) == 0;
        if (offset <= 1u && end != 0)
            g.st8(data + size - (end - 1u), 6);
        const auto patch = [&](uint32_t back) {
            const uint32_t p = g.ld32(s + 0x34u) - back;
            if (p >= offset && end >= p)
                g.st8(data + size - (end - p), 3);
        };
        patch(0xFu);
        if (again != 0)
            patch(0x1Fu);
        setReg(ctx, 4, data);
        setReg(ctx, 5, data + size - 1u);
        setReg(ctx, 6, again);
        call(rdram, ctx, runtime, 0x321B90u);
        setReg(ctx, 4, g.ld32(s + 0x4Cu));
        call(rdram, ctx, runtime, 0x2EDA08u);
        setReg(ctx, 4, reg(ctx, 2) + offset);
        setReg(ctx, 5, data);
        setReg(ctx, 6, (size + 0x3Fu) & ~0x3Fu);
        setReg(ctx, 7, 7);
        setReg(ctx, 8, 0);
        setReg(ctx, 9, 0);
        setReg(ctx, 10, 0);
        setReg(ctx, 11, 0);
        call(rdram, ctx, runtime, 0x2E8E00u);
    }
    else if ((mode & 2u) != 0)
    {
        setReg(ctx, 4, g.ld32(s + 0x4Cu) + offset);
        setReg(ctx, 5, data);
        setReg(ctx, 6, size);
        call(rdram, ctx, runtime, 0x1D7F70u);
    }
    else if ((mode & 4u) != 0)
    {
        uint32_t from = data, to = g.ld32(s + 0x4Cu) + offset * 2u;
        if (size != 0)
        {
            uint32_t done = 0;
            do
            {
                for (uint32_t i = 0; i < 0x200u; i += 0x20u)
                {
                    uint8_t block[0x20];
                    for (uint32_t b = 0; b < 0x20u; ++b)
                        block[b] = g.ld8(from + i + b);
                    for (uint32_t b = 0; b < 0x20u; ++b)
                        g.st8(to + i + b, block[b]);
                }
                from += 0x200u;
                to += 0x400u;
                done += 0x200u;
            } while (done < size);
        }
    }
    else
        result = 0;
    setReg64(ctx, 2, result);
    for (int i = 0; i < 4; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_002ed4c0

// ===== 0x2ED730 CreateStreamVoiceType (was 002ed730_CreateStreamVoiceType.cpp) =====
// 0x2ED730 CreateStreamVoiceType (): t = 0x2DDEE8(0x2E3E90(0, 0x6AFE00, 0), 0x70E840) (0 gives 0); 0x2DDE98(t, 0x6AFFA8, 0), its five callbacks
// (+0xC..+0x1C) set, then 0x2DE0C0(t, 0x686278, 2); returns t
#include "decomp_d.h"
namespace fn_002ed730 {
PS2X_DECOMP(0x2ED730, CreateStreamVoiceType, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    jal(rdram, ctx, runtime, 0x2E3E90u, {0u, 0x6AFE00u, 0u});
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, 0x70E840u);
    jal(rdram, ctx, runtime, 0x2DDEE8u);
    const uint64_t t64 = reg64(ctx, 2);
    if (t64 == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t t = static_cast<uint32_t>(t64);
    setReg64(ctx, 4, t64);
    setReg(ctx, 5, 0x6AFFA8u);
    setReg(ctx, 6, 0);
    jal(rdram, ctx, runtime, 0x2DDE98u);
    g.st32(t + 0x14, 0x2ED4C0u);
    g.st32(t + 0x1C, 0x2EDC30u);
    g.st32(t + 0x10, 0x2EDBC8u);
    g.st32(t + 0xC, 0x2ED348u);
    g.st32(t + 0x18, 0x2EDC28u);
    setReg64(ctx, 4, t64);
    setReg(ctx, 5, 0x686278u);
    setReg(ctx, 6, 2);
    setReg(ctx, 7, 0x2EDC28u); // left in a3 from the callback table
    jal(rdram, ctx, runtime, 0x2DE0C0u);
    setReg64(ctx, 2, t64);
    retVoid(ctx);
}
} // namespace fn_002ed730

// ===== 0x2ED7E8 Check70E840With2DDFC8 (was 002ed7e8_Check70E840With2DDFC8.cpp) =====
// 0x2ED7E8 Check70E840With2DDFC8 (...): 1 if 0x2DDFC8(0x70E840) (a static object, other arguments unchanged) returns non-zero, else 0
#include "decomp_d.h"
namespace fn_002ed7e8 {
PS2X_DECOMP(0x2ED7E8, Check70E840With2DDFC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, jal(rdram, ctx, runtime, 0x2DDFC8u, {0x70E840u}) != 0 ? 1u : 0u);
}
} // namespace fn_002ed7e8

// ===== 0x2ED828 Save12At686280 (was 002ed828_Save12At686280.cpp) =====
// 0x2ED828 Save12At686280 (p): copies the 12 bytes at p (8 unaligned + a word) to 0x686280; v0 = 0x680000 (left there)
#include "decomp_d.h"
namespace fn_002ed828 {
PS2X_DECOMP(0x2ED828, Save12At686280, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    const uint64_t lo = g.ldu64(p);
    const uint32_t w = g.ld32(p + 8);
    g.stu64(0x686280u, lo);
    g.st32(0x686288u, w);
    ret(ctx, 0x680000u);
}
} // namespace fn_002ed828

// ===== 0x2ED850 Call2EE380Mode1 (was 002ed850_Call2EE380Mode1.cpp) =====
// 0x2ED850 Call2EE380Mode1 (x, y): 0x2EE380(0x70E890, x, y, 1); returns 1
#include "decomp_d.h"
namespace fn_002ed850 {
PS2X_DECOMP(0x2ED850, Call2EE380Mode1, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    jal(rdram, ctx, runtime, 0x2EE380u, {0x70E890u, arg(ctx, 0), arg(ctx, 1), 1u});
    ret(ctx, 1);
}
} // namespace fn_002ed850

// ===== 0x2ED880 Call2EE380Mode0 (was 002ed880_Call2EE380Mode0.cpp) =====
// 0x2ED880 Call2EE380Mode0 (x, y): 0x2EE380(0x70E890, x, y, 0); returns what it returns
#include "decomp_d.h"
namespace fn_002ed880 {
PS2X_DECOMP(0x2ED880, Call2EE380Mode0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    jal(rdram, ctx, runtime, 0x2EE380u, {0x70E890u, arg(ctx, 0), arg(ctx, 1), 0u});
    retVoid(ctx);
}
} // namespace fn_002ed880

// ===== 0x2ED8B0 InitBuffers70E890 (was 002ed8b0_InitBuffers70E890.cpp) =====
// 0x2ED8B0 InitBuffers70E890 (): 0x2EDE10(0, 0x200000, 0x80, 0x70E890, t0 = 0x70E8A8), then 0x2EE380(0x70E890, 0, 0x5400, 1)
#include "decomp_d.h"
namespace fn_002ed8b0 {
PS2X_DECOMP(0x2ED8B0, InitBuffers70E890, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    setReg(ctx, 8, 0x70E8A8u);
    jal(rdram, ctx, runtime, 0x2EDE10u, {0u, 0x200000u, 0x80u, 0x70E890u});
    jal(rdram, ctx, runtime, 0x2EE380u, {0x70E890u, 0u, 0x5400u, 1u});
    retVoid(ctx);
}
} // namespace fn_002ed8b0

// ===== 0x2ED908 Reset70E890 (was 002ed908_Reset70E890.cpp) =====
// 0x2ED908 Reset70E890 (): 0x2EE380(0x70E890, 0, 0x5400, 0), then 0x2EE2F0(0x70E890); returns what the last one returns
#include "decomp_d.h"
namespace fn_002ed908 {
PS2X_DECOMP(0x2ED908, Reset70E890, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    jal(rdram, ctx, runtime, 0x2EE380u, {0x70E890u, 0, 0x5400, 0});
    jal(rdram, ctx, runtime, 0x2EE2F0u, {0x70E890u});
    retVoid(ctx);
}
} // namespace fn_002ed908

// ===== 0x2ED948 LookupWithOverride (was 002ed948_LookupWithOverride.cpp) =====
// 0x2ED948 LookupWithOverride (key): under the lock (0x326E90 / 0x326EE0, each called with the registers as they are),
// returns hook(key) if the hook at 0x686280 is set, else the value 0x2EE028(0x70E890, key, &out) leaves in a stack word
#include "decomp_d.h"
namespace fn_002ed948 {
PS2X_DECOMP(0x2ED948, LookupWithOverride, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kLock = 0x326E90u, kUnlock = 0x326EE0u, kTable = 0x70E890u;
    const uint32_t key = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    jal(rdram, ctx, runtime, kLock);
    const uint32_t hook = g.ld32(0x686280u);
    if (hook == 0)
    {
        jal(rdram, ctx, runtime, 0x2EE028u, {kTable, key, frame.at(0)});
        jal(rdram, ctx, runtime, kUnlock);
        ret(ctx, g.ld32(frame.at(0)));
        return;
    }
    const uint32_t result = jal(rdram, ctx, runtime, hook, {key});
    jal(rdram, ctx, runtime, kUnlock);
    ret(ctx, result);
}
} // namespace fn_002ed948

// ===== 0x2ED9B0 ReleaseWithOverride (was 002ed9b0_ReleaseWithOverride.cpp) =====
// 0x2ED9B0 ReleaseWithOverride (key): under the lock (0x326E90 / 0x326EE0), calls the hook at 0x686284 with key if it is set,
// else 0x2EE1B0(0x70E890, &key) (key kept in the 0x20-byte stack frame). Returns what the unlock returned
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002ed9b0 {
PS2X_DECOMP(0x2ED9B0, ReleaseWithOverride, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kLock = 0x326E90u, kUnlock = 0x326EE0u, kTable = 0x70E890u;
    const Frame frame(ctx, 0x20);
    g.st32(frame.at(0), arg(ctx, 0));
    jal(rdram, ctx, runtime, kLock);
    const uint32_t hook = g.ld32(0x686284u);
    if (hook != 0)
        jal(rdram, ctx, runtime, hook, {g.ld32(frame.at(0))});
    else
        jal(rdram, ctx, runtime, 0x2EE1B0u, {kTable, frame.at(0)});
    (static_cast<void>(jal(rdram, ctx, runtime, kUnlock)), retVoid(ctx));
}
} // namespace fn_002ed9b0

// ===== 0x2EDA08 PoolBlockAddress (was 002eda08_PoolBlockAddress.cpp) =====
// 0x2EDA08 PoolBlockAddress(id): if the word at 0x686280 is set, id itself; else the pool at 0x70E890 (block size
// +0x14, base +0xC, index bits u8 +8) gives base + (id & ((1 << bits) - 1)) * size.
#include "ps2x_decomp.h"
namespace fn_002eda08 {
PS2X_DECOMP(0x2EDA08, PoolBlockAddress, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t id = arg(ctx, 0);
    if (g.ld32(0x686280u) != 0)
        return ret(ctx, id);
    const uint32_t pool = 0x70E890u;
    const uint32_t bits = g.ld8(pool + 8), size = g.ld32(pool + 0x14), base = g.ld32(pool + 0xC);
    ret(ctx, (id & ((1u << (bits & 31)) - 1)) * size + base);
}
} // namespace fn_002eda08

// ===== 0x2EDA50 SampleCount2EDA50 (was 002eda50_SampleCount2EDA50.cpp) =====
// 0x2EDA50 SampleCount2EDA50 (fmt): samples in fmt->+8 bytes for two known format ids (16-byte keys, 0x2DF450): 0x6AF0F0: 28 per 16
// bytes, halved for 2 channels (fmt->+0xD); 0x6AF100 with fmt->+0xC == the byte at 0x6AF654: bytes / 2 (1 channel)
// or / 4 (2 channels). Anything else 0
#include "decomp_d.h"
namespace fn_002eda50 {
PS2X_DECOMP(0x2EDA50, SampleCount2EDA50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fmt = arg(ctx, 0);
    const uint32_t bytes = g.ld32(fmt + 8);
    uint32_t r = 0;
    if (jal(rdram, ctx, runtime, 0x2DF450u, {g.ld32(fmt + 4), 0x6AF0F0u}) == 0)
    {
        const uint32_t ch = g.ld8(fmt + 0xD);
        if (ch == 1)
            r = (bytes >> 4) * 0x1C;
        else if (ch == 2)
            r = ((bytes >> 4) * 0x1C) >> 1;
    }
    else if (jal(rdram, ctx, runtime, 0x2DF450u, {g.ld32(fmt + 4), 0x6AF100u}) == 0 && g.ld8(fmt + 0xC) == g.ld8(0x6AF654u))
    {
        const uint32_t ch = g.ld8(fmt + 0xD);
        if (ch == 1)
            r = bytes >> 1;
        else if (ch == 2)
            r = bytes >> 2;
    }
    ret(ctx, r);
}
} // namespace fn_002eda50

// ===== 0x2EDB40 ClaimFlagBits (was 002edb40_ClaimFlagBits.cpp) =====
// 0x2EDB40 ClaimFlagBits (bits): with 0x326E90 / 0x326EE0 around it (interrupts off / on), sets `bits` in the byte at gp-0x7348 unless
// one of them is set already; returns bits, or 0 when one was taken
#include "decomp_d.h"
namespace fn_002edb40 {
PS2X_DECOMP(0x2EDB40, ClaimFlagBits, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint64_t bits = reg64(ctx, 4);
    jal(rdram, ctx, runtime, 0x326E90u);
    const uint32_t at = reg(ctx, 28) - 0x7348;
    const uint64_t held = g.ld8(at);
    if ((bits & held) != 0)
        bits = 0;
    g.st8(at, static_cast<uint8_t>(held | bits));
    jal(rdram, ctx, runtime, 0x326EE0u);
    setReg64(ctx, 2, bits);
    retVoid(ctx);
}
} // namespace fn_002edb40

// ===== 0x2EDB80 ReleaseFlagBits (was 002edb80_ReleaseFlagBits.cpp) =====
// 0x2EDB80 ReleaseFlagBits (bits): with interrupts off (0x326E90 / 0x326EE0), clears in the byte at gp-0x7348 those of `bits` that are set;
// returns the ones that were not set
#include "decomp_d.h"
namespace fn_002edb80 {
PS2X_DECOMP(0x2EDB80, ReleaseFlagBits, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint64_t bits = reg64(ctx, 4);
    jal(rdram, ctx, runtime, 0x326E90u);
    const uint32_t at = reg(ctx, 28) - 0x7348;
    const uint64_t held = g.ld8(at);
    const uint64_t keep = ~(bits & held);
    g.st8(at, static_cast<uint8_t>(held & keep));
    bits &= keep;
    jal(rdram, ctx, runtime, 0x326EE0u);
    setReg64(ctx, 2, bits);
    retVoid(ctx);
}
} // namespace fn_002edb80

// ===== 0x2EDBC8 ReleaseResource4C (was 002edbc8_ReleaseResource4C.cpp) =====
// 0x2EDBC8 ReleaseResource4C (obj): when bit 0 of the byte obj->+0x29 is set and 0x2DF450(obj->+0x14, 0x6AF0F0) says so,
// 0x2DC200(obj->+0x4C); else 0x2ED9B0(obj->+0x4C) (a1 = 0x6B0000 when the bit is clear, as the game leaves it)
#include "decomp_d.h"
namespace fn_002edbc8 {
PS2X_DECOMP(0x2EDBC8, ReleaseResource4C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if ((g.ld8(obj + 0x29) & 1u) == 0)
    {
        jal(rdram, ctx, runtime, 0x2ED9B0u, {g.ld32(obj + 0x4C), 0x6B0000u});
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x2DF450u, {g.ld32(obj + 0x14), 0x6AF0F0u});
    if (reg64(ctx, 2) != 0)
        jal(rdram, ctx, runtime, 0x2DC200u, {g.ld32(obj + 0x4C)});
    else
        jal(rdram, ctx, runtime, 0x2ED9B0u, {g.ld32(obj + 0x4C)});
    retVoid(ctx);
}
} // namespace fn_002edbc8

// ===== 0x2EDC28 ReturnFalse2EDC28 (was 002edc28_ReturnFalse2EDC28.cpp) =====
// 0x2EDC28 ReturnFalse2EDC28 (): an empty handler: returns 0
#include "decomp_d.h"
namespace fn_002edc28 {
PS2X_DECOMP(0x2EDC28, ReturnFalse2EDC28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0);
}
} // namespace fn_002edc28

// ===== 0x2EDC30 Forward2EDC30To2E9190 (was 002edc30_Forward2EDC30To2E9190.cpp) =====
// 0x2EDC30 Forward2EDC30To2E9190 (...): calls 0x2E9190 with the same arguments and returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002edc30 {
PS2X_DECOMP(0x2EDC30, Forward2EDC30To2E9190, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2E9190u)), retVoid(ctx));
}
} // namespace fn_002edc30

// ===== 0x2EDC50 ResetFader (was 002edc50_ResetFader.cpp) =====
// 0x2EDC50 ResetFader (fader): count +4 = 1, scale +0x10 = 1.0, the rest (+0 +8 +0xC +0x14) 0; returns 1 (f0 = 1.0)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002edc50 {
PS2X_DECOMP(0x2EDC50, ResetFader, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fader = arg(ctx, 0);
    const float one = fbits(0x3F800000u);
    g.st32(fader + 0x14, 0);
    g.st32(fader + 0x04, 1);
    g.stf(fader + 0x10, one);
    g.st32(fader + 0x00, 0);
    g.st32(fader + 0x08, 0);
    g.st32(fader + 0x0C, 0);
    ctx->f[0] = one;
    ret(ctx, 1);
}
} // namespace fn_002edc50

// ===== 0x2EDC80 InitTimer (was 002edc80_InitTimer.cpp) =====
// 0x2EDC80 InitTimer(obj, value): obj+8 = value, the float +0x10 = 1.0, flags +0: set 4 and clear 8, +4 = 1, +0x14 =
// 0, +0xC = 0; returns the flags.
#include "ps2x_decomp.h"
namespace fn_002edc80 {
PS2X_DECOMP(0x2EDC80, InitTimer, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t t1 = (g.ld32(obj) | 4) & 0xFFFFFFF7u;
    g.st32(obj + 8, value);
    g.stf(obj + 0x10, 1.0f);
    g.st32(obj, t1);
    g.st32(obj + 4, 1);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0xC, 0);
    ctx->f[0] = 1.0f;
    ret(ctx, t1);
}
} // namespace fn_002edc80

// ===== 0x2EDCC0 SetFieldCFlag8 (was 002edcc0_SetFieldCFlag8.cpp) =====
// 0x2EDCC0 SetFieldCFlag8(obj, value): obj+0xC = value and flag 8 set in obj+0; returns the flags.
#include "ps2x_decomp.h"
namespace fn_002edcc0 {
PS2X_DECOMP(0x2EDCC0, SetFieldCFlag8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj);
    g.st32(obj + 0xC, value);
    g.st32(obj, t1 | 8);
    ret(ctx, t1 | 8);
}
} // namespace fn_002edcc0

// ===== 0x2EDCD8 SetField14Flag40 (was 002edcd8_SetField14Flag40.cpp) =====
// 0x2EDCD8 SetField14Flag40(obj, value): obj+0x14 = value and flag 0x40 set in obj+0; returns the flags.
#include "ps2x_decomp.h"
namespace fn_002edcd8 {
PS2X_DECOMP(0x2EDCD8, SetField14Flag40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj);
    g.st32(obj + 0x14, value);
    g.st32(obj, t1 | 64u);
    ret(ctx, t1 | 64u);
}
} // namespace fn_002edcd8

// ===== 0x2EDCF0 SetField4Flag80 (was 002edcf0_SetField4Flag80.cpp) =====
// 0x2EDCF0 SetField4Flag80(obj, value): obj+4 = value and flag 0x80 set in obj+0; returns the flags.
#include "ps2x_decomp.h"
namespace fn_002edcf0 {
PS2X_DECOMP(0x2EDCF0, SetField4Flag80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj);
    g.st32(obj + 4, value);
    g.st32(obj, t1 | 128u);
    ret(ctx, t1 | 128u);
}
} // namespace fn_002edcf0

// ===== 0x2EDD08 SetFloat10Unless1 (was 002edd08_SetFloat10Unless1.cpp) =====
// 0x2EDD08 SetFloat10Unless1(obj, other, f12): unless bit 0 of other+0 is set: the float obj+0x10 = f12 and flag 0x20
// set in obj+0, returns 1; else returns 0.
#include "ps2x_decomp.h"
namespace fn_002edd08 {
PS2X_DECOMP(0x2EDD08, SetFloat10Unless1, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(arg(ctx, 1)) & 1)
        return ret(ctx, 0);
    const uint32_t flags = g.ld32(obj);
    g.stf(obj + 0x10, farg(ctx, 0));
    g.st32(obj, flags | 0x20);
    ret(ctx, 1);
}
} // namespace fn_002edd08
