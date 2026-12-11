// 0x25CE50 OpenFreeListModule25CE50(instance, offset): a module open callback: keeps offset at 0x6B3FE8 and makes
// the module's two free lists of 0x18-byte entries (RwFreeListCreateAndPreallocateSpace 0x24C338(0x18, the words at
// gp-0x79F8, 4, gp-0x79F4, 0x704360, 0x40507), then (0x18, gp-0x79F0, 4, gp-0x79EC, 0x704388, 0x40507)) into the
// module's words +0 / +4 at 0x730FC8 + offset. Without the first it returns 0; without the second the first is
// destroyed again (0x24C418) and cleared and it returns 0; with both the halfword at 0x730FD0 = 1, the module's +8 =
// 0, the open count at 0x6B3FEC grows and instance (all of a0) is returned.
// 0x30-byte frame: ra +0, s1 +0x10, s0 +0x20. Reached only through a pointer; its funcs2 entry 0x25CE40 starts with
// four dead instructions of the functions before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25CE50, OpenFreeListModule25CE50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t instance = reg64(ctx, 4);
    const uint32_t gp = reg(ctx, 28);
    constexpr uint32_t kModules = 0x730FC8u;
    Frame f(ctx, 0x30);
    const uint32_t sp = f.at(0);
    g.st32(0x6B3FE8u, reg(ctx, 5));
    uint64_t saved[4]; // s0, s1
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    g.st64(sp + 0x10u, saved[2]);
    g.st64(sp + 0x18u, saved[3]);
    g.st64(sp + 0x20u, saved[0]);
    g.st64(sp + 0x28u, saved[1]);
    g.st64(sp, reg64(ctx, 31));
    setReg64(ctx, 17, instance);
    const auto create = [&](uint32_t words, uint32_t name) {
        setReg(ctx, 4, 0x18u);
        setReg(ctx, 5, g.ld32(gp - words));
        setReg(ctx, 6, 4);
        setReg(ctx, 7, g.ld32(gp - words + 4u));
        setReg(ctx, 8, name);
        setReg(ctx, 9, 0x40507u);
        call(rdram, ctx, runtime, 0x24C338u);
        return reg(ctx, 2);
    };
    uint64_t result = 0;
    const uint32_t first = create(0x79F8u, 0x704360u);
    setReg(ctx, 16, kModules);
    g.st32(g.ld32(0x6B3FE8u) + kModules, first);
    if (first != 0)
    {
        const uint32_t second = create(0x79F0u, 0x704388u);
        const uint32_t module = g.ld32(0x6B3FE8u) + kModules;
        g.st32(module + 4u, second);
        if (second != 0)
        {
            const uint32_t opened = g.ld32(0x6B3FECu);
            g.st16(kModules + 8u, 1);
            g.st32(module + 8u, 0);
            g.st32(0x6B3FECu, opened + 1u);
            result = instance;
        }
        else
        {
            setReg(ctx, 4, g.ld32(module));
            call(rdram, ctx, runtime, 0x24C418u);
            g.st32(g.ld32(0x6B3FE8u) + kModules, 0);
        }
    }
    setReg64(ctx, 2, result);
    saved[0] = g.ld64(sp + 0x20u);
    saved[1] = g.ld64(sp + 0x28u);
    saved[2] = g.ld64(sp + 0x10u);
    saved[3] = g.ld64(sp + 0x18u);
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
