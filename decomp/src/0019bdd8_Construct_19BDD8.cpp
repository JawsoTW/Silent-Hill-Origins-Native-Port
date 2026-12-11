// 0x19BDD8 Construct_19BDD8(obj, name): builds the base part in place (vtables obj+0x34 = 0x6A32D0, obj+0x20 =
// 0x68F7A8, the lists cleared), then obj+0x34 = 0x69A1F0, clears +0x38 / +0x3C, attaches the model FindAndAttach_17B988
// (0x17B988)(the word 0x33870C, name, 0) to +0x3C (destroying a different old one, Destroy1DA7C8 (0x1DA7C8)), calls
// func_1DA6C0 (0x1DA6C0)(model, name), takes a sound slot (TakeFreeSlot6F8A68 (0x1D9760)) into +0x40, clears its
// flag bit 2 (+0x4C) and sets its handler values 8 = 1 (CallHandlerEntryByRef (0x2D9C40)), 5 = 30.0 (+0x58) and
// 10 = 0.5 (+0x5C) (CallHandlerEntryFloatRef (0x2D9D48)) when it has a handler (+0x48). v0 = obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19BDD8, Construct_19BDD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t name = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    // the base part, in the game's store order
    g.st32(obj + 0x34, 0x6A32D0u);
    g.st32(obj + 4, 0);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 8, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x20, 0x68F7A8u);
    for (uint32_t off : {0x14u, 0x1Cu, 0x18u, 0x24u, 0x30u, 0x28u, 0x2Cu})
        g.st32(obj + off, 0);
    g.st32(obj + 0x34, 0x69A1F0u);
    g.st32(obj + 0x38, 0);
    g.st32(obj + 0x3C, 0);
    setReg(ctx, 4, g.ld32(0x33870Cu));
    setReg(ctx, 6, 0);
    setReg(ctx, 7, 0x69A1F0u);
    setReg(ctx, 8, obj + 0x24);
    const uint32_t model = call(rdram, ctx, runtime, 0x17B988u);
    const uint32_t old = g.ld32(obj + 0x3C);
    if (old != model)
    {
        if (old != 0)
            call(rdram, ctx, runtime, 0x1DA7C8u, {old});
        g.st32(obj + 0x3C, model);
    }
    if (g.ld32(obj + 0x3C) != 0)
    {
        setReg(ctx, 4, g.ld32(obj + 0x3C));
        setReg64(ctx, 5, name);
        call(rdram, ctx, runtime, 0x1DA6C0u);
    }
    const uint32_t slot = call(rdram, ctx, runtime, 0x1D9760u);
    g.st32(obj + 0x40, slot);
    g.st32(slot + 0x4C, g.ld32(slot + 0x4C) & 0xFFFFFFFBu);
    setReg(ctx, 5, 8);
    if (const uint32_t handler = g.ld32(g.ld32(obj + 0x40) + 0x48); handler != 0)
        call(rdram, ctx, runtime, 0x2D9C40u, {handler, 8, 1, 0});
    struct FloatValue { uint32_t off, id; float value; };
    for (const FloatValue &v : {FloatValue{0x58u, 5u, 30.0f}, FloatValue{0x5Cu, 10u, 0.5f}})
    {
        ctx->f[12] = v.value;
        g.stf(g.ld32(obj + 0x40) + v.off, v.value);
        setReg(ctx, 5, v.id);
        if (const uint32_t handler = g.ld32(g.ld32(obj + 0x40) + 0x48); handler != 0)
            call(rdram, ctx, runtime, 0x2D9D48u, {handler, v.id, 1});
    }
    ret(ctx, obj);
}
