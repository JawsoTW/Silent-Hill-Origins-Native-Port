// 0x2F7288 ReadSlotInfo (i, out): as the slot directory requests with request 3 (0xB0-byte stack frame): 0 when 0x2F8550(handle) says 3; else
// the request block at 0x721540 gets +8..+0x24 = 0, memset(0x7235C0, 0, 0x100), 0x321B90(0x7235C0, 0x7236BF), the word
// at 0x68664C = 3, then 0x2F8668(handle, that word, &0x2080, 0x721540, t0 = 0x2F70E8) until it returns 1; 0 when the +8
// of the copy 0x2F6FC0 picks is 0; else the slot's +8 / +0xC (16-bit) and +0x10 (32-bit) come from its bytes +0xC..+0x13,
// +0x14 = 1, those 16 bytes from +8 are copied to out and 1 is returned
#include "decomp_d.h"

PS2X_DECOMP(0x2F7288, ReadSlotInfo, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0);
    const uint32_t slot = arg(ctx, 0) * 0x24u + 0x7214C8u, handleAt = slot + 4;
    const uint32_t req = 0x721540u;
    g.st32(frame.at(4), arg(ctx, 1));
    jal(rdram, ctx, runtime, 0x2F8550u, {g.ld32(handleAt)});
    if (reg64(ctx, 2) == 3)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(req + 0x24, 0);
    g.st32(frame.at(0), 0x2080);
    for (uint32_t at = 8; at <= 0x20; at += 4)
        g.st32(req + at, 0);
    jal(rdram, ctx, runtime, 0x3124F4u, {0x7235C0u, 0u, 0x100u});
    jal(rdram, ctx, runtime, 0x321B90u, {0x7235C0u, 0x7235C0u + 0xFF});
    g.st32(0x68664Cu, 3);
    do
    {
        setReg(ctx, 8, 0x2F70E8u);
        jal(rdram, ctx, runtime, 0x2F8668u, {g.ld32(handleAt), g.ld32(0x68664Cu), frame.at(0), req});
    } while (reg64(ctx, 2) != 1);
    const uint32_t info = jal(rdram, ctx, runtime, 0x2F6FC0u);
    if (g.ld32(info + 8) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(slot + 8, g.ld8(info + 0xC) + (g.ld8(info + 0xD) << 8));
    g.st32(slot + 0xC, g.ld8(info + 0xE) + (g.ld8(info + 0xF) << 8));
    g.st32(slot + 0x10, g.ld8(info + 0x10) + (g.ld8(info + 0x11) << 8) + (g.ld8(info + 0x12) << 16) +
                            (static_cast<uint32_t>(g.ld8(info + 0x13)) << 24));
    g.st32(slot + 0x14, 1);
    const uint32_t out = g.ld32(frame.at(4));
    for (uint32_t k = 0; k < 16; ++k)
        g.st8(out + k, g.ld8(slot + 8 + k));
    ret(ctx, 1);
}
