// 0x314030 StreamRead (stream, buf, n): newlib __sread: r = 0x31F678(stream->reent (+0x54), stream->file (+0xE), buf, n); on
// error clears __SOFF (0x1000) in the flags (+0xC), else the offset (+0x50) += r; returns r
#include "decomp_d.h"

PS2X_DECOMP(0x314030, StreamRead, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0), buf = arg(ctx, 1), n = arg(ctx, 2);
    const uint32_t file = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(stream + 0xE))));
    const int32_t r = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x31F678u, {g.ld32(stream + 0x54), file, buf, n}));
    if (r < 0)
        g.st16(stream + 0xC, static_cast<uint16_t>(g.ld16(stream + 0xC) & 0xEFFFu));
    else
        g.st32(stream + 0x50, g.ld32(stream + 0x50) + static_cast<uint32_t>(r));
    ret(ctx, static_cast<uint32_t>(r));
}
