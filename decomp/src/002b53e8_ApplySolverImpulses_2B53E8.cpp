// 0x2B53E8 ApplySolverImpulses_2B53E8(velocities, outList, blockPtrs, blockList, {sources, ids} in t0, rows t1,
// pairs t2, lambdasA t3, stack: lambdasB): the solver's last step. The four list descriptors (rows: +0 array, +4
// bytes; the others +0 array, +4 count) are copied to the stack, as is the {sources, ids} pair (t0, 64 bits). For
// each pair (pairs: two body slots, -1 none) the block at blockPtrs[k] and the 0x40-byte one blockList[k] are
// cleared (their two vectors, +0xC / +0x1C / +0x2C / +0x3C kept) and both lists get the pair count; each row group
// (0x100 bytes: +0xC / +0x2C -1 when its body A / B is missing, +0x1C / +0x3C the pair slot) adds its Jacobian
// times lambdasA / lambdasB into those blocks (AddJacobianTimesLambda_2B51C8, 0 for A, 1 for B). Each listed body
// id's velocity (32 bytes) is set from its source (+0xC / +0x1C cleared) and the out entries are cleared (their
// count = the id count). Then each pair's body A velocity gets blockPtrs[k]'s first 32 bytes and out[A] the
// block's, body B the second 32 bytes. v0 / f0 as the game leaves them.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x2B53E8, ApplySolverImpulses_2B53E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t velWord = reg64(ctx, 4), srcWord = reg64(ctx, 8);
    const uint32_t outList = arg(ctx, 1), blockPtrs = arg(ctx, 2), blockList = arg(ctx, 3);
    const uint32_t rowsAt = reg(ctx, 9), pairsAt = reg(ctx, 10), lambdasAAt = reg(ctx, 11);
    const Frame frame(ctx, 0x1B0);
    auto at = [&](uint32_t o) { return frame.at(o); };
    auto copy = [&](uint32_t to, uint32_t from, uint32_t bytes) {
        for (uint32_t o = 0; o < bytes; o += 8)
            g.stu64(to + o, g.ldu64(from + o));
    };
    // the descriptors on the stack
    g.st64(at(0), velWord);
    g.st32(at(0xF0), outList);
    g.st64(at(0x10), srcWord);
    g.st32(at(0xF8), at(0x30));
    copy(at(0x20), rowsAt, 0x10);
    g.st32(at(0xF4), blockPtrs);
    g.stu64(at(0x30), g.ldu64(pairsAt));
    g.st32(at(0x38), g.ld32(pairsAt + 8));
    g.stu64(at(0x40), g.ldu64(lambdasAAt));
    g.st32(at(0x48), g.ld32(lambdasAAt + 8));
    g.st32(at(0xFC), at(0x40));
    const uint32_t lambdasBAt = g.ld32(at(0x1B0));
    g.stu64(at(0x50), g.ldu64(lambdasBAt));
    g.st32(at(0x58), g.ld32(lambdasBAt + 8));
    g.st32(at(0x100), at(0x50));
    const uint32_t idsAt = g.ld32(at(0x14));
    g.stu64(at(0x60), g.ldu64(idsAt));
    g.st32(at(0x68), g.ld32(idsAt + 8));
    // clear the blocks (two vectors each, the fourth words kept)
    const uint32_t pairCount = g.ld32(g.ld32(at(0xF8)) + 4);
    for (uint32_t k = 0; k < pairCount; ++k)
    {
        const uint32_t a = g.ld32(g.ld32(blockPtrs) + 4 * k), b = g.ld32(blockList) + 0x40 * k;
        for (const uint32_t o : {0x38u, 0x0u, 0x4u, 0x8u, 0x10u, 0x14u, 0x18u, 0x20u, 0x24u, 0x28u, 0x30u, 0x34u})
            g.st32(a + o, 0);
        for (const uint32_t o : {0x0u, 0x4u, 0x8u, 0x10u, 0x14u, 0x18u, 0x20u, 0x24u, 0x28u, 0x30u, 0x34u, 0x38u})
            g.st32(b + o, 0);
    }
    {
        const uint32_t count = g.ld32(g.ld32(at(0xF8)) + 4);
        g.st32(g.ld32(at(0xF4)) + 4, count);
        g.st32(blockList + 4, count);
    }
    // J^T lambda into the blocks
    if (const uint32_t groups = g.ld32(at(0x24)) >> 2; groups != 0)
    {
        g.st32(at(0x104), groups);
        for (uint32_t s = 0; s != g.ld32(at(0x104)); ++s)
        {
            const uint32_t row = g.ld32(at(0x20)) + 0x100 * s;
            const uint32_t slotA = g.ld32(row + 0x1C), hasB = g.ld32(row + 0x2C), slotB = g.ld32(row + 0x3C);
            if (g.ld32(row + 0xC) != 0xFFFFFFFFu)
            {
                call(rdram, ctx, runtime, 0x2B51C8u, {g.ld32(g.ld32(g.ld32(at(0xF4))) + 4 * slotA), row, g.ld32(g.ld32(at(0xFC))) + 0x10 * s, 0});
                call(rdram, ctx, runtime, 0x2B51C8u, {g.ld32(blockList) + 0x40 * slotA, g.ld32(at(0x20)) + 0x100 * s, g.ld32(g.ld32(at(0x100))) + 0x10 * s, 0});
            }
            if (hasB != 0xFFFFFFFFu)
            {
                const uint32_t rowB = g.ld32(at(0x20)) + 0x100 * s;
                call(rdram, ctx, runtime, 0x2B51C8u, {g.ld32(g.ld32(g.ld32(at(0xF4))) + 4 * slotB), rowB, g.ld32(g.ld32(at(0xFC))) + 0x10 * s, 1});
                call(rdram, ctx, runtime, 0x2B51C8u, {g.ld32(blockList) + 0x40 * slotB, rowB, g.ld32(g.ld32(at(0x100))) + 0x10 * s, 1});
            }
        }
    }
    // each listed body's velocity from its source; the out entries cleared
    const uint32_t idCount = g.ld32(at(0x64));
    if (idCount != 0)
    {
        uint32_t out = g.ld32(g.ld32(at(0xF0)));
        const uint32_t vel = g.ld32(at(0)), src = g.ld32(at(0x10)), ids = g.ld32(at(0x60));
        for (uint32_t k = 0; k != g.ld32(at(0x64)); ++k, out += 0x20)
        {
            const uint32_t id = g.ld32(ids + 4 * k), from = src + 32 * id, to = vel + 32 * id;
            g.st32(to + 0x1C, 0);
            g.st32(to, g.ld32(from));
            g.st32(to + 0xC, 0);
            g.st32(to + 4, g.ld32(from + 4));
            g.st32(out + 0xC, 0);
            g.st32(out + 0x1C, 0);
            for (const uint32_t o : {0x8u, 0x10u, 0x14u, 0x18u})
                g.st32(to + o, g.ld32(from + o));
            ctx->f[0] = g.ldf(from + 0x18);
            for (const uint32_t o : {0x0u, 0x4u, 0x8u, 0x10u, 0x14u, 0x18u})
                g.st32(out + o, 0);
        }
    }
    g.st32(g.ld32(at(0xF0)) + 4, g.ld32(at(0x64)));
    // each pair's blocks into its bodies' velocities and out entries (through stack copies, as the game has it)
    uint64_t v0 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(at(0x64)))));
    const uint32_t pairsTotal = g.ld32(g.ld32(at(0xF8)) + 4);
    for (uint32_t s = 0; s < pairsTotal; ++s)
    {
        const uint32_t pair = g.ld32(g.ld32(at(0xF8))) + 8 * s;
        v0 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(pair)));
        const uint32_t bodies[2] = {g.ld32(pair), g.ld32(pair + 4)};
        for (uint32_t side = 0; side < 2; ++side)
        {
            if (bodies[side] == 0xFFFFFFFFu)
                continue;
            const uint32_t half = 0x20 * side, copyAt = at(0x70 + 0x40 * side);
            copy(copyAt, g.ld32(g.ld32(g.ld32(at(0xF4))) + 4 * s) + half, 0x20);
            const uint32_t block = g.ld32(blockList) + 0x40 * s + half;
            const uint32_t vel = g.ld32(at(0)) + 32 * g.ld32(g.ld32(at(0x60)) + 4 * bodies[side]);
            const uint32_t out = 32 * bodies[side] + g.ld32(g.ld32(at(0xF0)));
            v0 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(vel)));
            for (const uint32_t o : {0x0u, 0x4u, 0x8u, 0x10u, 0x14u, 0x18u})
                g.stf(vel + o, FPU_ADD_S(g.ldf(vel + o), g.ldf(copyAt + o)));
            copy(copyAt + 0x20, block, 0x20);
            if (side == 0)
                v0 = g.ldu64(block + 0x10);
            for (const uint32_t o : {0x0u, 0x4u, 0x8u, 0x10u, 0x14u, 0x18u})
                g.stf(out + o, FPU_ADD_S(g.ldf(out + o), g.ldf(copyAt + 0x20 + o)));
            ctx->f[0] = g.ldf(copyAt + 0x38);
        }
    }
    setReg64(ctx, 2, v0);
    retVoid(ctx);
}
