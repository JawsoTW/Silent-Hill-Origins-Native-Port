// 0x2DDAC0 SameRecord2DDAC0 (a, b): 1 when the two records match: same 16-byte key at +4 (0x2DF450), same +0, same 16-bit +0xC
// and the same byte +0x18 apart from bit 2; else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2DDAC0, SameRecord2DDAC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    if (jal(rdram, ctx, runtime, 0x2DF450u, {g.ld32(a + 4), g.ld32(b + 4)}) != 0 || g.ld32(a) != g.ld32(b) ||
        g.ld16(a + 0xC) != g.ld16(b + 0xC))
    {
        ret(ctx, 0);
        return;
    }
    ret(ctx, (g.ld8(a + 0x18) & 0xFDu) == (g.ld8(b + 0x18) & 0xFDu) ? 1u : 0u);
}
