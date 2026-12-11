// 0x1DAC68 ForEachChunk1FC700(obj, list): walks the records of an iterator on the stack (0x40-byte frame: return
// address at +0x10, s1 at +0x20, s0 at +0x30) opened by 0x1FC700(&it, list, word 0x701A68): while the record it
// points at has a non-zero size word, records of kind 1 (word at +4) are passed to 0x1FE580(obj+4 word, record) when
// obj+4 is set; then it moves on by the size and 0x1FC320(&it, 1).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DAC68, ForEachChunk1FC700, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x40);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint32_t it = f.at(0);
    setReg(ctx, 6, g.ld32(0x701A68u));
    setReg(ctx, 4, it);
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(it)) == 0)
    {
        ret(ctx, 0);
        return;
    }
    do
    {
        const uint32_t rec = g.ld32(it);
        setReg(ctx, 5, rec);
        if (g.ld32(rec + 4u) == 1u)
        {
            const uint32_t target = g.ld32(obj + 4u);
            setReg(ctx, 4, target);
            if (target != 0)
                call(rdram, ctx, runtime, 0x1FE580u);
        }
        const uint32_t cur = g.ld32(it);
        g.st32(it, cur + g.ld32(cur));
        call(rdram, ctx, runtime, 0x1FC320u, {it, 1u});
        setReg(ctx, 5, g.ld32(it));
    } while (g.ld32(g.ld32(it)) != 0);
    ret(ctx, g.ld32(it));
}
