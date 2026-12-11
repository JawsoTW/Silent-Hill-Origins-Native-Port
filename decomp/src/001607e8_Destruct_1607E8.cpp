// 0x1607E8 Destruct_1607E8(obj, flags): vtables +0x3C = 0x693530 and +0x34 = 0x693550; rebuilds the list at the word
// 0x338644 (next at +0x44) without obj (the others end up in reverse order); leaves the per-frame list
// (func_1FEC30 (0x1FEC30)(obj + 0x38, 0x6F8880)); frees the arrays +0x50 and +0x6C (OperatorDeleteArray (0x202350))
// where set and clears them; then the base func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1607E8, Destruct_1607E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const uint32_t kHead = 0x338644u;
    g.st32(obj + 0x3C, 0x693530u);
    g.st32(obj + 0x34, 0x693550u);
    uint32_t node = g.ld32(kHead);
    g.st32(kHead, 0);
    while (node != 0)
    {
        const uint32_t next = g.ld32(node + 0x44);
        if (sext(node) != objWhole)
        {
            g.st32(node + 0x44, g.ld32(kHead));
            g.st32(kHead, node);
        }
        node = next;
    }
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    for (const uint32_t off : {0x50u, 0x6Cu})
    {
        if (const uint32_t array = g.ld32(obj + off); array != 0)
        {
            call(rdram, ctx, runtime, 0x202350u, {array});
            g.st32(obj + off, 0);
        }
    }
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
