// 0x17B168 AddEntry_17B168(obj, src): for a source {flag, value +4, float +8}, a new 0x1C-byte entry (func_2023C0
// (0x2023C0)(0x1C, 2)) {links +0/+4, kind +8 (0xC when the flag is 0, else 0xD), two empty strings +0xC/+0x10
// (DuplicateString (0x206D58)(0, 0)), value +0x14, (int)float +0x18} goes at the tail of the list at obj+0x14 {count,
// head +4, tail +8}; then SetGlobal338B30_192468 (0x192468)(0).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x17B168, AddEntry_17B168, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), src = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    if (reg64(ctx, 5) == 0)
        return retVoid(ctx);
    const uint32_t kind = g.ld32(src) == 0 ? 0xCu : 0xDu, value = g.ld32(src + 4);
    ctx->f[0] = g.ldf(src + 8);
    const int32_t whole = cvtws(ctx->f[0]);
    call(rdram, ctx, runtime, 0x2023C0u, {0x1C, 2});
    const uint32_t entry = reg(ctx, 2);
    g.st32(entry + 8, kind);
    g.st32(entry, 0);
    g.st32(entry + 4, 0);
    g.st32(entry + 0xC, call(rdram, ctx, runtime, 0x206D58u, {0, 0}));
    g.st32(entry + 0x10, call(rdram, ctx, runtime, 0x206D58u, {0, 0}));
    const uint32_t list = obj + 0x14;
    g.st32(entry + 0x14, value);
    g.st32(entry + 0x18, static_cast<uint32_t>(whole));
    const uint32_t tail = g.ld32(list + 8);
    g.st32(entry, 0);
    g.st32(entry + 4, tail);
    if (const uint32_t last = g.ld32(list + 8); last != 0)
        g.st32(last, entry);
    if (g.ld32(list + 4) == 0)
        g.st32(list + 4, entry);
    g.st32(list + 8, entry);
    g.st32(obj + 0x14, g.ld32(obj + 0x14) + 1);
    call(rdram, ctx, runtime, 0x192468u, {0});
    retVoid(ctx);
}
