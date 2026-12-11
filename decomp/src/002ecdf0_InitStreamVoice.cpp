// 0x2ECDF0 InitStreamVoice(object, a1, desc): object +0x34 = a1, +0x3C = 0 and +0x54 = desc +0, then 0x2EAF70 (the
// arguments as they came). When it returns 0 so does this. Otherwise with the record at object +0x30:
//   +0x38 / +0xA0 / +0x44 / +0x50 = 0, the half +0x58 = 0, +0x40 = desc +0 & 0x38, +0x7C = gp-0x7D04, +0x94 / +0x88 =
//   0.5, +0x98 / +0x84 / +0x80 / +0x8C / +0x90 / +0x48 / +0x4C = 1.0, +0x9C = gp-0x7D00;
//   12 bytes on the frame cleared (0x3124F4(frame, 0, 12)) and copied to +0x64 and +0x70;
//   the record: +0 = 3, +0xC = 0x5622, +0x10 = 0x40004000, +4 / +8 / +0x14 / +0x18 / +0x1C = 0.
// Returns object. 0x50-byte frame: the 12 bytes +0, ra +0x10, s2..s0 +0x20..+0x40. Reached only through a pointer;
// its funcs2 entry 0x2ECDE0 starts with four dead instructions of the function before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2ECDF0, InitStreamVoice, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4);
    const uint32_t a1 = reg(ctx, 5), desc = reg(ctx, 6), gp = reg(ctx, 28);
    Frame f(ctx, 0x50);
    const uint32_t sp = f.at(0);
    uint64_t saved[6]; // s0-s2
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    g.st64(sp + 0x20u, saved[4]);
    g.st64(sp + 0x28u, saved[5]);
    g.st64(sp + 0x30u, saved[2]);
    g.st64(sp + 0x38u, saved[3]);
    g.st64(sp + 0x40u, saved[0]);
    g.st64(sp + 0x48u, saved[1]);
    g.st64(sp + 0x10u, reg64(ctx, 31));
    const uint32_t o = static_cast<uint32_t>(object), v = o + 0x30u;
    setReg64(ctx, 18, object);
    setReg(ctx, 17, v);
    g.st32(v + 4u, a1);
    const uint32_t kind = g.ld32(desc);
    g.st32(v + 0xCu, 0);
    g.st32(v + 0x24u, kind);
    call(rdram, ctx, runtime, 0x2EAF70u);
    const auto finish = [&](uint64_t result) {
        setReg64(ctx, 2, result);
        saved[0] = g.ld64(sp + 0x40u);
        saved[1] = g.ld64(sp + 0x48u);
        saved[2] = g.ld64(sp + 0x30u);
        saved[3] = g.ld64(sp + 0x38u);
        saved[4] = g.ld64(sp + 0x20u);
        saved[5] = g.ld64(sp + 0x28u);
        std::memcpy(&ctx->r[16], saved, sizeof saved);
        setReg64(ctx, 31, g.ld64(sp + 0x10u));
        retVoid(ctx);
    };
    if (reg(ctx, 2) == 0)
    {
        setReg64(ctx, 4, reg64(ctx, 29));
        return finish(0);
    }
    const uint32_t flags = g.ld32(v + 0x24u);
    const uint32_t record = g.ld32(o + 0x30u);
    setReg(ctx, 16, record);
    const uint32_t one = 0x3F800000u, half = 0x3F000000u;
    g.st32(v + 8u, 0);
    g.st32(v + 0x70u, 0);
    g.st32(v + 0x14u, 0);
    g.st32(v + 0x20u, 0);
    g.st16(v + 0x28u, 0);
    g.st32(v + 0x10u, flags & 0x38u);
    g.st32(v + 0x4Cu, g.ld32(gp - 0x7D04u));
    g.st32(v + 0x64u, half);
    g.st32(v + 0x68u, one);
    g.st32(v + 0x6Cu, g.ld32(gp - 0x7D00u));
    g.st32(v + 0x54u, one);
    g.st32(v + 0x50u, one);
    g.st32(v + 0x58u, half);
    g.st32(v + 0x5Cu, one);
    g.st32(v + 0x60u, one);
    g.st32(v + 0x18u, one);
    g.st32(v + 0x1Cu, one);
    setReg64(ctx, 4, reg64(ctx, 29));
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 12);
    call(rdram, ctx, runtime, 0x3124F4u);
    for (uint32_t to : {o + 0x64u, o + 0x70u})
    {
        for (uint32_t i = 0; i < 8u; ++i)
            g.st8(to + i, g.ld8(sp + i));
        g.st32(to + 8u, g.ld32(sp + 8u));
    }
    g.st32(record, 3);
    g.st32(record + 0xCu, 0x5622u);
    g.st32(record + 0x10u, 0x40004000u);
    g.st32(record + 0x1Cu, 0);
    g.st32(record + 4u, 0);
    g.st32(record + 8u, 0);
    g.st32(record + 0x14u, 0);
    g.st32(record + 0x18u, 0);
    finish(object);
}
