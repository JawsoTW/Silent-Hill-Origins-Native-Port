// 0x1F8330 OperatorDeleteArray_1F8330(p): C++ operator delete[]: when p is not 0, frees it (0x315218 free(p)). The code after the return
// path (0x1F8FC8, 0x1F9498, 0x1F9710, 0x1F9618, 0x1F93F0) is the exception landing pad, reached only by unwinding.
// 0x20-byte frame: s0 +0 (saved and restored untouched), ra +0x10.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F8330, OperatorDeleteArray_1F8330, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    g.st64(sp + 0x10u, reg64(ctx, 31));
    g.st64(sp + 0x0u, reg64(ctx, 16));
    if (reg64(ctx, 4) != 0)
        call(rdram, ctx, runtime, 0x315218u); // free(p)
    setReg64(ctx, 31, g.ld64(sp + 0x10u));
    setReg64(ctx, 16, g.ld64(sp + 0x0u));
    retVoid(ctx);
}
