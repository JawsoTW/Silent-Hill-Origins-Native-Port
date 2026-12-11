// 0x1F7608 SoftDoubleOp_1F7608(a, b): soft-float double op: unpacks a and b (kept on the stack) with 0x1F7328 into
// records ra, rb, then 0x1F73C8(&ra, &rb, &rc) and returns 0x1F71F8(its result) (packs it). 0x90-byte frame: a at
// +0x60, b +0x68, s0 +0x70, return address +0x80.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F7608, SoftDoubleOp_1F7608, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x90);
    g.st64(f.at(0x60), reg64(ctx, 4));
    g.st64(f.at(0x68), reg64(ctx, 5));
    g.st64(f.at(0x70), reg64(ctx, 16));
    g.st64(f.at(0x80), reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x1F7328u, {f.at(0x60), f.at(0)});
    call(rdram, ctx, runtime, 0x1F7328u, {f.at(0x68), f.at(0x20)});
    call(rdram, ctx, runtime, 0x1F73C8u, {f.at(0), f.at(0x20), f.at(0x40)});
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1F71F8u);
    retVoid(ctx);
}
