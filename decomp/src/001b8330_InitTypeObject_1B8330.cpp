// 0x1B8330 InitTypeObject_1B8330(obj, cfg): runs the shared setup 0x1AE5A0(obj, cfg), sets the table +0x258 =
// 0x69CE68, +0x2A0 = 1, +0x324 = 0x69CD58, +0x2C0 = 3.0303 and clears +0x260 .. +0x2AC, +0x314 .. +0x330, the
// 0x50 bytes at +0x2C4 and the 0x10 bytes at +0x2B0. It then reads six names from the config (keys at
// 0x69CD98 .. 0x69CDE8, 0x197CB0) and looks each one up (0x197100(name, -1)) into +0x274 .. +0x288, reads a
// number (0x197A90, key 0x69CDF8) into +0x2A0 and a list (0x197F00, key 0x69CE08) into +0x260, and looks up the two
// names under 0x69CE10 / 0x69CE20 (0x206D58(name, 0)) into +0x2A8 / +0x2AC. Returns obj.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B8330, InitTypeObject_1B8330, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cfg = arg(ctx, 1);
    Frame f(ctx, 0x140);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        g.st64(f.at(0x130u), q[0]);
        g.st64(f.at(0x138u), q[1]);
        g.st64(f.at(0x120u), q[2]);
        g.st64(f.at(0x128u), q[3]);
        g.st64(f.at(0x110u), q[4]);
        g.st64(f.at(0x118u), q[5]);
        g.st64(f.at(0x100u), reg64(ctx, 31));
    }
    call(rdram, ctx, runtime, 0x1AE5A0u, {obj, cfg});
    g.st32(obj + 0x258u, 0x69CE68u);
    g.st32(obj + 0x2C0u, 0);
    g.st32(obj + 0x2A0u, 1);
    for (uint32_t off = 0x260u; off < 0x2A0u; off += 4)
        g.st32(obj + off, 0);
    for (const uint32_t off : {0x2A4u, 0x2A8u, 0x2ACu, 0x314u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x324u, 0x69CD58u);
    for (const uint32_t off : {0x318u, 0x320u, 0x31Cu, 0x328u, 0x32Cu, 0x330u})
        g.st32(obj + off, 0);
    g.st32(obj + 0x2C0u, 0x4041F07Cu); // 3.0303f
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x2C4u, 0, 0x50u, 0x69CD58u}); // a3 still holds the +0x324 value
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x2B0u, 0, 0x10u});
    const uint32_t text = f.at(0);
    for (uint32_t k = 0; k < 6; ++k)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {text, 0, 0x80u});
        call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69CD98u + k * 0x10u, text, 0x80u});
        if (static_cast<int8_t>(g.ld8(text)) != 0)
            g.st32(obj + 0x274u + k * 4u, call(rdram, ctx, runtime, 0x197100u, {text, 0xFFFFFFFFu}));
    }
    call(rdram, ctx, runtime, 0x197A90u, {cfg, 0x69CDF8u, obj + 0x2A0u});
    call(rdram, ctx, runtime, 0x197F00u, {cfg, 0x69CE08u, obj + 0x260u});
    const uint32_t model = f.at(0x80u);
    const uint32_t modelKeys[2] = {0x69CE10u, 0x69CE20u};
    for (uint32_t k = 0; k < 2; ++k)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {model, 0, 0x80u});
        call(rdram, ctx, runtime, 0x197CB0u, {cfg, modelKeys[k], model, 0x80u});
        if (static_cast<int8_t>(g.ld8(model)) != 0)
            g.st32(obj + 0x2A8u + k * 4u, call(rdram, ctx, runtime, 0x206D58u, {model, 0}));
    }
    ret(ctx, obj);
}
