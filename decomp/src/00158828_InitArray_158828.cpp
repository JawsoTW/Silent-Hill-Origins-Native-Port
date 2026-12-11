// 0x158828 InitArray_158828(obj, x, n): obj->+8 = a zeroed array of n 32-byte entries (func_202490 (0x202490)(n <<
// 5, 2), memset (0x3124F4)), obj->+4 = func_159020 (0x159020)(x, n), obj->+0 = 0; returns obj. (The game first
// counts n down in an empty loop; it changes nothing that stays.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x158828, InitArray_158828, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), x = reg64(ctx, 5), n = reg64(ctx, 6);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x202490u, {static_cast<uint32_t>(n) << 5, 2});
    const uint64_t array = reg64(ctx, 2);
    g.st32(obj + 8, static_cast<uint32_t>(array));
    setReg64(ctx, 4, array);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, static_cast<uint32_t>(n) << 5);
    call(rdram, ctx, runtime, 0x3124F4u);
    setReg64(ctx, 4, x);
    setReg64(ctx, 5, n);
    call(rdram, ctx, runtime, 0x159020u);
    g.st32(obj + 4, reg(ctx, 2));
    g.st32(obj, 0);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
