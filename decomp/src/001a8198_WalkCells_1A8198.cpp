// 0x1A8198 WalkCells_1A8198(grid, from, cell, to, &at): walks the grid's cells (0x30 bytes from +8, count +4)
// from cell toward to (x/z of both kept on the stack) with 0x1A7358(cell, &line, &next, &u, &v), storing each
// cell reached in *at; result 2 means go on to the cell next (0xFFFF = none, a blocked cell (+0x2E & 0x8000) or
// over 1000 steps stops with 0). Returns whether the last step gave 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A8198, WalkCells_1A8198, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t grid = arg(ctx, 0), from = arg(ctx, 1), cell = arg(ctx, 2), to = arg(ctx, 3), at = arg(ctx, 4);
    Frame f(ctx, 0xE0);
    g.st64(f.at(0x60u), reg64(ctx, 31)); // the prologue's saves, which 0x1A7358 sees next to its out-values
    {
        uint64_t q[14];
        std::memcpy(q, &ctx->r[16], 112);
        const uint32_t offs[7] = {0xD0u, 0xC0u, 0xB0u, 0xA0u, 0x90u, 0x80u, 0x70u}; // s0 .. s6
        for (uint32_t k = 0; k < 7; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
    }
    ctx->f[2] = g.ldf(from + 8u);
    ctx->f[3] = g.ldf(to + 8u);
    ctx->f[0] = g.ldf(from);
    ctx->f[1] = g.ldf(to);
    g.stf(f.at(0), ctx->f[0]);
    g.stf(f.at(4u), ctx->f[2]);
    g.stf(f.at(0x10u), ctx->f[1]);
    g.stf(f.at(0x14u), ctx->f[3]);
    const uint32_t line = f.at(0x20u), next = f.at(0x50u), u = f.at(0x54u), v = f.at(0x40u);
    g.st64(line, g.ld64(f.at(0)));
    g.st64(line + 8u, g.ld64(f.at(0x10u)));
    g.st32(f.at(0x38u), 0);
    if (reg64(ctx, 6) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t base = g.ld32(grid + 8u);
    uint16_t start = 0xFFFFu;
    if (base != 0)
    {
        const uint32_t idx = (cell - base) / 0x30u;
        if (idx < g.ld32(grid + 4u))
            start = static_cast<uint16_t>(idx);
    }
    g.st16(next, start);
    g.st32(at, cell);
    setReg64(ctx, 4, reg64(ctx, 6));
    uint32_t steps = 0;
    for (;;)
    {
        call(rdram, ctx, runtime, 0x1A7358u, {static_cast<uint32_t>(reg64(ctx, 4)), line, next, u, v});
        const uint64_t r = reg64(ctx, 2);
        if (r != 2)
        {
            ret(ctx, r == 1 ? 1u : 0u);
            return;
        }
        const uint32_t id = g.ld16(next);
        if (id == 0xFFFFu || steps >= 1000u)
        {
            ret(ctx, 0);
            return;
        }
        ++steps;
        const uint32_t cells = g.ld32(grid + 8u);
        const uint32_t c = cells == 0 ? 0u : id < g.ld32(grid + 4u) ? cells + id * 0x30u : 0u;
        if (g.ld16(c + 0x2Eu) & 0x8000u)
        {
            ret(ctx, 0);
            return;
        }
        g.st32(at, c);
        setReg(ctx, 4, c);
    }
}
