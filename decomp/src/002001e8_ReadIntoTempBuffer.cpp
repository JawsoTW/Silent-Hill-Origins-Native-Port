// 0x2001E8 ReadIntoTempBuffer(obj, stream): buf = 0x2023C0(word obj+4, 2) (allocate the size kept at obj+4),
// 0x24D518(stream, buf, word obj+4), then operator delete(buf) (0x2022E0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2001E8, ReadIntoTempBuffer, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0), stream = arg(ctx, 1);
    const uint32_t buffer = call(rdram, ctx, runtime, 0x2023C0u, {ld32(rdram, obj + 4u), 2u});
    call(rdram, ctx, runtime, 0x24D518u, {stream, buffer, ld32(rdram, obj + 4u)});
    call(rdram, ctx, runtime, 0x2022E0u, {buffer});
    retVoid(ctx);
}
