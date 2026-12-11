// 0x1F8120 Call1F7EB8Packed(a, b, c, d): 0x1F7EB8(&{a, b, c, d}) with the record on the stack (0x20-byte frame,
// the return address saved at +0x10).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F8120, Call1F7EB8Packed, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st32(f.at(0), arg(ctx, 0));
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.st32(f.at(4), arg(ctx, 1));
    g.st32(f.at(8), arg(ctx, 2));
    g.st32(f.at(0xC), arg(ctx, 3));
    call(rdram, ctx, runtime, 0x1F7EB8u, {f.at(0)});
    retVoid(ctx);
}
