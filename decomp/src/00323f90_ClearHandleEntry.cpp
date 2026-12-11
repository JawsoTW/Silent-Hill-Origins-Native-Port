// 0x323F90 ClearHandleEntry(h): zeroes the first word of h's 12-byte entry and returns its address: h >= 0 in the
// table at *0x72A02C, h < 0 (bit 31 dropped) in the table at *0x72A024.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x323F90, ClearHandleEntry, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int32_t h = static_cast<int32_t>(arg(ctx, 0));
    uint32_t e;
    if (h >= 0)
        e = static_cast<uint32_t>(h) * 0xCu + g.ld32(0x72A02Cu);
    else
        e = (static_cast<uint32_t>(h) & 0x7FFFFFFFu) * 0xCu + g.ld32(0x72A024u);
    g.st32(e, 0);
    ret(ctx, e);
}
