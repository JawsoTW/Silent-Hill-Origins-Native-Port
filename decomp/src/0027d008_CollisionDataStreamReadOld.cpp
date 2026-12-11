// 0x27D008 CollisionDataStreamReadOld(stream): reads the old-format collision data (under 0x2769A8). Finds the
// struct chunk (0x249C28(stream, 1, 0, &length)) and reads its 0x24-byte header (0x24D518): flags +0, a 24-byte box
// (+4 and +0x10, kept swapped: +0x10..+0x1B first), a u16 index count +0x1C and a u16 node count +0x20. Allocates
// (RwEngineInstance malloc, 0x730FC8 + 0x108, hint 0x3002C) 0x28 bytes, or node count * 16 + 0x37 with nodes, plus
// 1 + index count * 2 when flag bit 0 is set; when that fails, reports error 0x11D (0x24A120(0x80000013, size),
// 0x24A068) and returns 0. The data {flags, box +4, index count +0x1C, node count +0x1E, nodes +0x20 (16-aligned
// after +0x27, or 0), indices +0x24 (2-aligned after the nodes, or 0)} then gets its nodes (0x24D518, count * 16)
// and its indices (0x249E58, count * 2); a short read frees it (+0x10C free) and returns 0. Returns the data.
// (The game keeps an empty counting loop over the nodes; its a0 / a1 are left as in the game.)
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x27D008, CollisionDataStreamReadOld, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x100); // the header at +0, the box copy at +0x30, the error at +0x50, the length at +0x60
    const uint32_t stream = arg(ctx, 0);
    constexpr uint32_t kMalloc = 0x730FC8u + 0x108u, kFree = 0x730FC8u + 0x10Cu;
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x90, 22}, {0xF0, 16}, {0xE0, 17}, {0xD0, 18},
                                                             {0xC0, 19}, {0xB0, 20}, {0xA0, 21}, {0x80, 23}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x70, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x70, 31, false);
        return ret(ctx, value);
    };
    auto ld64u = [&](uint32_t at) { // ldl / ldr
        uint64_t v = 0;
        for (uint32_t b = 0; b < 8u; ++b)
            v |= static_cast<uint64_t>(g.ld8(at + b)) << (8u * b);
        return v;
    };
    auto setReg64 = [&](int n, uint64_t v) { std::memcpy(&ctx->r[n], &v, 8); };
    auto sext = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    setReg(ctx, 22, stream);

    const uint32_t header = stackFrame.at(0), box = stackFrame.at(0x30), error = stackFrame.at(0x50);
    if (call(rdram, ctx, runtime, 0x249C28u, {stream, 1, 0, stackFrame.at(0x60)}) == 0)
    {
        setReg(ctx, 16, 0x24);
        return finish(0);
    }
    setReg(ctx, 16, 0x24);
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, header, 0x24}) != 0x24u)
        return finish(0);

    for (uint32_t b = 0; b < 0xCu; ++b) // header +4..+0xF to +0x3C, +0x10..+0x1B to +0x30
    {
        g.st8(box + 0xCu + b, g.ld8(header + 4u + b));
        g.st8(box + b, g.ld8(header + 0x10u + b));
    }
    setReg64(7, sext(g.ld32(header + 0x18u)));
    setReg64(6, ld64u(header + 0x10u));
    const uint32_t nodeCount = g.ld16(header + 0x20u), indexCount = g.ld16(header + 0x1Cu);
    const uint32_t flags = g.ld32(header);
    uint32_t size = nodeCount != 0 ? nodeCount * 16u + 0x37u : 0x28u;
    const bool hasIndices = (flags & 1u) != 0;
    if (hasIndices)
        size += 1u + indexCount * 2u;
    setReg(ctx, 16, nodeCount);
    setReg(ctx, 17, size);
    setReg(ctx, 18, flags);
    setReg(ctx, 19, indexCount);
    setReg(ctx, 20, error);
    setReg(ctx, 21, hasIndices ? 1u : 0u);
    setReg(ctx, 23, 0x730000u);

    const uint32_t data = call(rdram, ctx, runtime, g.ld32(kMalloc), {size, 0x3002Cu});
    if (data == 0)
    {
        g.st32(error, 0x11D);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, size}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        setReg(ctx, 17, 0);
        return finish(0);
    }
    g.st32(data, flags);
    g.st16(data + 0x1Cu, static_cast<uint16_t>(indexCount));
    g.st16(data + 0x1Eu, static_cast<uint16_t>(nodeCount));
    setReg64(4, ld64u(box));
    setReg64(6, ld64u(box + 8u));
    setReg64(7, ld64u(box + 0x10u));
    for (uint32_t b = 0; b < 0x18u; ++b)
        g.st8(data + 4u + b, g.ld8(box + b));
    uint32_t end = data + 0x28u;
    if (nodeCount != 0)
    {
        const uint32_t nodes = (data + 0x37u) & 0xFFFFFFF0u;
        g.st32(data + 0x20u, nodes);
        end = nodes + nodeCount * 16u;
    }
    else
        g.st32(data + 0x20u, 0);
    g.st32(data + 0x24u, hasIndices ? (end + 1u) & 0xFFFFFFFEu : 0u);
    setReg(ctx, 5, data);
    setReg(ctx, 17, data);

    if (const uint32_t count = g.ld16(data + 0x1Eu); count != 0)
    {
        setReg(ctx, 16, count * 16u);
        if (call(rdram, ctx, runtime, 0x24D518u, {stream, g.ld32(data + 0x20u), count * 16u}) != count * 16u)
        {
            call(rdram, ctx, runtime, g.ld32(kFree), {data});
            return finish(0);
        }
        const uint32_t again = g.ld16(data + 0x1Eu);
        if (again != 0)
        {
            setReg(ctx, 4, again & 3u);
            setReg(ctx, 5, again);
        }
    }
    else
        setReg(ctx, 16, 0);
    if ((g.ld32(data) & 1u) != 0)
    {
        if (call(rdram, ctx, runtime, 0x249E58u, {stream, g.ld32(data + 0x24u), g.ld16(data + 0x1Cu) * 2u}) != 0)
            return finish(data);
        call(rdram, ctx, runtime, g.ld32(kFree), {data});
        return finish(0);
    }
    setReg(ctx, 4, stream);
    return finish(data);
}
