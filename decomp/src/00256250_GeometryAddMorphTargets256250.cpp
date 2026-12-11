// 0x256250 GeometryAddMorphTargets256250(geometry, count): adds count morph targets (0x1C bytes each: {geometry,
// bounding sphere, vertices, normals}) to the geometry {+0x8 flags, +0x14 vertex count, +0x18 morph target count,
// +0x5C morph targets}. Each target owns 12 bytes per vertex of positions, and as much again for normals (flag 0x10),
// kept after the target array; a native geometry (flag 0x1000000) has none. The block is grown with the engine's
// realloc (the old per-target data moved up byte by byte, from the end) or made with malloc; on failure error
// 0x80000013 and -1. All targets get their vertex/normal pointers again, the new ones their geometry and a zero
// bounding sphere. Returns the index of the first new target (the old count).
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x256250, GeometryAddMorphTargets256250, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t geometry = arg(ctx, 0), count = arg(ctx, 1);
    constexpr uint32_t kNative = 0x1000000u, kNormals = 0x10u, kTargetSize = 0x1Cu, kHint = 0x3000Fu;

    uint32_t targetSize = kTargetSize;
    const uint32_t flags = g.ld32(geometry + 8u);
    if (!(flags & kNative))
    {
        const uint32_t vertexBytes = g.ld32(geometry + 0x14u) * 12u;
        targetSize = vertexBytes + kTargetSize;
        if (flags & kNormals)
            targetSize += vertexBytes;
    }
    const uint32_t total = targetSize * (g.ld32(geometry + 0x18u) + count);

    uint32_t block;
    const uint32_t old = g.ld32(geometry + 0x5Cu);
    if (old != 0)
        block = call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0x110u), {old, total, kHint});
    else
        block = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {total, kHint});
    if (block == 0)
    {
        const uint32_t error = frame.at(0);
        g.st32(error, 2);
        setReg64(ctx, 7, 0); // a3 still holds the NULL block
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, total}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0xFFFFFFFFu);
    }
    if (old != 0)
    {
        // move the old targets' vertex data up past the new target structs, last byte first
        const uint32_t oldCount = g.ld32(geometry + 0x18u);
        uint32_t bytes = targetSize * oldCount - oldCount * kTargetSize;
        uint32_t from = block + targetSize * oldCount - 1u;
        uint32_t to = from + count * kTargetSize;
        while (bytes-- != 0)
            g.st8(to--, g.ld8(from--));
    }

    g.st32(geometry + 0x5Cu, block);
    const uint32_t newCount = g.ld32(geometry + 0x18u) + count;
    g.st32(geometry + 0x18u, newCount);
    uint32_t data = block + newCount * kTargetSize; // the LO accumulator in the game
    for (int32_t i = 0; i == 0 ? static_cast<int32_t>(newCount) > 0 : i < static_cast<int32_t>(g.ld32(geometry + 0x18u)); ++i)
    {
        const uint32_t target = g.ld32(geometry + 0x5Cu) + static_cast<uint32_t>(i) * kTargetSize;
        g.st32(target + 0x14u, 0);
        g.st32(target + 0x18u, 0);
        if ((g.ld32(geometry + 8u) & kNative) || g.ld32(geometry + 0x14u) == 0)
            continue;
        g.st32(target + 0x14u, data);
        const uint32_t vertexBytes = g.ld32(geometry + 0x14u) * 12u;
        const bool normals = (g.ld32(geometry + 8u) & kNormals) != 0;
        data += vertexBytes;
        if (normals)
        {
            g.st32(target + 0x18u, data);
            data += g.ld32(geometry + 0x14u) * 12u;
        }
    }
    for (int32_t i = static_cast<int32_t>(g.ld32(geometry + 0x18u) - count); i < static_cast<int32_t>(g.ld32(geometry + 0x18u)); ++i)
    {
        const uint32_t target = g.ld32(geometry + 0x5Cu) + static_cast<uint32_t>(i) * kTargetSize;
        g.st32(target, geometry);
        g.st32(target + 4u, 0);
        g.st32(target + 8u, 0);
        g.st32(target + 0xCu, 0);
        g.st32(target + 0x10u, 0);
    }
    return ret(ctx, g.ld32(geometry + 0x18u) - count);
}
