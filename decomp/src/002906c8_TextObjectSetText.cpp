// 0x2906C8 (object, text): gives the text object its own copy of text (pointer at +0, length at +8). When the font
// info (object +0x10, its +4) says (0x28FDE0) the text is two bytes a character, the length is 2 for each pair
// before the first 00 00 pair and length + 2 bytes are copied (0x1D7F70 memcpy); else the length is strlen and
// length + 1 bytes are copied (RwEngineInstance strcpy +0xCC). The buffer comes from RwEngineInstance malloc
// (+0x108, hint 0x301A7) and is stored even when 0; then 0 is returned and the length is left alone. Returns the object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2906C8, TextObjectSetText, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kEngine = 0x730FC8u;
    const uint32_t object = arg(ctx, 0), text = arg(ctx, 1);
    const bool wide = call(rdram, ctx, runtime, 0x28FDE0u, {g.ld32(g.ld32(object + 0x10u) + 4u)}) != 0;
    if (wide)
    {
        uint32_t length = 0;
        while (g.ld8(text + length) != 0 || g.ld8(text + length + 1u) != 0)
            length += 2;
        setReg(ctx, 3, kEngine);
        const uint32_t buffer = call(rdram, ctx, runtime, g.ld32(kEngine + 0x108u), {length + 2u, 0x301A7u});
        g.st32(object, buffer);
        if (buffer == 0)
            return ret(ctx, 0);
        call(rdram, ctx, runtime, 0x1D7F70u, {buffer, text, length + 2u});
        g.st32(object + 8u, length);
        return ret(ctx, object);
    }
    const uint32_t length = call(rdram, ctx, runtime, g.ld32(kEngine + 0xF4u), {text});
    const uint32_t buffer = call(rdram, ctx, runtime, g.ld32(kEngine + 0x108u), {length + 1u, 0x301A7u});
    g.st32(object, buffer);
    if (buffer == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, g.ld32(kEngine + 0xCCu), {buffer, text});
    g.st32(object + 8u, length);
    return ret(ctx, object);
}
