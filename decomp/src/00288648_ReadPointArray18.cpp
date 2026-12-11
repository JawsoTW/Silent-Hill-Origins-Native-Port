// 0x288648 ReadPointArray18(array, params, stream): empties the array {data, count (-1 = data is an array
// object), flags +8, +0xC, float +0x10, +0x14 = chain of sub-objects, +0x18 = owner}: frees the data (0x24A4C8 for
// -1, else *(0x730FC8 + 0x10C)), then the first sub-object (0x2891A0, its data the same way, the node back to the
// free list *(0x7068D4) through *(0x730FC8 + 0x11C), and the rest of the chain with 0x288A98). Then sets it up from
// params {+4 count, +8 flags (bit 0 -> +8, bit 1 -> +0xC, bit 2 = sub-objects follow), +0xC float}, allocates
// count * 0x18 bytes (*(0x730FC8 + 0x108), flags 0x301A1) and reads them (0x24D518); with flag 4 it finds the
// 0x1A1 chunk (0x249C28) and reads the sub-objects (0x2888C0), pointing each one's +0x18 back at the array.
// Returns the array, or 0 when the allocation, the read or the chunk fails.
// PS2RECOMP-QUIRK: the float at params + 0xC is moved through f0 (left there as in the game).
// (The game has an empty delay loop over the count after the read; it does nothing and is left out.)
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x288648, ReadPointArray18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kRw = 0x730FC8u;
    const uint32_t array = arg(ctx, 0), params = arg(ctx, 1), stream = arg(ctx, 2);

    if (g.ld32(array + 4u) == 0xFFFFFFFFu)
        call(rdram, ctx, runtime, 0x24A4C8u, {g.ld32(array)});
    else if (const uint32_t data = g.ld32(array); data != 0)
        call(rdram, ctx, runtime, g.ld32(kRw + 0x10Cu), {data});
    g.st32(array + 0x0u, 0);
    g.st32(array + 0x4u, 0);
    if (const uint32_t first = g.ld32(array + 0x14u); first != 0)
    {
        call(rdram, ctx, runtime, 0x2891A0u, {first});
        if (const uint32_t sub = g.ld32(array + 0x14u); sub != 0)
        {
            const uint32_t rest = g.ld32(sub + 0x14u);
            if (const uint32_t data = g.ld32(sub); data != 0)
            {
                if (g.ld32(sub + 4u) == 0xFFFFFFFFu)
                    call(rdram, ctx, runtime, 0x24A4C8u, {data});
                else
                    call(rdram, ctx, runtime, g.ld32(kRw + 0x10Cu), {data});
            }
            g.st32(sub, 0);
            call(rdram, ctx, runtime, g.ld32(kRw + 0x11Cu), {g.ld32(0x7068D4u), sub});
            call(rdram, ctx, runtime, 0x288A98u, {rest});
        }
        g.st32(array + 0x14u, 0);
    }

    const uint32_t count = g.ld32(params + 4u);
    g.st32(array + 4u, count);
    ctx->f[0] = fbits(g.ld32(params + 0xCu));
    g.st32(array + 0x18u, array);
    g.st32(array + 0x8u, g.ld32(params + 8u) & 1u);
    g.st32(array + 0x10u, g.ld32(params + 0xCu));
    g.st32(array + 0xCu, static_cast<uint32_t>(static_cast<int32_t>(g.ld32(params + 8u)) >> 1) & 1u);
    const uint32_t data =
        call(rdram, ctx, runtime, g.ld32(kRw + 0x108u), {count * 0x18u, 0x301A1u, g.ld32(params + 8u) & 1u});
    if (data == 0)
        return ret(ctx, 0);
    if (const uint32_t n = g.ld32(array + 4u); n != 0)
    {
        if (call(rdram, ctx, runtime, 0x24D518u, {stream, data, n * 0x18u}) != g.ld32(array + 4u) * 0x18u)
            return ret(ctx, 0);
    }
    g.st32(array, data);
    if (g.ld32(params + 8u) & 4u)
    {
        if (call(rdram, ctx, runtime, 0x249C28u, {stream, 0x1A1u, 0, 0}) == 0)
            return ret(ctx, 0);
        g.st32(array + 0x14u, call(rdram, ctx, runtime, 0x2888C0u, {stream}));
    }
    for (uint32_t sub = g.ld32(array + 0x14u); sub != 0; sub = g.ld32(sub + 0x14u))
        g.st32(sub + 0x18u, array);
    return ret(ctx, array);
}
