// 0x292D20 ApplyAreaRatio(a, object): gets the current size (0x225908 into a {width, height} pair, from 0x225950),
// works out the ratio (width * height) / ((2 * +0x68) * (2 * +0x6C)) and hands it, with a, to every entry of the list
// from 0x22B070 through 0x22AC58(list, AreaRatioCallback 0x292DB0, data). Returns the last call's result (0 when
// there is no list), the ratio left in f0.
// PS2RECOMP-QUIRK: float results round to the nearest float here (upper_fpu.h); the EE FPU chops (rounds toward zero).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x292D20, ApplyAreaRatio, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: the callback data is at its +0, the size at +0x20
    const uint32_t a = arg(ctx, 0), object = arg(ctx, 1);
    const uint32_t data = stackFrame.at(0), size = stackFrame.at(0x20);
    const uint32_t source = call(rdram, ctx, runtime, 0x225950u);
    call(rdram, ctx, runtime, 0x225908u, {size, source});
    const int32_t area = static_cast<int32_t>(g.ld32(size) * g.ld32(size + 4u));
    const float h2 = add_s(g.ldf(object + 0x6Cu), g.ldf(object + 0x6Cu));
    const float w2 = add_s(g.ldf(object + 0x68u), g.ldf(object + 0x68u));
    const float ratio = div_s(cvtsw(area), mul_s(w2, h2));
    g.st32(data, a);
    g.st32(data + 4u, 0);
    g.stf(data + 0x14u, ratio);
    ctx->f[0] = ratio;
    ctx->f[1] = mul_s(w2, h2);
    ctx->f[2] = h2;
    const uint32_t list = call(rdram, ctx, runtime, 0x22B070u);
    if (list == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x22AC58u, {list, 0x292DB0u, data});
    ctx->pc = reg(ctx, 31);
}
