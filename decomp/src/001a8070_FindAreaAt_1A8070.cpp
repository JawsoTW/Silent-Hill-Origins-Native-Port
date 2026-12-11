// 0x1A8070 FindAreaAt_1A8070(self, pos): the first of self's areas (+8 array of 0x30-byte entries, +4 count) that
// holds pos (Call1A7678XZ(area, pos)), or 0. With a grid (+0x10) it only looks through the grid cell for pos
// (GridCellAt_1A8C08(0x6F8200, pos): {+0 list {items, +0x200 count}, +4 cursor}), from the cell's cursor on.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A8070, FindAreaAt_1A8070, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x50}, {20, 0x20}, {16, 0x60}, {18, 0x40}, {19, 0x30}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    const uint32_t self = arg(ctx, 0), pos = arg(ctx, 1);
    const uint64_t posReg = reg64(ctx, 5);
    const auto finish = [&](uint64_t result) {
        setReg64(ctx, 2, result);
        for (const auto &s : saves)
            std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
        retVoid(ctx);
    };
    // Whether area holds pos.
    const auto holds = [&](uint64_t area) {
        setReg64(ctx, 4, area);
        setReg64(ctx, 5, posReg);
        call(rdram, ctx, runtime, 0x1A7FF0u, {}); // Call1A7678XZ(area, pos)
        return reg64(ctx, 2) != 0;
    };
    setReg64(ctx, 17, reg64(ctx, 4));
    setReg(ctx, 2, g.ld32(self + 8u));
    setReg64(ctx, 20, posReg);
    if (g.ld32(self + 8u) == 0)
        return finish(0);
    setReg(ctx, 2, g.ld32(self + 0x10u));
    setReg(ctx, 4, 0x700000u);
    if (g.ld32(self + 0x10u) != 0)
    {
        // The grid: the areas listed in pos's cell.
        setReg64(ctx, 5, posReg);
        setReg(ctx, 4, 0x6F8200u);
        call(rdram, ctx, runtime, 0x1A8A80u, {}); // GridCellAt_1A8C08(0x6F8200, pos)
        const uint32_t cell = static_cast<uint32_t>(reg64(ctx, 2));
        setReg(ctx, 17, cell);
        const uint32_t list = g.ld32(cell);
        setReg(ctx, 2, list);
        setReg(ctx, 3, g.ld32(list + 0x200u));
        if (g.ld32(list + 0x200u) == 0)
            return finish(0);
        for (;;)
        {
            const uint32_t items = g.ld32(cell);
            const uint32_t cursor = g.ld32(cell + 4u);
            setReg(ctx, 5, cursor);
            const uint32_t end = items + (g.ld32(items + 0x200u) << 2);
            setReg(ctx, 3, end);
            setReg(ctx, 2, cursor + 4u);
            uint32_t area = 0;
            if (cursor != end)
            {
                area = g.ld32(cursor);
                setReg(ctx, 3, area);
                g.st32(cell + 4u, cursor + 4u);
            }
            setReg(ctx, 16, area);
            setReg(ctx, 4, area);
            if (area == 0)
                return finish(0);
            if (holds(area))
                return finish(area);
        }
    }

    // No grid: every area in turn.
    ctx->f[0] = g.ldf(pos);
    setReg(ctx, 18, 0u);
    ctx->f[1] = g.ldf(pos + 8u);
    setReg(ctx, 2, g.ld32(self + 4u));
    g.stf(frame.at(0u), ctx->f[0]);
    g.stf(frame.at(4u), ctx->f[1]);
    if (g.ld32(self + 4u) == 0)
        return finish(0);
    setReg(ctx, 19, 0u);
    for (uint32_t i = 0;;)
    {
        const uint32_t area = g.ld32(self + 8u) + 0x30u * i;
        setReg(ctx, 16, area);
        setReg(ctx, 18, i + 1u);
        if (holds(area))
            return finish(area);
        ++i;
        const bool more = i < g.ld32(self + 4u);
        setReg(ctx, 19, 0x30u * i);
        if (!more)
            return finish(0);
    }
}
