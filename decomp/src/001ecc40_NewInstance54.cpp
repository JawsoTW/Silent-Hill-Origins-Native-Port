// 0x1ECC40 NewInstance54(src): m = 0x54 cleared bytes from the allocator returned by 0x24CB50() (its first function,
// fn(0x54, 0), then 0x3124F4(m, 0, 0x54)); m+0 = src; 0x1ECCF8(m); 0x1E7EC8(table[src+8], table[src+0xC], m, 0) with
// table = the word at +8 of the object at src+4. The live count at 0x33E7B4 goes up by 1 (the peak at 0x33E7B8
// follows it). Returns m.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ECC40, NewInstance54, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x24CB50u);
    const uint32_t fn = g.ld32(reg(ctx, 2));
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {0x54u, 0u});
    const uint64_t m64 = reg64(ctx, 2);
    const uint32_t m = static_cast<uint32_t>(m64);
    setReg64(ctx, 4, m64);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0x54u);
    call(rdram, ctx, runtime, 0x3124F4u);
    g.st32(m, src);
    setReg64(ctx, 4, m64);
    call(rdram, ctx, runtime, 0x1ECCF8u);
    const uint32_t table = g.ld32(g.ld32(src + 4u) + 8u);
    const uint32_t pb = (g.ld32(src + 0xCu) << 2) + table;
    const uint32_t pa = (g.ld32(src + 8u) << 2) + table;
    setReg(ctx, 2, pa);
    setReg(ctx, 3, pb);
    setReg(ctx, 4, g.ld32(pa));
    setReg(ctx, 5, g.ld32(pb));
    setReg64(ctx, 6, m64);
    setReg(ctx, 7, 0);
    call(rdram, ctx, runtime, 0x1E7EC8u);
    const uint32_t live = g.ld32(0x33E7B4u) + 1u;
    const bool peak = static_cast<int32_t>(g.ld32(0x33E7B8u)) < static_cast<int32_t>(live);
    g.st32(0x33E7B4u, live);
    if (peak)
        g.st32(0x33E7B8u, live);
    setReg64(ctx, 2, m64);
    retVoid(ctx);
}
