// 0x2F7CB8 ReadSlotDirectory9 (i, x): as ReadSlotDirectory with request 9 (0x80-byte stack frame): 0 when 0x2F8550(handle) says 3; else the request
// block at 0x721540 gets +0 = 0, +4 = 1, the slot's +8, +0xC, +0x10 at +8.., +0x14..+0x1C = 0 and +0x20 = x; memset(0x7235C0, 0,
// 0x100), 0x321B90(0x7235C0, 0x7236BF), the word at 0x68664C = 9, then 0x2F8668(handle, that word, &0x2080, 0x721540, t0
// = 0x2F70E8) until it returns 1; returns whether the +8 of the copy 0x2F6FC0 picks is set
#include "decomp_d.h"

PS2X_DECOMP(0x2F7CB8, ReadSlotDirectory9, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t slot = arg(ctx, 0) * 0x24u + 0x7214C8u, handleAt = slot + 4, x = arg(ctx, 1);
    const uint32_t req = 0x721540u;
    jal(rdram, ctx, runtime, 0x2F8550u, {g.ld32(handleAt)});
    if (reg64(ctx, 2) == 3)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t c = g.ld32(slot + 0x10), a = g.ld32(slot + 8), b = g.ld32(slot + 0xC);
    g.st32(req + 0x20, x);
    g.st32(req + 8, a);
    g.st32(req + 4, 1);
    g.st32(req + 0xC, b);
    g.st32(req + 0x10, c);
    g.st32(frame.at(0), 0x2080);
    g.st32(req, 0);
    g.st32(req + 0x14, 0);
    g.st32(req + 0x18, 0);
    g.st32(req + 0x1C, 0);
    jal(rdram, ctx, runtime, 0x3124F4u, {0x7235C0u, 0u, 0x100u});
    jal(rdram, ctx, runtime, 0x321B90u, {0x7235C0u, 0x7235C0u + 0xFF});
    g.st32(0x68664Cu, 9);
    do
    {
        setReg(ctx, 8, 0x2F70E8u);
        jal(rdram, ctx, runtime, 0x2F8668u, {g.ld32(handleAt), g.ld32(0x68664Cu), frame.at(0), req});
    } while (reg64(ctx, 2) != 1);
    const uint32_t copy = jal(rdram, ctx, runtime, 0x2F6FC0u);
    ret(ctx, g.ld32(copy + 8) != 0 ? 1u : 0u);
}
