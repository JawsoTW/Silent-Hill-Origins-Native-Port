// 0x2D9088 InitTransformSet(set): fills a new set: +0 = 1; +0x14 = 11 source records of 0x4C bytes (the game's
// alloc hook, *(0x730FC8 +0x108)(0x344, 0x30900)); +0x10 = 11 matrices of 0x60 bytes (0x2B4AD0(0x420, 0x10,
// 0x30900)), each set from its record (0x2B2CA0(record, matrix)) and then 0x2A8B38(matrix) with f12 = f13 = 1;
// +0xC = 0x2B49A8(11, 11); +0x18 = ten 0xB4-byte entries (alloc 0x708), each started with 0x309880; +0x1C = alloc
// 0x28 with +4 = 11 and +6 = 10 (halfwords); +0x28 and +0x24 = alloc 0x2C each; +0x2C, +0x20, +8 and +0xA cleared.
// Returns set. (Nothing is checked for failure, as in the game.)
// 0xA0-byte frame: ra +0, s7..s0 +0x10..+0x80, f20 +0x90.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2D9088, InitTransformSet, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t set = reg(ctx, 4);
    Frame f(ctx, 0xA0);
    const uint32_t sp = f.at(0);
    uint64_t saved[16]; // s0-s7
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    const int slotOf[8] = {0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20, 0x10}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    const float f20 = ctx->f[20];
    g.stf(sp + 0x90u, f20);
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg(ctx, 2); };
    constexpr uint32_t kHooks = 0x730FC8u; // +0x108 alloc
    // (inA2: the game calls through a2 this time, so a2 holds the hook at the call)
    const auto alloc = [&](uint32_t size, bool inA2 = false) {
        const uint32_t hook = g.ld32(kHooks + 0x108u);
        if (inA2)
            setReg(ctx, 6, hook);
        setReg(ctx, 4, size);
        setReg(ctx, 5, 0x30900u);
        return fn(hook);
    };
    ctx->f[20] = 1.0f;
    g.st32(set, 1);
    g.st32(set + 0x14u, alloc(0x344u));
    setReg(ctx, 4, 0x420u);
    setReg(ctx, 5, 0x10u);
    setReg(ctx, 6, 0x30900u);
    const uint32_t matrices = fn(0x2B4AD0u);
    const uint64_t matrices64 = reg64(ctx, 2); // (daddu: the whole register goes to a1)
    g.st32(set + 0x10u, matrices);
    for (uint32_t i = 0; i < 11; ++i)
    {
        setReg(ctx, 4, g.ld32(set + 0x14u) + i * 0x4Cu);
        if (i == 0)
            setReg64(ctx, 5, matrices64);
        else
            setReg(ctx, 5, g.ld32(set + 0x10u) + i * 0x60u);
        fn(0x2B2CA0u);
        setReg(ctx, 4, g.ld32(set + 0x10u) + i * 0x60u);
        ctx->f[12] = ctx->f[20];
        ctx->f[13] = ctx->f[20];
        fn(0x2A8B38u);
    }
    setReg(ctx, 4, 11);
    setReg(ctx, 5, 11);
    g.st32(set + 0xCu, fn(0x2B49A8u));
    const uint32_t entries = alloc(0x708u, true);
    const uint64_t entries64 = reg64(ctx, 2);
    g.st32(set + 0x18u, entries);
    for (uint32_t k = 0; k < 10; ++k)
    {
        if (k == 0)
            setReg64(ctx, 4, entries64);
        else
            setReg(ctx, 4, g.ld32(set + 0x18u) + k * 0xB4u);
        fn(0x309880u);
    }
    const uint32_t counts = alloc(0x28u);
    g.st16(set + 6u, 10);
    g.st16(set + 4u, 11);
    g.st32(set + 0x1Cu, counts);
    g.st32(set + 0x28u, alloc(0x2Cu, true));
    g.st32(set + 0x24u, alloc(0x2Cu));
    g.st32(set + 0x2Cu, 0);
    g.st32(set + 0x20u, 0);
    g.st16(set + 8u, 0);
    g.st16(set + 0xAu, 0);
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    setReg64(ctx, 31, ra);
    ctx->f[20] = g.ldf(sp + 0x90u);
    setReg(ctx, 2, set);
    retVoid(ctx);
}
