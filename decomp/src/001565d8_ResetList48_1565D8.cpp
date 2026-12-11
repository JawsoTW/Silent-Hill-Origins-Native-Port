// 0x1565D8 ResetList48_1565D8(obj): clears 0x14 bytes at +0x88 (memset (0x3124F4)); picks the list obj->+0x48 by
// obj->+0x44 (0: the word 0x338B2C + 0x3C, 1: + 0x4C, else it stays); +0x9C = the list's first word; then
// func_155300 (0x155300)(obj, FindCurrentInList48 (0x155240)(obj))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1565D8, ResetList48_1565D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x88, 0, 0x14});
    const uint32_t kind = g.ld32(obj + 0x44);
    const uint32_t base = g.ld32(0x338B2Cu);
    if (kind == 0)
        g.st32(obj + 0x48, base + 0x3C);
    else if (kind == 1)
        g.st32(obj + 0x48, base + 0x4C);
    const uint32_t list = g.ld32(obj + 0x48);
    g.st32(obj + 0x9C, g.ld32(list));
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x155240u);
    setReg64(ctx, 5, reg64(ctx, 2));
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x155300u);
    retVoid(ctx);
}
