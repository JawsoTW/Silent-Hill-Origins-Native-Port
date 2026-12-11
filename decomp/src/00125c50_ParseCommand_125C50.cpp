// 0x125C50 ParseCommand_125C50(obj, text): r = func_2018F0 (0x2018F0)(text, &word, 0, &word2) with two stack
// words; 0 when r is 0 or the word is not the string at 0x68BE38 (func_31287C (0x31287C) compare); otherwise 1, and
// when
// r->+0x18 points at the tag 0x4D494E41 func_19F368 (0x19F368)(obj + 0x320, the word after the tag)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125C50, ParseCommand_125C50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), text = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t r = call(rdram, ctx, runtime, 0x2018F0u, {text, frame.at(0), 0, frame.at(4)});
    if (r == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (call(rdram, ctx, runtime, 0x31287Cu, {0x68BE38u, g.ld32(frame.at(0))}) != 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t tag = g.ld32(r + 0x18);
    setReg(ctx, 3, g.ld32(tag));
    if (g.ld32(tag) == 0x4D494E41u)
        call(rdram, ctx, runtime, 0x19F368u, {obj + 0x320, g.ld32(tag + 4)});
    ret(ctx, 1);
}
