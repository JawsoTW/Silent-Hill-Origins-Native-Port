// 0x1F99C8 UncaughtException_1F99C8(): std::uncaught_exception: 1 when there is a current exception
// (0x1F8510()+0) whose caught flag (+0x14) is 0, else 0. 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F99C8, UncaughtException_1F99C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    const uint32_t exc = g.ld32(call(rdram, ctx, runtime, 0x1F8510u));
    setReg(ctx, 2, exc);
    uint32_t result = 0;
    if (exc != 0)
    {
        const uint32_t caught = g.ld32(exc + 0x14u);
        setReg(ctx, 2, caught);
        result = caught == 0 ? 1u : 0u;
    }
    setReg(ctx, 3, result);
    setReg64(ctx, 31, g.ld64(sp));
    ret(ctx, result);
}
