// 0x218558 QuerySegmentBsp(tree, from, to, tag): walks a BSP tree (nodes +0x10, 8 bytes: plane index, front leaf,
// back leaf, front child, back child; planes +0xC, 16 bytes) with the sphere around a segment (its midpoint, half
// its length by Vec3Length 0x24EAA0). A node the sphere straddles goes to 0x2182D8 (tree, node, segment); a side
// that ends in a leaf goes to 0x217D70 (tree, leaf, child, segment); reaching child 0 returns 0. The tag goes in
// +0x30. The segment (from, to, half delta, midpoint) is kept on the stack for the callees.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x218558, QuerySegmentBsp, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tree = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2), tag = arg(ctx, 3);
    const Frame frame(ctx, 0x70);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    g.stf(frame.at(0x60), ctx->f[20]);

    // the segment on the stack: from +0, to +0xC, delta +0x20, midpoint +0x30 (copied 8 + 4 bytes at a time)
    const uint32_t seg = frame.at(0);
    const uint64_t from01 = g.ldu64(from);
    g.stu64(seg, from01);
    g.st32(seg + 8u, g.ld32(from + 8u));
    g.stu64(seg + 0xCu, g.ldu64(to));
    g.st32(seg + 0x14u, g.ld32(to + 8u));
    g.stu64(seg + 0x30u, g.ldu64(seg));
    g.st32(seg + 0x38u, g.ld32(seg + 8u));
    g.st32(tree + 0x30u, tag);

    // PS2RECOMP-QUIRK: float math (sub.s / mul.s / add.s / neg.s) and compares (c.lt.s) round and compare by host
    // IEEE rules here; the EE FPU chops and has no NaN / infinity / denormals.
    const float half = fbits(0x3F000000u);
    float dl[3], mid[3];
    for (uint32_t k = 0; k < 3; ++k)
    {
        dl[k] = sub_s(g.ldf(seg + 0xCu + k * 4u), g.ldf(seg + k * 4u));
        g.stf(seg + 0x20u + k * 4u, dl[k]);
    }
    for (uint32_t k = 0; k < 3; ++k)
    {
        mid[k] = add_s(g.ldf(seg + 0x30u + k * 4u), mul_s(dl[k], half));
        g.stf(seg + 0x30u + k * 4u, mid[k]);
    }
    setReg64(ctx, 9, from01); // t1: the first 8 bytes copied
    setReg(ctx, 4, seg + 0x20u);
    call(rdram, ctx, runtime, 0x24EAA0u, {}); // Vec3Length(delta)
    const float radius = mul_s(ctx->f[0], half);
    const uint32_t nodes = g.ld32(tree + 0x10u), planes = g.ld32(tree + 0xCu);
    setReg(ctx, 7, planes);
    setReg(ctx, 8, nodes);

    uint32_t idx = 0;
    for (;;)
    {
        const uint32_t node = nodes + idx * 8u;
        const uint32_t plane = planes + static_cast<uint32_t>(g.ld16(node)) * 16u;
        float dist = add_s(add_s(add_s(mul_s(g.ldf(plane), mid[0]), mul_s(g.ldf(plane + 4u), mid[1])),
                                 mul_s(g.ldf(plane + 8u), mid[2])),
                           g.ldf(plane + 0xCu));
        bool straddle;
        uint32_t leaf = 0, next = idx;
        if (lt_s(0.0f, dist))
        {
            straddle = !lt_s(radius, dist);
            if (!straddle)
                leaf = g.ld8(node + 2u), next = g.ld16(node + 4u);
        }
        else
        {
            dist = neg_s(dist);
            straddle = !lt_s(radius, dist);
            if (!straddle)
                leaf = g.ld8(node + 3u), next = g.ld16(node + 6u);
        }
        ctx->f[0] = dist;
        if (straddle)
        {
            call(rdram, ctx, runtime, 0x2182D8u, {tree, idx, seg});
            return retVoid(ctx);
        }
        if (next == 0)
            return ret(ctx, 0u);
        if (leaf != 0)
        {
            call(rdram, ctx, runtime, 0x217D70u, {tree, leaf, next, seg});
            return retVoid(ctx);
        }
        idx = next;
    }
}
