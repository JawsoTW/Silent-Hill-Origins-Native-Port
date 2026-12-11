// 0x2F82E8 Query324BB8With (x): the word at 0x7257C4 = x, then 0x324BB8(0x7256C0, 0x80001304, 0, 0x7257C0, t0 = 0x90, t1 = 0x7257C0,
// t2 = 0x90, t3 = 0) with a 0 at the bottom of a 0x30-byte frame; returns the word at 0x7257C0, or on failure
// 0x2F87C8(0x6B02C0) and 0
#include "decomp_d.h"

PS2X_DECOMP(0x2F82E8, Query324BB8With, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    g.st32(0x7257C4u, arg(ctx, 0));
    g.st32(frame.at(0), 0);
    setReg(ctx, 8, 0x90u);
    setReg(ctx, 9, 0x7257C0u);
    setReg(ctx, 10, 0x90u);
    setReg(ctx, 11, 0);
    const uint32_t r = jal(rdram, ctx, runtime, 0x324BB8u, {0x7256C0u, 0x80001304u, 0u, 0x7257C0u});
    if (static_cast<int32_t>(r) >= 0)
    {
        ret(ctx, g.ld32(0x7257C0u));
        return;
    }
    jal(rdram, ctx, runtime, 0x2F87C8u, {0x6B02C0u});
    ret(ctx, 0);
}
