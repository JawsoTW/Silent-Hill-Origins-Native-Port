// 0x1DD620 ReadSlot33E664Counts(stream, unused, obj): reads the two counts of obj's slot (obj + word at 0x33E664: +0xC
// and +0x10, 4 bytes each with 0x249EF8) and returns 0 if either read fails. Otherwise picks obj's draw function
// (+0x48) as 0x1DC028 does (no +0x10 count: 0x1DC350 when +0xC > 0 else 0x1DC240; +0x10 count > 0: 0x1DC470 when it is
// 0x10000 or more else 0x1DCC80; a negative one changes nothing) and returns stream. 0x40-byte frame: return address
// at +0, s2..s0 at +0x10..+0x30.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DD620, ReadSlot33E664Counts, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4), obj64 = reg64(ctx, 6);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0x40);
    uint64_t s[6];
    std::memcpy(s, &ctx->r[16], 48);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), s[4]);
    g.st64(f.at(0x18), s[5]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg(ctx, 17, 0x340000u);
    setReg64(ctx, 16, obj64);
    setReg64(ctx, 18, stream);
    bool ok = true;
    for (const uint32_t field : {0xCu, 0x10u})
    {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, obj + g.ld32(0x33E664u) + field);
        setReg(ctx, 6, 4);
        call(rdram, ctx, runtime, 0x249EF8u);
        if (reg64(ctx, 2) == 0)
        {
            ok = false;
            break;
        }
    }
    if (!ok)
    {
        setReg(ctx, 5, g.ld32(0x33E664u));
        std::memcpy(&ctx->r[16], s, 48);
        setReg(ctx, 2, 0);
        return retVoid(ctx);
    }
    const uint32_t slot = obj + g.ld32(0x33E664u);
    const int32_t second = static_cast<int32_t>(g.ld32(slot + 0x10u));
    setReg(ctx, 3, static_cast<uint32_t>(second));
    if (second == 0 || second > 0)
    {
        uint32_t fn;
        if (second == 0)
            fn = static_cast<int32_t>(g.ld32(slot + 0xCu)) <= 0 ? 0x1DC240u : 0x1DC350u;
        else
            fn = (static_cast<uint32_t>(second) & 0xFFFF0000u) != 0 ? 0x1DC470u : 0x1DCC80u;
        g.st32(obj + 0x48u, fn);
    }
    std::memcpy(&ctx->r[16], s, 48);
    setReg64(ctx, 2, stream);
    retVoid(ctx);
}
