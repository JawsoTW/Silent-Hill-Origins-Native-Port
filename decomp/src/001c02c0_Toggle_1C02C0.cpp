// 0x1C02C0 Toggle_1C02C0(obj): +0x2CC = 1, +0x2DC = 0 and the flag +0x2C8 flips (^1). Turned on it plays 0x6B4438
// (unless already playing at *0x701A70, or empty) through 0x1FF460({sound, 0}), sets +0x2D8 = 512.0 and +0x2D4 = the
// float +4 of row +0x260 of the 0x1C-byte table at 0x3394D8; turned off it plays 0x6B4440 the same way, with +0x2D4 =
// 512.0 and +0x2D8 = that float. Either way the 0x40 bytes at *(+0x44)+0xF8 are cleared (0x3124F4).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C02C0, Toggle_1C02C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x30);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x20u), q[0]); // the prologue's saves, which 0x1FF460 sees next to the request
        g.st64(f.at(0x28u), q[1]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    g.st32(obj + 0x2CCu, 1);
    const uint32_t on = g.ld32(obj + 0x2C8u) ^ 1u;
    g.st32(obj + 0x2DCu, 0);
    g.st32(obj + 0x2C8u, on);
    const uint32_t sound = g.ld32(on != 0 ? 0x6B4438u : 0x6B4440u);
    if (sound != g.ld32(0x701A70u) && g.ld32(sound) != 0)
    {
        g.st32(f.at(0), sound);
        g.st32(f.at(4), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {f.at(0), sound});
    }
    const uint32_t row = static_cast<uint32_t>(static_cast<int32_t>(g.ld32(obj + 0x260u)) * 0x1C);
    const float pos = g.ldf(0x3394D8u + row + 4u);
    g.stf(on != 0 ? obj + 0x2D8u : obj + 0x2D4u, 512.0f);
    g.stf(on != 0 ? obj + 0x2D4u : obj + 0x2D8u, pos);
    setReg(ctx, 3, row);
    call(rdram, ctx, runtime, 0x3124F4u, {g.ld32(obj + 0x44u) + 0xF8u, 0, 0x40u});
    retVoid(ctx);
}
