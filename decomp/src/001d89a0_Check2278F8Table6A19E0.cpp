// 0x1D89A0 Check2278F8Table6A19E0(): for the 2 entries {a, b, c} (12 bytes each) of the table at 0x6A19E0,
// 0x2278F8(c, a, b); returns 1 if none returned 0, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D89A0, Check2278F8Table6A19E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t ok = 1;
    for (uint32_t e = 0x6A19E0u; e < 0x6A19F8u; e += 0xCu)
    {
        call(rdram, ctx, runtime, 0x2278F8u, {g.ld32(e + 8u), g.ld32(e), g.ld32(e + 4u)});
        if (reg64(ctx, 2) == 0)
            ok = 0;
    }
    ret(ctx, ok);
}
