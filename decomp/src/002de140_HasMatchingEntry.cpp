// 0x2DE140 HasMatchingEntry (set, key): whether one of set's entries (count +0x24, pointers at +0x28) has key's type (+0xC halfword = entry
// +4), key's address (+0) inside the entry's range (+8 .. +0xC), 0x2DF450(key->+4, entry->+0) == 0 and the same bit 0 in
// key->+0x18 and entry->+0x10; an empty set also gives 1
#include "decomp_d.h"

PS2X_DECOMP(0x2DE140, HasMatchingEntry, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t set = arg(ctx, 0), key = arg(ctx, 1);
    const uint32_t count = g.ld32(set + 0x24);
    if (count == 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t list = g.ld32(set + 0x28);
    for (uint32_t i = 0; i < count; i++)
    {
        const uint32_t e = g.ld32(list + i * 4);
        if (g.ld16(key + 0xC) != g.ld16(e + 4))
            continue;
        const uint32_t at = g.ld32(key);
        if (at < g.ld32(e + 8) || g.ld32(e + 0xC) < at)
            continue;
        setReg(ctx, 4, g.ld32(key + 4));
        setReg(ctx, 5, g.ld32(e));
        jal(rdram, ctx, runtime, 0x2DF450u);
        if (reg64(ctx, 2) != 0)
            continue;
        if (((g.ld8(e + 0x10) ^ g.ld8(key + 0x18)) & 1) == 0)
        {
            ret(ctx, 1);
            return;
        }
    }
    ret(ctx, 0);
}
