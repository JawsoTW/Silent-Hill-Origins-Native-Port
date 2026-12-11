// 0x29C078 StreambufBbase(sb) (C++ library, streambuf): Bbase(): read base or save base: the word at +0xC while reading from the backup area (_flags & 0x100),
// else the word at +0x24.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C078, StreambufBbase, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const bool inBackup = (g.ld32(sb) & 0x100u) != 0;
    return ret(ctx, g.ld32(sb + (inBackup ? 0xCu : 0x24u)));
}
