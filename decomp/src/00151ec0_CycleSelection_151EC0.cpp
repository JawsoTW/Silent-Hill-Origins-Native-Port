// 0x151EC0 CycleSelection_151EC0(obj, buttons): moves the selection obj->+0xC (0..4, wrapping) down for bit 4 and up
// for bit 8 of buttons; when it changed, SetIfUnlocked_33EAC4 (0x1F3560)(the entry's word in the 0xC-byte table at
// 0x338558); returns whether bit 0x20 (confirm) is set
#include "ps2x_decomp.h"

PS2X_DECOMP(0x151EC0, CycleSelection_151EC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), buttons = arg(ctx, 1);
    const uint32_t before = g.ld32(obj + 0xC);
    if (buttons & 4u)
        g.st32(obj + 0xC, before - 1);
    if (buttons & 8u)
        g.st32(obj + 0xC, g.ld32(obj + 0xC) + 1);
    const int32_t index = static_cast<int32_t>(g.ld32(obj + 0xC) + 5) % 5;
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(index));
    g.st32(obj + 0xC, static_cast<uint32_t>(index));
    if (static_cast<uint32_t>(index) != before)
        call(rdram, ctx, runtime, 0x1F3560u, {g.ld32(static_cast<uint32_t>(index) * 0xCu + 0x338558u)});
    ret(ctx, (buttons & 0x20u) != 0 ? 1u : 0u);
}
