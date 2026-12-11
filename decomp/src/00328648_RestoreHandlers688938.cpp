// 0x328648 RestoreHandlers688938 (): 0x328638 for the handler pairs at 0x688938, +8 and +0x10 (copying 0x330 bytes from 0x6885B8 to 0x80075000 with
// 0x3285E0 and flushing the caches (0x3215A0(0), (2)) after the first), then 0x328638(word, 0x328628(word)) for the
// five words at +0x18 (8 apart); finally the word at 0x688930 = 0x328628(3), which is returned
#include "decomp_d.h"

PS2X_DECOMP(0x328648, RestoreHandlers688938, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = 0x688938u;
    jal(rdram, ctx, runtime, 0x328638u, {g.ld32(t), g.ld32(t + 4)});
    jal(rdram, ctx, runtime, 0x3285E0u, {0x80075000u, 0x6885B8u, 0x330u});
    jal(rdram, ctx, runtime, 0x3215A0u, {0u});
    jal(rdram, ctx, runtime, 0x3215A0u, {2u});
    jal(rdram, ctx, runtime, 0x328638u, {g.ld32(t + 8), g.ld32(t + 0xC)});
    jal(rdram, ctx, runtime, 0x328638u, {g.ld32(t + 0x10), g.ld32(t + 0x14)});
    uint32_t entry = t + 0x18;
    for (uint32_t i = 3; i < 8; ++i, entry += 8)
    {
        const uint32_t handler = jal(rdram, ctx, runtime, 0x328628u, {g.ld32(entry)});
        jal(rdram, ctx, runtime, 0x328638u, {g.ld32(entry), handler});
    }
    const uint32_t r = jal(rdram, ctx, runtime, 0x328628u, {3u});
    g.st32(0x688930u, r);
    ret(ctx, r);
}
