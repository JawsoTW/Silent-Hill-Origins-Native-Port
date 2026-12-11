// 0x2A2E98 StreamWriteRaw (s, buf, n): writes n bytes straight to the stream's file: with flag 0x1000 the position (+0x40) becomes -1,
// else when the buffer is not at its start (+8 != +0x10) it seeks back by the difference with the vtable (+0x50) +0x7C
// call (-1 is returned on failure) and notes the new position; writes with vtable +0x74, adds the bytes to the checksum
// (+0x48, 0x29D228) when one is kept, resets the buffer pointers to +0x1C (end +0x1C or +0x20); returns 0 when all was
// written, else -1 (0 for n = 0)
#include "decomp_d.h"

PS2X_DECOMP(0x2A2E98, StreamWriteRaw, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t s64 = reg64(ctx, 4), buf64 = reg64(ctx, 5), n64 = reg64(ctx, 6);
    const uint32_t s = static_cast<uint32_t>(s64);
    if (n64 == 0)
    {
        ret(ctx, 0);
        return;
    }
    if ((g.ld32(s) & 0x1000) != 0)
        g.st64(s + 0x40, 0xFFFFFFFFFFFFFFFFull);
    else
    {
        const uint32_t start = g.ld32(s + 8), cur = g.ld32(s + 0x10);
        setReg(ctx, 5, cur - start);
        if (start != cur)
        {
            setReg64(ctx, 4, s64);
            setReg(ctx, 6, 1);
            jal(rdram, ctx, runtime, g.ld32(g.ld32(s + 0x50) + 0x7C));
            const uint64_t pos = reg64(ctx, 2);
            if (pos == 0xFFFFFFFFFFFFFFFFull)
            {
                ret(ctx, -1);
                return;
            }
            g.st64(s + 0x40, pos);
        }
    }
    setReg64(ctx, 6, n64 & 0xFFFFFFFFull);
    setReg64(ctx, 4, s64);
    setReg64(ctx, 5, buf64);
    jal(rdram, ctx, runtime, g.ld32(g.ld32(s + 0x50) + 0x74));
    const uint64_t wrote = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(reg64(ctx, 2))));
    const uint32_t sum = g.ld16(s + 0x48);
    setReg(ctx, 4, sum);
    if (sum != 0)
    {
        setReg(ctx, 4, sum - 1);
        setReg64(ctx, 5, buf64);
        setReg64(ctx, 6, n64);
        jal(rdram, ctx, runtime, 0x29D228u);
        g.st16(s + 0x48, static_cast<uint16_t>(static_cast<uint32_t>(reg64(ctx, 2)) + 1));
    }
    const uint32_t base = g.ld32(s + 0x1C);
    const uint32_t flags = g.ld32(s);
    setReg(ctx, 4, base);
    g.st32(s + 0xC, base);
    g.st32(s + 4, base);
    g.st32(s + 8, base);
    g.st32(s + 0x14, base);
    g.st32(s + 0x10, base);
    if ((flags & 0x202) == 0)
        setReg(ctx, 4, g.ld32(s + 0x20));
    g.st32(s + 0x18, arg(ctx, 0));
    ret(ctx, wrote == n64 ? 0 : -1);
}
