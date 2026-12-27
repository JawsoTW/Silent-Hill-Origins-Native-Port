// 0x1D6C08 StepFrame(): runs one game frame's timing and updates. Nothing unless [0x339C80] is set. After flushing the
// scratch packet (0x22F4F8) it switches to the wanted set [0x339CEC] when it differs from [0x339CE8] (0: 0x1D6A78,
// 1: 0x1D6B40, 2: releases the handle [0x6F8870] and empties the three handles 0x6F88B8 / C0 / C8 to [0x701A70]).
// The timer base 0x6F8850 starts at the first frame (GetTimer0TicksSafe 0x327C60). With the timing block of
// Addr6F8948 0x1D8030, set 1 is chosen when ReturnTrue 0x203480 or StartStream_184CA0 on [0x338A30] fails; [0x339C70]
// is cleared, the entries released (0x1FF0E8), and the block's +0x10 takes [0x339CE0]. The ticks since the last frame
// (FloatDiSf 0x1F6B40, the unsigned way) times 6.78e-9 give dt in +0 and +4 (handle C0's +4 points at the block).
// None: done. Two or more: the frame rate goes into [0x339C84] and the 16-entry ring 0x339C88. Then +4 is clamped to
// 1/60..0.1, averaged over the ring 0x339CF0 when [0x339C6C] is set, and +8 is +4 times the speed [0x339CDC] (moving
// from [0x339CCC] to [0x339CD0] at the rate [0x339CD8]) times FadeFactor 0x185BE8 of the stream (1 without), +0x28
// the speed. The percentage [0x339C7C] (5..200, nudged off 1 and 4 mod 5) scales +4 / +8, and 1.2 more when
// [0x338838]. When [0x339C78] is set the step is split into up to +8 / 0.05 + 1 parts (+0x20, +0x24): each part
// releases handle B8, flushes the queue on the first (FlushQueue_149500, +0 * parts), updates the windows
// (0x1ADDB0, +4), releases handle C0, updates [0x338BC4] when [0x339CE0] (Update_1992D0, +8), releases handle C8
// and the entries and runs 0x1FF298 on 0x701A80. Returns what the last call returned (f0 the restored +8).
#include "ps2x_decomp.h"
#include "ps2x_br64_10804.h" // port 10804
#include "upper_fpu.h"

PS2X_DECOMP(0x1D6C08, StepFrame, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xD0);
    const uint32_t sp = frame.at(0);
    const int saves[10][2] = {{16, 0xB0}, {17, 0xA0}, {18, 0x90}, {19, 0x80}, {20, 0x70},
                              {21, 0x60}, {22, 0x50}, {23, 0x40}, {30, 0x30}, {31, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0xC0u), ctx->f[20]);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[20] = g.ldf(frame.at(0xC0u));
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    constexpr uint32_t kEmpty = 0x701A70u, kCur = 0x339CE8u, kWant = 0x339CECu, kStream = 0x338A30u;
    constexpr uint32_t kRelease = 0x1FF460u, kSet1 = 0x1D6B40u, kTimer = 0x327C60u, kReleaseAll = 0x1FF0E8u;
    constexpr uint32_t kBase = 0x6F8850u, kH8 = 0x6F88B8u, kH0 = 0x6F88C0u, kHC = 0x6F88C8u, kSpeed = 0x339CDCu;
    constexpr uint32_t kPercent = 0x339C7Cu;
    // releases the handle at h unless it is the empty one or holds nothing (a0 = h)
    const auto release = [&](uint32_t h) {
        setReg(ctx, 4, h);
        const uint32_t v = g.ld32(h);
        if (v != g.ld32(kEmpty) && g.ld32(v) != 0)
            callAt(kRelease); // NotifyAndRelease
    };

    if (g.ld32(0x339C80u) == 0)
        return finish(0x340000u);
    callAt(0x22F4F8u); // FlushScratchPacket22F4F8
    const uint32_t want = g.ld32(kWant);
    setReg(ctx, 4, want);
    if (g.ld32(kCur) != want)
    {
        if (want == 1u)
            callAt(kSet1); // SelectSet6F8890
        else if (want == 0u)
            callAt(0x1D6A78u); // SelectSet6F8878
        else if (want == 2u)
        {
            const uint32_t h = g.ld32(0x6F8870u);
            setReg(ctx, 4, h);
            if (h != g.ld32(kEmpty) && g.ld32(h) != 0)
            {
                g.st32(sp, h);
                g.st32(sp + 4u, 0u);
                setReg(ctx, 4, sp);
                callAt(kRelease);
            }
            const uint32_t empty = g.ld32(kEmpty);
            g.st32(kHC, empty);
            g.st32(kH8, empty);
            g.st32(kCur, 2u);
            g.st32(kH0, empty);
            g.st32(0x339CE0u, 0u);
            setReg(ctx, 6, 0x700000u);
            setReg(ctx, 7, 0x340000u);
            setReg(ctx, 4, 0x700000u);
            setReg(ctx, 5, 2u);
        }
    }
    if (g.ld32(0x6F8858u) == 0) // the first frame
    {
        callAt(kTimer);
        g.st32(kBase, static_cast<uint32_t>(reg64(ctx, 2)));
        g.st32(kBase + 4u, static_cast<uint32_t>(reg64(ctx, 2) >> 32));
        g.st32(0x6F8858u, 1u);
    }
    const uint32_t block = callAt(0x1D8030u); // Addr6F8948
    if (callAt(0x203480u) == 0 && g.ld32(kCur) != 1u) // ReturnTrue
        callAt(kSet1);
    const uint32_t stream = g.ld32(kStream);
    setReg(ctx, 4, stream);
    const uint32_t started = stream == 0 ? 1u : callAt(0x184CA0u); // StartStream_184CA0
    if (started == 0 && g.ld32(kCur) != 1u)
        callAt(kSet1);
    if (g.ld32(0x339C70u) != 0)
        g.st32(0x339C70u, 0u);
    callAt(kReleaseAll); // ReleaseAllEntries_702898
    g.st32(block + 0x10u, g.ld32(0x339CE0u));
    callAt(kTimer);
    const uint64_t now = reg64(ctx, 2);
    const uint64_t before = static_cast<uint64_t>(g.ld32(kBase)) | static_cast<uint64_t>(g.ld32(kBase + 4u)) << 32;
    g.st32(kBase, static_cast<uint32_t>(now));
    g.st32(kBase + 4u, static_cast<uint32_t>(now >> 32));
    const uint64_t ticks = now - before;
    // PS2RECOMP-QUIRK: add.s / mul.s / div.s (by zero) / c.lt.s / c.le.s / cvt.s.w / cvt.w.s with host float rules
    float t;
    // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) bltz on the 64-bit tick count tests only its low 32 bits, as the recompiler emits it
    if (br64(ticks) >= 0)
    {
        setReg64(ctx, 4, ticks);
        callAt(0x1F6B40u); // FloatDiSf
        t = ctx->f[0];
    }
    else
    {
        setReg64(ctx, 4, (ticks >> 1) | (ticks & 1u));
        callAt(0x1F6B40u);
        t = add_s(ctx->f[0], ctx->f[0]);
    }
    const float dt = mul_s(t, std::bit_cast<float>(0x31E90453u));
    ctx->f[0] = dt;
    g.stf(block, dt);
    g.stf(block + 4u, dt);
    g.st32(kH0 + 4u, block);
    if (ticks >= 2u) // the frame rate
    {
        setReg(ctx, 5, 0x340000u);
        const uint32_t slot = g.ld32(0x339CC8u);
        setReg(ctx, 6, 0x340000u);
        setReg(ctx, 4, slot * 4u + 0x339C88u);
        g.st32(0x339C84u, static_cast<uint32_t>(cvtws(div_s(1.0f, g.ldf(block)))));
        g.st32(0x339CC8u, (slot + 1u) & 0xFu);
        g.stf(slot * 4u + 0x339C88u, div_s(1.0f, g.ldf(block)));
    }
    else if (ticks == 0)
        return finish(kH0);
    if (lt_s(g.ldf(block + 4u), std::bit_cast<float>(0x3C888889u)))
        g.stf(block + 4u, std::bit_cast<float>(0x3C888889u));
    if (lt_s(std::bit_cast<float>(0x3DCCCCCDu), g.ldf(block + 4u)))
        g.stf(block + 4u, std::bit_cast<float>(0x3DCCCCCDu));
    setReg(ctx, 7, 0x340000u);
    if (g.ld32(0x339C6Cu) != 0) // averaged over the last 16
    {
        setReg(ctx, 5, 0x340000u);
        const uint32_t slot = g.ld32(0x339D30u);
        setReg(ctx, 4, (slot + 1u) & 0xFu);
        g.stf(slot * 4u + 0x339CF0u, g.ldf(block + 4u));
        g.st32(0x339D30u, (slot + 1u) & 0xFu);
        float sum = 0.0f;
        for (uint32_t k = 0; k < 16u; ++k)
            sum = add_s(sum, g.ldf(0x339CF0u + 4u * k));
        setReg(ctx, 6, 0x339CF0u + 0x40u);
        g.stf(block + 4u, mul_s(sum, 0.0625f));
    }
    const float rate = g.ldf(0x339CD8u);
    if (lt_s(0.0f, rate)) // the speed moves on
    {
        setReg(ctx, 4, 0x340000u);
        const float at = add_s(g.ldf(0x339CD4u), mul_s(g.ldf(block + 4u), rate));
        g.stf(0x339CD4u, at);
        if (le_s(1.0f, at))
        {
            g.stf(0x339CD8u, 0.0f);
            g.stf(0x339CD4u, 1.0f);
        }
        const float from = g.ldf(0x339CCCu);
        g.stf(kSpeed, add_s(mul_s(sub_s(g.ldf(0x339CD0u), from), g.ldf(0x339CD4u)), from));
    }
    g.stf(block + 8u, mul_s(g.ldf(block + 4u), g.ldf(kSpeed)));
    const uint32_t stream2 = g.ld32(kStream);
    setReg(ctx, 4, stream2);
    float fade = 1.0f;
    if (stream2 != 0)
    {
        callAt(0x185BE8u); // FadeFactor
        fade = ctx->f[0];
    }
    setReg(ctx, 4, 5u);
    setReg(ctx, 5, 1u);
    g.stf(block + 8u, mul_s(g.ldf(block + 8u), fade));
    g.stf(block + 0x28u, g.ldf(kSpeed));
    // the percentage, kept off 1 and 4 mod 5 and within 5..200
    {
        const int32_t p = static_cast<int32_t>(g.ld32(kPercent));
        const int32_t rem = p % 5;
        ctx->lo = sext(static_cast<uint32_t>(p / 5));
        ctx->hi = sext(static_cast<uint32_t>(rem));
        if (rem == 1)
            g.st32(kPercent, static_cast<uint32_t>(p + 4));
        if (rem == 4)
            g.st32(kPercent, g.ld32(kPercent) - 4u);
        if (static_cast<int32_t>(g.ld32(kPercent)) < 5)
            g.st32(kPercent, 5u);
        if (!(static_cast<int32_t>(g.ld32(kPercent)) < 201))
            g.st32(kPercent, 200u);
    }
    const float pct = div_s(cvtsw(static_cast<int32_t>(g.ld32(kPercent))), 100.0f);
    float step = mul_s(g.ldf(block + 4u), pct), move = mul_s(g.ldf(block + 8u), pct);
    g.stf(block + 4u, step);
    g.stf(block + 8u, move);
    if (g.ld32(0x338838u) != 0)
    {
        g.stf(block + 4u, mul_s(step, std::bit_cast<float>(0x3F99999Au)));
        g.stf(block + 8u, mul_s(move, std::bit_cast<float>(0x3F99999Au)));
    }
    int32_t parts = 1;
    if (g.ld32(0x339C78u) != 0)
    {
        parts = cvtws(div_s(g.ldf(block + 8u), std::bit_cast<float>(0x3D4CCCCDu))) + 1;
        if (!(1 < parts))
            parts = 1;
    }
    const float n = cvtsw(parts);
    const float m = div_s(g.ldf(block + 8u), n), s = div_s(g.ldf(block + 4u), n), d = div_s(g.ldf(block), n);
    g.st32(block + 0x18u, 1u);
    g.st32(block + 0x1Cu, 0u);
    g.st32(block + 0x20u, static_cast<uint32_t>(parts));
    g.stf(block + 0x24u, n);
    g.stf(block + 8u, m);
    g.stf(block + 4u, s);
    g.stf(block, d);
    uint32_t v0 = 0;
    for (int32_t left = parts; left != 0;)
    {
        if (left == 1)
            g.st32(block + 0x1Cu, 1u);
        release(kH8);
        if (g.ld32(block + 0x18u) != 0)
        {
            ctx->f[12] = mul_s(g.ldf(block), n);
            callAt(0x149500u); // FlushQueue_149500
        }
        ctx->f[12] = g.ldf(block + 4u);
        callAt(0x1ADDB0u); // UpdateWindows_1ADDB0
        release(kH0);
        setReg(ctx, 4, g.ld32(0x338BC4u));
        if (g.ld32(0x339CE0u) != 0)
        {
            ctx->f[12] = g.ldf(block + 8u);
            callAt(0x1992D0u); // Update_1992D0
        }
        release(kHC);
        callAt(kReleaseAll);
        --left;
        setReg(ctx, 4, 0x701A80u);
        v0 = callAt(0x1FF298u);
        g.st32(block + 0x18u, 0u);
    }
    ctx->f[0] = mul_s(g.ldf(block + 8u), n);
    g.stf(block + 8u, ctx->f[0]);
    g.stf(block + 4u, mul_s(g.ldf(block + 4u), n));
    g.stf(block, mul_s(g.ldf(block), n));
    return finish(v0);
}
