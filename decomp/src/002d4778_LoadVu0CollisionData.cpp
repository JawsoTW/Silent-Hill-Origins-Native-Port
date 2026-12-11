// 0x2D4778 LoadVu0CollisionData(self): starts 0x2D56F0(0x3372F0) and, when that gives something, fills VU0 data
// memory (0x11004000; the test kit cannot see it, so only f0, v0 and the call were compared): the 0x1000-byte table at 0x683038 copied in, the tolerance (the float at
// *(*(self +0x70)) + 0xC014) at +8, then the quadword addresses (VU0 byte offset / 8) of the work areas the micro
// program uses, at +0x710..+0x850 (and 0 at +0x790). Returns what 0x2D56F0 returned (0 = nothing done).
// 0xA0-byte frame: ra +0, fp +0x10, s7 +0x20, s6 +0x30, s5..s0 +0x40..+0x90.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2D4778, LoadVu0CollisionData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = reg(ctx, 4);
    Frame f(ctx, 0xA0);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[8] = {0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x10u, saved[16]);
    g.st64(sp + 0x18u, saved[17]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    const auto finish = [&](uint32_t result) {
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg(ctx, 2, result);
        retVoid(ctx);
    };
    const uint32_t world = g.ld32(self + 0x70u);
    setReg(ctx, 4, 0x3372F0u);
    call(rdram, ctx, runtime, 0x2D56F0u);
    const uint32_t started = reg(ctx, 2);
    if (started == 0)
        return finish(0);
    constexpr uint32_t kVu0 = 0x11004000u;
    for (uint32_t i = 0; i < 0x1000u; i += 8u)
        g.st64(kVu0 + i, g.ld64(0x683038u + i));
    const uint32_t tolerance = g.ld32(g.ld32(g.ld32(world)) + 0xC014u);
    g.st32(kVu0 + 8u, tolerance);
    std::memcpy(&ctx->f[0], &tolerance, 4); // (lwc1 / swc1 through f0)
    // (VU0 address, work area byte offset) pairs, stored in the game's order
    static const uint32_t areas[][2] = {
        {0x710, 0x000}, {0x720, 0x030}, {0x730, 0x048}, {0x740, 0x070}, {0x750, 0x158}, {0x7A0, 0x250},
        {0x7B0, 0x270}, {0x7C0, 0x2C0}, {0x7D0, 0x300}, {0x610, 0xC80}, {0x620, 0xD10}, {0x630, 0xD20},
        {0x640, 0xD50}, {0x650, 0xD80}, {0x810, 0x830}, {0x820, 0x840}, {0x830, 0x858}, {0x840, 0x918},
        {0x850, 0xAD0},
    };
    for (const auto &a : areas)
        g.st32(kVu0 + a[0], a[1] >> 3);
    g.st32(kVu0 + 0x790u, 0);
    finish(started);
}
