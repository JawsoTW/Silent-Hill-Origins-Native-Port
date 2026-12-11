// 0x2EDA50 SampleCount2EDA50 (fmt): samples in fmt->+8 bytes for two known format ids (16-byte keys, 0x2DF450): 0x6AF0F0: 28 per 16
// bytes, halved for 2 channels (fmt->+0xD); 0x6AF100 with fmt->+0xC == the byte at 0x6AF654: bytes / 2 (1 channel)
// or / 4 (2 channels). Anything else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2EDA50, SampleCount2EDA50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fmt = arg(ctx, 0);
    const uint32_t bytes = g.ld32(fmt + 8);
    uint32_t r = 0;
    if (jal(rdram, ctx, runtime, 0x2DF450u, {g.ld32(fmt + 4), 0x6AF0F0u}) == 0)
    {
        const uint32_t ch = g.ld8(fmt + 0xD);
        if (ch == 1)
            r = (bytes >> 4) * 0x1C;
        else if (ch == 2)
            r = ((bytes >> 4) * 0x1C) >> 1;
    }
    else if (jal(rdram, ctx, runtime, 0x2DF450u, {g.ld32(fmt + 4), 0x6AF100u}) == 0 && g.ld8(fmt + 0xC) == g.ld8(0x6AF654u))
    {
        const uint32_t ch = g.ld8(fmt + 0xD);
        if (ch == 1)
            r = bytes >> 1;
        else if (ch == 2)
            r = bytes >> 2;
    }
    ret(ctx, r);
}
