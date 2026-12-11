// 0x1FF778 RegisterPlugin7FF(): offset = 0x255E78(4, 0x7FF, ClearFieldAtOffset_5C0144, 0, CopyFieldAtOffset_5C0144)
// (a 4-byte plugin, id 0x7FF); the offset is kept at 0x5C0144. Returns 1 when it is not 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FF778, RegisterPlugin7FF, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t offset = call(rdram, ctx, runtime, 0x255E78u, {4u, 0x7FFu, 0x1FF740u, 0u, 0x1FF758u});
    st32(rdram, 0x5C0144u, offset);
    ret(ctx, offset != 0 ? 1u : 0u);
}
