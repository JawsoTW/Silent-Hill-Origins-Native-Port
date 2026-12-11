// 0x2E9BB8 CreateStreamSoundType (): t = 0x2E3E90(0, 0x6AFE00, 0); s = 0x2E3C58(t, 0xC, 0x70E400, 0x70E460, t0 = gp-0x6F80, t1 = 0x3080E) (0
// gives 0); 0x2E92E0(s); 0x2E39A0(s, 0x685A50, 6, 0x685AE0, t0 = 9) must work, else 0x2E37C0(s) and 0; returns s
#include "decomp_d.h"

PS2X_DECOMP(0x2E9BB8, CreateStreamSoundType, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    jal(rdram, ctx, runtime, 0x2E3E90u, {0u, 0x6AFE00u, 0u});
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, 0xC);
    setReg(ctx, 6, 0x70E400u);
    setReg(ctx, 7, 0x70E460u);
    setReg(ctx, 8, 0x6BB070u - 0x6F80u);
    setReg(ctx, 9, 0x3080Eu);
    jal(rdram, ctx, runtime, 0x2E3C58u);
    const uint64_t s = reg64(ctx, 2);
    if (s == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 4, s);
    jal(rdram, ctx, runtime, 0x2E92E0u);
    setReg64(ctx, 4, s);
    setReg(ctx, 5, 0x685A50u);
    setReg(ctx, 6, 6);
    setReg(ctx, 7, 0x685AE0u);
    setReg(ctx, 8, 9);
    jal(rdram, ctx, runtime, 0x2E39A0u);
    if (reg64(ctx, 2) != 0)
    {
        setReg64(ctx, 2, s);
        retVoid(ctx);
        return;
    }
    setReg64(ctx, 4, s);
    jal(rdram, ctx, runtime, 0x2E37C0u);
    ret(ctx, 0);
}
