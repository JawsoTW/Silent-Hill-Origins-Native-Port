// 0x2ED730 CreateStreamVoiceType (): t = 0x2DDEE8(0x2E3E90(0, 0x6AFE00, 0), 0x70E840) (0 gives 0); 0x2DDE98(t, 0x6AFFA8, 0), its five callbacks
// (+0xC..+0x1C) set, then 0x2DE0C0(t, 0x686278, 2); returns t
#include "decomp_d.h"

PS2X_DECOMP(0x2ED730, CreateStreamVoiceType, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    jal(rdram, ctx, runtime, 0x2E3E90u, {0u, 0x6AFE00u, 0u});
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, 0x70E840u);
    jal(rdram, ctx, runtime, 0x2DDEE8u);
    const uint64_t t64 = reg64(ctx, 2);
    if (t64 == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t t = static_cast<uint32_t>(t64);
    setReg64(ctx, 4, t64);
    setReg(ctx, 5, 0x6AFFA8u);
    setReg(ctx, 6, 0);
    jal(rdram, ctx, runtime, 0x2DDE98u);
    g.st32(t + 0x14, 0x2ED4C0u);
    g.st32(t + 0x1C, 0x2EDC30u);
    g.st32(t + 0x10, 0x2EDBC8u);
    g.st32(t + 0xC, 0x2ED348u);
    g.st32(t + 0x18, 0x2EDC28u);
    setReg64(ctx, 4, t64);
    setReg(ctx, 5, 0x686278u);
    setReg(ctx, 6, 2);
    setReg(ctx, 7, 0x2EDC28u); // left in a3 from the callback table
    jal(rdram, ctx, runtime, 0x2DE0C0u);
    setReg64(ctx, 2, t64);
    retVoid(ctx);
}
