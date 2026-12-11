// 0x2D70E8 LoadEffectFile (name): looks the file up with 0x249C28(name, 1, &a, &size); only sizes 0x35000 .. 0x37002 are taken: the
// file is read into a local buffer (0x30D060(buf, name, 1)), a 0x54-byte effect allocated by the hook at 0x7310D0 and set up
// (0x2D7048) and loaded from it (0x30C0A8(fx, buf)); returns fx, or 0
#include "decomp_d.h"

PS2X_DECOMP(0x2D70E8, LoadEffectFile, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t name = reg64(ctx, 4);
    Frame frame(ctx, 0x50);
    const uint32_t buf = frame.at(0), size = frame.at(0x14);
    jal(rdram, ctx, runtime, 0x249C28u, {static_cast<uint32_t>(name), 1u, frame.at(0x10), size});
    if (reg64(ctx, 2) == 0 || g.ld32(size) - 0x35000u >= 0x2003u)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 4, buf);
    setReg64(ctx, 5, name);
    setReg(ctx, 6, 1);
    jal(rdram, ctx, runtime, 0x30D060u);
    jal(rdram, ctx, runtime, g.ld32(0x7310D0u), {0x54u, 0x30900u});
    const uint64_t fx = reg64(ctx, 2);
    if (fx == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 4, fx);
    jal(rdram, ctx, runtime, 0x2D7048u);
    setReg64(ctx, 4, fx);
    setReg(ctx, 5, buf);
    jal(rdram, ctx, runtime, 0x30C0A8u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 2, fx);
    retVoid(ctx);
}
