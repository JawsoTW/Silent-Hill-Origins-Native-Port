// 0x226910 ImageModuleOpen226910(instance, offset) (RenderWare's image module open: the module's globals are at
// 0x730FC8 + offset, the offset kept at 0x6B3E90). Creates two free lists, 0x24C338: entries of *(0x5C0418) bytes
// (block gp - 0x7C48 / gp - 0x7C44, align 4, list 0x702DA8, hint 0x40018) into +0, and 0x34-byte ones (gp - 0x7C40,
// list 0x702DD0, hint 0x40406) into +0x218. Then a 0x100-byte scratch buffer (RwEngine's malloc at 0x730FC8 + 0x108,
// hint 0x1040406) into +4 with its size 0x100 at +8; its first byte is cleared, the open count *(0x6B3E94) goes up
// and the gamma tables are built for gamma 1.0 (0x227FD8). Last a second 0x100-byte buffer (hint 0x1040018) into
// +0x210, size 0x100 at +0x214, +0x21C cleared. Returns instance; when anything fails, what was made so far is freed
// (the free lists through 0x24C418, the first buffer through the free at +0x10C) and it returns 0. A failed scratch
// buffer leaves the open count raised.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x226910, ImageModuleOpen226910, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    g.st32(0x6B3E90u, reg(ctx, 5));
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[18], 16);
    std::memcpy(&rdram[frame.at(0x30)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint64_t v0)
    {
        std::memcpy(&ctx->r[16], &rdram[frame.at(0x30)], 16);
        std::memcpy(&ctx->r[17], &rdram[frame.at(0x20)], 16);
        std::memcpy(&ctx->r[18], &rdram[frame.at(0x10)], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t engine = 0x730FC8u;
    const uint32_t gp = reg(ctx, 28);
    auto module = [&]() { return g.ld32(0x6B3E90u) + engine; };
    const uint64_t instance = reg64(ctx, 4);
    setReg64(ctx, 18, instance);

    setReg(ctx, 8, 0x702DA8u);
    setReg(ctx, 9, 0x40018u);
    call(rdram, ctx, runtime, 0x24C338u, {g.ld32(0x5C0418u), g.ld32(gp - 0x7C48u), 4, g.ld32(gp - 0x7C44u)});
    setReg64(ctx, 16, sext(engine));
    const uint32_t entries = reg(ctx, 2);
    g.st32(module(), entries);
    if (entries == 0)
        return finish(0);

    setReg(ctx, 8, 0x702DD0u);
    setReg(ctx, 9, 0x40406u);
    call(rdram, ctx, runtime, 0x24C338u, {0x34, g.ld32(gp - 0x7C48u), 4, g.ld32(gp - 0x7C40u)});
    const uint32_t lists = reg(ctx, 2);
    g.st32(module() + 0x218u, lists);
    auto freeEntries = [&]() // the first free list goes; +0 cleared
    {
        call(rdram, ctx, runtime, 0x24C418u, {g.ld32(module())});
        g.st32(module(), 0);
        return finish(0);
    };
    if (lists == 0)
        return freeEntries();
    auto freeLists = [&]()
    {
        call(rdram, ctx, runtime, 0x24C418u, {g.ld32(module() + 0x218u)});
        g.st32(module() + 0x218u, 0);
        return freeEntries();
    };

    setReg64(ctx, 17, 0x100);
    g.st32(module() + 8u, 0x100u);
    call(rdram, ctx, runtime, g.ld32(engine + 0x108u), {0x100, 0x1040406u});
    const uint32_t scratch = reg(ctx, 2);
    g.st32(module() + 4u, scratch);
    if (scratch == 0)
        return freeLists();
    g.st8(scratch, 0);
    g.st32(0x6B3E94u, g.ld32(0x6B3E94u) + 1u);
    ctx->f[12] = 1.0f;
    call(rdram, ctx, runtime, 0x227FD8u);

    g.st32(module() + 0x214u, 0x100u);
    g.st32(module() + 0x21Cu, 0);
    call(rdram, ctx, runtime, g.ld32(engine + 0x108u), {0x100, 0x1040018u});
    const uint32_t second = reg(ctx, 2);
    g.st32(module() + 0x210u, second);
    if (second != 0)
        return finish(instance);
    call(rdram, ctx, runtime, g.ld32(engine + 0x10Cu), {g.ld32(module() + 4u)});
    g.st32(module() + 4u, 0);
    g.st32(module() + 8u, 0);
    freeLists();
}
