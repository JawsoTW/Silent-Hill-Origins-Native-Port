// 0x309770 InitSoundVoice(obj, value, p, q, r): fills a voice: +0 = id, +4 = 0xFFFF, +0x4C = the counter p (+1),
// +0x50/+0x54 and +0x58/+0x5C from two 6-byte items, the float +0x6C = 1.0, the rest 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x309770, InitSoundVoice, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1), p = arg(ctx, 2), q = arg(ctx, 3), r = arg(ctx, 4);
    g.st32(obj, value);
    g.st16(obj + 4, 0xFFFFu);
    const uint32_t t1 = g.ld16(r + 4);
    const uint32_t t2 = g.ld32(p) + 1;
    g.st32(obj + 0x4C, p);
    g.st32(p, t2);
    g.st16(obj + 0x54, static_cast<uint16_t>(t1));
    const uint32_t t3 = g.ld32(r);
    g.st32(obj + 0x50, t3);
    const uint32_t t4 = g.ld16(q + 4);
    g.st16(obj + 0x5C, static_cast<uint16_t>(t4));
    const uint32_t t5 = g.ld32(q);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x58, t5);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x1C, 0);
    g.st32(obj + 0x20, 0);
    g.st32(obj + 0x24, 0);
    g.st32(obj + 0x2C, 0);
    g.st32(obj + 0x30, 0);
    g.st32(obj + 0x34, 0);
    g.st32(obj + 0x3C, 0);
    g.st32(obj + 0x40, 0);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x70, 0);
    g.st32(obj + 0x74, 0);
    g.st32(obj + 0x78, 0);
    g.st32(obj + 0x60, 0);
    g.st32(obj + 0x64, 0);
    g.stf(obj + 0x6C, 1.0f);
    g.st32(obj + 0x68, 0);
    g.st32(obj + 0x7C, 0);
    g.st32(obj + 0x80, 0);
    g.st32(obj + 0x84, 0);
    g.st32(obj + 0x8C, 0);
    g.st32(obj + 0x90, 0);
    g.st32(obj + 0x94, 0);
    ctx->f[0] = 1.0f;
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
