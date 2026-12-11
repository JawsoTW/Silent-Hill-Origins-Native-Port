// 0x1C4F48 FormatLabel_1C4F48(obj, alt): the 256-byte text at obj+0x304 is cleared and formatted: with +0x2E4 set,
// 0x69E7F8 with (+0x2FC, alt ? +0x2F4 : +0x2F8, +0x300); otherwise 0x69E810 with (alt ? +0x2F4 : +0x2F8); then
// obj+0x2D0's method 0xC4 (vtable at +0x258) gets the text.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C4F48, FormatLabel_1C4F48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t alt = reg64(ctx, 5);
    const uint32_t text = obj + 0x304u;
    call(rdram, ctx, runtime, 0x3124F4u, {text, 0, 0x100u});
    const uint32_t pick = g.ld32(obj + (alt != 0 ? 0x2F4u : 0x2F8u));
    if (g.ld32(obj + 0x2E4u) != 0)
        call(rdram, ctx, runtime, 0x314E00u, {text, 0x69E7F8u, g.ld32(obj + 0x2FCu), pick, g.ld32(obj + 0x300u)});
    else
        call(rdram, ctx, runtime, 0x314E00u, {text, 0x69E810u, pick});
    const uint32_t label = g.ld32(obj + 0x2D0u);
    const uint32_t vt = g.ld32(label + 0x258u);
    call(rdram, ctx, runtime, g.ld32(vt + 0xC4u),
         {label + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0xC0u)))), text, label});
    retVoid(ctx);
}
