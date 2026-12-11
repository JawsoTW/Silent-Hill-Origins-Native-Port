// 0x1DFBB8 WriteSlot33E6D0Flag(stream, unused, obj): obj's slot word (obj + word at 0x33E6D0) = 0; when obj+0x30 is set
// it goes through obj's list (+0x20 items, +0x24 count) calling 0x1E0468(item) until one gives a result >= 0, and if
// one did, sets the slot word to 1. Then writes the slot word (4 bytes, copied to the stack: 0x70-byte frame, return
// address at +0x10, s4..s0 at +0x20..+0x60) with 0x249E08(stream, &word, 4). Returns stream, or 0 when that failed.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DFBB8, WriteSlot33E6D0Flag, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4), obj64 = reg64(ctx, 6);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0x70);
    uint64_t s[10];
    std::memcpy(s, &ctx->r[16], 80);
    g.st64(f.at(0x60), s[0]);
    g.st64(f.at(0x68), s[1]);
    g.st64(f.at(0x50), s[2]);
    g.st64(f.at(0x58), s[3]);
    g.st64(f.at(0x40), s[4]);
    g.st64(f.at(0x48), s[5]);
    g.st64(f.at(0x30), s[6]);
    g.st64(f.at(0x38), s[7]);
    g.st64(f.at(0x20), s[8]);
    g.st64(f.at(0x28), s[9]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg64(ctx, 17, obj64);
    setReg64(ctx, 19, stream);
    setReg(ctx, 20, 0x340000u);
    g.st32(obj + g.ld32(0x33E6D0u), 0);
    if (g.ld32(obj + 0x30u) != 0)
    {
        const int32_t count = static_cast<int32_t>(g.ld32(obj + 0x24u));
        setReg(ctx, 18, static_cast<uint32_t>(count));
        int32_t i = 0;
        for (;;)
        {
            setReg(ctx, 16, static_cast<uint32_t>(i));
            if (i >= count)
                break;
            const uint32_t items = g.ld32(obj + 0x20u);
            setReg(ctx, 3, items);
            setReg(ctx, 2, static_cast<uint32_t>(i) * 4u + items);
            call(rdram, ctx, runtime, 0x1E0468u, {g.ld32(items + static_cast<uint32_t>(i) * 4u)});
            if (static_cast<int32_t>(reg(ctx, 2)) >= 0)
                break;
            ++i;
        }
        if (i != count)
        {
            g.st32(obj + g.ld32(0x33E6D0u), 1);
            setReg(ctx, 3, 1);
        }
    }
    const uint32_t slot = obj + g.ld32(0x33E6D0u);
    setReg(ctx, 3, slot);
    g.st32(f.at(0), g.ld32(slot));
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, f.at(0));
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249E08u);
    const uint64_t result = reg64(ctx, 2) == 0 ? 0 : stream;
    std::memcpy(&ctx->r[16], s, 80);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
