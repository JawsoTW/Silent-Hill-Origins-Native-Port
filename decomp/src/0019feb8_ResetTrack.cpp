// 0x19FEB8 ResetTrack(obj): clears obj's +0x80C..+0x818 and +0x820..+0x82C, sets +0x830 = -1, +0x834 = 1 and copies
// +0x28 / +0x24 of the record at (obj->+0x804)->+8 to +0x838 / +0x83C. Returns that record.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19FEB8, ResetTrack, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = arg(ctx, 0);
    g.st32(o + 0x838, 0);
    g.st32(o + 0x830, 0xFFFFFFFFu);
    for (uint32_t off : {0x80Cu, 0x810u, 0x814u, 0x818u, 0x820u, 0x824u, 0x828u, 0x82Cu})
        g.st32(o + off, 0);
    const uint32_t src = g.ld32(o + 0x804);
    g.st32(o + 0x838, g.ld32(g.ld32(src + 8) + 0x28));
    const uint32_t rec = g.ld32(src + 8);
    const uint32_t v = g.ld32(rec + 0x24);
    g.st32(o + 0x834, 1);
    g.st32(o + 0x83C, v);
    ret(ctx, rec);
}
