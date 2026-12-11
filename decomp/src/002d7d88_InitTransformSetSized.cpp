// 0x2D7D88 InitTransformSetSized(set, matrices, entries): InitTransformSet 0x2D9088 with the counts given (both
// taken as 16 bits): +0 = 1; +0x14 = the source records (0x4C bytes each, from the game's alloc hook
// *(0x730FC8 +0x108)(n * 0x4C, 0x30900)); +0x10 = the matrices (0x2B4AD0(n * 0x60, 0x10, 0x30900)), each set from
// its record (0x2B2CA0(record, matrix)) and then 0x2D6B18(matrix); +0xC = 0x2B49A8(n, n); +0x18 = the 0xB4-byte
// entries (alloc), each started with 0x309880; +0x1C = alloc entries * 4; +0x28 and +0x24 = alloc n * 4 each;
// +4 = n, +6 = entries (halfwords); +0x2C, +0x20, +8 and +0xA cleared. Returns set. (No failure checks.)
// The loops are unrolled by four in the game; only where the first pass starts changes which registers are
// copied whole (a1 / a0 straight from the allocation when the count is 3 more than a multiple of four).
// 0xA0-byte frame: ra +0, fp +0x10, s7..s0 +0x20..+0x90.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2D7D88, InitTransformSetSized, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t set = reg(ctx, 4), n = reg(ctx, 5) & 0xFFFFu, m = reg(ctx, 6) & 0xFFFFu;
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
    setReg(ctx, 7, 1); // a3
    g.st32(set, 1);
    g.st32(set + 0x14u, alloc(n * 0x4Cu));
    setReg(ctx, 4, n * 0x60u);
    setReg(ctx, 5, 0x10u);
    setReg(ctx, 6, 0x30900u);
    fn(0x2B4AD0u);
    const uint64_t matrices64 = reg64(ctx, 2);
    g.st32(set + 0x10u, static_cast<uint32_t>(matrices64));
    for (uint32_t i = 0; i < n; ++i)
    {
        setReg(ctx, 4, g.ld32(set + 0x14u) + i * 0x4Cu);
        if (i == 0 && n % 4u == 3u)
            setReg64(ctx, 5, matrices64);
        else
            setReg(ctx, 5, g.ld32(set + 0x10u) + i * 0x60u);
        fn(0x2B2CA0u);
        setReg(ctx, 4, g.ld32(set + 0x10u) + i * 0x60u);
        fn(0x2D6B18u);
    }
    setReg(ctx, 4, n);
    setReg(ctx, 5, n);
    g.st32(set + 0xCu, fn(0x2B49A8u));
    alloc(m * 0xB4u, true);
    const uint64_t entries64 = reg64(ctx, 2);
    setReg64(ctx, 4, entries64);
    g.st32(set + 0x18u, static_cast<uint32_t>(entries64));
    for (uint32_t k = 0; k < m; ++k)
    {
        if (k == 0 && m % 4u == 3u)
            setReg64(ctx, 4, entries64);
        else
            setReg(ctx, 4, g.ld32(set + 0x18u) + k * 0xB4u);
        fn(0x309880u);
    }
    g.st32(set + 0x1Cu, alloc(m * 4u));
    g.st32(set + 0x28u, alloc(n * 4u));
    g.st32(set + 0x24u, alloc(n * 4u, true));
    g.st16(set + 4u, n);
    g.st16(set + 6u, m);
    g.st32(set + 0x2Cu, 0);
    g.st32(set + 0x20u, 0);
    g.st16(set + 8u, 0);
    g.st16(set + 0xAu, 0);
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 31, ra);
    setReg(ctx, 2, set);
    retVoid(ctx);
}
