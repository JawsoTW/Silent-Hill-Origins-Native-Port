// 0x1846F0 Destruct_1846F0(obj, flags): vtables +0x3C = 0x698290, +0x48 = 0x698170, +0x84 = 0x698130, +0x314 =
// 0x698118, +0x34 = 0x6982B0; func_1FEC30 (0x1FEC30)(obj + 0x38, 0x6F8880); then the base func_11FF30 (0x11FF30)(obj,
// flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1846F0, Destruct_1846F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x3C, 0x698290u);
    g.st32(obj + 0x48, 0x698170u);
    g.st32(obj + 0x84, 0x698130u);
    g.st32(obj + 0x314, 0x698118u);
    g.st32(obj + 0x34, 0x6982B0u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x11FF30u);
    retVoid(ctx);
}
