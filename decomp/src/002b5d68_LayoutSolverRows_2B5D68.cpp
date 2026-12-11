// 0x2B5D68 LayoutSolverRows_2B5D68(solver, rows, groups, blocks): sets up the solver's sparse rows. The three
// descriptors (rows: +0 array of 0x100-byte row groups, +4 bytes, +8 the body count; groups / blocks: +0 an array,
// +4 count) are copied to the stack, blocks also to solver +0x58. Per body (solver +0x40 used counts, +4 another
// count, both cleared then counted from the groups' bodies A / B at +0xC / +0x2C, -1 none; +8 / +0x44 = the body
// count) and per block (blocks +0: bodies in it) the bodies' first row (+0x34, running over all of them) and first
// row inside the block (+0x10) are set; +0x80 is the total, +0x84 / +0x68 / +0x74 the group count, +0x38 / +0x14 /
// +0x7C the body count, +0x2C the total. Then for each group of each block (groups +0: bytes per block's list) the
// body pair goes to +0x64, and each side's row slot (first row + used, counted up) gets the group's Jacobian
// columns (GatherMatrixColumns_2B5C08 into solver +0 at 0x60 a slot, side 0 / 1), its slot minus the block's first
// slot at +0x70, the group index at +0x28 and its index in the block at +0x1C; +0x4C counts each block's rows,
// +0x20 all of them and +0x50 the blocks. v0 as the game leaves it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2B5D68, LayoutSolverRows_2B5D68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t solver = arg(ctx, 0), rowsAt = arg(ctx, 1), groupsAt = arg(ctx, 2), blocksAt = arg(ctx, 3);
    const Frame frame(ctx, 0x130);
    auto at = [&](uint32_t o) { return frame.at(o); };
    auto inc = [&](uint32_t a) { g.st32(a, g.ld32(a) + 1); };
    // the descriptors on the stack (rows 16 bytes, the others 12), blocks also at solver +0x58
    g.stu64(at(0), g.ldu64(rowsAt));
    g.stu64(at(8), g.ldu64(rowsAt + 8));
    g.stu64(at(0x10), g.ldu64(groupsAt));
    g.st32(at(0x18), g.ld32(groupsAt + 8));
    g.stu64(at(0x20), g.ldu64(blocksAt));
    g.st32(at(0x28), g.ld32(blocksAt + 8));
    g.st32(at(0x30), at(0x10));
    g.stu64(solver + 0x58, g.ldu64(at(0x20)));
    g.st32(solver + 0x60, g.ld32(at(0x28)));
    // the bodies' counts, from the row groups
    {
        const uint32_t n = g.ld32(at(8)), other = g.ld32(solver + 4), used = g.ld32(solver + 0x40);
        for (uint32_t k = 0; k < n; ++k)
        {
            g.st32(used + 4 * k, 0);
            g.st32(other + 4 * k, 0);
        }
    }
    g.st32(solver + 8, g.ld32(at(8)));
    g.st32(solver + 0x44, g.ld32(at(8)));
    {
        const uint32_t groups = g.ld32(at(4)) >> 2, rows = g.ld32(at(0));
        for (uint32_t i = 0; i < groups; ++i)
        {
            const uint32_t a = g.ld32(rows + 0x100 * i + 0xC), b = g.ld32(rows + 0x100 * i + 0x2C);
            for (const uint32_t body : {a, b})
                if (body != 0xFFFFFFFFu)
                {
                    inc(g.ld32(solver + 0x40) + 4 * body);
                    inc(g.ld32(solver + 4) + 4 * body);
                }
        }
    }
    // each block's bodies: their first row overall (+0x34) and inside the block (+0x10)
    uint32_t total = 0;
    if (const uint32_t blockCount = g.ld32(at(0x24)); blockCount != 0)
    {
        const uint32_t list = g.ld32(at(0x20));
        uint32_t e = 0;
        for (uint32_t j = 0; j != blockCount;)
        {
            g.st32(at(0x38), ++j);
            const uint32_t counts = list + 4 * (j - 1);
            if (g.ld32(counts) == 0)
                continue;
            const uint32_t first = g.ld32(solver + 0x34), inside = g.ld32(solver + 0x10), used = g.ld32(solver + 0x40);
            uint32_t local = 0, k = 0;
            do
            {
                g.st32(first + 4 * e, total);
                g.st32(inside + 4 * e, local);
                const uint32_t v = g.ld32(used + 4 * e);
                local += v;
                total += v;
                ++e;
            } while (++k != g.ld32(counts));
        }
    }
    g.st32(solver + 0x80, total);
    g.st32(solver + 0x84, g.ld32(at(4)) >> 2);
    {
        const uint32_t n = g.ld32(at(8));
        g.st32(solver + 0x38, n);
        g.st32(solver + 0x14, n);
        g.st32(solver + 0x7C, n);
        const uint32_t used = g.ld32(solver + 0x40);
        for (uint32_t k = 0; k < n; ++k)
            g.st32(used + 4 * k, 0);
    }
    const uint32_t groupCount = g.ld32(solver + 0x84);
    uint32_t v0 = g.ld32(solver + 0x80);
    const uint32_t blockTotal = g.ld32(g.ld32(at(0x30)) + 4);
    g.st32(solver + 0x2C, v0);
    g.st32(solver + 0x68, groupCount);
    g.st32(solver + 0x74, groupCount);
    // the t1-t5 the game keeps on the stack around GatherMatrixColumns (their upper 64 bits as they came in)
    auto keep = [&](uint32_t o, uint64_t low, int r) {
        uint64_t high;
        std::memcpy(&high, reinterpret_cast<const uint8_t *>(&ctx->r[r]) + 8, 8);
        g.st64(at(o), low);
        g.st64(at(o + 8), high);
    };
    auto wide = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    if (blockTotal != 0)
    {
        g.st32(at(0x34), blockTotal);
        uint32_t group = 0, sum = 0;
        for (uint32_t j = 0;;)
        {
            const uint32_t block = j;
            g.st32(g.ld32(solver + 0x4C) + 4 * block, 0);
            g.st32(at(0x38), ++j);
            uint32_t local = 0;
            if (g.ld32(g.ld32(g.ld32(at(0x30))) + 4 * block) >> 2 != 0)
            {
                uint32_t s = 0;
                do
                {
                    const uint32_t row = g.ld32(at(0)) + 0x100 * group;
                    const uint32_t ends[2] = {g.ld32(row + 0xC), g.ld32(row + 0x2C)};
                    const uint32_t pairAt = g.ld32(solver + 0x64) + 8 * group;
                    g.st32(pairAt, ends[0]);
                    g.st32(pairAt + 4, ends[1]);
                    for (uint32_t side = 0; side < 2; ++side)
                    {
                        const uint32_t body = ends[side];
                        if (body == 0xFFFFFFFFu)
                            continue;
                        const uint32_t slot = g.ld32(g.ld32(solver + 0x34) + 4 * body) + g.ld32(g.ld32(solver + 0x40) + 4 * body);
                        keep(0x40, wide(group), 9);
                        keep(0x50, wide(sum), 10);
                        keep(0x60, wide(8 * group), 11);
                        keep(0x70, wide(0x100 * group), 12);
                        keep(0x80, reg64(ctx, 29), 13);
                        call(rdram, ctx, runtime, 0x2B5C08u, {g.ld32(solver) + 0x60 * slot, side == 0 ? row : g.ld32(at(0)) + 0x100 * group, side});
                        g.st32(g.ld32(solver + 0x70) + 8 * group + 4 * side, slot - sum);
                        inc(g.ld32(solver + 0x40) + 4 * body);
                        g.st32(g.ld32(solver + 0x28) + 4 * slot, group);
                        g.st32(g.ld32(solver + 0x1C) + 4 * slot, local);
                        inc(g.ld32(solver + 0x4C) + 4 * block);
                        inc(solver + 0x20);
                    }
                    ++group;
                    ++local;
                } while (++s != g.ld32(g.ld32(g.ld32(at(0x30))) + 4 * block) >> 2);
            }
            inc(solver + 0x50);
            v0 = g.ld32(g.ld32(solver + 0x4C) + 4 * block);
            sum += v0;
            if (j == g.ld32(at(0x34)))
                break;
        }
    }
    ret(ctx, v0);
}
