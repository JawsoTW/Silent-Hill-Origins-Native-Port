// 0x1AAF90 Clear20Then1AAFD0(a, b, ...): 12 zero bytes (built on the stack) go to b+0x20, then 0x1AAFD0(a, b, ...).
// (0x20-byte frame: the zeros at +0, the return address at +0x10.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AAF90, Clear20Then1AAFD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.st32(f.at(0), 0);
    g.st32(f.at(4), 0);
    g.st32(f.at(8), 0);
    const uint32_t b = arg(ctx, 1);
    g.st32(b + 0x20u, 0);
    g.st32(b + 0x24u, 0);
    g.st32(b + 0x28u, 0);
    call(rdram, ctx, runtime, 0x1AAFD0u);
    retVoid(ctx);
}
