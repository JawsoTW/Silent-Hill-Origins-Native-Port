// 0x1EDCE8 RegisterMovieRpc(): makes sure two handlers are registered. Handler 0xA07 (id in the word at 0x33E7BC):
// 0x255F90(0xA07) finds it; when it is missing it is made with 0x255E78(12, 0xA07, 0x1EDDD0, 0x1EDE08, 0x1EDE50)
// (failure: return 0) and must then be the one 0x255F08(0xA07, 0x1EDE80, 0x1EDEE8, 0x1EDF28) gives (else return 0).
// Handler 0xA0A (id in the word at 0x33E7C0): 0x2257D8(0xA0A), or when missing 0x225798(4, 0xA0A, 0x1EE030,
// 0x1EE0A0). Returns 1 when both are there (the last as id >= 0). 0x20-byte frame: return address at +0, s0 at +0x10.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EDCE8, RegisterMovieRpc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x10), s0[0]);
    g.st64(f.at(0x18), s0[1]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg(ctx, 16, 0x340000u);
    const auto done = [&](uint64_t v0)
    {
        std::memcpy(&ctx->r[16], s0, 16);
        setReg64(ctx, 2, v0);
        retVoid(ctx);
    };
    call(rdram, ctx, runtime, 0x255F90u, {0xA07u});
    g.st32(0x33E7BCu, reg(ctx, 2));
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        call(rdram, ctx, runtime, 0x255E78u, {0xCu, 0xA07u, 0x1EDDD0u, 0x1EDE08u, 0x1EDE50u});
        g.st32(0x33E7BCu, reg(ctx, 2));
        if (static_cast<int32_t>(reg(ctx, 2)) < 0)
        {
            setReg(ctx, 4, 0xA0Au);
            return done(0);
        }
        call(rdram, ctx, runtime, 0x255F08u, {0xA07u, 0x1EDE80u, 0x1EDEE8u, 0x1EDF28u});
        const uint32_t id = g.ld32(0x33E7BCu);
        setReg(ctx, 3, id);
        setReg(ctx, 4, 0xA0Au);
        if (reg64(ctx, 2) != sext(id))
            return done(0);
    }
    call(rdram, ctx, runtime, 0x2257D8u, {0xA0Au});
    g.st32(0x33E7C0u, reg(ctx, 2));
    if (static_cast<int32_t>(reg(ctx, 2)) >= 0)
        return done(1);
    call(rdram, ctx, runtime, 0x225798u, {4u, 0xA0Au, 0x1EE030u, 0x1EE0A0u});
    const int64_t id = static_cast<int64_t>(reg64(ctx, 2));
    g.st32(0x33E7C0u, reg(ctx, 2));
    setReg64(ctx, 3, ~0ull);
    done(id > -1 ? 1 : 0);
}
