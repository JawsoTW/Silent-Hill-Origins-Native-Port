// 0x1DE6E0 ClearFlag4_1DE6E0(p): clears bit 2 (0x04) of the byte at p+2 when p is set, and returns p.
// (Its funcs2 start 0x1DE6C8 is the previous functions' last stack fixups.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DE6E0, ClearFlag4_1DE6E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    if (p != 0)
        g.st8(p + 2u, static_cast<uint8_t>(g.ld8(p + 2u) & 0xFBu));
    setReg64(ctx, 2, reg64(ctx, 4)); // the whole register
    retVoid(ctx);
}
