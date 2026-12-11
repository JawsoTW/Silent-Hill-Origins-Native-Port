// 0x254F40 OpenFreeListModule254F40(instance, offset): a module open callback: keeps offset at 0x6B3FA8 and makes
// the module's two free lists (RwFreeListCreateAndPreallocateSpace 0x24C338(the size at 0x5C11E0, the words at
// gp-0x7A3C, 0x10, gp-0x7A38, 0x704298, 0x40010), then (0x5C11F8, gp-0x7A34, 0x10, gp-0x7A30, 0x7042C0, 0x40014))
// into the module's words +0 / +4 at 0x730FC8 + offset. Without the first it returns 0; without the second the
// first is destroyed again (0x24C418) and cleared and it returns 0; with both the open count at 0x6B3FAC grows and
// instance (all of a0) is returned.
// 0x30-byte frame: ra +0, s1 +0x10, s0 +0x20. Reached only through a pointer; its funcs2 entry 0x254F38 starts with
// two dead instructions of the function before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x254F40, OpenFreeListModule254F40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t instance = reg64(ctx, 4);
    const uint32_t gp = reg(ctx, 28);
    constexpr uint32_t kModules = 0x730FC8u;
    Frame f(ctx, 0x30);
    const uint32_t sp = f.at(0);
    g.st32(0x6B3FA8u, reg(ctx, 5));
    uint64_t saved[4]; // s0, s1
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    g.st64(sp + 0x10u, saved[2]);
    g.st64(sp + 0x18u, saved[3]);
    g.st64(sp + 0x20u, saved[0]);
    g.st64(sp + 0x28u, saved[1]);
    g.st64(sp, reg64(ctx, 31));
    setReg64(ctx, 17, instance);
    const auto create = [&](uint32_t sizeAt, uint32_t words, uint32_t name, uint32_t flags) {
        setReg(ctx, 4, g.ld32(sizeAt));
        setReg(ctx, 5, g.ld32(gp - words));
        setReg(ctx, 6, 0x10);
        setReg(ctx, 7, g.ld32(gp - words + 4u));
        setReg(ctx, 8, name);
        setReg(ctx, 9, flags);
        call(rdram, ctx, runtime, 0x24C338u);
        return reg(ctx, 2);
    };
    uint64_t result = 0;
    const uint32_t first = create(0x5C11E0u, 0x7A3Cu, 0x704298u, 0x40010u);
    setReg(ctx, 16, kModules);
    g.st32(g.ld32(0x6B3FA8u) + kModules, first);
    if (first != 0)
    {
        const uint32_t second = create(0x5C11F8u, 0x7A34u, 0x7042C0u, 0x40014u);
        const uint32_t module = g.ld32(0x6B3FA8u) + kModules;
        g.st32(module + 4u, second);
        if (second != 0)
        {
            g.st32(0x6B3FACu, g.ld32(0x6B3FACu) + 1u);
            result = instance;
        }
        else
        {
            setReg(ctx, 4, g.ld32(module));
            call(rdram, ctx, runtime, 0x24C418u);
            g.st32(g.ld32(0x6B3FA8u) + kModules, 0);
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
