// 0x1B38A8 SetSpriteQuad_1B38A8(quad, rgba, fit, f12 = x, f13 = y, f14 = w, f15 = h, f16 = z, f17 = q, f18 = u,
// f19 = v, [stack] du, [stack +8] dv): fills four 0x40-byte vertices (x, y, z at +0 / +4 / +8, u, v, q at +0x10 /
// +0x14 / +0x18, the colour bytes as floats at +0x20 .. +0x2C) for the corners (x, y), (x, y+h), (x+w, y),
// (x+w, y+h) with texture corners (u, v) .. (u+du, v+dv). With fit set it first maps the rectangle to the screen:
// 0x1B22E8 picks the wide scale (x and w times 0.5626) or the narrow one ((x - 114) and w times 0.7507), and y and h
// are times 0.875. Without a quad it only does that.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B38A8, SetSpriteQuad_1B38A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t quad = arg(ctx, 0), rgba = arg(ctx, 1), fit = arg(ctx, 2);
    float x = ctx->f[12], w = ctx->f[14];
    const float z = ctx->f[16], q = ctx->f[17], u = ctx->f[18], v = ctx->f[19];
    Frame f(ctx, 0x90);
    {
        uint64_t q4[8];
        std::memcpy(q4, &ctx->r[16], 64);
        g.st64(f.at(0x50u), q4[0]);
        g.st64(f.at(0x58u), q4[1]);
        g.st64(f.at(0x40u), q4[2]);
        g.st64(f.at(0x48u), q4[3]);
        g.st64(f.at(0x30u), q4[4]);
        g.st64(f.at(0x38u), q4[5]);
        g.st64(f.at(0x20u), q4[6]);
        g.st64(f.at(0x28u), q4[7]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
        const uint32_t fs[6] = {0x60u, 0x68u, 0x70u, 0x78u, 0x80u, 0x88u}; // f20 .. f25
        for (uint32_t k = 0; k < 6; ++k)
            g.stf(f.at(fs[k]), ctx->f[20 + k]);
    }
    const uint32_t yAt = f.at(0x0u), hAt = f.at(0x4u);
    g.stf(yAt, ctx->f[13]);
    g.stf(hAt, ctx->f[15]);
    if (fit != 0)
    {
        if (call(rdram, ctx, runtime, 0x1B22E8u, {}) != 0)
        {
            const float wide = asFloat(0x3F100901u);
            w = FPU_MUL_S(w, wide);
            x = FPU_MUL_S(x, wide);
        }
        else
        {
            const float narrow = asFloat(0x3F40300Cu);
            x = FPU_SUB_S(x, 114.0f);
            w = FPU_MUL_S(w, narrow);
            x = FPU_MUL_S(x, narrow);
        }
        g.stf(yAt, FPU_MUL_S(g.ldf(yAt), 0.875f));
        ctx->f[0] = g.ldf(yAt);
        g.stf(hAt, FPU_MUL_S(g.ldf(hAt), 0.875f));
    }
    if (quad == 0)
    {
        retVoid(ctx); // v0 / f0 are what the scaling left
        return;
    }
    const float y = g.ldf(yAt);
    const float bottom = FPU_ADD_S(y, g.ldf(hAt)), vEnd = FPU_ADD_S(v, g.ldf(f.at(0x98u)));
    const float right = FPU_ADD_S(x, w), uEnd = FPU_ADD_S(u, g.ldf(f.at(0x90u)));
    auto vertex = [&](uint32_t at, float vx, float vy, float vu, float vv)
    {
        g.stf(at + 0x0u, vx);
        g.stf(at + 0x4u, vy);
        g.stf(at + 0x8u, z);
        g.stf(at + 0x18u, q);
        g.stf(at + 0x10u, vu);
        g.stf(at + 0x14u, vv);
        for (uint32_t c = 0; c < 4; ++c)
        {
            const uint8_t b = g.ld8(rgba + c);
            g.stf(at + 0x20u + c * 4u, static_cast<float>(b));
            ctx->f[0] = static_cast<float>(b);
            setReg(ctx, 2, b);
        }
    };
    vertex(quad + 0x00u, x, y, u, v);
    vertex(quad + 0x40u, x, bottom, u, vEnd);
    vertex(quad + 0x80u, right, y, uEnd, v);
    vertex(quad + 0xC0u, right, bottom, uEnd, vEnd);
    retVoid(ctx);
}
