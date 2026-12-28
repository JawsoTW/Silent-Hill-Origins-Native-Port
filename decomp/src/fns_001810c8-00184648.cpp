// Hand-written game functions 0x1810C8 to 0x184648 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1810C8 CallOn6BFA38_1810C8
//   0x1810F0 StaticConstructors_1810F0
//   0x181110 StaticDestructors_181110
//   0x181130 FeedMcStream_181130
//   0x181320 InitStream_181320
//   0x1813C8 StartStream_1813C8
//   0x181450 Start_181450
//   0x1814C0 StartRead_1814C0
//   0x181530 StopMcStream_181530
//   0x181618 GetRingSpace
//   0x1816C8 AdvanceRing_1816C8
//   0x181748 IsField5CAtLeast48
//   0x181760 RingBufferSpans_181760
//   0x181830 SendRing_181830
//   0x181978 SifDmaSendAndWait_181978
//   0x1819F8 SetChannels_1819F8
//   0x181A60 SetTwoHandlers_181A60
//   0x181AA8 BuildTileUploadPacket
//   0x181D20 Call181AA8Ex_181D20
//   0x181D48 PackBits64
//   0x181D98 PackWords16
//   0x181DE8 InitHeader50
//   0x181E18 InitHeader51
//   0x181E48 InitHeader52
//   0x181E80 InitHeader83
//   0x181EA8 RingWrite6BFA80
//   0x181FE0 FeedIpuDma_181FE0
//   0x1821A0 StartMovie_1821A0
//   0x182468 Shutdown_182468
//   0x182568 StartMovie_182568
//   0x182870 RestartMovieStream_182870
//   0x182990 WriteRingPacket_182990
//   0x182A68 DecodeWhileTime_182A68
//   0x182B70 CountDown338A08
//   0x182B98 SetGlobal338A10_182B98
//   0x182BA8 Return1_182BA8
//   0x182BB0 OpenStreamFile_182BB0
//   0x182E80 Shutdown_182E80
//   0x182ED0 ReadAsync_182ED0
//   0x182F78 StartOrStepStream_182F78
//   0x182FC0 ReadRecords_182FC0
//   0x183090 DrawBars_183090
//   0x183338 FileStatics_183338
//   0x1833B0 New1833F8_1833B0
//   0x1833F8 Construct_1833F8
//   0x183468 Destruct_183468
//   0x183530 HandleMessage_183530
//   0x183598 StaticConstructors_183598
//   0x1835B8 StaticDestructors_1835B8
//   0x1835D8 Destruct_1835D8
//   0x1836F8 HandleMessage_1836F8
//   0x1837F0 ReadRecords_1837F0
//   0x183900 SetupHierarchy_183900
//   0x183A90 StepCamera_183A90
//   0x183B88 FileStatics_183B88
//   0x183C00 New183C48_183C00
//   0x183C48 Construct_183C48
//   0x183D68 FindNamedA4
//   0x183DD0 StoreIfSet_183DD0
//   0x183DF0 StepTowardRate_183DF0
//   0x183E40 Start_183E40
//   0x183EE8 ClearField9C_183EE8
//   0x183EF0 SetField9CTo3
//   0x183F00 Call13C488_183F00
//   0x183F20 UpdateFov_183F20
//   0x183FF8 StaticConstructors_183FF8
//   0x184018 StaticDestructors_184018
//   0x184038 HandleTurnMessage_184038
//   0x1843D0 ReadRecords_1843D0
//   0x1844F8 FileStatics_1844F8
//   0x184570 New184658_184570
//   0x1845B8 CallGetPart30Ex_1845B8
//   0x1845F8 CallGetPart30Ex_1845F8
//   0x184638 ReturnFloat0_184638
//   0x184648 ReturnFloat0_184648

// ===== 0x1810C8 CallOn6BFA38_1810C8 (was 001810c8_CallOn6BFA38_1810C8.cpp) =====
// 0x1810C8 CallOn6BFA38_1810C8(): func_180CA0 (0x180CA0)(0x6BFA38, 2); returns what that returns
#include "ps2x_decomp.h"
namespace fn_001810c8 {
PS2X_DECOMP(0x1810C8, CallOn6BFA38_1810C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x180CA0u, {0x6BFA38u, 2});
    retVoid(ctx);
}
} // namespace fn_001810c8

// ===== 0x1810F0 StaticConstructors_1810F0 (was 001810f0_StaticConstructors_1810F0.cpp) =====
// 0x1810F0 StaticConstructors_1810F0(): runs the static constructors of one source file: func_180B88 (0x180B88)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001810f0 {
PS2X_DECOMP(0x1810F0, StaticConstructors_1810F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x180B88u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001810f0

// ===== 0x181110 StaticDestructors_181110 (was 00181110_StaticDestructors_181110.cpp) =====
// 0x181110 StaticDestructors_181110(): runs the static destructors of one source file: func_180B88 (0x180B88)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00181110 {
PS2X_DECOMP(0x181110, StaticDestructors_181110, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x180B88u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00181110

// ===== 0x181130 FeedMcStream_181130 (was 00181130_FeedMcStream_181130.cpp) =====
// 0x181130 FeedMcStream(stream): one step of feeding the ring buffer (base +0x44, size +0x48, read start +0x4C) to
// the IOP side. State +0 0 or 3 does nothing. State 1 (filling) takes one span {base + pos % size, size - pos} with
// pos +0x5C. State 2 (playing) asks the IOP for its position (McCallRpc 0x2F88B0, 0x8100 on channel 1; low 24 bits)
// and splits the free part behind it (RingBufferSpans 0x181760); the spans' total past +0x50 adds to +0x54 (lost).
// Any other state uses the four stack words as they are, as the game does. Then, unless both the spans and what is
// left of +0x38 (whole 0x400s, at most to the end of the source ring +0x30 / +0x3C at +0x34 - +0x38) are under
// 0x400, SendRing (0x181830) copies; what it sent moves +0x4C / +0x5C on and comes off +0x38, and +0x50 becomes the
// spans' total (state 2) less it. Returns the amount sent. A size of 0 hits the game's "break 7" before each div.
#include "ps2x_decomp.h"
#include "decomp_d.h"
namespace fn_00181130 {
PS2X_DECOMP(0x181130, FeedMcStream, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t start = frame.at(0), len = frame.at(4), wrapStart = frame.at(8), wrapLen = frame.at(0xC);
    const int saves[4][2] = {{16, 0x40}, {17, 0x30}, {18, 0x20}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto field = [&](uint32_t off) { return g.ld32(stream + off); };
    const auto lt = [](uint32_t a, uint32_t b) { return static_cast<int32_t>(a) < static_cast<int32_t>(b); };
    // PS2RECOMP-QUIRK: div by zero (lo / hi as PS2Recomp leaves them after the break)
    const auto mod = [&](uint32_t a, uint32_t b, bool breakFirst) {
        if (breakFirst && b == 0)
            divZeroBreak(rdram, ctx, runtime);
        divLo(ctx, a, b);
        if (!breakFirst && b == 0)
            divZeroBreak(rdram, ctx, runtime);
        return static_cast<uint32_t>(ctx->hi);
    };

    const uint32_t state = field(0);
    uint32_t total = 0; // s2
    if (state == 0 || state == 3)
        return finish(0u);
    if (state == 1) // one span from the write position
    {
        const uint32_t size = field(0x48u), pos = field(0x5Cu);
        const uint32_t at = mod(pos, size, true);
        g.st32(wrapStart, 0u);
        g.st32(len, size - pos);
        g.st32(wrapLen, 0u);
        g.st32(start, field(0x44u) + at);
    }
    else if (state == 2) // the free part behind the IOP's position
    {
        setReg(ctx, 4, 1u);
        setReg(ctx, 5, 0x8100u);
        setReg(ctx, 6, 1u);
        const uint32_t pos = call(rdram, ctx, runtime, 0x2F88B0u, {}) & 0xFFFFFFu; // McCallRpc
        setReg(ctx, 9, pos - field(0x44u));
        setReg(ctx, 4, start);
        setReg(ctx, 5, len);
        setReg(ctx, 6, wrapStart);
        setReg(ctx, 7, wrapLen);
        setReg(ctx, 8, stream);
        call(rdram, ctx, runtime, 0x181760u, {}); // RingBufferSpans
        total = g.ld32(len) + g.ld32(wrapLen);
        uint32_t lost = total - field(0x50u);
        if (!lt(0xFFFFFFFFu, lost))
            lost = 0;
        g.st32(stream + 0x54u, field(0x54u) + lost);
    }

    // what is left to send: whole 0x400s of +0x38, at most to the end of the source ring
    const uint32_t left = field(0x38u), ringSize = field(0x3Cu);
    const uint32_t rounded = static_cast<uint32_t>(static_cast<int32_t>(lt(0xFFFFFFFFu, left) ? left : left + 0x3FFu) >> 10) << 10;
    const uint32_t from = mod(field(0x34u) - left + ringSize, ringSize, false);
    const uint32_t first = g.ld32(len), second = g.ld32(wrapLen);
    const uint32_t toEnd = ringSize - from;
    const uint32_t chunk = lt(toEnd, rounded) ? toEnd : rounded;
    uint32_t sent = 0; // s1
    if (!lt(first + second, 0x400u) && !lt(chunk + (rounded - chunk), 0x400u))
    {
        const uint32_t source = field(0x30u);
        setReg(ctx, 4, g.ld32(start));
        setReg(ctx, 5, first);
        setReg(ctx, 6, g.ld32(wrapStart));
        setReg(ctx, 7, second);
        setReg(ctx, 8, source + from);
        setReg(ctx, 9, chunk);
        setReg(ctx, 10, source);
        setReg(ctx, 11, rounded - chunk);
        sent = call(rdram, ctx, runtime, 0x181830u, {}); // SendRing
    }
    // the read start moves on by what was sent, in the ring's size (the div runs before the stores, the break after)
    const uint32_t size = field(0x48u);
    const uint32_t readAt = field(0x4Cu) + sent;
    divLo(ctx, readAt, size);
    g.st32(stream + 0x50u, total - sent);
    g.st32(stream + 0x38u, field(0x38u) - sent);
    g.st32(stream + 0x5Cu, field(0x5Cu) + sent);
    if (size == 0)
        divZeroBreak(rdram, ctx, runtime);
    g.st32(stream + 0x4Cu, static_cast<uint32_t>(ctx->hi));
    finish(sent);
}
} // namespace fn_00181130

// ===== 0x181320 InitStream_181320 (was 00181320_InitStream_181320.cpp) =====
// 0x181320 InitStream_181320(obj, a, b, c, d, buffer, e, size): fills obj (+0x30 = a, +0x3C = b, +0x44 = c, +0x48 =
// +0x50 = d, +0x60 = e, +0x64 = size, the counters +0, +0x2C .. +0x5C cleared), clears the buffer (memset
// (0x3124F4)(buffer, 0, size)), sends it (SifDmaSendAndWait_181978 (0x181978)(obj->+0x60, buffer, size)) and
// SetChannels_1819F8 (0x1819F8)(0x3FFF); returns 1
#include "ps2x_decomp.h"
namespace fn_00181320 {
PS2X_DECOMP(0x181320, InitStream_181320, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t buffer = reg64(ctx, 9), size = reg64(ctx, 11);
    g.st32(obj + 0x30, arg(ctx, 1));
    g.st32(obj + 0x3C, arg(ctx, 2));
    g.st32(obj + 0x64, static_cast<uint32_t>(size));
    for (const uint32_t off : {0x00u, 0x2Cu, 0x34u, 0x38u, 0x40u, 0x5Cu, 0x4Cu, 0x58u, 0x54u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x44, arg(ctx, 3));
    g.st32(obj + 0x60, arg(ctx, 6));
    g.st32(obj + 0x50, arg(ctx, 4));
    g.st32(obj + 0x48, arg(ctx, 4));
    setReg64(ctx, 4, buffer);
    setReg(ctx, 5, 0);
    setReg64(ctx, 6, size);
    call(rdram, ctx, runtime, 0x3124F4u);
    setReg(ctx, 4, g.ld32(obj + 0x60));
    setReg64(ctx, 5, buffer);
    setReg64(ctx, 6, size);
    call(rdram, ctx, runtime, 0x181978u);
    call(rdram, ctx, runtime, 0x1819F8u, {0x3FFF});
    ret(ctx, 1);
}
} // namespace fn_00181320

// ===== 0x1813C8 StartStream_1813C8 (was 001813c8_StartStream_1813C8.cpp) =====
// 0x1813C8 StartStream_1813C8(obj): state obj->+0 = 3; SetTwoHandlers_181A60 (0x181A60)(0); obj->+0x58 = (func_2F88B0
// (0x2F88B0)(1, 0x80E0, 1, 2, 0, 0) & 0xFFFFFF) - obj->+0x44; then func_2F88B0(1, 0x80D0, 1, 0, obj->+0x60, 0x4000,
// obj->+0x64)
#include "ps2x_decomp.h"
namespace fn_001813c8 {
PS2X_DECOMP(0x1813C8, StartStream_1813C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0, 3);
    call(rdram, ctx, runtime, 0x181A60u, {0});
    const uint32_t position = call(rdram, ctx, runtime, 0x2F88B0u, {1, 0x80E0u, 1, 2, 0, 0});
    const uint32_t start = g.ld32(obj + 0x44);
    const uint32_t end = g.ld32(obj + 0x64), from = g.ld32(obj + 0x60);
    setReg(ctx, 3, 0xFFFFFFu);
    g.st32(obj + 0x58, (position & 0xFFFFFFu) - start);
    call(rdram, ctx, runtime, 0x2F88B0u, {1, 0x80D0u, 1, 0, from, 0x4000, end});
    retVoid(ctx);
}
} // namespace fn_001813c8

// ===== 0x181450 Start_181450 (was 00181450_Start_181450.cpp) =====
// 0x181450 Start_181450(obj): func_181A60 (0x181A60)(0x7FFF), then func_2F88B0 (0x2F88B0)(1, 0x80E0, 1, 0x13,
// obj->+0x44, obj->+0x48 rounded toward 0 to a multiple of 1024, obj->+0x44 + obj->+0x58); obj->+0 = 2
#include "ps2x_decomp.h"
namespace fn_00181450 {
PS2X_DECOMP(0x181450, Start_181450, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x181A60u, {0x7FFF});
    const int32_t size = static_cast<int32_t>(g.ld32(obj + 0x48));
    const int32_t rounded = ((size >= 0 ? size : size + 0x3FF) >> 10) << 10;
    setReg(ctx, 8, g.ld32(obj + 0x44));
    setReg(ctx, 9, static_cast<uint32_t>(rounded));
    setReg(ctx, 10, g.ld32(obj + 0x44) + g.ld32(obj + 0x58));
    call(rdram, ctx, runtime, 0x2F88B0u, {1, 0x80E0, 1, 0x13});
    g.st32(obj, 2);
    retVoid(ctx);
}
} // namespace fn_00181450

// ===== 0x1814C0 StartRead_1814C0 (was 001814c0_StartRead_1814C0.cpp) =====
// 0x1814C0 StartRead_1814C0(obj): SetTwoHandlers_181A60 (0x181A60)(0x7FFF); then func_2F88B0 (0x2F88B0)(1, 0x80E0,
// 1, 0x13, obj->+0x44, obj->+0x48 rounded toward 0 to a multiple of 1024, obj->+0x44 + obj->+0x58); obj->+0x54 = 0,
// obj->+0 = 2 (the state)
#include "ps2x_decomp.h"
namespace fn_001814c0 {
PS2X_DECOMP(0x1814C0, StartRead_1814C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x181A60u, {0x7FFF});
    const int32_t size = static_cast<int32_t>(g.ld32(obj + 0x48));
    const uint32_t start = g.ld32(obj + 0x44);
    const uint32_t blocks = static_cast<uint32_t>((size / 1024) * 1024);
    const uint32_t end = start + g.ld32(obj + 0x58);
    call(rdram, ctx, runtime, 0x2F88B0u, {1, 0x80E0u, 1, 0x13, start, blocks, end});
    g.st32(obj + 0x54, 0);
    g.st32(obj + 0, 2);
    retVoid(ctx);
}
} // namespace fn_001814c0

// ===== 0x181530 StopMcStream_181530 (was 00181530_StopMcStream_181530.cpp) =====
// 0x181530 StopMcStream(stream): marks the stream state 3, clears its two handlers (SetTwoHandlers_181A60 with 0),
// asks the IOP side (McCallRpc 0x2F88B0, all on channel 1, waiting) for the stream position (0x80E0) and keeps it
// as +0x58 = position - +0x44, sends the stop (0x80D0 with +0x60, 0x4000, +0x64), then the flush (0x8180) and polls
// 0x8100 until it answers 0 in its low 24 bits. Then the state and +0x2C/+0x34/+0x38/+0x40/+0x4C/+0x58/+0x5C are 0.
#include "ps2x_decomp.h"
namespace fn_00181530 {
PS2X_DECOMP(0x181530, StopMcStream, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0)), &ctx->r[31], 8);
    constexpr uint32_t kRpc = 0x2F88B0u, kLow24 = 0xFFFFFFu;

    g.st32(stream, 3u);
    setReg(ctx, 4, 0u);
    call(rdram, ctx, runtime, 0x181A60u, {}); // SetTwoHandlers_181A60
    setReg(ctx, 4, 1u);
    setReg(ctx, 5, 0x80E0u);
    setReg(ctx, 6, 1u);
    setReg(ctx, 7, 2u);
    setReg(ctx, 8, 0u);
    setReg(ctx, 9, 0u);
    call(rdram, ctx, runtime, kRpc, {}); // the position
    const uint32_t position = static_cast<uint32_t>(reg64(ctx, 2)) & kLow24;
    const uint32_t base = g.ld32(stream + 0x44u);
    setReg64(ctx, 10, sext(g.ld32(stream + 0x64u)));
    setReg64(ctx, 8, sext(g.ld32(stream + 0x60u)));
    g.st32(stream + 0x58u, position - base);
    setReg(ctx, 4, 1u);
    setReg(ctx, 5, 0x80D0u);
    setReg(ctx, 6, 1u);
    setReg(ctx, 7, 0u);
    setReg(ctx, 9, 0x4000u);
    call(rdram, ctx, runtime, kRpc, {}); // stop
    setReg(ctx, 4, 1u);
    setReg(ctx, 5, 0x8180u);
    setReg(ctx, 6, 1u);
    call(rdram, ctx, runtime, kRpc, {}); // flush
    do
    {
        setReg(ctx, 4, 1u);
        setReg(ctx, 5, 0x8100u);
        setReg(ctx, 6, 1u);
        call(rdram, ctx, runtime, kRpc, {});
    } while ((static_cast<uint32_t>(reg64(ctx, 2)) & kLow24) != 0);
    setReg(ctx, 4, 1u); // the delay slot
    for (uint32_t off : {0x58u, 0x0u, 0x2Cu, 0x34u, 0x38u, 0x40u, 0x5Cu, 0x4Cu})
        g.st32(stream + off, 0u);

    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0)), 8);
    ret(ctx, 0u);
}
} // namespace fn_00181530

// ===== 0x181618 GetRingSpace (was 00181618_GetRingSpace.cpp) =====
// 0x181618 GetRingSpace(ring, outAddr, outSize, outAddr2, outSize2): the free space of a packet buffer. Before it is
// started (ring->+0 == 0): the inline buffer (ring + 4 + used +0x2C, 0x28 - used) and {+0x30, +0x3C}. Else from the
// ring {base +0x30, write offset +0x34, read offset +0x38, end +0x3C}: one piece {base + write, end - read, 0, 0} or,
// when it wraps, two: {base + write, end - write} and {base, the rest}. Returns the last value it read or wrote.
#include "ps2x_decomp.h"
namespace fn_00181618 {
PS2X_DECOMP(0x181618, GetRingSpace, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = arg(ctx, 0), o1 = arg(ctx, 1), o2 = arg(ctx, 2), o3 = arg(ctx, 3), o4 = arg(ctx, 4);
    if (g.ld32(r) == 0)
    {
        g.st32(o1, r + g.ld32(r + 0x2C) + 4);
        g.st32(o2, 0x28u - g.ld32(r + 0x2C));
        const uint32_t base = g.ld32(r + 0x30);
        g.st32(o3, base);
        g.st32(o4, g.ld32(r + 0x3C));
        return ret(ctx, base);
    }
    const uint32_t end = g.ld32(r + 0x3C), rd = g.ld32(r + 0x38), wr = g.ld32(r + 0x34);
    const uint32_t room = end - rd;
    const uint32_t base = g.ld32(r + 0x30);
    if (!(static_cast<int32_t>(end - wr) < static_cast<int32_t>(room)))
    {
        g.st32(o1, base + wr);
        g.st32(o2, room);
        g.st32(o3, 0);
        g.st32(o4, 0);
        return ret(ctx, base + wr);
    }
    g.st32(o1, base + wr);
    g.st32(o2, g.ld32(r + 0x3C) - g.ld32(r + 0x34));
    g.st32(o3, g.ld32(r + 0x30));
    const uint32_t rest = room - (g.ld32(r + 0x3C) - g.ld32(r + 0x34));
    g.st32(o4, rest);
    ret(ctx, rest);
}
} // namespace fn_00181618

// ===== 0x1816C8 AdvanceRing_1816C8 (was 001816c8_AdvanceRing_1816C8.cpp) =====
// 0x1816C8 AdvanceRing_1816C8(s, n): moves a ring buffer on by n. While s->+0 (full) is 0, the first ones go to the
// fill count s->+0x2C (up to 0x28; reaching it sets +0 = 1) and only the rest move the positions. The positions:
// +0x34 = (+0x34 + n) % +0x3C, +0x38 += n, +0x40 += n. Returns the new +0x38.
#include "ps2x_decomp.h"
namespace fn_001816c8 {
PS2X_DECOMP(0x1816C8, AdvanceRing_1816C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t s = arg(ctx, 0);
    uint64_t n = reg64(ctx, 5);
    if (ld32(rdram, s + 0) == 0)
    {
        const int32_t filled = static_cast<int32_t>(ld32(rdram, s + 0x2C));
        int64_t room = static_cast<int32_t>(0x28 - filled);
        if (static_cast<int64_t>(n) < room)
            room = static_cast<int64_t>(n); // the whole register, as movn copies it
        const int32_t nowFilled = static_cast<int32_t>(static_cast<uint32_t>(filled) + static_cast<uint32_t>(room));
        st32(rdram, s + 0x2C, static_cast<uint32_t>(nowFilled));
        if (nowFilled >= 0x28)
            st32(rdram, s + 0, 1);
        setReg64(ctx, 7, static_cast<uint64_t>(room));
        n = sext(static_cast<uint32_t>(n) - static_cast<uint32_t>(room));
    }
    const int32_t pos = static_cast<int32_t>(ld32(rdram, s + 0x34) + static_cast<uint32_t>(n));
    const int32_t size = static_cast<int32_t>(ld32(rdram, s + 0x3C));
    int32_t wrapped;
    if (size == 0)
    {
        runtime->handleBreak(rdram, ctx); // break 0, 7: divide by zero
        wrapped = pos;                     // hi = the dividend
    }
    else if (size == -1 && pos == INT32_MIN)
        wrapped = 0;
    else
        wrapped = pos % size;
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(wrapped));
    const uint32_t read = ld32(rdram, s + 0x38) + static_cast<uint32_t>(n);
    const uint32_t write = ld32(rdram, s + 0x40) + static_cast<uint32_t>(n);
    st32(rdram, s + 0x38, read);
    st32(rdram, s + 0x40, write);
    st32(rdram, s + 0x34, static_cast<uint32_t>(wrapped));
    setReg(ctx, 6, s);
    ret(ctx, read);
}
} // namespace fn_001816c8

// ===== 0x181748 IsField5CAtLeast48 (was 00181748_IsField5CAtLeast48.cpp) =====
// 0x181748 IsField5CAtLeast48(obj): 1 when obj+0x5C >= obj+0x48 (signed), else 0.
#include "ps2x_decomp.h"
namespace fn_00181748 {
PS2X_DECOMP(0x181748, IsField5CAtLeast48, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, static_cast<int32_t>(g.ld32(obj + 0x5C)) >= static_cast<int32_t>(g.ld32(obj + 0x48)) ? 1u : 0u);
}
} // namespace fn_00181748

// ===== 0x181760 RingBufferSpans_181760 (was 00181760_RingBufferSpans_181760.cpp) =====
// 0x181760 RingBufferSpans(start*, len*, wrapStart*, wrapLen*, ring, pos): splits the part of a ring buffer
// (base ring+0x44, size +0x48, read start +0x4C) that is free behind pos into at most two spans. Within 0x400 of the
// start nothing is free: both spans are the base with length 0. Otherwise the free length, (pos + size - start -
// 0x400) mod size rounded down to 0x400s, starts at base + start and, if it runs past the end, wraps to the base.
// A size of 0 hits the game's "break 7" before the division. Leaves lo / hi from the div and v0 as the game does.
#include "ps2x_decomp.h"
#include "decomp_d.h"
namespace fn_00181760 {
PS2X_DECOMP(0x181760, RingBufferSpans, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t startOut = arg(ctx, 0), lenOut = arg(ctx, 1), wrapOut = arg(ctx, 2), wrapLenOut = arg(ctx, 3);
    const uint32_t ring = arg(ctx, 4), pos = arg(ctx, 5);
    const uint32_t size = g.ld32(ring + 0x48u), start = g.ld32(ring + 0x4Cu);
    if (size == 0)
        divZeroBreak(rdram, ctx, runtime);
    divLo(ctx, pos + size - start - 0x400u, size);
    const int32_t rem = static_cast<int32_t>(ctx->hi);
    if (pos - start < 0x400u) // nothing free
    {
        g.st32(startOut, g.ld32(ring + 0x44u));
        g.st32(lenOut, 0u);
        g.st32(wrapOut, g.ld32(ring + 0x44u));
        g.st32(wrapLenOut, 0u);
        return ret(ctx, g.ld32(ring + 0x44u));
    }
    const uint32_t free = static_cast<uint32_t>((rem < 0 ? rem + 0x3FF : rem) >> 10) << 10;
    const uint32_t first = g.ld32(ring + 0x44u) + start;
    if (!(static_cast<int32_t>(size - start) < static_cast<int32_t>(free))) // one span
    {
        g.st32(startOut, first);
        g.st32(lenOut, free);
        g.st32(wrapOut, 0u);
        g.st32(wrapLenOut, 0u);
        return ret(ctx, first);
    }
    g.st32(startOut, first);
    g.st32(lenOut, g.ld32(ring + 0x48u) - g.ld32(ring + 0x4Cu));
    g.st32(wrapOut, g.ld32(ring + 0x44u));
    const uint32_t rest = free - (g.ld32(ring + 0x48u) - g.ld32(ring + 0x4Cu));
    g.st32(wrapLenOut, rest);
    ret(ctx, rest);
}
} // namespace fn_00181760

// ===== 0x181830 SendRing_181830 (was 00181830_SendRing_181830.cpp) =====
// 0x181830 SendRing_181830(a, aSize, b, extra, src, count, src2, count2): DMA-sends (SifDmaSendAndWait_181978
// 0x181978, each (to, from, bytes)) the two source pieces src[0..count) and src2[0..count2) into the ring of two
// destination pieces a[0..aSize) and b[...), first trimming the pieces so their total fits aSize + extra (the second
// piece shrinks first). Splits the copy where the first destination piece ends. Returns count + count2 after trimming.
// All sums are 32-bit as the game does them; the compares use the whole registers.
#include "ps2x_decomp.h"
namespace fn_00181830 {
PS2X_DECOMP(0x181830, SendRing_181830, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const auto sx = [](int64_t v) { return static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(v))); };
    const int64_t a = static_cast<int64_t>(reg64(ctx, 4)), aSize = static_cast<int64_t>(reg64(ctx, 5)),
                  b = static_cast<int64_t>(reg64(ctx, 6)), extra = static_cast<int64_t>(reg64(ctx, 7)),
                  src = static_cast<int64_t>(reg64(ctx, 8)), src2 = static_cast<int64_t>(reg64(ctx, 10));
    int64_t count = static_cast<int64_t>(reg64(ctx, 9)), count2 = static_cast<int64_t>(reg64(ctx, 11));
    const Frame frame(ctx, 0x90);
    const auto send = [&](int64_t to, int64_t from, int64_t bytes) {
        setReg64(ctx, 4, static_cast<uint64_t>(to));
        setReg64(ctx, 5, static_cast<uint64_t>(from));
        setReg64(ctx, 6, static_cast<uint64_t>(bytes));
        call(rdram, ctx, runtime, 0x181978u);
    };
    // trim the pieces to the room
    const int64_t room = sx(aSize + extra);
    int64_t total = sx(count + count2);
    if (room < total)
    {
        const int64_t over = sx(total - room);
        if (over < count2)
            count2 = sx(count2 - over);
        else
        {
            count = sx(count - sx(over - count2));
            count2 = 0;
        }
    }
    const int64_t firstRest = sx(aSize - count);
    if (!(count < aSize))
    {
        // the first piece fills the first destination piece and runs on into b
        send(a, src, aSize);
        send(b, sx(src + aSize), sx(count - aSize));
        send(sx(sx(b + count) - aSize), src2, count2);
    }
    else if (!(count2 < firstRest))
    {
        // the second piece fills the rest of a and runs on into b
        send(a, src, count);
        send(sx(a + count), src2, firstRest);
        send(b, sx(sx(src2 + aSize) - count), sx(count2 - firstRest));
    }
    else
    {
        send(a, src, count);
        send(sx(a + count), src2, count2);
    }
    setReg64(ctx, 2, static_cast<uint64_t>(sx(count + count2)));
    retVoid(ctx);
}
} // namespace fn_00181830

// ===== 0x181978 SifDmaSendAndWait_181978 (was 00181978_SifDmaSendAndWait_181978.cpp) =====
// 0x181978 SifDmaSendAndWait_181978(dest, src, size): when size > 0, flushes the data cache (func_3215A0
// (0x3215A0)(0)), sends size bytes from src to the IOP's dest with sceSifSetDma (0x3216E0)(&{src, dest, size, 0},
// 1) and waits until sceSifDmaStat (0x3216C0)(id) is negative (done); returns size (0 when size <= 0)

// PS2RECOMP-QUIRK: the "size > 0" (bgtz) and "stat >= 0" (bgez) tests look only at the low 32 bits of the register
// in PS2Recomp; the real EE tests all 64 bits.
#include "ps2x_decomp.h"
namespace fn_00181978 {
PS2X_DECOMP(0x181978, SifDmaSendAndWait_181978, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dest = arg(ctx, 0), src = arg(ctx, 1);
    const uint64_t size = reg64(ctx, 6);
    const Frame frame(ctx, 0x40);
    setReg(ctx, 2, dest);
    if (static_cast<int32_t>(size) <= 0)
    {
        ret(ctx, 0);
        return;
    }
    // sceSifDmaData {data, addr, size, mode}
    g.st32(frame.at(0), src);
    g.st32(frame.at(4), dest);
    g.st32(frame.at(8), static_cast<uint32_t>(size));
    g.st32(frame.at(0xC), 0);
    call(rdram, ctx, runtime, 0x3215A0u, {0});
    call(rdram, ctx, runtime, 0x3216E0u, {frame.at(0), 1});
    const uint64_t id = reg64(ctx, 2);
    do
    {
        setReg64(ctx, 4, id);
        call(rdram, ctx, runtime, 0x3216C0u);
    } while (static_cast<int32_t>(reg(ctx, 2)) >= 0);
    setReg64(ctx, 2, size);
    retVoid(ctx);
}
} // namespace fn_00181978

// ===== 0x1819F8 SetChannels_1819F8 (was 001819f8_SetChannels_1819F8.cpp) =====
// 0x1819F8 SetChannels_1819F8(x): func_2F88B0 (0x2F88B0)(1, 0x8010, 0x980 | i, x) and the same with 0xA80 | i,
// for i = 0 and 1
#include "ps2x_decomp.h"
namespace fn_001819f8 {
PS2X_DECOMP(0x1819F8, SetChannels_1819F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t x = arg(ctx, 0);
    for (uint32_t i = 0; i < 2; ++i)
    {
        call(rdram, ctx, runtime, 0x2F88B0u, {1, 0x8010, i | 0x980, x});
        call(rdram, ctx, runtime, 0x2F88B0u, {1, 0x8010, i | 0xA80, x});
    }
    ret(ctx, 0);
}
} // namespace fn_001819f8

// ===== 0x181A60 SetTwoHandlers_181A60 (was 00181a60_SetTwoHandlers_181A60.cpp) =====
// 0x181A60 SetTwoHandlers_181A60(x): func_2F88B0 (0x2F88B0)(1, 0x8010, 0xF81, x), then the same with 0x1081;
// returns what the second returns
#include "ps2x_decomp.h"
namespace fn_00181a60 {
PS2X_DECOMP(0x181A60, SetTwoHandlers_181A60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t x = reg64(ctx, 4);
    setReg64(ctx, 7, x);
    call(rdram, ctx, runtime, 0x2F88B0u, {1, 0x8010, 0xF81});
    setReg64(ctx, 7, x);
    call(rdram, ctx, runtime, 0x2F88B0u, {1, 0x8010, 0x1081});
    retVoid(ctx);
}
} // namespace fn_00181a60

// ===== 0x181AA8 BuildTileUploadPacket (was 00181aa8_BuildTileUploadPacket.cpp) =====
// 0x181AA8 BuildTileUploadPacket(fmt, packet, src, stride, height, width in t0 / t1): writes a DMA packet at
// packet (made uncached: | 0x20000000) of 0x10-byte tags: a header (PackBits64 0x181D48, PackWords16 0x181D98, the
// texture registers from fmt: InitHeader50 0x181DE8 with base (fmt & 0x1FF) << 5, width bits 16..21, format bits
// 24..29; InitHeader52 0x181E48 16 x 16), then for every 16 x 16 tile (height / 16 rows, width / 16 columns) its
// position (InitHeader51 0x181E18 / InitHeader83 0x181E80), an image tag (end flag on the last tile) and a reference
// to src (src += stride per tile); then the closing tag; returns what the last call returned
#include "ps2x_decomp.h"
namespace fn_00181aa8 {
PS2X_DECOMP(0x181AA8, BuildTileUploadPacket, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xB0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    uint32_t out = (static_cast<uint32_t>(reg64(ctx, 5)) & 0x0FFFFFFFu) | 0x20000000u;
    const uint64_t fmt = reg64(ctx, 4);
    uint32_t src = arg(ctx, 2);
    const uint32_t stride = arg(ctx, 3);
    const int32_t rows = static_cast<int32_t>(reg(ctx, 8)) >> 4;
    const int32_t cols = static_cast<int32_t>(reg(ctx, 9)) >> 4;
    // the packers take their fields in a0..t3; each call sets only the registers the game sets
    auto setRegs = [&](std::initializer_list<uint64_t> v) {
        static const int kReg[] = {4, 5, 6, 7, 8, 9, 10, 11};
        int i = 0;
        for (uint64_t x : v)
            setReg64(ctx, kReg[i++], x);
    };
    auto s64 = [](uint32_t x) { return static_cast<uint64_t>(sext(x)); };
    setRegs({s64(out), 0, 0, 0, 1, 0, 3});
    call(rdram, ctx, runtime, 0x181D48u);
    out += 0x10;
    setRegs({s64(out), 0xE, 1, 0, 0, 0, 0, 2});
    call(rdram, ctx, runtime, 0x181D98u);
    out += 0x10;
    setRegs({s64(out), static_cast<uint64_t>(sext(static_cast<uint32_t>(fmt & 0x1FF) << 5)), (fmt >> 16) & 0x3F, (fmt >> 24) & 0x3F});
    call(rdram, ctx, runtime, 0x181DE8u);
    out += 0x10;
    setRegs({s64(out), 0x10, 0x10});
    call(rdram, ctx, runtime, 0x181E48u);
    out += 0x10;
    for (int32_t row = 0; row < rows; ++row)
    {
        for (int32_t col = 0; col < cols; ++col)
        {
            const uint64_t last = (row == rows - 1 && col == cols - 1) ? 1u : 0u;
            setRegs({s64(out), 0, 0, 0, 1, 0, 4});
            call(rdram, ctx, runtime, 0x181D48u);
            out += 0x10;
            setRegs({s64(out), 0xE, 1, 0, 0, 0, 0, 2});
            call(rdram, ctx, runtime, 0x181D98u);
            out += 0x10;
            setRegs({s64(out), 0, s64(static_cast<uint32_t>(row) << 4), s64(static_cast<uint32_t>(col) << 4)});
            call(rdram, ctx, runtime, 0x181E18u);
            out += 0x10;
            setRegs({s64(out), 0});
            call(rdram, ctx, runtime, 0x181E80u);
            out += 0x10;
            setRegs({s64(out), 0, 0, 2, 0, 0, last, 0x40});
            call(rdram, ctx, runtime, 0x181D98u);
            out += 0x10;
            setRegs({s64(out), 0, src & 0x0FFFFFFFu, 0, 3, 0, 0x40});
            call(rdram, ctx, runtime, 0x181D48u);
            src += stride;
            out += 0x10;
        }
    }
    setRegs({s64(out), 0, 0, 1, 7, 0, 0});
    call(rdram, ctx, runtime, 0x181D48u);
    retVoid(ctx);
}
} // namespace fn_00181aa8

// ===== 0x181D20 Call181AA8Ex_181D20 (was 00181d20_Call181AA8Ex_181D20.cpp) =====
// 0x181D20 Call181AA8Ex_181D20(): 0x181AA8(a0 as it came, a1 as it came, a2 as it came, 0x400, value, value2);
// returns what that returns
#include "ps2x_decomp.h"
namespace fn_00181d20 {
PS2X_DECOMP(0x181D20, Call181AA8Ex_181D20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t valueWhole = reg64(ctx, 7); // a3, all 64 bits
    const uint64_t value2Whole = reg64(ctx, 8); // t0, all 64 bits
    setReg(ctx, 7, 0x400u);
    setReg64(ctx, 8, valueWhole);
    setReg64(ctx, 9, value2Whole);
    call(rdram, ctx, runtime, 0x181AA8u);
    retVoid(ctx);
}
} // namespace fn_00181d20

// ===== 0x181D48 PackBits64 (was 00181d48_PackBits64.cpp) =====
// 0x181D48 PackBits64(out, a, b, c, d, e, f): *out (64-bit) = a << 63 | (b & ~0xF) << 32 | c << 31 | d << 28 |
// e << 26 | f (each of c..f its low 32 bits, or-ed together). v0 is left 0xFFFFFFFFFFFFFFF0.
#include "ps2x_decomp.h"
namespace fn_00181d48 {
PS2X_DECOMP(0x181D48, PackBits64, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    auto lo = [&](int i) { return static_cast<uint64_t>(arg(ctx, i)); };
    const uint64_t v = (lo(1) << 63) | ((lo(2) & 0xFFFFFFF0u) << 32) | ((lo(3) << 32) >> 1) | ((lo(4) << 32) >> 4) |
                       ((lo(5) << 32) >> 6) | lo(6);
    g.st64(arg(ctx, 0), v);
    setReg64(ctx, 2, 0xFFFFFFFFFFFFFFF0ull);
    retVoid(ctx);
}
} // namespace fn_00181d48

// ===== 0x181D98 PackWords16 (was 00181d98_PackWords16.cpp) =====
// 0x181D98 PackWords16(out, a, b, c, d, e, f, g): out[0] = f << 15 | g; out[1] = b << 28 | c << 26 | d << 15 |
// e << 14; out[2..3] = a (64-bit). Returns a's low word (sign-extended).
#include "ps2x_decomp.h"
namespace fn_00181d98 {
PS2X_DECOMP(0x181D98, PackWords16, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0);
    const uint64_t a = reg64(ctx, 5);
    const uint32_t w1 = (arg(ctx, 5) << 14) | (arg(ctx, 4) << 15) | (arg(ctx, 3) << 26) | (arg(ctx, 2) << 28);
    g.st32(out, (arg(ctx, 6) << 15) | arg(ctx, 7));
    g.st32(out + 0xC, static_cast<uint32_t>(a >> 32));
    g.st32(out + 4, w1);
    g.st32(out + 8, static_cast<uint32_t>(a));
    ret(ctx, static_cast<uint32_t>(a));
}
} // namespace fn_00181d98

// ===== 0x181DE8 InitHeader50 (was 00181de8_InitHeader50.cpp) =====
// 0x181DE8 InitHeader50(obj, a, b, c): obj = {0, (c << 24) | (b << 16) | a, 0x50, 0}; returns 0x50.
#include "ps2x_decomp.h"
namespace fn_00181de8 {
PS2X_DECOMP(0x181DE8, InitHeader50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t w = (arg(ctx, 3) << 24) | (arg(ctx, 2) << 16) | arg(ctx, 1);
    g.st32(obj + 8, 0x50);
    g.st32(obj + 4, w);
    g.st32(obj + 0xC, 0);
    g.st32(obj, 0);
    ret(ctx, 0x50);
}
} // namespace fn_00181de8

// ===== 0x181E18 InitHeader51 (was 00181e18_InitHeader51.cpp) =====
// 0x181E18 InitHeader51(obj, a, b, c): obj = {0, (a << 27) | (c << 16) | b, 0x51, 0}; returns 0x51.
#include "ps2x_decomp.h"
namespace fn_00181e18 {
PS2X_DECOMP(0x181E18, InitHeader51, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t w = (arg(ctx, 1) << 27) | (arg(ctx, 3) << 16) | arg(ctx, 2);
    g.st32(obj + 8, 0x51);
    g.st32(obj + 4, w);
    g.st32(obj + 0xC, 0);
    g.st32(obj, 0);
    ret(ctx, 0x51);
}
} // namespace fn_00181e18

// ===== 0x181E48 InitHeader52 (was 00181e48_InitHeader52.cpp) =====
// 0x181E48 InitHeader52(obj, a, b): obj = {a, b, 0x52, 0}; returns 0x52.
#include "ps2x_decomp.h"
namespace fn_00181e48 {
PS2X_DECOMP(0x181E48, InitHeader52, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 8, 0x52);
    g.st32(obj, arg(ctx, 1));
    g.st32(obj + 4, arg(ctx, 2));
    g.st32(obj + 0xC, 0);
    ret(ctx, 0x52);
}
} // namespace fn_00181e48

// ===== 0x181E80 InitHeader83 (was 00181e80_InitHeader83.cpp) =====
// 0x181E80 InitHeader83(obj, value): obj = {value, 0, 83, 0}; returns 83.
#include "ps2x_decomp.h"
namespace fn_00181e80 {
PS2X_DECOMP(0x181E80, InitHeader83, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 8, 83u);
    g.st32(obj + 0xC, 0);
    g.st32(obj, value);
    g.st32(obj + 4, 0);
    ret(ctx, 83u);
}
} // namespace fn_00181e80

// ===== 0x181EA8 RingWrite6BFA80 (was 00181ea8_RingWrite6BFA80.cpp) =====
// 0x181EA8 RingWrite6BFA80(unused, req): copies req's data (req->+8, req->+0xC bytes) into the 0x30000
// byte ring at the word at 0x6BFA80 (write position 0x6BFA84, read position 0x6BFA88; the space is read - write,
// plus 0x30000 when that is below 0, and a full 0x30000 when they are equal and the read position is the word at
// 0x6BFA8C): 0 when it does not fit; else 0x1D7F70(uncached destination, source, n), in two parts when it wraps,
// and the write position moves on; returns 1
#include "ps2x_decomp.h"
namespace fn_00181ea8 {
PS2X_DECOMP(0x181EA8, RingWrite6BFA80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t req = arg(ctx, 1);
    const uint32_t rd = g.ld32(0x6BFA88u), wr = g.ld32(0x6BFA84u);
    int32_t space = static_cast<int32_t>(rd - wr);
    if (space < 0)
        space += 0x30000;
    if (space == 0)
        space = (rd ^ g.ld32(0x6BFA8Cu)) != 0 ? 0 : 0x30000;
    const int32_t size = static_cast<int32_t>(g.ld32(req + 0xC));
    if (space < size)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t base = g.ld32(0x6BFA80u);
    const int32_t over = static_cast<int32_t>(wr - base + static_cast<uint32_t>(size) + 0xFFFD0000u);
    if (over <= 0)
    {
        const uint32_t from = g.ld32(req + 8);
        call(rdram, ctx, runtime, 0x1D7F70u, {(wr & 0x0FFFFFFFu) | 0x20000000u, from, static_cast<uint32_t>(size)});
        g.st32(0x6BFA84u, g.ld32(0x6BFA84u) + g.ld32(req + 0xC));
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, 0x1D7F70u,
         {(wr & 0x0FFFFFFFu) | 0x20000000u, g.ld32(req + 8), static_cast<uint32_t>(size - over)});
    const uint32_t base2 = g.ld32(0x6BFA80u);
    call(rdram, ctx, runtime, 0x1D7F70u,
         {(base2 & 0x0FFFFFFFu) | 0x20000000u, g.ld32(req + 8) + (g.ld32(req + 0xC) - static_cast<uint32_t>(over)),
          static_cast<uint32_t>(over)});
    g.st32(0x6BFA84u, g.ld32(0x6BFA80u) + static_cast<uint32_t>(over));
    ret(ctx, 1);
}
} // namespace fn_00181ea8

// ===== 0x181FE0 FeedIpuDma_181FE0 (was 00181fe0_FeedIpuDma_181FE0.cpp) =====
// 0x181FE0 FeedIpuDma_181FE0(stream): keeps the movie ring buffer fed and sends the next block to the IPU.
// It writes the IPU_TO DMA registers (0x1000B400 CHCR, 0x1000B410 MADR, 0x1000B420 QWC). Tested in kit decomp-e
// with the hardware model (HWMODEL=1, batch 0877: the register stores are logged and compared); 4,000 cases match.
// The ring: base [0x6BFA80], 0x30000 bytes; read pointer [0x6BFA8C] (saved at [0x6BFA88]), write pointer
// [0x6BFA84]. While fewer than 0x1000 bytes are buffered it decodes more: the disc chunk buffer 0x6BFB80..0x6C3B80
// holds [0x6C3B80] bytes not yet used (refilled by ReadChunk_182ED0(0x6BFB80, 0x4000), retried until it gives
// some), and Demux_2FDAA8(stream, at, left) answers how many it used (none: stop, rounding the amount up by 15).
// Then it sends min(buffered & ~15, 0x1000) bytes (cut at the ring's end) from the saved read pointer as quadwords
// and moves the read pointer on (wrapping). Returns 1.
#include "ps2x_decomp.h"
namespace fn_00181fe0 {
PS2X_DECOMP(0x181FE0, FeedIpuDma_181FE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    enum { A0 = 4, A1 = 5, A2 = 6, A3 = 7, T0 = 8 };
    const auto R = [&](int r, uint32_t v) { setReg(ctx, r, v); };
    const uint32_t stream = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const uint32_t ringBase = 0x6BFA80u, writeAt = 0x6BFA84u, savedRead = 0x6BFA88u, readAt = 0x6BFA8Cu;
    const uint32_t chunk = 0x6BFB80u, chunkLeft = 0x6C3B80u; // the chunk buffer ends where its count is kept
    const uint32_t ringSize = 0x30000u;
    const auto buffered = [&] { // write - read, wrapped
        int32_t n = static_cast<int32_t>(g.ld32(writeAt) - g.ld32(readAt));
        if (n < 0)
            n += static_cast<int32_t>(ringSize);
        return n;
    };

    R(A1, 0x6C0000u);
    R(A2, g.ld32(readAt));
    int32_t have = static_cast<int32_t>(g.ld32(writeAt) - g.ld32(readAt));
    g.st32(savedRead, g.ld32(readAt));
    if (have < 0)
        have += static_cast<int32_t>(ringSize);
    while (have < 0x1000)
    {
        uint32_t left = g.ld32(chunkLeft);
        uint32_t at = chunkLeft - left; // the unused bytes end at the count
        if (left == 0u)
        {
            uint32_t got;
            do
                got = call(rdram, ctx, runtime, 0x182ED0u, {chunk, 0x4000u}); // ReadChunk
            while (g.st32(chunkLeft, got), got == 0u);
            at = chunk;
        }
        const uint32_t used = call(rdram, ctx, runtime, 0x2FDAA8u, {stream, at, g.ld32(chunkLeft)}); // Demux
        g.st32(chunkLeft, g.ld32(chunkLeft) - used);
        if (used == 0u)
        {
            have += 0xF;
            break;
        }
        have = buffered();
        R(A0, have > -1 ? 1u : 0u);
    }

    // the DMA: min(have & ~15, 0x1000) bytes, cut at the ring's end
    int32_t bytes = have & -16;
    const uint32_t base = g.ld32(ringBase);
    const uint32_t from = g.ld32(savedRead);
    if (!(bytes < 0x1001))
        bytes = 0x1000;
    const uint32_t end = base + ringSize;
    if (end < from + static_cast<uint32_t>(bytes))
        bytes = static_cast<int32_t>(base - (from - ringSize));
    const int32_t qwc = (bytes > -1 ? bytes : bytes + 0xF) >> 4;
    g.st32(0x1000B420u, static_cast<uint32_t>(qwc)); // D4_QWC
    g.st32(0x1000B410u, from);                       // D4_MADR
    g.st32(0x1000B400u, 0x101u);                     // D4_CHCR: start, from memory
    const uint32_t next = from + static_cast<uint32_t>(bytes);
    g.st32(readAt, next);
    if (!(next < end))
        g.st32(readAt, next - ringSize);
    R(A0, next < end ? 1u : 0u);
    R(A1, next);
    R(A2, from);
    R(A3, ringSize);
    R(T0, end);
    ret(ctx, 1u);
}
} // namespace fn_00181fe0

// ===== 0x1821A0 StartMovie_1821A0 (was 001821a0_StartMovie_1821A0.cpp) =====
// 0x1821A0 StartMovie_1821A0(name, mode): opens the movie (func_182BB0 (0x182BB0)(name, 0)); when it opens, allocates
// the decoder buffers with memalign(0x40, size) (0x315168), adding each size to the total 0x338A14: the mpeg work
// area (0xFE800 -> 0x3389FC), 0xE0000 -> 0x6BFAA0, 0x30000 -> 0x6BFA80, 0xC000 -> 0x6BFA94, plus the small
// buffers Query324BB8Small (0x3266B0)(0x6000) -> 0x6BFA90 and (0x800) -> 0x6BFA9C with 0x800 -> 0x6BFA98 between.
// Clears 0x338A0C, runs func_2F97B8, sets up the stream (InitStream_181320 (0x181320) at 0x6BFAF8 with those
// buffers), clears 0x6BFAF0, creates the decoder at 0x6BFAA8 (sceMpegCreate 0x2F8D10), sets its packet handlers
// (SetTexturePacket 0x2FDAC8: kinds 0 / 2 -> 0x181EA8 / 0x182990) and callbacks (SetEntry2F9960: 1 / 4 / 0 ->
// 0x181FE0 / 0x182A68 / 0x182B70), points the frame ring (0x6BFA84 / 0x6BFA88 / 0x6BFA8C) at the 0x30000 block,
// stores mode in 0x338A04 and 5 in 0x338A08. Then feeds the decoder: reads 0x4000 bytes into 0x6BFB80 (ReadAsync
// 0x182ED0, until it answers) whenever the pending count 0x6C3B80 is empty and passes them on (Call2FD6C8Defaults
// 0x2FDAA8) until it takes none. Returns the work area 0x3389FC.
#include "ps2x_decomp.h"
namespace fn_001821a0 {
PS2X_DECOMP(0x1821A0, StartMovie_1821A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mode = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    const uint32_t workArea = 0x3389FCu, total = 0x338A14u;
    const uint32_t mpeg = 0x6BFAA8u, readBuffer = 0x6BFB80u, pending = 0x6C3B80u;

    setReg(ctx, 5, 0); // a0 still holds the name
    if (call(rdram, ctx, runtime, 0x182BB0u) == 0)
        return ret(ctx, g.ld32(workArea));
    // memalign(0x40, size), counted in the total
    const auto alloc = [&](uint32_t size) {
        const uint32_t block = call(rdram, ctx, runtime, 0x315168u, {0x40, size});
        return block;
    };
    uint32_t block = alloc(0xFE800);
    g.st32(total, g.ld32(total) + 0xFE800);
    g.st32(workArea, block);
    block = alloc(0xE0000);
    g.st32(0x6BFAA0u, block);
    g.st32(total, g.ld32(total) + 0xE0000);
    block = alloc(0x30000);
    g.st32(0x6BFA80u, block);
    g.st32(total, g.ld32(total) + 0x30000);
    block = alloc(0xC000);
    g.st32(0x6BFA94u, block);
    g.st32(total, g.ld32(total) + 0xC000);
    g.st32(0x6BFA90u, call(rdram, ctx, runtime, 0x3266B0u, {0x6000}));
    block = alloc(0x800);
    g.st32(0x6BFA98u, block);
    g.st32(total, g.ld32(total) + 0x800);
    g.st32(0x6BFA9Cu, call(rdram, ctx, runtime, 0x3266B0u, {0x800}));
    g.st32(0x338A0Cu, 0);
    call(rdram, ctx, runtime, 0x2F97B8u);

    // InitStream_181320(stream, 0xC000 block, 0xC000, 0x6000 block, 0x6000, 0x800 block, 0x800 block, 0x800)
    setReg(ctx, 8, 0x6000);
    setReg(ctx, 9, g.ld32(0x6BFA98u));
    setReg(ctx, 10, g.ld32(0x6BFA9Cu));
    setReg(ctx, 11, 0x800);
    call(rdram, ctx, runtime, 0x181320u, {0x6BFAF8u, g.ld32(0x6BFA94u), 0xC000, g.ld32(0x6BFA90u)});
    g.st32(0x6BFAF0u, 0);
    call(rdram, ctx, runtime, 0x2F8D10u, {mpeg, g.ld32(workArea), 0xFE800}); // sceMpegCreate
    setReg(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x2FDAC8u, {mpeg, 0, 0, 0x181EA8u});
    setReg(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x2FDAC8u, {mpeg, 2, 0, 0x182990u});
    call(rdram, ctx, runtime, 0x2F9960u, {mpeg, 1, 0x181FE0u, 0});
    call(rdram, ctx, runtime, 0x2F9960u, {mpeg, 4, 0x182A68u, 0});
    call(rdram, ctx, runtime, 0x2F9960u, {mpeg, 0, 0x182B70u, 0});

    const uint32_t frames = g.ld32(0x6BFA80u);
    g.st32(0x6BFA88u, frames);
    g.st32(0x6BFA8Cu, frames + 0x10);
    g.st32(0x338A04u, mode);
    g.st32(0x338A08u, 5);
    g.st32(0x6BFA84u, frames + 0x10);
    g.st32(pending + 4, 0);
    g.st32(pending, 0);
    // the lui / address registers the stores above leave, as the first read sees them
    setReg(ctx, 6, 0x6C0000u);
    setReg(ctx, 7, 0x340000u);
    setReg(ctx, 8, 0x340000u);
    setReg(ctx, 9, frames + 0x10);
    setReg(ctx, 10, 0x6C0000u);
    setReg(ctx, 11, 0x6C0000u);

    uint32_t taken;
    do
    {
        uint32_t data;
        if (g.ld32(pending) == 0)
        {
            uint32_t got;
            do
            {
                got = call(rdram, ctx, runtime, 0x182ED0u, {readBuffer, 0x4000});
                g.st32(pending, got);
            } while (got == 0);
            data = readBuffer;
        }
        else
            data = pending - g.ld32(pending);
        taken = call(rdram, ctx, runtime, 0x2FDAA8u, {mpeg, data, g.ld32(pending)});
        g.st32(pending, g.ld32(pending) - taken);
    } while (taken != 0);
    ret(ctx, g.ld32(workArea));
}
} // namespace fn_001821a0

// ===== 0x182468 Shutdown_182468 (was 00182468_Shutdown_182468.cpp) =====
// 0x182468 Shutdown_182468(): when the buffer at 0x3389FC is there: func_22E120 (0x22E120) twice, func_181530
// (0x181530)(0x6BFAF8), func_2F98C8 (0x2F98C8) and Return1_2F9868 (0x2F9868) on 0x6BFAA8, then releases and clears
// the globals 0x6BFA9C / 0x6BFA90 (Forward326798To326720 0x326798) and 0x6BFA98 / 0x6BFA94 / 0x6BFA80 / 0x6BFAA0 /
// 0x3389FC (Free 0x315218), and ends with Shutdown_182E80 (0x182E80). v0 is what that returns (0 when nothing to do).
#include "ps2x_decomp.h"
namespace fn_00182468 {
PS2X_DECOMP(0x182468, Shutdown_182468, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    if (g.ld32(0x3389FCu) == 0)
        return ret(ctx, 0u);
    call(rdram, ctx, runtime, 0x22E120u);
    call(rdram, ctx, runtime, 0x22E120u);
    call(rdram, ctx, runtime, 0x181530u, {0x6BFAF8u});
    call(rdram, ctx, runtime, 0x2F98C8u, {0x6BFAA8u});
    call(rdram, ctx, runtime, 0x2F9868u, {0x6BFAA8u});
    call(rdram, ctx, runtime, 0x326798u, {g.ld32(0x6BFA9Cu)});
    // each pointer is read, the previous global cleared, then the pointer released
    const uint32_t a = g.ld32(0x6BFA98u);
    g.st32(0x6BFA9Cu, 0);
    call(rdram, ctx, runtime, 0x315218u, {a});
    const uint32_t b = g.ld32(0x6BFA90u);
    g.st32(0x6BFA98u, 0);
    call(rdram, ctx, runtime, 0x326798u, {b});
    const uint32_t c = g.ld32(0x6BFA94u);
    g.st32(0x6BFA90u, 0);
    call(rdram, ctx, runtime, 0x315218u, {c});
    const uint32_t d = g.ld32(0x6BFA80u);
    g.st32(0x6BFA94u, 0);
    call(rdram, ctx, runtime, 0x315218u, {d});
    const uint32_t e = g.ld32(0x6BFAA0u);
    g.st32(0x6BFA80u, 0);
    call(rdram, ctx, runtime, 0x315218u, {e});
    const uint32_t f = g.ld32(0x3389FCu);
    g.st32(0x6BFAA0u, 0);
    call(rdram, ctx, runtime, 0x315218u, {f});
    g.st32(0x3389FCu, 0);
    call(rdram, ctx, runtime, 0x182E80u);
    retVoid(ctx);
}
} // namespace fn_00182468

// ===== 0x182568 StartMovie_182568 (was 00182568_StartMovie_182568.cpp) =====
// 0x182568 StartMovie_182568(quick): starts the movie player the first time (state [0x6C3B84] 0), then plays a frame.
// It programs EE timer 0 (0x10000010 T0_MODE = 0x83, 0x10000000 T0_COUNT = 0 and reads it), checks the fromSPR DMA
// (0x1000D000 bit 0x100), enables its DMA condition (0x1000E020 D_PCR = 0x100) and waits on COP0 (bc0f). Tested in
// kit decomp-e with the hardware model (HWMODEL=1, batch 0877: register stores logged and compared, reads
// scripted); 4,000 cases match. The bc0f wait follows PS2Recomp (never waits), see the quirk below.
// Start: Open_2F9948(0x6BFAA8) (non-zero: state 1, skips to the frame). Unless quick with [0x6BFAF0] set: Sync_22DCE8,
// the DMA wait, Read_2F9878(0x6BFAA8, [0x6BFAA0], 0x380) (negative: state 2). With state still 0: the decode budget
// [0x338A00] = (int)(width [0x6BFAA8] * height [0x6BFAAC] * 0.000151) (as floats), Sync_22DCE8, a 0x15100-byte
// buffer (Alloc_22F680(0x15100, 1)) set up by Setup_181D20([0x6B34C8] (64-bit), buffer, [0x6BFAA0], width, height)
// and handed to Send_22E3E0(buffer, 0x102); with [0x6BFAF0] the sound: [0x338A10] set and [0x338A0C] clear: mark
// and Start_1813C8(0x6BFAF8); [0x338A10] clear and [0x338A0C] set: clear and Stop_181450(0x6BFAF8); then
// Update_181130(0x6BFAF8) and, while [0x6BFAF0] is 0 and Ready_181748(0x6BFAF8), Play_1814C0 and [0x6BFAF0] = 1;
// then demux (as DecodeWhileTime_182A68) until timer 0 reaches 500, and the state is read again.
// Frame (state non-zero): bit 0 of [0x338A04] picks Frame_182870() or Frame_182468(0). Returns the state.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00182568 {
PS2X_DECOMP(0x182568, StartMovie_182568, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    float *const f = ctx->f;
    const uint32_t quick = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    const uint32_t state = 0x6C3B84u, movie = 0x6BFAA8u, sound = 0x6BFAF8u, soundOn = 0x6BFAF0u;
    const uint32_t timerCount = 0x10000000u, timerMode = 0x10000010u;
    const uint32_t chunk = 0x6BFB80u, chunkLeft = 0x6C3B80u;

    if (g.ld32(state) == 0u)
    {
        if (call(rdram, ctx, runtime, 0x2F9948u, {movie}) != 0u) // Open
            g.st32(state, 1u);
        else
        {
            g.st32(timerMode, 0x83u);
            g.st32(timerCount, 0u);
            if (quick == 0u || g.ld32(soundOn) == 0u)
            {
                call(rdram, ctx, runtime, 0x22DCE8u, {}); // Sync
                if (g.ld32(0x1000D000u) & 0x100u) // D8_CHCR busy
                {
                    g.st32(0x1000E020u, 0x100u); // D_PCR: channel 8's DMA condition
                    // sync; sync.p; then wait on bc0f until the DMA is done
                    // PS2RECOMP-QUIRK: bc0f is never taken (the recompiler reads the COP0 condition as set), so
                    // nothing waits here; on the EE this loops until the fromSPR DMA ends
                }
                if (static_cast<int32_t>(call(rdram, ctx, runtime, 0x2F9878u, {movie, g.ld32(0x6BFAA0u), 0x380u})) < 0) // Read
                    g.st32(state, 2u);
            }
            if (g.ld32(state) == 0u)
            {
                // PS2RECOMP-QUIRK: cvt.s.w, mul.s and cvt.w.s go through the PS2 float helpers (cvt.w.s truncates)
                f[0] = cvtsw(static_cast<int32_t>(g.ld32(movie)));
                f[1] = cvtsw(static_cast<int32_t>(g.ld32(movie + 4u)));
                f[2] = std::bit_cast<float>(0x391E55C1u);
                f[0] = mul_s(f[0], f[1]);
                f[0] = mul_s(f[0], f[2]);
                const int32_t budget = cvtws(f[0]);
                std::memcpy(&f[1], &budget, 4);
                g.st32(0x338A00u, static_cast<uint32_t>(budget));
                call(rdram, ctx, runtime, 0x22DCE8u, {}); // Sync
                const uint32_t buffer = call(rdram, ctx, runtime, 0x22F680u, {0x15100u, 1u}); // Alloc
                if (buffer != 0u)
                {
                    setReg64(ctx, 4, g.ld64(0x6B34C8u));
                    setReg(ctx, 5, buffer);
                    setReg(ctx, 6, g.ld32(0x6BFAA0u));
                    setReg(ctx, 7, g.ld32(movie));
                    setReg(ctx, 8, g.ld32(movie + 4u));
                    call(rdram, ctx, runtime, 0x181D20u, {}); // Setup
                    call(rdram, ctx, runtime, 0x22E3E0u, {buffer, 0x102u}); // Send
                }
                if (g.ld32(soundOn) != 0u)
                {
                    if (g.ld32(0x338A10u) != 0u)
                    {
                        if (g.ld32(0x338A0Cu) == 0u)
                        {
                            g.st32(0x338A0Cu, 1u);
                            call(rdram, ctx, runtime, 0x1813C8u, {sound}); // Start
                        }
                    }
                    else if (g.ld32(0x338A0Cu) != 0u)
                    {
                        g.st32(0x338A0Cu, 0u);
                        call(rdram, ctx, runtime, 0x181450u, {sound}); // Stop
                    }
                }
                call(rdram, ctx, runtime, 0x181130u, {sound}); // Update
                if (g.ld32(soundOn) == 0u && call(rdram, ctx, runtime, 0x181748u, {sound}) != 0u) // Ready
                {
                    call(rdram, ctx, runtime, 0x1814C0u, {sound}); // Play
                    g.st32(soundOn, 1u);
                }
                // demux until timer 0 reaches 500
                if (g.ld32(timerCount) < 500u)
                {
                    do
                    {
                        const uint32_t left = g.ld32(chunkLeft);
                        uint32_t at = chunkLeft - left;
                        bool demux = true;
                        if (left == 0u)
                        {
                            const uint32_t got = call(rdram, ctx, runtime, 0x182ED0u, {chunk, 0x4000u}); // ReadChunk
                            g.st32(chunkLeft, got);
                            demux = got != 0u;
                            at = chunk;
                        }
                        if (demux)
                        {
                            const uint32_t used = call(rdram, ctx, runtime, 0x2FDAA8u, {movie, at, g.ld32(chunkLeft)});
                            g.st32(chunkLeft, g.ld32(chunkLeft) - used);
                        }
                    } while (g.ld32(timerCount) < 500u);
                }
            }
        }
        if (g.ld32(state) == 0u)
            return ret(ctx, 0u);
    }
    // a frame
    if (g.ld32(0x338A04u) & 1u)
        call(rdram, ctx, runtime, 0x182870u, {});
    else
        call(rdram, ctx, runtime, 0x182468u, {0u});
    ret(ctx, g.ld32(state));
}
} // namespace fn_00182568

// ===== 0x182870 RestartMovieStream_182870 (was 00182870_RestartMovieStream_182870.cpp) =====
// 0x182870 RestartMovieStream(): stops the movie's IOP stream (StopMcStream_181530 on 0x6BFAF8, [0x6BFAF0] = 0),
// resets the video decoder 0x6BFAA8 (ResetVideoDecoder) and starts the stream again (0x182F78). The ring pointers
// [0x6BFA84] / [0x6BFA88] / [0x6BFA8C] go back to the base [0x6BFA80] (+0x10), and the decoder is fed until it takes
// nothing more: whenever the buffered count [0x6C3B80] is 0 a 0x4000-byte block is read into 0x6BFB80
// (ReadAsync_182ED0, again until it answers bytes), and the decoder (Call2FD6C8Defaults 0x2FDAA8) takes what it can
// from the buffer (from 0x6BFB80 after a read, else 0x6C3B80 - count), which is subtracted from the count.
#include "ps2x_decomp.h"
namespace fn_00182870 {
PS2X_DECOMP(0x182870, RestartMovieStream, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const int saves[6][2] = {{17, 0x40}, {18, 0x30}, {19, 0x20}, {20, 0x10}, {16, 0x50}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);

    uint64_t r[8]; // a0-t3 as the game leaves them
    const auto reload = [&]() { for (int k = 0; k < 8; ++k) r[k] = reg64(ctx, 4 + k); };
    const auto sync = [&]() { for (int k = 0; k < 8; ++k) setReg64(ctx, 4 + k, r[k]); };
    uint64_t &a0 = r[0], &a1 = r[1], &a2 = r[2], &a3 = r[3], &t0 = r[4], &t1 = r[5];
    const auto callAt = [&](uint32_t fn) {
        sync();
        call(rdram, ctx, runtime, fn, {});
        reload();
        return static_cast<uint32_t>(reg64(ctx, 2));
    };
    constexpr uint32_t kDecoder = 0x6BFAA8u, kBlock = 0x6BFB80u, kCount = 0x6C3B80u;
    reload();

    a0 = 0x6BFAF8u;
    g.st32(0x6BFAF0u, 0u);
    callAt(0x181530u); // StopMcStream_181530
    a0 = kDecoder;
    callAt(0x2F98C8u); // ResetVideoDecoder
    callAt(0x182F78u); // StartOrStepStream_182F78
    const uint32_t base = g.ld32(0x6BFA80u);
    t0 = t1 = a0 = a3 = 0x6C0000u;
    a1 = sext(base);
    a2 = sext(base + 0x10u);
    g.st32(0x6BFA88u, base);
    g.st32(0x6BFA8Cu, base + 0x10u);
    g.st32(0x6BFA84u, base + 0x10u);
    g.st32(0x6C3B84u, 0u);
    g.st32(kCount, 0u);
    for (;;)
    {
        const uint32_t count = g.ld32(kCount);
        a1 = sext(kCount - count);
        if (count == 0) // read a block
        {
            uint32_t got;
            do
            {
                a0 = kBlock;
                a1 = 0x4000u;
                got = callAt(0x182ED0u); // ReadAsync_182ED0
                g.st32(kCount, got);
            } while (got == 0);
            a1 = kBlock;
        }
        a2 = sext(g.ld32(kCount));
        a0 = kDecoder;
        const uint32_t taken = callAt(0x2FDAA8u); // Call2FD6C8Defaults
        g.st32(kCount, g.ld32(kCount) - taken);
        if (taken == 0)
            break;
    }

    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    retVoid(ctx);
}
} // namespace fn_00182870

// ===== 0x182990 WriteRingPacket_182990 (was 00182990_WriteRingPacket_182990.cpp) =====
// 0x182990 WriteRingPacket_182990(unused, packet): puts a packet (+8 data, +0xC size; its first word is skipped:
// data + 4, size - 4, stored back) into the ring at 0x6BFAF8. GetRingSpace gives two free parts (p1/n1, p2/n2);
// when they hold less than the packet it returns 0. Otherwise the packet is copied into p1, and the part that does
// not fit into p2 (MemCopy1D7F70), the ring is moved on by the size (AdvanceRing_1816C8) and it returns 1.
#include "ps2x_decomp.h"
namespace fn_00182990 {
PS2X_DECOMP(0x182990, WriteRingPacket_182990, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x30}, {18, 0x20}, {16, 0x40}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    const uint32_t sp = frame.at(0u);
    const uint64_t packetReg = reg64(ctx, 5);
    const uint32_t packet = arg(ctx, 1);
    constexpr uint32_t kRing = 0x6BFAF8u;
    const auto finish = [&](uint32_t result) {
        setReg(ctx, 2, result);
        for (const auto &s : saves)
            std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
        retVoid(ctx);
    };
    setReg64(ctx, 17, packetReg);
    setReg(ctx, 18, 0x6C0000u);
    setReg(ctx, 4, kRing);
    setReg(ctx, 5, sp);
    setReg(ctx, 6, sp | 4u);
    setReg(ctx, 7, sp | 8u);
    setReg(ctx, 8, sp | 0xCu);
    call(rdram, ctx, runtime, 0x181618u, {}); // GetRingSpace(ring, &p1, &n1, &p2, &n2)
    const uint32_t n1 = g.ld32(sp + 4u), n2 = g.ld32(sp + 0xCu);
    setReg(ctx, 7, n1);
    const uint32_t size = g.ld32(packet + 0xCu) - 4u, data = g.ld32(packet + 8u) + 4u;
    setReg(ctx, 3, g.ld32(packet + 0xCu));
    setReg(ctx, 4, g.ld32(packet + 8u));
    setReg(ctx, 6, size);
    setReg(ctx, 5, data);
    g.st32(packet + 0xCu, size);
    const bool tooSmall = static_cast<int32_t>(n1 + n2) < static_cast<int32_t>(size);
    setReg(ctx, 2, tooSmall ? 1u : 0u);
    g.st32(packet + 8u, data);
    if (tooSmall)
        return finish(0);
    const uint32_t rest = size - n1;
    setReg(ctx, 16, rest);
    setReg(ctx, 4, g.ld32(sp));
    if (static_cast<int32_t>(rest) > 0)
    {
        setReg(ctx, 6, size - rest);
        call(rdram, ctx, runtime, 0x1D7F70u, {}); // MemCopy1D7F70(p1, data, n1)
        setReg(ctx, 6, rest);
        setReg(ctx, 2, g.ld32(packet + 8u));
        setReg(ctx, 4, g.ld32(sp + 8u));
        setReg(ctx, 5, g.ld32(packet + 8u) + (g.ld32(packet + 0xCu) - rest));
        call(rdram, ctx, runtime, 0x1D7F70u, {}); // MemCopy1D7F70(p2, data + size - rest, rest)
    }
    else
        call(rdram, ctx, runtime, 0x1D7F70u, {}); // MemCopy1D7F70(p1, data, size)
    setReg(ctx, 5, g.ld32(packet + 0xCu));
    setReg(ctx, 4, kRing);
    call(rdram, ctx, runtime, 0x1816C8u, {}); // AdvanceRing_1816C8(ring, size)
    finish(1);
}
} // namespace fn_00182990

// ===== 0x182A68 DecodeWhileTime_182A68 (was 00182a68_DecodeWhileTime_182A68.cpp) =====
// 0x182A68 DecodeWhileTime_182A68(stream): spends the frame's decode time: while the EE timer 0 count
// (0x10000000) stays within [start, start + [0x338A00]), it feeds the demuxer the way FeedIpuDma_181FE0 does (the
// chunk buffer 0x6BFB80..0x6C3B80 with [0x6C3B80] bytes left, ReadChunk_182ED0 when empty, Demux_2FDAA8). Returns 1.
// It reads the timer register. Tested in kit decomp-e with the hardware model (HWMODEL=1, batch 0877: the timer
// reads climb per case); 4,000 cases match.
#include "ps2x_decomp.h"
namespace fn_00182a68 {
PS2X_DECOMP(0x182A68, DecodeWhileTime_182A68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t timer = 0x10000000u; // T0_COUNT
    const uint32_t chunk = 0x6BFB80u, chunkLeft = 0x6C3B80u;

    setReg(ctx, 6, timer);
    setReg(ctx, 5, 0x340000u);
    const uint32_t start = g.ld32(timer);
    const uint32_t stop = start + g.ld32(0x338A00u);
    if (!(g.ld32(timer) < stop) || g.ld32(timer) < start)
        return ret(ctx, 1u);
    setReg(ctx, 5, g.ld32(chunkLeft));
    for (;;)
    {
        const uint32_t left = g.ld32(chunkLeft);
        bool demux = true;
        uint32_t at = chunkLeft - left;
        setReg(ctx, 5, at);
        if (left == 0u)
        {
            const uint32_t got = call(rdram, ctx, runtime, 0x182ED0u, {chunk, 0x4000u}); // ReadChunk
            setReg(ctx, 5, 0x6C0000u);
            g.st32(chunkLeft, got);
            demux = got != 0u;
            at = chunk;
        }
        if (demux)
        {
            const uint32_t used = call(rdram, ctx, runtime, 0x2FDAA8u, {stream, at, g.ld32(chunkLeft)}); // Demux
            g.st32(chunkLeft, g.ld32(chunkLeft) - used);
        }
        if (!(g.ld32(timer) < stop))
            break;
        const bool wrapped = g.ld32(timer) < start;
        setReg(ctx, 5, g.ld32(chunkLeft));
        if (wrapped)
            break;
    }
    ret(ctx, 1u);
}
} // namespace fn_00182a68

// ===== 0x182B70 CountDown338A08 (was 00182b70_CountDown338A08.cpp) =====
// 0x182B70 CountDown338A08(): the counter at 0x338A08 goes down by one; when it gets to 0 the word at
// 0x6C3B84 is set to 2; returns 1
#include "ps2x_decomp.h"
namespace fn_00182b70 {
PS2X_DECOMP(0x182B70, CountDown338A08, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t left = g.ld32(0x338A08u) - 1;
    g.st32(0x338A08u, left);
    if (left == 0)
        g.st32(0x6C3B84u, 2);
    ret(ctx, 1);
}
} // namespace fn_00182b70

// ===== 0x182B98 SetGlobal338A10_182B98 (was 00182b98_SetGlobal338A10_182B98.cpp) =====
// 0x182B98 SetGlobal338A10_182B98(value): the word at 0x338A10 = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"
namespace fn_00182b98 {
PS2X_DECOMP(0x182B98, SetGlobal338A10_182B98, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x338A10u, value);
    ret(ctx, 0x340000u);
}
} // namespace fn_00182b98

// ===== 0x182BA8 Return1_182BA8 (was 00182ba8_Return1_182BA8.cpp) =====
// 0x182BA8 Return1_182BA8(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_00182ba8 {
PS2X_DECOMP(0x182BA8, Return1_182BA8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_00182ba8

// ===== 0x182BB0 OpenStreamFile_182BB0 (was 00182bb0_OpenStreamFile_182BB0.cpp) =====
// 0x182BB0 OpenStreamFile(path, offset): opens a stream file into the stream state at 0x6C3BC0. A path "dev:name"
// whose device is the one at 0x697E78 (the disc) has its name upper-cased with '/' made '\\' and becomes "%s%s"
// (0x697E90) with ";1" unless it has a ';' (0x697E80 / 0x697E88), and is read from the disc: the IOP buffer
// (Query324BB8Small 0x3266B0 with 0x28010, rounded to 16, at +0x2C, SifRpcRequest5 / 0x296AD8), the file looked up
// (Call295EF8NoFlags 0x2961F8 into +8; on failure the buffer is freed and 0 returned), size +4 from +0xC, the start
// sector moved by offset / 0x800 and the read started (SifRpcRequest1 0x296EB8). Any other path ("%s%s" 0x697E98,
// with the device at 0x697EA0 when there is none) is opened through sceOpen (0x8001) into +0x30, waited on with
// sceIoctl, sized with sceStdioGetstat (+4) and sought to offset; then [0x338A18] = 0. +0 says which. Returns 1.
#include "ps2x_decomp.h"
namespace fn_00182bb0 {
PS2X_DECOMP(0x182BB0, OpenStreamFile, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t path = arg(ctx, 0);
    const uint64_t offset = reg64(ctx, 5);
    const Frame frame(ctx, 0x210);
    const uint32_t full = frame.at(0), device = frame.at(0x100), request = frame.at(0x140), stat = frame.at(0x150),
                   status = frame.at(0x190);
    const int saves[7][2] = {{19, 0x1D0}, {20, 0x1C0}, {18, 0x1E0}, {16, 0x200}, {17, 0x1F0}, {21, 0x1B0}, {31, 0x1A0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { return call(rdram, ctx, runtime, fn, {}); };
    const auto args = [&](std::initializer_list<uint32_t> v) {
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    constexpr uint32_t kStream = 0x6C3BC0u, kIndex = 0x317238u, kSprintf = 0x313F10u, kUpper = 0x6B11D1u;

    args({path, 0x3Au});
    uint32_t colon = callAt(kIndex); // index(path, ':')
    if (colon != 0)
    {
        const uint32_t devLen = colon - path;
        args({device, path, devLen});
        ++colon; // the name
        callAt(0x312FA8u); // strncpy
        g.st8(device + devLen, 0u);
        args({device, 0x697E78u});
        if (callAt(0x31287Cu) == 0) // strcmp: the disc
        {
            setReg(ctx, 4, colon);
            const uint32_t len = callAt(0x312AE0u); // strlen
            g.st32(kStream, 1u);
            if (static_cast<int32_t>(len) > 0)
                for (uint32_t p = colon, left = len; left != 0; --left, ++p)
                {
                    if (static_cast<int8_t>(g.ld8(p)) == '/')
                        g.st8(p, '\\');
                    const int32_t c = static_cast<int8_t>(g.ld8(p));
                    const bool lower = (g.ld8(kUpper + static_cast<uint32_t>(c)) & 2u) != 0;
                    g.st8(p, static_cast<uint8_t>(lower ? c - 0x20 : c));
                }
            args({path, 0x3Bu});
            const uint32_t version = callAt(kIndex) != 0 ? 0x697E80u : 0x697E88u;
            args({full, 0x697E90u, colon, version});
            callAt(kSprintf);
        }
        else
        {
            g.st32(kStream, 0u);
            args({full, 0x697E98u, device, colon});
            callAt(kSprintf);
        }
    }
    else // no device: the default one
    {
        g.st32(device, g.ld32(0x697EA0u));
        g.st16(device + 4u, g.ld16(0x697EA4u));
        g.st32(kStream, 0u);
        args({full, 0x697E98u, device, path});
        callAt(kSprintf);
    }

    if (g.ld32(kStream) != 0) // from the disc
    {
        setReg(ctx, 4, 0x28010u);
        const uint32_t buffer = callAt(0x3266B0u); // Query324BB8Small
        g.st32(kStream + 0x2Cu, buffer);
        args({0x50u, 5u, ((buffer + 0xFu) >> 4) << 4});
        callAt(0x296E88u); // SifRpcRequest5
        setReg(ctx, 4, 0u);
        callAt(0x296AD8u);
        args({kStream + 8u, full});
        if (callAt(0x2961F8u) == 0) // Call295EF8NoFlags
        {
            setReg(ctx, 4, g.ld32(kStream + 0x2Cu));
            callAt(0x326798u); // Forward326798To326720
            return finish(0u);
        }
        g.st8(request, 0u);
        g.st32(kStream + 4u, g.ld32(kStream + 0xCu));
        g.st8(request + 1u, 0u);
        g.st8(request + 2u, 0u);
        if (offset != 0)
            g.st32(kStream + 8u, g.ld32(kStream + 8u) + static_cast<uint32_t>(static_cast<int64_t>(offset << 21) >> 32));
        args({g.ld32(kStream + 8u), request});
        callAt(0x296EB8u); // SifRpcRequest1
        return finish(1u);
    }

    args({full, 0x8001u});
    g.st32(kStream + 0x30u, callAt(0x3257D8u)); // sceOpen
    do
    {
        args({g.ld32(kStream + 0x30u), 1u, status});
        callAt(0x326090u); // sceIoctl
    } while (g.ld32(status) == 1u);
    args({full, stat});
    if (callAt(0x326448u) == 0) // sceStdioGetstat
        g.st32(kStream + 4u, g.ld32(stat + 8u));
    setReg(ctx, 4, g.ld32(kStream + 0x30u));
    setReg64(ctx, 5, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(offset))));
    setReg(ctx, 6, 0u);
    callAt(0x325BE0u); // sceLseek
    g.st32(0x338A18u, 0u);
    finish(1u);
}
} // namespace fn_00182bb0

// ===== 0x182E80 Shutdown_182E80 (was 00182e80_Shutdown_182E80.cpp) =====
// 0x182E80 Shutdown_182E80(): with the object at 0x6C3BC0: when its +0 is set, func_296F28 (0x296F28)() and
// func_326798 (0x326798)(its +0x2C); else func_325A68 (0x325A68)(its +0x30); returns 1
#include "ps2x_decomp.h"
namespace fn_00182e80 {
PS2X_DECOMP(0x182E80, Shutdown_182E80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sys = 0x6C3BC0u;
    if (g.ld32(sys) != 0)
    {
        call(rdram, ctx, runtime, 0x296F28u);
        call(rdram, ctx, runtime, 0x326798u, {g.ld32(sys + 0x2C)});
    }
    else
    {
        call(rdram, ctx, runtime, 0x325A68u, {g.ld32(sys + 0x30)});
    }
    ret(ctx, 1);
}
} // namespace fn_00182e80

// ===== 0x182ED0 ReadAsync_182ED0 (was 00182ed0_ReadAsync_182ED0.cpp) =====
// 0x182ED0 ReadAsync_182ED0(buffer, bytes): with the reader at the word 0x6C3BC0 set: returns func_296F60
// (0x296F60)(bytes >> 11, buffer, 0, &status) << 11 (sectors to bytes). Otherwise the stream 0x6C3BF0 is used: the
// first call starts the read (func_325E20 (0x325E20)(stream, buffer, bytes), busy flag at the word 0x338A18 = 1),
// every call polls it (func_326090 (0x326090)(stream, 1, &status)); returns bytes and clears the flag once status
// is 0, else 0
#include "ps2x_decomp.h"
namespace fn_00182ed0 {
PS2X_DECOMP(0x182ED0, ReadAsync_182ED0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t buffer = reg64(ctx, 4), bytes = reg64(ctx, 5);
    const Frame frame(ctx, 0x50);
    if (g.ld32(0x6C3BC0u) != 0)
    {
        setReg64(ctx, 5, buffer);
        setReg(ctx, 4, static_cast<uint32_t>(static_cast<int32_t>(static_cast<uint32_t>(bytes)) >> 11));
        setReg(ctx, 6, 0);
        setReg(ctx, 7, frame.at(0));
        call(rdram, ctx, runtime, 0x296F60u);
        return ret(ctx, reg(ctx, 2) << 11);
    }
    const uint32_t kBusy = 0x338A18u;
    if (g.ld32(kBusy) == 0)
    {
        setReg(ctx, 4, g.ld32(0x6C3BF0u));
        setReg64(ctx, 5, buffer);
        setReg64(ctx, 6, bytes);
        call(rdram, ctx, runtime, 0x325E20u);
        g.st32(kBusy, 1);
    }
    call(rdram, ctx, runtime, 0x326090u, {g.ld32(0x6C3BF0u), 1, frame.at(4)});
    if (g.ld32(frame.at(4)) != 0)
        return ret(ctx, 0);
    g.st32(kBusy, 0);
    setReg64(ctx, 2, bytes);
    retVoid(ctx);
}
} // namespace fn_00182ed0

// ===== 0x182F78 StartOrStepStream_182F78 (was 00182f78_StartOrStepStream_182F78.cpp) =====
// 0x182F78 StartOrStepStream_182F78(): when the word at 0x6C3BC0 is 0, func_325BE0 (0x325BE0)(the word at
// 0x6C3BF0, 0, 0); else func_296EF0 (0x296EF0)(the word at 0x6C3BC8); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00182f78 {
PS2X_DECOMP(0x182F78, StartOrStepStream_182F78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 3, 0x6C0000u);
    if (g.ld32(0x6C3BC0u) == 0)
        call(rdram, ctx, runtime, 0x325BE0u, {g.ld32(0x6C3BF0u), 0, 0});
    else
        call(rdram, ctx, runtime, 0x296EF0u, {g.ld32(0x6C3BC8u)});
    retVoid(ctx);
}
} // namespace fn_00182f78

// ===== 0x182FC0 ReadRecords_182FC0 (was 00182fc0_ReadRecords_182FC0.cpp) =====
// 0x182FC0 ReadRecords_182FC0(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6C3BF8)) and walks its records {size, type, data...} until a
// size of 0: type 0 goes to AssignRef1FECD8 (0x1FF3D0)(obj + 0x38, obj + 0x44, its data, 0), type 1 to the same
// with obj + 0x4C. Each step moves the cursor by the size and calls
// SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_00182fc0 {
PS2X_DECOMP(0x182FC0, ReadRecords_182FC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6C3BF8u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        if (type == 0)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, record + 8, 0});
        else if (type == 1)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x4C, record + 8, 0});
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_00182fc0

// ===== 0x183090 DrawBars_183090 (was 00183090_DrawBars_183090.cpp) =====
// 0x183090 DrawBars_183090(unused, texture): saves render states 9 / 2 / 0xE / 6 / 8 / 0xC / 7 (get hook 0x730FEC,
// out-words on the stack) and sets them to 2 / 3 / 0 / 0 / 0 / 1 / 2 (set hook 0x730FE8). With a texture it also
// sets state 1 to 0 and draws two 512 x 40 bars, at y = 0 and y = 408, from a cleared 0x100-byte quad block on the
// stack (memset) with the quad set 0x697F20 (func_1B38A8 (0x1B38A8) with x/y/w/h in f12-f15, the depth 0x730FE0
// in f16, 1 / texture+0x80 in f17, f18 / f19 = 0 and 1.0 at sp+0 / sp+8; then CallHook730FF8_4 (0x1B3FE0)(quad, 4)).
// Puts the seven states back and returns the last hook's answer.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00183090 {
PS2X_DECOMP(0x183090, DrawBars_183090, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t texture = arg(ctx, 1);
    const Frame frame(ctx, 0x1B0);
    const uint32_t hooks = 0x730FC8u;
    const uint32_t setState = hooks + 0x20, getState = hooks + 0x24;
    static const uint32_t kStates[7] = {9, 2, 0xE, 6, 8, 0xC, 7};
    static const uint32_t kValues[7] = {2, 3, 0, 0, 0, 1, 2};

    for (uint32_t k = 0; k < 7; ++k)
        call(rdram, ctx, runtime, g.ld32(getState), {kStates[k], frame.at(0x110 + 4 * k)});
    for (uint32_t k = 0; k < 7; ++k)
        call(rdram, ctx, runtime, g.ld32(setState), {kStates[k], kValues[k]});

    if (texture != 0)
    {
        call(rdram, ctx, runtime, g.ld32(setState), {1, 0});
        const float one = fbits(0x3F800000u), zero = 0.0f;
        // PS2RECOMP-QUIRK: div.s goes through the recompiler's FPU helper.
        const float texScale = div_s(one, g.ldf(texture + 0x80));
        const uint32_t quad = frame.at(0x10);
        call(rdram, ctx, runtime, 0x3124F4u, {quad, 0, 0x100}); // memset
        const auto drawBar = [&](float y) {
            g.stf(frame.at(0), one);
            g.stf(frame.at(8), one);
            ctx->f[12] = zero;
            ctx->f[13] = y;
            ctx->f[14] = fbits(0x44000000u); // 512
            ctx->f[15] = fbits(0x42200000u); // 40
            ctx->f[16] = g.ldf(hooks + 0x18);
            ctx->f[17] = texScale;
            ctx->f[18] = zero;
            ctx->f[19] = zero;
            call(rdram, ctx, runtime, 0x1B38A8u, {quad, 0x697F20u, 0});
            call(rdram, ctx, runtime, 0x1B3FE0u, {quad, 4});
        };
        drawBar(zero);
        drawBar(fbits(0x43CC0000u)); // 408
    }

    uint32_t answer = 0;
    for (uint32_t k = 0; k < 7; ++k)
        answer = call(rdram, ctx, runtime, g.ld32(setState), {kStates[k], g.ld32(frame.at(0x110 + 4 * k))});
    ret(ctx, answer);
}
} // namespace fn_00183090

// ===== 0x183338 FileStatics_183338 (was 00183338_FileStatics_183338.cpp) =====
// 0x183338 FileStatics_183338(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6C3BF8 = func_1FC9A8 (0x1FC9A8)(0x697F10) and the
// pool
// at 0x6C3C00 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x697F10, New1833F8_1833B0 (0x1833B0), 0x58));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00183338 {
PS2X_DECOMP(0x183338, FileStatics_183338, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6C3BF8u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x697F10u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6C3C00u, 0x697F10u, 0x1833B0u, 0x58});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6C3C00u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00183338

// ===== 0x1833B0 New1833F8_1833B0 (was 001833b0_New1833F8_1833B0.cpp) =====
// 0x1833B0 New1833F8_1833B0(owner): allocates 0x58 bytes (func_2023C0 (0x2023C0)(0x58, 2)),
// constructs it with func_1833F8 (0x1833F8)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_001833b0 {
PS2X_DECOMP(0x1833B0, New1833F8_1833B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x58, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x1833F8u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_001833b0

// ===== 0x1833F8 Construct_1833F8 (was 001833f8_Construct_1833F8.cpp) =====
// 0x1833F8 Construct_1833F8(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// vtables +0x3C = 0x697EA8 and +0x34 = 0x697EC8, the members at +0x44, +0x4C set up (func_1FEF98 (0x1FEF98)); +0x54 =
// 0; then func_1FF260 (0x1FF260)(obj + 0x38, 0x6F8918, 0, 0xF); returns obj
#include "ps2x_decomp.h"
namespace fn_001833f8 {
PS2X_DECOMP(0x1833F8, Construct_1833F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x697EA8u);
    g.st32(o + 0x34, 0x697EC8u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x44});
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x4C});
    g.st32(o + 0x54, 0);
    call(rdram, ctx, runtime, 0x1FF260u, {o + 0x38, 0x6F8918u, 0, 0xF});
    g.st32(o + 0x54, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_001833f8

// ===== 0x183468 Destruct_183468 (was 00183468_Destruct_183468.cpp) =====
// 0x183468 Destruct_183468(obj, flags): vtables +0x3C = 0x697EA8 and +0x34 = 0x697EC8; for the members +0x44 and +0x4C:
// func_1FEC30 (0x1FEC30)(obj + 0x38, m) and func_1FEB08 (0x1FEB08)(m); leaves the list 0x6F8918 (func_1FEC30(obj +
// 0x38, list)); destroys the members (DeletingDtor (0x1FEFB0)(m, 2), +0x4C first); then the base func_13C210
// (0x13C210)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_00183468 {
PS2X_DECOMP(0x183468, Destruct_183468, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x3C, 0x697EA8u);
    g.st32(obj + 0x34, 0x697EC8u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x4C});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x4C});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8918u});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x4C, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x44, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_00183468

// ===== 0x183530 HandleMessage_183530 (was 00183530_HandleMessage_183530.cpp) =====
// 0x183530 HandleMessage_183530(obj, msg): when msg->+0 is obj->+0x44, obj->+0x54 = 1; when it is obj->+0x4C,
// +0x54 = 0; when it is the word at 0x6F8918 and +0x54 is set and msg->+4 is set, func_183090 (0x183090)(obj, its
// +0xC)
#include "ps2x_decomp.h"
namespace fn_00183530 {
PS2X_DECOMP(0x183530, HandleMessage_183530, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 6, id);
    if (id == g.ld32(obj + 0x44))
    {
        g.st32(obj + 0x54, 1);
        ret(ctx, 1);
        return;
    }
    setReg(ctx, 2, 0x700000u);
    if (id == g.ld32(obj + 0x4C))
    {
        g.st32(obj + 0x54, 0);
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(0x6F8918u))
    {
        setReg(ctx, 2, g.ld32(obj + 0x54));
        if (g.ld32(obj + 0x54) != 0 && g.ld32(msg + 4) != 0)
            call(rdram, ctx, runtime, 0x183090u, {obj, g.ld32(g.ld32(msg + 4) + 0xC)});
    }
    retVoid(ctx);
}
} // namespace fn_00183530

// ===== 0x183598 StaticConstructors_183598 (was 00183598_StaticConstructors_183598.cpp) =====
// 0x183598 StaticConstructors_183598(): runs the static constructors of one source file: func_183338 (0x183338)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00183598 {
PS2X_DECOMP(0x183598, StaticConstructors_183598, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x183338u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00183598

// ===== 0x1835B8 StaticDestructors_1835B8 (was 001835b8_StaticDestructors_1835B8.cpp) =====
// 0x1835B8 StaticDestructors_1835B8(): runs the static destructors of one source file: func_183338 (0x183338)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001835b8 {
PS2X_DECOMP(0x1835B8, StaticDestructors_1835B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x183338u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001835b8

// ===== 0x1835D8 Destruct_1835D8 (was 001835d8_Destruct_1835D8.cpp) =====
// 0x1835D8 Destruct_1835D8(obj, flags): vtables 0x697FD0 (+0x3C) / 0x697FF0 (+0x34), unregisters +0x38 from 0x6CBD00
// and 0x6CBCF0 (ReleaseRef 0x1FEC30; func_1FEB08 0x1FEB08 on 0x6CBD00, 0x6CBCF0, 0x6CBCF8), clears the word its
// target (+0xA0->+0x20) points at, and while running (+0x9C) tells 0x6CBCF8 its name ({handle, obj + 0x8C} to
// NotifyAndRelease 0x1FF460 unless null or empty), stops (ClearField9C_183EE8 0x183EE8) and unregisters from 0x6F8880.
// Ends with Destroy_111978 (0x111978)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_001835d8 {
PS2X_DECOMP(0x1835D8, Destruct_1835D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x80);
    const uint32_t listener = obj + 0x38, pair = frame.at(0);
    g.st32(obj + 0x3C, 0x697FD0u);
    g.st32(obj + 0x34, 0x697FF0u);
    setReg(ctx, 2, 0x697FD0u);
    setReg(ctx, 3, 0x697FF0u);
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6CBD00u});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6CBCF0u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6CBD00u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6CBCF0u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6CBCF8u});
    if (const uint32_t target = g.ld32(obj + 0xA0); target != 0)
        if (const uint32_t word = g.ld32(target + 0x20); word != 0)
            g.st32(word, 0);
    if (g.ld32(obj + 0x9C) != 0)
    {
        const uint32_t handle = g.ld32(0x6CBCF8u);
        setReg(ctx, 5, obj + 0x8C);
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        {
            g.st32(pair, handle);
            g.st32(pair + 4, obj + 0x8C);
            call(rdram, ctx, runtime, 0x1FF460u, {pair, obj + 0x8C});
        }
        call(rdram, ctx, runtime, 0x183EE8u, {obj});
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    }
    else
        setReg(ctx, 2, 0x700000u);
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x111978u);
    retVoid(ctx);
}
} // namespace fn_001835d8

// ===== 0x1836F8 HandleMessage_1836F8 (was 001836f8_HandleMessage_1836F8.cpp) =====
// 0x1836F8 HandleMessage_1836F8(obj, msg): msg = {id, data}. Ids obj+0x60 / obj+0x68 are ignored. The id at
// 0x6CBCF0 with data->name equal to obj+0x8C (StrEqual 0x197160) starts the camera (Start_183E40 0x183E40); the id
// at 0x6CBD00 (when +0x9C is set) moves it (StepTowards (0x276498)(obj->+0xA0->+0x20, data) at the speed
// obj->+0xA4->+0xC, or SetField9CTo3 (0x183EF0) without data / data->+8); the id at 0x6F8880 steps it
// (StepCamera_183A90 (0x183A90)(obj, msg) with data->+8 as f12). v0 is what the game leaves there.
#include "ps2x_decomp.h"
namespace fn_001836f8 {
PS2X_DECOMP(0x1836F8, HandleMessage_1836F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x20);
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(obj + 0x60))
        return ret(ctx, id);
    if (id == g.ld32(obj + 0x68))
        return ret(ctx, 0x6D0000u);
    if (id == g.ld32(0x6CBCF0u))
    {
        // with no data this falls through to the next id check
        if (const uint32_t data = g.ld32(msg + 4); data != 0)
        {
            const uint32_t name = g.ld32(data);
            if (name == 0)
                return ret(ctx, 0x6D0000u);
            setReg(ctx, 4, name);
            setReg(ctx, 5, g.ld32(obj + 0x8C));
            if (call(rdram, ctx, runtime, 0x197160u) == 0)
                return retVoid(ctx);
            call(rdram, ctx, runtime, 0x183E40u, {obj});
            return retVoid(ctx);
        }
    }
    if (id == g.ld32(0x6CBD00u))
    {
        if (g.ld32(obj + 0x9C) == 0)
            return ret(ctx, 0u);
        const uint32_t data = g.ld32(msg + 4);
        setReg(ctx, 5, data);
        if (data == 0 || g.ld32(data + 8) == 0)
        {
            setReg(ctx, 2, data == 0 ? g.ld32(obj + 0x9C) : 0u);
            call(rdram, ctx, runtime, 0x183EF0u, {obj});
            return retVoid(ctx);
        }
        ctx->f[12] = g.ldf(g.ld32(obj + 0xA4) + 0xC);
        setReg(ctx, 3, g.ld32(obj + 0xA0));
        setReg(ctx, 2, g.ld32(obj + 0xA4));
        setReg(ctx, 4, g.ld32(g.ld32(obj + 0xA0) + 0x20));
        call(rdram, ctx, runtime, 0x276498u);
        return retVoid(ctx);
    }
    if (id != g.ld32(0x6F8880u))
        return ret(ctx, 0x700000u);
    const uint32_t data = g.ld32(msg + 4);
    setReg(ctx, 2, data);
    ctx->f[12] = g.ldf(data + 8);
    setReg(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x183A90u);
    retVoid(ctx);
}
} // namespace fn_001836f8

// ===== 0x1837F0 ReadRecords_1837F0 (was 001837f0_ReadRecords_1837F0.cpp) =====
// 0x1837F0 ReadRecords_1837F0(obj, src): func_111670 (0x111670)(obj, src), then two passes over src with the chunk
// reader (InitPair_1FC320 (0x1FC700), SkipToNextChunk (0x1FC320)(&reader, 1)): records {size, type, data...} of type 0
// in the chunk 0x701A68 name a part (FindNamedA4 (0x183D68)(obj, data)); the last one of type 0 in the chunk 0x6C3C08
// is kept as obj+0x8C = its data. v0 = the last cursor of the second pass (0 without records).
#include "ps2x_decomp.h"
namespace fn_001837f0 {
PS2X_DECOMP(0x1837F0, ReadRecords_1837F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x60);
    const uint32_t first = frame.at(0), second = frame.at(0x10);
    call(rdram, ctx, runtime, 0x111670u);
    setReg(ctx, 4, first);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x701A68u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(first)) != 0)
    {
        do
        {
            const uint32_t record = g.ld32(first);
            if (g.ld32(record + 4) == 0)
                call(rdram, ctx, runtime, 0x183D68u, {obj, record + 8});
            const uint32_t at = g.ld32(first);
            g.st32(first, at + g.ld32(at));
            call(rdram, ctx, runtime, 0x1FC320u, {first, 1});
        } while (g.ld32(g.ld32(first)) != 0);
    }
    setReg(ctx, 4, second);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6C3C08u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(second)) == 0)
        return ret(ctx, 0u);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(second);
        if (g.ld32(record + 4) == 0)
            g.st32(obj + 0x8C, record + 8);
        const uint32_t at = g.ld32(second);
        g.st32(second, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {second, 1});
        cursor = g.ld32(second);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_001837f0

// ===== 0x183900 SetupHierarchy_183900 (was 00183900_SetupHierarchy_183900.cpp) =====
// 0x183900 SetupHierarchy_183900(obj): takes the clump obj+0xA8's hierarchy (Query2266F0 (0x206F90)) into +0xA0,
// sets its flags 0x3000, attaches it (RpHAnimHierarchyAttach (0x250638)), sets its callback 0x183DF0 (SetFields18
// (0x276450)(its +0x20, 0x183DF0, obj)), resets every node matrix (+8, 64 bytes each, count +4) to identity with
// the 0x20003 flags, calls CountStride (0x276338)(obj+0xA4), keeps the LTM of the clump's camera frame (
// RpClumpForAllCameras (0x2551E0)(clump, 0x183DD0, &camera), RwFrameGetLTM (0x226528)) in +0xAC and the node with id
// 9998 (0x270E; list +0x10, 16 bytes each, its +0xC plus 0x10) in +0xB0 (0 when none). v0 = that node.
#include "ps2x_decomp.h"
namespace fn_00183900 {
PS2X_DECOMP(0x183900, SetupHierarchy_183900, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t hierarchy = call(rdram, ctx, runtime, 0x206F90u, {g.ld32(obj + 0xA8)});
    g.st32(obj + 0xA0, hierarchy);
    g.st32(hierarchy, g.ld32(hierarchy) | 0x3000u);
    call(rdram, ctx, runtime, 0x250638u, {g.ld32(obj + 0xA0)});
    call(rdram, ctx, runtime, 0x276450u, {g.ld32(g.ld32(obj + 0xA0) + 0x20), 0x183DF0u, obj});
    auto matrixOf = [&](int32_t i) { return g.ld32(g.ld32(obj + 0xA0) + 8) + static_cast<uint32_t>(i) * 64; };
    if (static_cast<int32_t>(g.ld32(g.ld32(obj + 0xA0) + 4)) > 0)
    {
        ctx->f[1] = 1.0f;
        ctx->f[0] = 0.0f;
        int32_t i = 0;
        do
        {
            uint32_t m = matrixOf(i);
            for (uint32_t off : {0x0u, 0x28u, 0x14u})
                g.stf(m + off, 1.0f);
            m = matrixOf(i);
            for (uint32_t off : {0x4u, 0x10u, 0x8u})
                g.stf(m + off, 0.0f);
            m = matrixOf(i);
            for (uint32_t off : {0x18u, 0x24u, 0x20u})
                g.stf(m + off, 0.0f);
            m = matrixOf(i);
            for (uint32_t off : {0x30u, 0x38u, 0x34u})
                g.stf(m + off, 0.0f);
            m = matrixOf(i);
            g.st32(m + 0xC, g.ld32(m + 0xC) | 0x20003u);
            ++i;
        } while (i < static_cast<int32_t>(g.ld32(g.ld32(obj + 0xA0) + 4)));
    }
    call(rdram, ctx, runtime, 0x276338u, {g.ld32(obj + 0xA4)});
    const uint32_t camera = frame.at(0);
    g.st32(camera, 0);
    call(rdram, ctx, runtime, 0x2551E0u, {g.ld32(obj + 0xA8), 0x183DD0u, camera});
    g.st32(obj + 0xAC, call(rdram, ctx, runtime, 0x226528u, {g.ld32(g.ld32(camera) + 4)}));
    const uint32_t h = g.ld32(obj + 0xA0);
    const int32_t count = static_cast<int32_t>(g.ld32(h + 4));
    uint32_t found = 0;
    uint32_t entry = g.ld32(h + 0x10);
    for (int32_t i = 0; i < count; ++i, entry += 0x10)
        if (g.ld32(entry) == 0x270Eu)
        {
            found = g.ld32(entry + 0xC) + 0x10;
            break;
        }
    g.st32(obj + 0xB0, found);
    ret(ctx, found);
}
} // namespace fn_00183900

// ===== 0x183A90 StepCamera_183A90 (was 00183a90_StepCamera_183A90.cpp) =====
// 0x183A90 StepCamera_183A90(cam): by state +0x9C: 1 and 2 update the camera's clump (func_275930 (0x275930) on
// cam->+0xA0->+0x20, func_250BC8 (0x250BC8)(cam->+0xA0)) and its view angle (UpdateFov_183F20 (0x183F20)); 1 also
// selects it (Select_113D00 (0x113D00)(cam->+0x4C, cam, 0)) and moves on to state 2 (returns 2). State 3 sends the
// sound handle at 0x6CBCF8 the message {handle, cam + 0x8C} (NotifyAndRelease (0x1FF460), unless it is the null one at
// 0x701A70 or empty), goes back to state 0 and leaves the list 0x6F8880 (ReleaseRef (0x1FEC30)(cam + 0x38, list)).
// States below 1 return 1; others return 0x6D0000 (what the game leaves in v0).
#include "ps2x_decomp.h"
namespace fn_00183a90 {
PS2X_DECOMP(0x183A90, StepCamera_183A90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t camWhole = reg64(ctx, 4);
    const uint32_t cam = static_cast<uint32_t>(camWhole);
    const Frame frame(ctx, 0x30);
    const int32_t state = static_cast<int32_t>(g.ld32(cam + 0x9C));
    if (state == 1 || state == 2)
    {
        call(rdram, ctx, runtime, 0x275930u, {g.ld32(g.ld32(cam + 0xA0) + 0x20)});
        call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(cam + 0xA0)});
        setReg64(ctx, 4, camWhole);
        call(rdram, ctx, runtime, 0x183F20u);
        if (state == 2)
            return retVoid(ctx);
        setReg(ctx, 4, g.ld32(cam + 0x4C));
        setReg64(ctx, 5, camWhole);
        setReg(ctx, 6, 0);
        call(rdram, ctx, runtime, 0x113D00u);
        g.st32(cam + 0x9C, 2);
        return ret(ctx, 2u);
    }
    if (state < 2)
        return ret(ctx, 1u);
    if (state != 3)
        return ret(ctx, 0x6D0000u);
    const uint32_t handle = g.ld32(0x6CBCF8u);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
    {
        const uint32_t pair = frame.at(0);
        g.st32(pair, handle);
        g.st32(pair + 4, cam + 0x8C);
        call(rdram, ctx, runtime, 0x1FF460u, {pair});
    }
    g.st32(cam + 0x9C, 0);
    call(rdram, ctx, runtime, 0x1FEC30u, {cam + 0x38, 0x6F8880u});
    retVoid(ctx);
}
} // namespace fn_00183a90

// ===== 0x183B88 FileStatics_183B88 (was 00183b88_FileStatics_183B88.cpp) =====
// 0x183B88 FileStatics_183B88(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6C3C08 = func_1FC9A8 (0x1FC9A8)(0x698088) and the
// pool
// at 0x6C3C10 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x698088, New183C48_183C00 (0x183C00), 0xB8));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00183b88 {
PS2X_DECOMP(0x183B88, FileStatics_183B88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6C3C08u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x698088u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6C3C10u, 0x698088u, 0x183C00u, 0xB8});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6C3C10u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00183b88

// ===== 0x183C00 New183C48_183C00 (was 00183c00_New183C48_183C00.cpp) =====
// 0x183C00 New183C48_183C00(owner): allocates 0xB8 bytes (func_2023C0 (0x2023C0)(0xB8, 2)),
// constructs it with func_183C48 (0x183C48)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00183c00 {
PS2X_DECOMP(0x183C00, New183C48_183C00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xB8, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x183C48u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00183c00

// ===== 0x183C48 Construct_183C48 (was 00183c48_Construct_183C48.cpp) =====
// 0x183C48 Construct_183C48(obj, owner): base constructor Construct_111890 (0x111890)(obj, owner, 0), clears
// +0x9C..+0xB4, vtables 0x697FD0 (+0x3C) / 0x697FF0 (+0x34), sets up the ids 0x6CBCF0 / 0x6CBCF8 / 0x6CBD00 (func_1FE690
// (0x1FE690)(id, name 0x697F88 / 0x697FA8 / 0x697FB0, 0x697F98)), registers +0x38 for 0x6CBCF0 (with 0x697F98) and
// 0x6CBD00 (Call1FECD8IfNot701A70 0x1FF260, flags 0x8000), makes its part (Call1FE338_6A3640 (0x200F70)(owner, obj +
// 0x38)) into +0xA8 and clears +0x8C. Returns obj.
#include "ps2x_decomp.h"
namespace fn_00183c48 {
PS2X_DECOMP(0x183C48, Construct_183C48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t owner = reg64(ctx, 5);
    const Frame frame(ctx, 0x70);
    const uint32_t listener = obj + 0x38;
    setReg(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x111890u);
    for (uint32_t off : {0x9Cu, 0xA0u, 0xA4u, 0xACu, 0xB0u, 0xB4u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x3C, 0x697FD0u);
    g.st32(obj + 0x34, 0x697FF0u);
    setReg(ctx, 3, 0x697FD0u);
    setReg(ctx, 2, 0x697FF0u);
    call(rdram, ctx, runtime, 0x1FE690u, {0x6CBCF0u, 0x697F88u, 0x697F98u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6CBCF8u, 0x697FA8u, 0x697F98u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6CBD00u, 0x697FB0u, 0x697F98u});
    call(rdram, ctx, runtime, 0x1FF260u, {listener, 0x6CBCF0u, 0x697F98u, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {listener, 0x6CBD00u, 0, 0x8000u});
    setReg64(ctx, 4, owner);
    setReg(ctx, 5, listener);
    g.st32(obj + 0xA8, call(rdram, ctx, runtime, 0x200F70u));
    g.st32(obj + 0x8C, 0);
    ret(ctx, obj);
}
} // namespace fn_00183c48

// ===== 0x183D68 FindNamedA4 (was 00183d68_FindNamedA4.cpp) =====
// 0x183D68 FindNamedA4(obj, key): found = FindByKey16 (0x2018F0)(key, buf, 0, buf + 4) with buf on the
// stack; 0 when not found or StrEqual (0x197160)(0x697FB8, buf->+0) is 0 (all 64 bits); else obj->+0xA4 =
// found->+0x18 and returns it
#include "ps2x_decomp.h"
namespace fn_00183d68 {
PS2X_DECOMP(0x183D68, FindNamedA4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), key = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t found = call(rdram, ctx, runtime, 0x2018F0u, {key, frame.at(0), 0, frame.at(4)});
    const uint32_t name = g.ld32(frame.at(0));
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x197160u, {0x697FB8u, name});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t v = g.ld32(found + 0x18);
    g.st32(obj + 0xA4, v);
    ret(ctx, v);
}
} // namespace fn_00183d68

// ===== 0x183DD0 StoreIfSet_183DD0 (was 00183dd0_StoreIfSet_183DD0.cpp) =====
// 0x183DD0 StoreIfSet_183DD0(value, out): *out = value when value isn't 0; returns value
#include "ps2x_decomp.h"
namespace fn_00183dd0 {
PS2X_DECOMP(0x183DD0, StoreIfSet_183DD0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t value = reg64(ctx, 4);
    if (value != 0)
        g.st32(arg(ctx, 1), static_cast<uint32_t>(value));
    setReg64(ctx, 2, value);
    retVoid(ctx);
}
} // namespace fn_00183dd0

// ===== 0x183DF0 StepTowardRate_183DF0 (was 00183df0_StepTowardRate_183DF0.cpp) =====
// 0x183DF0 StepTowardRate_183DF0(self, target): sets the target's +0x9C to 3 (SetField9CTo3), then steps the
// target's motion (+0xA0, its +0x20) toward the rate in self's settings (self+0 -> +0xC) with StepTowards.
// Returns self.
#include "ps2x_decomp.h"
namespace fn_00183df0 {
PS2X_DECOMP(0x183DF0, StepTowardRate_183DF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint64_t selfReg = reg64(ctx, 4), targetReg = reg64(ctx, 5);
    const uint32_t self = arg(ctx, 0), target = arg(ctx, 1);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    setReg64(ctx, 16, targetReg);
    setReg64(ctx, 17, selfReg);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg64(ctx, 4, targetReg);
    call(rdram, ctx, runtime, 0x183EF0u, {}); // SetField9CTo3(target)
    const uint32_t settings = g.ld32(self);
    setReg(ctx, 3, settings);
    const uint32_t motion = g.ld32(target + 0xA0u);
    setReg(ctx, 2, motion);
    ctx->f[12] = g.ldf(settings + 0xCu);
    setReg(ctx, 4, g.ld32(motion + 0x20u));
    call(rdram, ctx, runtime, 0x276498u, {}); // StepTowards(motion+0x20, rate)
    setReg64(ctx, 2, selfReg);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_00183df0

// ===== 0x183E40 Start_183E40 (was 00183e40_Start_183E40.cpp) =====
// 0x183E40 Start_183E40(obj): sets up the walker obj->+0xA0->+0x20 with the path +0xA4 (func_275570 (0x275570)),
// StepTowards (0x276498)(walker, 0.0), CountStride (0x276338)(path), +0x9C = 1, func_111B18 (0x111B18)(obj, 35.0),
// queues {the word 0x6B46C0, obj + 0x84} (QueueEntry702898 (0x1FF098)(obj + 0x38, &entry, 0)) and joins the
// per-frame list (func_1FF260 (0x1FF260)(obj + 0x38, 0x6F8880, 0, 0x8000))
#include "ps2x_decomp.h"
namespace fn_00183e40 {
PS2X_DECOMP(0x183E40, Start_183E40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x275570u, {g.ld32(g.ld32(obj + 0xA0) + 0x20), g.ld32(obj + 0xA4)});
    ctx->f[12] = 0.0f;
    call(rdram, ctx, runtime, 0x276498u, {g.ld32(g.ld32(obj + 0xA0) + 0x20)});
    call(rdram, ctx, runtime, 0x276338u, {g.ld32(obj + 0xA4)});
    ctx->f[12] = 35.0f;
    g.st32(obj + 0x9C, 1);
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x111B18u);
    g.st32(frame.at(4), obj + 0x84);
    g.st32(frame.at(0), g.ld32(0x6B46C0u));
    call(rdram, ctx, runtime, 0x1FF098u, {obj + 0x38, frame.at(0), 0});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    retVoid(ctx);
}
} // namespace fn_00183e40

// ===== 0x183EE8 ClearField9C_183EE8 (was 00183ee8_ClearField9C_183EE8.cpp) =====
// 0x183EE8 ClearField9C_183EE8(obj): the word at +0x9C of the object = 0.
#include "ps2x_decomp.h"
namespace fn_00183ee8 {
PS2X_DECOMP(0x183EE8, ClearField9C_183EE8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x9C, 0);
    retVoid(ctx);
}
} // namespace fn_00183ee8

// ===== 0x183EF0 SetField9CTo3 (was 00183ef0_SetField9CTo3.cpp) =====
// 0x183EF0 SetField9CTo3(obj): obj+0x9C = 3; returns 3.
#include "ps2x_decomp.h"
namespace fn_00183ef0 {
PS2X_DECOMP(0x183EF0, SetField9CTo3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x9C, 3);
    ret(ctx, 3);
}
} // namespace fn_00183ef0

// ===== 0x183F00 Call13C488_183F00 (was 00183f00_Call13C488_183F00.cpp) =====
// 0x183F00 Call13C488_183F00(obj): 0x13C488(a0 as it came, obj->+0xAC, a2 as it came, a3 as it came); returns what
// that returns
#include "ps2x_decomp.h"
namespace fn_00183f00 {
PS2X_DECOMP(0x183F00, Call13C488_183F00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 5, g.ld32(obj + 0xAC));
    call(rdram, ctx, runtime, 0x13C488u);
    retVoid(ctx);
}
} // namespace fn_00183f00

// ===== 0x183F20 UpdateFov_183F20 (was 00183f20_UpdateFov_183F20.cpp) =====
// 0x183F20 UpdateFov_183F20(cam): when the source +0xB0 has a new value at +0x38 (not equal to the one kept at
// cam+0xB4), the view angle is worked out from it: func_26C020 (0x26C020)(17.996 / value) doubled, times 57.2958
// (degrees) and divided by 4/3, kept in 2.5..130, and passed to func_111B18 (0x111B18)(cam, angle f12); then the value
// is kept at +0xB4.

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00183f20 {
PS2X_DECOMP(0x183F20, UpdateFov_183F20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t camWhole = reg64(ctx, 4);
    const uint32_t cam = static_cast<uint32_t>(camWhole);
    const Frame frame(ctx, 0x30);
    const uint32_t source = g.ld32(cam + 0xB0);
    if (source == 0)
        return ret(ctx, 0u);
    const float value = g.ldf(source + 0x38);
    ctx->f[0] = g.ldf(cam + 0xB4);
    if (setCC(ctx, eq_s(value, ctx->f[0])))
        return ret(ctx, source);
    ctx->f[12] = div_s(fbits(0x418FF79Bu), value);
    call(rdram, ctx, runtime, 0x26C020u);
    float angle = add_s(ctx->f[0], ctx->f[0]);
    ctx->f[1] = fbits(0x3FAAAAA8u);
    ctx->f[0] = fbits(0x42652EE0u);
    ctx->f[2] = 2.5f;
    angle = div_s(mul_s(angle, ctx->f[0]), ctx->f[1]);
    if (setCC(ctx, lt_s(angle, 2.5f)))
        angle = 2.5f;
    ctx->f[0] = 130.0f;
    if (setCC(ctx, lt_s(130.0f, angle)))
        angle = 130.0f;
    ctx->f[12] = angle;
    setReg64(ctx, 4, camWhole);
    call(rdram, ctx, runtime, 0x111B18u);
    g.stf(cam + 0xB4, value);
    retVoid(ctx);
}
} // namespace fn_00183f20

// ===== 0x183FF8 StaticConstructors_183FF8 (was 00183ff8_StaticConstructors_183FF8.cpp) =====
// 0x183FF8 StaticConstructors_183FF8(): runs the static constructors of one source file: func_183B88 (0x183B88)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00183ff8 {
PS2X_DECOMP(0x183FF8, StaticConstructors_183FF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x183B88u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00183ff8

// ===== 0x184018 StaticDestructors_184018 (was 00184018_StaticDestructors_184018.cpp) =====
// 0x184018 StaticDestructors_184018(): runs the static destructors of one source file: func_183B88 (0x183B88)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00184018 {
PS2X_DECOMP(0x184018, StaticDestructors_184018, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x183B88u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00184018

// ===== 0x184038 HandleTurnMessage_184038 (was 00184038_HandleTurnMessage_184038.cpp) =====
// 0x184038 HandleTurnMessage_184038(obj, msg): a message handler. A message other than [0x6BF948] goes first to
// Default_120F98. Message [0x6CBCF0]: unless obj +0x14C0, SetMode_13BBC0(obj, obj +0xC4, 1) and, with obj +0xEAC,
// Show_1672B8(+0xEAC, 1). Message [0x6CBCF8]: without obj +0x14C8, SetMode_13BBC0(obj, +0xC4, 0), Show_1672B8(+0xEAC,
// 0) when set and Finish_1019F0(obj); with it, the virtual call at vtable (+0x34) +0xB4 (this adjusted by the halfword
// +0xB0) with +0x14CC, and, when +0x14D0 is set, turns to a key: the record (FindKey_101A20(obj, 0), -1 for none) of
// the table at +0x198 (+0x24 the record size, records from +0x4C) holds a quaternion at +8..+0x14, made a rotation
// matrix; its third row (normalised through Dot_1190B0, with y set to 0) and that row crossed with up (0, 1, 0)
// become rows 2, 1 and 0 at [obj +0x40] +0x10 / +0x20 / +0x30 (up as row 1), then Update_24B650([obj +0x40] +0x10).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00184038 {
PS2X_DECOMP(0x184038, HandleTurnMessage_184038, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    float *const f = ctx->f;
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0xC0);
    const auto sp = [&](uint32_t off) { return frame.at(off); };
    const auto ld = [&](uint32_t at) { return g.ldf(at); };
    const auto st = [&](uint32_t at, float v) { g.stf(at, v); };
    const auto copy12 = [&](uint32_t dst, uint32_t src, int lo64, int hi32) { // ldl/ldr + lw, sdl/sdr + sw
        const uint64_t xy = g.ldu64(src);
        const uint32_t z = g.ld32(src + 8u);
        setReg64(ctx, lo64, xy);
        setReg(ctx, hi32, z);
        g.stu64(dst, xy);
        g.st32(dst + 8u, z);
    };

    if (g.ld32(msg) != g.ld32(0x6BF948u))
        call(rdram, ctx, runtime, 0x120F98u, {});
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 5, id);
    if (id == g.ld32(0x6CBCF0u))
    {
        if (g.ld32(obj + 0x14C0u) != 0u)
            return ret(ctx, g.ld32(obj + 0x14C0u));
        call(rdram, ctx, runtime, 0x13BBC0u, {obj, g.ld32(obj + 0xC4u), 1u});
        const uint32_t shown = g.ld32(obj + 0xEACu);
        setReg(ctx, 4, shown);
        if (shown == 0u)
            return ret(ctx, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x1672B8u, {shown, 1u});
        return ret(ctx, reg(ctx, 2));
    }
    setReg(ctx, 3, g.ld32(0x6CBCF8u));
    if (id != g.ld32(0x6CBCF8u))
        return ret(ctx, 0x6D0000u);
    if (g.ld32(obj + 0x14C8u) == 0u)
    {
        call(rdram, ctx, runtime, 0x13BBC0u, {obj, g.ld32(obj + 0xC4u), 0u});
        const uint32_t shown = g.ld32(obj + 0xEACu);
        setReg(ctx, 4, shown);
        if (shown != 0u)
            call(rdram, ctx, runtime, 0x1672B8u, {shown, 0u});
        call(rdram, ctx, runtime, 0x1019F0u, {obj});
        return ret(ctx, reg(ctx, 2));
    }
    {
        const uint32_t vtable = g.ld32(obj + 0x34u);
        const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + 0xB0u));
        call(rdram, ctx, runtime, g.ld32(vtable + 0xB4u), {obj + static_cast<uint32_t>(adjust), g.ld32(obj + 0x14CCu)});
    }
    if (g.ld32(obj + 0x14D0u) == 0u)
        return ret(ctx, reg(ctx, 2));
    uint32_t key = 0;
    setReg(ctx, 4, obj);
    if (g.ld32(obj + 0x198u) != 0u)
    {
        const uint32_t index = call(rdram, ctx, runtime, 0x101A20u, {obj, 0u});
        setReg(ctx, 4, index);
        if (index != 0xFFFFFFFFu)
        {
            const uint32_t table = g.ld32(obj + 0x198u);
            const int64_t p = static_cast<int64_t>(static_cast<int32_t>(index)) * static_cast<int32_t>(g.ld32(table + 0x24u));
            ctx->lo = sext(static_cast<uint32_t>(p));
            ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
            key = table + static_cast<uint32_t>(p) + 0x4Cu;
        }
    }
    if (key == 0u)
        return ret(ctx, 3u);

    // the quaternion (x, y, z, w) at key +8 as a rotation matrix: s = 2 / |q|^2
    // PS2RECOMP-QUIRK: float math (add.s, sub.s, mul.s, div.s, sqrt.s, c.lt.s) goes through the PS2 float helpers,
    // a div.s by 0 included
    const float one = 1.0f; // f20
    f[9] = ld(key + 8u);
    f[3] = ld(key + 0xCu);
    f[2] = mul_s(f[9], f[9]);
    f[1] = ld(key + 0x10u);
    f[3] = mul_s(f[3], f[3]);
    f[0] = ld(key + 0x14u);
    f[1] = mul_s(f[1], f[1]);
    f[4] = 2.0f;
    f[0] = mul_s(f[0], f[0]);
    f[2] = add_s(f[2], f[3]);
    f[2] = add_s(f[2], f[1]);
    f[0] = add_s(f[0], f[2]);
    f[4] = div_s(f[4], f[0]);
    f[9] = mul_s(f[9], f[4]);
    st(sp(0x40u), f[9]);
    f[8] = mul_s(ld(key + 0xCu), f[4]);
    st(sp(0x44u), f[8]);
    f[3] = mul_s(ld(key + 0x10u), f[4]);
    st(sp(0x48u), f[3]);
    f[5] = mul_s(f[9], ld(key + 0x14u));
    st(sp(0x50u), f[5]);
    f[6] = mul_s(f[8], ld(key + 0x14u));
    st(sp(0x54u), f[6]);
    f[7] = mul_s(f[3], ld(key + 0x14u));
    st(sp(0x58u), f[7]);
    f[4] = mul_s(ld(key + 8u), f[9]);
    st(sp(0x60u), f[4]);
    f[2] = mul_s(ld(key + 0xCu), f[8]);
    st(sp(0x64u), f[2]);
    f[10] = add_s(f[4], f[2]);
    f[10] = sub_s(one, f[10]);
    f[0] = mul_s(ld(key + 0x10u), f[3]);
    st(sp(0x68u), f[0]);
    f[4] = add_s(f[0], f[4]);
    f[2] = add_s(f[2], f[0]);
    f[4] = sub_s(one, f[4]);
    f[1] = mul_s(ld(key + 0xCu), f[3]);
    f[2] = sub_s(one, f[2]);
    st(sp(0x70u), f[1]);
    f[11] = sub_s(f[1], f[5]);
    f[1] = add_s(f[1], f[5]);
    f[0] = mul_s(ld(key + 0x10u), f[9]);
    st(sp(0x74u), f[0]);
    f[5] = add_s(f[0], f[6]);
    f[0] = sub_s(f[0], f[6]);
    f[3] = ld(key + 8u);
    st(sp(0u), f[2]);
    f[3] = mul_s(f[3], f[8]);
    st(sp(8u), f[0]);
    st(sp(0x14u), f[4]);
    st(sp(0x18u), f[1]);
    f[0] = sub_s(f[3], f[7]);
    st(sp(0x20u), f[5]);
    f[7] = add_s(f[3], f[7]);
    st(sp(0x24u), f[11]);
    st(sp(0x28u), f[10]);
    st(sp(0x10u), f[0]);
    st(sp(4u), f[7]);
    g.st32(sp(0xCu), 3u);
    st(sp(0x78u), f[3]);
    g.st32(sp(0x30u), 0u);
    g.st32(sp(0x34u), 0u);
    g.st32(sp(0x38u), 0u);

    // the third row, flattened (y = 0) and normalised
    copy12(sp(0x40u), sp(0x20u), 2, 3);
    g.st32(sp(0x44u), 0u);
    call(rdram, ctx, runtime, 0x1190B0u, {sp(0x40u), sp(0x40u)}); // Dot_1190B0: f0
    f[2] = sqrt_s(f[0]);
    f[0] = 0.0f;
    f[4] = f[2];
    const bool positive = lt_s(f[0], f[2]);
    if (positive)
        f[4] = div_s(one, f[2]);
    f[2] = ld(sp(0x40u));
    f[1] = ld(sp(0x44u));
    f[3] = ld(sp(0x48u));
    f[2] = mul_s(f[2], f[4]);
    f[1] = mul_s(f[1], f[4]);
    f[3] = mul_s(f[3], f[4]);
    st(sp(0x40u), f[2]);
    st(sp(0x44u), f[1]);
    st(sp(0x48u), f[3]);
    // up (0, 1, 0) and up x row
    g.st32(sp(0x58u), 0u);
    f[4] = 1.0f;
    g.st32(sp(0x50u), 0u);
    st(sp(0x54u), f[4]);
    f[0] = ld(sp(0x58u));
    f[4] = mul_s(f[3], f[0]);
    f[1] = mul_s(f[1], f[0]);
    f[0] = mul_s(f[2], f[0]);
    f[2] = sub_s(f[1], f[2]);
    f[0] = sub_s(f[0], f[4]);
    f[3] = sub_s(f[3], f[1]);
    st(sp(0x68u), f[2]);
    st(sp(0x64u), f[0]);
    st(sp(0x60u), f[3]);
    const uint32_t matrix = g.ld32(obj + 0x40u);
    copy12(matrix + 0x10u, sp(0x60u), 6, 7);
    copy12(matrix + 0x20u, sp(0x50u), 5, 6);
    copy12(matrix + 0x30u, sp(0x40u), 5, 6);
    call(rdram, ctx, runtime, 0x24B650u, {matrix + 0x10u});
    ret(ctx, reg(ctx, 2));
}
} // namespace fn_00184038

// ===== 0x1843D0 ReadRecords_1843D0 (was 001843d0_ReadRecords_1843D0.cpp) =====
// 0x1843D0 ReadRecords_1843D0(obj, src): func_120200 (0x120200)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6C3C18)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x698100): types 0 / 2 / 4 set the flags obj+0x14C0 / +0x14C8 / +0x14D0 = (first data word
// != 0), types 1 / 3 keep the data address in obj+0x14C4 / +0x14CC. Each step moves the cursor by the size and calls
// SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_001843d0 {
PS2X_DECOMP(0x1843D0, ReadRecords_1843D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x120200u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6C3C18u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x6A0000u);
        switch (type)
        {
        case 0: g.st32(obj + 0x14C0, g.ld32(record + 8) != 0 ? 1u : 0u); break;
        case 1: g.st32(obj + 0x14C4, record + 8); break;
        case 2: g.st32(obj + 0x14C8, g.ld32(record + 8) != 0 ? 1u : 0u); break;
        case 3: g.st32(obj + 0x14CC, record + 8); break;
        case 4: g.st32(obj + 0x14D0, g.ld32(record + 8) != 0 ? 1u : 0u); break;
        default: break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_001843d0

// ===== 0x1844F8 FileStatics_1844F8 (was 001844f8_FileStatics_1844F8.cpp) =====
// 0x1844F8 FileStatics_1844F8(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6C3C18 = func_1FC9A8 (0x1FC9A8)(0x698570) and the
// pool
// at 0x6C3C20 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x698570, New184658_184570 (0x184570), 0x14E0));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_001844f8 {
PS2X_DECOMP(0x1844F8, FileStatics_1844F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6C3C18u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x698570u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6C3C20u, 0x698570u, 0x184570u, 0x14E0});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6C3C20u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_001844f8

// ===== 0x184570 New184658_184570 (was 00184570_New184658_184570.cpp) =====
// 0x184570 New184658_184570(owner): allocates 0x14E0 bytes (func_2023C0 (0x2023C0)(0x14E0, 2)),
// constructs it with func_184658 (0x184658)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00184570 {
PS2X_DECOMP(0x184570, New184658_184570, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x14E0, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x184658u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00184570

// ===== 0x1845B8 CallGetPart30Ex_1845B8 (was 001845b8_CallGetPart30Ex_1845B8.cpp) =====
// 0x1845B8 CallGetPart30Ex_1845B8(obj): res = GetPart30 (0x13C3C0)(a0 as it came), then *obj (64-bit) = res->+0 (8
// bytes), then obj->+8 = res->+8; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001845b8 {
PS2X_DECOMP(0x1845B8, CallGetPart30Ex_1845B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    const uint32_t res = call(rdram, ctx, runtime, 0x13C3C0u);
    const uint64_t t1 = g.ldu64(res);
    const uint32_t t2 = g.ld32(res + 8);
    g.stu64(obj, t1);
    g.st32(obj + 8, t2);
    retVoid(ctx);
}
} // namespace fn_001845b8

// ===== 0x1845F8 CallGetPart30Ex_1845F8 (was 001845f8_CallGetPart30Ex_1845F8.cpp) =====
// 0x1845F8 CallGetPart30Ex_1845F8(obj): res = GetPart30 (0x13C3C0)(a0 as it came), then *obj (64-bit) = res->+0 (8
// bytes), then obj->+8 = res->+8; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001845f8 {
PS2X_DECOMP(0x1845F8, CallGetPart30Ex_1845F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    const uint32_t res = call(rdram, ctx, runtime, 0x13C3C0u);
    const uint64_t t1 = g.ldu64(res);
    const uint32_t t2 = g.ld32(res + 8);
    g.stu64(obj, t1);
    g.st32(obj + 8, t2);
    retVoid(ctx);
}
} // namespace fn_001845f8

// ===== 0x184638 ReturnFloat0_184638 (was 00184638_ReturnFloat0_184638.cpp) =====
// 0x184638 ReturnFloat0_184638(): returns 0.0 in f0 (a stub).
#include "ps2x_decomp.h"
namespace fn_00184638 {
PS2X_DECOMP(0x184638, ReturnFloat0_184638, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ctx->f[0] = 0.0f;
    retVoid(ctx);
}
} // namespace fn_00184638

// ===== 0x184648 ReturnFloat0_184648 (was 00184648_ReturnFloat0_184648.cpp) =====
// 0x184648 ReturnFloat0_184648(): returns 0.0 in f0 (a stub).
#include "ps2x_decomp.h"
namespace fn_00184648 {
PS2X_DECOMP(0x184648, ReturnFloat0_184648, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ctx->f[0] = 0.0f;
    retVoid(ctx);
}
} // namespace fn_00184648
