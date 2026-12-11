// 0x2F7728 ReadSlotDirectory6 (i): as ReadSlotDirectory with request 6: 0 when 0x2F8550(handle) says 3; 0 with the message 0x6B01D0 (0x323AF0) unless
// the slot's +8 and +0xC are both set; else the request block at 0x721540 gets the slot's +8, +0xC, +0x10, +0x20, +0x1C at
// +8..+0x18 and +0x14 at +0x24; memset(0x7235C0, 0, 0x100), the word at 0x68664C = 6, then 0x2F8668(handle, that word,
// &0x2080, 0x721540, t0 = 0x2F70E8) until it returns 1; returns the +8 of the copy 0x2F6FC0 picks
#include "decomp_d.h"

PS2X_DECOMP(0x2F7728, ReadSlotDirectory6, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t slot = arg(ctx, 0) * 0x24u + 0x7214C8u, handleAt = slot + 4;
    const uint32_t req = 0x721540u;
    jal(rdram, ctx, runtime, 0x2F8550u, {g.ld32(handleAt)});
    if (reg64(ctx, 2) == 3)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t a = g.ld32(slot + 8);
    if (a == 0)
    {
        setReg(ctx, 6, 0);
        jal(rdram, ctx, runtime, 0x323AF0u, {0x6B01D0u});
        ret(ctx, 0);
        return;
    }
    const uint32_t b = g.ld32(slot + 0xC);
    if (b == 0)
    {
        setReg(ctx, 6, a);
        setReg(ctx, 11, 0);
        jal(rdram, ctx, runtime, 0x323AF0u, {0x6B01D0u, slot});
        ret(ctx, 0);
        return;
    }
    const uint32_t e = g.ld32(slot + 0x20), d = g.ld32(slot + 0x1C), x = g.ld32(slot + 0x14), c = g.ld32(slot + 0x10);
    g.st32(req + 8, a);
    g.st32(req + 0x24, x);
    g.st32(req + 0xC, b);
    g.st32(req + 0x10, c);
    g.st32(req + 0x14, e);
    g.st32(req + 0x18, d);
    g.st32(frame.at(0), 0x2080);
    jal(rdram, ctx, runtime, 0x3124F4u, {0x7235C0u, 0u, 0x100u});
    g.st32(0x68664Cu, 6);
    do
    {
        setReg(ctx, 8, 0x2F70E8u);
        jal(rdram, ctx, runtime, 0x2F8668u, {g.ld32(handleAt), g.ld32(0x68664Cu), frame.at(0), req});
    } while (reg64(ctx, 2) != 1);
    const uint32_t copy = jal(rdram, ctx, runtime, 0x2F6FC0u);
    ret(ctx, g.ld32(copy + 8));
}
