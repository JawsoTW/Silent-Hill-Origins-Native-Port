// 0x2F2458 LookupBlockData (i, offset, err): b = LookupBlock (0x2F22A8(i, offset, err)); 0 when that set *err; when block b is not the one held
// (channel i's +0x800 of the 0x71B748 table) it is flushed (0x2F23C8(i)) and read (0x2F67B0(i, +0x400 buffer, b, 1)), 0
// with *err = 0x8101006F when either fails; returns word (offset % 256) of the buffer with *err = 0
#include "decomp_d.h"

PS2X_DECOMP(0x2F2458, LookupBlockData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t i = arg(ctx, 0), offset = arg(ctx, 1), err = arg(ctx, 2);
    const int32_t rounded = static_cast<int32_t>(offset) > -1 ? static_cast<int32_t>(offset) : static_cast<int32_t>(offset + 0xFF);
    const int32_t word = static_cast<int32_t>(offset - (static_cast<uint32_t>(rounded >> 8) << 8));
    setReg64(ctx, 7, reg64(ctx, 5)); // a3 = offset too, as the game leaves it
    jal(rdram, ctx, runtime, 0x2F22A8u);
    const uint64_t b = reg64(ctx, 2);
    if (g.ld32(err) != 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t chan = i * 0x898u, table = 0x71B748u;
    const uint32_t heldAt = chan + table + 0x800;
    if (sext(g.ld32(heldAt)) != b)
    {
        jal(rdram, ctx, runtime, 0x2F23C8u, {i});
        bool ok = reg64(ctx, 2) != 0;
        if (ok)
        {
            setReg(ctx, 4, i);
            setReg(ctx, 5, chan + table + 0x400);
            setReg64(ctx, 6, b);
            setReg(ctx, 7, 1);
            jal(rdram, ctx, runtime, 0x2F67B0u);
            ok = reg64(ctx, 2) != 0;
        }
        if (!ok)
        {
            g.st32(err, 0x8101006Fu);
            ret(ctx, 0);
            return;
        }
        g.st32(heldAt, static_cast<uint32_t>(b));
    }
    const uint32_t v = g.ld32(table + (static_cast<uint32_t>(word) << 2) + chan + 0x400);
    g.st32(err, 0);
    ret(ctx, v);
}
