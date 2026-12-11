// 0x2F7FF0 Query324BB8 (): 0x324BB8(0x7256C0, 0x80001363, 0, 0x7257C0, t0 = 0x90, t1 = 0x7257C0, t2 = 0x90, t3 = 0) with a 0 at
// the bottom of a 0x30-byte stack frame; returns the word at 0x7257C0
#include "decomp_d.h"

PS2X_DECOMP(0x2F7FF0, Query324BB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    g.st32(frame.at(0), 0);
    setReg(ctx, 8, 0x90u);
    setReg(ctx, 9, 0x7257C0u);
    setReg(ctx, 10, 0x90u);
    setReg(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x324BB8u, {0x7256C0u, 0x80001363u, 0u, 0x7257C0u});
    ret(ctx, g.ld32(0x7257C0u));
}
