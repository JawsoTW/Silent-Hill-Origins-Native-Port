// 0x327228 RestoreHandlers687DC8 (): when 0x3271C0() says so (else returns 0x680000, as the game leaves it): 0x327158 for the handler pairs at
// 0x687DC8 and +8, copies 0x7A8 bytes from 0x687620 to 0x80074000 (0x327168), 0x3215A0(0) and (2) (cache flushes), then
// 0x327158(+0x10's word, 0x3271B0(it)); returns 0 (the loop's last test)
#include "decomp_d.h"

PS2X_DECOMP(0x327228, RestoreHandlers687DC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = 0x687DC8u;
    jal(rdram, ctx, runtime, 0x3271C0u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0x680000u);
        return;
    }
    jal(rdram, ctx, runtime, 0x327158u, {g.ld32(t), g.ld32(t + 4)});
    jal(rdram, ctx, runtime, 0x327168u, {0x80074000u, 0x687620u, 0x7A8u});
    jal(rdram, ctx, runtime, 0x3215A0u, {0u});
    jal(rdram, ctx, runtime, 0x3215A0u, {2u});
    jal(rdram, ctx, runtime, 0x327158u, {g.ld32(t + 8), g.ld32(t + 0xC)});
    uint32_t entry = t + 0x10;
    for (uint32_t i = 2; i < 3; ++i, entry += 8)
    {
        const uint32_t handler = jal(rdram, ctx, runtime, 0x3271B0u, {g.ld32(entry)});
        jal(rdram, ctx, runtime, 0x327158u, {g.ld32(entry), handler});
    }
    ret(ctx, 0);
}
