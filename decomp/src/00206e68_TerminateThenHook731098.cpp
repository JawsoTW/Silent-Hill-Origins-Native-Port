// 0x206E68 TerminateThenHook731098(buf, b, n): buf[n - 1] = 0, then the function pointer at 0x731098 with
// (buf, b, n).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x206E68, TerminateThenHook731098, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st8(arg(ctx, 2) + arg(ctx, 0) - 1u, 0);
    const uint32_t fn = g.ld32(0x731098u);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
