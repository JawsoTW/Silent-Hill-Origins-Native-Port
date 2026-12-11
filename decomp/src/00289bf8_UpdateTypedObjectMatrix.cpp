// 0x289BF8 UpdateTypedObjectMatrix(object): with flag 4 (+8) set: when flag 2 is also set, pushes the body (+0x10,
// 0x287570), copies the current matrix (0x287920) to +0x50, works out +0xD0 from it (0x24B9F0(+0xD0, +0x50)) and
// clears flag 2; otherwise pushes the matrix at +0x50 (0x287850); then pops (0x287818). Returns the object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x289BF8, UpdateTypedObjectMatrix, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    const uint32_t flags = g.ld32(object + 8u);
    if ((flags & 4u) == 0)
        return ret(ctx, object);
    if (flags & 2u)
    {
        call(rdram, ctx, runtime, 0x287570u, {object + 0x10u});
        const uint32_t matrix = call(rdram, ctx, runtime, 0x287920u);
        uint64_t last[2] = {};
        for (uint32_t row = 0; row < 4; ++row) // lq / sq: 16-byte aligned
        {
            const uint32_t from = (matrix + row * 0x10u) & ~0xFu, to = (object + 0x50u + row * 0x10u) & ~0xFu;
            last[0] = g.ld64(from);
            last[1] = g.ld64(from + 8u);
            g.st64(to, last[0]);
            g.st64(to + 8u, last[1]);
        }
        setReg64(ctx, 6, g.ld64((matrix + 0x20u) & ~0xFu)); // the game leaves the third row in a2 (low half)
        call(rdram, ctx, runtime, 0x24B9F0u, {object + 0xD0u, object + 0x50u});
        g.st32(object + 8u, g.ld32(object + 8u) & ~2u);
    }
    else
        call(rdram, ctx, runtime, 0x287850u, {object + 0x50u});
    call(rdram, ctx, runtime, 0x287818u);
    return ret(ctx, object);
}
