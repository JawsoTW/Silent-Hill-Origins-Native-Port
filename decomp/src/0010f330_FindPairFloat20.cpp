// 0x10F330 FindPairFloat20(a, b): FindEntry20ByPairUnset (0x10E810)(the word at 0x3382F0, a 0x2C-byte
// key on the stack: +4 = b, +8 = a, +0x14 = +0x1C = 1.0, the rest 0); returns what it returns, f0 = its +0x20
// (float) when that is non-zero (all 64 bits), else 0.0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10F330, FindPairFloat20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t list = g.ld32(0x3382F0u);
    g.st32(frame.at(8), a);
    g.st32(frame.at(4), b);
    g.stf(frame.at(0x1C), 1.0f);
    g.stf(frame.at(0x14), 1.0f);
    g.st32(frame.at(0), 0);
    g.st32(frame.at(0xC), 0);
    g.st32(frame.at(0x10), 0);
    g.st32(frame.at(0x18), 0);
    g.st32(frame.at(0x20), 0);
    g.st32(frame.at(0x28), 0);
    g.st32(frame.at(0x24), 0);
    const uint32_t found = call(rdram, ctx, runtime, 0x10E810u, {list, frame.at(0)});
    ctx->f[0] = reg64(ctx, 2) != 0 ? g.ldf(found + 0x20) : 0.0f;
    retVoid(ctx);
}
