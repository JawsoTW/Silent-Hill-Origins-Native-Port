// 0x31FDF0 Balloc (reent, k): newlib Balloc: a bigint with room for 1 << k words, from the free list k of reent->+0x4C (made with calloc
// 0x31E1F0(reent, 4, 16) the first time; 0 when that fails) or a new one (0x31E1F0(reent, 1, (1 << k) * 4 + 0x14), k at
// +4, max words at +8; 0 when that fails); sign (+0xC) and word count (+0x10) cleared
#include "decomp_d.h"

PS2X_DECOMP(0x31FDF0, Balloc, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t reent = arg(ctx, 0), k = arg(ctx, 1);
    if (g.ld32(reent + 0x4C) == 0)
    {
        const uint32_t lists = jal(rdram, ctx, runtime, 0x31E1F0u, {reent, 4u, 16u});
        g.st32(reent + 0x4C, lists);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    const uint32_t slot = (k << 2) + g.ld32(reent + 0x4C);
    uint32_t b = g.ld32(slot);
    if (b != 0)
        g.st32(slot, g.ld32(b));
    else
    {
        const uint32_t words = 1u << (k & 31);
        jal(rdram, ctx, runtime, 0x31E1F0u, {reent, 1u, (words << 2) + 0x14});
        const uint64_t fresh = reg64(ctx, 2);
        if (fresh == 0)
        {
            ret(ctx, 0);
            return;
        }
        b = static_cast<uint32_t>(fresh);
        g.st32(b + 4, k);
        g.st32(b + 8, words);
        g.st32(b + 0x10, 0);
        g.st32(b + 0xC, 0);
        setReg64(ctx, 2, fresh);
        retVoid(ctx);
        return;
    }
    g.st32(b + 0x10, 0);
    g.st32(b + 0xC, 0);
    ret(ctx, b);
}
