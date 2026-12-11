// 0x2E14B0 ArenaAlloc(arena, size, align): finds room for size bytes (+ a 12-byte header {next, prev, size}) aligned to
// align (a power of two) in a gap between the arena's blocks (list from arena->+8, next at +0, used size +8, ending at
// arena->+0xC) and links the new block in after the block before the gap. Returns the address after the header, or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2E14B0, ArenaAlloc, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t arena = arg(ctx, 0), size = arg(ctx, 1), align = arg(ctx, 2);
    const uint32_t need = size + 0xC;
    uint32_t blk = g.ld32(arena + 8), next = g.ld32(blk), at = 0;
    for (;;)
    {
        uint32_t used = g.ld32(blk + 8);
        if (!(next - blk - 0xC - used < need))
        {
            used += 0xC;
            at = ((blk + used + 0xB + align) & (0u - align)) - 0xC;
            if (next < at + need || at < blk + used)
                at = 0;
            else
                break;
        }
        if (next == g.ld32(arena + 0xC))
            break;
        blk = next;
        next = g.ld32(blk);
    }
    if (at == 0)
        return ret(ctx, 0);
    const uint32_t after = g.ld32(blk);
    g.st32(at + 4, blk);
    g.st32(at, after);
    if (after != g.ld32(arena + 0xC))
        g.st32(after + 4, at);
    const uint32_t before = g.ld32(at + 4);
    if (before != g.ld32(arena + 0xC))
        g.st32(before, at);
    g.st32(at + 8, size);
    ret(ctx, at + 0xC);
}
