// 0x29C0B8 StreambufGbase_29C0B8(sb) (C++ library, streambuf): Gbase(): save base or read base: the word at +0x24 while reading from the backup area (_flags & 0x100),
// else the word at +0xC.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C0B8, StreambufGbase_29C0B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const bool inBackup = (g.ld32(sb) & 0x100u) != 0;
    return ret(ctx, g.ld32(sb + (inBackup ? 0x24u : 0xCu)));
}
