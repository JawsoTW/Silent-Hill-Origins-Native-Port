// 0x102FA0 GetRecordOrIdentity(x, m, key): when key is in the list at (*0x338280)->+8 (entries {key +0,
// next +4}, compared as whole 64-bit registers) and is not 0: i = CallFindIndex16_101A20 (0x101A20)(key, x); i == -1
// (all 64 bits): m (4x4 floats) = the identity with bits 0x20003 set in the flags word m->+0xC (returns 0x20003, f0
// = 0.0); else returns GetRecord64 (0x101AF0)(key, i, m); not listed: returns the entry found, or 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x102FA0, GetRecordOrIdentity, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t xWhole = reg64(ctx, 4), mWhole = reg64(ctx, 5), key = reg64(ctx, 6);
    const uint32_t m = arg(ctx, 1);
    uint32_t found = 0;
    for (uint32_t e = g.ld32(g.ld32(0x338280u) + 8); e != 0; e = g.ld32(e + 4))
    {
        if (sext(g.ld32(e)) == key)
        {
            found = e;
            break;
        }
    }
    if (found == 0 || key == 0)
    {
        ret(ctx, found);
        return;
    }
    setReg64(ctx, 4, key);
    setReg64(ctx, 5, xWhole);
    call(rdram, ctx, runtime, 0x101A20u);
    const uint64_t i = reg64(ctx, 2);
    if (i != ~0ull)
    {
        setReg64(ctx, 4, key);
        setReg64(ctx, 5, i);
        setReg64(ctx, 6, mWhole);
        call(rdram, ctx, runtime, 0x101AF0u);
        retVoid(ctx);
        return;
    }
    const float one = 1.0f, zero = 0.0f;
    g.st32(m + 0xC, g.ld32(m + 0xC) | 0x20003u);
    g.stf(m + 0x00, one);
    g.stf(m + 0x30, zero);
    g.stf(m + 0x28, one);
    g.stf(m + 0x14, one);
    for (uint32_t off : {0x10u, 0x08u, 0x04u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
        g.stf(m + off, zero);
    ctx->f[0] = zero;
    ret(ctx, 0x20003u);
}
