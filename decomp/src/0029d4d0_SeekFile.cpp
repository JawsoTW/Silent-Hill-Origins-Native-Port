// 0x29D4D0 SeekFile(id, req): when req->+4 is the file id: offset = req->+8; a negative one is taken from the file end
// (+8), with the swap-buffer mode on (0x29C6D0 SwapBuffersOn when bit 8 of the file flags is clear), else from the
// start (+0xC) with it off (0x29C698 SwapBuffersOff when the bit is set); file+4 = base + offset and returns 0. Returns
// -1 for another id.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29D4D0, SeekFile, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t req = arg(ctx, 1), file = g.ld32(req + 4);
    if (sext(file) != reg64(ctx, 4))
        return ret(ctx, 0xFFFFFFFFu);
    uint32_t off = g.ld32(req + 8);
    const uint32_t flags = g.ld32(file);
    uint32_t base;
    if (static_cast<int32_t>(off) < 0)
    {
        if ((flags & 0x100) == 0)
        {
            call(rdram, ctx, runtime, 0x29C6D0u, {file});
            off = g.ld32(req + 8);
        }
        base = g.ld32(file + 8);
    }
    else
    {
        if ((flags & 0x100) != 0)
        {
            call(rdram, ctx, runtime, 0x29C698u, {file});
            off = g.ld32(req + 8);
        }
        base = g.ld32(file + 0xC);
    }
    g.st32(file + 4, base + off);
    ret(ctx, 0);
}
