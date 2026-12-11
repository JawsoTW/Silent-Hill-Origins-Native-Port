// 0x297618 StreamAttachFile(stream, name) (game file stream): opens the file (0x2972D0(name) gives its handle),
// waits until the stream is idle (0x297258), stores the handle at +0x30 unless that word is -1, clears
// +0x20 and sets the flags (+0) to (flags & ~0xC) | 0x105; returns the new flags.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x297618, StreamAttachFile, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const uint32_t handle = call(rdram, ctx, runtime, 0x2972D0u, {arg(ctx, 1)});
    call(rdram, ctx, runtime, 0x297258u, {stream});
    if (g.ld32(stream + 0x30u) != 0xFFFFFFFFu)
        g.st32(stream + 0x30u, handle);
    g.st32(stream + 0x20u, 0);
    const uint32_t flags = (g.ld32(stream) & ~0xCu) | 0x105u;
    g.st32(stream, flags);
    return ret(ctx, flags);
}
