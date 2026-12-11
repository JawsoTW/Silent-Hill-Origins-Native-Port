// 0x19FBF8 UpdateParts_19FBF8(obj, other): for each part i of the current set's entry (entry = the word obj+0x804's
// table +8 + 0x98 * obj+0x80C; count +0x68, parts of 0x28 bytes at +0x80) whose state byte obj+0x850+i is still 0:
// takes the limit obj+0x828 for parts with flag 2 (+0x24) else obj+0x81C and, unless the limit is below the part's
// value +0x14, sets the state byte to 2 / 1 and then either (flag 1 clear) CallOnMain3_10F1F0 (0x10F1F0)(other+0x310,
// FindEntry38ByName (0x10F398)(other+0x310), GetPart40 (0x13C330)(other)) or (flag 1 set) calls other's handler
// (vtable other+0x48: +0x10C at other+0x44 + the half +0x108) with the part and its point +0x18 / +0x1C / +0x20 in
// f12-f14. The entry and its count are reloaded after every part. v0 = the last entry address.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float compares follow host IEEE rules (NaN, Inf, denormals), as PS2Recomp's c.cond.s does; the
// real EE FPU has no NaN/Inf/denormals, so odd inputs can compare differently (see RECOMP_QUIRKS.md).

PS2X_DECOMP(0x19FBF8, UpdateParts_19FBF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), other = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    // EE mult: the low 32 bits of the product (sign-extended) in lo and the result register, the high ones in hi
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    uint32_t index = g.ld32(obj + 0x80C);
    uint32_t sets = g.ld32(obj + 0x804);
    uint32_t table = g.ld32(sets + 8);
    uint32_t entry = mult(index, 0x98) + table;
    int32_t count = static_cast<int32_t>(g.ld32(entry + 0x68));
    if (count <= 0)
    {
        setReg(ctx, 3, table);
        return ret(ctx, entry);
    }
    uint32_t state = obj + 0x850;
    int32_t i = 0;
    do
    {
        if (g.ld8(state) == 0)
        {
            const uint32_t at = mult(index, 0x98) + g.ld32(sets + 8);
            const uint32_t part = g.ld32(at + 0x80) + static_cast<uint32_t>(i) * 0x28;
            const bool flag2 = (g.ld32(part + 0x24) & 2) != 0;
            ctx->f[1] = g.ldf(obj + (flag2 ? 0x828 : 0x81C));
            ctx->f[0] = g.ldf(part + 0x14);
            if (!lt_s(ctx->f[1], ctx->f[0]))
            {
                g.st8(state, flag2 ? 2 : 1);
                setReg(ctx, 5, part);
                setReg(ctx, 6, index);
                if ((g.ld32(part + 0x24) & 1) == 0)
                {
                    const uint32_t found = call(rdram, ctx, runtime, 0x10F398u, {other + 0x310});
                    const uint32_t piece = call(rdram, ctx, runtime, 0x13C330u, {other});
                    call(rdram, ctx, runtime, 0x10F1F0u, {other + 0x310, found, piece});
                }
                else
                {
                    const uint32_t vtable = g.ld32(other + 0x48);
                    ctx->f[12] = g.ldf(part + 0x18);
                    ctx->f[13] = g.ldf(part + 0x1C);
                    ctx->f[14] = g.ldf(part + 0x20);
                    const uint32_t fn = g.ld32(vtable + 0x10C);
                    setReg(ctx, 3, fn);
                    const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + 0x108));
                    call(rdram, ctx, runtime, fn, {other + 0x44 + static_cast<uint32_t>(static_cast<int32_t>(adjust))});
                }
            }
        }
        index = g.ld32(obj + 0x80C);
        ++i;
        sets = g.ld32(obj + 0x804);
        table = g.ld32(sets + 8);
        entry = mult(index, 0x98) + table;
        count = static_cast<int32_t>(g.ld32(entry + 0x68));
        ++state;
    } while (i < count);
    setReg(ctx, 3, 0);
    ret(ctx, entry);
}
