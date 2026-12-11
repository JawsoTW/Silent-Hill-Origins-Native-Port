// 0x29F020 FilebufConstructWith(fb, x) (C++ library): like FilebufConstruct (0x29EFB0), then 0x2A2DB0(fb, x) (the
// filebuf(fd) / attach constructor); returns fb.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29F020, FilebufConstructWith, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t fb = arg(ctx, 0), x = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x29B7C0u, {fb, 0});
    g.st32(fb + 0x50u, 0x6AD920u);
    setReg(ctx, 3, 0x6AD920u);
    call(rdram, ctx, runtime, 0x2A2B30u, {fb});
    call(rdram, ctx, runtime, 0x2A2DB0u, {fb, x});
    return ret(ctx, fb);
}
