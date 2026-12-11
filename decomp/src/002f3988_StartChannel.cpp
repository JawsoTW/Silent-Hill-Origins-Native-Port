// 0x2F3988 StartChannel (i): 0x81010013 unless 0x2F7DE8(i) works; 0x81019003 unless 0x2F6538(i) works and channel i (0x898 bytes each at
// 0x71B748) +0x888 is not 1; 0x8101002F when +0x88C is 0; 0x81010013 unless 0x2F6558(i) works; else 0x2F7728(i) and 0
#include "decomp_d.h"

PS2X_DECOMP(0x2F3988, StartChannel, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t i = arg(ctx, 0);
    const uint32_t ch = 0x71B748u + i * 0x898u;
    jal(rdram, ctx, runtime, 0x2F7DE8u, {i});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0x81010013u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F6538u, {i});
    if (reg64(ctx, 2) == 0 || g.ld32(ch + 0x888) == 1)
    {
        ret(ctx, 0x81019003u);
        return;
    }
    if (g.ld32(ch + 0x88C) == 0)
    {
        ret(ctx, 0x8101002Fu);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F6558u, {i});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0x81010013u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F7728u, {i});
    ret(ctx, 0);
}
