// 0x1E28B0 WriteChunkData(chunk, stream): for chunks of kind 0x1101 / 0x1102 (word at the record chunk+0 points to)
// the data {size +0x10, bytes +4} of the object at chunk+0x14: when the size is not 0 it is written as a 4-byte
// value (0x249E08(stream, &size, 4), size on the stack: 0x40-byte frame, return address at +0x10, s1 at +0x20, s0 at
// +0x30), then the bytes (0x24D6A8(stream, bytes, size)), and 1 is returned. Else (or for no chunk) returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E28B0, WriteChunkData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t chunk = arg(ctx, 0);
    const uint64_t stream = reg64(ctx, 5);
    Frame f(ctx, 0x40);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(f.at(0), 0);
    const uint32_t head = g.ld32(chunk);
    uint32_t bytes = 0;
    for (const uint32_t kind : {0x1101u, 0x1102u})
    {
        if (g.ld32(head) == kind)
        {
            const uint32_t data = g.ld32(chunk + 0x14u);
            g.st32(f.at(0), g.ld32(data + 0x10u));
            bytes = g.ld32(data + 4u);
        }
    }
    if (g.ld32(f.at(0)) == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, f.at(0));
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249E08u);
    setReg(ctx, 6, g.ld32(f.at(0)));
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, bytes);
    call(rdram, ctx, runtime, 0x24D6A8u);
    ret(ctx, 1);
}
