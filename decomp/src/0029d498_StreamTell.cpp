// 0x29D498 StreamTell(stream): the position in stream->+4's buffer: stream->+8 - (buf->+4 - (buf->+0 & 0x100 ?
// buf->+8 : buf->+0xC)); -1 if there is no buffer.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29D498, StreamTell, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0);
    const uint32_t buf = g.ld32(stream + 4);
    if (buf == 0)
        return ret(ctx, 0xFFFFFFFFu);
    const uint32_t start = (g.ld32(buf) & 0x100u) ? g.ld32(buf + 8) : g.ld32(buf + 0xC);
    const uint32_t ahead = g.ld32(buf + 4) - start;
    ret(ctx, g.ld32(stream + 8) - ahead);
}
