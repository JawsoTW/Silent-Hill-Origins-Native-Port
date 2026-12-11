// 0x2D2910 CollectBoxPairs(self, items, count, mask): appends to the pair list (self +4: used +0x84, capacity +0x88,
// records +0x80, 0x14 bytes each) every pair of one of self's objects (array +8, count +0xC; empty slots skipped)
// and one of the count items whose boxes are within the tolerance of each other. The object's box comes from
// 0x2A9CC0(object, 0, 0, box) (min +0, max +0x10 on the stack), the item's from 0x2AD2E0(item +0x24, item, box2)
// (+0x20 / +0x30; skipped when it returns 0). With a mask, an item is skipped when the mask's bit
// (0x2AD5C8(item +0x24, item) * mask +4 + object +0x5A) is set (bit words from mask +0xC). The boxes pass unless
// one of max - other min (x, y, z, both ways) is above the tolerance (the float at *(self +0) + 0xC014). A record
// gets the 8 bytes object / 0xFFFF / (two stack bytes, as the game copies them), the item +8, 0x8000 (halfword)
// +0xC and 0 +0x10. Returns the number of records added; 0 at once when the list is already full, and it stops
// when the list fills.
// 0x100-byte frame: box +0, box2 +0x20, the record's head +0x40, items +0x50, count +0x54, the first used +0x58,
// mask +0xC +0x5C, ra +0x60, fp +0x70, s7..s0 +0x80..+0xF0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2D2910, CollectBoxPairs, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = reg(ctx, 4), mask = reg(ctx, 7);
    Frame f(ctx, 0x100);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[8] = {0xF0, 0xE0, 0xD0, 0xC0, 0xB0, 0xA0, 0x90, 0x80}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x70u, saved[16]);
    g.st64(sp + 0x78u, saved[17]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x60u, ra);
    const auto finish = [&](uint32_t result) {
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg(ctx, 2); };
    g.st32(sp + 0x50u, reg(ctx, 5));
    g.st32(sp + 0x54u, reg(ctx, 6));
    const uint32_t list = g.ld32(self + 4u);
    const uint32_t first = g.ld32(list + 0x84u);
    g.st32(sp + 0x58u, first);
    if (!(g.ld32(sp + 0x58u) < g.ld32(list + 0x88u)))
        return finish(0);
    const uint32_t box = sp, box2 = sp + 0x20u, head = sp + 0x40u;
    const auto done = [&]() { return finish(g.ld32(list + 0x84u) - g.ld32(sp + 0x58u)); };
    const bool any = g.ld32(self + 0xCu) != 0;
    setReg(ctx, 5, g.ld32(self + 8u));
    if (!any)
        return done();
    for (uint32_t o = 0, slot = reg(ctx, 5); o < g.ld32(self + 0xCu); ++o, slot += 4u)
    {
        const uint32_t object = g.ld32(slot);
        setReg(ctx, 5, 0xFFFFu);
        if (object == 0)
            continue;
        g.st16(head + 4u, 0xFFFFu);
        g.st32(head, object);
        setReg(ctx, 4, object);
        setReg(ctx, 5, 0);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, box);
        fn(0x2A9CC0u);
        setReg(ctx, 6, g.ld32(sp + 0x54u));
        if (g.ld32(sp + 0x54u) == 0)
            continue;
        const uint32_t items = g.ld32(sp + 0x50u);
        g.st32(sp + 0x5Cu, mask + 0xCu);
        for (uint32_t i = 0, at = items; i < g.ld32(sp + 0x54u); ++i, at += 4u)
        {
            setReg(ctx, 5, g.ld32(at));
            if (mask != 0)
            {
                setReg(ctx, 4, g.ld32(g.ld32(at) + 0x24u));
                const uint32_t kind = fn(0x2AD5C8u);
                const uint32_t bit = kind * g.ld32(mask + 4u) + g.ld16(g.ld32(slot) + 0x5Au);
                setReg(ctx, 4, g.ld32(sp + 0x5Cu) + (bit >> 5) * 4u);
                setReg(ctx, 5, g.ld32(sp + 0x5Cu));
                if ((g.ld32(reg(ctx, 4)) & (1u << (bit & 31u))) != 0)
                    continue;
            }
            const uint32_t item = g.ld32(at);
            setReg(ctx, 5, item);
            setReg(ctx, 4, g.ld32(item + 0x24u));
            setReg(ctx, 6, box2);
            if (fn(0x2AD2E0u) == 0)
                continue;
            setReg(ctx, 6, 0x8000u);
            const float tolerance = g.ldf(g.ld32(g.ld32(self)) + 0xC014u);
            // (f0 keeps the last difference, as in the game)
            const auto apart = [&](uint32_t maxAt, uint32_t minAt) {
                ctx->f[0] = sub_s(g.ldf(maxAt), g.ldf(minAt));
                return lt_s(tolerance, ctx->f[0]);
            };
            bool far = false;
            for (uint32_t c = 0; c < 3 && !far; ++c)
                far = apart(box + 0x10u + c * 4u, box2 + c * 4u) || apart(box2 + 0x10u + c * 4u, box + c * 4u);
            if (far)
                continue;
            const uint32_t k = g.ld32(list + 0x84u);
            setReg(ctx, 5, 0x14u);
            g.st32(list + 0x84u, k + 1u);
            const uint32_t rec = g.ld32(list + 0x80u) + k * 0x14u;
            const uint32_t w0 = g.ld32(head), w1 = g.ld32(head + 4u);
            g.st32(rec, w0);
            g.st32(rec + 4u, w1);
            g.st32(rec + 0x10u, 0);
            g.st16(rec + 0xCu, 0x8000u);
            g.st32(rec + 8u, g.ld32(at));
            setReg(ctx, 4, g.ld32(list + 0x84u));
            if (g.ld32(list + 0x84u) == g.ld32(list + 0x88u))
                return done();
        }
    }
    done();
}
