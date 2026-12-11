// 0x105588 InitTable_105588(obj, n, x, y): obj->+4 = n, +0x28 = 1, +0xC = x, +0 = y, and +8 and +0x10 = a new
// buffer of n * 12 bytes (func_202490 (0x202490)(n * 12, 2)); returns the buffer
#include "ps2x_decomp.h"

PS2X_DECOMP(0x105588, InitTable_105588, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), n = arg(ctx, 1);
    const uint32_t x = arg(ctx, 2), y = arg(ctx, 3);
    g.st32(obj + 4, n);
    g.st32(obj + 0x28, 1);
    const uint32_t buf = call(rdram, ctx, runtime, 0x202490u, {n * 12, 2});
    g.st32(obj + 0xC, x);
    g.st32(obj, y);
    g.st32(obj + 0x10, buf);
    g.st32(obj + 8, buf);
    retVoid(ctx);
}
