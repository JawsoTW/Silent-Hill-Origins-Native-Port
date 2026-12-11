// 0x112310 SwitchCamera_112310(cam, from, to, keep): with keep, the first time (+0x2C not 1) the view of camera
// from (+0xD8[from]->+0x40, 0x40 bytes from +0x10) and its +0x54 are kept at +0x40..+0x80 (+0x30 = from, +0x2C = 1,
// +0x24 = 0); without, +0x2C = 0. A pending field of view (+0x9C) is applied to the current camera (+8): func_111B18
// (0x111B18)(+0xA8) and its method +0x34/+0x70 (0, 0); a pending move (+0xBC within 0..+0xC8) puts it at +0xCC
// (func_13C330 (0x13C330)). +0xBC = 0, camera to gets its method +0x34/+0x58, and +8 = to.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x112310, SwitchCamera_112310, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2), keep = arg(ctx, 3);
    const uint32_t cams = cam + 0xD8;
    if (keep == 0)
        g.st32(cam + 0x2C, 0);
    else if (g.ld32(cam + 0x2C) != 1)
    {
        g.st32(cam + 0x30, from);
        g.st32(cam + 0x2C, 1);
        g.st32(cam + 0x24, 0);
        const uint32_t view = g.ld32(g.ld32(cams + (from << 2)) + 0x40);
        for (uint32_t i = 0; i < 0x40; i += 4)
            g.st32(cam + 0x40 + i, g.ld32(view + 0x10 + i));
        // v0 / v1 / a1 / a2: left by the 64-bit copies
        setReg64(ctx, 5, static_cast<uint64_t>(g.ld32(view + 0x40 + 4)) << 32 | g.ld32(view + 0x40));
        setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(view + 0x48 + 4)) << 32 | g.ld32(view + 0x48));
        g.st32(cam + 0x80, g.ld32(g.ld32(cams + (g.ld32(cam + 0x30) << 2)) + 0x54));
    }
    if (g.ld32(cam + 0x9C) == 0)
        g.st32(cam + 0xBC, 0);
    else
    {
        g.st32(cam + 0x9C, 0);
        ctx->f[12] = g.ldf(cam + 0xA8);
        const float zero = 0.0f;
        call(rdram, ctx, runtime, 0x111B18u, {g.ld32(cams + (g.ld32(cam + 8) << 2))});
        ctx->f[12] = zero;
        const uint32_t now = g.ld32(cams + (g.ld32(cam + 8) << 2));
        setReg(ctx, 6, now); // a2: the camera, left in a2
        const uint32_t vtable = g.ld32(now + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x70));
        const uint32_t method = g.ld32(vtable + 0x74);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, method);
        call(rdram, ctx, runtime, method, {now + delta, 0});
        ctx->f[1] = g.ldf(cam + 0xBC);
        if (setCC(ctx, FPU_C_OLT_S(zero, ctx->f[1])))
        {
            ctx->f[0] = g.ldf(cam + 0xC8);
            if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[1])))
            {
                const uint32_t at = call(rdram, ctx, runtime, 0x13C330u, {g.ld32(cams + (g.ld32(cam + 8) << 2))});
                for (uint32_t i = 0; i < 0xC; i += 4)
                    g.st32(at + i, g.ld32(cam + 0xCC + i));
                g.stf(cam + 0xBC, zero);
            }
        }
        g.st32(cam + 0xBC, 0);
    }
    const uint32_t next = g.ld32(cams + (to << 2));
    const uint32_t vtable2 = g.ld32(next + 0x34);
    const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x58));
    const uint32_t method2 = g.ld32(vtable2 + 0x5C);
    setReg(ctx, 3, vtable2);
    setReg(ctx, 2, method2);
    call(rdram, ctx, runtime, method2, {next + delta2, next});
    g.st32(cam + 8, to);
    retVoid(ctx);
}
