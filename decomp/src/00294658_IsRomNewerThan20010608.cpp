// 0x294658 IsRomNewerThan20010608(): reads "rom0:ROMVER" (0x3257D8 open, 0x325E20 one byte at a time up to the
// terminating 0 or 256 bytes, 0x325A68 close) and returns 1 when the date at its end (the 8 digits that end 9 bytes
// before the stop, read with 0x314F78 atoi) is after 20010608, else 0; -1 when the file can't be opened.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x294658, IsRomNewerThan20010608, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x140); // the game's stack frame: the text is read to its +0
    const uint32_t text = stackFrame.at(0);
    // the game saves s0, s1, s2 and ra right after the text: the number read at its end can run on into them
    g.st64(stackFrame.at(0x100), reg64(ctx, 16));
    g.st64(stackFrame.at(0x110), reg64(ctx, 17));
    g.st64(stackFrame.at(0x120), reg64(ctx, 18));
    g.st64(stackFrame.at(0x130), reg64(ctx, 31));
    const uint32_t file = call(rdram, ctx, runtime, 0x3257D8u, {0x6AD018u, 1});
    if (static_cast<int32_t>(file) < 0)
        return ret(ctx, 0xFFFFFFFFu);
    uint32_t length = 0;
    while (length < 0x100u)
    {
        call(rdram, ctx, runtime, 0x325E20u, {file, text + length, 1});
        if (g.ld8(text + length) == 0)
            break;
        ++length;
    }
    if (length == 0x100u)
        setReg(ctx, 5, text + length); // the game's a1 when the text fills the buffer
    call(rdram, ctx, runtime, 0x325A68u, {file});
    const int32_t date = static_cast<int32_t>(call(rdram, ctx, runtime, 0x314F78u, {text + length - 9u}));
    return ret(ctx, date > 20010608 ? 1u : 0u);
}
