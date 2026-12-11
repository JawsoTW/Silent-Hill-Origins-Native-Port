// 0x313E20 ReadByte (stream): -1 when 0x313CB8(stream) says there is nothing to read, else takes one byte: count (+4) -= 1,
// returns the byte at the read pointer (+0) and moves it on
#include "decomp_d.h"

PS2X_DECOMP(0x313E20, ReadByte, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x313CB8u, {stream});
    if (reg64(ctx, 2) != 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    const uint32_t count = g.ld32(stream + 4) - 1;
    const uint32_t p = g.ld32(stream);
    g.st32(stream + 4, count);
    const uint32_t byte = g.ld8(p);
    g.st32(stream, p + 1);
    ret(ctx, byte);
}
