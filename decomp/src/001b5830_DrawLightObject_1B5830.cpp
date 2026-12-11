// 0x1B5830 DrawLightObject(object, args): draws a light object made by ConstructLightObject_1B5448. After
// ForEach_1AF040 its colour is +0x2BC (when +0x2B4 is set), else +0x250 while +0x10 is set, else the block +0x44's
// colour +0x13C (with +0x264) or the object's own +0x260 (low 24 bits set) or the block's +0x140. With +0x264 the
// sprite +0x150 is drawn (Submit_1B4010 of +0x2A8, SetSpriteQuad_1B38A8 with the colour, !+0x2C, the position +0/+4
// or the start +0x278/+0x27C (Global33830CHas198), size +8/+0xC, the floats +0x28C..+0x298, scale 1 / args+0x80;
// CallHook730FF8_4); with +0x2A0 and +0x10 a second one is drawn the same way from +0x2AC with 0x69C908. With a
// text +0x274 and a font (GetCurrent702D34 of the block's +0x144), at alpha 0x64 when +0x14 is set, the box (damped,
// DampFloats4_1B22E8, unless +0x2C) gets the text: starting at size +0x288 it shrinks by 1.0 while the measured text
// (Set25C_216108, Call2175B8Then215DD8 when too tall) is wider than the box, then draws it at the box moved by the
// whole offsets +0x280/+0x284 (DrawTextAt_2172B0) or, with no offset, tagged +0x29C (ApplyWithTag 0x2173B0).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

namespace ps2x_decomp
{
    void nextCallSite5515(uint32_t site); // port 5515, in runtime/ps2x_decomp.cpp
}

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1B5830, DrawLightObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = arg(ctx, 0), args = arg(ctx, 1);
    const Frame frame(ctx, 0xD0);
    const int saves[5][2] = {{17, 0x90}, {18, 0x80}, {16, 0xA0}, {19, 0x70}, {31, 0x60}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0xC0u), ctx->f[22]);
    g.stf(frame.at(0xB8u), ctx->f[21]);
    g.stf(frame.at(0xB0u), ctx->f[20]);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[22] = g.ldf(frame.at(0xC0u));
        ctx->f[21] = g.ldf(frame.at(0xB8u));
        ctx->f[20] = g.ldf(frame.at(0xB0u));
        retVoid(ctx); // v0 is whatever was left in it
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto has198 = [&]() { return callAt(0x1B22E8u) != 0; }; // Global33830CHas198
    const uint32_t colour = frame.at(0x10u);
    setReg(ctx, 17, object);
    setReg(ctx, 18, args);

    callAt(0x1AF040u); // ForEach_1AF040 (object, args)
    // the colour words go through different registers (lwl/lwr copies), which the game leaves behind
    const auto copyColour = [&](int reg, uint32_t from) {
        setReg(ctx, reg, g.ld32(from));
        g.st32(colour, g.ld32(from));
    };
    copyColour(3, object + 0x250u);
    if (g.ld32(object + 0x2B4u) != 0)
        copyColour(8, object + 0x2BCu);
    else if (g.ld32(object + 0x10u) == 0)
    {
        if (g.ld32(object + 0x264u) != 0)
        {
            setReg(ctx, 2, g.ld32(object + 0x44u));
            copyColour(4, g.ld32(object + 0x44u) + 0x13Cu);
        }
        else
        {
            setReg(ctx, 3, 0xFFFFFFu);
            if ((g.ldu64(object + 0x260u) & 0xFFFFFFu) != 0)
                copyColour(9, object + 0x260u);
            else
            {
                setReg(ctx, 2, g.ld32(object + 0x44u));
                copyColour(5, g.ld32(object + 0x44u) + 0x140u);
            }
        }
    }
    // one sprite: Submit, then SetSpriteQuad at the position with the given extras
    const auto sprite = [&](uint32_t part, bool second) {
        setReg(ctx, 4, g.ld32(object + part));
        callAt(0x1B4010u); // Submit_1B4010
        ctx->f[1] = g.ldf(args + 0x80u);
        ctx->f[0] = 1.0f;
        ctx->f[21] = div_s(1.0f, ctx->f[1]);
        ctx->f[20] = g.ldf(has198() ? object : object + 0x278u);
        ctx->f[13] = g.ldf(has198() ? object + 4u : object + 0x27Cu);
        const uint32_t quad = object + 0x150u;
        setReg(ctx, 16, quad);
        setReg(ctx, 2, 0x730000u);
        ctx->f[14] = g.ldf(object + 8u);
        ctx->f[15] = g.ldf(object + 0xCu);
        ctx->f[12] = ctx->f[20];
        ctx->f[17] = ctx->f[21];
        ctx->f[16] = g.ldf(0x730FE0u);
        if (!second)
        {
            ctx->f[1] = g.ldf(object + 0x294u);
            ctx->f[0] = g.ldf(object + 0x298u);
            ctx->f[18] = g.ldf(object + 0x28Cu);
            ctx->f[19] = g.ldf(object + 0x290u);
            g.stf(frame.at(0u), ctx->f[1]);
            g.stf(frame.at(8u), ctx->f[0]);
            setReg(ctx, 5, colour);
        }
        else
        {
            ctx->f[0] = 1.0f;
            ctx->f[18] = 0.0f;
            ctx->f[19] = 0.0f;
            g.stf(frame.at(8u), 1.0f);
            g.stf(frame.at(0u), 1.0f);
            setReg(ctx, 5, 0x69C908u);
        }
        setReg(ctx, 4, quad);
        setReg(ctx, 6, g.ld32(object + 0x2Cu) ^ 1u);
        callAt(0x1B38A8u); // SetSpriteQuad_1B38A8
        setReg(ctx, 4, quad);
        setReg(ctx, 5, 4u);
        // port 5515: the game has two jals to it here; the PC's letter fix (0056/3066) waits on the first one
        nextCallSite5515(second ? 0x1B5A4Cu : 0x1B5998u);
        callAt(0x1B3FE0u); // CallHook730FF8_4
    };
    setReg(ctx, 2, g.ld32(object + 0x264u));
    if (g.ld32(object + 0x264u) != 0)
        sprite(0x2A8u, false);
    setReg(ctx, 2, g.ld32(object + 0x2A0u));
    if (g.ld32(object + 0x2A0u) != 0 && (setReg(ctx, 2, g.ld32(object + 0x10u)), g.ld32(object + 0x10u) != 0))
        sprite(0x2ACu, true);

    setReg(ctx, 2, g.ld32(object + 0x274u));
    if (g.ld32(object + 0x274u) == 0)
        return finish();
    setReg(ctx, 4, g.ld32(g.ld32(object + 0x44u) + 0x144u));
    const uint32_t font = callAt(0x216EA0u); // GetCurrent702D34
    setReg(ctx, 16, font);
    setReg(ctx, 2, 0x64u);
    if (g.ld32(object + 0x14u) != 0)
        g.st8(colour + 3u, 0x64u);
    if (font == 0)
        return finish();
    ctx->f[21] = g.ldf(has198() ? object : object + 0x278u);
    ctx->f[20] = g.ldf(has198() ? object + 4u : object + 0x27Cu);
    const uint32_t spot = frame.at(0x30u), box = frame.at(0x20u);
    setReg(ctx, 4, spot);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x10u);
    setReg(ctx, 19, spot);
    callAt(0x3124F4u); // memset(spot, 0, 16)
    ctx->f[0] = g.ldf(object + 8u);
    ctx->f[1] = g.ldf(object + 0xCu);
    g.stf(spot, ctx->f[21]);
    g.stf(spot + 4u, ctx->f[20]);
    g.stf(spot + 8u, ctx->f[0]);
    g.stf(spot + 0xCu, ctx->f[1]);
    setReg(ctx, 2, g.ld32(object + 0x2Cu));
    const uint64_t w0 = g.ldu64(spot), w1 = g.ldu64(spot + 8u);
    setReg64(ctx, 3, w0);
    setReg64(ctx, 4, w1);
    g.stu64(box, w0);
    g.stu64(box + 8u, w1);
    setReg(ctx, 18, box);
    if (g.ld32(object + 0x2Cu) == 0)
    {
        setReg(ctx, 4, box);
        setReg(ctx, 5, box + 4u);
        setReg(ctx, 6, box + 8u);
        setReg(ctx, 7, box + 0xCu);
        callAt(0x1B3680u); // DampFloats4_1B22E8
    }
    ctx->f[20] = g.ldf(object + 0x288u);
    ctx->f[0] = 1.0f;
    ctx->f[21] = 1.0f;
    if (lt_s(1.0f, ctx->f[20]))
    {
        ctx->f[22] = 0.0f;
        const uint32_t width = frame.at(0x50u), height = frame.at(0x54u);
        for (;;)
        {
            setReg(ctx, 5, g.ld32(object + 0x274u));
            setReg(ctx, 4, font);
            ctx->f[13] = g.ldf(box + 8u);
            ctx->f[12] = ctx->f[20];
            g.stf(width, ctx->f[22]);
            setReg(ctx, 6, width);
            g.stf(height, ctx->f[22]);
            setReg(ctx, 7, height);
            callAt(0x2175F8u); // Set25C_216108 (measure)
            ctx->f[1] = g.ldf(height);
            ctx->f[0] = g.ldf(box + 0xCu);
            setReg(ctx, 4, font);
            if (lt_s(ctx->f[0], ctx->f[1]))
            {
                setReg(ctx, 5, g.ld32(object + 0x274u));
                ctx->f[13] = 0.0f;
                ctx->f[12] = ctx->f[20];
                callAt(0x2174A8u); // Call2175B8Then215DD8
                g.stf(width, ctx->f[0]);
            }
            ctx->f[1] = g.ldf(width);
            ctx->f[0] = g.ldf(box + 8u);
            if (le_s(ctx->f[1], ctx->f[0]))
                break;
            ctx->f[20] = sub_s(ctx->f[20], ctx->f[21]);
            if (!lt_s(ctx->f[21], ctx->f[20]))
                break;
        }
    }
    const uint64_t offset = g.ldu64(object + 0x280u);
    setReg64(ctx, 2, offset);
    setReg(ctx, 4, frame.at(0x40u));
    if (offset == 0)
    {
        setReg(ctx, 8, g.ld32(object + 0x29Cu));
        setReg(ctx, 4, font);
        setReg(ctx, 5, g.ld32(object + 0x274u));
        setReg(ctx, 6, box);
        ctx->f[12] = ctx->f[20];
        setReg(ctx, 7, colour);
        callAt(0x2173B0u); // ApplyWithTag
        return finish();
    }
    const uint32_t moved = frame.at(0x40u);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 8u);
    callAt(0x3124F4u); // memset(moved, 0, 8)
    ctx->f[2] = cvtsw(static_cast<int32_t>(g.ld32(object + 0x280u)));
    ctx->f[1] = g.ldf(box);
    ctx->f[3] = cvtsw(static_cast<int32_t>(g.ld32(object + 0x284u)));
    ctx->f[0] = g.ldf(box + 4u);
    ctx->f[1] = add_s(ctx->f[1], ctx->f[2]);
    ctx->f[0] = add_s(ctx->f[0], ctx->f[3]);
    g.stf(moved, ctx->f[1]);
    g.stf(moved + 4u, ctx->f[0]);
    const uint64_t pos = g.ldu64(moved);
    setReg64(ctx, 8, pos);
    g.stu64(spot, pos);
    setReg(ctx, 5, g.ld32(object + 0x274u));
    setReg(ctx, 4, font);
    setReg(ctx, 6, spot);
    ctx->f[12] = ctx->f[20];
    setReg(ctx, 7, colour);
    callAt(0x2172B0u); // DrawTextAt_2172B0
    finish();
}
