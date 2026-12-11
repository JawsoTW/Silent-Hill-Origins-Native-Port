// 0x1A0880 CurEntry98Float54(obj): the float at +0x54 of the current 0x98-byte entry (see 0x1A0808); v0 is left
// holding the entry's address, as in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A0880, CurEntry98Float54, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t i = g.ld32(obj + 0x80Cu);
    const uint32_t e = i * 0x98u + g.ld32(g.ld32(obj + 0x804u) + 8u);
    setReg(ctx, 2, e);
    fret(ctx, g.ldf(e + 0x54u));
}
