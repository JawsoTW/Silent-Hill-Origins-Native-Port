// 0x1C6418 StartWhenAllSet_1C6418(obj): only when all five slots (0x44 bytes from +0x28C) are set: sets +0x3C0 and
// +0x3C4 = 1, calls the part +0x3CC's virtual +0x50 (table *(part +0x34), this offset +0x50, function +0x54) with
// (4, part) and clears 0x40 bytes at *(obj +0x44) +0xF8 (0x3124F4). Returns 1, or 0 when a slot is empty. The
// function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C6418, StartWhenAllSet_1C6418, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x20);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x10u), q[0]);
        g.st64(f.at(0x18u), q[1]);
        g.st64(f.at(0u), reg64(ctx, 31));
    }
    for (uint32_t k = 0; k < 5; ++k)
    {
        if (g.ld32(obj + 0x28Cu + k * 0x44u) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    g.st32(obj + 0x3C0u, 1);
    g.st32(obj + 0x3C4u, 1);
    const uint32_t part = g.ld32(obj + 0x3CCu);
    const uint32_t table = g.ld32(part + 0x34u);
    const uint32_t self = part + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(table + 0x50u))));
    call(rdram, ctx, runtime, g.ld32(table + 0x54u), {self, 4u, part});
    call(rdram, ctx, runtime, 0x3124F4u, {g.ld32(obj + 0x44u) + 0xF8u, 0, 0x40u});
    ret(ctx, 1);
}
