// 0x1E3D10 WriteKeyList(list, stream): writes each of the list's keys (+4 count, +0x10 array of 0x10-byte keys) as
// {index of the key its first word points at (or -1 when 0), then the floats +4, +0xC, +8}: the index with 0x249E08,
// the floats with 0x249D70 (4 bytes each, from a record on the stack: 0x90-byte frame, return address at +0x10,
// s6..s0 at +0x20..+0x80). Returns 1, or 0 as soon as a write fails.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E3D10, WriteKeyList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint64_t stream = reg64(ctx, 5);
    Frame f(ctx, 0x90);
    uint64_t s[14];
    std::memcpy(s, &ctx->r[16], 112);
    for (int i = 0; i < 7; ++i)
    {
        g.st64(f.at(0x80u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x88u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x10), reg64(ctx, 31));
    const int32_t count = static_cast<int32_t>(g.ld32(list + 4u));
    const uint32_t keys = g.ld32(list + 0x10u);
    setReg64(ctx, 17, stream);
    setReg(ctx, 19, static_cast<uint32_t>(count));
    setReg(ctx, 20, keys);
    setReg(ctx, 21, 1);
    uint64_t ok = 1;
    if (count > 0)
    {
        setReg64(ctx, 22, ~0ull);
        uint32_t key = keys;
        for (int32_t i = 0; i < count; ++i, key += 0x10u)
        {
            setReg(ctx, 16, key);
            setReg(ctx, 18, static_cast<uint32_t>(i));
            const uint32_t to = g.ld32(key);
            g.st32(f.at(0), to != 0 ? static_cast<uint32_t>(static_cast<int32_t>(to - keys) >> 4) : 0xFFFFFFFFu);
            g.st32(f.at(4), g.ld32(key + 4u));
            g.st32(f.at(0xC), g.ld32(key + 0xCu));
            g.st32(f.at(8), g.ld32(key + 8u));
            std::memcpy(&ctx->f[1], &rdram[ps2xRamOff9711(key + 0xCu)], 4);
            std::memcpy(&ctx->f[0], &rdram[ps2xRamOff9711(key + 8u)], 4);
            setReg(ctx, 2, to - keys);
            bool good = true;
            setReg64(ctx, 4, stream);
            setReg(ctx, 5, f.at(0));
            setReg(ctx, 6, 4);
            call(rdram, ctx, runtime, 0x249E08u);
            for (const uint32_t at : {4u, 0xCu, 8u})
            {
                if (reg64(ctx, 2) == 0)
                {
                    good = false;
                    break;
                }
                setReg64(ctx, 4, stream);
                setReg(ctx, 5, f.at(at));
                setReg(ctx, 6, 4);
                call(rdram, ctx, runtime, 0x249D70u);
            }
            if (good && reg64(ctx, 2) == 0)
                good = false;
            if (!good)
            {
                setReg64(ctx, 4, stream);
                ok = 0;
                break;
            }
        }
    }
    std::memcpy(&ctx->r[16], s, 112);
    setReg64(ctx, 31, g.ldu64(f.at(0x10))); // ra comes back from the frame (a callee may have written over it)
    setReg64(ctx, 2, ok);
    retVoid(ctx);
}
