// 0x257658 StreamReadLight257658(stream): finds chunk 1 (0x249C28) and, for versions 0x35000 ... 0x37002,
// reads its 0x18-byte body (zeroed first, 0x3124F4 / 0x24D518): radius, r, g, b, a cone value, a type byte at
// +0x16 and flags at +0x14. 0x257830(type) makes the light; it gets the radius and colour (+0x14 ... +0x20),
// the cone value (+0x28) as read for versions above 0x302FF, else -sqrt(1 / (1 + v * v)), +3 = 1 when r == g == b,
// and +2 = the flags. 0x24DC20(0x5C1228, stream, light) then reads its plugins. Returns the light, or 0 when the
// chunk is missing, short, the light is not made or the plugins fail; a bad version reports error 0x80000004.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x257658, StreamReadLight257658, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    const uint32_t stream = arg(ctx, 0);
    const uint32_t body = frame.at(0), length = frame.at(0x30), version = frame.at(0x34);

    if (call(rdram, ctx, runtime, 0x249C28u, {stream, 1u, length, version}) == 0)
        return ret(ctx, 0);
    if (g.ld32(version) - 0x35000u >= 0x2003u)
    {
        const uint32_t error = frame.at(0x20);
        g.st32(error, 2);
        setReg64(ctx, 5, 0);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000004u}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    setReg(ctx, 2, 0xFFFCB000u);
    setReg(ctx, 3, 1);
    call(rdram, ctx, runtime, 0x3124F4u, {body, 0u, 0x18u});
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, body, g.ld32(length)}) != g.ld32(length))
        return ret(ctx, 0);
    const uint32_t light = call(rdram, ctx, runtime, 0x257830u, {g.ld8(body + 0x16u)});
    if (light == 0)
        return ret(ctx, 0);
    for (uint32_t o = 0; o < 0x10u; o += 4)
        g.st32(light + 0x14u + o, g.ld32(body + o));
    if (g.ld32(version) > 0x302FFu)
        g.st32(light + 0x28u, g.ld32(body + 0x10u));
    else
    {
        const float v = g.ldf(body + 0x10u);
        g.stf(light + 0x28u, neg_s(sqrt_s(div_s(1.0f, add_s(mul_s(v, v), 1.0f)))));
    }
    const float r = g.ldf(light + 0x18u);
    float last = g.ldf(light + 0x1Cu);
    bool grey = false;
    if (eq_s(r, last))
    {
        last = g.ldf(light + 0x20u);
        grey = eq_s(r, last);
    }
    g.st8(light + 3u, grey ? 1 : 0);
    g.st8(light + 2u, g.ld8(body + 0x14u));
    ctx->f[0] = last;
    ctx->f[1] = r;
    setReg(ctx, 2, g.ld8(body + 0x14u));
    setReg(ctx, 3, 0x302FFu < g.ld32(version) ? 1 : 0);
    const uint32_t ok = call(rdram, ctx, runtime, 0x24DC20u, {0x5C1228u, stream, light});
    return ret(ctx, ok ? light : 0);
}
