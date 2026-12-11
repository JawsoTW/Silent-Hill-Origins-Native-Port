// 0x199690 NewChild_199690(parent, a, b, c, d): allocates 0x19C bytes (func_2023C0 (0x2023C0)(0x19C, 2)) and
// constructs it with func_198198 (0x198198)(it, a, b, c, d, parent + 0x10, parent); parent->+0xC = the result,
// which is returned
#include "ps2x_decomp.h"

PS2X_DECOMP(0x199690, NewChild_199690, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t parent = reg64(ctx, 4), a = reg64(ctx, 5), b = reg64(ctx, 6), c = reg64(ctx, 7), d = reg64(ctx, 8);
    call(rdram, ctx, runtime, 0x2023C0u, {0x19C, 2});
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg64(ctx, 5, a);
    setReg64(ctx, 6, b);
    setReg64(ctx, 7, c);
    setReg64(ctx, 8, d);
    setReg(ctx, 9, static_cast<uint32_t>(parent) + 0x10);
    setReg64(ctx, 10, parent);
    const uint32_t child = call(rdram, ctx, runtime, 0x198198u);
    g.st32(static_cast<uint32_t>(parent) + 0xC, child);
    retVoid(ctx);
}
