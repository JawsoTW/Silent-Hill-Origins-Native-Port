// 0x1C48B0 InitMeterObject_1C48B0(obj, cfg): base setup 0x1B5448(obj, cfg), type table +0x258 = 0x69E818, clears
// +0x2D0 .. +0x300 with +0x2D8 = 10 and +0x2E4 = 1, clears 0x100 bytes at +0x304. The text under key 0x69E790
// picks +0x2D8: the index of the matching one of the nine names at 0x339848 (0x31287C compare == 0, last match
// wins). Then the id of the text under 0x69E7A0 (0x197100(text, -1)) goes into +0x2D4, the names under 0x69E7B0
// and 0x69E7B8 (0x206D58(name, 0)) into +0x2EC and +0x2F0, and the values under 0x69E7C0, 0x69E7D0 and 0x69E7E8
// are read into +0x2DC, +0x2E0 and +0x2E4 (0x197A90). Returns obj.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C48B0, InitMeterObject_1C48B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cfg = arg(ctx, 1);
    Frame f(ctx, 0x220);
    {
        uint64_t q[18];
        std::memcpy(q, &ctx->r[16], 128);
        std::memcpy(q + 16, &ctx->r[30], 16);
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(0x210u - k * 0x10u), q[2 * k]);
            g.st64(f.at(0x218u - k * 0x10u), q[2 * k + 1]);
        }
        g.st64(f.at(0x190u), q[16]);
        g.st64(f.at(0x198u), q[17]);
        g.st64(f.at(0x180u), reg64(ctx, 31));
    }
    call(rdram, ctx, runtime, 0x1B5448u, {obj, cfg});
    for (const uint32_t off : {0x2D0u, 0x2D4u, 0x2DCu, 0x2E0u, 0x2E8u, 0x2ECu, 0x2F0u, 0x2F4u, 0x2F8u, 0x2FCu, 0x300u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x2E4u, 1);
    g.st32(obj + 0x2D8u, 10);
    g.st32(obj + 0x258u, 0x69E818u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x304u, 0, 0x100u, 10}); // a3 still holds the 10
    const uint32_t kind = f.at(0), id = f.at(0x80u), name = f.at(0x100u);
    call(rdram, ctx, runtime, 0x3124F4u, {kind, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69E790u, kind, 0x80u});
    if (static_cast<int8_t>(g.ld8(kind)) != 0)
    {
        for (uint32_t k = 0; k < 9; ++k)
            if (call(rdram, ctx, runtime, 0x31287Cu, {g.ld32(0x339848u + k * 4u), kind}) == 0)
                g.st32(obj + 0x2D8u, k);
    }
    call(rdram, ctx, runtime, 0x3124F4u, {id, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69E7A0u, id, 0x80u});
    if (static_cast<int8_t>(g.ld8(id)) != 0)
        g.st32(obj + 0x2D4u, call(rdram, ctx, runtime, 0x197100u, {id, 0xFFFFFFFFu}));
    const uint32_t nameKeys[2] = {0x69E7B0u, 0x69E7B8u};
    for (uint32_t k = 0; k < 2; ++k)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
        call(rdram, ctx, runtime, 0x197CB0u, {cfg, nameKeys[k], name, 0x80u});
        if (static_cast<int8_t>(g.ld8(name)) != 0)
            g.st32(obj + 0x2ECu + k * 4u, call(rdram, ctx, runtime, 0x206D58u, {name, 0}));
    }
    call(rdram, ctx, runtime, 0x197A90u, {cfg, 0x69E7C0u, obj + 0x2DCu});
    call(rdram, ctx, runtime, 0x197A90u, {cfg, 0x69E7D0u, obj + 0x2E0u});
    call(rdram, ctx, runtime, 0x197A90u, {cfg, 0x69E7E8u, obj + 0x2E4u});
    ret(ctx, obj);
}
