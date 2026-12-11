// 0x1ACB10 MoveInGrid_1ACB10(cursor, obj, pos): an object with no cell (+0x44 = 0xFFFF) just gets the cursor's
// method +0x18/+0x1C. Otherwise moves it from its cell (cells of 0x30 bytes at +8 of the global grid 0x6F81B0,
// count +4) toward pos with 0x1A8330(grid, obj, cell, &pos, &newCell); obj+0 and pos get the position reached,
// +0x44 the new cell's number (0xFFFF for none), and when the cell changed the cursor's weight (+4) moves from
// the old cell's +0x2E to the new one's.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ACB10, MoveInGrid_1ACB10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cursor = arg(ctx, 0), obj = arg(ctx, 1), pos = arg(ctx, 2);
    if (g.ld16(obj + 0x44u) == 0xFFFFu)
    {
        const uint32_t vt = g.ld32(cursor);
        call(rdram, ctx, runtime, g.ld32(vt + 0x1Cu), {cursor + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x18u)))});
        retVoid(ctx);
        return;
    }
    Frame f(ctx, 0x90);
    g.st64(f.at(0x30u), reg64(ctx, 31)); // the prologue's saves, which 0x1A8330 sees next to its out-values
    {
        uint64_t q[10];
        std::memcpy(q, &ctx->r[16], 80);
        const uint32_t offs[5] = {0x80u, 0x70u, 0x60u, 0x50u, 0x40u}; // s0 .. s4
        for (uint32_t k = 0; k < 5; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
    }
    const uint32_t grid = 0x6F81B0u;
    const uint32_t id = g.ld16(obj + 0x44u);
    const uint32_t base = g.ld32(grid + 8u);
    const uint32_t at = f.at(0), newCell = f.at(0x20u), tmp = f.at(0x10u);
    g.st64(at, g.ld64(pos));
    g.st32(at + 8u, g.ld32(pos + 8u));
    const uint32_t cell = base != 0 && id < g.ld32(grid + 4u) ? base + id * 0x30u : 0u;
    call(rdram, ctx, runtime, 0x1A8330u, {grid, obj, cell, at, newCell});
    const uint32_t reached = g.ld32(newCell);
    g.st64(obj, g.ld64(at));
    g.st32(obj + 8u, g.ld32(at + 8u));
    uint32_t newId = 0xFFFFu;
    if (reached != 0 && g.ld32(grid + 8u) != 0)
    {
        const uint32_t idx = (reached - g.ld32(grid + 8u)) / 0x30u;
        if (idx < g.ld32(grid + 4u))
            newId = idx;
    }
    g.st64(tmp, g.ld64(at));
    g.st32(tmp + 8u, g.ld32(at + 8u));
    g.st16(obj + 0x44u, static_cast<uint16_t>(newId));
    const uint32_t now = g.ld32(newCell);
    g.st64(pos, g.ld64(tmp));
    g.st32(pos + 8u, g.ld32(tmp + 8u));
    if (cell == now)
    {
        ret(ctx, now);
        return;
    }
    const uint32_t weight = g.ld16(cursor + 4u);
    g.st16(cell + 0x2Eu, static_cast<uint16_t>(g.ld16(cell + 0x2Eu) - weight));
    const uint32_t to = g.ld32(newCell);
    const uint32_t sum = g.ld16(to + 0x2Eu) + g.ld16(cursor + 4u);
    g.st16(to + 0x2Eu, static_cast<uint16_t>(sum));
    ret(ctx, sum);
}
