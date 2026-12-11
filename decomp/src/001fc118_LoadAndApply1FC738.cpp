// 0x1FC118 LoadAndApply1FC738(obj, stream): buf = 0x2023C0(word obj+4, 2) (allocate), 0x24D518(stream, buf, word
// obj+4) (read), 0x1FC260(buf+4), 0x1FC738(buf+4, stream), then operator delete(buf) (0x2022E0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FC118, LoadAndApply1FC738, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t obj = arg(ctx, 0), stream = arg(ctx, 1);
    const uint32_t buffer = call(rdram, ctx, runtime, 0x2023C0u, {g.ld32(obj + 4u), 2u});
    call(rdram, ctx, runtime, 0x24D518u, {stream, buffer, g.ld32(obj + 4u)});
    call(rdram, ctx, runtime, 0x1FC260u, {buffer + 4u});
    call(rdram, ctx, runtime, 0x1FC738u, {buffer + 4u, stream});
    call(rdram, ctx, runtime, 0x2022E0u, {buffer});
    retVoid(ctx);
}
