// 0x2182D8 SplitSegmentBsp(tree, node, segment): walks a BSP tree (nodes +0x10, 8 bytes: plane index, front leaf,
// back leaf, front child, back child; planes +0xC, 16 bytes) with a segment (from +0, to +0xC). Both ends in front
// (or both behind) take that side: a leaf, or child 0, goes to 0x217D70 (tree, leaf, child, segment), else the walk
// goes on at the child. A segment that crosses the plane (or a child naming its own node) is cut at the plane: the
// near half goes to 0x217D70 on the near side first, and when that answers 0 the far half on the far side; a near
// answer that is not 0 returns 1.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x2182D8, SplitSegmentBsp, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tree = arg(ctx, 0), seg = arg(ctx, 2);
    uint32_t idx = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[18], 16);
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 31));

    // PS2RECOMP-QUIRK: float math (mul.s / add.s / sub.s / div.s / neg.s) and compares (c.lt.s / c.le.s) round and
    // compare by host IEEE rules here; the EE FPU chops and has no NaN / infinity / denormals.
    for (;;)
    {
        const uint32_t node = g.ld32(tree + 0x10u) + idx * 8u;
        const uint32_t plane = g.ld32(tree + 0xCu) + static_cast<uint32_t>(g.ld16(node)) * 16u;
        const float p0[3] = {g.ldf(seg), g.ldf(seg + 4u), g.ldf(seg + 8u)};
        const float p1[3] = {g.ldf(seg + 0xCu), g.ldf(seg + 0x10u), g.ldf(seg + 0x14u)};
        const float n[4] = {g.ldf(plane), g.ldf(plane + 4u), g.ldf(plane + 8u), g.ldf(plane + 0xCu)};
        const float d0 = add_s(add_s(add_s(mul_s(n[0], p0[0]), mul_s(n[1], p0[1])), mul_s(n[2], p0[2])), n[3]);
        const float d1 = add_s(add_s(add_s(mul_s(n[0], p1[0]), mul_s(n[1], p1[1])), mul_s(n[2], p1[2])), n[3]);
        ctx->f[12] = p1[0];

        // one side: +2 / +4 in front, +3 / +6 behind
        int side = -1;
        if (lt_s(0.0f, d0))
        {
            if (le_s(0.0f, d1))
                side = 0;
        }
        else if (le_s(d1, 0.0f))
            side = 1;
        if (side >= 0)
        {
            const uint32_t leaf = g.ld8(node + 2u + side), child = g.ld16(node + 4u + 2u * side);
            if (leaf != 0 || child == 0)
            {
                ctx->f[0] = d1;
                call(rdram, ctx, runtime, 0x217D70u, {tree, leaf, child, seg});
                return retVoid(ctx);
            }
            if (child != idx)
            {
                idx = child;
                continue;
            }
        }

        // cut at the plane: mid = from + (to - from) * (-d0 / (d1 - d0))
        const float t = div_s(neg_s(d0), sub_s(d1, d0));
        float mid[3];
        mid[2] = add_s(mul_s(sub_s(p1[2], p0[2]), t), p0[2]);
        mid[0] = add_s(mul_s(sub_s(p1[0], p0[0]), t), p0[0]);
        mid[1] = add_s(mul_s(sub_s(p1[1], p0[1]), t), p0[1]);
        const uint32_t m = frame.at(0), near = frame.at(0x10), far = frame.at(0x30);
        for (uint32_t k = 0; k < 3; ++k)
            g.stf(m + k * 4u, mid[k]);
        g.stu64(near, g.ldu64(seg));
        g.st32(near + 8u, g.ld32(seg + 8u));
        g.stu64(near + 0xCu, g.ldu64(m));
        g.st32(near + 0x14u, g.ld32(m + 8u));
        g.stu64(far, g.ldu64(m));
        g.st32(far + 8u, g.ld32(m + 8u));
        g.stu64(far + 0xCu, g.ldu64(seg + 0xCu));
        g.st32(far + 0x14u, g.ld32(seg + 0x14u));
        ctx->f[0] = 0.0f;

        const uint32_t first = lt_s(0.0f, d0) ? 0u : 1u, second = first ^ 1u;
        call(rdram, ctx, runtime, 0x217D70u,
             {tree, g.ld8(node + 2u + first), g.ld16(node + 4u + 2u * first), near});
        if (reg64(ctx, 2) != 0)
            return ret(ctx, 1u);
        call(rdram, ctx, runtime, 0x217D70u,
             {tree, g.ld8(node + 2u + second), g.ld16(node + 4u + 2u * second), far});
        return retVoid(ctx);
    }
}
