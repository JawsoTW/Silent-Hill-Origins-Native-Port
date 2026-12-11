// 0x2A4398 CompareVectorArrays (ones, minusOnes, a, b, c): five array descriptors (+0 data, +4 count, +8; copied first): for each of a's count
// 4-float vectors, ones[i] lane = a == b ? 0 : 1.0 and minusOnes[i] lane = a == c ? 0 : -1.0 (NaN never equal). v0 is
// left as the last minusOnes vector's address (0 for no vectors), f0 as the last c lane read
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x2A4398, CompareVectorArrays, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    uint32_t data[5];
    for (int i = 0; i < 5; ++i)
        data[i] = g.ld32(arg(ctx, i));
    const uint32_t ones = data[0], minusOnes = data[1], a = data[2], b = data[3], c = data[4];
    const uint32_t count = g.ld32(arg(ctx, 2) + 4);
    if (count == 0)
    {
        ret(ctx, 0);
        return;
    }
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t bits; std::memcpy(&bits, &v, 4); g.st32(at, bits); };
    for (uint32_t i = 0; i < count; ++i)
    {
        const uint32_t o = i * 16;
        for (uint32_t lane = 0; lane < 16; lane += 4)
        {
            if (eq_s(ld(a + o + lane), ld(b + o + lane)))
                g.st32(ones + o + lane, 0);
            else
                st(ones + o + lane, 1.0f);
        }
        for (uint32_t lane = 0; lane < 16; lane += 4)
        {
            ctx->f[0] = ld(c + o + lane);
            if (eq_s(ld(a + o + lane), ctx->f[0]))
                g.st32(minusOnes + o + lane, 0);
            else
                st(minusOnes + o + lane, -1.0f);
        }
    }
    ret(ctx, minusOnes + (count - 1) * 16);
}
