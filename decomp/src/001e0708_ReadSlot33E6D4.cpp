// 0x1E0708 ReadSlot33E6D4(stream, unused, obj): reads three words (0x249EF8, 4 bytes each, into a record on the stack:
// 0x70-byte frame, return address at +0x20, s3..s0 at +0x30..+0x60) into obj's slot (obj + word at 0x33E6D4, re-read
// each time): +0 = the first, +4 = (+4 & 0xFFFF0000) + the second, +8 = the third (an id). For an id >= 0 with an
// object s = 0x1DDB80(id): slot+0xC = 0x276380(0x276338(s), 0x18) and 0x275570(it, s) must work. Returns stream, or 0
// when a read or that setup fails.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E0708, ReadSlot33E6D4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4), obj64 = reg64(ctx, 6);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0x70);
    uint64_t s[8];
    std::memcpy(s, &ctx->r[16], 64);
    g.st64(f.at(0x60), s[0]);
    g.st64(f.at(0x68), s[1]);
    g.st64(f.at(0x50), s[2]);
    g.st64(f.at(0x58), s[3]);
    g.st64(f.at(0x40), s[4]);
    g.st64(f.at(0x48), s[5]);
    g.st64(f.at(0x30), s[6]);
    g.st64(f.at(0x38), s[7]);
    g.st64(f.at(0x20), reg64(ctx, 31));
    setReg64(ctx, 17, obj64);
    setReg64(ctx, 19, stream);
    const auto done = [&](uint64_t v0)
    {
        std::memcpy(&ctx->r[16], s, 64);
        setReg64(ctx, 2, v0);
        retVoid(ctx);
    };
    for (const uint32_t at : {0u, 4u, 8u})
    {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, f.at(at));
        setReg(ctx, 6, 4);
        call(rdram, ctx, runtime, 0x249EF8u);
        if (reg64(ctx, 2) == 0)
        {
            setReg64(ctx, 4, stream);
            return done(0);
        }
    }
    setReg(ctx, 18, 0x340000u);
    const uint32_t w0 = g.ld32(f.at(0)), w1 = g.ld32(f.at(4)), id = g.ld32(f.at(8));
    setReg(ctx, 6, w1);
    setReg(ctx, 7, id);
    setReg64(ctx, 5, 0xFFFFFFFFFFFF0000ull);
    setReg(ctx, 3, w0);
    g.st32(obj + g.ld32(0x33E6D4u), w0);
    uint32_t slot = obj + g.ld32(0x33E6D4u);
    const uint32_t mixed = (g.ld32(slot + 4u) & 0xFFFF0000u) + w1;
    g.st32(slot + 4u, mixed);
    setReg(ctx, 4, slot);
    setReg(ctx, 2, mixed);
    slot = obj + g.ld32(0x33E6D4u);
    setReg(ctx, 3, slot);
    g.st32(slot + 8u, id);
    if (static_cast<int32_t>(id) < 0)
        return done(stream);
    call(rdram, ctx, runtime, 0x1DDB80u, {id});
    const uint64_t res = reg64(ctx, 2);
    setReg64(ctx, 16, res);
    if (res == 0)
        return done(stream);
    setReg64(ctx, 4, res);
    call(rdram, ctx, runtime, 0x276338u);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, 0x18u);
    call(rdram, ctx, runtime, 0x276380u);
    g.st32(obj + g.ld32(0x33E6D4u) + 0xCu, reg(ctx, 2));
    const uint32_t made = g.ld32(obj + g.ld32(0x33E6D4u) + 0xCu);
    setReg(ctx, 4, made);
    if (made == 0)
        return done(0);
    setReg64(ctx, 5, res);
    call(rdram, ctx, runtime, 0x275570u);
    done(reg64(ctx, 2) == 0 ? 0 : stream);
}
