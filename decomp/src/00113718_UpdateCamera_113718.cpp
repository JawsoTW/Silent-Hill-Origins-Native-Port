// 0x113718 UpdateCamera_113718(cam, index, f12 dt): with no camera at +0xD8[index] while it is the current one
// (+8), the current is reset to 0 and camera 0 gets its method +0x34/+0x58 (nothing happens without a camera 0). A
// pending field of view (+0x9C) sets flag 0x20 of +0x18C and the weight +0x190 (1 - +0x98 when +0xA0 == +0xA8, else
// 1),
// otherwise both are cleared. While the player's target (func_1D8030 (0x1D8030)()->+0x14) passes func_137A60
// (0x137A60), the game state (*0x339168)->+0x150 is 0x1B and the message *0x6CBDA8 (func_1FF460 (0x1FF460)) has bit
// 0x400, the camera's method +0x34/+0x48 (cam + 0x158, dt) runs once (+0x1A4); then its method +0x34/+0x40 (cam +
// 0x158, dt) runs. Returns what the code leaves in v0.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x113718, UpdateCamera_113718, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), index = arg(ctx, 1);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x80);
    const uint32_t msg = frame.at(0);
    const uint32_t cams = cam + 0xD8, view = cam + 0x158;
    if (g.ld32(cams + (index << 2)) == 0 && index == g.ld32(cam + 8))
    {
        const uint32_t first = g.ld32(cams);
        g.st32(cam + 8, 0);
        if (first == 0)
        {
            ret(ctx, index);
            return;
        }
        const uint32_t vtable = g.ld32(first + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x58));
        const uint32_t method = g.ld32(vtable + 0x5C);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {first + delta, first});
    }
    if (g.ld32(cam + 0x9C) != 0)
    {
        ctx->f[1] = g.ldf(cam + 0xA0);
        ctx->f[0] = g.ldf(cam + 0xA8);
        g.st8(cam + 0x18C, g.ld8(cam + 0x18C) | 0x20);
        if (setCC(ctx, FPU_C_EQ_S(ctx->f[1], ctx->f[0])))
        {
            ctx->f[1] = g.ldf(cam + 0x98);
            ctx->f[0] = FPU_SUB_S(1.0f, ctx->f[1]);
            g.stf(cam + 0x190, ctx->f[0]);
            setReg(ctx, 3, 1);
        }
        else
        {
            ctx->f[0] = 1.0f;
            g.stf(cam + 0x190, ctx->f[0]);
            setReg(ctx, 3, 0);
        }
    }
    else
    {
        g.st32(cam + 0x190, 0);
        g.st8(cam + 0x18C, g.ld8(cam + 0x18C) & 0xDF);
    }
    const uint32_t target = g.ld32(call(rdram, ctx, runtime, 0x1D8030u) + 0x14);
    if (target != 0 && call(rdram, ctx, runtime, 0x137A60u, {target}) != 0 &&
        (g.ld32(g.ld32(0x339168u) + 0x150) ^ 0x1B) == 0)
    {
        const uint32_t to = g.ld32(0x6CBDA8u);
        g.st32(msg + 0, to);
        g.st32(msg + 4, 0);
        if (to != g.ld32(0x701A70u) && g.ld32(to) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {msg});
        if ((g.ld32(msg + 4) & 0x400) == 0)
            g.st32(cam + 0x1A4, 0);
        else if (g.ld32(cam + 0x1A4) == 0)
        {
            const uint32_t now = g.ld32(cams + (index << 2));
            ctx->f[12] = dt;
            setReg(ctx, 6, now); // a2: the camera, left in a2
            const uint32_t vtable2 = g.ld32(now + 0x34);
            const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x48));
            const uint32_t method2 = g.ld32(vtable2 + 0x4C);
            setReg(ctx, 2, vtable2);
            setReg(ctx, 3, method2);
            call(rdram, ctx, runtime, method2, {now + delta2, view});
            g.st32(cam + 0x1A4, 1);
        }
    }
    const uint32_t now = g.ld32(cams + (index << 2));
    ctx->f[12] = dt;
    setReg(ctx, 6, now); // a2: the camera, left in a2
    const uint32_t vtable3 = g.ld32(now + 0x34);
    const int32_t delta3 = static_cast<int16_t>(g.ld16(vtable3 + 0x40));
    const uint32_t method3 = g.ld32(vtable3 + 0x44);
    setReg(ctx, 2, vtable3);
    setReg(ctx, 3, method3);
    call(rdram, ctx, runtime, method3, {now + delta3, view});
    retVoid(ctx);
}
