// 0x28D2B0 DestroyObject28D2B0(object): drops a reference to the object's shared data (+0xB0: {array holder, count
// +4, extra +8}). The last one destroys each 12-byte entry of the array that has a first part (0x288A98(entry[+4]),
// then 0x28F030(entry[+8])), the array (0x24A4C8), the extra (0x256C20, then cleared) and the shared data itself
// (*0x7310D4 via 0x730FC8 + 0x10C). Then the object's +0xB8 (its +4 detached with 0x255FC0(x, 0) and destroyed with
// 0x226348 first, then 0x2554D0) and +0xB4 (*0x7310D4, then cleared) go. Returns 1.
// (The game unrolls the entry loop by four; the calls come in the same order.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x28D2B0, DestroyObject28D2B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    const uint32_t shared = g.ld32(object + 0xB0u);
    const uint32_t references = g.ld32(shared + 4u) - 1u;
    g.st32(shared + 4u, references);
    if (references == 0)
    {
        const int32_t count = static_cast<int32_t>(call(rdram, ctx, runtime, 0x24A530u, {g.ld32(shared)}));
        const uint32_t entries = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(shared)});
        for (int32_t i = 0; i < count; ++i)
        {
            const uint32_t entry = entries + static_cast<uint32_t>(i) * 12u;
            if (const uint32_t first = g.ld32(entry + 4u); first != 0)
            {
                call(rdram, ctx, runtime, 0x288A98u, {first});
                call(rdram, ctx, runtime, 0x28F030u, {g.ld32(entry + 8u)});
            }
        }
        call(rdram, ctx, runtime, 0x24A4C8u, {g.ld32(shared)});
        if (const uint32_t extra = g.ld32(shared + 8u); extra != 0)
        {
            call(rdram, ctx, runtime, 0x256C20u, {extra});
            g.st32(shared + 8u, 0);
        }
        call(rdram, ctx, runtime, g.ld32(0x730FC8u + 0x10Cu), {shared});
    }
    if (const uint32_t attached = g.ld32(object + 0xB8u); attached != 0)
    {
        if (const uint32_t inner = g.ld32(attached + 4u); inner != 0)
        {
            call(rdram, ctx, runtime, 0x255FC0u, {attached, 0});
            call(rdram, ctx, runtime, 0x226348u, {inner});
        }
        call(rdram, ctx, runtime, 0x2554D0u, {g.ld32(object + 0xB8u)});
    }
    if (const uint32_t data = g.ld32(object + 0xB4u); data != 0)
    {
        call(rdram, ctx, runtime, g.ld32(0x7310D4u), {data});
        g.st32(object + 0xB4u, 0);
    }
    return ret(ctx, 1);
}
