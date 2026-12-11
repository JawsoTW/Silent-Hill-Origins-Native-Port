// 0x10F2D0 CallFindEntry20ByPairUnsetEx_10F2D0(value, value2): buf->+8 = value, then buf->+4 = value2, then
// buf->+0x1C (float) = 1.0f, then *buf = 0, then buf->+0xC = 0, then buf->+0x10 = 0, then buf->+0x14 (float) = 1.0f,
// then buf->+0x18 = 0, then buf->+0x20 = 0, then buf->+0x28 = 0, then buf->+0x24 = 0, then res =
// FindEntry20ByPairUnset (0x10E810)(*0x3382F0, buf), then returns res != 0 ? 1 : 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10F2D0, CallFindEntry20ByPairUnsetEx_10F2D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), value2 = arg(ctx, 1);
    const Frame frame(ctx, 0x40); // its stack frame (buffers the callees fill)
    const uint32_t t1 = g.ld32(0x3382F0u);
    g.st32(frame.at(8), value);
    g.st32(frame.at(4), value2);
    g.stf(frame.at(0x1C), 1.0f);
    g.st32(frame.at(0), 0);
    g.st32(frame.at(0xC), 0);
    g.st32(frame.at(0x10), 0);
    g.stf(frame.at(0x14), 1.0f);
    g.st32(frame.at(0x18), 0);
    g.st32(frame.at(0x20), 0);
    g.st32(frame.at(0x28), 0);
    g.st32(frame.at(0x24), 0);
    const uint32_t res = call(rdram, ctx, runtime, 0x10E810u, {t1, frame.at(0)});
    ret(ctx, res != 0 ? 1u : 0u);
}
