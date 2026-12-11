// 0x2E1DA8 CreateSoundTypeE (): t = 0x2E3C58(gp-0x6F98, 0xC, 0x7081D0, 0x708230, t0 = gp-0x6FB0, t1 = 0x30810) (0 gives 0); 0x2E1BC0(t);
// 0x2E39A0(t, 0x684F60, 14, 0x6850B0, t0 = 15) and h = 0x2E88C8() must work (else 0x2E37C0(t) and 0); then 0x2E3DF0(t, h),
// gp-0x73C4 = 1 and returns t
#include "decomp_d.h"

PS2X_DECOMP(0x2E1DA8, CreateSoundTypeE, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 8, 0x6BB070u - 0x6FB0u);
    setReg(ctx, 9, 0x30810u);
    jal(rdram, ctx, runtime, 0x2E3C58u, {g.ld32(0x6BB070u - 0x6F98u), 0xCu, 0x7081D0u, 0x708230u});
    const uint64_t t = reg64(ctx, 2);
    if (t == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 4, t);
    jal(rdram, ctx, runtime, 0x2E1BC0u);
    setReg64(ctx, 4, t);
    setReg(ctx, 5, 0x684F60u);
    setReg(ctx, 6, 14);
    setReg(ctx, 7, 0x6850B0u);
    setReg(ctx, 8, 15);
    jal(rdram, ctx, runtime, 0x2E39A0u);
    bool ok = reg64(ctx, 2) != 0;
    if (ok)
    {
        jal(rdram, ctx, runtime, 0x2E88C8u);
        const uint64_t h = reg64(ctx, 2);
        ok = h != 0;
        setReg64(ctx, 5, h);
        if (ok)
        {
            setReg64(ctx, 4, t);
            jal(rdram, ctx, runtime, 0x2E3DF0u);
            g.st32(0x6BB070u - 0x73C4u, 1);
            setReg64(ctx, 2, t);
            retVoid(ctx);
            return;
        }
    }
    setReg64(ctx, 4, t);
    jal(rdram, ctx, runtime, 0x2E37C0u);
    ret(ctx, 0);
}
