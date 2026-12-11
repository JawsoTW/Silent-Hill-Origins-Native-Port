// 0x2769A8 CollisionStreamRead(stream, -, object, offset): reads the collision plugin of an object into the slot at
// object + offset. Reads the size (0x249EF8, 4 bytes); a size above 0x36000 means the old format: find chunk 0x2C
// (0x249C28) and read it with 0x27D008. Otherwise reads the count (4 bytes) and builds the tree with
// 0x27D2B8(stream, count, size - 1, &box, &failed) over a box {max, min}: for an atomic (+0 byte == 8) its bounding
// sphere ({centre +4, radius +0x10} at +0x5C) grown by the radius, else the 24 bytes at +0x60. Returns the stream
// when the slot was filled or the build reports `failed`, else 0 (also when a read fails).
// PS2RECOMP-QUIRK: the box is computed with float adds / subtracts (f0 / f1 left as in the game).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x2769A8, CollisionStreamRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the box at +0 (max +0, min +0xC), size +0x20, count +0x24, failed +0x28
    const uint32_t stream = arg(ctx, 0), object = arg(ctx, 2);
    const uint32_t slot = object + arg(ctx, 3);
    const uint32_t box = stackFrame.at(0), sizeAt = stackFrame.at(0x20), countAt = stackFrame.at(0x24);
    const uint32_t failedAt = stackFrame.at(0x28);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };

    if (call(rdram, ctx, runtime, 0x249EF8u, {stream, sizeAt, 4}) == 0)
        return ret(ctx, 0);
    if (g.ld32(sizeAt) > 0x36000u)
    {
        if (call(rdram, ctx, runtime, 0x249C28u, {stream, 0x2C, 0, 0}) == 0)
            return ret(ctx, 0);
        g.st32(slot, call(rdram, ctx, runtime, 0x27D008u, {stream}));
        return ret(ctx, g.ld32(slot) != 0 ? stream : 0u);
    }
    if (call(rdram, ctx, runtime, 0x249EF8u, {stream, countAt, 4}) == 0)
        return ret(ctx, 0);

    if (g.ld8(object) == 8)
    {
        const uint32_t sphere = g.ld32(object + 0x5Cu); // centre at +4, radius at +0x10
        stf(box + 0xCu, sub_s(ldf(sphere + 4u), ldf(sphere + 0x10u)));
        stf(box + 0x10u, sub_s(ldf(sphere + 8u), ldf(sphere + 0x10u)));
        stf(box + 0x14u, sub_s(ldf(sphere + 0xCu), ldf(sphere + 0x10u)));
        stf(box + 0x0u, add_s(ldf(sphere + 4u), ldf(sphere + 0x10u)));
        stf(box + 0x4u, add_s(ldf(sphere + 8u), ldf(sphere + 0x10u)));
        ctx->f[1] = ldf(sphere + 0x10u);
        ctx->f[0] = add_s(ldf(sphere + 0xCu), ctx->f[1]);
        stf(box + 0x8u, ctx->f[0]);
    }
    else
    {
        for (uint32_t b = 0; b < 0x18u; ++b)
            g.st8(box + b, g.ld8(object + 0x60u + b));
    }
    g.st32(failedAt, 0);
    setReg(ctx, 8, failedAt);
    g.st32(slot, call(rdram, ctx, runtime, 0x27D2B8u, {stream, g.ld32(countAt), g.ld32(sizeAt) - 1u, box}));
    if (g.ld32(failedAt) != 0)
        return ret(ctx, stream);
    return ret(ctx, g.ld32(slot) != 0 ? stream : 0u);
}
