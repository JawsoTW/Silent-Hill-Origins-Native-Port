// 0x317E88 BufferedWrite728FE8 (fd, data, n, flush): a 0x80-byte write buffer at 0x728FE8 (count word 0x687060, write pointer 0x687064): with flush
// == 1 the buffered bytes are written out (0x3218E8(fd, buffer, count)), the buffer emptied and that result returned; else
// the n bytes of data are added one by one, writing the buffer out each time it holds 0x80 bytes (0 when that write
// returns 0); returns n
#include "decomp_d.h"

PS2X_DECOMP(0x317E88, BufferedWrite728FE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t fd = arg(ctx, 0), data = arg(ctx, 1);
    const uint64_t n = reg64(ctx, 6);
    const uint32_t buffer = 0x728FE8u, countAt = 0x687060u, writeAt = 0x687064u;
    if (reg64(ctx, 7) == 1)
    {
        jal(rdram, ctx, runtime, 0x3218E8u, {fd, buffer, g.ld32(countAt)});
        g.st32(countAt, 0);
        g.st32(writeAt, buffer);
        retVoid(ctx);
        return;
    }
    uint64_t i = 0;
    for (; i < n; ++i)
    {
        g.st8(g.ld32(writeAt), g.ld8(data + static_cast<uint32_t>(i)));
        const uint32_t count = g.ld32(countAt) + 1;
        const uint32_t next = g.ld32(writeAt) + 1;
        g.st32(countAt, count);
        g.st32(writeAt, next);
        if (static_cast<int32_t>(count) >= 0x80)
        {
            jal(rdram, ctx, runtime, 0x3218E8u, {fd, buffer, count});
            g.st32(writeAt, buffer);
            g.st32(countAt, 0);
            if (reg64(ctx, 2) == 0)
            {
                ret(ctx, 0);
                return;
            }
        }
    }
    setReg64(ctx, 2, i);
    retVoid(ctx);
}
