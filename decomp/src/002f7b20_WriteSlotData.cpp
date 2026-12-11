// 0x2F7B20 WriteSlotData (i, data, where, n): as the slot directory requests with request 2: 0 when 0x2F8550(handle) says 3; 0 with the message
// 0x6B01E0 (0x323AF0) when n units of the slot's unit size (+8) pass 0x2000 bytes; else the request block at 0x721540 gets
// where, n, the slot's +8, +0xC, +0x10, +0x20, +0x1C, +0x14 (at +8..+0x18, +0x24), +0x1C = +0x20 = 0 and the data (memcpy
// 0x1D7F70 to +0x28); memset(0x7235C0, 0, 0x100), 0x321B90(0x7235C0, 0x7236BF), the word at 0x68664C = 2, then
// 0x2F8668(handle, that word, &0x2080, 0x721540, t0 = 0x2F70E8) until it returns 1; returns n when the +8 of the copy
// 0x2F6FC0 picks is set, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2F7B20, WriteSlotData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t slot = arg(ctx, 0) * 0x24u + 0x7214C8u, handleAt = slot + 4;
    const uint32_t data = arg(ctx, 1), where = arg(ctx, 2), n = arg(ctx, 3);
    const uint64_t n64 = reg64(ctx, 7);
    const uint32_t req = 0x721540u;
    jal(rdram, ctx, runtime, 0x2F8550u, {g.ld32(handleAt)});
    if (reg64(ctx, 2) == 3)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t unit = g.ld32(slot + 8), bytes = unit * n;
    if (!(bytes < 0x2001))
    {
        setReg(ctx, 6, slot);
        setReg(ctx, 11, bytes); // the message's other values, as the game leaves them
        setReg(ctx, 12, unit);
        jal(rdram, ctx, runtime, 0x323AF0u, {0x6B01E0u});
        ret(ctx, 0);
        return;
    }
    const uint32_t c = g.ld32(slot + 0x10), e = g.ld32(slot + 0x20), d = g.ld32(slot + 0x1C), x = g.ld32(slot + 0x14),
                   b = g.ld32(slot + 0xC);
    g.st32(req, where);
    g.st32(req + 8, unit);
    g.st32(req + 0xC, b);
    g.st32(req + 0x10, c);
    g.st32(req + 0x14, e);
    g.st32(req + 0x18, d);
    g.st32(req + 0x24, x);
    g.st32(req + 4, n);
    g.st32(req + 0x1C, 0);
    g.st32(req + 0x20, 0);
    jal(rdram, ctx, runtime, 0x1D7F70u, {req + 0x28, data, bytes});
    g.st32(frame.at(0), 0x2080);
    jal(rdram, ctx, runtime, 0x3124F4u, {0x7235C0u, 0u, 0x100u});
    jal(rdram, ctx, runtime, 0x321B90u, {0x7235C0u, 0x7235C0u + 0xFF});
    g.st32(0x68664Cu, 2);
    do
    {
        setReg(ctx, 8, 0x2F70E8u);
        jal(rdram, ctx, runtime, 0x2F8668u, {g.ld32(handleAt), g.ld32(0x68664Cu), frame.at(0), req});
    } while (reg64(ctx, 2) != 1);
    const uint32_t copy = jal(rdram, ctx, runtime, 0x2F6FC0u);
    setReg64(ctx, 2, g.ld32(copy + 8) != 0 ? n64 : 0);
    retVoid(ctx);
}
