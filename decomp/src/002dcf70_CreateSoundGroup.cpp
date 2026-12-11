// 0x2DCF70 CreateSoundGroup (grp): a new group from the pool 0x708018 (0x2E0600(pool, 0x30808); 0 gives 0) gets kind 1 at +0x1B, or a
// given one kind 4; then 0x2DF6C8(grp), it goes on the front of the group list at gp-0x6FE0 (+0x1C next, +0x20 prev), its
// child ring at +0xC is made empty and +0x14 cleared; returns grp
#include "decomp_d.h"

PS2X_DECOMP(0x2DCF70, CreateSoundGroup, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint64_t grp64 = reg64(ctx, 4);
    uint8_t kind = 4;
    if (grp64 == 0)
    {
        jal(rdram, ctx, runtime, 0x2E0600u, {0x708018u, 0x30808u});
        grp64 = reg64(ctx, 2);
        if (grp64 == 0)
        {
            ret(ctx, 0);
            return;
        }
        kind = 1;
    }
    const uint32_t grp = static_cast<uint32_t>(grp64), list = 0x6BB070u - 0x6FE0u;
    g.st8(grp + 0x1B, kind);
    setReg64(ctx, 4, grp64);
    jal(rdram, ctx, runtime, 0x2DF6C8u);
    g.st32(grp + 0x20, 0);
    g.st32(grp + 0x1C, 0);
    const uint32_t first = g.ld32(list);
    g.st32(grp + 0x20, list);
    g.st32(grp + 0x1C, first);
    g.st32(g.ld32(list) + 4, grp + 0x1C);
    g.st32(list, grp + 0x1C);
    g.st32(grp + 0x10, grp + 0xC);
    g.st32(grp + 0xC, grp + 0xC);
    g.st32(grp + 0x14, 0);
    setReg64(ctx, 2, grp64);
    retVoid(ctx);
}
