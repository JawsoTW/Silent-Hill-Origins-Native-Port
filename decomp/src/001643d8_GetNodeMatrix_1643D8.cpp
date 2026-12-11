// 0x1643D8 GetNodeMatrix_1643D8(unused, node, out): the matrix of a node for its current step (node->+0x24 steps of
// 4 bytes, index byte +0x28; the step's kind at +4, its target at +5, 0xFF = 9999). Kinds 3 / 4, or no +4, give 0.
// A fixed matrix (+0x3C) is copied (64 bytes); otherwise, with a getter (+0x40) and the ready test (+0x50, on
// +0x5C) passing (a failing test sets +0x2C, 0), the getter fills a matrix on the stack and: kind 0 combines the
// target's matrix (+0x44 getter) with it (RwMatrixTransform 0x24BE90); kind 1 takes the target's rotation only
// (its position moved to the origin and back through func_24BCD0); other kinds take the getter's matrix of +0x38
// (refreshing it when +0x34 has flag 2 or 4, then clearing flag 2). Returns 1 with a matrix.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1643D8, GetNodeMatrix_1643D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 1), out = arg(ctx, 2);
    const Frame frame(ctx, 0x180);
    const uint32_t target = frame.at(0), own = frame.at(0x40), rotation = frame.at(0x80);
    const uint32_t move = frame.at(0xC0), work = frame.at(0xD0);
    const uint32_t transform = 0x24BE90u, translate = 0x24BCD0u;
    // copies a 64-byte matrix (unaligned)
    const auto copy64 = [&](uint32_t to, uint32_t from) {
        for (uint32_t k = 0; k < 0x40; k += 8)
            g.stu64(to + k, g.ldu64(from + k));
    };

    const uint32_t steps = g.ld32(node + 0x24);
    const uint32_t kind = g.ld8(steps + 4 * g.ld8(node + 0x28) + 4);
    if (kind - 3 < 2 || g.ld32(node + 4) == 0)
        return ret(ctx, 0);
    if (const uint32_t fixed = g.ld32(node + 0x3C); fixed != 0)
    {
        copy64(out, fixed);
        return ret(ctx, 1);
    }
    if (g.ld32(node + 0x40) == 0)
        return ret(ctx, 0);
    if (const uint32_t ready = g.ld32(node + 0x50); ready != 0 && call(rdram, ctx, runtime, ready, {g.ld32(node + 0x5C)}) == 0)
    {
        g.st32(node + 0x2C, 1);
        return ret(ctx, 0);
    }

    uint32_t which = g.ld8(steps + 4 * g.ld8(node + 0x28) + 5);
    if (which == 0xFF)
        which = 9999;
    const uint32_t getter = g.ld32(node + 0x40);
    call(rdram, ctx, runtime, getter, {own, g.ld32(node + 0x5C), getter});
    if (kind == 0)
    {
        call(rdram, ctx, runtime, g.ld32(node + 0x44), {which, target, g.ld32(node + 0x5C)});
        call(rdram, ctx, runtime, transform, {out, target, 0});
        call(rdram, ctx, runtime, transform, {out, own, 2});
        return ret(ctx, 1);
    }
    if (kind == 1)
    {
        call(rdram, ctx, runtime, g.ld32(node + 0x44), {which, target, g.ld32(node + 0x5C)});
        // the target's rotation about its own position: to the origin, rotate, and back
        copy64(rotation, target);
        const uint32_t pos = rotation + 0x30;
        // PS2RECOMP-QUIRK: neg.s goes through the recompiler's FPU helper.
        g.stf(move, neg_s(g.ldf(pos)));
        g.stf(move + 4, neg_s(g.ldf(pos + 4)));
        g.stf(move + 8, neg_s(g.ldf(pos + 8)));
        g.st32(pos + 4, 0);
        g.st32(pos + 8, 0);
        g.st32(pos, 0);
        call(rdram, ctx, runtime, translate, {work, move, 0});
        call(rdram, ctx, runtime, transform, {work, rotation, 2});
        g.stf(move, neg_s(g.ldf(move)));
        g.stf(move + 4, neg_s(g.ldf(move + 4)));
        g.stf(move + 8, neg_s(g.ldf(move + 8)));
        call(rdram, ctx, runtime, translate, {work, move, 2});
        call(rdram, ctx, runtime, transform, {out, work, 0});
        call(rdram, ctx, runtime, transform, {out, own, 2});
        return ret(ctx, 1);
    }
    if ((g.ld32(node + 0x34) & 6) != 0)
    {
        call(rdram, ctx, runtime, g.ld32(node + 0x40), {g.ld32(node + 0x38), g.ld32(node + 0x5C)});
        g.st16(node + 0x34, uint16_t(g.ld16(node + 0x34) & 0xFFFD));
    }
    call(rdram, ctx, runtime, transform, {out, g.ld32(node + 0x38), 0});
    ret(ctx, 1);
}
