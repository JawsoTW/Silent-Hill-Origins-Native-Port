// 0x1835D8 Destruct_1835D8(obj, flags): vtables 0x697FD0 (+0x3C) / 0x697FF0 (+0x34), unregisters +0x38 from 0x6CBD00
// and 0x6CBCF0 (ReleaseRef 0x1FEC30; func_1FEB08 0x1FEB08 on 0x6CBD00, 0x6CBCF0, 0x6CBCF8), clears the word its
// target (+0xA0->+0x20) points at, and while running (+0x9C) tells 0x6CBCF8 its name ({handle, obj + 0x8C} to
// NotifyAndRelease 0x1FF460 unless null or empty), stops (ClearField9C_183EE8 0x183EE8) and unregisters from 0x6F8880.
// Ends with Destroy_111978 (0x111978)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1835D8, Destruct_1835D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x80);
    const uint32_t listener = obj + 0x38, pair = frame.at(0);
    g.st32(obj + 0x3C, 0x697FD0u);
    g.st32(obj + 0x34, 0x697FF0u);
    setReg(ctx, 2, 0x697FD0u);
    setReg(ctx, 3, 0x697FF0u);
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6CBD00u});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6CBCF0u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6CBD00u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6CBCF0u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6CBCF8u});
    if (const uint32_t target = g.ld32(obj + 0xA0); target != 0)
        if (const uint32_t word = g.ld32(target + 0x20); word != 0)
            g.st32(word, 0);
    if (g.ld32(obj + 0x9C) != 0)
    {
        const uint32_t handle = g.ld32(0x6CBCF8u);
        setReg(ctx, 5, obj + 0x8C);
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        {
            g.st32(pair, handle);
            g.st32(pair + 4, obj + 0x8C);
            call(rdram, ctx, runtime, 0x1FF460u, {pair, obj + 0x8C});
        }
        call(rdram, ctx, runtime, 0x183EE8u, {obj});
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    }
    else
        setReg(ctx, 2, 0x700000u);
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x111978u);
    retVoid(ctx);
}
