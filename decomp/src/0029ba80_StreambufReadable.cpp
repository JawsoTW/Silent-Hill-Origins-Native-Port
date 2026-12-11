// 0x29BA80 StreambufReadable(holder) (C++ library, libio): 1 unless the streambuf the holder points to (+0) has _IO_NO_READS (0x4) set
// in its _flags.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BA80, StreambufReadable, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = g.ld32(arg(ctx, 0));
    setReg(ctx, 3, sb);
    const int32_t flags = static_cast<int32_t>(g.ld32(sb));
    return ret(ctx, (static_cast<uint32_t>(flags >> 2) ^ 1u) & 1u);
}
