// 0x103208 IsListed338280(key): walks the list at (*0x338280)->+8 (entries {key +0, next +4}, 0-ended)
// for one whose key is key (compared as whole 64-bit registers); returns 1 if found and key is not 0, else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x103208, IsListed338280, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t key = reg64(ctx, 4);
    bool found = false;
    for (uint32_t e = g.ld32(g.ld32(0x338280u) + 8); e != 0; e = g.ld32(e + 4))
    {
        if (sext(g.ld32(e)) == key)
        {
            found = true;
            break;
        }
    }
    ret(ctx, found && key != 0 ? 1u : 0u);
}
