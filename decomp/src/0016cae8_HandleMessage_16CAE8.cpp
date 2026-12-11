// 0x16CAE8 HandleMessage_16CAE8(obj, msg): msg = {id, data}. After DoNothing_13C2F0 (0x13C2F0): the id +0xB8 turns it
// on (+0xB4 = 1, logged with VarArgsStub16A060 (0x16A060)(0x694AC8, 0)), the id +0xC0 off (0x694AE8). While on and
// MatchesLookup_16D270 (0x16D270), NameChangedD0 (0x16D218) and LoadAndQuery_170A78 (0x170A78)(+0xB0) all agree: the
// id +0x44 is logged (VarArgsStub1691F0 (0x1691F0)(2, 0x694B08, 0, id ? id->+0x14 : 0)) and starts the timer
// (StartTimerA8 0x16CFD0); the id at 0x6F8880 advances it by data->+8 when +0xAC is set (AdvanceTimerA8 0x16D040).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16CAE8, HandleMessage_16CAE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x13C2F0u);
    if (g.ld32(msg) == g.ld32(obj + 0xB8))
    {
        call(rdram, ctx, runtime, 0x16A060u, {0x694AC8u, 0});
        g.st32(obj + 0xB4, 1);
    }
    if (g.ld32(msg) == g.ld32(obj + 0xC0))
    {
        call(rdram, ctx, runtime, 0x16A060u, {0x694AE8u, 0});
        g.st32(obj + 0xB4, 0);
    }
    if (g.ld32(obj + 0xB4) == 0)
        return ret(ctx, 0u);
    if (call(rdram, ctx, runtime, 0x16D270u, {obj}) == 0)
        return retVoid(ctx);
    if (call(rdram, ctx, runtime, 0x16D218u, {obj}) == 0)
        return retVoid(ctx);
    if (call(rdram, ctx, runtime, 0x170A78u, {g.ld32(obj + 0xB0)}) == 0)
        return retVoid(ctx);
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(obj + 0x44))
    {
        call(rdram, ctx, runtime, 0x1691F0u, {2, 0x694B08u, 0, id != 0 ? g.ld32(id + 0x14) : 0u});
        call(rdram, ctx, runtime, 0x16CFD0u, {obj});
        return retVoid(ctx);
    }
    if (id != g.ld32(0x6F8880u))
        return ret(ctx, 0x700000u);
    if (g.ld32(obj + 0xAC) == 0)
        return ret(ctx, 0u);
    const uint32_t data = g.ld32(msg + 4);
    setReg(ctx, 2, data);
    ctx->f[12] = g.ldf(data + 8);
    call(rdram, ctx, runtime, 0x16D040u, {obj});
    retVoid(ctx);
}
