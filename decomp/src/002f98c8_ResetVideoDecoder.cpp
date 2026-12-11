// 0x2F98C8 ResetVideoDecoder (player): clears the decoder ([player +0x40]: +0x878 error, +0, +4, +8, +0xC0, +0x98 = -1) and the
// player's +8, resets the IPU side (0x2F8F48), clears +0x858 and +0x128 and sets the IPU control's bit 23; returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2F98C8, ResetVideoDecoder, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t player = arg(ctx, 0), dec = g.ld32(player + 0x40);
    g.st32(dec + 0x878, 0);
    g.st32(dec, 0);
    g.st32(dec + 4, 0);
    g.st32(dec + 8, 0);
    g.st32(player + 8, 0);
    g.st32(dec + 0xC0, 0);
    g.st32(dec + 0x98, 0xFFFFFFFFu);
    jal(rdram, ctx, runtime, 0x2F8F48u, {dec});
    g.st32(dec + 0x858, 0);
    g.st32(dec + 0x128, 0);
    g.st32(0x10002010u, (g.ld32(0x10002010u) & 0xFF7FFFFFu) | 0x800000u);
    ret(ctx, 1);
}
