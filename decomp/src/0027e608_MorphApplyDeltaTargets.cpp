// 0x27E608 MorphApplyDeltaTargets(object): blends delta morph targets into the object's geometry (object +0x18).
// The geometry's morph data (at its plugin offset gp-0x7810) holds the target count (+0), the targets (+4, 0x40
// bytes each) and the weights last applied (+8); the object's own data (at its plugin offset gp-0x7804) holds the
// current weights (+0) and a callback (+8). For each target whose weight changed (c.eq.s), the geometry is locked
// (0x256620 RpGeometryLock with the target's +0xC) and the target's run-length list (+0x10 bytes, +0x14 of them:
// bit 0x80 = that many (low 7 bits) vertices get a delta, else that many are skipped) drives up to four passes by
// its flags (+8): 2 positions (morph target 0's +0x14, deltas +0x20) and 0x10 normals (+0x18, deltas +0x24) get
// (current - last) * delta; 8 prelit colours (geometry +0x30, byte deltas +0x28) lose cvt.w.s(last * delta) and
// gain cvt.w.s(current * delta) per byte (A, B, G, R order); 4 texture coordinates (geometry +0x34, deltas +0x2C)
// get (current - last) * delta. Then the geometry is unlocked (0x256670) and the weight remembered. Last the
// callback runs with the object, which is returned.
// a1-a3 are left as the game leaves them at the unlock and the callback (fake callees in the kit hash them).
// PS2RECOMP-QUIRK: float subtracts / multiplies / adds and cvt.s.w / cvt.w.s (PS2 rules) through the upper_fpu helpers.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x27E608, MorphApplyDeltaTargets, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xE0); // the game's stack frame: the object and the geometry's arrays at +0 .. +0x14
    const uint32_t object = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28);
    const float savedF20 = ctx->f[20];
    float &delta = ctx->f[20]; // kept in f20 like the game
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    g.st32(stackFrame.at(0), object);
    auto finish = [&]() {
        const uint32_t self = g.ld32(stackFrame.at(0));
        call(rdram, ctx, runtime, g.ld32(object + g.ld32(gp - 0x7804u) + 8u), {self});
        delta = savedF20;
        return ret(ctx, g.ld32(stackFrame.at(0)));
    };

    const uint32_t geometry = g.ld32(object + 0x18u);
    const uint32_t morph = g.ld32(geometry + g.ld32(gp - 0x7810u));
    const uint32_t own = object + g.ld32(gp - 0x7804u);
    if (morph == 0)
        return finish();
    setReg(ctx, 5, 0);
    if (g.ld32(own) == 0)
        return finish();
    const uint32_t target0 = g.ld32(geometry + 0x5Cu);
    const uint32_t vertices = g.ld32(target0 + 0x14u), normals = g.ld32(target0 + 0x18u);
    const uint32_t colours = g.ld32(geometry + 0x30u), texCoords = g.ld32(geometry + 0x34u);
    g.st32(stackFrame.at(8), normals);
    g.st32(stackFrame.at(4), vertices);
    g.st32(stackFrame.at(0xC), colours);
    g.st32(stackFrame.at(0x10), texCoords);
    setReg(ctx, 6, colours);
    if (g.ld32(morph) == 0)
        return finish();

    for (uint32_t i = 0;;)
    {
        const uint32_t next = i + 1u;
        setReg(ctx, 6, next);
        g.st32(stackFrame.at(0x14), next);
        const uint32_t weightOffset = i * 4u;
        const float current = ldf(g.ld32(own) + weightOffset), last = ldf(g.ld32(morph + 8u) + weightOffset);
        if (!eq_s(current, last))
        {
            delta = sub_s(current, last);
            const uint32_t target = g.ld32(morph + 4u) + (i << 6);
            const uint32_t uvDeltas = g.ld32(target + 0x2Cu), posDeltas = g.ld32(target + 0x20u);
            const uint32_t normalDeltas = g.ld32(target + 0x24u), colourDeltas = g.ld32(target + 0x28u);
            const uint32_t runs = target + 0x10u; // {bytes, count}
            call(rdram, ctx, runtime, 0x256620u, {geometry, g.ld32(target + 0xCu)});

            // positions / normals / texture coordinates: base[vertex] += delta * deltas[k] (3 or 2 floats)
            auto addDeltas = [&](uint32_t base, uint32_t deltas, uint32_t floats) {
                const uint32_t count = g.ld32(runs + 4u);
                setReg(ctx, 5, count);
                if (count == 0)
                    return;
                const uint32_t bytes = g.ld32(runs);
                const uint32_t stride = floats * 4u;
                uint32_t vertex = 0, offset = 0;
                for (uint32_t run = 0; run < g.ld32(runs + 4u);)
                {
                    const uint32_t runAt = bytes + run;
                    const uint32_t b = g.ld8(runAt);
                    if ((b & 0x80u) == 0)
                        vertex += b & 0x7Fu;
                    else if ((b & 0x7Fu) != 0)
                    {
                        for (uint32_t k = 0; k < (g.ld8(runAt) & 0x7Fu); k = (k + 1u) & 0xFFu)
                        {
                            const uint32_t to = base + vertex * stride, from = deltas + offset;
                            const float x = ldf(to), y = ldf(to + 4u);
                            const float z = floats == 3u ? ldf(to + 8u) : 0.0f;
                            stf(to, add_s(x, mul_s(delta, ldf(from))));
                            stf(to + 4u, add_s(y, mul_s(delta, ldf(from + 4u))));
                            if (floats == 3u)
                                stf(to + 8u, add_s(z, mul_s(delta, ldf(from + 8u))));
                            ++vertex;
                            offset += stride;
                        }
                    }
                    ++run;
                }
                setReg(ctx, 5, g.ld32(runs + 4u));
                setReg(ctx, 6, offset);
                setReg(ctx, 7, bytes);
            };
            const uint32_t flags = g.ld32(target + 8u);
            if (flags & 2u)
                addDeltas(g.ld32(stackFrame.at(4)), posDeltas, 3);
            if (g.ld32(target + 8u) & 0x10u)
                addDeltas(g.ld32(stackFrame.at(8)), normalDeltas, 3);
            if (g.ld32(target + 8u) & 8u)
            {
                const uint32_t count = g.ld32(runs + 4u);
                setReg(ctx, 5, count);
                uint32_t vertex = 0, offset = 0;
                for (uint32_t run = 0; run < g.ld32(runs + 4u);)
                {
                    const uint32_t b = g.ld8(g.ld32(runs) + run);
                    if ((b & 0x80u) == 0)
                        vertex += b & 0x7Fu;
                    else if ((b & 0x7Fu) != 0)
                    {
                        for (uint32_t k = 0; k < (g.ld8(g.ld32(runs) + run) & 0x7Fu); k = (k + 1u) & 0xFFu)
                        {
                            const uint32_t from = colourDeltas + offset;
                            const uint32_t to = vertex * 4u + g.ld32(stackFrame.at(0xC));
                            const float d3 = cvtsw(static_cast<int32_t>(g.ld8(from + 3u)));
                            const float lastW = ldf(g.ld32(morph + 8u) + weightOffset);
                            const float currentW = ldf(g.ld32(own) + weightOffset);
                            int32_t c3 = static_cast<int32_t>(g.ld8(to + 3u));
                            int32_t c2 = static_cast<int32_t>(g.ld8(to + 2u));
                            int32_t c1 = static_cast<int32_t>(g.ld8(to + 1u));
                            int32_t c0 = static_cast<int32_t>(g.ld8(to));
                            // take off the last weight's share, byte by byte (A, B, G, R)
                            c3 -= cvtws(mul_s(lastW, d3));
                            g.st8(to + 3u, static_cast<uint8_t>(c3));
                            c2 -= cvtws(mul_s(lastW, cvtsw(static_cast<int32_t>(g.ld8(from + 2u)))));
                            g.st8(to + 2u, static_cast<uint8_t>(c2));
                            c1 -= cvtws(mul_s(lastW, cvtsw(static_cast<int32_t>(g.ld8(from + 1u)))));
                            g.st8(to + 1u, static_cast<uint8_t>(c1));
                            c0 -= cvtws(mul_s(lastW, cvtsw(static_cast<int32_t>(g.ld8(from)))));
                            g.st8(to, static_cast<uint8_t>(c0));
                            // and add the current one's
                            c3 += cvtws(mul_s(currentW, cvtsw(static_cast<int32_t>(g.ld8(from + 3u)))));
                            g.st8(to + 3u, static_cast<uint8_t>(c3));
                            c2 += cvtws(mul_s(currentW, cvtsw(static_cast<int32_t>(g.ld8(from + 2u)))));
                            g.st8(to + 2u, static_cast<uint8_t>(c2));
                            c1 += cvtws(mul_s(currentW, cvtsw(static_cast<int32_t>(g.ld8(from + 1u)))));
                            g.st8(to + 1u, static_cast<uint8_t>(c1));
                            c0 += cvtws(mul_s(currentW, cvtsw(static_cast<int32_t>(g.ld8(from)))));
                            g.st8(to, static_cast<uint8_t>(c0));
                            setReg(ctx, 6, static_cast<uint32_t>(c0));
                            setReg(ctx, 7, to + 4u);
                            ++vertex;
                            offset += 4u;
                        }
                    }
                    ++run;
                }
                setReg(ctx, 5, g.ld32(runs + 4u));
            }
            if (g.ld32(target + 8u) & 4u)
                addDeltas(g.ld32(stackFrame.at(0x10)), uvDeltas, 2);
            call(rdram, ctx, runtime, 0x256670u, {geometry});
        }
        // remember the weight
        ctx->f[0] = ldf(g.ld32(own) + weightOffset);
        stf(g.ld32(morph + 8u) + weightOffset, ctx->f[0]);
        i = g.ld32(stackFrame.at(0x14));
        setReg(ctx, 5, i);
        if (i >= g.ld32(morph))
            break;
    }
    return finish();
}
