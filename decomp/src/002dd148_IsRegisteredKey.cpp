// 0x2DD148 IsRegisteredKey (key): looks for key in a list of lists: the outer ring starts at gp-0x6FE0 (that address is also its end),
// each outer link at node + 0x10 heads an inner list (first at node + 4, end = node itself, next at +4) whose
// entries point (+8) at objects with the key at +0xC. Returns key when found, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2DD148, IsRegisteredKey, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t outerEnd = reg(ctx, 28) - 0x6FE0u;
    const uint64_t key = reg64(ctx, 4);
    for (uint32_t link = g.ld32(outerEnd); link != outerEnd; link = g.ld32(link))
    {
        const uint32_t innerEnd = link - 0x10;
        for (uint32_t entry = g.ld32(link - 0xC); entry != innerEnd; entry = g.ld32(entry + 4))
        {
            if (sext(g.ld32(g.ld32(entry + 8) + 0xC)) == key)
            {
                setReg64(ctx, 2, key);
                retVoid(ctx);
                return;
            }
        }
    }
    ret(ctx, 0);
}
