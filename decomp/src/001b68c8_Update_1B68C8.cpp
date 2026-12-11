// 0x1B68C8 Update_1B68C8(obj, clock): ForEachChild24_1AEFE0(obj, clock); without a clock that is all. Else
// StepTracks_1B63C8(obj, f12 = clock+4). When the list at +0x28C has entries and its tail's item is set and
// SpanReaches29C(obj, item) says so, AddPick_1B6260(obj) adds the next one unless +0x2A0 is set. Then, when +0x2A4
// is clear and +0x2A0 set, Push_1B26D0(obj+0x44, 0, 0, f12 = 1.0). Returns the last result (or the word tested).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B68C8, Update_1B68C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t obj = arg(ctx, 0), clock = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x1AEFE0u);
    if (clock == 0)
        return retVoid(ctx);
    ctx->f[12] = g.ldf(clock + 4u);
    call(rdram, ctx, runtime, 0x1B63C8u, {obj});
    const uint32_t list = obj + 0x28Cu;
    const uint32_t item = g.ld32(list) != 0 ? g.ld32(g.ld32(list + 8u)) : 0u;
    setReg(ctx, 5, item);
    if (item != 0 && call(rdram, ctx, runtime, 0x1B6CE0u, {obj, item}) != 0 && g.ld32(obj + 0x2A0u) == 0)
        call(rdram, ctx, runtime, 0x1B6260u, {obj});
    const uint32_t busy = g.ld32(obj + 0x2A4u);
    if (busy != 0)
        return ret(ctx, busy);
    const uint32_t waiting = g.ld32(obj + 0x2A0u);
    if (waiting == 0)
        return ret(ctx, 0);
    ctx->f[12] = 1.0f;
    call(rdram, ctx, runtime, 0x1B26D0u, {g.ld32(obj + 0x44u), 0u, 0u});
    retVoid(ctx);
}
