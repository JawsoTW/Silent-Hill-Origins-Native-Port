// 0x131680 PoseModel_131680(obj): the matrix built by func_101A20 (0x101A20)(obj, 0x37, or 0xF with a model at
// +0x1B9C) and func_101AF0 (0x101AF0)(obj, bone, &m) is combined (func_24BE90 (0x24BE90)(&m, obj->+0x40 + 0x10, 2));
// the
// virtual call at +0x48 slot 0x48 on obj + 0x44 decides whether func_14D0C8 (0x14D0C8)(obj + 0x16C0, &m, ..) gets
// +0xB58
// or 0. With a model at +0x1B9C: bone 8 gives the matrix again, scaled by {1, 1, -1} (func_24BA90 (0x24BA90)) and
// turned 180 degrees about z (func_24B8C8 (0x24B8C8), func_24BE90), then put on model->+4 (func_2267A0 (0x2267A0),
// func_2264B8 (0x2264B8)); last the sound *0x6B4788, unless it is *0x701A70 or its +0 is 0, goes to func_1FF460
// (0x1FF460)(&{sound, model})
#include "ps2x_decomp.h"

PS2X_DECOMP(0x131680, PoseModel_131680, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xF0);
    const uint32_t m = frame.at(0), scale = frame.at(0x40), rot = frame.at(0x50), axis = frame.at(0x90);
    const uint32_t bone = call(rdram, ctx, runtime, 0x101A20u, {obj, g.ld32(obj + 0x1B9C) != 0 ? 0xFu : 0x37u});
    call(rdram, ctx, runtime, 0x101AF0u, {obj, bone, m});
    call(rdram, ctx, runtime, 0x24BE90u, {m, g.ld32(obj + 0x40) + 0x10, 2});
    const uint32_t vtable = g.ld32((obj + 0x44) + 0x4);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x48));
    const uint32_t method = g.ld32(vtable + 0x4C);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    const uint32_t hit = call(rdram, ctx, runtime, method, {(obj + 0x44) + delta, obj + 0x44});
    call(rdram, ctx, runtime, 0x14D0C8u, {obj + 0x16C0, m, hit != 0 ? g.ld32(obj + 0xB58) : 0u});
    if (g.ld32(obj + 0x1B9C) == 0)
    {
        ret(ctx, 0); // v0 still holds the +0x1B9C just read
        return;
    }
    const uint32_t bone2 = call(rdram, ctx, runtime, 0x101A20u, {obj, 8});
    call(rdram, ctx, runtime, 0x101AF0u, {obj, bone2, m});
    ctx->f[0] = 1.0f;
    ctx->f[1] = -1.0f;
    g.stf(scale + 0, ctx->f[0]);
    g.stf(scale + 8, ctx->f[1]);
    g.stf(scale + 4, ctx->f[0]);
    g.st32(axis + 0, 0);
    g.st32(axis + 4, 0);
    ctx->f[12] = 180.0f;
    g.stf(axis + 8, ctx->f[0]);
    call(rdram, ctx, runtime, 0x24B8C8u, {rot, axis, 0});
    call(rdram, ctx, runtime, 0x24BA90u, {m, scale, 1});
    call(rdram, ctx, runtime, 0x24BE90u, {m, rot, 1});
    call(rdram, ctx, runtime, 0x24BE90u, {m, g.ld32(obj + 0x40) + 0x10, 2});
    const uint32_t model = g.ld32(g.ld32(obj + 0x1B9C) + 4);
    call(rdram, ctx, runtime, 0x2267A0u, {model, m, 0});
    call(rdram, ctx, runtime, 0x2264B8u, {model});
    const uint32_t sound = g.ld32(0x6B4788u), owner = g.ld32(obj + 0x1B9C);
    uint32_t v0 = g.ld32(0x701A70u);
    if (sound != v0)
    {
        v0 = g.ld32(sound);
        if (v0 != 0)
        {
            g.st32(frame.at(0xA0), sound);
            g.st32(frame.at(0xA4), owner);
            v0 = call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0xA0)});
        }
    }
    ret(ctx, v0);
}
