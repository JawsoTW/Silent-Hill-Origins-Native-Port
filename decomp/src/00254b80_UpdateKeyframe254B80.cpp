// 0x254B80 UpdateKeyframe254B80(object): with an animation (+0x18; frame count +0x18, 28-byte frames +0x5C), puts
// the current pose (four floats from frame +4) into object+0x1C: frame A (+0x50) when A and B (+0x52) are the
// same valid frame, A + (B - A) * (+0x58 * +0x5C) when both are valid and differ, else frame 0. Then clears flag
// bit 1 of +0x4C and sets bit 0 of byte +3 (pose changed).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

namespace
{
uint32_t multLo(R5900Context* ctx, uint32_t a, uint32_t b) // mult: rd, lo and hi
{
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    return static_cast<uint32_t>(product);
}
} // namespace

PS2X_DECOMP(0x254B80, UpdateKeyframe254B80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = arg(ctx, 0), anim = g.ld32(object + 0x18u), state = object + 0x4Cu;
    if (anim == 0)
        return retVoid(ctx);
    const int32_t a = static_cast<int16_t>(g.ld16(state + 4u)), b = static_cast<int16_t>(g.ld16(state + 6u));
    const int32_t count = static_cast<int32_t>(g.ld32(anim + 0x18u));
    const uint32_t frames = g.ld32(anim + 0x5Cu);
    auto copyFrame = [&](uint32_t frame) // ldl / ldr, sdl / sdr: 16 bytes, no alignment needed
    {
        uint8_t bytes[16];
        for (uint32_t i = 0; i < 16; ++i)
            bytes[i] = g.ld8(frame + 4u + i);
        for (uint32_t i = 0; i < 16; ++i)
            g.st8(object + 0x1Cu + i, bytes[i]);
    };
    if (a != b && a < count && b < count)
    {
        const uint32_t fb = frames + multLo(ctx, static_cast<uint32_t>(b), 0x1Cu);
        const uint32_t fa = frames + multLo(ctx, static_cast<uint32_t>(a), 0x1Cu);
        const float t = mul_s(g.ldf(state + 0xCu), g.ldf(state + 0x10u));
        const float a4 = g.ldf(fa + 0x10u);
        g.stf(object + 0x28u, add_s(mul_s(sub_s(g.ldf(fb + 0x10u), a4), t), a4));
        float dx = sub_s(g.ldf(fb + 4u), g.ldf(fa + 4u));
        g.stf(object + 0x1Cu, dx);
        float dy = sub_s(g.ldf(fb + 8u), g.ldf(fa + 8u));
        g.stf(object + 0x20u, dy);
        float dz = sub_s(g.ldf(fb + 0xCu), g.ldf(fa + 0xCu));
        dx = mul_s(dx, t);
        dz = mul_s(dz, t);
        g.stf(object + 0x1Cu, dx);
        dy = mul_s(dy, t);
        g.stf(object + 0x24u, dz);
        g.stf(object + 0x20u, dy);
        dx = add_s(dx, g.ldf(fa + 4u));
        g.stf(object + 0x1Cu, dx);
        dy = add_s(dy, g.ldf(fa + 8u));
        g.stf(object + 0x20u, dy);
        const float az = g.ldf(fa + 0xCu);
        dz = add_s(dz, az);
        g.stf(object + 0x24u, dz);
        ctx->f[0] = az;
        ctx->f[1] = dy;
        ctx->f[2] = dz;
        ctx->f[3] = dx;
        ctx->f[4] = t;
    }
    else if (a == b && a < count && b < count)
        copyFrame(frames + multLo(ctx, static_cast<uint32_t>(a), 0x1Cu));
    else
        copyFrame(frames);
    const uint32_t flags = g.ld32(state) & 0xFFFFFFFDu;
    g.st32(state, flags);
    g.st8(object + 3u, static_cast<uint8_t>(g.ld8(object + 3u) | 1u));
    return ret(ctx, flags);
}
