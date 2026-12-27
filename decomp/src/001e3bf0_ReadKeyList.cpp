// 0x1E3BF0 ReadKeyList(stream, list): reads the list's keys back (+4 count, +0x10 array of 0x10-byte keys): for each
// an index (0x249EF8, 4 bytes) and three floats (0x249EA8, 4 bytes each, into +4, +0xC, +8) through a record on the
// stack (0xA0-byte frame, return address at +0x10, s7..s0 at +0x20..+0x90); the key's first word becomes the address
// of key `index` (0 for -1). Returns list, or 0 as soon as a read fails.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E3BF0, ReadKeyList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4), list64 = reg64(ctx, 5);
    const uint32_t list = static_cast<uint32_t>(list64);
    Frame f(ctx, 0xA0);
    uint64_t s[16];
    std::memcpy(s, &ctx->r[16], 128);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x90u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x98u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg64(ctx, 17, stream);
    setReg64(ctx, 20, list64);
    setReg(ctx, 21, 1);
    setReg64(ctx, 23, ~0ull);
    const uint32_t keys = g.ld32(list + 0x10u);
    const int32_t count = static_cast<int32_t>(g.ld32(list + 4u));
    setReg(ctx, 18, keys);
    setReg(ctx, 22, static_cast<uint32_t>(count));
    uint32_t key = keys;
    uint64_t result = list64;
    for (int32_t i = 0;; ++i, key += 0x10u)
    {
        setReg(ctx, 16, key);
        setReg(ctx, 19, static_cast<uint32_t>(i));
        if (i >= count)
            break;
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, f.at(0));
        setReg(ctx, 6, 4);
        call(rdram, ctx, runtime, 0x249EF8u);
        bool good = reg64(ctx, 2) != 0;
        for (const uint32_t at : {4u, 0xCu, 8u})
        {
            if (!good)
                break;
            setReg64(ctx, 4, stream);
            setReg(ctx, 5, f.at(at));
            setReg(ctx, 6, 4);
            call(rdram, ctx, runtime, 0x249EA8u);
            good = reg64(ctx, 2) != 0;
        }
        if (!good)
        {
            setReg64(ctx, 4, stream);
            result = 0;
            break;
        }
        const uint32_t index = g.ld32(f.at(0));
        g.st32(key, index == 0xFFFFFFFFu ? 0u : keys + (index << 4));
        std::memcpy(&ctx->f[0], &rdram[ps2xRamOff9711(f.at(4))], 4);
        g.st32(key + 4u, g.ld32(f.at(4)));
        std::memcpy(&ctx->f[1], &rdram[ps2xRamOff9711(f.at(0xC))], 4);
        g.st32(key + 0xCu, g.ld32(f.at(0xC)));
        std::memcpy(&ctx->f[0], &rdram[ps2xRamOff9711(f.at(8))], 4);
        g.st32(key + 8u, g.ld32(f.at(8)));
        setReg(ctx, 2, index << 4);
    }
    if (result != 0)
    {
        setReg(ctx, 2, 0);
        setReg64(ctx, 4, stream);
    }
    std::memcpy(&ctx->r[16], s, 128);
    setReg64(ctx, 31, g.ldu64(f.at(0x10))); // ra comes back from the frame (a callee may have written over it)
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
