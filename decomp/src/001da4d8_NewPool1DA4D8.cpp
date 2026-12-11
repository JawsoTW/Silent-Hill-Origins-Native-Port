// 0x1DA4D8 NewPool1DA4D8(size): mem = 0x1095F0(size, &count) with count = 20 on the stack (0x30-byte frame: return
// address at +0x10, s0 at +0x20); the call gives back how many items it made room for. Unless that is 1, items 1..
// count-1 become a free list (each item's first word points at the next, the last is 0) whose head is kept in the
// table at 0x338290, entry (size + 7) / 8 - 1. Returns mem (item 0, whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DA4D8, NewPool1DA4D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t size = arg(ctx, 0);
    Frame f(ctx, 0x30);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x20), s0[0]);
    g.st64(f.at(0x28), s0[1]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.st32(f.at(0), 0x14u);
    setReg(ctx, 2, 0x14u);
    setReg(ctx, 5, f.at(0));
    call(rdram, ctx, runtime, 0x1095F0u);
    const uint64_t mem64 = reg64(ctx, 2);
    const uint32_t mem = static_cast<uint32_t>(mem64);
    const uint32_t count = g.ld32(f.at(0));
    if (count != 1u)
    {
        uint32_t item = mem + size;
        g.st32(0x338290u + ((((size + 7u) >> 3) - 1u) << 2), item);
        if (count - 1u != 1u)
        {
            uint32_t i = 1;
            do
            {
                g.st32(item, item + size);
                ++i;
                item += size;
            } while (g.ld32(f.at(0)) - 1u != i);
        }
        g.st32(item, 0);
    }
    setReg64(ctx, 2, mem64);
    retVoid(ctx);
}
