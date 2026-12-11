// 0x197BA0 ReadQuotedFloat_197BA0(obj, key, out): finds key in the text at obj+0xC as a whole word (strstr 0x317470;
// a match followed by a letter, digit or '_' in the ctype table 0x6B11D1 is skipped), then reads the number between
// the next two '"' (strchr 0x3126DC, Call316FB8WithZero 0x314F58, SoftDoubleRepack_1F7E60 0x1F7E60) into *out as a
// float. Returns 1, or 0 when there is no key, no match or no closing quote.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x197BA0, ReadQuotedFloat_197BA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), key = arg(ctx, 1), out = arg(ctx, 2);
    const Frame frame(ctx, 0x60);
    if (key == 0)
        return ret(ctx, 0u);
    uint32_t match = call(rdram, ctx, runtime, 0x317470u, {obj + 0xC});
    for (;;)
    {
        if (match == 0)
            return ret(ctx, 0u);
        const uint32_t after = match + call(rdram, ctx, runtime, 0x312AE0u, {key});
        setReg(ctx, 4, after);
        if (after == 0)
            break;
        const int32_t c = static_cast<int8_t>(g.ld8(after));
        setReg(ctx, 5, static_cast<uint32_t>(c));
        if ((g.ld8(static_cast<uint32_t>(c) + 0x6B11D1u) & 7) == 0 && c != '_')
            break;
        match = call(rdram, ctx, runtime, 0x317470u, {after, key});
    }
    if (match == 0)
        return ret(ctx, 0u);
    const uint32_t start = call(rdram, ctx, runtime, 0x3126DCu, {match, '"'}) + 1;
    if (start == 0)
        return ret(ctx, 0u);
    const uint32_t end = call(rdram, ctx, runtime, 0x3126DCu, {start, '"'});
    if (end == 0)
        return ret(ctx, 0u);
    g.st8(end, 0);
    call(rdram, ctx, runtime, 0x314F58u, {start});
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1F7E60u);
    g.stf(out, ctx->f[0]);
    g.st8(end, '"');
    ret(ctx, 1u);
}
