// 0x278F88 CollisionWorldForAllSphereHits(world, sphere, context, callback, data): the sphere {centre +0, radius
// +0xC} against every world sector it reaches. Two boxes go on the stack as in 0x27B1F0: the sphere's (+0: centre +
// radius, +0xC: centre - radius) and one grown by the constant at gp-0x7FDC (+0x20 / +0x2C); a copy of the first
// (+0x40) is what the world's plane tree is walked with (as in 0x2787D0: node pointer stack at +0x58, current at
// +0x15C). A sector whose collision data (plugin offset gp-0x7828) the sphere touches has its collision tree walked
// as in 0x27B1F0 (copies of both boxes at +0x164 / +0x17C, entries at +0x19C, current at +0x2A4, box pointers at
// +0x340..+0x34C); a leaf triangle (sector[4] triangles, sector[8] vertices, through the remap) is tested with
// 0x290FA8(sphere, v0, v1, v2, record, &distance) unless the flags are 0, when the record gets the unit normal and the
// distance is the centre's height above the plane. A hit fills the record (+0x2C0: v0 +0xC, triangle index +0x18,
// vertex pointers +0x1C..+0x24) and calls callback(context, sector, record, data) with f12 = distance / radius; a
// callback returning 0 stops. Returns 0.
// PS2RECOMP-QUIRK: c.lt.s / c.le.s on the planes and boxes, sub.s / mul.s / add.s / sqrt.s / div.s as in the game
// (f0-f7, f12, f20-f22).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x278F88, CollisionWorldForAllSphereHits, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x450);
    const uint32_t world = arg(ctx, 0), sphere = arg(ctx, 1);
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
    auto copyBytes = [&](uint32_t to, uint32_t from, uint32_t size) { // ldl / ldr / sdl / sdr
        for (uint32_t b = 0; b < size; ++b)
            g.st8(to + b, g.ld8(from + b));
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x3B0, 23}, {0x420, 16}, {0x410, 17}, {0x400, 18},
                                                             {0x3F0, 19}, {0x3E0, 20}, {0x3D0, 21}, {0x3C0, 22},
                                                             {0x3A0, 30}};
    auto saveTemporaries = [&]() { // t2-t5 at +0x350..+0x380 around calls
        for (int i = 0; i < 4; ++i)
            saveRegister(0x350u + 0x10u * i, 10 + i, true);
    };
    auto loadTemporaries = [&]() {
        for (int i = 0; i < 4; ++i)
            loadRegister(0x350u + 0x10u * i, 10 + i, true);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &f7 = ctx->f[7];
    f0 = 1.0f;
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x390, 31, false);
    stf(stackFrame.at(0x440), ctx->f[22]);
    stf(stackFrame.at(0x438), ctx->f[21]);
    stf(stackFrame.at(0x430), ctx->f[20]);
    auto finish = [&]() {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x390, 31, false);
        ctx->f[22] = ldf(stackFrame.at(0x440));
        ctx->f[21] = ldf(stackFrame.at(0x438));
        ctx->f[20] = ldf(stackFrame.at(0x430));
        return ret(ctx, 0);
    };
    setReg(ctx, 23, sphere);
    const uint32_t contextAt = stackFrame.at(0x324), callbackAt = stackFrame.at(0x328), dataAt = stackFrame.at(0x32C);
    f7 = ldf(reg(ctx, 28) - 0x7FDCu);
    f4 = ldf(sphere + 0xCu);
    g.st32(contextAt, arg(ctx, 2));
    ctx->f[22] = div_s(f0, f4);
    g.st32(callbackAt, arg(ctx, 3));
    f7 = mul_s(f4, f7);
    g.st32(dataAt, arg(ctx, 4));

    // the sphere's box (+0 high corner, +0xC low corner) and the grown one at +0x20
    auto box = [&](uint32_t at, float r) {
        copyBytes(at, sphere, 0xCu);
        copyBytes(at + 0xCu, at, 0xCu);
        for (uint32_t k = 0; k < 3u; ++k)
        {
            stf(at + 0xCu + 4u * k, sub_s(ldf(at + 0xCu + 4u * k), r));
            stf(at + 4u * k, add_s(ldf(at + 4u * k), r));
        }
        f0 = ldf(at + 8u);
    };
    box(stackFrame.at(0), f4);
    box(stackFrame.at(0x20), f7);
    const uint32_t walkBox = stackFrame.at(0x40);
    copyBytes(walkBox, stackFrame.at(0), 0x18u);

    // the plane tree: a stack of node pointers from +0x58
    const uint32_t planes = stackFrame.at(0x58), planeTopAt = stackFrame.at(0x15C);
    g.st32(planeTopAt, stackFrame.at(0x5C));
    g.st32(planes, g.ld32(world + 0x1Cu));
    const uint32_t rootPointerAt = stackFrame.at(0x334), firstEntryAt = stackFrame.at(0x338);
    const uint32_t bottomPointerAt = stackFrame.at(0x33C);
    g.st32(rootPointerAt, stackFrame.at(0x194));
    g.st32(firstEntryAt, stackFrame.at(0x1A4));
    g.st32(bottomPointerAt, stackFrame.at(0x19C));
    const uint32_t root = stackFrame.at(0x194), bottom = stackFrame.at(0x19C), topAt = stackFrame.at(0x2A4);
    const uint32_t trianglesAt = stackFrame.at(0x330), rangeAt = stackFrame.at(0x2B0);
    const uint32_t record = stackFrame.at(0x2C0), edge1 = stackFrame.at(0x300), edge2 = stackFrame.at(0x310);
    const uint32_t centreToV0 = stackFrame.at(0x2F0), distanceAt = stackFrame.at(0x320);
    const uint32_t lowStartAt = stackFrame.at(0x340), lowEndAt = stackFrame.at(0x344);
    const uint32_t grownStartAt = stackFrame.at(0x348), grownEndAt = stackFrame.at(0x34C);
    do
    {
        const uint32_t current = g.ld32(planeTopAt) - 4u; // pop
        g.st32(planeTopAt, current);
        while (static_cast<int32_t>(g.ld32(g.ld32(g.ld32(planeTopAt)))) >= 0)
        {
            const uint32_t at = g.ld32(planeTopAt), plane = g.ld32(at);
            const uint32_t axis = g.ld32(plane);
            f1 = ldf(plane + 0x14u);
            f0 = ldf(walkBox + axis);
            if (lt_s(f0, f1))
            {
                g.st32(at, g.ld32(plane + 8u)); // left only
                continue;
            }
            f1 = ldf(plane + 0x10u);
            f0 = ldf(walkBox + 0xCu + axis);
            g.st32(at, g.ld32(plane + 0xCu)); // right
            if (le_s(f0, f1))
            {
                g.st32(planeTopAt, at + 4u); // and left on top
                g.st32(at + 4u, g.ld32(plane + 8u));
            }
        }

        // a sector
        const uint32_t sector = g.ld32(g.ld32(planeTopAt));
        setReg(ctx, 13, sector); // t5
        const uint32_t data = g.ld32(sector + g.ld32(reg(ctx, 28) - 0x7828u));
        setReg(ctx, 19, data);
        if (data == 0)
            continue;
        // does the sphere touch the data's box (f6 / f5 / f3 keep its low corner)?
        auto gap = [&](uint32_t k, float &lowCorner) { // the centre's distance outside the box on axis k (f1)
            f0 = ldf(data + 0x10u + 4u * k);
            f2 = ldf(sphere + 4u * k);
            lowCorner = f0;
            if (lt_s(f2, f0))
                return f1 = sub_s(lowCorner, f2);
            f0 = ldf(data + 4u + 4u * k);
            f1 = 0.0f;
            if (lt_s(f0, f2))
                f1 = sub_s(f2, f0);
            return f1;
        };
        gap(0, f6);
        f4 = mul_s(f1, f1);
        gap(1, f5);
        f1 = mul_s(f1, f1);
        f4 = add_s(f4, f1);
        gap(2, f3);
        f1 = mul_s(f1, f1);
        f0 = ldf(sphere + 0xCu);
        f0 = mul_s(f0, f0);
        f1 = add_s(f4, f1);
        if (!le_s(f1, f0))
            continue;
        g.st32(trianglesAt, g.ld32(sector + 4u));
        const uint32_t vertices = g.ld32(sector + 8u);
        setReg(ctx, 12, vertices); // t4

        // is the sphere's box inside the data's box?
        f0 = ldf(stackFrame.at(0));
        bool inside = le_s(f6, f0);
        if (inside)
        {
            f0 = ldf(stackFrame.at(4));
            inside = le_s(f5, f0);
            f0 = ldf(stackFrame.at(8));
        }
        if (inside)
        {
            inside = le_s(f3, f0);
            f0 = ldf(stackFrame.at(0xC));
        }
        for (uint32_t k = 0; k < 3u && inside; ++k)
        {
            f1 = ldf(data + 4u + 4u * k);
            inside = le_s(f0, f1);
            if (k < 2u)
                f0 = ldf(stackFrame.at(0x10u + 4u * k));
        }
        setReg(ctx, 11, bottom); // t3
        if (inside)
        {
            g.st16(root + 2u, 0);
            g.st8(root + 1u, 0xFF);
            g.st32(stackFrame.at(0x160), data);
            if (g.ld16(data + 0x1Eu) == 0)
                g.st8(root + 1u, g.ld8(data + 0x1Cu));
            copyBytes(stackFrame.at(0x164), stackFrame.at(0), 0x18u);
            setReg64(ctx, 9, g.ld64(stackFrame.at(0x10))); // t1: the copy's last doubleword
            copyBytes(stackFrame.at(0x17C), stackFrame.at(0x20), 0x18u);
            // the data box faces the grown box crosses
            uint32_t flags = 0;
            f0 = ldf(stackFrame.at(0x2C));
            g.st32(bottom, g.ld32(rootPointerAt));
            f1 = ldf(data + 0x10u);
            if (lt_s(f1, f0))
                flags = 1;
            f1 = ldf(data + 0x14u);
            f0 = ldf(stackFrame.at(0x30));
            if (lt_s(f1, f0))
                flags |= 4;
            f1 = ldf(data + 0x18u);
            f0 = ldf(stackFrame.at(0x34));
            if (lt_s(f1, f0))
                flags |= 0x10;
            f1 = ldf(data + 4u);
            f0 = ldf(stackFrame.at(0x20));
            if (lt_s(f0, f1))
                flags |= 2;
            f1 = ldf(data + 8u);
            f0 = ldf(stackFrame.at(0x24));
            if (lt_s(f0, f1))
                flags |= 8;
            f1 = ldf(data + 0xCu);
            f0 = ldf(stackFrame.at(0x28));
            if (lt_s(f0, f1))
                flags |= 0x20;
            setReg(ctx, 8, g.ld32(firstEntryAt)); // t0
            g.st32(bottom + 4u, flags);
            g.st32(topAt, g.ld32(firstEntryAt));
        }
        else
        {
            setReg(ctx, 9, g.ld32(bottomPointerAt)); // t1
            g.st32(topAt, g.ld32(bottomPointerAt));
        }
        if (!(bottom < g.ld32(topAt)))
            continue;

        // the sector's collision tree
        g.st32(lowStartAt, stackFrame.at(0x164));
        setReg(ctx, 30, 0xFF);
        g.st32(lowEndAt, stackFrame.at(0x170));
        g.st32(grownStartAt, stackFrame.at(0x17C));
        g.st32(grownEndAt, stackFrame.at(0x188));
        do
        {
            uint32_t entry = g.ld32(topAt) - 8u; // pop
            g.st32(topAt, entry);
            uint32_t branch = g.ld32(entry);
            while (g.ld8(branch + 1u) == 0xFFu)
            {
                entry = g.ld32(topAt);
                const uint32_t nodes = g.ld32(g.ld32(stackFrame.at(0x160)) + 0x20u);
                if (g.ld32(entry + 4u) == 0)
                {
                    // no faces to clip: the subtree's whole triangle range, from its leftmost to its rightmost leaf
                    setReg(ctx, 8, g.ld32(stackFrame.at(0x160))); // t0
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
                    setReg(ctx, 8, g.ld32(lowStartAt)); // t0
                    f1 = ldf(g.ld32(lowStartAt) + axis);
                    f0 = ldf(node + 0xCu);
                    setReg(ctx, 9, g.ld32(lowEndAt)); // t1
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
                            setReg(ctx, 8, g.ld32(grownEndAt)); // t0
                            f1 = ldf(node + 0xCu);
                            f0 = ldf(g.ld32(grownEndAt) + axis);
                            if (le_s(f0, f1))
                            {
                                setReg(ctx, 9, 1); // t1
                                g.st32(entry + 4u, g.ld32(entry + 4u) & ~(1u << (axis >> 1)));
                            }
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
                setReg(ctx, 20, index);
                const uint32_t remap = g.ld32(data + 0x24u);
                const uint32_t triangleIndex = remap != 0 ? g.ld16(remap + index * 2u) : index;
                setReg(ctx, 21, triangleIndex);
                const uint32_t triangle = g.ld32(trianglesAt) + triangleIndex * 8u;
                const uint32_t p2 = g.ld16(triangle + 4u) * 0xCu + vertices;
                const uint32_t p0 = g.ld16(triangle) * 0xCu + vertices;
                const uint32_t p1 = g.ld16(triangle + 2u) * 0xCu + vertices;
                setReg(ctx, 18, p2);
                setReg(ctx, 16, p0);
                setReg(ctx, 17, p1);
                if (reg(ctx, 22) != 0)
                {
                    saveTemporaries();
                    const uint32_t hit = call(rdram, ctx, runtime, 0x290FA8u, {sphere, p0, p1, p2, record, distanceAt});
                    loadTemporaries();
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
                copyBytes(record + 0xCu, p0, 0xCu);
                setReg(ctx, 8, g.ld32(p0 + 8u)); // t0
                ctx->f[12] = ldf(distanceAt);
                saveTemporaries();
                g.st32(record + 0x18u, triangleIndex);
                g.st32(record + 0x1Cu, p0);
                g.st32(record + 0x20u, p1);
                g.st32(record + 0x24u, p2);
                const uint32_t keep = call(rdram, ctx, runtime, g.ld32(callbackAt),
                                           {g.ld32(contextAt), sector, record, g.ld32(dataAt)});
                loadTemporaries();
                if (keep == 0)
                    return finish();
            }
        } while (bottom < g.ld32(topAt));
    } while (planes < g.ld32(planeTopAt));
    return finish();
}
