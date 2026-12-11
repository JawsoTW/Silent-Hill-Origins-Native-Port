// 0x1C6FD8 SetChannel_1C6FD8(obj, index, value): channel index (16 bytes at +0x29C) gets +0x29C = 0, +0x2A8 = value,
// +0x2A4 = 1, and +0x278[index] = value. A zero value also stops it with 0x173510(*(obj +0x264), index). Returns
// obj + index * 4 for a non-zero value. The function list runs this entry on into the next functions; only this
// first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C6FD8, SetChannel_1C6FD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), index = arg(ctx, 1), value = arg(ctx, 2);
    Frame f(ctx, 0x10);
    g.st64(f.at(0u), reg64(ctx, 31));
    const uint32_t channel = obj + (index << 4);
    g.st32(channel + 0x29Cu, 0);
    g.st32(channel + 0x2A8u, value);
    g.st32(channel + 0x2A4u, 1);
    g.st32(obj + (index << 2) + 0x278u, value);
    if (value != 0)
    {
        ret(ctx, obj + (index << 2));
        return;
    }
    call(rdram, ctx, runtime, 0x173510u, {g.ld32(obj + 0x264u), index, 0, obj, index});
    retVoid(ctx);
}
