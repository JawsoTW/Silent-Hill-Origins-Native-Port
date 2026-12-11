// 0x2E2D78 CreateSoundTypeF (): t = 0x2E3C58(gp-0x6F98, 0xC, 0x708248, 0x7082A8, t0 = gp-0x6FA8, t1 = 0x3080B) (0 gives 0); 0x2E2688(t);
// 0x2E39A0(t, 0x685218, 8, 0x6852D8, t0 = 9) and h = 0x2E8958() must work (else 0x2E37C0(t) and 0); then 0x2E3DF0(t, h),
// gp-0x73C0 = 1 and returns t
#include "decomp_d.h"

PS2X_DECOMP(0x2E2D78, CreateSoundTypeF, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 8, 0x6BB070u - 0x6FA8u);
    setReg(ctx, 9, 0x3080Bu);
    jal(rdram, ctx, runtime, 0x2E3C58u, {g.ld32(0x6BB070u - 0x6F98u), 0xCu, 0x708248u, 0x7082A8u});
    const uint64_t t = reg64(ctx, 2);
    if (t == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 4, t);
    jal(rdram, ctx, runtime, 0x2E2688u);
    setReg64(ctx, 4, t);
    setReg(ctx, 5, 0x685218u);
    setReg(ctx, 6, 8);
    setReg(ctx, 7, 0x6852D8u);
    setReg(ctx, 8, 9);
    jal(rdram, ctx, runtime, 0x2E39A0u);
    bool ok = reg64(ctx, 2) != 0;
    if (ok)
    {
        jal(rdram, ctx, runtime, 0x2E8958u);
        const uint64_t h = reg64(ctx, 2);
        ok = h != 0;
        setReg64(ctx, 5, h);
        if (ok)
        {
            setReg64(ctx, 4, t);
            jal(rdram, ctx, runtime, 0x2E3DF0u);
            g.st32(0x6BB070u - 0x73C0u, 1);
            setReg64(ctx, 2, t);
            retVoid(ctx);
            return;
        }
    }
    setReg64(ctx, 4, t);
    jal(rdram, ctx, runtime, 0x2E37C0u);
    ret(ctx, 0);
}
