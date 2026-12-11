// 0x2ECCB0 CreateSoundTypeH (): t = 0x2E3C58(0x2E3E90(0, 0x6AFE00, 0), 0xC, 0x70E7A0, 0x70E800, t0 = gp-0x6F60, t1 = 0x3080D) (0 gives 0);
// 0x2EC110(t); 0x2E39A0(t, 0x685DF8, 13, 0x685F30, t0 = 14) and h = 0x2ED2B8() must work (else 0x2E37C0(t) and 0); then
// 0x2E3DF0(t, h), gp-0x734C = 1 and returns t
#include "decomp_d.h"

PS2X_DECOMP(0x2ECCB0, CreateSoundTypeH, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    jal(rdram, ctx, runtime, 0x2E3E90u, {0u, 0x6AFE00u, 0u});
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, 0xC);
    setReg(ctx, 6, 0x70E7A0u);
    setReg(ctx, 7, 0x70E800u);
    setReg(ctx, 8, 0x6BB070u - 0x6F60u);
    setReg(ctx, 9, 0x3080Du);
    jal(rdram, ctx, runtime, 0x2E3C58u);
    const uint64_t t = reg64(ctx, 2);
    if (t == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 4, t);
    jal(rdram, ctx, runtime, 0x2EC110u);
    setReg64(ctx, 4, t);
    setReg(ctx, 5, 0x685DF8u);
    setReg(ctx, 6, 0xD);
    setReg(ctx, 7, 0x685F30u);
    setReg(ctx, 8, 0xE);
    jal(rdram, ctx, runtime, 0x2E39A0u);
    bool ok = reg64(ctx, 2) != 0;
    if (ok)
    {
        jal(rdram, ctx, runtime, 0x2ED2B8u);
        const uint64_t h = reg64(ctx, 2);
        ok = h != 0;
        setReg64(ctx, 5, h);
        if (ok)
        {
            setReg64(ctx, 4, t);
            jal(rdram, ctx, runtime, 0x2E3DF0u);
            g.st32(0x6BB070u - 0x734Cu, 1);
            setReg64(ctx, 2, t);
            retVoid(ctx);
            return;
        }
    }
    setReg64(ctx, 4, t);
    jal(rdram, ctx, runtime, 0x2E37C0u);
    ret(ctx, 0);
}
