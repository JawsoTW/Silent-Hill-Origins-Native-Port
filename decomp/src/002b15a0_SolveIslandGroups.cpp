// 0x2B15A0 SolveIslandGroups (world): runs the solver (0x2B07F0) over the island groups at world+0xC4 (+4 count, +0x10 records of 0x28 with the
// row count at +0x1C), taking as many groups at a time as fit in world+0x48 rows. The solver's array pointers (solver at
// world+0x70 -> +0 -> +0x10, twelve 8-byte slots from +0) are copied to a stack table whose second words point at a
// rows-left record (+0x58 table + +0x5C used, +0x60 - used); +0x5C grows by what each run used. Returns world, or 0 when
// a group alone does not fit
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x2B15A0, SolveIslandGroups, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x140);
    const uint32_t world = arg(ctx, 0), groups = world + 0xC4;
    const uint32_t sp = frame.at(0), table = sp + 0x20, rowsLeft = sp + 0x78, info = sp + 0x90;
    const uint32_t solver = g.ld32(g.ld32(g.ld32(world + 0x70)) + 0x10);
    g.st32(solver + 0x5C, 0);
    // the slot order the game copies in (the 0x38 slot is not used)
    static const uint32_t kSlots[] = {0x00, 0x08, 0x10, 0x40, 0x50, 0x18, 0x20, 0x28, 0x30, 0x48};
    for (uint32_t slot : kSlots)
    {
        g.stu64(table + slot, g.ldu64(solver + slot));
        g.st32(table + slot + 4, rowsLeft);
    }
    if (g.ld32(groups + 4) == 0)
    {
        ret(ctx, world);
        return;
    }
    uint32_t first = 0;
    do
    {
        const uint32_t count = g.ld32(groups + 4);
        uint32_t rows = 0, taken = 0;
        if (first != count)
        {
            const uint32_t records = g.ld32(groups + 0x10), limit = g.ld32(world + 0x48);
            uint32_t at = records + first * 0x28 + 0x1C;
            if (!(limit < g.ld32(at)))
            {
                rows = g.ld32(at);
                taken = 1;
                for (uint32_t i = first + 1; i != count; ++i)
                {
                    at += 0x28;
                    const uint32_t next = g.ld32(at);
                    if (limit < rows + next)
                        break;
                    rows += next;
                    ++taken;
                }
            }
        }
        if (taken == 0)
        {
            ret(ctx, 0);
            return;
        }
        g.st32(info + 4, taken);
        g.st32(info, g.ld32(groups));
        const uint32_t body = g.ld32(g.ld32(world + 0x70));
        const uint32_t used = g.ld32(solver + 0x5C);
        const uint32_t rowAt = g.ld32(solver + 0x58) + used * 4, left = g.ld32(solver + 0x60) - used;
        g.st32(sp, world);
        const uint32_t start = first * 0x28;
        first += taken;
        const uint32_t step = g.ld32(world + 0x404);
        g.stu64(sp + 8, g.ldu64(world + 0xF4));
        g.st32(sp + 0x10, step);
        g.st32(sp + 0x18, world + 0x408);
        g.st32(rowsLeft, rowAt);
        g.st32(info + 0x10, g.ld32(groups + 0x10) + start);
        ctx->f[12] = fbits(g.ld32(body + 0xC));
        g.st32(rowsLeft + 8, left);
        jal(rdram, ctx, runtime, 0x2B07F0u, {table, world + 0x9C, world + 0x168, world + 0xFC, world + 0x2C4, world + 0x364, world + 0xA8, info});
        g.st32(solver + 0x5C, g.ld32(solver + 0x5C) + g.ld32(rowsLeft + 4));
    } while (first != g.ld32(groups + 4));
    ret(ctx, world);
}
