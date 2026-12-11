// 0x1C12B8 LookupValue_1C12B8(a0, key): formats key with 0x69DBE8 into a 128-byte buffer, finds it in
// 0x1F4F58(0x1F48D0(), *0x339428, 0) with 0x1F4D20(found, buffer, &value) and returns value (0 when missing).
// the prologue's saves (s0 / s1 as quadwords, ra), next to value
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C12B8, LookupValue_1C12B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = arg(ctx, 1);
    Frame f(ctx, 0xC0);
    const uint32_t buf = f.at(0), value = f.at(0x80u);
    auto saveQ = [&](uint32_t off, int r)
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[r], 16);
        g.st64(f.at(off), q[0]);
        g.st64(f.at(off + 8u), q[1]);
    };
    saveQ(0xB0u, 16);
    saveQ(0xA0u, 17);
    g.st64(f.at(0x90u), reg64(ctx, 31));
    g.st32(value, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {buf, 0, 0x80u});
    call(rdram, ctx, runtime, 0x313F10u, {buf, 0x69DBE8u, key});
    const uint32_t table = g.ld32(0x339428u);
    call(rdram, ctx, runtime, 0x1F48D0u, {});
    if (reg64(ctx, 2) != 0)
    {
        call(rdram, ctx, runtime, 0x1F4F58u, {reg(ctx, 2), table, 0});
        if (reg64(ctx, 2) != 0)
            call(rdram, ctx, runtime, 0x1F4D20u, {reg(ctx, 2), buf, value});
    }
    ret(ctx, g.ld32(value));
}
