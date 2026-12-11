// 0x22B420 OpenTextureModule22B420(instance, offset): the texture module's open callback (RenderWare's
// _rwTextureOpen). Keeps its offset at 0x6B3EA0 (module block = engine instance 0x730FC8 + offset) and makes the
// two free lists (0x24C338 RwFreeListCreateAndPreallocateSpace, alignment 4):
//   +0x08 textures: entry size at 0x5C0448, gp - 0x7C18 per block, gp - 0x7C14 preallocated in 0x702E20, flags 0x40006
//   +0x0C dictionaries: entry size at 0x5C0460, gp - 0x7C10 per block, gp - 0x7C0C preallocated in 0x702E48, 0x40408
// Then makes the dictionary list empty (+0x00 / +0x04 point at the block), counts the open (+1 at 0x6B3EA4) and
// creates a dictionary (0x22AAC8) that becomes the current one (gp - 0x7C30 and +0x10). With it, clears +0x1C / +0x20,
// installs the default texture find and read callbacks (0x22A9E8, 0x22AA10, 0x22B248, 0x22B270 with 0x22A958,
// 0x22A4F8, 0x22A548, 0x229650), clears +0x24 and the halfword +0x28 and returns instance.
// Fails with 0, destroying (0x24C418) and clearing whatever free lists it made.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x22B420, OpenTextureModule22B420, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    constexpr uint32_t kModuleOffset = 0x6B3EA0u, kOpenCount = 0x6B3EA4u;
    const uint32_t gp = reg(ctx, 28);
    const uint64_t instance = reg64(ctx, 4);
    g.st32(kModuleOffset, reg(ctx, 5));
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[17], 16);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    setReg64(ctx, 17, instance);
    auto module = [&] { return rw_engine::kGlobals + g.ld32(kModuleOffset); };
    uint64_t result = 0;

    const uint32_t textureList = call(rdram, ctx, runtime, 0x24C338u,
        {g.ld32(0x5C0448u), g.ld32(gp - 0x7C18u), 4u, g.ld32(gp - 0x7C14u), 0x702E20u, 0x40006u});
    uint32_t m = module();
    g.st32(m + 0x8u, textureList);
    setReg64(ctx, 16, rw_engine::kGlobals);
    if (textureList == 0)
    {
        setReg(ctx, 4, m);
        setReg(ctx, 3, 0x730000u);
    }
    else
    {
        const uint32_t dictList = call(rdram, ctx, runtime, 0x24C338u,
            {g.ld32(0x5C0460u), g.ld32(gp - 0x7C10u), 4u, g.ld32(gp - 0x7C0Cu), 0x702E48u, 0x40408u});
        m = module();
        g.st32(m + 0xCu, dictList);
        bool freeDictList = false;
        if (dictList != 0)
        {
            g.st32(m + 0x4u, m); // empty dictionary list
            g.st32(m + 0x0u, m);
            g.st32(kOpenCount, g.ld32(kOpenCount) + 1u);
            setReg(ctx, 3, m);
            const uint32_t dict = call(rdram, ctx, runtime, 0x22AAC8u, {});
            m = module();
            g.st32(gp - 0x7C30u, dict);
            g.st32(m + 0x10u, dict);
            setReg(ctx, 3, m);
            if (dict != 0)
            {
                g.st32(m + 0x20u, 0);
                g.st32(m + 0x1Cu, 0);
                call(rdram, ctx, runtime, 0x22A9E8u, {0x22A958u});
                call(rdram, ctx, runtime, 0x22AA10u, {0x22A4F8u});
                call(rdram, ctx, runtime, 0x22B248u, {0x22A548u});
                call(rdram, ctx, runtime, 0x22B270u, {0x229650u});
                m = module();
                g.st16(m + 0x28u, 0);
                g.st32(m + 0x24u, 0);
                setReg(ctx, 3, m);
                result = instance;
            }
            else
                freeDictList = true;
        }
        if (result == 0)
        {
            if (freeDictList)
            {
                call(rdram, ctx, runtime, 0x24C418u, {g.ld32(m + 0xCu)});
                m = module();
                setReg(ctx, 4, g.ld32(m + 0x8u));
                g.st32(m + 0xCu, 0);
            }
            else
                setReg(ctx, 4, g.ld32(m + 0x8u));
            call(rdram, ctx, runtime, 0x24C418u, {});
            m = module();
            g.st32(m + 0x8u, 0);
            setReg(ctx, 3, m);
        }
    }
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x20)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
