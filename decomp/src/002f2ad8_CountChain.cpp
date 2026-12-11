// 0x2F2AD8 CountChain (a, start): follows the chain from start with 0x2F2570(a, x, &err) (a 0x40-byte stack frame) and counts the links: 0 for
// start -1; returns err when one is set, the count when the chain ends (-1), keeps going on negative links (top bit
// cleared), else 0x81019002
#include "decomp_d.h"

PS2X_DECOMP(0x2F2AD8, CountChain, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t a = arg(ctx, 0);
    const uint32_t err = frame.at(0);
    uint64_t x = reg64(ctx, 5);
    if (x == ~0ull)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t count = 1;
    for (;;)
    {
        setReg(ctx, 4, a);
        setReg64(ctx, 5, x);
        setReg(ctx, 6, err);
        jal(rdram, ctx, runtime, 0x2F2570u);
        x = reg64(ctx, 2);
        if (g.ld32(err) != 0)
        {
            ret(ctx, g.ld32(err));
            return;
        }
        if (x == ~0ull)
        {
            ret(ctx, count);
            return;
        }
        // PS2RECOMP-QUIRK: bltz on the link tests only its low 32 bits here; the real EE tests the whole 64-bit register
        if (static_cast<int32_t>(x) >= 0)
        {
            ret(ctx, 0x81019002u);
            return;
        }
        ++count;
        x &= 0x7FFFFFFFu;
    }
}
