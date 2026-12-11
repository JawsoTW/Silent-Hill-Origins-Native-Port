// 0x308990 SetupDrawChain (node, ctx): for each node of the chain (+0x14 next; a node without +8 is skipped): the shape s = node,
// or 0x288D50() filled with 0x288120(s, node) when +0xC is 0; its point table (s->+0 or 0x24A4A8(s->+0) when s->+4 is -1) and count - 1
// (at least 3; 0x24A530 when -1); sets the state hook 0x730FE8 (1 = ctx->+0x68->+0, 9 = its +0x50 low byte, 2 = its nibble 8 when the
// same as nibble 12, else 0; or just 1 = 0 without +0x68), gets the shape's 2-D box (0x288DA8(s, box)) and fills the draw state at
// 0x7063B0 (+0x728 ctx, +0x738 table, +0x73C last point, +0x740 node->+0x10, +0x744 1.0, +0x74C / +0x750 box start, +0x75C / +0x760 1 /
// size, +0x764 count rounded up to even); queues a 0x14-byte packet (0x2488F8, then 0x249038([+0x7F0], packet + 0xC, 0, 0x14)) and goes
// on with the next node; returns node, or 0 when queueing fails
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x308990, SetupDrawChain, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0);
    const uint32_t sp = reg(ctx, 29), node = arg(ctx, 0), dctx = arg(ctx, 1);
    const uint32_t kState = 0x7063B0u, kStateHook = 0x730FE8u;
    const float one = fbits(0x3F800000u);

    if (node == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(node + 8) != 0)
    {
        // the shape and its point table
        uint32_t shape = node;
        if (g.ld32(node + 0xC) == 0)
        {
            shape = jal(rdram, ctx, runtime, 0x288D50u);
            jal(rdram, ctx, runtime, 0x288120u, {shape, node});
        }
        const uint32_t table = g.ld32(shape + 4) != 0xFFFFFFFFu ? g.ld32(shape)
                                                               : jal(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(shape)});
        int32_t last = g.ld32(shape + 4) != 0xFFFFFFFFu ? static_cast<int32_t>(g.ld32(shape + 4)) - 1
                                                       : static_cast<int32_t>(jal(rdram, ctx, runtime, 0x24A530u, {g.ld32(shape)})) - 1;
        if (!(2 < last))
            last = 3;
        const uint32_t lastPoint = table + static_cast<uint32_t>(last) * 0x18 - 0x18;

        // the draw state hook
        const uint32_t mode = g.ld32(dctx + 0x68);
        if (mode != 0)
        {
            const uint32_t bits = g.ld32(mode + 0x50);
            const uint32_t nib8 = (bits & 0xF00) >> 8, nib12 = (bits & 0xF000) >> 12;
            const uint32_t fn = g.ld32(kStateHook);
            jal(rdram, ctx, runtime, fn, {1, g.ld32(mode)});
            jal(rdram, ctx, runtime, g.ld32(kStateHook), {9, bits & 0xFF});
            jal(rdram, ctx, runtime, g.ld32(kStateHook), {2, nib8 == nib12 ? nib8 : 0});
        }
        else
            jal(rdram, ctx, runtime, g.ld32(kStateHook), {1, 0});

        // the 2-D box, starting from the first point
        const float px = g.ldf(table + 4), py = g.ldf(table + 8);
        g.stf(sp, px);
        g.stf(sp + 8, px);
        g.stf(sp + 4, py);
        g.stf(sp + 0xC, py);
        ctx->f[1] = px;
        ctx->f[0] = py;
        jal(rdram, ctx, runtime, 0x288DA8u, {shape, sp});
        const float x0 = g.ldf(sp), y0 = g.ldf(sp + 4);
        const float w = sub_s(g.ldf(sp + 8), x0), h = sub_s(g.ldf(sp + 0xC), y0);
        g.stf(kState + 0x74C, x0);
        g.stf(kState + 0x750, y0);
        g.stf(kState + 0x75C, div_s(one, w));
        g.stf(kState + 0x760, div_s(one, h));
        g.st32(kState + 0x728, dctx);
        g.st32(kState + 0x740, g.ld32(node + 0x10));
        g.stf(kState + 0x744, one);
        g.st32(kState + 0x740, g.ld32(node + 0x10));

        // the packet
        const uint32_t packet = jal(rdram, ctx, runtime, 0x2488F8u);
        g.st32(kState + 0x738, table);
        g.st32(kState + 0x73C, lastPoint);
        g.st32(kState + 0x764, static_cast<uint32_t>(last) + (static_cast<uint32_t>(last) & 1));
        g.st16(packet, g.ld16(kState + 0x764));
        g.st32(packet + 8, 0x14);
        g.st32(packet + 4, g.ld32(kState + 0x504));
        if (jal(rdram, ctx, runtime, 0x249038u, {g.ld32(kState + 0x7F0), packet + 0xC, 0, 0x14}) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    jal(rdram, ctx, runtime, 0x308990u, {g.ld32(node + 0x14), dctx});
    ret(ctx, node);
}
