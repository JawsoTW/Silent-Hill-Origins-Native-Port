// 0x13C610 Construct_13C610(obj, parent): the base constructor func_13B6A8 (0x13B6A8), the vtables (0x68F930,
// 0x68F9F8, 0x68F9B8, 0x68F810), two lists (func_1FEF98 (0x1FEF98)), the object is pushed on the list *0x338420 (old
// head at +0x18C), registered with func_1FE338 (0x1FE338)(parent, 0x68F7D0) / func_255168 (0x255168)(.., 0x13D4D8,
// obj); with a model +0x188 the box size and +0x28 of func_21B3A8 (0x21B3A8) are copied; then func_1FF260
// (0x1FF260)(obj + 0x38, 0x6BF888, 0, 0x8000). Returns obj.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x13C610, Construct_13C610, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), parent = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13B6A8u, {obj, parent});
    g.st32(obj + 0x34, 0x68F930u);
    g.st32(obj + 0x3C, 0x68F9F8u);
    g.st32(obj + 0x84, 0x68F9B8u);
    g.st32(obj + 0x48, 0x68F810u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xD8});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xE0});
    g.st32(obj + 0x184, 0);
    g.st32(obj + 0x188, 0);
    g.st32(obj + 0x148, 0);
    g.st32(obj + 0x14C, 0);
    g.st32(obj + 0x150, 0);
    g.st32(obj + 0x144, 0);
    g.st32(obj + 0x18C, g.ld32(0x338420u));
    g.st32(0x338420u, obj);
    const uint32_t node = call(rdram, ctx, runtime, 0x1FE338u, {parent, 0x68F7D0u});
    call(rdram, ctx, runtime, 0x255168u, {node, 0x13D4D8u, obj});
    const uint32_t model = g.ld32(obj + 0x188);
    g.st32(obj + 0xF4, 0);
    g.st32(obj + 0xF0, 0);
    g.st32(obj + 0x180, 0);
    g.st32(obj + 0x17C, 0);
    if (model != 0)
    {
        const uint32_t box = call(rdram, ctx, runtime, 0x21B3A8u, {model});
        if (box != 0)
        {
            ctx->f[0] = FPU_SUB_S(g.ldf(box + 0x10), g.ldf(box + 0x4));
            g.stf(obj + 0x148, ctx->f[0]);
            ctx->f[1] = FPU_SUB_S(g.ldf(box + 0x14), g.ldf(box + 0x8));
            g.stf(obj + 0x14C, ctx->f[1]);
            ctx->f[0] = FPU_SUB_S(g.ldf(box + 0x18), g.ldf(box + 0xC));
            g.stf(obj + 0x150, ctx->f[0]);
            ctx->f[1] = g.ldf(box + 0x28);
            g.stf(obj + 0x144, ctx->f[1]);
        }
    }
    else
        setReg(ctx, 4, 0);
    g.st32(obj + 0xE8, 0);
    g.st32(obj + 0x190, 0);
    g.st32(obj + 0xEC, 1);
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6BF888u, 0, 0x8000u});
    ret(ctx, obj);
}
