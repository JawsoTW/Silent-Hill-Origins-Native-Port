// 0x28B770 DestroyRecordList(object): the type-1 destroy handler: releases the extra list (+0xB8, 0x24A4C8) when
// there is one, then destroys each record (0x110 bytes; array 0x24A4A8(+0xB0), count +0xB4) with 0x2895E0 for as long
// as everything succeeds, and last releases the record list itself (0x24A4C8(+0xB0)); returns 1 when every step
// succeeded, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x28B770, DestroyRecordList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    bool ok = true;
    const uint32_t extra = g.ld32(object + 0xB8u);
    if (extra != 0)
        ok = call(rdram, ctx, runtime, 0x24A4C8u, {extra}) != 0;
    const uint32_t base = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(object + 0xB0u)});
    const uint32_t end = base + g.ld32(object + 0xB4u) * 0x110u;
    const uint32_t first = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(object + 0xB0u), 0x110u});
    for (uint32_t record = first; record != end; record += 0x110u)
        ok = ok && call(rdram, ctx, runtime, 0x2895E0u, {record}) != 0;
    if (!ok)
        return ret(ctx, 0);
    return ret(ctx, call(rdram, ctx, runtime, 0x24A4C8u, {g.ld32(object + 0xB0u)}) != 0 ? 1u : 0u);
}
