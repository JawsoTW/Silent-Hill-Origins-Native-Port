// 0x1B6068 InitLamp_1B6068(obj, cfg): the base set-up 0x1AE5A0(obj, cfg), then +0x258 = 0x69CA30 (vtable), +0x268 =
// 2, +0x298 = 0x69CB40, the words +0x260/264/284/288/28C/290/294/29C/2A0/2A4 = 0, the 12 bytes at +0x26C and at
// +0x278 cleared (0x3124F4 = memset). Then reads the settings with 0x197BA0 (int: 0x69C958 -> +0x264, 0x69C968 ->
// +0x284, 0x69C978 -> +0x288) and three colours with 0x197DC8 (into a stack word that starts as 0xFFFFFFFF and keeps
// the last value): 0x69C988 -> +0x27C, 0x69C998 -> +0x278, 0x69C9A8 -> +0x280, stored as the bytes from the top
// down; then ints 0x69C9B8 -> +0x270, 0x69C9C8 -> +0x26C, 0x69C9D8 -> +0x274. Returns obj.
// each colour word goes in as bytes: top byte, then the next two, then the low byte last
// a3 / t0 keep the previous colour's shifted word and low byte into the next call, as the game leaves them
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B6068, InitLamp_1B6068, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cfg = arg(ctx, 1);
    Frame f(ctx, 0x60);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        const uint32_t offs[4] = {0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s3
        for (uint32_t k = 0; k < 4; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    call(rdram, ctx, runtime, 0x1AE5A0u, {obj, cfg});
    g.st32(obj + 0x258u, 0x69CA30u);
    g.st32(obj + 0x268u, 2);
    g.st32(obj + 0x260u, 0);
    g.st32(obj + 0x264u, 0);
    g.st32(obj + 0x284u, 0);
    g.st32(obj + 0x288u, 0);
    g.st32(obj + 0x298u, 0x69CB40u);
    g.st32(obj + 0x28Cu, 0);
    g.st32(obj + 0x294u, 0);
    g.st32(obj + 0x290u, 0);
    g.st32(obj + 0x29Cu, 0);
    g.st32(obj + 0x2A0u, 0);
    g.st32(obj + 0x2A4u, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x26Cu, 0, 0xCu});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x278u, 0, 0xCu});
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69C958u, obj + 0x264u});
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69C968u, obj + 0x284u});
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69C978u, obj + 0x288u});
    const uint32_t colour = f.at(0);
    g.st32(colour, 0xFFFFFFFFu);
    auto readColour = [&](uint32_t key, uint32_t to)
    {
        call(rdram, ctx, runtime, 0x197DC8u, {cfg, key, colour});
        const uint32_t v = g.ld32(colour);
        g.st8(to, static_cast<uint8_t>(v >> 24));
        g.st8(to + 1u, static_cast<uint8_t>((v & 0xFFFFFFu) >> 16));
        g.st8(to + 2u, static_cast<uint8_t>(v >> 8));
        g.st8(to + 3u, g.ld8(colour));
        return v;
    };
    uint32_t v = readColour(0x69C988u, obj + 0x27Cu);
    setReg(ctx, 7, v >> 8);
    setReg(ctx, 8, g.ld8(colour));
    v = readColour(0x69C998u, obj + 0x278u);
    setReg(ctx, 7, v >> 8);
    setReg(ctx, 8, g.ld8(colour));
    const uint32_t last = readColour(0x69C9A8u, obj + 0x280u);
    setReg(ctx, 7, g.ld8(colour));
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69C9B8u, obj + 0x270u});
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69C9C8u, obj + 0x26Cu});
    call(rdram, ctx, runtime, 0x197BA0u, {cfg, 0x69C9D8u, obj + 0x274u});
    setReg(ctx, 3, last >> 24);
    ret(ctx, obj);
}
