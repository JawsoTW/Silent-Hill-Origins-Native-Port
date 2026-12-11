// 0x1ED958 SetBlendTime(set, time in f12): for each of set's entries (+4 count, +8 array, 8 bytes each, the item at
// +4): when the item's +0 (a target) is set, stores time at target+4 and item+0x12C and calls 0x1E8098(key a, key b,
// target) with the keys taken from the table at +8 of item+4 by the indexes item+8 and item+0xC; then 0x1ED348(child,
// time) for item+0x14 and item+0x10 when set. 0x60-byte frame: return address at +0, s3..s0 at +0x10..+0x40, f20 at
// +0x50.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ED958, SetBlendTime, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t set64 = reg64(ctx, 4);
    const uint32_t set = static_cast<uint32_t>(set64);
    const float time = ctx->f[12];
    Frame f(ctx, 0x60);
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
    const float f20 = ctx->f[20];
    g.stf(f.at(0x50), f20);
    g.st64(f.at(0), reg64(ctx, 31));
    ctx->f[20] = time;
    setReg64(ctx, 19, set64);
    int32_t count = static_cast<int32_t>(g.ld32(set + 4u));
    uint32_t entry = g.ld32(set + 8u);
    setReg(ctx, 2, static_cast<uint32_t>(count));
    if (count > 0)
    {
        int32_t i = 0;
        do
        {
            setReg(ctx, 17, entry);
            setReg(ctx, 18, static_cast<uint32_t>(i));
            const uint32_t item = g.ld32(entry + 4u);
            setReg(ctx, 16, item);
            const uint32_t target = g.ld32(item);
            setReg(ctx, 6, target);
            if (target != 0)
            {
                const uint32_t keys = g.ld32(g.ld32(item + 4u) + 8u);
                const uint32_t pa = (g.ld32(item + 8u) << 2) + keys, pb = (g.ld32(item + 0xCu) << 2) + keys;
                setReg(ctx, 2, pa);
                setReg(ctx, 3, pb);
                setReg(ctx, 4, g.ld32(pa));
                setReg(ctx, 5, g.ld32(pb));
                g.stf(target + 4u, time);
                g.stf(item + 0x12Cu, time);
                setReg(ctx, 6, g.ld32(item));
                call(rdram, ctx, runtime, 0x1E8098u);
            }
            for (const uint32_t off : {0x14u, 0x10u})
            {
                const uint32_t child = g.ld32(item + off);
                setReg(ctx, 4, child);
                if (child != 0)
                {
                    ctx->f[12] = time;
                    call(rdram, ctx, runtime, 0x1ED348u);
                }
            }
            count = static_cast<int32_t>(g.ld32(set + 4u));
            setReg(ctx, 2, static_cast<uint32_t>(count));
            ++i;
            entry += 8u;
        } while (i < count);
        setReg(ctx, 2, 0); // slt's result
    }
    std::memcpy(&ctx->r[16], s, 64);
    ctx->f[20] = f20;
    retVoid(ctx);
}
