// 0x1F37D0 DtorFontSet6A27C8(obj, flags): destructor: +0x30 = 0x6A27C8 (its table); frees (0x202350) and clears the
// blocks at +0, +4, +8 when set; for each of the +0x14 entries in the array at +0x10 frees and clears the block its
// first word points at; frees and clears the array itself; then frees obj (0x2022E0) when flags bit 0 is set.
// 0x50-byte frame: return address at +0, s3..s0 at +0x10..+0x40.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F37D0, DtorFontSet6A27C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0x50);
    uint64_t s[8];
    std::memcpy(s, &ctx->r[16], 64);
    g.st64(f.at(0x40), s[0]);
    g.st64(f.at(0x48), s[1]);
    g.st64(f.at(0x30), s[2]);
    g.st64(f.at(0x38), s[3]);
    g.st64(f.at(0x20), s[4]);
    g.st64(f.at(0x28), s[5]);
    g.st64(f.at(0x10), s[6]);
    g.st64(f.at(0x18), s[7]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 16, obj64);
    setReg64(ctx, 17, flags);
    g.st32(obj + 0x30u, 0x6A27C8u);
    setReg(ctx, 2, 0x6A27C8u);
    for (const uint32_t off : {0u, 4u, 8u})
    {
        const uint32_t block = g.ld32(obj + off);
        setReg(ctx, 4, block);
        if (off == 8u)
            setReg64(ctx, 19, flags & 1u);
        if (block != 0)
        {
            call(rdram, ctx, runtime, 0x202350u);
            g.st32(obj + off, 0);
        }
    }
    int32_t count = static_cast<int32_t>(g.ld32(obj + 0x14u));
    setReg(ctx, 2, static_cast<uint32_t>(count));
    setReg(ctx, 17, 0);
    if (count > 0)
    {
        int32_t i = 0;
        do
        {
            setReg(ctx, 18, static_cast<uint32_t>(i) * 4u);
            const uint32_t slot = static_cast<uint32_t>(i) * 4u + g.ld32(obj + 0x10u);
            uint32_t entry = g.ld32(slot);
            setReg(ctx, 2, slot);
            setReg(ctx, 3, entry);
            const uint32_t block = g.ld32(entry);
            setReg(ctx, 4, block);
            if (block != 0)
            {
                call(rdram, ctx, runtime, 0x202350u);
                const uint32_t slot2 = static_cast<uint32_t>(i) * 4u + g.ld32(obj + 0x10u);
                entry = g.ld32(slot2);
                setReg(ctx, 3, entry);
                g.st32(entry, 0);
            }
            count = static_cast<int32_t>(g.ld32(obj + 0x14u));
            ++i;
            setReg(ctx, 17, static_cast<uint32_t>(i));
        } while (i < count);
        setReg(ctx, 2, 0);
    }
    const uint32_t array = g.ld32(obj + 0x10u);
    setReg(ctx, 4, array);
    if (array != 0)
    {
        call(rdram, ctx, runtime, 0x202350u);
        g.st32(obj + 0x10u, 0);
    }
    if ((flags & 1u) != 0)
    {
        setReg64(ctx, 4, obj64);
        call(rdram, ctx, runtime, 0x2022E0u);
    }
    std::memcpy(&ctx->r[16], s, 64);
    retVoid(ctx);
}
