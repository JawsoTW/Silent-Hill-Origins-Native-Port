// 0x2DB188 CreateSoundChannelObject (ch): a new channel from the pool 0x707C70 (0x2E0600(pool, 0x3080A); 0 gives 0) gets mode 0 at +0x18, a
// given one mode 2; its fields +0xC..+0x1C are cleared, 0x2DF6C8(ch), and it goes on the front of the list at gp-0x7028
// (+0x20 next, +0x24 prev); returns ch
#include "decomp_d.h"

PS2X_DECOMP(0x2DB188, CreateSoundChannelObject, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint64_t ch64 = reg64(ctx, 4);
    uint32_t mode = 2;
    if (ch64 == 0)
    {
        jal(rdram, ctx, runtime, 0x2E0600u, {0x707C70u, 0x3080Au});
        ch64 = reg64(ctx, 2);
        if (ch64 == 0)
        {
            ret(ctx, 0);
            return;
        }
        mode = 0;
    }
    const uint32_t ch = static_cast<uint32_t>(ch64), list = 0x6BB070u - 0x7028u;
    g.st32(ch + 0x18, mode);
    g.st16(ch + 0x14, 0);
    g.st16(ch + 0x16, 0);
    g.st32(ch + 0x10, 0);
    g.st32(ch + 0xC, 0);
    g.st32(ch + 0x1C, 0);
    setReg64(ctx, 4, ch64);
    jal(rdram, ctx, runtime, 0x2DF6C8u);
    g.st32(ch + 0x24, 0);
    g.st32(ch + 0x20, 0);
    const uint32_t first = g.ld32(list);
    g.st32(ch + 0x24, list);
    g.st32(ch + 0x20, first);
    g.st32(g.ld32(list) + 4, ch + 0x20);
    g.st32(list, ch + 0x20);
    setReg64(ctx, 2, ch64);
    retVoid(ctx);
}
