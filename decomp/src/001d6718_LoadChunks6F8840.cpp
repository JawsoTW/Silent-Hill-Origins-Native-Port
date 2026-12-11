// 0x1D6718 LoadChunks6F8840(obj, data): 0x13BF68(obj+0x40), 0x187F28(obj, data); then walks data's chunks of the kind
// in the word at 0x6F8840 (iterator on the stack: 0x1FC700(&it, data, kind) to start, 0x1FC320(&it, 1) for the next;
// 0x40-byte frame, return address at +0x10, s1 at +0x20, s0 at +0x30; it stops at a record whose size word is 0).
// For each record whose +4 is 0, obj+0x84 = 0x206D58(record+8, 0). At the end obj+0 = obj+0x80 + 0x10 and
// 0x188410(obj).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D6718, LoadChunks6F8840, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), data = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0x40);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg64(ctx, 16, data);
    setReg64(ctx, 17, obj64);
    call(rdram, ctx, runtime, 0x13BF68u, {obj + 0x40u});
    setReg64(ctx, 4, obj64);
    setReg64(ctx, 5, data);
    call(rdram, ctx, runtime, 0x187F28u);
    setReg64(ctx, 5, data);
    setReg(ctx, 2, 0x700000u);
    setReg(ctx, 4, f.at(0));
    setReg(ctx, 6, g.ld32(0x6F8840u));
    call(rdram, ctx, runtime, 0x1FC700u);
    uint32_t rec = g.ld32(f.at(0));
    setReg(ctx, 3, rec);
    if (g.ld32(rec) != 0)
    {
        do
        {
            setReg(ctx, 4, rec);
            setReg(ctx, 3, rec);
            if (g.ld32(rec + 4u) == 0)
            {
                call(rdram, ctx, runtime, 0x206D58u, {rec + 8u, 0u});
                g.st32(obj + 0x84u, reg(ctx, 2));
            }
            rec = g.ld32(f.at(0));
            const uint32_t size = g.ld32(rec);
            g.st32(f.at(0), rec + size);
            setReg(ctx, 2, size);
            setReg(ctx, 3, rec + size);
            call(rdram, ctx, runtime, 0x1FC320u, {f.at(0), 1u});
            rec = g.ld32(f.at(0));
            setReg(ctx, 2, rec);
            setReg(ctx, 3, g.ld32(rec));
        } while (g.ld32(rec) != 0);
    }
    const uint32_t base = g.ld32(obj + 0x80u) + 0x10u;
    g.st32(obj, base);
    setReg(ctx, 2, base);
    setReg64(ctx, 4, obj64);
    call(rdram, ctx, runtime, 0x188410u);
    std::memcpy(&ctx->r[16], s, 32);
    retVoid(ctx);
}
