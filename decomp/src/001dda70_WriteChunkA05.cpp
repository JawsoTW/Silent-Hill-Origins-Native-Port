// 0x1DDA70 WriteChunkA05(obj, stream): writes obj as chunk 0xA05: header 0x249BD0(stream, 0xA05, 0x276310(obj+0xC
// word) + 0x10, 0x37002 (version), 0x65), then the word at obj+8 (0x249E08(stream, &word, 4), the word on the stack:
// 0x40-byte frame, return address at +0x10, s1 at +0x20, s0 at +0x30), then 0x276238(obj+0xC word, stream). Returns
// obj (whole register) if all worked, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DDA70, WriteChunkA05, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), stream = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0x40);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x276310u, {g.ld32(obj + 0xCu)});
    const uint32_t size = reg(ctx, 2) + 0x10u;
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, 0xA05u);
    setReg(ctx, 6, size);
    setReg(ctx, 7, 0x37002u);
    setReg(ctx, 8, 0x65u);
    call(rdram, ctx, runtime, 0x249BD0u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t word = g.ld32(obj + 8u);
    g.st32(f.at(0), word);
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, f.at(0));
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249E08u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 4, g.ld32(obj + 0xCu));
    setReg64(ctx, 5, stream);
    call(rdram, ctx, runtime, 0x276238u);
    if (reg64(ctx, 2) != 0)
        setReg64(ctx, 2, obj64);
    else
        setReg(ctx, 2, 0);
    retVoid(ctx);
}
