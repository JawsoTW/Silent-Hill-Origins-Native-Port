// 0x267C98 CreateLightFromDesc(desc): makes an object with 0x249108 and copies the description's first two words
// into it (+0x2C / +0x30), then builds its light: 0x304878(object) a light, 0x307130() a frame, attached with
// 0x304B30(light, 0, frame, 0) and 0x304360; 0x304A18(that, the frame's first word, 0, 0); 0x3070A0(that, 1,
// desc+8) and (that, 2, desc+0xC); last 0x307100(that, desc+0x10). Returns the object.
// 0x50-byte frame: ra +0, s3..s0 +0x10..+0x40.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x267C98, CreateLightFromDesc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t desc = reg(ctx, 4); // s1
    Frame f(ctx, 0x50);
    uint64_t s[8]; // s0-s3
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 4; ++i)
    {
        g.st64(f.at(0x40u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x48u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0), ra);
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const uint64_t object = fn(0x249108u); // s3
    g.st32(static_cast<uint32_t>(object) + 0x2Cu, g.ld32(desc));
    g.st32(static_cast<uint32_t>(object) + 0x30u, g.ld32(desc + 4u));
    setReg64(ctx, 4, object);
    const uint64_t light = fn(0x304878u); // s0
    const uint64_t frame = fn(0x307130u); // s2
    setReg64(ctx, 4, light);
    setReg(ctx, 5, 0);
    setReg64(ctx, 6, frame);
    setReg(ctx, 7, 0);
    setReg64(ctx, 4, fn(0x304B30u));
    const uint64_t r = fn(0x304360u);
    setReg64(ctx, 4, r);
    setReg(ctx, 5, g.ld32(static_cast<uint32_t>(frame)));
    setReg(ctx, 6, 0);
    setReg(ctx, 7, 0);
    setReg64(ctx, 4, fn(0x304A18u));
    setReg(ctx, 5, 1);
    setReg(ctx, 6, g.ld32(desc + 8u));
    setReg64(ctx, 4, fn(0x3070A0u));
    setReg(ctx, 5, 2);
    setReg(ctx, 6, g.ld32(desc + 0xCu));
    setReg64(ctx, 4, fn(0x3070A0u));
    setReg(ctx, 5, g.ld32(desc + 0x10u));
    fn(0x307100u);
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, ra);
    setReg64(ctx, 2, object);
    retVoid(ctx);
}
