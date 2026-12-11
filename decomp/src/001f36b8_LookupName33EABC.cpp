// 0x1F36B8 LookupName33EABC(key, noDefault): with no table at 0x33EABC returns 0x6A2590. Else looks key up in the
// table's {key, value} pairs (pairs at +4, count at +4 of the header at +0); a set value found is returned; otherwise
// returns 0 if noDefault is set, else 0x6A25B8. Key 0 is never looked up.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F36B8, LookupName33EABC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t key = reg64(ctx, 4);
    const uint32_t table = g.ld32(0x33EABCu);
    if (table == 0)
    {
        ret(ctx, 0x6A2590u);
        return;
    }
    uint32_t value = 0;
    if (key != 0)
    {
        const int32_t count = static_cast<int32_t>(g.ld32(g.ld32(table) + 4u));
        uint32_t pair = g.ld32(table + 4u);
        for (int32_t i = 0; i < count; ++i, pair += 8u)
        {
            if (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(pair)))) == key)
            {
                value = g.ld32(pair + 4u);
                break;
            }
        }
    }
    if (value == 0 && reg64(ctx, 5) == 0)
        value = 0x6A25B8u;
    ret(ctx, value);
}
