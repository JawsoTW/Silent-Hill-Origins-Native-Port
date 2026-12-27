// 0x329270 fixunsdfdi (double a): libgcc's __fixunsdfdi: 0 for a < 0 (0x1F7BF0 = __cmpdf2); hi = (unsigned)(a * 2^-32) << 32
// (__muldf3 0x1F76C8, __fixunsdfsi 0x1F7D90); r = a - (double)hi (__floatdidf 0x1F6AA8, halved then doubled with
// __adddf3 0x1F7608 when its top bit is set, __subdf3 0x1F7660); returns hi + (unsigned)r, or hi - (unsigned)-r for a
// negative r. 64-bit registers all through. Matches PS2Recomp, whose bltz looks at only the low 32 bits of hi (the
// real EE tests all 64, so a >= 2^63 would take the halving path there)
#include "decomp_d.h"
#include "ps2x_br64_10804.h" // port 10804

PS2X_DECOMP(0x329270, fixunsdfdi, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint64_t a = reg64(ctx, 4);
    setReg64(ctx, 5, 0);
    jal(rdram, ctx, runtime, 0x1F7BF0u);
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 4, a);
    setReg64(ctx, 5, 0x3DF0000000000000ull);
    jal(rdram, ctx, runtime, 0x1F76C8u);
    setReg64(ctx, 4, reg64(ctx, 2));
    jal(rdram, ctx, runtime, 0x1F7D90u);
    const uint64_t hi = reg64(ctx, 2) << 32;
    // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) the game's bltz on the 64-bit hi; PS2Recomp tests only its low 32 bits (always 0 here), so the
    // halving path never runs. The real EE tests all 64 bits: for a >= 2^63 it halves, converts and doubles instead.
    if (br64(hi) < 0)
    {
        setReg64(ctx, 4, (hi & 1u) | (hi >> 1));
        jal(rdram, ctx, runtime, 0x1F6AA8u);
        const uint64_t d = reg64(ctx, 2);
        setReg64(ctx, 4, d);
        setReg64(ctx, 5, d);
        jal(rdram, ctx, runtime, 0x1F7608u);
    }
    else
    {
        setReg64(ctx, 4, hi);
        jal(rdram, ctx, runtime, 0x1F6AA8u);
    }
    setReg64(ctx, 5, reg64(ctx, 2));
    setReg64(ctx, 4, a);
    jal(rdram, ctx, runtime, 0x1F7660u);
    const uint64_t rem = reg64(ctx, 2);
    setReg64(ctx, 4, rem);
    setReg64(ctx, 5, 0);
    jal(rdram, ctx, runtime, 0x1F7BF0u);
    uint64_t r;
    if (static_cast<int64_t>(reg64(ctx, 2)) >= 0)
    {
        setReg64(ctx, 4, rem);
        jal(rdram, ctx, runtime, 0x1F7D90u);
        r = hi + (reg64(ctx, 2) & 0xFFFFFFFFull);
    }
    else
    {
        setReg64(ctx, 4, 0);
        setReg64(ctx, 5, rem);
        jal(rdram, ctx, runtime, 0x1F7660u);
        setReg64(ctx, 4, reg64(ctx, 2));
        jal(rdram, ctx, runtime, 0x1F7D90u);
        r = hi - (reg64(ctx, 2) & 0xFFFFFFFFull);
    }
    setReg64(ctx, 2, r);
    retVoid(ctx);
}
