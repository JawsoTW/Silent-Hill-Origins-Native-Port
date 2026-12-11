// 0x27AB90 CollisionGeometryForAllLineHits(geometry, line, callback, data): the line {start +0, end +0xC} against a
// geometry's triangles through its collision tree (the collision data at the plugin offset gp-0x782C; without one
// it is 0x279DF8(geometry, line, callback, data)). The data: box (+4 / +0x10, the line must lie between them to use
// the tree), root {count byte +0x1C, has-children hword +0x1E}, nodes (+0x20: 16 bytes, {axis byte +0 (offset & 0xC),
// value +4, value +0xC} and two branches {+1: 0xFF = a node, else a triangle count; +2: node index / first
// triangle}), triangle remap (+0x24, u16 or none). A stack of {branch, clip flags} entries (+0x3C on the stack, the
// current entry's address kept at +0x144, the bottom at +0x1BC) starts with the root and the flags of the box faces
// the line crosses (bit 2*axis: end beyond the low face, bit 2*axis+1: start below the high face). A node sends the
// entry to the branch(es) the line's start / end reach on its axis (both: the second pushed with the flags for the
// face it no longer crosses cleared); an entry without flags takes the node's whole triangle range at once. Each
// triangle of a leaf (vertices of the first morph target, 12 bytes) is tested with 0x2917A8(line, v0, v1, v2) unless
// the flags are 0, and a hit fills a record (+0x160: unit normal, v0 +0xC, triangle index +0x18, vertex pointers
// +0x1C..+0x24) for callback(line, record, data) with f12 = 0; a callback returning 0 stops. Returns 0.
// PS2RECOMP-QUIRK: c.le.s / c.lt.s on the boxes and planes, sub.s / mul.s / add.s / sqrt.s / div.s for the normal
// (f0-f7, f20 = 1, f21 = 0 as in the game).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x27AB90, CollisionGeometryForAllLineHits, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x290);
    const uint32_t geometry = arg(ctx, 0), line = arg(ctx, 1);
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x220, 21}, {0x270, 16}, {0x260, 17}, {0x250, 18},
                                                             {0x240, 19}, {0x230, 20}, {0x200, 23}, {0x1F0, 30},
                                                             {0x210, 22}};
    const uint32_t callbackAt = stackFrame.at(0x1B0), dataAt = stackFrame.at(0x1B4);
    const uint32_t trianglesAt = stackFrame.at(0x1B8), bottomAt = stackFrame.at(0x1BC);
    const uint32_t topAt = stackFrame.at(0x144), rangeAt = stackFrame.at(0x150);
    for (const auto &r : kSaved)
        if (r.n != 22)
            saveRegister(r.offset, r.n, true);
    saveRegister(0x1E0, 31, false);
    stf(stackFrame.at(0x288), ctx->f[21]);
    stf(stackFrame.at(0x280), ctx->f[20]);
    g.st32(callbackAt, arg(ctx, 2));
    g.st32(dataAt, arg(ctx, 3));
    saveRegister(0x210, 22, true);
    auto finish = [&]() {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x1E0, 31, false);
        ctx->f[21] = ldf(stackFrame.at(0x288));
        ctx->f[20] = ldf(stackFrame.at(0x280));
        retVoid(ctx);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &f7 = ctx->f[7];

    const uint32_t data = g.ld32(geometry + g.ld32(reg(ctx, 28) - 0x782Cu));
    setReg(ctx, 22, data);
    setReg(ctx, 21, line);
    if (data == 0)
    {
        const uint32_t v0 = call(rdram, ctx, runtime, 0x279DF8u, {geometry, line, g.ld32(callbackAt), g.ld32(dataAt)});
        finish();
        setReg(ctx, 2, v0);
        return;
    }
    g.st32(trianglesAt, g.ld32(geometry + 0x2Cu));
    const uint32_t vertices = g.ld32(g.ld32(geometry + 0x5Cu) + 0x14u);
    setReg(ctx, 9, vertices); // t1

    // is the line inside the box (start above +0x10, end below +4)?
    const uint32_t bottom = stackFrame.at(0x3C);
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
    const uint32_t root = stackFrame.at(0x34);
    if (inside)
    {
        g.st16(root + 2u, 0);
        g.st8(root + 1u, 0xFF);
        g.st32(stackFrame.at(0), data);
        if (g.ld16(data + 0x1Eu) == 0)
            g.st8(root + 1u, g.ld8(data + 0x1Cu));
        for (uint32_t b = 0; b < 0x18u; ++b)
        {
            g.st8(stackFrame.at(4) + b, g.ld8(line + b));
            g.st8(stackFrame.at(0x1C) + b, g.ld8(line + b));
        }
        g.st32(bottom, root);
        // the faces the line crosses
        uint32_t flags = 0;
        f1 = ldf(line + 0xCu);
        f0 = ldf(data + 0x10u);
        if (lt_s(f0, f1))
            flags = 1;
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
        g.st32(topAt, bottom + 8u);
        g.st32(bottomAt, bottom);
    }
    else
    {
        g.st32(topAt, bottom);
        g.st32(bottomAt, bottom);
    }
    setReg(ctx, 30, 0xFF);
    const uint32_t record = stackFrame.at(0x160), edge1 = stackFrame.at(0x190), edge2 = stackFrame.at(0x1A0);
    while (g.ld32(bottomAt) < g.ld32(topAt))
    {
        uint32_t entry = g.ld32(topAt) - 8u; // pop
        g.st32(topAt, entry);
        uint32_t branch = g.ld32(entry);
        uint32_t flags;
        while (g.ld8(branch + 1u) == 0xFFu)
        {
            entry = g.ld32(topAt);
            const uint32_t nodes = g.ld32(g.ld32(stackFrame.at(0)) + 0x20u);
            if (g.ld32(entry + 4u) == 0)
            {
                // no faces to clip: the subtree's whole triangle range, from its leftmost to its rightmost leaf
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
                const uint32_t onAxis = stackFrame.at(axis);
                f1 = ldf(node + 0xCu);
                f0 = ldf(onAxis + 4u); // the start
                if (lt_s(f0, f1))
                {
                    g.st32(entry, node); // the first branch only
                }
                else
                {
                    f1 = ldf(node + 4u);
                    f0 = ldf(onAxis + 0x10u); // the end
                    g.st32(entry, node + 8u);
                    if (le_s(f0, f1))
                    {
                        // both: the first branch pushed on top
                        f0 = ldf(onAxis + 0x1Cu);
                        const uint32_t pushed = entry + 8u;
                        const uint32_t oldFlags = g.ld32(entry + 4u);
                        g.st32(pushed, node);
                        g.st32(topAt, pushed);
                        g.st32(pushed + 4u, oldFlags);
                        if (le_s(f1, f0))
                            g.st32(pushed + 4u, oldFlags & ~(2u << (axis >> 1)));
                        f1 = ldf(node + 0xCu);
                        f0 = ldf(onAxis + 0x28u);
                        if (le_s(f0, f1))
                            g.st32(entry + 4u, g.ld32(entry + 4u) & ~(1u << (axis >> 1)));
                    }
                }
            }
            branch = g.ld32(g.ld32(topAt));
        }
        flags = g.ld32(g.ld32(topAt) + 4u);
        setReg(ctx, 23, flags);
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
            setReg(ctx, 8, 0xC); // t0: the vertex size
            ctx->f[20] = 1.0f;
        }
        for (; inRange(); index = (index + 1u) & 0xFFFFu)
        {
            setReg(ctx, 20, index);
            const uint32_t remap = g.ld32(data + 0x24u);
            const uint32_t triangleIndex = remap != 0 ? g.ld16(remap + index * 2u) : index;
            setReg(ctx, 19, triangleIndex);
            const uint32_t triangle = g.ld32(trianglesAt) + triangleIndex * 8u;
            const uint32_t p2 = g.ld16(triangle + 4u) * 0xCu + vertices, p0 = g.ld16(triangle) * 0xCu + vertices;
            const uint32_t p1 = g.ld16(triangle + 2u) * 0xCu + vertices;
            setReg(ctx, 18, p2);
            setReg(ctx, 16, p0);
            setReg(ctx, 17, p1);
            if (reg(ctx, 23) != 0)
            {
                saveRegister(0x1C0, 8, true);
                saveRegister(0x1D0, 9, true);
                const uint32_t hit = call(rdram, ctx, runtime, 0x2917A8u, {line, p0, p1, p2});
                loadRegister(0x1C0, 8, true);
                loadRegister(0x1D0, 9, true);
                if (hit == 0)
                    continue;
            }
            for (uint32_t b = 0; b < 0xCu; ++b) // ldl / ldr + lw
                g.st8(record + 0xCu + b, g.ld8(p0 + b));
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
            const uint32_t callback = g.ld32(callbackAt);
            saveRegister(0x1C0, 8, true);
            saveRegister(0x1D0, 9, true);
            const uint32_t keep = call(rdram, ctx, runtime, callback, {line, record, g.ld32(dataAt), callback});
            loadRegister(0x1C0, 8, true);
            loadRegister(0x1D0, 9, true);
            if (keep == 0)
            {
                finish();
                setReg(ctx, 2, 0);
                return;
            }
        }
    }
    finish();
    setReg(ctx, 2, 0);
}
