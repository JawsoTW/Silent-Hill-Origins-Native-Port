// 0x288DA8 PathExtendBBox(points, box): grows the 2D box {min x +0, min y +4, max x +8, max y +0xC} to take in every
// point of a point set {points +0, count +4}: a count of -1 means +0 is a growable array (0x24A4A8 gives its first
// point, 0x24A530 its count). Points are 0x18 bytes, x at +4 and y at +8; a coordinate below the minimum becomes it,
// otherwise one above the maximum does. Returns the box.
// PS2RECOMP-QUIRK: c.lt.s on the coordinates as in the game (f0 / f1).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x288DA8, PathExtendBBox, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint32_t set = arg(ctx, 0), box = arg(ctx, 1);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x30, 16}, {0x20, 17}, {0x10, 18}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x0, 31, false);
    setReg(ctx, 17, set);
    setReg(ctx, 16, box);

    const bool isArray = g.ld32(set + 4u) == 0xFFFFFFFFu;
    const uint32_t points = isArray ? call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(set)}) : g.ld32(set);
    setReg(ctx, 18, points);
    const int32_t count = static_cast<int32_t>(g.ld32(set + 4u) == 0xFFFFFFFFu
                                                   ? call(rdram, ctx, runtime, 0x24A530u, {g.ld32(set)})
                                                   : g.ld32(set + 4u));
    float &f0 = ctx->f[0], &f1 = ctx->f[1];
    // one axis: below the minimum (box + low) it becomes the minimum, else above the maximum (box + high) the maximum
    auto extend = [&](uint32_t at, uint32_t low, uint32_t high) {
        f1 = ldf(at);
        f0 = ldf(box + low);
        if (lt_s(f1, f0))
        {
            g.st32(box + low, std::bit_cast<uint32_t>(f1));
            return;
        }
        f0 = ldf(box + high);
        if (lt_s(f0, f1))
            g.st32(box + high, std::bit_cast<uint32_t>(f1));
    };
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t point = points + 0x18u * static_cast<uint32_t>(i);
        extend(point + 4u, 0u, 8u);
        extend(point + 8u, 4u, 0xCu);
    }
    for (const auto &r : kSaved)
        loadRegister(r.offset, r.n, true);
    loadRegister(0x0, 31, false);
    return ret(ctx, box);
}
