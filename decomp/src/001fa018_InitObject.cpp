// 0x1FA018 InitObject(ob): libgcc's init_object (frame.c, GCC 2.9x): sorts a registered object's fdes. ob: pc_begin
// +0, pc_end +4, fde_begin +8, fde_array +0xC (before this: 0, or a 0-ended list of fde chains), count +0x10.
// Counts the fdes (count_fdes 0x1F9F48 over every chain), takes the two sort arrays (malloc 0x3151C8, count * 4
// each, not checked), adds every fde (add_fdes 0x1F9F90, which also widens pc_begin/pc_end, started at -1 and 0),
// then end_fde_sort 0x1F9CE0 gives the sorted array, stored at +0xC with the pc range.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FA018, InitObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80); // the fde_accumulator at +0 (linear +0/+4, erratic +8/+0xC), pc_begin +0x10, pc_end +0x14
    const uint32_t ob = arg(ctx, 0);
    const uint32_t accu = frame.at(0), pcBegin = frame.at(0x10), pcEnd = frame.at(0x14);
    const uint32_t chains = g.ld32(ob + 0xCu);
    uint32_t count = 0;
    if (chains == 0)
        count = call(rdram, ctx, runtime, 0x1F9F48u, {g.ld32(ob + 8u)});
    else
        for (uint32_t at = chains; g.ld32(at) != 0; at += 4)
            count += call(rdram, ctx, runtime, 0x1F9F48u, {g.ld32(at)});
    g.st32(ob + 0x10u, count);
    g.st32(accu, call(rdram, ctx, runtime, 0x3151C8u, {count << 2}));      // linear.array
    g.st32(accu + 8u, call(rdram, ctx, runtime, 0x3151C8u, {count << 2})); // erratic.array
    g.st32(pcBegin, 0xFFFFFFFFu);
    g.st32(accu + 4u, 0);
    g.st32(accu + 0xCu, 0);
    g.st32(pcEnd, 0);
    const uint32_t chains2 = g.ld32(ob + 0xCu);
    if (chains2 == 0)
        call(rdram, ctx, runtime, 0x1F9F90u, {g.ld32(ob + 8u), accu, pcBegin, pcEnd});
    else
        for (uint32_t at = chains2; g.ld32(at) != 0; at += 4)
            call(rdram, ctx, runtime, 0x1F9F90u, {g.ld32(at), accu, pcBegin, pcEnd});
    const uint32_t sorted = call(rdram, ctx, runtime, 0x1F9CE0u, {accu, count});
    g.st32(ob + 0xCu, sorted);
    g.st32(ob + 4u, g.ld32(pcEnd));
    g.st32(ob, g.ld32(pcBegin));
    ret(ctx, sorted);
}
