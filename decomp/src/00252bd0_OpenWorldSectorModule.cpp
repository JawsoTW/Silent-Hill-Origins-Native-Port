// 0x252BD0 OpenWorldSectorModule(instance): a module open callback: the state at 0x735618 gets instance (+0),
// current -1 (+0x20) and the flags +0xC / +0x10 = 1; the instance's block (instance + the offset at 0x73561C) has
// its ten words +0..+0x28 cleared. Then UpdateWorldSector735618 0x252918(1, 0x730000, -1; the rest as they are).
// Returns instance (all of a0). 0x20-byte frame: ra +0, s0 +0x10. Reached only through a pointer; its funcs2 entry
// 0x252BA8 starts with ten dead instructions of the functions before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x252BD0, OpenWorldSectorModule, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t instance = reg64(ctx, 4);
    const uint32_t state = 0x735618u;
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    g.st64(sp + 0x10u, s0[0]);
    g.st64(sp + 0x18u, s0[1]);
    g.st64(sp, reg64(ctx, 31));
    setReg64(ctx, 16, instance);
    const uint32_t block = static_cast<uint32_t>(instance) + g.ld32(state + 4u);
    for (uint32_t at : {0x28u, 0x14u, 0x18u, 0x20u, 0xCu, 0x10u, 0x4u, 0x0u, 0x1Cu, 0x24u})
        g.st32(block + at, 0);
    g.st32(state + 0x20u, 0xFFFFFFFFu);
    g.st32(state, static_cast<uint32_t>(instance));
    g.st32(state + 0x10u, 1);
    g.st32(state + 0xCu, 1);
    setReg(ctx, 4, 1);
    setReg(ctx, 5, 0x730000u);
    setReg(ctx, 6, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x252918u);
    setReg64(ctx, 2, instance);
    setReg64(ctx, 31, g.ld64(sp));
    s0[0] = g.ld64(sp + 0x10u);
    s0[1] = g.ld64(sp + 0x18u);
    std::memcpy(&ctx->r[16], s0, sizeof s0);
    retVoid(ctx);
}
