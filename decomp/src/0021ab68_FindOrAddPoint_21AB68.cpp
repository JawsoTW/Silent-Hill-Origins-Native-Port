// 0x21AB68 FindOrAddPoint(list, pos, key f12): a point list {+0 first, +4 count} of nodes {+0 position (3 floats),
// +0xC key, +0x10 next, +0x14 index}. A node whose key is within 0.01 ((key - k)^2 < 1e-4) and whose position is
// within 0.001 (squared distance < 1e-6) is the answer. Otherwise a node comes from the pool at 0x5C02C4 (the
// allocator at 0x7310E0, (pool, 5)), gets the position, key and the next index, and goes at the front. Returns the
// node.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x21AB68, FindOrAddPoint, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), pos = arg(ctx, 1);
    const float key = farg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const float kKeyNear = fbits(0x38D1B717u), kPosNear = fbits(0x358637BEu); // 1e-4, 1e-6

    // PS2RECOMP-QUIRK: sub.s / mul.s / add.s and c.lt.s go through the recompiler's FPU helpers.
    for (uint32_t node = g.ld32(list); node != 0; node = g.ld32(node + 0x10u))
    {
        const float dk = sub_s(key, g.ldf(node + 0xCu));
        if (!setCC(ctx, lt_s(mul_s(dk, dk), kKeyNear)))
            continue;
        const float dx = sub_s(g.ldf(pos), g.ldf(node));
        g.stf(frame.at(0), dx);
        const float dy = sub_s(g.ldf(pos + 4u), g.ldf(node + 4u));
        g.stf(frame.at(4), dy);
        const float nz = g.ldf(node + 8u);
        const float dz = sub_s(g.ldf(pos + 8u), nz);
        g.stf(frame.at(8), dz);
        const float d2 = add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), mul_s(dz, dz));
        if (setCC(ctx, lt_s(d2, kPosNear)))
        {
            ctx->f[0] = nz;
            return ret(ctx, node);
        }
    }
    const uint32_t alloc = g.ld32(0x7310E0u);
    setReg(ctx, 2, alloc);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 6, 0x5C0000u);
    const uint32_t node = call(rdram, ctx, runtime, alloc, {g.ld32(0x5C02C4u), 5u});
    g.stu64(node, g.ldu64(pos));
    g.st32(node + 8u, g.ld32(pos + 8u));
    g.stf(node + 0xCu, key);
    g.st32(node + 0x10u, g.ld32(list));
    g.st32(node + 0x14u, g.ld32(list + 4u));
    g.st32(list, node);
    g.st32(list + 4u, g.ld32(list + 4u) + 1u);
    ret(ctx, node);
}
