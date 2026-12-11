// 0x2E1F48 InitSoundListener (obj, unused, src): clears the 0x80-byte block at +0x40 (0x3124F4), 0x2E01A8(obj), then sets its defaults: kind
// src->+0 & 0x18, the two constants at gp-0x7D5C / -0x7D58, scales 1.0 and 0.5, the rest 0; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2E1F48, InitSoundListener, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64), src = arg(ctx, 2), b = obj + 0x40;
    jal(rdram, ctx, runtime, 0x3124F4u, {b, 0u, 0x80u});
    g.st32(b + 4, 0);
    g.st32(obj + 0x40, 0);
    setReg64(ctx, 4, obj64);
    jal(rdram, ctx, runtime, 0x2E01A8u);
    const uint32_t kind = g.ld32(src) & 0x18u;
    ctx->f[0] = g.ldf(0x6BB070u - 0x7D5Cu);
    const float k = g.ldf(0x6BB070u - 0x7D58u);
    g.st32(b + 0xC, kind);
    g.stf(b + 0x14, ctx->f[0]);
    g.stf(b + 0x48, 1.0f);
    g.stf(b + 0x4C, k);
    g.stf(b + 0x54, 0.5f);
    g.st32(b + 0x5C, 0);
    g.stf(b + 0x18, 1.0f);
    g.st32(b + 0x1C, 0);
    g.st32(b + 0x2C, 0);
    g.st32(b + 0x20, 0);
    g.st32(b + 0x24, 0);
    g.stf(b + 0x50, 0.5f);
    g.st32(b + 0x58, 0);
    g.st32(b + 8, 0);
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
