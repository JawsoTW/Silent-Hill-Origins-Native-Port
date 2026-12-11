// 0x24B710 MatrixRotateAxis24B710(matrix, axis, mode, f12 = 1 - cos, f13 = sin): builds the rotation about a unit
// axis (flags word 3, last row 0 0 0) and, by mode, replaces the matrix (0) or combines it with 0x24B670 as
// rotation * matrix (1) or matrix * rotation (2); another mode reports error 0x80000003 (with 0x6AB7A0) and gives
// NULL. The unused words at +0x1C / +0x2C / +0x3C of the local rotation are left as they were on the stack.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x24B710, MatrixRotateAxis24B710, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t matrix = arg(ctx, 0), axis = arg(ctx, 1), mode = arg(ctx, 2);
    const float c = ctx->f[12], s = ctx->f[13];
    Frame frame(ctx, 0xE0);
    std::memcpy(mem(rdram, frame.at(0xD0)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0xC0), reg64(ctx, 31));
    const float one = 1.0f;
    const float x = g.ldf(axis), y = g.ldf(axis + 4u), z = g.ldf(axis + 8u);
    const float zz = mul_s(sub_s(one, mul_s(z, z)), c), xx = mul_s(sub_s(one, mul_s(x, x)), c),
                yy = mul_s(sub_s(one, mul_s(y, y)), c);
    const uint32_t t = frame.at(0x80); // the game's scratch copies of the terms
    g.stf(t, xx);
    g.stf(t + 4u, yy);
    g.stf(t + 8u, zz);
    const float yz = mul_s(mul_s(y, z), c), zx = mul_s(mul_s(z, x), c), xy = mul_s(mul_s(x, y), c);
    g.stf(t + 0x20u, yz);
    g.stf(t + 0x28u, xy);
    g.stf(t + 0x24u, zx);
    const float xs = mul_s(x, s), zs = mul_s(z, s), ys = mul_s(y, s);
    g.stf(t + 0x10u, xs);
    g.stf(t + 0x18u, zs);
    g.stf(t + 0x14u, ys);
    const uint32_t rot = frame.at(0);
    g.stf(rot, sub_s(one, xx));
    g.stf(rot + 4u, add_s(xy, zs));
    g.stf(rot + 8u, sub_s(zx, ys));
    g.st32(rot + 0xCu, 3);
    g.stf(rot + 0x10u, sub_s(xy, zs));
    g.stf(rot + 0x14u, sub_s(one, yy));
    g.stf(rot + 0x18u, add_s(yz, xs));
    g.stf(rot + 0x20u, add_s(zx, ys));
    g.stf(rot + 0x24u, sub_s(yz, xs));
    g.stf(rot + 0x28u, sub_s(one, zz));
    g.st32(rot + 0x30u, 0);
    g.st32(rot + 0x34u, 0);
    g.st32(rot + 0x38u, 0);
    ctx->f[0] = sub_s(yz, xs);
    const uint32_t out = matrix & ~15u; // sq ignores the low 4 address bits
    if (mode == 0)
    {
        std::memcpy(mem(rdram, out), mem(rdram, rot), 0x40);
        return ret(ctx, matrix);
    }
    if (mode == 1 || mode == 2)
    {
        const uint32_t product = frame.at(0x40);
        if (mode == 1)
            call(rdram, ctx, runtime, 0x24B670u, {product, rot, matrix});
        else
            call(rdram, ctx, runtime, 0x24B670u, {product, matrix, rot});
        std::memcpy(mem(rdram, out), mem(rdram, product), 0x40);
        return ret(ctx, matrix);
    }
    g.st32(frame.at(0xB0), 1);
    const uint32_t code = call(rdram, ctx, runtime, 0x24A120u, {0x80000003u, 0x6AB7A0u});
    g.st32(frame.at(0xB4), code);
    call(rdram, ctx, runtime, 0x24A068u, {frame.at(0xB0)});
    return ret(ctx, 0);
}
