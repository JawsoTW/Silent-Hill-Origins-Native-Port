// 0x228CD0 AverageRampArea228CD0(ramp, from, to, rowFrom, rowTo, out): the average RGBA colour of the ramp image's
// texels from..to (16.16) over the rows rowFrom..rowTo (16.16). Each row's average comes from 0x228978; the first and
// last rows are weighted by how much of them is covered, the ones between by 1, and the sum is divided by the height
// (rowTo - rowFrom). When both ends are in the same row, that row's average is scaled by the height and then divided
// by it again, as in the game. f0 = the average red.
#include "upper_fpu.h"
#include <cstring>
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x228CD0, AverageRampArea228CD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xB0);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[22], 16);
    g.stf(frame.at(0xA0), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[23], 16);
    g.stf(frame.at(0xA8), ctx->f[21]);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));

    const uint32_t ramp = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2);
    const uint32_t rowFrom = arg(ctx, 3), rowTo = arg(ctx, 4), out = arg(ctx, 5);
    const uint32_t temp = frame.at(0);
    const float fix = fbits(0x37800000u); // 1/65536
    const float height = mul_s(cvtsw(static_cast<int32_t>(rowTo - rowFrom)), fix);
    const int32_t lastRow = static_cast<int32_t>(rowTo) >> 16;

    auto scale = [&](uint32_t at, float w) // at[i] *= w
    {
        const float c0 = mul_s(g.ldf(at), w), c1 = mul_s(g.ldf(at + 4u), w);
        const float c2 = mul_s(g.ldf(at + 8u), w), c3 = mul_s(g.ldf(at + 0xCu), w);
        g.stf(at, c0);
        g.stf(at + 4u, c1);
        g.stf(at + 8u, c2);
        g.stf(at + 0xCu, c3);
    };
    auto addTemp = [&](bool tempFirst) // out[i] += temp[i]
    {
        for (uint32_t i = 0; i < 0x10u; i += 4u)
        {
            const float a = g.ldf(temp + i), b = g.ldf(out + i);
            g.stf(out + i, tempFirst ? add_s(a, b) : add_s(b, a));
        }
    };

    if ((static_cast<int32_t>(rowFrom) >> 16) == lastRow)
    {
        call(rdram, ctx, runtime, 0x228978u, {ramp, from, to, rowFrom, out});
        scale(out, height);
    }
    else
    {
        uint32_t row = static_cast<uint32_t>((static_cast<int32_t>(rowFrom) >> 16) + 1) << 16;
        call(rdram, ctx, runtime, 0x228978u, {ramp, from, to, rowFrom, out});
        scale(out, mul_s(cvtsw(static_cast<int32_t>(row - rowFrom)), fix));
        while ((static_cast<int32_t>(row) >> 16) != lastRow)
        {
            call(rdram, ctx, runtime, 0x228978u, {ramp, from, to, row, temp});
            addTemp(true);
            row += 0x10000u;
        }
        call(rdram, ctx, runtime, 0x228978u, {ramp, from, to, row, temp});
        scale(temp, mul_s(cvtsw(static_cast<int32_t>(rowTo - row)), fix));
        addTemp(false);
        setReg64(ctx, 2, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(rowTo - row))));
    }
    scale(out, div_s(fbits(0x3F800000u), height));
    ctx->f[0] = g.ldf(out);
    retVoid(ctx); // v0: 0x228978's when both ends are in one row, else rowTo minus the last row
}
