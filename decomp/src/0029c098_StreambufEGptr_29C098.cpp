// 0x29C098 StreambufEGptr_29C098(sb) (C++ library, streambuf): eGptr() (twin of 0x29BC08): the word at +0x2C while reading from the backup area (_flags & 0x100),
// else the word at +0x8.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C098, StreambufEGptr_29C098, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const bool inBackup = (g.ld32(sb) & 0x100u) != 0;
    return ret(ctx, g.ld32(sb + (inBackup ? 0x2Cu : 0x8u)));
}
