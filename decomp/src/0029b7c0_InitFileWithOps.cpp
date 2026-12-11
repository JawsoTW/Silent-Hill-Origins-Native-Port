// 0x29B7C0 InitFileWithOps(file): file+0x50 = 0x6AD9B0 (an ops table), then 0x29D058 InitFile(file). Returns file.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B7C0, InitFileWithOps, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t file = arg(ctx, 0);
    g.st32(file + 0x50, 0x6AD9B0u);
    call(rdram, ctx, runtime, 0x29D058u, {file});
    ret(ctx, file);
}
