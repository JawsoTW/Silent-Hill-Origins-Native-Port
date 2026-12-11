// 0x1F83A8 Call202160_1F83A8(...): calls 0x202160 with the arguments as they are and returns what it returns. The
// code after the return path (0x1F8FC8, 0x1F9498, 0x1FAB00, 0x1F9710, 0x1F9618, 0x1F93F0) is the exception landing
// pad, reached only by unwinding. 0x30-byte frame: s0 +0x10 (saved and restored untouched), ra +0x20.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F83A8, Call202160_1F83A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x30);
    const uint32_t sp = f.at(0);
    g.st64(sp + 0x20u, reg64(ctx, 31));
    g.st64(sp + 0x10u, reg64(ctx, 16));
    call(rdram, ctx, runtime, 0x202160u);
    setReg64(ctx, 31, g.ld64(sp + 0x20u));
    setReg64(ctx, 16, g.ld64(sp + 0x10u));
    retVoid(ctx);
}
