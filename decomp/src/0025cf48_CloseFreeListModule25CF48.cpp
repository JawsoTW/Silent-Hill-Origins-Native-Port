// 0x25CF48 CloseFreeListModule25CF48(instance): a module close callback: the module's two free lists (the words +4
// then +0 at 0x730FC8 + the offset at 0x6B3FE8, read through gp-0x7088 for +0 when +4 was not set) are each destroyed (0x24C418) and cleared when set, and the open
// count at 0x6B3FEC drops by one. Returns instance (all of a0).
// 0x30-byte frame: ra +0, s1 +0x10, s0 +0x20. Reached only through a pointer.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25CF48, CloseFreeListModule25CF48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t instance = reg64(ctx, 4);
    constexpr uint32_t kModules = 0x730FC8u;
    Frame f(ctx, 0x30);
    const uint32_t sp = f.at(0);
    uint64_t saved[4]; // s0, s1
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    g.st64(sp + 0x20u, saved[0]);
    g.st64(sp + 0x28u, saved[1]);
    g.st64(sp + 0x10u, saved[2]);
    g.st64(sp + 0x18u, saved[3]);
    g.st64(sp, reg64(ctx, 31));
    setReg(ctx, 16, kModules);
    setReg64(ctx, 17, instance);
    const uint32_t gp = reg(ctx, 28);
    const uint32_t second = g.ld32(g.ld32(0x6B3FE8u) + kModules + 4u);
    uint32_t offset = g.ld32(gp - 0x7088u); // (the same word in the game, gp-relative: used when there is no call)
    if (second != 0)
    {
        setReg(ctx, 4, second);
        call(rdram, ctx, runtime, 0x24C418u);
        g.st32(g.ld32(0x6B3FE8u) + kModules + 4u, 0);
        offset = g.ld32(0x6B3FE8u);
    }
    const uint32_t first = g.ld32(offset + kModules);
    if (first != 0)
    {
        setReg(ctx, 4, first);
        call(rdram, ctx, runtime, 0x24C418u);
        g.st32(g.ld32(0x6B3FE8u) + kModules, 0);
    }
    g.st32(0x6B3FECu, g.ld32(0x6B3FECu) - 1u);
    setReg64(ctx, 2, instance);
    saved[0] = g.ld64(sp + 0x20u);
    saved[1] = g.ld64(sp + 0x28u);
    saved[2] = g.ld64(sp + 0x10u);
    saved[3] = g.ld64(sp + 0x18u);
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
