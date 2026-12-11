// 0x180158 UpdateStatPercentages(): turns the three tallies 0..2 of the float table (GetFloat6BF9A0 0x17E428) into
// shares of 100 in entries 13..15 (SetFloat6BF9A0 0x17E440), or 0 when they add up to nothing. Then for every item
// in the list at [0x3389E8] (next at +4) whose CompareFloat40 (0x17E7A8) passes, kept in the table 0x735080 by the
// item's index +0x34, and whose value LookupValue_17E5F0 says is 0, applies table entry 0x3388B8 (0x17E668, 1).
// Then [0x3389F0] = 1 and every item of the list at [0x3389EC] with a value for its +0x38 applies 0x3388F0
// (0x17E898, its +0x34, 1).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x180158, UpdateStatPercentages, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    g.stf(frame.at(0x40), ctx->f[22]);
    g.stf(frame.at(0x38), ctx->f[21]);
    g.stf(frame.at(0x30), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0)), &ctx->r[31], 8);
    constexpr uint32_t kGet = 0x17E428u, kSet = 0x17E440u, kLookup = 0x17E5F0u;
    const auto get = [&](uint32_t i) {
        setReg(ctx, 4, i);
        call(rdram, ctx, runtime, kGet, {});
        return ctx->f[0];
    };
    const auto set = [&](uint32_t i, float v) {
        setReg(ctx, 4, i);
        ctx->f[12] = v;
        call(rdram, ctx, runtime, kSet, {});
    };
    const auto callWith = [&](uint32_t fn, uint32_t a0) {
        setReg64(ctx, 4, sext(a0));
        call(rdram, ctx, runtime, fn, {});
        return static_cast<uint32_t>(reg64(ctx, 2));
    };

    // PS2RECOMP-QUIRK: add.s / div.s / mul.s / c.lt.s with host float rules
    const float a = get(0u), b = get(1u);
    const float total = add_s(add_s(a, b), get(2u));
    if (lt_s(0.0f, total))
    {
        for (uint32_t i = 0; i < 3; ++i)
        {
            const float share = div_s(get(i), total);
            set(13u + i, mul_s(share, 100.0f));
        }
    }
    else
        for (uint32_t i = 13; i <= 15; ++i)
            set(i, 0.0f);

    for (uint32_t node = g.ld32(0x3389E8u); node != 0; node = g.ld32(node + 4u))
    {
        const uint32_t passed = callWith(0x17E7A8u, g.ld32(node)); // CompareFloat40
        g.st32(0x735080u + (g.ld32(g.ld32(node) + 0x34u) << 2), passed);
        if (passed == 0)
            continue;
        if (callWith(kLookup, g.ld32(g.ld32(node) + 0x34u)) != 0)
            continue;
        setReg(ctx, 5, 1u);
        callWith(0x17E668u, g.ld32(g.ld32(node) + 0x34u)); // ApplyTableEntry3388B8
    }
    const uint32_t second = g.ld32(0x3389ECu);
    g.st32(0x3389F0u, 1u);
    setReg(ctx, 2, 0x340000u);
    for (uint32_t node = second; node != 0; node = g.ld32(node + 4u))
    {
        const uint32_t found = callWith(kLookup, g.ld32(g.ld32(node) + 0x38u));
        setReg(ctx, 5, 1u);
        if (found != 0)
            callWith(0x17E898u, g.ld32(g.ld32(node) + 0x34u)); // ApplyTableEntry3388F0
    }

    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0)), 8);
    ctx->f[22] = g.ldf(frame.at(0x40));
    ctx->f[21] = g.ldf(frame.at(0x38));
    ctx->f[20] = g.ldf(frame.at(0x30));
    retVoid(ctx);
}
