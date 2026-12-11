// 0x1AA4F8 Construct_1AA4F8(obj): base 0x1A5398(obj) with the vtable 0x69B5E8 at +0xEC, 0x1AA7E0(obj + 0x1C), an array
// of 500 0x30-byte elements (count word first, 0x202490(0x5DD0, 2)) each built with 0x1A70F0, stored at +0x18 and
// registered with 0x1A5408(obj, 0x30, 500, array). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AA4F8, Construct_1AA4F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0xECu, 0x69B5E8u);
    call(rdram, ctx, runtime, 0x1A5398u, {obj});
    call(rdram, ctx, runtime, 0x1AA7E0u, {obj + 0x1Cu});
    const uint32_t mem = call(rdram, ctx, runtime, 0x202490u, {0x5DD0u, 2});
    g.st32(mem, 500);
    const uint32_t arr = mem + 0x10u;
    for (uint32_t i = 0; i < 500u; ++i)
        call(rdram, ctx, runtime, 0x1A70F0u, {arr + i * 0x30u});
    g.st32(obj + 0x18u, arr);
    call(rdram, ctx, runtime, 0x1A5408u, {obj, 0x30u, 500u, arr});
    ret(ctx, obj);
}
