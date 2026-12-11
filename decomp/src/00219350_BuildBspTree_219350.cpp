// 0x219350 BuildBspTree(builder, polygons, depth): recursive BSP build. Lists of fewer than 15 polygons, or depth
// 20 and over, become a leaf (0x219720). Otherwise the bounding box of all vertices (0x21AEC8 copies vertex n)
// gives the split: the axis of the largest extent, through the box centre. A node from the builder's allocator
// (the function at 0x730FC8 + 0x118, kind 5) gets the plane (0x21AB68 finds or adds it), the polygons are split
// by side (0x21A758) and the old list freed (0x21AF40); the builder's node count goes up and both halves are built
// one level deeper. Returns the node (or the leaf).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x219350, BuildBspTree, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t builder64 = reg64(ctx, 4), polygons64 = reg64(ctx, 5);
    const uint32_t builder = static_cast<uint32_t>(builder64), polygons = static_cast<uint32_t>(polygons64);
    const int32_t depth = static_cast<int32_t>(arg(ctx, 2));
    const uint64_t depth64 = reg64(ctx, 6);
    const Frame frame(ctx, 0x100);
    const int saves[9][2] = {{20, 0xB0}, {21, 0xA0}, {16, 0xF0}, {17, 0xE0}, {18, 0xD0},
                             {19, 0xC0}, {22, 0x90}, {23, 0x80}, {30, 0x70}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x60), reg64(ctx, 31));

    const auto countList = [&](uint64_t list) {
        setReg64(ctx, 4, list);
        call(rdram, ctx, runtime, 0x21B1B0u, {});
        return static_cast<int32_t>(reg64(ctx, 2));
    };
    if (countList(polygons64) < 15 || depth >= 20)
    {
        setReg64(ctx, 4, builder64);
        setReg64(ctx, 5, polygons64);
        setReg64(ctx, 6, depth64);
        call(rdram, ctx, runtime, 0x219720u, {}); // leaf
        return retVoid(ctx);
    }

    const uint32_t boxMin = frame.at(0), boxMax = frame.at(0x10), v = frame.at(0x20), centre = frame.at(0x30);
    const uint32_t normal = frame.at(0x40), front = frame.at(0x50), back = frame.at(0x54);
    g.st32(frame.at(0x58), front);
    const auto copy12 = [&](uint32_t to, uint32_t from) {
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8u, g.ld32(from + 8u));
    };

    // PS2RECOMP-QUIRK: float math and compares (c.lt.s / sub.s / mul.s / add.s / neg.s) round to nearest IEEE
    // here; the EE FPU chops and has no NaN / Inf / denormals
    // bounding box of every vertex
    int32_t seen = 0;
    for (uint32_t poly = g.ld32(polygons); poly != 0; poly = g.ld32(poly + 0xCu))
    {
        const int32_t count = static_cast<int32_t>(g.ld32(poly + 8u));
        for (int32_t i = 0; i < count; ++i, ++seen)
        {
            setReg(ctx, 4, v);
            setReg(ctx, 5, poly);
            setReg(ctx, 6, static_cast<uint32_t>(i));
            call(rdram, ctx, runtime, 0x21AEC8u, {}); // CopyNth12Bytes(v, poly, i)
            if (seen == 0)
            {
                copy12(boxMax, v);
                copy12(boxMin, boxMax);
            }
            for (uint32_t k = 0; k < 12u; k += 4u)
                if (lt_s(g.ldf(v + k), g.ldf(boxMin + k)))
                    g.stf(boxMin + k, g.ldf(v + k));
            for (uint32_t k = 0; k < 12u; k += 4u)
                if (lt_s(g.ldf(boxMax + k), g.ldf(v + k)))
                    g.stf(boxMax + k, g.ldf(v + k));
        }
    }

    // split across the largest extent, through the centre
    const float ex = sub_s(g.ldf(boxMax), g.ldf(boxMin));
    const float ey = sub_s(g.ldf(boxMax + 4u), g.ldf(boxMin + 4u));
    const float ez = sub_s(g.ldf(boxMax + 8u), g.ldf(boxMin + 8u));
    g.stf(v, ex);
    g.stf(v + 4u, ey);
    g.stf(v + 8u, ez);
    const int axis = lt_s(ey, ex) ? (lt_s(ez, ex) ? 0 : 2) : (lt_s(ez, ey) ? 1 : 2);
    g.stf(normal + 0u, axis == 0 ? 1.0f : 0.0f);
    g.stf(normal + 4u, axis == 1 ? 1.0f : 0.0f);
    g.stf(normal + 8u, axis == 2 ? 1.0f : 0.0f);
    copy12(centre, boxMin);
    const float half = 0.5f;
    for (uint32_t k = 0; k < 12u; k += 4u)
        g.stf(centre + k, add_s(g.ldf(centre + k), mul_s(g.ldf(v + k), half)));

    const uint32_t allocator = 0x730FC8u;
    setReg(ctx, 4, g.ld32(builder + 0x28u));
    setReg(ctx, 5, 5u);
    call(rdram, ctx, runtime, g.ld32(allocator + 0x118u), {}); // new node
    const uint64_t node64 = reg64(ctx, 2);
    const uint32_t node = static_cast<uint32_t>(node64);
    g.st32(node, 0u);
    float d = add_s(add_s(mul_s(g.ldf(normal), g.ldf(centre)), mul_s(g.ldf(normal + 4u), g.ldf(centre + 4u))),
                    mul_s(g.ldf(normal + 8u), g.ldf(centre + 8u)));
    ctx->f[12] = neg_s(d);
    setReg(ctx, 4, g.ld32(builder));
    setReg(ctx, 5, normal);
    call(rdram, ctx, runtime, 0x21AB68u, {}); // FindOrAddPoint(planes, normal, -d)
    g.st32(node + 4u, static_cast<uint32_t>(reg64(ctx, 2)));
    countList(polygons64);
    setReg64(ctx, 4, polygons64);
    setReg(ctx, 5, g.ld32(node + 4u));
    setReg(ctx, 6, g.ld32(frame.at(0x58)));
    setReg(ctx, 7, back);
    setReg(ctx, 8, 0u);
    call(rdram, ctx, runtime, 0x21A758u, {}); // PartitionPolygons(polygons, plane, &front, &back, 0)
    countList(sext(g.ld32(front)));
    countList(sext(g.ld32(back)));
    if (polygons64 != 0)
    {
        setReg64(ctx, 4, polygons64);
        setReg(ctx, 5, 3u);
        call(rdram, ctx, runtime, 0x21AF40u, {}); // free the list
    }
    g.st32(builder + 0xCu, g.ld32(builder + 0xCu) + 1u);
    setReg64(ctx, 4, builder64);
    setReg(ctx, 5, g.ld32(front));
    setReg(ctx, 6, static_cast<uint32_t>(depth + 1));
    call(rdram, ctx, runtime, 0x219350u, {});
    g.st32(node + 8u, static_cast<uint32_t>(reg64(ctx, 2)));
    setReg64(ctx, 4, builder64);
    setReg(ctx, 6, static_cast<uint32_t>(depth + 1));
    setReg(ctx, 5, g.ld32(back));
    call(rdram, ctx, runtime, 0x219350u, {});
    g.st32(node + 0xCu, static_cast<uint32_t>(reg64(ctx, 2)));
    setReg64(ctx, 2, node64);
    retVoid(ctx);
}
