// 0x275570 AnimInterpolatorSetCurrentAnim(interpolator, animation): makes the animation current: interpolator[0] =
// animation, the time (+4) = 0, and the animation's scheme (animation[0]: {type +0, keyframe size +4, interpolated
// keyframe size +8, apply / blend / interpolate / add callbacks +0xC / +0x10 / +0x14 / +0x18}) copied into the
// interpolator (node stride +0x24, keyframe size +0x28, callbacks +0x3C..+0x48). Each of the +0x2C nodes (+0x4C on,
// +0x24 apart) is first interpolated with f12 = 0 between keyframe i and keyframe i + count (interpolate(node, k[i],
// k[i + count], 0, animation[0x14])), then pointed at that pair {+0 = k[i], +4 = k[i + count]}; the next keyframe
// (+8) becomes k[2 * count]. The keyframes are animation[0x10], keyframe size apart. Returns 1.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x275570, AnimInterpolatorSetCurrentAnim, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint32_t interp = arg(ctx, 0), animation = arg(ctx, 1);
    // the game's prologue saves (sq / sd into its frame) and epilogue loads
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
    setReg(ctx, 17, interp);
    setReg(ctx, 18, animation);
    setReg(ctx, 16, 0);

    g.st32(interp, animation);
    const uint32_t scheme = g.ld32(animation);
    g.st32(interp + 0x24u, g.ld32(scheme + 4u));
    g.st32(interp + 0x28u, g.ld32(scheme + 8u));
    g.st32(interp + 0x3Cu, g.ld32(scheme + 0xCu));
    g.st32(interp + 0x40u, g.ld32(scheme + 0x10u));
    g.st32(interp + 0x44u, g.ld32(scheme + 0x14u));
    g.st32(interp + 0x48u, g.ld32(scheme + 0x18u));
    g.st32(interp + 4u, 0);

    // interpolate each node at time 0
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(interp + 0x2Cu)); ++i)
    {
        const uint32_t count = g.ld32(interp + 0x2Cu), size = g.ld32(interp + 0x28u);
        const uint32_t keyframes = g.ld32(animation + 0x10u);
        const uint32_t node = interp + 0x4Cu + static_cast<uint32_t>(i) * g.ld32(interp + 0x24u);
        setReg(ctx, 8, count); // t0
        setReg(ctx, 16, static_cast<uint32_t>(i + 1));
        ctx->f[12] = 0.0f;
        call(rdram, ctx, runtime, g.ld32(interp + 0x44u),
             {node, keyframes + static_cast<uint32_t>(i) * size, keyframes + (static_cast<uint32_t>(i) + count) * size,
              g.ld32(animation + 0x14u)});
    }

    // point each node at its keyframe pair
    const uint32_t count = g.ld32(interp + 0x2Cu), size = g.ld32(interp + 0x28u);
    uint32_t a = g.ld32(animation + 0x10u), b = a + count * size;
    if (static_cast<int32_t>(count) > 0)
    {
        const uint32_t stride = g.ld32(interp + 0x24u);
        uint32_t node = interp + 0x4Cu;
        for (uint32_t i = 0; i < count; ++i, node += stride, a += size, b += size)
        {
            g.st32(node, a);
            g.st32(node + 4u, b);
        }
    }
    g.st32(interp + 8u, g.ld32(animation + 0x10u) + ((g.ld32(interp + 0x2Cu) * g.ld32(interp + 0x28u)) << 1));
    for (const auto &r : kSaved)
        loadRegister(r.offset, r.n, true);
    loadRegister(0x0, 31, false);
    return ret(ctx, 1);
}
