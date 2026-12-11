// 0x158F98 UnlinkAndDelete_158F98(obj, flags): takes obj out of the list at the word 0x338620 (node +0 = next; the
// list is rebuilt in reverse order without it), frees obj->+8 (func_202350 (0x202350)) when set, and obj itself
// (func_2022E0 (0x2022E0)) when flags bit 0 is set
#include "ps2x_decomp.h"

PS2X_DECOMP(0x158F98, UnlinkAndDelete_158F98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const uint32_t flags = arg(ctx, 1);
    const uint32_t list = 0x338620u;
    uint32_t node = g.ld32(list);
    g.st32(list, 0);
    while (node != 0)
    {
        const uint32_t next = g.ld32(node);
        if (sext(node) != objWhole)
        {
            g.st32(node, g.ld32(list));
            g.st32(list, node);
        }
        node = next;
    }
    const uint32_t buffer = g.ld32(obj + 8);
    if (buffer != 0)
        call(rdram, ctx, runtime, 0x202350u, {buffer});
    setReg(ctx, 2, flags & 1u);
    if (flags & 1u)
    {
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x2022E0u);
    }
    retVoid(ctx);
}
