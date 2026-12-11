// 0x171FD0 ClearFields_171FD0(obj, value): *obj = value, then obj->+0x28 = 0, then obj->+4 = 0x695800, then memset
// (0x3124F4)(obj + 8, 0, 32), then obj->+0x2C = 0, then obj->+4 = 0x6957D0, then returns obj (64-bit)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x171FD0, ClearFields_171FD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint64_t objWhole = reg64(ctx, 4); // a0, all 64 bits
    g.st32(obj, value);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 4, 0x695800u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 8, 0, 32u});
    g.st32(obj + 0x2C, 0);
    g.st32(obj + 4, 0x6957D0u);
    setReg64(ctx, 2, objWhole); // returns obj (the whole register)
    retVoid(ctx);
}
