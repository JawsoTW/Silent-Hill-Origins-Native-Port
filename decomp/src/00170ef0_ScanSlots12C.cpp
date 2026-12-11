// 0x170EF0 ScanSlots12C(obj): looks through the 10 slot words at obj + 0x12C while obj->+0x128 is set,
// by mode obj->+0x120 (0: for the next used slot after obj->+0x124, else the first used one; 1: for the n-th used one
// with n from rand (0x316030) scaled by 2^-31), but keeps nothing (as the game does): returns what the walk leaves in
// v0 (10 for a later slot, the word of an earlier one, 0 / 40 when none, 1 for other modes)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x170EF0, ScanSlots12C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    auto slot = [&](int32_t i) { return g.ld32(obj + 0x12C + static_cast<uint32_t>(i) * 4); };
    const uint32_t on = g.ld32(obj + 0x128);
    if (on == 0)
    {
        ret(ctx, on);
        return;
    }
    const uint32_t mode = g.ld32(obj + 0x120);
    if (mode == 0)
    {
        int32_t i = static_cast<int32_t>(g.ld32(obj + 0x124)) + 1;
        while (i < 10 && slot(i) == 0)
            ++i;
        if (i != 10)
        {
            ret(ctx, 10);
            return;
        }
        const uint32_t first = slot(0);
        if (first != 0)
        {
            ret(ctx, first);
            return;
        }
        for (i = 1; i < 10; ++i)
        {
            const uint32_t w = slot(i);
            if (w != 0)
            {
                ret(ctx, w);
                return;
            }
        }
        ret(ctx, 0);
        return;
    }
    if (mode != 1)
    {
        ret(ctx, 1);
        return;
    }
    const int32_t r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u));
    const float f = FPU_MUL_S(FPU_CVT_S_W(static_cast<uint32_t>(r)), asFloat(0x30000000u));
    ctx->f[0] = f;
    int32_t left = cvtWS(f);
    const uint32_t first = slot(0);
    if (first != 0 && --left == 0)
    {
        ret(ctx, first);
        return;
    }
    for (int32_t i = 1;; ++i)
    {
        if (!(i < 10))
        {
            ret(ctx, static_cast<uint32_t>(i) << 2);
            return;
        }
        if (slot(i) == 0)
            continue;
        if (--left == 0)
        {
            ret(ctx, obj + static_cast<uint32_t>(i) * 4);
            return;
        }
    }
}
