// 0x2F7968 ReadSlotData (i, out, where, n, x): as the slot directory requests with request 1 (0xA0-byte stack frame): 0 when 0x2F8550(handle)
// says 3; else the request block at 0x721540 gets where, n, the slot's +8, +0xC, +0x10, x (+0x24) and +0x14..+0x20 = 0;
// memset(0x7235C0, 0, 0x100), the word at 0x68664C = 1, then 0x2F8668(handle, that word, &0x2080, 0x721540, t0 =
// 0x2F70E8) until it returns 1; 0 when the +8 of the copy 0x2F7090 picks is 0; else the n units (of the request's +8
// bytes) at 0x723640 are copied to out (0x321B90 cache range, memcpy 0x1D7F70) and n is returned
#include "decomp_d.h"

PS2X_DECOMP(0x2F7968, ReadSlotData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t slot = arg(ctx, 0) * 0x24u + 0x7214C8u, handleAt = slot + 4;
    const uint32_t out = arg(ctx, 1), where = arg(ctx, 2), x = arg(ctx, 4);
    const uint64_t n64 = reg64(ctx, 7);
    const uint32_t n = arg(ctx, 3), req = 0x721540u;
    jal(rdram, ctx, runtime, 0x2F8550u, {g.ld32(handleAt)});
    if (reg64(ctx, 2) == 3)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t a = g.ld32(slot + 8), b = g.ld32(slot + 0xC), c = g.ld32(slot + 0x10);
    g.st32(req + 0x24, x);
    g.st32(req, where);
    g.st32(req + 8, a);
    g.st32(req + 0xC, b);
    g.st32(req + 0x10, c);
    g.st32(frame.at(0), 0x2080);
    g.st32(req + 4, n);
    g.st32(req + 0x14, 0);
    g.st32(req + 0x18, 0);
    g.st32(req + 0x1C, 0);
    g.st32(req + 0x20, 0);
    jal(rdram, ctx, runtime, 0x3124F4u, {0x7235C0u, 0u, 0x100u});
    g.st32(0x68664Cu, 1);
    do
    {
        setReg(ctx, 8, 0x2F70E8u);
        jal(rdram, ctx, runtime, 0x2F8668u, {g.ld32(handleAt), g.ld32(0x68664Cu), frame.at(0), req});
    } while (reg64(ctx, 2) != 1);
    const uint32_t copy = jal(rdram, ctx, runtime, 0x2F7090u);
    if (g.ld32(copy + 8) == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t to = out, from = 0x723640u;
    if (static_cast<int32_t>(n) > 0)
        for (uint32_t left = n; left != 0;)
        {
            --left;
            jal(rdram, ctx, runtime, 0x321B90u, {from, from + g.ld32(req + 8)});
            jal(rdram, ctx, runtime, 0x1D7F70u, {to, from, g.ld32(req + 8)});
            const uint32_t unit = g.ld32(req + 8);
            to += unit;
            from += unit;
        }
    setReg64(ctx, 2, n64);
    retVoid(ctx);
}
