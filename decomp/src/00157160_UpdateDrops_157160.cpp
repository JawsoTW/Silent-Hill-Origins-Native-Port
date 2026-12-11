// 0x157160 UpdateDrops_157160(drops; f12 = time): moves each of the 16 drops (0x70 bytes from +0x10, live when
// +0x24 is set): gravity 9.81 on the velocity (+0x10), the position (+0) moved by velocity * time and kept at +0x60,
// its matrix (+0x30) marked changed (ClearFlags20003 0x24B650), then a ray from the old to the new position against
// the field (Call218558OnItem 0x17BB18 on 0x33870C->+0xC). A hit on ground facing up (normal . (0, 1, 0) above
// 0.7) leaves a splash: a matrix at the hit point with the flat velocity direction as its forward axis (Dot3 0x1190B0,
// sqrt), the side and up axes from cross products with the normal, given to func_158100 (0x158100)(drops->+8, matrix;
// f12 = f13 = a random size between 0x735050 and 0x735054, f14 = 1) when drops->+8 is set. Returns 0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x157160, UpdateDrops_157160, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t drops = arg(ctx, 0);
    const float time = ctx->f[12];
    const Frame frame(ctx, 0x130);
    const uint32_t old = frame.at(0), a = frame.at(0x10), b = frame.at(0x20), hit = frame.at(0x30), normal = frame.at(0x40);
    const uint32_t forward = frame.at(0x60), side = frame.at(0x70), matrix = frame.at(0x80);
    const float smallest = g.ldf(0x735050u), largest = g.ldf(0x735054u);
    const float one = fbits(0x3F800000u);
    const auto copy3 = [&](uint32_t to, uint32_t from) {
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8, g.ld32(from + 8));
    };
    const auto mult = [ctx](uint32_t x, uint32_t y) {
        const int64_t product = int64_t(int32_t(x)) * int32_t(y);
        ctx->lo = sext(uint32_t(product));
        ctx->hi = sext(uint32_t(uint64_t(product) >> 32));
        return uint32_t(product);
    };

    for (uint32_t k = 0; k < 16; ++k)
    {
        const uint32_t drop = drops + mult(k, 0x70) + 0x10;
        if (g.ld32(drop + 0x24) == 0)
            continue;
        const uint32_t velocity = drop + 0x10;
        // PS2RECOMP-QUIRK: mul.s / sub.s / add.s / div.s / sqrt.s / cvt.s.w / c.lt.s go through the recompiler's
        // FPU helpers.
        const float fall = mul_s(time, fbits(0x411CF5C3u)); // 9.81
        copy3(old, drop);
        g.stf(drop + 0x14, sub_s(g.ldf(drop + 0x14), fall));
        for (uint32_t c = 0; c < 3; ++c)
            g.stf(b + 4 * c, mul_s(g.ldf(velocity + 4 * c), time));
        copy3(a, b);
        for (uint32_t c = 0; c < 3; ++c)
            g.stf(drop + 4 * c, add_s(g.ldf(drop + 4 * c), g.ldf(a + 4 * c)));
        copy3(drop + 0x60, drop);
        call(rdram, ctx, runtime, 0x24B650u, {drop + 0x30}); // ClearFlags20003

        // the ray from the old position to the new one
        const uint32_t field = g.ld32(g.ld32(0x33870Cu) + 0xC);
        copy3(a, old);
        copy3(b, drop);
        if (call(rdram, ctx, runtime, 0x17BB18u, {field, a, b, hit}) == 0)
            continue;
        g.st32(a, 0);
        g.stf(a + 4, one);
        g.st32(a + 8, 0);
        copy3(b, normal);
        const float facing = add_s(add_s(mul_s(g.ldf(a), g.ldf(b)), mul_s(g.ldf(a + 4), g.ldf(b + 4))),
                                   mul_s(g.ldf(a + 8), g.ldf(b + 8)));
        ctx->f[0] = g.ldf(b + 8);
        if (!lt_s(fbits(0x3F333333u), facing)) // 0.7
            continue;

        // the splash's matrix
        copy3(a, hit);
        copy3(b, normal);
        copy3(forward, velocity);
        g.st32(forward + 4, 0);
        call(rdram, ctx, runtime, 0x1190B0u, {forward, forward}); // Dot3
        const float length = sqrt_s(ctx->f[0]);
        const float scale = lt_s(0.0f, length) ? div_s(one, length) : length;
        const float vx = mul_s(g.ldf(forward), scale), vy = mul_s(g.ldf(forward + 4), scale),
                    vz = mul_s(g.ldf(forward + 8), scale);
        g.stf(forward, vx);
        g.stf(forward + 4, vy);
        g.stf(forward + 8, vz);
        const float nx = g.ldf(b), ny = g.ldf(b + 4), nz = g.ldf(b + 8);
        const float cx = sub_s(mul_s(vy, nz), mul_s(vz, ny)), cy = sub_s(mul_s(vz, nx), mul_s(vx, nz)),
                    cz = sub_s(mul_s(vx, ny), mul_s(vy, nx));
        g.stf(side + 8, cz);
        g.stf(side, cx);
        g.stf(side + 4, cy);
        const float uz = sub_s(mul_s(cx, vy), mul_s(cy, vx)), uy = sub_s(mul_s(cz, vx), mul_s(cx, vz)),
                    ux = sub_s(mul_s(cy, vz), mul_s(cz, vy));
        g.stf(b + 8, uz);
        g.stf(b + 4, uy);
        g.stf(b, ux);
        copy3(matrix + 0x30, a);
        copy3(matrix + 0x10, b);
        copy3(matrix + 0x20, forward);
        copy3(matrix, side);
        const uint32_t random = call(rdram, ctx, runtime, 0x316030u, {}); // rand
        ctx->f[0] = mul_s(mul_s(cvtsw(int32_t(random)), fbits(0x30000000u)), sub_s(largest, smallest));
        const float size = add_s(smallest, ctx->f[0]);
        ctx->f[12] = size;
        if (const uint32_t splashes = g.ld32(drops + 8); splashes != 0)
        {
            ctx->f[14] = one;
            ctx->f[13] = size;
            call(rdram, ctx, runtime, 0x158100u, {splashes, matrix});
        }
    }
    ret(ctx, 0);
}
