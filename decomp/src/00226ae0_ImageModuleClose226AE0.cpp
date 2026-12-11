// 0x226AE0 ImageModuleClose226AE0(instance) (RenderWare's image module close, the inverse of 0x226910; globals at
// 0x730FC8 + *(0x6B3E90)). Frees the second buffer (+0x210, with the free at 0x730FC8 + 0x10C) and clears it and
// its size; frees the scratch buffer (+4) and clears +8 / +4. Every image still on the chain at +0x21C (linked by
// +0x30) goes back to the free list +0x218 (0x730FC8 + 0x11C). Then the two free lists (+0x218, +0) are destroyed
// (0x24C418) and cleared, and the open count *(0x6B3E94) goes down. Returns instance.
// Some steps take the offset from gp - 0x71E0 instead of 0x6B3E90 (the same word in the game): after a missing
// scratch buffer, and for the free list steps when a list is already gone.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x226AE0, ImageModuleClose226AE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    std::memcpy(&rdram[frame.at(0x30)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[17], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[18], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t engine = 0x730FC8u;
    const uint32_t gp = reg(ctx, 28);
    auto module = [&]() { return g.ld32(0x6B3E90u) + engine; };
    auto moduleGp = [&]() { return g.ld32(gp - 0x71E0u) + engine; };
    const uint64_t instance = reg64(ctx, 4);
    setReg64(ctx, 16, sext(engine));
    setReg64(ctx, 17, instance);
    setReg64(ctx, 18, sext(0x730000u));

    if (const uint32_t second = g.ld32(module() + 0x210u); second != 0)
    {
        call(rdram, ctx, runtime, g.ld32(engine + 0x10Cu), {second});
        g.st32(module() + 0x214u, 0);
        g.st32(module() + 0x210u, 0);
    }
    uint32_t m;
    if (const uint32_t scratch = g.ld32(module() + 4u); scratch != 0)
    {
        call(rdram, ctx, runtime, g.ld32(engine + 0x10Cu), {scratch});
        g.st32(module() + 8u, 0);
        g.st32(module() + 4u, 0);
        m = module();
    }
    else
        m = moduleGp();
    while (const uint32_t image = g.ld32(m + 0x21Cu))
    {
        g.st32(m + 0x21Cu, g.ld32(image + 0x30u));
        setReg(ctx, 5, image);
        call(rdram, ctx, runtime, g.ld32(engine + 0x11Cu), {g.ld32(m + 0x218u)});
        m = module();
    }

    if (const uint32_t lists = g.ld32(module() + 0x218u); lists != 0)
    {
        call(rdram, ctx, runtime, 0x24C418u, {lists});
        g.st32(module() + 0x218u, 0);
        m = module();
    }
    else
        m = moduleGp();
    if (const uint32_t entries = g.ld32(m); entries != 0)
    {
        call(rdram, ctx, runtime, 0x24C418u, {entries});
        g.st32(module(), 0);
    }
    g.st32(0x6B3E94u, g.ld32(0x6B3E94u) - 1u);
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x30)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x20)], 16);
    std::memcpy(&ctx->r[18], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, instance);
    ctx->pc = reg(ctx, 31);
}
