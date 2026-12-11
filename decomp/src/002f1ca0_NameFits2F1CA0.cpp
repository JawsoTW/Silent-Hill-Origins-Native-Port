// 0x2F1CA0 NameFits2F1CA0 (path): 1 when the file name part of path (after the last '/', found with strchr 0x3126DC and strrchr
// 0x317420) is shorter than 32 characters (strlen 0x312AE0), else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2F1CA0, NameFits2F1CA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t path = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x3126DCu, {path, 0x2Fu});
    if (reg64(ctx, 2) != 0)
    {
        const uint32_t slash = jal(rdram, ctx, runtime, 0x317420u, {path, 0x2Fu});
        jal(rdram, ctx, runtime, 0x312AE0u, {slash + 1});
    }
    else
        jal(rdram, ctx, runtime, 0x312AE0u, {path});
    ret(ctx, reg64(ctx, 2) < 0x20 ? 1u : 0u);
}
