// 0x1DC110 CopyPluginData_1DC110(dst, src): copies the plugin data at offset [0x33E664] of src to dst (words +0,
// +4, +8, +0xC, +0x10, +0x18, +0x1C, +0x2C; the offset is read again for each), clears +0x20, and picks dst's
// handler +0x48 (on dst itself, not its plugin data) from the copied fields: with no +0x10, 0x1DC350 when +0xC is
// above 0 else 0x1DC240; with +0x10 above 0, 0x1DC470 when it has bits above 0xFFFF else 0x1DCC80; with +0x10 at or
// below 0 the handler is left alone. Returns dst.
// (A handler of 0 would become 0x2544B8; none of the four is 0.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DC110, CopyPluginData_1DC110, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t dstReg = reg64(ctx, 4);
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    setReg(ctx, 6, 0x340000u);
    setReg64(ctx, 7, dstReg);
    static const uint32_t fields[] = {0x0u, 0x4u, 0x8u, 0xCu, 0x10u, 0x18u, 0x1Cu, 0x2Cu};
    for (const uint32_t at : fields)
    {
        const uint32_t offset = g.ld32(0x33E664u);
        g.st32(dst + offset + at, g.ld32(src + offset + at));
    }
    // the registers of the last copy
    {
        const uint32_t offset = g.ld32(0x33E664u); // (the same read the last copy made)
        setReg(ctx, 5, src + offset);
        setReg(ctx, 3, g.ld32(src + offset + 0x2Cu));
        setReg(ctx, 4, dst + offset);
    }
    g.st32(dst + g.ld32(0x33E664u) + 0x20u, 0u);
    const uint32_t data = dst + g.ld32(0x33E664u);
    const uint32_t kind = g.ld32(data + 0x10u);
    setReg(ctx, 3, kind);
    uint32_t handler;
    if (kind == 0)
    {
        const uint32_t count = g.ld32(data + 0xCu);
        handler = static_cast<int32_t>(count) <= 0 ? 0x1DC240u : 0x1DC350u;
    }
    else if (static_cast<int32_t>(kind) <= 0)
    {
        setReg64(ctx, 2, dstReg);
        retVoid(ctx);
        return;
    }
    else
        handler = (kind & 0xFFFF0000u) != 0 ? 0x1DC470u : 0x1DCC80u;
    g.st32(dst + 0x48u, handler);
    if (handler == 0)
        g.st32(dst + 0x48u, 0x2544B8u);
    setReg64(ctx, 2, dstReg);
    retVoid(ctx);
}
