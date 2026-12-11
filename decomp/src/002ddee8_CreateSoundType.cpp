// 0x2DDEE8 CreateSoundType (owner, t): a new type from the pool 0x708040 (0x2E0600(pool, 0x30805); 0 gives 0) gets +0x48 = 2, a given one 0;
// 0x2DF6C8(t), its fields cleared (+0x38 = 0x40), 0x2DE0C0(t, 0, 0); then it goes on the front of the type list (+0x20) of
// owner (default gp-0x6F98) through +0x40 next / +0x44 prev, with +0x30 = owner; returns t
#include "decomp_d.h"

PS2X_DECOMP(0x2DDEE8, CreateSoundType, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint64_t t64 = reg64(ctx, 5);
    const uint64_t owner64 = reg64(ctx, 4);
    uint32_t kind = 0;
    if (t64 == 0)
    {
        jal(rdram, ctx, runtime, 0x2E0600u, {0x708040u, 0x30805u});
        t64 = reg64(ctx, 2);
        if (t64 == 0)
        {
            ret(ctx, 0);
            return;
        }
        kind = 2;
    }
    const uint32_t t = static_cast<uint32_t>(t64);
    g.st32(t + 0x48, kind);
    setReg64(ctx, 4, t64);
    jal(rdram, ctx, runtime, 0x2DF6C8u);
    g.st32(t + 0xC, 0);
    g.st32(t + 0x10, 0);
    g.st32(t + 0x14, 0);
    g.st32(t + 0x1C, 0);
    g.st32(t + 0x18, 0);
    g.st32(t + 0x20, 0);
    g.st32(t + 0x34, 0);
    g.st32(t + 0x38, 0x40);
    g.st32(t + 0x3C, 0);
    setReg64(ctx, 4, t64);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0);
    jal(rdram, ctx, runtime, 0x2DE0C0u);
    const uint32_t fallback = g.ld32(0x6BB070u - 0x6F98u);
    g.st32(t + 0x44, 0);
    const uint32_t owner = owner64 != 0 ? static_cast<uint32_t>(owner64) : fallback;
    g.st32(t + 0x40, 0);
    g.st32(t + 0x30, owner);
    const uint32_t first = g.ld32(owner + 0x20);
    g.st32(t + 0x44, owner + 0x20);
    g.st32(t + 0x40, first);
    g.st32(g.ld32(owner + 0x20) + 4, t + 0x40);
    g.st32(owner + 0x20, t + 0x40);
    setReg64(ctx, 2, t64);
    retVoid(ctx);
}
