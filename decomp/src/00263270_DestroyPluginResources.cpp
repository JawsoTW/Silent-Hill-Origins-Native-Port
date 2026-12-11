// 0x263270 DestroyPluginResources(object, offset, size): a plugin destructor: when the word at object + offset is
// set, DestroyResourceArray 0x264DD8(that word, object + offset; the rest as they are). Returns object (all of a0).
// 0x20-byte frame: ra +0, s0 +0x10. Reached only through a pointer.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x263270, DestroyPluginResources, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4);
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    g.st64(sp + 0x10u, s0[0]);
    g.st64(sp + 0x18u, s0[1]);
    g.st64(sp, reg64(ctx, 31));
    const uint32_t slot = static_cast<uint32_t>(object) + reg(ctx, 5);
    setReg(ctx, 5, slot);
    setReg(ctx, 4, g.ld32(slot));
    if (g.ld32(slot) != 0)
    {
        setReg64(ctx, 16, object);
        call(rdram, ctx, runtime, 0x264DD8u);
    }
    setReg64(ctx, 2, object);
    setReg64(ctx, 31, g.ld64(sp));
    s0[0] = g.ld64(sp + 0x10u);
    s0[1] = g.ld64(sp + 0x18u);
    std::memcpy(&ctx->r[16], s0, sizeof s0);
    retVoid(ctx);
}
