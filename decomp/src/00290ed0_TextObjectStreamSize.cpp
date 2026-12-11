// 0x290ED0 TextObjectStreamSize(object): the stream size of a type-4 (text) object: the base size (0x2896C8) + 8,
// plus its text (+0xB0) when it has one: with a font (+0xC0) whose +4 says (0x28FDE0) the text is two bytes a
// character, 2 for each pair whose first byte is set (a pair 00 xx is skipped without counting, 00 00 ends it), else
// strlen (RwEngineInstance +0xF4); plus 5, plus strlen of the font's name (font +0) when there is one; plus 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x290ED0, TextObjectStreamSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kStrlen = 0x7310BCu; // RwEngineInstance +0xF4
    const uint32_t object = arg(ctx, 0);
    uint32_t size = call(rdram, ctx, runtime, 0x2896C8u, {object}) + 8u;
    const uint32_t text = g.ld32(object + 0xB0u);
    if (text != 0)
    {
        const uint32_t fontInfo = g.ld32(g.ld32(object + 0xC0u) + 4u);
        bool wide = false;
        if (fontInfo != 0)
        {
            setReg(ctx, 3, 0x730000u);
            wide = call(rdram, ctx, runtime, 0x28FDE0u, {fontInfo}) != 0;
        }
        if (wide)
        {
            uint32_t bytes = 0, p = text;
            for (;; p += 2)
            {
                if (g.ld8(p) != 0)
                    bytes += 2;
                else if (g.ld8(p + 1u) == 0)
                    break;
            }
            setReg(ctx, 4, bytes);
            size += bytes;
        }
        else
            size += call(rdram, ctx, runtime, g.ld32(kStrlen), {text});
    }
    size += 5;
    const uint32_t font = g.ld32(object + 0xC0u);
    if (font != 0 && g.ld32(font) != 0)
    {
        setReg(ctx, 3, 0x730000u);
        size += call(rdram, ctx, runtime, g.ld32(kStrlen), {g.ld32(font)});
    }
    return ret(ctx, size + 1u);
}
