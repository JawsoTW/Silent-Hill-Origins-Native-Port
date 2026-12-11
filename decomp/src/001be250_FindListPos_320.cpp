// 0x1BE250 FindListPos_320(obj): key = word obj+0x308 + 4 * (word at obj+0x2AC) (read again for each node); walks
// the list at (word at obj+0x2DC)+4 (nodes {value, next}) and sets obj+0x320 = how many nodes come before the one
// whose value is key, or 0 if key is 0 or not found. v0 is left as the game leaves it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BE250, FindListPos_320, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t idx = g.ld32(obj + 0x2ACu);
    uint32_t v0 = obj + (idx << 2);
    const uint32_t key = g.ld32(v0 + 0x308u);
    uint32_t pos = 0;
    bool found = false;
    if (key != 0)
    {
        v0 = g.ld32(obj + 0x2DCu);
        uint32_t node = g.ld32(v0 + 4u);
        if (node != 0)
        {
            v0 = g.ld32(node);
            if (key == v0)
                found = true;
            else
            {
                uint32_t next = g.ld32(node + 4u);
                for (;;)
                {
                    ++pos;
                    node = next;
                    if (next == 0)
                        break;
                    v0 = obj + (idx << 2);
                    const uint32_t val = g.ld32(next);
                    const uint32_t k = g.ld32(v0 + 0x308u);
                    if (k == val)
                    {
                        found = true;
                        break;
                    }
                    next = g.ld32(node + 4u);
                }
            }
        }
    }
    g.st32(obj + 0x320u, found ? pos : 0u);
    ret(ctx, v0);
}
