// 0x2EE2F0 ReleaseVoice (v): clears bit 0 of the flags byte +9 (remembering it was set); bit 1: 0x2DC200(v->+0); then, when bit 0 is
// still set, 0x2E07A8(0x70F0A8, v), and when it was cleared here, 0x2E07A8(0x70F0D0, v)
#include "decomp_d.h"

PS2X_DECOMP(0x2EE2F0, ReleaseVoice, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t v64 = reg64(ctx, 4);
    const uint32_t v = static_cast<uint32_t>(v64);
    bool wasActive = false;
    if ((g.ld8(v + 9) & 1) != 0)
    {
        g.st8(v + 9, g.ld8(v + 9) & 0xFE);
        wasActive = true;
    }
    if ((g.ld8(v + 9) & 2) != 0)
        jal(rdram, ctx, runtime, 0x2DC200u, {g.ld32(v)});
    if ((g.ld8(v + 9) & 1) != 0)
    {
        setReg64(ctx, 5, v64);
        jal(rdram, ctx, runtime, 0x2E07A8u, {0x70F0A8u});
    }
    else
        setReg(ctx, 2, 0); // v0 is left holding the clear bit (the function returns nothing)
    if (wasActive)
    {
        setReg64(ctx, 5, v64);
        jal(rdram, ctx, runtime, 0x2E07A8u, {0x70F0D0u});
    }
    retVoid(ctx);
}
