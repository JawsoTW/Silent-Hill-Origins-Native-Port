// 0x1F7BF0 SoftDoubleOp_1F7BF0(a, b): unpacks a and b (64-bit, kept on the stack) with 0x1F7328 into two records,
// then returns 0x1F7AD8(&ra, &rb). (0x70-byte frame: a at +0x40, b +0x48, s0 +0x50, return address +0x60.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F7BF0, SoftDoubleOp_1F7BF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x70);
    g.st64(f.at(0x40), reg64(ctx, 4));
    g.st64(f.at(0x48), reg64(ctx, 5));
    g.st64(f.at(0x50), reg64(ctx, 16));
    g.st64(f.at(0x60), reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x1F7328u, {f.at(0x40), f.at(0)});
    call(rdram, ctx, runtime, 0x1F7328u, {f.at(0x48), f.at(0x20)});
    call(rdram, ctx, runtime, 0x1F7AD8u, {f.at(0), f.at(0x20)});
    retVoid(ctx);
}
