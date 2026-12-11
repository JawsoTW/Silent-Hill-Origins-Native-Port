// 0x1C44C8 InitTriggerObject_1C44C8(obj, cfg): base setup 0x1AE5A0(obj, cfg), type table +0x258 = 0x69E5B0, clears
// +0x260 .. +0x26C. Looks up the name under key 0x69E570 (0x206D58(name, 0)) into +0x260, reads a number (key
// 0x69E578, 0x197BA0) into +0x26C and a mode word (key 0x69E588): the three names at 0x69E598, 0x69E5A0 and
// 0x69E5A8 (0x31287C compare) give +0x268 = 0, 1 or 2 (another word leaves it 0). Returns obj. The function list
// runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C44C8, InitTriggerObject_1C44C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cfg = arg(ctx, 1);
    Frame f(ctx, 0x140);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        const uint32_t offs[3] = {0x130u, 0x120u, 0x110u}; // s0 .. s2
        for (uint32_t k = 0; k < 3; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x100u), reg64(ctx, 31));
    }
    call(rdram, ctx, runtime, 0x1AE5A0u, {obj, cfg});
    for (uint32_t off = 0x260u; off <= 0x26Cu; off += 4u)
        g.st32(obj + off, 0);
    g.st32(obj + 0x258u, 0x69E5B0u);
    const uint32_t name = f.at(0), mode = f.at(0x80u);
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69E570u, name, 0x80u});
    if (static_cast<int8_t>(g.ld8(name)) != 0)
        g.st32(obj + 0x260u, call(rdram, ctx, runtime, 0x206D58u, {name, 0}));
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69E578u, obj + 0x26Cu});
    call(rdram, ctx, runtime, 0x3124F4u, {mode, 0, 0x80u});
    call(rdram, ctx, runtime, 0x197CB0u, {cfg, 0x69E588u, mode, 0x80u});
    if (static_cast<int8_t>(g.ld8(mode)) != 0)
    {
        if (call(rdram, ctx, runtime, 0x31287Cu, {0x69E598u, mode}) == 0)
            g.st32(obj + 0x268u, 0);
        else if (call(rdram, ctx, runtime, 0x31287Cu, {0x69E5A0u, mode}) == 0)
            g.st32(obj + 0x268u, 1);
        else if (call(rdram, ctx, runtime, 0x31287Cu, {0x69E5A8u, mode}) == 0)
            g.st32(obj + 0x268u, 2);
    }
    ret(ctx, obj);
}
