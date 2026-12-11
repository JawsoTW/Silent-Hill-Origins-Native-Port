// 0x189160 Construct_189160(obj): the same as Construct_1890B8 (0x1890B8) on the other base Call1883B8Ex_188320
// (0x188320): member +0x40 (func_13C168 (0x13C168)), vtables +0x7C = 0x698BA0, +0x30 = 0x698C08, +0x74 = 0x698BC0,
// refs +0x84 / +0x8C / +0x94 cleared, the flags and +0 = obj->+0x80 + 0x10; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x189160, Construct_189160, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x188320u);
    call(rdram, ctx, runtime, 0x13C168u, {obj + 0x40});
    g.st32(obj + 0x7C, 0x698BA0u);
    g.st32(obj + 0x30, 0x698C08u);
    g.st32(obj + 0x74, 0x698BC0u);
    for (const uint32_t ref : {0x84u, 0x8Cu, 0x94u})
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + ref});
    for (const uint32_t zero : {0x9Cu, 0xA0u, 0xA8u, 0xB0u, 0xB8u})
        g.st32(obj + zero, 0);
    for (const uint32_t one : {0xA4u, 0xACu, 0xB4u})
        g.st32(obj + one, 1);
    g.st32(obj, g.ld32(obj + 0x80) + 0x10);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
