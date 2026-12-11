// 0x1B93D0 InitScreenObject_1B93D0(obj, cfg): base setup 0x1AE5A0(obj, cfg), type table +0x258 = 0x69D058, clears
// +0x260 .. +0x280. Looks up the name under key 0x69CFD0 (0x206D58(name, 0)) into +0x260; when that name has an
// extension (0x317420(name, '.')) that matches 0x69CFE0 or 0x69CFE8 (0x317258 compares) sets +0x280 = 1. Reads five numbers (0x197BA0, keys 0x69CFF0 .. 0x69D030) into +0x26C .. +0x27C. Returns obj. The
// function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B93D0, InitScreenObject_1B93D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cfg = arg(ctx, 1);
    Frame f(ctx, 0xC0);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        const uint32_t offs[3] = {0xB0u, 0xA0u, 0x90u}; // s0 .. s2
        for (uint32_t k = 0; k < 3; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x80u), reg64(ctx, 31));
    }
    call(rdram, ctx, runtime, 0x1AE5A0u, {obj, cfg});
    for (uint32_t off = 0x260u; off <= 0x280u; off += 4u)
        g.st32(obj + off, 0);
    g.st32(obj + 0x258u, 0x69D058u);
    const uint32_t name = f.at(0);
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69CFD0u, name, 0x80u});
    if (static_cast<int8_t>(g.ld8(name)) != 0)
    {
        const uint32_t found = call(rdram, ctx, runtime, 0x206D58u, {name, 0});
        g.st32(obj + 0x260u, found);
        const uint32_t ext = call(rdram, ctx, runtime, 0x317420u, {found, 0x2Eu});
        if (ext != 0)
        {
            if (call(rdram, ctx, runtime, 0x317258u, {ext, 0x69CFE0u}) == 0 ||
                call(rdram, ctx, runtime, 0x317258u, {ext, 0x69CFE8u}) == 0)
                g.st32(obj + 0x280u, 1);
        }
    }
    const uint32_t keys[5] = {0x69CFF0u, 0x69D000u, 0x69D010u, 0x69D020u, 0x69D030u};
    for (uint32_t k = 0; k < 5; ++k)
        call(rdram, ctx, runtime, 0x197BA0u, {cfg, keys[k], obj + 0x26Cu + k * 4u});
    ret(ctx, obj);
}
