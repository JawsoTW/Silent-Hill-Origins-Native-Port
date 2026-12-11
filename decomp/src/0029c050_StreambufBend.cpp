// 0x29C050 StreambufBend(sb) (C++ library, streambuf): Bend(): read end or save end: the word at +0x8 while reading from the backup area (_flags & 0x100),
// else the word at +0x2C.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C050, StreambufBend, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const bool inBackup = (g.ld32(sb) & 0x100u) != 0;
    return ret(ctx, g.ld32(sb + (inBackup ? 0x8u : 0x2Cu)));
}
