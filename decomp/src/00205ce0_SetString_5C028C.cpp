// 0x205CE0 SetString_5C028C(text): the string kept at 0x5C028C is replaced by a copy of text: the old one is freed
// (0x202350) when there is one, a new buffer of strlen(text) + 1 bytes comes from 0x202490(size, 2), and text is
// copied in (strcpy, 0x3129C8).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x205CE0, SetString_5C028C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t text = arg(ctx, 0);
    const uint32_t old = ld32(rdram, 0x5C028Cu);
    if (old != 0)
        call(rdram, ctx, runtime, 0x202350u, {old});
    const uint32_t length = call(rdram, ctx, runtime, 0x312AE0u, {text});
    const uint32_t copy = call(rdram, ctx, runtime, 0x202490u, {length + 1u, 2u});
    st32(rdram, 0x5C028Cu, copy);
    call(rdram, ctx, runtime, 0x3129C8u, {copy, text});
    retVoid(ctx);
}
