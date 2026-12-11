// 0x1FC8A0 AddTextureByName(owner, name): finds a texture by name, first in the current texture dictionary
// (Global339078_19D978, RwTexDictionaryFindNamedTexture), then in the dictionary of the owner's child named 0x6A31A0
// (FindChildByName(owner+4, ..), its +0x18). A texture found is added at the end of the owner's texture list (+0x10
// {count, first, last}; 0x202160(0xC) link {texture, next, prev}) and its ref count (+0x54) raised. Returns the
// texture's first word, or 0 when there is no name or no texture.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FC8A0, AddTextureByName, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), name = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    constexpr uint32_t kFind = 0x22AFD8u; // RwTexDictionaryFindNamedTexture

    uint32_t texture = 0;
    if (name != 0)
    {
        const uint32_t dict = call(rdram, ctx, runtime, 0x19D978u, {}); // Global339078_19D978
        if (dict != 0)
            texture = call(rdram, ctx, runtime, kFind, {dict, name});
        if (texture == 0 && g.ld32(owner + 4u) != 0)
        {
            const uint32_t child = call(rdram, ctx, runtime, 0x203DD0u, {g.ld32(owner + 4u), 0x6A31A0u}); // FindChildByName
            if (child != 0)
                texture = call(rdram, ctx, runtime, kFind, {g.ld32(child + 0x18u), name});
        }
    }
    if (texture == 0)
        return ret(ctx, 0);
    const uint32_t list = owner + 0x10u;
    const uint32_t link = call(rdram, ctx, runtime, 0x202160u, {0xCu});
    g.st32(link + 0u, texture);
    g.st32(link + 4u, 0);
    g.st32(link + 8u, g.ld32(list + 8u));
    if (g.ld32(list + 8u) != 0)
        g.st32(g.ld32(list + 8u) + 4u, link);
    if (g.ld32(list + 4u) == 0)
        g.st32(list + 4u, link);
    g.st32(list + 8u, link);
    g.st32(list, g.ld32(list) + 1u);
    g.st32(texture + 0x54u, g.ld32(texture + 0x54u) + 1u);
    ret(ctx, g.ld32(texture));
}
