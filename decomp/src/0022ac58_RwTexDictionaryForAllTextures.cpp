// 0x22AC58 RwTexDictionaryForAllTextures(dict, callBack, data) (RenderWare): calls callBack(texture, data) for each
// texture on the dictionary's list (head at dict+8; a texture's link is at texture+8, next read before each call),
// stopping when it returns NULL. Returns dict.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22AC58, RwTexDictionaryForAllTextures, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint64_t dict = reg64(ctx, 4), callBack = reg64(ctx, 5), data = reg64(ctx, 6);
    const uint32_t head = static_cast<uint32_t>(dict) + 8u;
    uint32_t link = g.ld32(head);
    while (link != head)
    {
        const uint32_t next = g.ld32(link);
        setReg(ctx, 4, link - 8u);
        setReg64(ctx, 5, data);
        call(rdram, ctx, runtime, static_cast<uint32_t>(callBack));
        if (reg64(ctx, 2) == 0)
            break;
        link = next;
    }
    setReg64(ctx, 2, dict);
    ctx->pc = reg(ctx, 31);
}
