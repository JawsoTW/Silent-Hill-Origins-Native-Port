// 0x1D3098 StartState13_339B5C(a, b): for the object o at (word at 0x339B5C): the words at 0x339B6C = b and 0x339B68
// = a, o+4 = 13, then o's method at (o+8)+0x64 (this-offset the s16 at +0x60) with (o + offset, o) (o read again).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D3098, StartState13_339B5C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kCurrent = 0x339B5Cu;
    const uint32_t o = g.ld32(kCurrent);
    setReg(ctx, 7, o);
    setReg(ctx, 8, 0x340000u);
    setReg(ctx, 6, 0x340000u);
    g.st32(0x339B6Cu, arg(ctx, 1));
    g.st32(0x339B68u, arg(ctx, 0));
    g.st32(o + 4u, 13);
    const uint32_t cur = g.ld32(kCurrent);
    const uint32_t cls = g.ld32(cur + 8u);
    setReg(ctx, 5, cur);
    setReg(ctx, 2, cls);
    setReg(ctx, 4, cur + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(cls + 0x60u)))));
    call(rdram, ctx, runtime, g.ld32(cls + 0x64u));
    retVoid(ctx);
}
