// 0x27D2B8 CollisionTreeStreamRead(stream, indexCount, nodeCount, box, failed): reads the collision tree of the
// current format (under 0x2769A8). *failed = 0. Allocates (RwEngineInstance malloc 0x7310D0, hint 0x3002C) the
// tree {flags +0 = 1, box +4 (24 bytes copied), index count +0x1C, node count +0x1E (both u16), nodes +0x20
// (16-aligned after +0x27, or 0 when there are none), indices +0x24 (2-aligned after the nodes)}: 0x28 or
// nodeCount * 16 + 0x37 bytes, plus 1 + indexCount * 2; failure reports error 0x11D (0x24A120(0x80000013, size),
// 0x24A068) and returns 0. With no nodes 4 bytes are skipped (0x24D880). Otherwise each 16-byte node is read: two
// u32 (0x249EF8, w0 / w1) and two reals at +4 / +0xC (0x249EA8): +0 = byte (w0 >> 16) | 1, +8 = byte w0 >> 16,
// +0xA = w1 low half, +2 = w1 high half, +1 / +9 = 0xFF when byte 1 / byte 0 of w0 is 2 (else 0). Then the tree's
// leaves are walked from a root half {+1 = 0xFF, +2 = 0} on the stack: a half whose +1 is 0xFF points at node +2
// (the node's second half is pushed, the walk goes on in its first half); any other half reads a u32 whose high
// half becomes its +1 (0xF0 or more: *failed = 1, the tree is freed, error 0x11D with 0x24A120(1), returns 0) and
// whose low half its +2, then the next half is popped, until none are left. Last the indices (u32 each, the low
// half kept) are read. A failed read frees the tree (+0x10C free) and returns 0. Returns the tree.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x27D2B8, CollisionTreeStreamRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x170); // error +0 / +0xB0, root half +0x10, the walk's stack from +0x24, reads +0xC0..+0xCF
    const uint32_t stream = arg(ctx, 0), box = arg(ctx, 3), failed = arg(ctx, 4);
    const uint32_t indexCount = arg(ctx, 1) & 0xFFFFu, nodeCount = arg(ctx, 2) & 0xFFFFu;
    constexpr uint32_t kMalloc = 0x7310D0u, kFree = 0x7310D4u;
    // the game's prologue saves (sq / sd into its frame) and epilogue loads: callees can see and overwrite them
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0xE0, 30}, {0x160, 16}, {0x150, 17}, {0x140, 18}, {0x130, 19},
                                                             {0x110, 21}, {0x120, 20}, {0x100, 22}, {0xF0, 23}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0xD0, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0xD0, 31, false);
        return ret(ctx, value);
    };
    auto ld64u = [&](uint32_t at) { // ldl / ldr
        uint64_t v = 0;
        for (uint32_t b = 0; b < 8u; ++b)
            v |= static_cast<uint64_t>(g.ld8(at + b)) << (8u * b);
        return v;
    };
    auto setReg64 = [&](int n, uint64_t v) { std::memcpy(&ctx->r[n], &v, 8); };
    auto readU32 = [&](uint32_t to) { return call(rdram, ctx, runtime, 0x249EF8u, {stream, to, 4}) != 0; };
    setReg(ctx, 30, failed);
    setReg(ctx, 17, nodeCount);
    setReg(ctx, 18, indexCount);
    setReg(ctx, 19, box);
    setReg(ctx, 21, stream);
    g.st32(failed, 0);

    const uint32_t size = (nodeCount != 0 ? nodeCount * 16u + 0x37u : 0x28u) + 1u + indexCount * 2u;
    setReg(ctx, 16, size);
    const uint32_t tree = call(rdram, ctx, runtime, g.ld32(kMalloc), {size, 0x3002Cu});
    if (tree == 0)
    {
        const uint32_t error = stackFrame.at(0);
        g.st32(error, 0x11D);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, size}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return finish(0);
    }
    g.st32(tree, 1);
    g.st16(tree + 0x1Cu, static_cast<uint16_t>(indexCount));
    g.st16(tree + 0x1Eu, static_cast<uint16_t>(nodeCount));
    const uint64_t box0 = ld64u(box), box8 = ld64u(box + 8u), box16 = ld64u(box + 0x10u);
    for (uint32_t b = 0; b < 8u; ++b)
    {
        g.st8(tree + 4u + b, static_cast<uint8_t>(box0 >> (8u * b)));
        g.st8(tree + 0xCu + b, static_cast<uint8_t>(box8 >> (8u * b)));
        g.st8(tree + 0x14u + b, static_cast<uint8_t>(box16 >> (8u * b)));
    }
    setReg64(4, box8);
    setReg64(6, box16);
    uint32_t end = tree + 0x28u;
    if (nodeCount != 0)
    {
        const uint32_t nodes = (tree + 0x37u) & 0xFFFFFFF0u;
        g.st32(tree + 0x20u, nodes);
        end = nodes + nodeCount * 16u;
    }
    else
        g.st32(tree + 0x20u, 0);
    g.st32(tree + 0x24u, (end + 1u) & 0xFFFFFFFEu);
    setReg(ctx, 19, tree);
    setReg(ctx, 20, 0);
    setReg(ctx, 5, tree);

    auto freeTree = [&]() {
        call(rdram, ctx, runtime, g.ld32(kFree), {tree});
        return finish(0);
    };
    if (g.ld16(tree + 0x1Eu) == 0)
    {
        if (call(rdram, ctx, runtime, 0x24D880u, {stream, 4}) == 0)
        {
            setReg(ctx, 7, 0x730000u);
            return freeTree();
        }
    }
    else
    {
        const uint32_t nodes = g.ld32(tree + 0x20u), w0At = stackFrame.at(0xC0), w1At = stackFrame.at(0xC4);
        setReg(ctx, 23, 2);
        setReg(ctx, 22, 0xFF);
        for (uint32_t i = 0; i < g.ld16(tree + 0x1Eu); ++i)
        {
            const uint32_t node = nodes + i * 16u;
            setReg(ctx, 16, node);
            setReg(ctx, 18, node + 0xCu);
            setReg(ctx, 17, node + 4u);
            if (!readU32(w0At) || !readU32(w1At) || call(rdram, ctx, runtime, 0x249EA8u, {stream, node + 4u, 4}) == 0 ||
                call(rdram, ctx, runtime, 0x249EA8u, {stream, node + 0xCu, 4}) == 0)
                return freeTree();
            const uint32_t high = g.ld16(w0At + 2u);
            g.st8(node + 8u, static_cast<uint8_t>(high));
            g.st8(node, static_cast<uint8_t>(high | 1u));
            g.st16(node + 0xAu, g.ld16(w1At));
            g.st16(node + 2u, g.ld16(w1At + 2u));
            g.st8(node + 1u, g.ld8(w0At + 1u) == 2 ? 0xFF : 0);
            g.st8(node + 9u, g.ld8(w0At) == 2 ? 0xFF : 0);
            setReg(ctx, 20, i + 1u);
        }

        // the walk over the leaves
        const uint32_t root = stackFrame.at(0x10), leafAt = stackFrame.at(0xC8);
        g.st16(root + 2u, 0);
        g.st8(root + 1u, 0xFF);
        uint32_t half = root, top = stackFrame.at(0x24), pending = 1;
        setReg(ctx, 22, 0xFF);
        setReg(ctx, 23, 1);
        setReg(ctx, 20, 0x11D);
        do
        {
            setReg(ctx, 16, half);
            setReg(ctx, 18, pending);
            setReg(ctx, 17, top);
            if (g.ld8(half + 1u) == 0xFF)
            {
                ++pending;
                const uint32_t child = g.ld32(tree + 0x20u) + g.ld16(half + 2u) * 16u;
                g.st32(top, child + 8u);
                half = child;
                top += 4u;
            }
            else
            {
                if (!readU32(leafAt))
                    return freeTree();
                const uint32_t type = g.ld16(leafAt + 2u);
                if (type >= 0xF0u)
                {
                    g.st32(failed, 1);
                    setReg(ctx, 6, 0x730FC8u);
                    call(rdram, ctx, runtime, g.ld32(kFree), {tree});
                    const uint32_t error = stackFrame.at(0xB0);
                    g.st32(error, 0x11D);
                    g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {1}));
                    call(rdram, ctx, runtime, 0x24A068u, {error});
                    return finish(0);
                }
                g.st8(half + 1u, static_cast<uint8_t>(type));
                top -= 4u;
                --pending;
                g.st16(half + 2u, g.ld16(leafAt));
                half = g.ld32(top);
            }
        } while (pending != 0);
        setReg(ctx, 16, half);
        setReg(ctx, 18, 0);
        setReg(ctx, 17, top);
    }

    if ((g.ld32(tree) & 1u) == 0)
        return finish(tree);
    setReg(ctx, 16, 0);
    if (g.ld16(tree + 0x1Cu) == 0)
        return finish(tree);
    setReg(ctx, 17, 0);
    const uint32_t indexAt = stackFrame.at(0xCC);
    for (uint32_t i = 0; i < g.ld16(tree + 0x1Cu); ++i)
    {
        const bool ok = readU32(indexAt);
        setReg(ctx, 16, i + 1u);
        if (!ok)
            return freeTree();
        g.st16(g.ld32(tree + 0x24u) + i * 2u, g.ld16(indexAt));
        setReg(ctx, 17, (i + 1u) * 2u);
    }
    return finish(tree);
}
