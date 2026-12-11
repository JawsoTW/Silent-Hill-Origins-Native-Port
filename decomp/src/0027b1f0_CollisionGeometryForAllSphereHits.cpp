// 0x27B1F0 CollisionGeometryForAllSphereHits(geometry, sphere, context, callback, data): the sphere {centre +0,
// radius +0xC} against a geometry's triangles through its collision tree (the collision data at the plugin offset
// gp-0x782C, laid out as for 0x27AB90). Returns 0 at once when the sphere misses the data's box (squared distance from
// the centre to the box over radius squared). Two boxes go on the stack: the sphere's box (+0: centre + radius, +0xC:
// centre - radius) and one grown by the constant at gp-0x7FC4 (+0x20 / +0x2C); copies of both (+0x44 / +0x5C) are what
// the tree walk reads, through pointers kept at +0x248..+0x254. The walk is the one of 0x27AB90: a stack of {branch,
// clip flags} entries (+0x7C, current entry at +0x184, bottom at +0x258), the flags from the grown box against the data
// box, an entry without flags taking its subtree's whole triangle range. A leaf triangle (vertices of the first morph
// target, 12 bytes) is tested with 0x290FA8(sphere, v0, v1, v2, record, &distance) unless the flags are 0, when the
// record gets the unit normal and the distance is the centre's height above the triangle's plane. A hit fills the
// record (+0x1A0: v0 +0xC, triangle index +0x18, vertex pointers +0x1C..+0x24) and calls callback(context, record,
// data) with f12 = distance / radius; a callback returning 0 stops. Returns 0.
// Without collision data: every triangle (geometry[0x10] of them) through 0x290FA8 and the callback the same way (the
// record at +0x200, the distance at +0x234); returns the triangle pointer geometry[0x2C] when there are none.
// PS2RECOMP-QUIRK: c.lt.s / c.le.s on the boxes and planes, sub.s / mul.s / add.s / sqrt.s / div.s as in the game
// (f0-f7, f12, f20-f22).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x27B1F0, CollisionGeometryForAllSphereHits, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x340);
    const uint32_t geometry = arg(ctx, 0), sphere = arg(ctx, 1);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    auto copy12 = [&](uint32_t to, uint32_t from) { // ldl / ldr + lw
        for (uint32_t b = 0; b < 0xCu; ++b)
            g.st8(to + b, g.ld8(from + b));
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x290, 30}, {0x2A0, 23}, {0x310, 16}, {0x300, 17},
                                                             {0x2F0, 18}, {0x2E0, 19}, {0x2C0, 21}, {0x2B0, 22},
                                                             {0x2D0, 20}};
    const uint32_t contextAt = stackFrame.at(0x238), callbackAt = stackFrame.at(0x23C), dataAt = stackFrame.at(0x240);
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x280, 31, false);
    stf(stackFrame.at(0x330), ctx->f[22]);
    stf(stackFrame.at(0x328), ctx->f[21]);
    stf(stackFrame.at(0x320), ctx->f[20]);
    g.st32(contextAt, arg(ctx, 2));
    g.st32(callbackAt, arg(ctx, 3));
    g.st32(dataAt, arg(ctx, 4));
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x280, 31, false);
        ctx->f[22] = ldf(stackFrame.at(0x330));
        ctx->f[21] = ldf(stackFrame.at(0x328));
        ctx->f[20] = ldf(stackFrame.at(0x320));
        return ret(ctx, value);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &f7 = ctx->f[7];
    setReg(ctx, 30, geometry);
    setReg(ctx, 23, sphere);

    const uint32_t data = g.ld32(geometry + g.ld32(reg(ctx, 28) - 0x782Cu));
    setReg(ctx, 20, data);
    if (data == 0)
    {
        // no collision data: every triangle
        setReg(ctx, 20, 0);
        f1 = ldf(sphere + 0xCu);
        const uint32_t vertices = g.ld32(g.ld32(geometry + 0x5Cu) + 0x14u);
        setReg(ctx, 21, vertices);
        ctx->f[20] = div_s(f0 = 1.0f, f1);
        const uint32_t triangles = g.ld32(geometry + 0x2Cu);
        if (static_cast<int32_t>(g.ld32(geometry + 0x10u)) <= 0)
            return finish(triangles);
        const uint32_t record = stackFrame.at(0x200), distanceAt = stackFrame.at(0x234);
        setReg(ctx, 22, 0xC);
        uint32_t triangle = triangles;
        for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(geometry + 0x10u));
             ++i, triangle += 8u)
        {
            setReg(ctx, 20, i);
            setReg(ctx, 17, triangle);
            const uint32_t p0 = g.ld16(triangle) * 0xCu + vertices, p1 = g.ld16(triangle + 2u) * 0xCu + vertices;
            const uint32_t p2 = g.ld16(triangle + 4u) * 0xCu + vertices;
            setReg(ctx, 16, p0);
            setReg(ctx, 19, p1);
            setReg(ctx, 18, p2);
            const uint32_t hit = call(rdram, ctx, runtime, 0x290FA8u, {sphere, p0, p1, p2, record, distanceAt});
            f0 = ldf(distanceAt);
            if (hit == 0)
                continue;
            f0 = mul_s(f0, ctx->f[20]);
            stf(distanceAt, f0);
            copy12(record + 0xCu, p0);
            ctx->f[12] = ldf(distanceAt);
            g.st32(record + 0x1Cu, p0);
            g.st32(record + 0x20u, p1);
            g.st32(record + 0x24u, p2);
            g.st32(record + 0x18u, i);
            if (call(rdram, ctx, runtime, g.ld32(callbackAt), {g.ld32(contextAt), record, g.ld32(dataAt),
                                                                 g.ld32(p0 + 8u)}) == 0)
                return finish(0);
        }
        return finish(0);
    }

    // does the sphere touch the data's box?
    auto gap = [&](uint32_t k) { // the centre's distance outside the box on axis k (f0)
        f1 = ldf(sphere + 4u * k);
        f2 = ldf(data + 0x10u + 4u * k);
        if (lt_s(f1, f2))
            return f0 = sub_s(f2, f1);
        f2 = ldf(data + 4u + 4u * k);
        f0 = 0.0f;
        if (lt_s(f2, f1))
            f0 = sub_s(f1, f2);
        return f0;
    };
    gap(0);
    f3 = mul_s(f0, f0);
    gap(1);
    f0 = mul_s(f0, f0);
    f3 = add_s(f3, f0);
    gap(2);
    f0 = mul_s(f0, f0);
    f7 = ldf(sphere + 0xCu);
    f1 = mul_s(f7, f7);
    f0 = add_s(f3, f0);
    if (!le_s(f0, f1))
        return finish(0);

    ctx->f[22] = div_s(f0 = 1.0f, f7);
    f6 = mul_s(f7, ldf(reg(ctx, 28) - 0x7FC4u));
    // the sphere's box (+0 high corner, +0xC low corner) and the grown one at +0x20
    auto box = [&](uint32_t at, float r) {
        copy12(at, sphere);
        copy12(at + 0xCu, at);
        for (uint32_t k = 0; k < 3u; ++k)
        {
            stf(at + 0xCu + 4u * k, sub_s(ldf(at + 0xCu + 4u * k), r));
            stf(at + 4u * k, add_s(ldf(at + 4u * k), r));
        }
        f0 = ldf(at + 8u);
    };
    box(stackFrame.at(0), f7);
    box(stackFrame.at(0x20), f6);
    const uint32_t vertices = g.ld32(g.ld32(geometry + 0x5Cu) + 0x14u);
    const uint32_t trianglesAt = stackFrame.at(0x244);
    g.st32(trianglesAt, g.ld32(geometry + 0x2Cu));
    setReg(ctx, 30, g.ld32(geometry + 0x2Cu));
    setReg(ctx, 11, vertices); // t3

    const uint32_t topAt = stackFrame.at(0x184), bottomAt = stackFrame.at(0x258), rangeAt = stackFrame.at(0x190);
    const uint32_t bottom = stackFrame.at(0x7C), root = stackFrame.at(0x74);
    // is the sphere's box inside the data's box (the loads run one ahead, as in the game)?
    bool inside = true;
    f0 = ldf(stackFrame.at(0));
    for (uint32_t k = 0; k < 3u && inside; ++k)
    {
        inside = le_s(ldf(data + 0x10u + 4u * k), f0);
        f0 = ldf(stackFrame.at(4u + 4u * k));
    }
    for (uint32_t k = 0; k < 3u && inside; ++k)
    {
        inside = le_s(f0, ldf(data + 4u + 4u * k));
        if (k < 2u)
            f0 = ldf(stackFrame.at(0x10u + 4u * k));
    }
    if (inside)
    {
        g.st16(root + 2u, 0);
        g.st8(root + 1u, 0xFF);
        g.st32(stackFrame.at(0x40), data);
        if (g.ld16(data + 0x1Eu) == 0)
            g.st8(root + 1u, g.ld8(data + 0x1Cu));
        for (uint32_t b = 0; b < 0x18u; ++b)
        {
            g.st8(stackFrame.at(0x44) + b, g.ld8(stackFrame.at(0) + b));
            g.st8(stackFrame.at(0x5C) + b, g.ld8(stackFrame.at(0x20) + b));
        }
        g.st32(bottom, root);
        // the data box faces the grown box crosses
        uint32_t flags = 0;
        f0 = ldf(stackFrame.at(0x2C));
        if (lt_s(ldf(data + 0x10u), f0))
            flags = 1;
        f0 = ldf(stackFrame.at(0x30));
        if (lt_s(ldf(data + 0x14u), f0))
            flags |= 4;
        f0 = ldf(stackFrame.at(0x34));
        if (lt_s(ldf(data + 0x18u), f0))
            flags |= 0x10;
        f0 = ldf(stackFrame.at(0x20));
        if (lt_s(f0, ldf(data + 4u)))
            flags |= 2;
        f0 = ldf(stackFrame.at(0x24));
        if (lt_s(f0, ldf(data + 8u)))
            flags |= 8;
        f0 = ldf(stackFrame.at(0x28));
        if (lt_s(f0, ldf(data + 0xCu)))
            flags |= 0x20;
        f1 = ldf(data + 0xCu);
        g.st32(bottom + 4u, flags);
        g.st32(topAt, bottom + 8u);
        g.st32(bottomAt, bottom);
    }
    else
    {
        g.st32(topAt, bottom);
        g.st32(bottomAt, bottom);
    }
    setReg(ctx, 8, stackFrame.at(0x44)); // t0
    if (!(g.ld32(bottomAt) < g.ld32(topAt)))
        return finish(0);

    const uint32_t lowStartAt = stackFrame.at(0x248), lowEndAt = stackFrame.at(0x24C);
    const uint32_t grownStartAt = stackFrame.at(0x250), grownEndAt = stackFrame.at(0x254);
    g.st32(lowStartAt, stackFrame.at(0x44));
    setReg(ctx, 30, 0xFF);
    g.st32(lowEndAt, stackFrame.at(0x50));
    g.st32(grownStartAt, stackFrame.at(0x5C));
    g.st32(grownEndAt, stackFrame.at(0x68));
    const uint32_t record = stackFrame.at(0x1A0), edge1 = stackFrame.at(0x1E0), edge2 = stackFrame.at(0x1F0);
    const uint32_t centreToV0 = stackFrame.at(0x1D0), distanceAt = stackFrame.at(0x230);
    do
    {
        uint32_t entry = g.ld32(topAt) - 8u; // pop
        g.st32(topAt, entry);
        uint32_t branch = g.ld32(entry);
        while (g.ld8(branch + 1u) == 0xFFu)
        {
            entry = g.ld32(topAt);
            const uint32_t nodes = g.ld32(g.ld32(stackFrame.at(0x40)) + 0x20u);
            if (g.ld32(entry + 4u) == 0)
            {
                // no faces to clip: the subtree's whole triangle range, from its leftmost to its rightmost leaf
                setReg(ctx, 8, g.ld32(stackFrame.at(0x40)));
                const uint32_t node = nodes + 16u * g.ld16(branch + 2u);
                uint32_t left = node;
                while (g.ld8(left + 1u) == 0xFFu)
                    left = nodes + 16u * g.ld16(left + 2u);
                const uint32_t first = g.ld16(left + 2u);
                uint32_t right = node + 8u;
                while (g.ld8(right + 1u) == 0xFFu)
                    right = nodes + 16u * g.ld16(right + 2u) + 8u;
                g.st16(rangeAt, first);
                g.st16(rangeAt + 2u, g.ld16(right + 2u) + g.ld8(right + 1u) - first);
                setReg(ctx, 22, 0);
                goto leaf;
            }
            {
                const uint32_t node = nodes + 16u * g.ld16(branch + 2u);
                const uint32_t axis = g.ld8(node) & 0xCu;
                f1 = ldf(g.ld32(lowStartAt) + axis);
                f0 = ldf(node + 0xCu);
                setReg(ctx, 8, g.ld32(lowEndAt));
                if (lt_s(f1, f0))
                {
                    g.st32(entry, node); // the first branch only
                }
                else
                {
                    f1 = ldf(node + 4u);
                    g.st32(entry, node + 8u);
                    f0 = ldf(g.ld32(lowEndAt) + axis);
                    if (le_s(f0, f1))
                    {
                        // both: the first branch pushed on top
                        const uint32_t pushed = entry + 8u;
                        g.st32(pushed, node);
                        f0 = ldf(g.ld32(grownStartAt) + axis);
                        const uint32_t oldFlags = g.ld32(entry + 4u);
                        g.st32(topAt, pushed);
                        g.st32(pushed + 4u, oldFlags);
                        if (le_s(f1, f0))
                            g.st32(pushed + 4u, oldFlags & ~(2u << (axis >> 1)));
                        setReg(ctx, 8, g.ld32(grownEndAt));
                        f1 = ldf(node + 0xCu);
                        f0 = ldf(g.ld32(grownEndAt) + axis);
                        if (le_s(f0, f1))
                            g.st32(entry + 4u, g.ld32(entry + 4u) & ~(1u << (axis >> 1)));
                    }
                }
            }
            branch = g.ld32(g.ld32(topAt));
        }
        setReg(ctx, 22, g.ld32(g.ld32(topAt) + 4u));
        g.st16(rangeAt, g.ld16(branch + 2u));
        g.st16(rangeAt + 2u, g.ld8(branch + 1u));
    leaf:
        uint32_t index = g.ld16(rangeAt);
        auto inRange = [&]() {
            return static_cast<int32_t>(index) < static_cast<int32_t>(g.ld16(rangeAt) + g.ld16(rangeAt + 2u));
        };
        if (inRange())
        {
            ctx->f[21] = 0.0f;
            setReg(ctx, 10, 0xC); // t2: the vertex size
            ctx->f[20] = 1.0f;
        }
        for (; inRange(); index = (index + 1u) & 0xFFFFu)
        {
            setReg(ctx, 19, index);
            const uint32_t remap = g.ld32(data + 0x24u);
            const uint32_t triangleIndex = remap != 0 ? g.ld16(remap + index * 2u) : index;
            setReg(ctx, 21, triangleIndex);
            const uint32_t triangle = g.ld32(trianglesAt) + triangleIndex * 8u;
            const uint32_t p2 = g.ld16(triangle + 4u) * 0xCu + vertices, p0 = g.ld16(triangle) * 0xCu + vertices;
            const uint32_t p1 = g.ld16(triangle + 2u) * 0xCu + vertices;
            setReg(ctx, 18, p2);
            setReg(ctx, 16, p0);
            setReg(ctx, 17, p1);
            if (reg(ctx, 22) != 0)
            {
                saveRegister(0x260, 10, true);
                saveRegister(0x270, 11, true);
                const uint32_t hit = call(rdram, ctx, runtime, 0x290FA8u, {sphere, p0, p1, p2, record, distanceAt});
                loadRegister(0x260, 10, true);
                loadRegister(0x270, 11, true);
                if (hit == 0)
                    continue;
            }
            else
            {
                // no test: the plane's unit normal, and the centre's height above it
                f7 = sub_s(ldf(p1), f0 = ldf(p0));
                stf(edge1, f7);
                f6 = sub_s(ldf(p1 + 4u), f0 = ldf(p0 + 4u));
                stf(edge1 + 4u, f6);
                f5 = sub_s(ldf(p1 + 8u), f0 = ldf(p0 + 8u));
                stf(edge1 + 8u, f5);
                f2 = sub_s(ldf(p2), f0 = ldf(p0));
                stf(edge2, f2);
                f4 = sub_s(ldf(p2 + 4u), f0 = ldf(p0 + 4u));
                stf(edge2 + 4u, f4);
                f1 = sub_s(ldf(p2 + 8u), f0 = ldf(p0 + 8u));
                stf(edge2 + 8u, f1);
                f0 = mul_s(f6, f1);
                f6 = mul_s(f6, f2);
                f3 = mul_s(f7, f4);
                f2 = mul_s(f5, f2);
                f7 = mul_s(f7, f1);
                f5 = mul_s(f5, f4);
                f3 = sub_s(f3, f6);
                f2 = sub_s(f2, f7);
                f0 = sub_s(f0, f5);
                stf(record + 8u, f3);
                stf(record + 4u, f2);
                stf(record, f0);
                f0 = mul_s(f0, f0);
                f2 = mul_s(f2, f2);
                f3 = mul_s(f3, f3);
                f0 = add_s(add_s(f0, f2), f3);
                f0 = sqrt_s(f0);
                if (lt_s(ctx->f[21], f0))
                    f0 = div_s(ctx->f[20], f0);
                f4 = mul_s(ldf(record), f0);
                f5 = mul_s(ldf(record + 4u), f0);
                f6 = mul_s(ldf(record + 8u), f0);
                stf(record, f4);
                stf(record + 4u, f5);
                stf(record + 8u, f6);
                f1 = sub_s(ldf(sphere), f0 = ldf(p0));
                stf(centreToV0, f1);
                f3 = sub_s(ldf(sphere + 4u), f0 = ldf(p0 + 4u));
                stf(centreToV0 + 4u, f3);
                f2 = sub_s(ldf(sphere + 8u), f0 = ldf(p0 + 8u));
                stf(centreToV0 + 8u, f2);
                f1 = mul_s(f1, f4);
                f3 = mul_s(f3, f5);
                f2 = mul_s(f2, f6);
                f1 = add_s(add_s(f1, f3), f2);
                stf(distanceAt, f1);
            }
            f0 = mul_s(ldf(distanceAt), ctx->f[22]);
            stf(distanceAt, f0);
            copy12(record + 0xCu, p0);
            ctx->f[12] = ldf(distanceAt);
            saveRegister(0x260, 10, true);
            saveRegister(0x270, 11, true);
            g.st32(record + 0x18u, triangleIndex);
            g.st32(record + 0x1Cu, p0);
            g.st32(record + 0x20u, p1);
            g.st32(record + 0x24u, p2);
            const uint32_t keep = call(rdram, ctx, runtime, g.ld32(callbackAt),
                                       {g.ld32(contextAt), record, g.ld32(dataAt), g.ld32(p0 + 8u)});
            loadRegister(0x260, 10, true);
            loadRegister(0x270, 11, true);
            if (keep == 0)
                return finish(0);
        }
    } while (g.ld32(bottomAt) < g.ld32(topAt));
    return finish(0);
}
