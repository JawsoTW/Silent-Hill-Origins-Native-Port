// 0x1F3FA0 FindNodeByName(node, name, wanted): searches a tree (first child +0x1C, next sibling +0x24) depth first.
// A node is the answer when the name compare in the word at 0x7310B8 (RwEngineInstance), cmp(name, node+0 word),
// gives 0, wanted is set and its kind (+0xC) is not 2. Returns the first such node, or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F3FA0, FindNodeByName, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t node64 = reg64(ctx, 4), name = reg64(ctx, 5), wanted = reg64(ctx, 6);
    const uint32_t node = static_cast<uint32_t>(node64);
    const uint32_t cmp = g.ld32(0x7310B8u);
    setReg(ctx, 2, cmp);
    setReg(ctx, 3, 0x730000u);
    setReg64(ctx, 4, name);
    setReg(ctx, 5, g.ld32(node));
    call(rdram, ctx, runtime, cmp);
    uint64_t found = 0;
    if (reg64(ctx, 2) == 0 && wanted != 0 && (g.ld32(node + 0xCu) ^ 2u) != 0)
        found = node64;
    uint32_t child = g.ld32(node + 0x1Cu);
    while (found == 0 && child != 0)
    {
        setReg(ctx, 4, child);
        setReg64(ctx, 5, name);
        setReg64(ctx, 6, wanted);
        call(rdram, ctx, runtime, 0x1F3FA0u);
        found = reg64(ctx, 2);
        child = g.ld32(child + 0x24u);
    }
    setReg64(ctx, 2, found);
    retVoid(ctx);
}
