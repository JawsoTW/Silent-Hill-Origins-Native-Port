// 0x2828D8 SkinStreamRead(stream, -, object, -, length): reads the skin of the object's geometry (object[0x18]).
// When 0x282E70(geometry) says it is handled elsewhere, the chunk is skipped (0x24D880(stream, length)) and the
// stream returned (0 when the skip fails). Otherwise: the bone count (0x249EF8, 4 bytes), the skin from
// 0x282068(vertices = geometry[0x14], bones, bones, 4, 0, 0, 0) {+0 bones, +4 used count, +8 used bones (bytes),
// +0xC matrices, +0x10 weights per vertex, +0x14 indices, +0x18 weights}, 4 bytes skipped, the indices (vertices
// * 4 bytes, 0x249EF8), the weights (vertices * 16, 0x249EA8), and per bone 0xC bytes skipped and its 0x40-byte
// matrix. Then +0x10 = the most weights any vertex has (from 1, counting on while the next weight is set, at
// most 4), +8 = the bones the vertices use (each index byte whose weight is set, in first-seen order, +4 their
// count), and 0x282DE8(geometry, skin) attaches it. Returns the stream, or 0 when a read fails.
// (The game unrolls the weight-count loop by two; the counts are compared unsigned.)
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x2828D8, SkinStreamRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x80); // the bone count at +0
    const uint32_t stream = arg(ctx, 0), length = arg(ctx, 4);
    const uint32_t geometry = g.ld32(arg(ctx, 2) + 0x18u);
    const uint32_t bonesAt = stackFrame.at(0);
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x70, 16}, {0x30, 20}, {0x60, 17}, {0x50, 18}, {0x40, 19}, {0x20, 21}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x10, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x10, 31, false);
        return ret(ctx, value);
    };

    if (call(rdram, ctx, runtime, 0x282E70u, {geometry}) != 0)
        return finish(call(rdram, ctx, runtime, 0x24D880u, {stream, length}) != 0 ? stream : 0u);

    if (call(rdram, ctx, runtime, 0x249EF8u, {stream, bonesAt, 4}) == 0)
        return finish(0);
    const uint32_t vertices = g.ld32(geometry + 0x14u);
    setReg(ctx, 8, 0);
    setReg(ctx, 9, 0);
    setReg(ctx, 10, 0);
    const uint32_t skin =
        call(rdram, ctx, runtime, 0x282068u, {vertices, g.ld32(bonesAt), g.ld32(bonesAt), 4});
    if (call(rdram, ctx, runtime, 0x24D880u, {stream, 4}) == 0)
        return finish(0);
    if (call(rdram, ctx, runtime, 0x249EF8u, {stream, g.ld32(skin + 0x14u), vertices << 2}) == 0)
        return finish(0);
    if (call(rdram, ctx, runtime, 0x249EA8u, {stream, g.ld32(skin + 0x18u), vertices << 4}) == 0)
        return finish(0);
    for (uint32_t bone = 0; bone < g.ld32(skin); ++bone)
    {
        if (call(rdram, ctx, runtime, 0x24D880u, {stream, 0xC}) == 0)
            return finish(0);
        if (call(rdram, ctx, runtime, 0x249EA8u, {stream, g.ld32(skin + 0xCu) + bone * 0x40u, 0x40}) == 0)
            return finish(0);
    }

    // the most weights per vertex: each vertex may raise it while its next weight is set
    const uint32_t weights = g.ld32(skin + 0x18u);
    g.st32(skin + 0x10u, 1);
    for (uint32_t i = 0; i < vertices; ++i)
    {
        bool full = false;
        for (uint32_t k = g.ld32(skin + 0x10u); k < 4 && g.ld32(weights + i * 16u + k * 4u) != 0; ++k)
        {
            g.st32(skin + 0x10u, g.ld32(skin + 0x10u) + 1u);
            if (g.ld32(skin + 0x10u) == 4)
            {
                full = true;
                break;
            }
        }
        if (full)
            break;
    }

    // the bones used, in the order they are first seen
    const uint32_t indices = g.ld32(skin + 0x14u), used = g.ld32(skin + 8u);
    const uint32_t weightRows = g.ld32(skin + 0x18u);
    g.st32(skin + 4u, 0);
    for (uint32_t i = 0; i < vertices; ++i)
    {
        for (uint32_t j = 0; j < g.ld32(skin + 0x10u); ++j)
        {
            if (g.ld32(weightRows + i * 16u + j * 4u) == 0)
                continue;
            const uint8_t bone = static_cast<uint8_t>(g.ld32(indices + i * 4u) >> (j * 8u));
            const uint32_t count = g.ld32(skin + 4u);
            bool seen = false;
            for (uint32_t k = 0; k < count; ++k)
            {
                if (g.ld8(used + k) == bone)
                {
                    seen = true;
                    break;
                }
            }
            if (!seen)
            {
                g.st8(used + count, bone);
                g.st32(skin + 4u, g.ld32(skin + 4u) + 1u);
            }
        }
    }
    call(rdram, ctx, runtime, 0x282DE8u, {geometry, skin});
    return finish(stream);
}
