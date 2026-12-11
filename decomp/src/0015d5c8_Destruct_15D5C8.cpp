// 0x15D5C8 Destruct_15D5C8(obj, flags): vtables +0x34 = 0x693198 and +0x3C = 0x693178; clears the word 0x338638 when
// it is obj; leaves the per-frame list (func_1FEC30 (0x1FEC30)(obj + 0x38, 0x6F8880)); moves every node of the list
// +0x228 (next at +0) to the free list +0x224, releasing each one's item +8 (func_164248 (0x164248)(the word
// 0x338668, item)); then the base func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15D5C8, Destruct_15D5C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x34, 0x693198u);
    g.st32(obj + 0x3C, 0x693178u);
    if (sext(g.ld32(0x338638u)) == objWhole)
        g.st32(0x338638u, 0);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    while (g.ld32(obj + 0x228) != 0)
    {
        const uint32_t node = g.ld32(obj + 0x228);
        g.st32(obj + 0x228, g.ld32(node));
        call(rdram, ctx, runtime, 0x164248u, {g.ld32(0x338668u), g.ld32(node + 8)});
        g.st32(node, g.ld32(obj + 0x224));
        g.st32(obj + 0x224, node);
    }
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
