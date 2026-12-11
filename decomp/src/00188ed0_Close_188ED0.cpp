// 0x188ED0 Close_188ED0(obj): when MatchesLookup_189500 (0x189500)(obj) and IsDifferent_1894A0 (0x1894A0)(obj): logs
// (VarArgsStub1691F0 (0x1691F0)(4, 0x698B50, 0, +0x84 ? +0x84->+0x14 : 0, +0x8C ? +0x8C->+0x14 : 0)), stops the
// sound handles +0x84 and +0x8C ({handle, 0} to NotifyAndRelease 0x1FF460, unless null or empty) and, when the name
// +0x9C is not empty and +0xA4 is set, removes it from the list at 0x338B2C (RemoveByName_190758 0x190758).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x188ED0, Close_188ED0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t pair = frame.at(0);
    if (call(rdram, ctx, runtime, 0x189500u) == 0)
        return retVoid(ctx);
    if (call(rdram, ctx, runtime, 0x1894A0u, {obj}) == 0)
        return ret(ctx, 0x6A0000u);
    const uint32_t first = g.ld32(obj + 0x84);
    const uint32_t a3 = first != 0 ? g.ld32(first + 0x14) : 0;
    const uint32_t second = g.ld32(obj + 0x8C);
    const uint32_t t0 = second != 0 ? g.ld32(second + 0x14) : 0;
    setReg(ctx, 3, second);
    setReg(ctx, 2, 0x6A0000u);
    call(rdram, ctx, runtime, 0x1691F0u, {4, 0x698B50u, 0, a3, t0});
    for (const uint32_t off : {0x84u, 0x8Cu})
    {
        const uint32_t handle = g.ld32(obj + off);
        setReg(ctx, 2, g.ld32(0x701A70u));
        if (handle == g.ld32(0x701A70u))
            continue;
        const uint32_t live = g.ld32(handle);
        setReg(ctx, 2, live);
        if (live == 0)
            continue;
        g.st32(pair, handle);
        g.st32(pair + 4, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {pair});
    }
    const uint32_t name = g.ld32(obj + 0x9C);
    if (name == 0)
        return retVoid(ctx);
    const int32_t c = static_cast<int8_t>(g.ld8(name));
    setReg(ctx, 2, static_cast<uint32_t>(c));
    if (c == 0)
        return retVoid(ctx);
    if (g.ld32(obj + 0xA4) == 0)
        return ret(ctx, 0x340000u);
    call(rdram, ctx, runtime, 0x190758u, {g.ld32(0x338B2Cu), name});
    retVoid(ctx);
}
