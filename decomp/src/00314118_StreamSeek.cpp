// 0x314118 StreamSeek (stream, offset, whence): newlib __sseek: r = 0x31F618(stream->reent (+0x54), stream->file (+0xE), offset,
// whence); -1 clears __SOFF (0x1000) in the flags (+0xC), else the offset (+0x50) = r and __SOFF is set; returns r
#include "decomp_d.h"

PS2X_DECOMP(0x314118, StreamSeek, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0), offset = arg(ctx, 1), whence = arg(ctx, 2);
    const uint32_t file = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(stream + 0xE))));
    const uint32_t r = jal(rdram, ctx, runtime, 0x31F618u, {g.ld32(stream + 0x54), file, offset, whence});
    const uint64_t r64 = reg64(ctx, 2);
    uint16_t flags = g.ld16(stream + 0xC);
    if (r64 == ~0ull)
        flags &= 0xEFFF;
    else
    {
        g.st32(stream + 0x50, r);
        flags |= 0x1000;
    }
    g.st16(stream + 0xC, flags);
    setReg64(ctx, 2, r64);
    retVoid(ctx);
}
