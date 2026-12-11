// 0x2787D0 CollisionWorldForAllLineHits(world, line, callback, data): the line {start +0, end +0xC} against every
// world sector it reaches. The world's plane tree (world[0x1C]; a plane {axis offset +0 (negative for a sector),
// left +8, right +0xC, right value +0x10, left value +0x14}) is walked with a stack of node pointers (+0x18 on the
// stack, the current one's address at +0x11C) on a copy of the line (+0): left only when the start is below the left
// value, else right, and left as well when the end is not above the right value. A sector with collision data (at
// the plugin offset gp-0x7828) has its collision tree walked exactly as in 0x27AB90 (box test, clip flags, stack of
// {branch, flags} at +0x15C with the current entry at +0x264, pointers to the two line copies at +0x2E8..+0x2F4),
// its triangles (sector[4], vertices sector[8], through the remap) tested with 0x2917A8(line, v0, v1, v2) unless the
// flags are 0, and a hit fills a record (+0x280: unit normal, v0 +0xC, triangle index +0x18, vertex pointers
// +0x1C..+0x24) for callback(line, sector, record, data) with f12 = 0; a callback returning 0 stops. Returns 0.
// PS2RECOMP-QUIRK: c.lt.s / c.le.s on the planes and boxes, sub.s / mul.s / add.s / sqrt.s / div.s for the normal
// (f0-f7, f20 = 1, f21 = 0 as in the game).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x2787D0, CollisionWorldForAllLineHits, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x400);
    const uint32_t world = arg(ctx, 0), line = arg(ctx, 1);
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x380, 22}, {0x3E0, 16}, {0x3D0, 17}, {0x3C0, 18},
                                                             {0x3B0, 19}, {0x3A0, 20}, {0x390, 21}, {0x370, 23},
                                                             {0x360, 30}};
    constexpr int kTemporaries[] = {9, 10, 11, 12, 13}; // t1-t5, kept at +0x300..+0x340 around calls
    auto saveTemporaries = [&]() {
        for (int i = 0; i < 5; ++i)
            saveRegister(0x300u + 0x10u * i, kTemporaries[i], true);
    };
    auto loadTemporaries = [&]() {
        for (int i = 0; i < 5; ++i)
            loadRegister(0x300u + 0x10u * i, kTemporaries[i], true);
    };
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x350, 31, false);
    stf(stackFrame.at(0x3F8), ctx->f[21]);
    stf(stackFrame.at(0x3F0), ctx->f[20]);
    const uint32_t callbackAt = stackFrame.at(0x2D0), dataAt = stackFrame.at(0x2D4);
    g.st32(callbackAt, arg(ctx, 2));
    g.st32(dataAt, arg(ctx, 3));
    auto finish = [&]() {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x350, 31, false);
        ctx->f[21] = ldf(stackFrame.at(0x3F8));
        ctx->f[20] = ldf(stackFrame.at(0x3F0));
        return ret(ctx, 0);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &f7 = ctx->f[7];
    setReg(ctx, 22, line);
    setReg(ctx, 13, line); // t5
    const uint32_t lineCopy = stackFrame.at(0);
    copyBytes(lineCopy, line, 0x18u);

    // the plane tree: a stack of node pointers from +0x18
    const uint32_t planes = stackFrame.at(0x18), planeTopAt = stackFrame.at(0x11C);
    g.st32(planeTopAt, stackFrame.at(0x1C));
    g.st32(planes, g.ld32(world + 0x1Cu));
    const uint32_t rootPointerAt = stackFrame.at(0x2DC), firstEntryAt = stackFrame.at(0x2E0);
    const uint32_t bottomPointerAt = stackFrame.at(0x2E4);
    g.st32(rootPointerAt, stackFrame.at(0x154));
    g.st32(firstEntryAt, stackFrame.at(0x164));
    g.st32(bottomPointerAt, stackFrame.at(0x15C));
    const uint32_t root = stackFrame.at(0x154), bottom = stackFrame.at(0x15C), topAt = stackFrame.at(0x264);
    const uint32_t trianglesAt = stackFrame.at(0x2D8), rangeAt = stackFrame.at(0x270);
    const uint32_t record = stackFrame.at(0x280), edge1 = stackFrame.at(0x2B0), edge2 = stackFrame.at(0x2C0);
    const uint32_t startCopyAt = stackFrame.at(0x2E8), endCopyAt = stackFrame.at(0x2EC);
    const uint32_t start2CopyAt = stackFrame.at(0x2F0), end2CopyAt = stackFrame.at(0x2F4);
    do
    {
        const uint32_t current = g.ld32(planeTopAt) - 4u; // pop
        g.st32(planeTopAt, current);
        while (static_cast<int32_t>(g.ld32(g.ld32(g.ld32(planeTopAt)))) >= 0)
        {
            const uint32_t at = g.ld32(planeTopAt), plane = g.ld32(at);
            const uint32_t onAxis = lineCopy + g.ld32(plane);
            f1 = ldf(plane + 0x14u);
            f0 = ldf(onAxis);
            if (lt_s(f0, f1))
            {
                g.st32(at, g.ld32(plane + 8u)); // left only
                continue;
            }
            f0 = ldf(onAxis + 0xCu);
            f1 = ldf(plane + 0x10u);
            g.st32(at, g.ld32(plane + 0xCu)); // right
            if (le_s(f0, f1))
            {
                g.st32(planeTopAt, at + 4u); // and left on top
                g.st32(at + 4u, g.ld32(plane + 8u));
            }
        }

        // a sector
        const uint32_t sector = g.ld32(g.ld32(planeTopAt));
        setReg(ctx, 12, sector); // t4
        const uint32_t data = g.ld32(sector + g.ld32(reg(ctx, 28) - 0x7828u));
        setReg(ctx, 21, data);
        if (data == 0)
            continue;
        g.st32(trianglesAt, g.ld32(sector + 4u));
        const uint32_t vertices = g.ld32(sector + 8u);
        setReg(ctx, 11, vertices); // t3

        // is the line inside the box (start above +0x10, end below +4)?
        bool inside = true;
        for (uint32_t k = 0; k < 3u && inside; ++k)
        {
            f1 = ldf(data + 0x10u + 4u * k);
            f0 = ldf(line + 4u * k);
            inside = le_s(f1, f0);
        }
        for (uint32_t k = 0; k < 3u && inside; ++k)
        {
            f1 = ldf(data + 4u + 4u * k);
            f0 = ldf(line + 0xCu + 4u * k);
            inside = le_s(f0, f1);
        }
        setReg(ctx, 10, bottom); // t2
        if (inside)
        {
            g.st16(root + 2u, 0);
            g.st8(root + 1u, 0xFF);
            g.st32(stackFrame.at(0x120), data);
            if (g.ld16(data + 0x1Eu) == 0)
                g.st8(root + 1u, g.ld8(data + 0x1Cu));
            copyBytes(stackFrame.at(0x124), line, 0x18u);
            copyBytes(stackFrame.at(0x13C), line, 0x18u);
            // the faces the line crosses
            uint32_t flags = 1;
            f1 = ldf(line + 0xCu);
            f0 = ldf(data + 0x10u);
            g.st32(bottom, g.ld32(rootPointerAt));
            if (!lt_s(f0, f1))
                flags = 0;
            f1 = ldf(data + 0x14u);
            f0 = ldf(line + 0x10u);
            if (lt_s(f1, f0))
                flags |= 4;
            f1 = ldf(data + 0x18u);
            f0 = ldf(line + 0x14u);
            if (lt_s(f1, f0))
                flags |= 0x10;
            f1 = ldf(data + 4u);
            f0 = ldf(line);
            if (lt_s(f0, f1))
                flags |= 2;
            f1 = ldf(data + 8u);
            f0 = ldf(line + 4u);
            if (lt_s(f0, f1))
                flags |= 8;
            f1 = ldf(data + 0xCu);
            f0 = ldf(line + 8u);
            if (lt_s(f0, f1))
                flags |= 0x20;
            g.st32(bottom + 4u, flags);
            g.st32(topAt, g.ld32(firstEntryAt));
        }
        else
        {
            g.st32(topAt, g.ld32(bottomPointerAt));
        }
        if (!(bottom < g.ld32(topAt)))
            continue;

        // the sector's collision tree
        g.st32(startCopyAt, stackFrame.at(0x124));
        setReg(ctx, 9, 0xFF); // t1
        g.st32(endCopyAt, stackFrame.at(0x130));
        g.st32(start2CopyAt, stackFrame.at(0x13C));
        g.st32(end2CopyAt, stackFrame.at(0x148));
        do
        {
            uint32_t entry = g.ld32(topAt) - 8u; // pop
            g.st32(topAt, entry);
            uint32_t branch = g.ld32(entry);
            while (g.ld8(branch + 1u) == 0xFFu)
            {
                entry = g.ld32(topAt);
                const uint32_t nodes = g.ld32(g.ld32(stackFrame.at(0x120)) + 0x20u);
                if (g.ld32(entry + 4u) == 0)
                {
                    // no faces to clip: the subtree's whole triangle range, from its leftmost to its rightmost leaf
                    setReg(ctx, 8, g.ld32(stackFrame.at(0x120))); // t0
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
                    setReg(ctx, 23, 0);
                    goto leaf;
                }
                {
                    const uint32_t node = nodes + 16u * g.ld16(branch + 2u);
                    const uint32_t axis = g.ld8(node) & 0xCu;
                    f1 = ldf(g.ld32(startCopyAt) + axis);
                    f0 = ldf(node + 0xCu);
                    if (lt_s(f1, f0))
                    {
                        g.st32(entry, node); // the first branch only
                    }
                    else
                    {
                        f1 = ldf(node + 4u);
                        g.st32(entry, node + 8u);
                        f0 = ldf(g.ld32(endCopyAt) + axis);
                        if (le_s(f0, f1))
                        {
                            // both: the first branch pushed on top
                            const uint32_t pushed = entry + 8u;
                            g.st32(pushed, node);
                            f0 = ldf(g.ld32(start2CopyAt) + axis);
                            const uint32_t oldFlags = g.ld32(entry + 4u);
                            g.st32(topAt, pushed);
                            g.st32(pushed + 4u, oldFlags);
                            if (le_s(f1, f0))
                                g.st32(pushed + 4u, oldFlags & ~(2u << (axis >> 1)));
                            f1 = ldf(node + 0xCu);
                            f0 = ldf(g.ld32(end2CopyAt) + axis);
                            if (le_s(f0, f1))
                                g.st32(entry + 4u, g.ld32(entry + 4u) & ~(1u << (axis >> 1)));
                        }
                    }
                }
                branch = g.ld32(g.ld32(topAt));
            }
            setReg(ctx, 23, g.ld32(g.ld32(topAt) + 4u));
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
                setReg(ctx, 30, 0xC); // the vertex size
                ctx->f[20] = 1.0f;
            }
            for (; inRange(); index = (index + 1u) & 0xFFFFu)
            {
                setReg(ctx, 20, index);
                const uint32_t remap = g.ld32(data + 0x24u);
                const uint32_t triangleIndex = remap != 0 ? g.ld16(remap + index * 2u) : index;
                setReg(ctx, 19, triangleIndex);
                const uint32_t triangle = g.ld32(trianglesAt) + triangleIndex * 8u;
                const uint32_t p2 = g.ld16(triangle + 4u) * 0xCu + vertices;
                const uint32_t p0 = g.ld16(triangle) * 0xCu + vertices;
                const uint32_t p1 = g.ld16(triangle + 2u) * 0xCu + vertices;
                setReg(ctx, 18, p2);
                setReg(ctx, 16, p0);
                setReg(ctx, 17, p1);
                if (reg(ctx, 23) != 0)
                {
                    saveTemporaries();
                    const uint32_t hit = call(rdram, ctx, runtime, 0x2917A8u, {line, p0, p1, p2});
                    loadTemporaries();
                    if (hit == 0)
                        continue;
                }
                copyBytes(record + 0xCu, p0, 0xCu);
                g.st32(record + 0x18u, triangleIndex);
                g.st32(record + 0x1Cu, p0);
                g.st32(record + 0x20u, p1);
                g.st32(record + 0x24u, p2);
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
                f7 = f0;
                if (lt_s(ctx->f[21], f0))
                    f7 = div_s(ctx->f[20], f0);
                f0 = mul_s(ldf(record), f7);
                f1 = mul_s(ldf(record + 4u), f7);
                f2 = mul_s(ldf(record + 8u), f7);
                stf(record, f0);
                stf(record + 4u, f1);
                stf(record + 8u, f2);
                ctx->f[12] = 0.0f;
                saveTemporaries();
                const uint32_t keep = call(rdram, ctx, runtime, g.ld32(callbackAt),
                                           {line, sector, record, g.ld32(dataAt)});
                loadTemporaries();
                if (keep == 0)
                    return finish();
            }
        } while (bottom < g.ld32(topAt));
    } while (planes < g.ld32(planeTopAt));
    return finish();
}
