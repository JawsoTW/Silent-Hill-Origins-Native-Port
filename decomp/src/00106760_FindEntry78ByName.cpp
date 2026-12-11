// 0x106760 FindEntry78ByName(tab, name): -1 for no name (all 64 bits) or an empty table; h = IdHash
// (0x197100)(name, 0x30); returns the index of the first of the tab->+0 entries at tab + 4 (0x78 bytes each, the
// name at +0, its hash at +0x30, compared as whole 64-bit registers) with that hash and StrEqualNoCase (0x1971A0)(
// entry, name) non-zero (all 64 bits); else -1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x106760, FindEntry78ByName, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tab = arg(ctx, 0);
    const uint64_t nameWhole = reg64(ctx, 5);
    if (nameWhole == 0 || g.ld32(tab) == 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    setReg64(ctx, 4, nameWhole);
    setReg(ctx, 5, 0x30u);
    call(rdram, ctx, runtime, 0x197100u);
    const uint64_t h = reg64(ctx, 2);
    uint32_t e = tab + 4;
    for (uint32_t i = 0; i < g.ld32(tab); ++i, e += 0x78)
    {
        if (sext(g.ld32(e + 0x30)) != h)
            continue;
        setReg(ctx, 4, e);
        setReg64(ctx, 5, nameWhole);
        call(rdram, ctx, runtime, 0x1971A0u);
        if (reg64(ctx, 2) != 0)
        {
            ret(ctx, i);
            return;
        }
    }
    ret(ctx, 0xFFFFFFFFu);
}
