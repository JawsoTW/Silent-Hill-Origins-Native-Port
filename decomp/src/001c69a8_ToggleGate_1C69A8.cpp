// 0x1C69A8 ToggleGate_1C69A8(puzzle, i): gate i (state words from +0x278; the table at 0x69F1B8, 32 bytes each)
// opens when its open area ({+4, +8, +0xC, +0x10}, adjusted by 0x1B3680) is free (0x1B70C8(*(+0x260), &area)):
// +0x290 = 1, 0x1C6FD8(puzzle, i, 1), the mechanism's method 0x50 (on *(+0x264), vtable +0x34) with 0, and it
// closes the two linked gates (+0x18 / +0x1C) that are open. An open gate closes when its closed area ({+0, +8,
// +0xC, +0x10}) is free: +0x290 = 0, 0x1C6FD8(puzzle, i, 0), method 0x50 with 1. Returns 1 when it moved, else 0.
// the game returns through the saved ra, which 0x1B3680's last out-parameter can overwrite
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C69A8, ToggleGate_1C69A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t puzzle = arg(ctx, 0), i = arg(ctx, 1);
    const uint32_t states = puzzle + 0x278u, gate = 0x69F1B8u + i * 32u;
    Frame f(ctx, 0x70);
    {
        uint64_t q[10];
        std::memcpy(q, &ctx->r[16], 80);
        const uint32_t offs[5] = {0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s4
        for (uint32_t k = 0; k < 5; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    const uint32_t area = f.at(0);
    auto finish = [&](uint32_t v0)
    {
        setReg64(ctx, 31, g.ld64(f.at(0x10u)));
        ret(ctx, v0);
    };
    auto mechanism = [&](uint32_t value)
    {
        const uint32_t m = g.ld32(puzzle + 0x264u);
        const uint32_t vtable = g.ld32(m + 0x34u);
        const uint32_t self = m + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 0x50u))));
        const uint32_t method = g.ld32(vtable + 0x54u);
        setReg(ctx, 6, value == 0 ? method : m); // left from the vtable lookup
        call(rdram, ctx, runtime, method, {self, value});
    };
    if (g.ld32(states + i * 4u) == 0)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {area, 0, 0x10u});
        g.st32(area, g.ld32(gate + 4u));
        g.st32(area + 4u, g.ld32(gate + 8u));
        g.st32(area + 8u, g.ld32(gate + 0xCu));
        g.st32(area + 0xCu, g.ld32(gate + 0x10u));
        setReg(ctx, 8, gate);
        setReg(ctx, 9, gate);
        call(rdram, ctx, runtime, 0x1B3680u, {area, area | 4u, area | 8u, area | 0xCu});
        if (call(rdram, ctx, runtime, 0x1B70C8u, {g.ld32(puzzle + 0x260u), area}) == 0)
        {
            finish(0);
            return;
        }
        g.st32(puzzle + 0x290u, 1);
        call(rdram, ctx, runtime, 0x1C6FD8u, {puzzle, i, 1});
        mechanism(0);
        for (uint32_t link = 0x18u; link <= 0x1Cu; link += 4u)
        {
            const uint32_t other = g.ld32(gate + link);
            setReg(ctx, 4, puzzle);
            setReg(ctx, 5, other);
            if (g.ld32(states + other * 4u) != 0)
                call(rdram, ctx, runtime, 0x1C6FD8u, {puzzle, other, 0});
        }
        finish(1);
        return;
    }
    call(rdram, ctx, runtime, 0x3124F4u, {area, 0, 0x10u});
    g.st32(area, g.ld32(gate));
    g.st32(area + 4u, g.ld32(gate + 8u));
    g.st32(area + 8u, g.ld32(gate + 0xCu));
    g.st32(area + 0xCu, g.ld32(gate + 0x10u));
    setReg(ctx, 6, gate);
    setReg(ctx, 7, gate);
    if (call(rdram, ctx, runtime, 0x1B70C8u, {g.ld32(puzzle + 0x260u), area}) == 0)
    {
        setReg(ctx, 4, puzzle);
        finish(0);
        return;
    }
    g.st32(puzzle + 0x290u, 0);
    call(rdram, ctx, runtime, 0x1C6FD8u, {puzzle, i, 0});
    mechanism(1);
    finish(1);
}
