// 0x1F3648 HashNameNoCase_1F36B8(s): h = 0, for each char c (signed, A-Z made lower case) h = h * 33 ^ c; returns
// 0x1F36B8(h).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F3648, HashNameNoCase_1F36B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t p = arg(ctx, 0);
    uint32_t h = 0;
    for (;;)
    {
        int32_t c = static_cast<int8_t>(g.ld8(p));
        if (c == 0)
            break;
        if (static_cast<uint32_t>(c) - 0x41u < 0x1Au)
            c = static_cast<int8_t>(static_cast<uint8_t>(c + 0x20));
        ++p;
        h = ((h << 5) + h) ^ static_cast<uint32_t>(c);
    }
    setReg(ctx, 6, 0);
    setReg(ctx, 7, h);
    call(rdram, ctx, runtime, 0x1F36B8u, {h});
    retVoid(ctx);
}
