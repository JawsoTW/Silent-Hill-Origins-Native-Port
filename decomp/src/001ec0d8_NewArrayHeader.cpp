// 0x1EC0D8 NewArrayHeader(count): bytes = count*4 + 12; the allocator returned by 0x24CB50(count) is asked for them
// through its first function, fn(bytes, 0). If that gives memory m: 0x3124F4(m, 0, bytes) (clears it), m+4 = count,
// m+8 = m+12 (the data). Returns m (or 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EC0D8, NewArrayHeader, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t count = arg(ctx, 0);
    const uint32_t bytes = (count << 2) + 0xCu;
    setReg(ctx, 2, count << 2);
    call(rdram, ctx, runtime, 0x24CB50u);
    const uint32_t fn = g.ld32(reg(ctx, 2));
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {bytes, 0u});
    const uint64_t m64 = reg64(ctx, 2);
    const uint32_t m = static_cast<uint32_t>(m64);
    setReg(ctx, 6, bytes);
    if (m64 != 0)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {m, 0u, bytes});
        g.st32(m + 4u, count);
        g.st32(m + 8u, m + 0xCu);
    }
    setReg64(ctx, 2, m64);
    retVoid(ctx);
}
