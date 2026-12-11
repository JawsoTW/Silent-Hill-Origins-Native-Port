// 0x25B880 MatchObjectCallback(object, search): a for-each callback: when search+0 holds object, search+4 = 1 and
// 0 is returned (stop); otherwise object (go on). The compare is of whole registers, as the game's beq: the word
// sign-extended against all 64 bits of a0, and the result is a0 whole.
// Reached only through a pointer; its funcs2 entry 0x25B878 starts with two dead instructions of the function before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25B880, MatchObjectCallback, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4);
    const uint32_t search = reg(ctx, 5);
    if (sext(g.ld32(search)) == object)
    {
        g.st32(search + 4u, 1);
        setReg(ctx, 2, 0);
    }
    else
        setReg64(ctx, 2, object);
    retVoid(ctx);
}
