// 0x1947B0 Construct1947B0(obj): sets up obj: +0 = 1, +4 = 0x699A40 (0x6A35D0 first), +0x24 = 0x68F7A8,
// +0x38 = 0x699A60 (0x6A32D0 first), the words +8 .. +0x34 0; ClearRef (0x1FEF98) on obj + 0x90, 0x98, 0xA0, 0xA8,
// the 16 at 0xB0 .. 0x128 and 0x130; the floats +0x3C .. +0x4C 0.0; memset (0x3124F4)(obj + 0x50, 0, 0x40); returns
// obj (the whole register)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1947B0, Construct1947B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4);
    g.st32(obj + 4, 0x6A35D0u);
    g.st32(obj + 0, 1);
    g.st32(obj + 0x38, 0x6A32D0u);
    for (uint32_t off : {0x08u, 0x14u, 0x0Cu, 0x10u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x24, 0x68F7A8u);
    for (uint32_t off : {0x18u, 0x20u, 0x1Cu, 0x28u, 0x34u, 0x2Cu, 0x30u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x38, 0x699A60u);
    g.st32(obj + 4, 0x699A40u);
    for (uint32_t off : {0x90u, 0x98u, 0xA0u, 0xA8u})
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + off});
    for (uint32_t off = 0xB0u; off <= 0x128u; off += 8)
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + off});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x130});
    for (uint32_t off : {0x4Cu, 0x40u, 0x3Cu, 0x48u, 0x44u})
        g.stf(obj + off, 0.0f);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x50, 0, 0x40});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
