// 0x1C3798 SetColor_1C3798(obj, i): obj+0x250 = the word at obj + 0x858 + i*12, and the three items at obj+0x818,
// +0x81C, +0x820 get method 0xD4 (vtable at +0x258) with that 12-byte entry.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C3798, SetColor_1C3798, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), i = arg(ctx, 1);
    const uint32_t entry = i * 12u + obj + 0x858u;
    g.st32(obj + 0x250u, g.ld32(entry));
    for (uint32_t off : {0x818u, 0x81Cu, 0x820u})
    {
        const uint32_t item = g.ld32(obj + off);
        const uint32_t vt = g.ld32(item + 0x258u);
        call(rdram, ctx, runtime, g.ld32(vt + 0xD4u),
             {item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0xD0u)))), entry, item});
    }
    retVoid(ctx);
}
