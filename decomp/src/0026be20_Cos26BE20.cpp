// 0x26BE20 Cos26BE20(x) (C library, cos on soft doubles in whole registers): |x| <= pi/4 is __kernel_cos(x, 0)
// (0x270880); inf / NaN give x - x (0x1F7660); else 0x26E7F8 reduces x into y[2] on the stack and n & 3 picks
// kernel_cos(y0, y1), 0 - kernel_sin(y0, y1, 1) (0x271638), 0 - kernel_cos or kernel_sin.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x26BE20, Cos26BE20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31)); // the game's saved ra (the reducer gets a pointer here)
    const uint64_t x = reg64(ctx, 4);
    const auto call64 = [&](uint32_t fn, std::initializer_list<uint64_t> args) {
        int r = 4;
        for (const uint64_t a : args)
            setReg64(ctx, r++, a);
        call(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    const int32_t ix = static_cast<int32_t>(static_cast<int64_t>(x) >> 32) & 0x7FFFFFFF;
    if (!(0x3FE921FB < ix))
    {
        call64(0x270880u, {x, 0});
        return retVoid(ctx);
    }
    if (0x7FEFFFFF < ix)
    {
        call64(0x1F7660u, {x, x});
        return retVoid(ctx);
    }
    const uint32_t y = frame.at(0);
    const uint32_t n = static_cast<uint32_t>(call64(0x26E7F8u, {x, y})) & 3u;
    setReg(ctx, 3, n);
    const uint64_t y0 = g.ld64(y), y1 = g.ld64(y + 8u);
    switch (n)
    {
    case 0:
        call64(0x270880u, {y0, y1});
        break;
    case 1:
        call64(0x1F7660u, {0, call64(0x271638u, {y0, y1, 1})});
        break;
    case 2:
        call64(0x1F7660u, {0, call64(0x270880u, {y0, y1})});
        break;
    default:
        call64(0x271638u, {y0, y1, 1});
        break;
    }
    ctx->pc = reg(ctx, 31);
}
