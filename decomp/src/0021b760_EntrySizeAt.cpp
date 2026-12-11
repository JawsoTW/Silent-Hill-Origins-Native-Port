// 0x21B760 EntrySizeAt(table, offset): with e = word table+offset: -1 when e is 0, else (word e+0x2C) * 8 + 0x30.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21B760, EntrySizeAt, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // the entry may be anywhere (scratchpad, registers)
    const uint32_t entry = g.ld32(arg(ctx, 0) + arg(ctx, 1));
    setReg(ctx, 4, entry);
    if (entry == 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    ret(ctx, (g.ld32(entry + 0x2Cu) << 3) + 0x30u);
}
