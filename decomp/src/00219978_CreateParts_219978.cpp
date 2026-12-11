// 0x219978 CreateParts_219978(obj): builds obj's parts, each allocated with 0x2023C0(size, 2) and then constructed:
// +0 = 0x21AB30(8 bytes), +8 = 0x21AF30(8 bytes), +4 = 0x21ACA8(0x13884 bytes); clears +0xC and +0x10; makes two
// pools with 0x24C310(0x10 / 8, 0x80, 4, 5) at +0x28 and +0x2C; clears +0x18 and +0x14; then 0x21AA50().
// Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x219978, CreateParts_219978, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    auto construct = [&](uint32_t size, uint32_t ctor)
    { return call(rdram, ctx, runtime, ctor, {call(rdram, ctx, runtime, 0x2023C0u, {size, 2u})}); };
    g.st32(obj + 0x0u, construct(8u, 0x21AB30u));
    g.st32(obj + 0x8u, construct(8u, 0x21AF30u));
    const uint32_t big = construct(0x13884u, 0x21ACA8u);
    g.st32(obj + 0xCu, 0);
    g.st32(obj + 0x10u, 0);
    g.st32(obj + 0x4u, big);
    g.st32(obj + 0x28u, call(rdram, ctx, runtime, 0x24C310u, {0x10u, 0x80u, 4u, 5u}));
    const uint32_t pool = call(rdram, ctx, runtime, 0x24C310u, {8u, 0x80u, 4u, 5u});
    g.st32(obj + 0x18u, 0);
    g.st32(obj + 0x14u, 0);
    g.st32(obj + 0x2Cu, pool);
    call(rdram, ctx, runtime, 0x21AA50u, {});
    ret(ctx, obj);
}
