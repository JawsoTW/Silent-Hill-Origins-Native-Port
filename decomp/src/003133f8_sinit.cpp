// 0x3133F8 sinit (reent): newlib's __sinit: reent->+0x3C = 0x313498 (its cleanup), +0x38 = 1, the three std streams
// (0x313390(reent + 0x1E4 / 0x23C / 0x294, flags 4 / 9 / 0xA, file 0 / 1 / 2, reent)), then the stream list
// (+0x1E0 = the first, +0x1DC = 3, +0x1D8 = 0); returns 3
#include "decomp_d.h"

PS2X_DECOMP(0x3133F8, sinit, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = arg(ctx, 0);
    g.st32(r + 0x3C, 0x313498u);
    g.st32(r + 0x38, 1);
    jal(rdram, ctx, runtime, 0x313390u, {r + 0x1E4, 4u, 0u, r});
    jal(rdram, ctx, runtime, 0x313390u, {r + 0x23C, 9u, 1u, r});
    jal(rdram, ctx, runtime, 0x313390u, {r + 0x294, 0xAu, 2u, r});
    g.st32(r + 0x1E0, r + 0x1E4);
    g.st32(r + 0x1DC, 3);
    g.st32(r + 0x1D8, 0);
    ret(ctx, 3);
}
