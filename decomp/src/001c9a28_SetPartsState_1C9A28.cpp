// 0x1C9A28 SetPartsState_1C9A28(obj, state): passes state to the four parts +0x3F0 .. +0x3FC through their virtual
// +0xF8 (table part +0x258, this offset +0xF8, function +0xFC; args (state, part)), then gives parts 2-4 their
// values through virtual +0xB8: +0x400 .. +0x408 when +0x278 is set, else +0x40C .. +0x414. The function list runs
// this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C9A28, SetPartsState_1C9A28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), state = arg(ctx, 1);
    Frame f(ctx, 0x30);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x20u), q[0]);
        g.st64(f.at(0x28u), q[1]);
        g.st64(f.at(0x10u), q[2]);
        g.st64(f.at(0x18u), q[3]);
        g.st64(f.at(0u), reg64(ctx, 31));
    }
    auto virt = [&](uint32_t part, uint32_t slot, uint32_t value)
    {
        const uint32_t table = g.ld32(part + 0x258u);
        const uint32_t self = part + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(table + slot))));
        call(rdram, ctx, runtime, g.ld32(table + slot + 4u), {self, value, part});
    };
    for (uint32_t k = 0; k < 4; ++k)
        virt(g.ld32(obj + 0x3F0u + k * 4u), 0xF8u, state);
    const uint32_t values = g.ld32(obj + 0x278u) != 0 ? obj + 0x400u : obj + 0x40Cu;
    for (uint32_t k = 0; k < 3; ++k)
        virt(g.ld32(obj + 0x3F4u + k * 4u), 0xB8u, g.ld32(values + k * 4u));
    retVoid(ctx);
}
