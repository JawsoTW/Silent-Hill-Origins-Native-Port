// 0x1FEE80 StaticInit_701A70(initialize, priority): gcc's static initialization for priority 0xFFFF: the five
// references at 0x701A70-0x701A90 {+0 word, +4 and +6 shorts} are cleared, and the 64 handles of 0x38 bytes at
// 0x701A98 set to {0, 0, 0, +0xC = 1, +0x10 short 0xFFFF, the rest of their words 0}; then an empty delay loop.
// v0 is what the game leaves: -2 after the loop, else 0xFFFF.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FEE80, StaticInit_701A70, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 5) != 0xFFFFu || reg64(ctx, 4) == 0)
    {
        ret(ctx, 0xFFFFu);
        return;
    }
    static const uint32_t kRefs[5] = {0x701A70u, 0x701A78u, 0x701A80u, 0x701A88u, 0x701A90u};
    for (uint32_t ref : kRefs)
    {
        g.st32(ref + 0x0u, 0);
        g.st16(ref + 0x6u, 0);
    }
    for (uint32_t ref : kRefs)
        g.st16(ref + 0x4u, 0);
    for (uint32_t i = 0, handle = 0x701A98u; i < 64; ++i, handle += 0x38u)
    {
        g.st32(handle + 0x0u, 0);
        g.st32(handle + 0x4u, 0);
        g.st32(handle + 0x8u, 0);
        g.st32(handle + 0xCu, 1);
        g.st16(handle + 0x10u, 0xFFFFu);
        g.st32(handle + 0x14u, 0);
        g.st32(handle + 0x18u, 0);
        for (uint32_t o = 0x24u; o <= 0x34u; o += 4u)
            g.st32(handle + o, 0);
    }
    // the game's registers after its loops (a1 = 0xFFFF and a0 = -1 are what it leaves too)
    setReg(ctx, 4, 0xFFFFFFFFu);
    setReg(ctx, 5, 0xFFFFu);
    ret(ctx, 0xFFFFFFFEu);
}
