// 0x22AFD8 RwTexDictionaryFindNamedTexture(dict, name) (RenderWare): returns the first texture on the dictionary's
// list (head at dict+8, a texture's link at texture+8) whose name (texture+0x10) matches name (0x22A8D0 returns
// nonzero), or NULL.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22AFD8, RwTexDictionaryFindNamedTexture, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint64_t name = reg64(ctx, 5);
    const uint32_t head = arg(ctx, 0) + 8u;
    for (uint32_t link = g.ld32(head); link != head; link = g.ld32(link))
    {
        const uint32_t texture = link - 8u, textureName = link + 8u;
        setReg(ctx, 4, textureName);
        if (textureName == 0) // the game checks; only a link at -8 gets here
            continue;
        setReg64(ctx, 5, name);
        call(rdram, ctx, runtime, 0x22A8D0u);
        if (reg64(ctx, 2) != 0)
            return ret(ctx, texture);
    }
    ret(ctx, 0);
}
