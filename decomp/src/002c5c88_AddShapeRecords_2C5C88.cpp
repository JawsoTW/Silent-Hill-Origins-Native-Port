// 0x2C5C88 AddShapeRecords_2C5C88(world, ref, boxes, box, t0 testBox, t1 extra): adds the collision records of
// the shape ref +0 (u16 ref +4 its part, 0xFFFF for the whole) to the world's lists: records (world +0xC, +0x10 of
// them, room for +0x14; 0x14 each), matrices (+0x18, +0x1C used, room +0x20; 0x40 each) and boxes (+0x24, 0x20
// each, one per record). The whole shape: its matrix (identity when its description, shape +0x5C, has bit 2 at
// +0x40; else the shape's own) and the box go in through AddShapeRecord_2C55C0. A compound shape (u16 +0xC parts
// in a list from +0x10, 0xC each: +0 the part, +8 its local matrix or 0): each part's matrix (the local one, the
// part's own, or both multiplied by the VU0 microprogram at 0xE68) and box (from the boxes list stepping 0x20, the
// one box for a single part, else the part's box method, description +0x10, or func_2D4A70 when the default at
// 0x683034 is set), then, with more than one part, the box tested against testBox by the VU0 microprogram at 0xDF0
// (margin world +0x70): kept parts nest (bit 1: AddShapeRecord_2C55C0) or become records (+0 the ref's 8 bytes
// with the part index at +4, +8 the part, +0xC 0, +0x10 the matrix). Lists full sets world +0x78 = 1. Returns the
// records added.
// 
// PS2RECOMP-QUIRK: the vcallms runs the VU0 microprogram through the runtime (executeVU0Microprogram), as
// PS2Recomp's code does; on the PS2 the VU0 runs it in parallel with the EE (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2C5C88, AddShapeRecords_2C5C88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t world = arg(ctx, 0), ref = arg(ctx, 1), boxes = arg(ctx, 2);
    const uint32_t box = arg(ctx, 3), testBox = reg(ctx, 8), extra = reg(ctx, 9);
    const Frame frame(ctx, 0xE0);
    auto at = [&](uint32_t o) { return frame.at(o); };
    // lq / sq copies (both addresses forced to a quadword)
    auto copyQ = [&](uint32_t to, uint32_t from, uint32_t bytes) {
        to &= ~0xFu;
        from &= ~0xFu;
        for (uint32_t o = 0; o < bytes; o += 4)
            g.st32(to + o, g.ld32(from + o));
    };
    auto quad = [&](uint32_t a) { a &= ~0xFu; return _mm_setr_ps(g.ldf(a), g.ldf(a + 4), g.ldf(a + 8), g.ldf(a + 12)); };
    auto storeQuad = [&](uint32_t a, __m128 v) {
        a &= ~0xFu;
        float l[4];
        std::memcpy(l, &v, 16);
        for (int k = 0; k < 4; ++k)
            g.stf(a + 4 * k, l[k]);
    };
    const uint32_t first = g.ld32(world + 0x10);
    g.st32(at(0x20), first);
    g.st32(at(0x28), g.ld32(world + 0x18) + 0x40 * g.ld32(world + 0x20));
    g.st32(at(0x10), box);
    uint32_t rec = g.ld32(world + 0xC) + 0x14 * first;
    uint32_t mat = g.ld32(world + 0x18) + 0x40 * g.ld32(world + 0x1C);
    uint32_t boxOut = g.ld32(world + 0x24) + 0x20 * first;
    g.st32(at(0x24), g.ld32(world + 0xC) + 0x14 * g.ld32(world + 0x14));
    const float margin = g.ldf(world + 0x70);
    g.st32(at(0x14), testBox);
    g.st32(at(0x18), extra);
    setReg(ctx, 10, g.ld32(world + 0xC)); // (t2 t3 as the game leaves them)
    setReg(ctx, 11, first << 5);
    // AddShapeRecord_2C55C0(world, ref, part, shape, t0 matrix, t1 0, t2 record, t3 boxes) with testBox / extra on the
    // stack
    auto nest = [&](uint32_t part, uint32_t shape, uint32_t from) {
        g.st32(at(0), g.ld32(at(0x14)));
        g.st32(at(8), g.ld32(at(0x18)));
        setReg(ctx, 8, mat);
        setReg(ctx, 9, 0);
        setReg(ctx, 10, rec);
        setReg(ctx, 11, from);
        call(rdram, ctx, runtime, 0x2C55C0u, {world, ref, part, shape});
    };
    if (g.ld16(ref + 4) == 0xFFFF)
    {
        const uint32_t shape = g.ld32(ref), desc = g.ld32(shape + 0x5C);
        if (g.ld32(desc + 0x40) & 2)
        {
            ctx->f[0] = 0.0f;
            ctx->f[1] = 1.0f;
            g.stf(mat + 0x30, 0.0f);
            g.stf(mat, 1.0f);
            g.st32(mat + 0xC, g.ld32(mat + 0xC) | 0x20003);
            g.stf(mat + 0x28, 1.0f);
            g.stf(mat + 0x14, 1.0f);
            for (const uint32_t o : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
                g.stf(mat + o, 0.0f);
        }
        else
            copyQ(mat, shape, 0x40);
        copyQ(g.ld32(world + 0x24) + 0x20 * first, g.ld32(at(0x10)), 0x20);
        nest(g.ld16(ref + 4), g.ld32(ref), boxes);
        ret(ctx, g.ld32(world + 0x10) - g.ld32(at(0x20)));
        return;
    }
    const uint32_t shape = g.ld32(ref);
    g.st32(at(0x1C), g.ld16(shape + 0xC));
    uint32_t entry = g.ld32(shape + 0x10), from = boxes;
    for (uint32_t i = 0; i < g.ld32(at(0x1C)); ++i, entry += 0xC, from = from != 0 ? from + 0x20 : 0)
    {
        if (!(mat < g.ld32(at(0x28)) && rec < g.ld32(at(0x24))))
        {
            g.st32(world + 0x78, 1);
            break;
        }
        const uint32_t part = g.ld32(entry), local = g.ld32(entry + 8), desc = g.ld32(part + 0x5C);
        // its matrix
        if (g.ld32(desc + 0x40) & 2)
            copyQ(mat, local, 0x40);
        else if (local == 0)
            copyQ(mat, part, 0x40);
        else
        {
            for (uint32_t k = 0; k < 4; ++k)
            {
                ctx->vu0_vf[1 + k] = quad(part + 0x10 * k);
                ctx->vu0_vf[5 + k] = quad(local + 0x10 * k);
            }
            ctx->vu0_tpc = 0xE68;
            runtime->executeVU0Microprogram(rdram, ctx, 0xE68);
            const uint64_t flags = static_cast<uint64_t>(g.ld32(part + 0xC)) & g.ld32(local + 0xC);
            setReg64(ctx, 8, g.ld32(part + 0xC));
            setReg64(ctx, 9, g.ld32(local + 0xC));
            setReg64(ctx, 10, flags);
            g.st32(mat + 0xC, static_cast<uint32_t>(flags));
            for (uint32_t k = 0; k < 4; ++k)
                storeQuad(mat + 0x10 * k, ctx->vu0_vf[9 + k]);
        }
        // its box
        if (from != 0)
            copyQ(boxOut, from, 0x20);
        else if (g.ld32(at(0x1C)) == 1)
            copyQ(boxOut, g.ld32(at(0x10)), 0x20);
        else if (g.ld32(0x683034u) == 0x3372F0u && g.ld16(g.ld32(g.ld32(entry) + 0x5C)) - 1u < 5)
            call(rdram, ctx, runtime, 0x2D4A70u, {g.ld32(entry), mat, 0, boxOut});
        else
            call(rdram, ctx, runtime, g.ld32(desc + 0x10), {g.ld32(entry), mat, 0, boxOut});
        // with more than one part, only one whose box meets testBox
        if (g.ld32(at(0x1C)) != 1)
        {
            ctx->vu0_vf[2] = quad(boxOut);
            ctx->vu0_vf[1] = quad(boxOut + 0x10);
            ctx->vu0_vf[4] = quad(g.ld32(at(0x14)));
            ctx->vu0_vf[3] = quad(g.ld32(at(0x14)) + 0x10);
            uint32_t bits;
            std::memcpy(&bits, &margin, 4);
            setReg(ctx, 8, bits);
            ctx->vu0_vf[5] = _mm_castsi128_ps(ctx->r[8]);
            ctx->vu0_tpc = 0xDF0;
            runtime->executeVU0Microprogram(rdram, ctx, 0xDF0);
            setReg(ctx, 2, ctx->vi[1]);
            if (ctx->vi[1] == 0)
                continue;
        }
        if (g.ld32(desc + 0x40) & 1)
        {
            nest(i & 0xFFFF, g.ld32(entry), from);
            const uint32_t n = g.ld32(world + 0x10);
            mat = g.ld32(world + 0x18) + 0x40 * g.ld32(world + 0x1C);
            rec = g.ld32(world + 0xC) + 0x14 * n;
            boxOut = g.ld32(world + 0x24) + 0x20 * n;
        }
        else
        {
            g.st32(rec + 0x10, mat);
            boxOut += 0x20;
            for (uint32_t b = 0; b < 8; ++b)
                g.st8(rec + b, g.ld8(ref + b));
            mat += 0x40;
            g.st16(rec + 4, static_cast<uint16_t>(i));
            g.st32(rec + 0xC, 0);
            g.st32(rec + 8, g.ld32(entry));
            rec += 0x14;
        }
    }
    const uint32_t count = static_cast<uint32_t>(static_cast<int32_t>((rec - g.ld32(world + 0xC)) * 0xCCCCCCCDu) >> 2);
    g.st32(world + 0x1C, static_cast<uint32_t>(static_cast<int32_t>(mat - g.ld32(world + 0x18)) >> 6));
    g.st32(world + 0x10, count);
    ret(ctx, count - g.ld32(at(0x20)));
}
