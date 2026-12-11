// 0x1DE530 Call255168With1DE4D8(obj, a, b): 0x255168(obj, 0x1DE4D8 (a callback), &{1, a, b}) with the record on the
// stack (0x30-byte frame: return address at +0x10, s0 at +0x20); returns obj (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DE530, Call255168With1DE4D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    Frame f(ctx, 0x30);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x20), s0[0]);
    g.st64(f.at(0x28), s0[1]);
    g.st32(f.at(4), arg(ctx, 1));
    g.st32(f.at(8), arg(ctx, 2));
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.st32(f.at(0), 1);
    setReg(ctx, 2, 1);
    setReg(ctx, 3, 0x1E0000u);
    setReg(ctx, 5, 0x1DE4D8u);
    setReg(ctx, 6, f.at(0));
    call(rdram, ctx, runtime, 0x255168u);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
