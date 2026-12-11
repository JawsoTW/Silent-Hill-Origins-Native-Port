// 0x16E898 Destruct_16E898(obj, flags): vtables 0x694EB0 (+0x3C) / 0x694ED0 (+0x34), unregisters the listener +0x38
// from +0x44 (if set), its refs +0xBC / +0xC4 and 0x6F8880 (ReleaseRef 0x1FEC30; func_1FEB08 0x1FEB08 on +0x48, +0x50,
// +0xBC, +0xC4), deletes the refs +0xC4, +0xBC, +0x50, +0x48 (DeletingDtor_1FEFB0 0x1FEFB0 with 2) and ends with
// Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16E898, Destruct_16E898, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x80);
    const uint32_t listener = obj + 0x38;
    g.st32(obj + 0x3C, 0x694EB0u);
    g.st32(obj + 0x34, 0x694ED0u);
    setReg(ctx, 2, 0x694EB0u);
    setReg(ctx, 3, 0x694ED0u);
    if (const uint32_t from = g.ld32(obj + 0x44); from != 0)
        call(rdram, ctx, runtime, 0x1FEC30u, {listener, from});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x48});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x50});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, obj + 0xBC});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xBC});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, obj + 0xC4});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xC4});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6F8880u});
    for (const uint32_t ref : {obj + 0xC4, obj + 0xBC, obj + 0x50, obj + 0x48})
        call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
