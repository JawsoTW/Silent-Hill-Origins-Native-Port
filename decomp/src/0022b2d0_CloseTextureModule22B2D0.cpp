// 0x22B2D0 CloseTextureModule22B2D0(instance, offset, size): the texture module's close callback (RenderWare's
// _rwTextureClose). The module block sits at the engine instance (0x730FC8) + the offset in 0x6B3EA0 (the game also
// reads that word as gp - 0x71D0):
//   +0x24 a buffer the module keeps (freed with memoryFuncs free, then +0x24 and the halfword +0x28 cleared),
//   +0x08 the texture free list, +0x0C the dictionary free list, +0x00 the dictionary list (links at dict + 0x10).
// With both free lists made, it looks for the current dictionary (gp - 0x7C30) on the list and destroys it
// (0x22ABB0 RwTexDictionaryDestroy) and clears the current one. Then it destroys both free lists (0x24C418) and
// clears them, counts the close (-1 at 0x6B3EA4) and returns instance.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x22B2D0, CloseTextureModule22B2D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    std::memcpy(&rdram[frame.at(0x30)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[17], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[18], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28);
    constexpr uint32_t kModuleOffset = 0x6B3EA0u, kOpenCount = 0x6B3EA4u;
    const uint32_t moduleOffsetGp = gp - 0x71D0u; // the same word, as the game reaches it through gp
    const uint32_t currentDict = gp - 0x7C30u;
    const uint64_t instance = reg64(ctx, 4);
    setReg64(ctx, 16, rw_engine::kGlobals);
    setReg64(ctx, 17, instance);
    setReg64(ctx, 18, 0x730000u);
    auto module = [&](uint32_t offsetAddr) { return rw_engine::kGlobals + g.ld32(offsetAddr); };

    // free the module's buffer
    uint32_t m = module(kModuleOffset);
    const uint32_t buffer = g.ld32(m + 0x24u);
    setReg(ctx, 4, buffer);
    if (buffer != 0)
    {
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {buffer});
        m = module(kModuleOffset);
        g.st16(m + 0x28u, 0);
        g.st32(m + 0x24u, 0);
    }

    m = module(kModuleOffset);
    setReg(ctx, 5, m);
    uint32_t next = m; // the module block the free lists are taken from
    if (g.ld32(m + 0x8u) != 0)
    {
        bool viaGp = true;
        if (g.ld32(m + 0xCu) != 0)
        {
            viaGp = false;
            // look for the current dictionary on the module's list and destroy it
            for (uint32_t link = g.ld32(m); link != m; link = g.ld32(link))
            {
                const uint32_t dict = link - 0x10u;
                setReg(ctx, 4, dict);
                if (dict == g.ld32(currentDict))
                {
                    setReg(ctx, 3, g.ld32(link));
                    call(rdram, ctx, runtime, 0x22ABB0u, {});
                    g.st32(currentDict, 0);
                    break;
                }
            }
        }
        next = module(viaGp ? moduleOffsetGp : kModuleOffset);
        const uint32_t textureList = g.ld32(next + 0x8u);
        setReg(ctx, 4, textureList);
        if (textureList != 0)
        {
            call(rdram, ctx, runtime, 0x24C418u, {});
            g.st32(module(kModuleOffset) + 0x8u, 0);
            next = module(kModuleOffset);
        }
        else
            next = module(moduleOffsetGp);
    }

    const uint32_t dictList = g.ld32(next + 0xCu);
    setReg(ctx, 4, dictList);
    if (dictList != 0)
    {
        call(rdram, ctx, runtime, 0x24C418u, {});
        g.st32(module(kModuleOffset) + 0xCu, 0);
    }

    const uint32_t count = g.ld32(kOpenCount) - 1u;
    g.st32(kOpenCount, count);
    setReg(ctx, 3, count);
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x30)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x20)], 16);
    std::memcpy(&ctx->r[18], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, instance);
    ctx->pc = reg(ctx, 31);
}
