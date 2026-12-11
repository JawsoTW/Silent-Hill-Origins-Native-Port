// 0x322608 TtyWrite (text, length): unless busy (0x729C10 +0xC: -1), with interrupts off copies up to 0x100 bytes of text into
// the uncached packet at 0x729C40 + 0xC, a CR before each LF, sends it (0x3284D0(+0, the packet's byte 7), the size
// halfword +0 = length + 0xC) and waits while +0xC is set (0x328500(+0)); a failed send clears it and returns -1; else
// returns the bytes of text taken
#include "decomp_d.h"

PS2X_DECOMP(0x322608, TtyWrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t text = arg(ctx, 0);
    const uint32_t base = 0x729C10u;
    const uint32_t length = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    if (g.ld32(base + 0xC) != 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    jal(rdram, ctx, runtime, 0x326E90u);
    const uint64_t wasOn = reg64(ctx, 2);
    g.st32(base + 0xC, 1);
    const uint32_t packet = 0x729C40u | 0x20000000u;
    g.st32(base + 0x10, packet);
    uint32_t out = packet + 0xC, put = 0, taken = 0, left = length, in = text;
    while (--left != 0xFFFFFFFFu)
    {
        if (static_cast<int8_t>(g.ld8(in)) == 0xA)
        {
            g.st8(out++, 0xD);
            if (static_cast<int32_t>(++put) >= 0x100)
                break;
        }
        g.st8(out++, g.ld8(in++));
        ++taken;
        if (static_cast<int32_t>(++put) >= 0x100)
            break;
    }
    g.st32(base + 4, put + 0xC);
    const int32_t tag = static_cast<int8_t>(g.ld8(packet + 7));
    g.st16(packet, static_cast<uint16_t>(g.ld32(base + 4)));
    setReg(ctx, 6, packet);
    setReg(ctx, 7, 0xA);
    setReg64(ctx, 8, ~0ull);
    jal(rdram, ctx, runtime, 0x3284D0u, {g.ld32(base), static_cast<uint32_t>(tag)});
    // PS2RECOMP-QUIRK: bgez on the send result tests only its low 32 bits here; the real EE tests the whole 64-bit register
    if (static_cast<int32_t>(reg64(ctx, 2)) < 0)
    {
        g.st32(base + 0xC, 0);
        if (wasOn != 0)
            jal(rdram, ctx, runtime, 0x326EE0u);
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    while (g.ld32(base + 0xC) != 0)
        jal(rdram, ctx, runtime, 0x328500u, {g.ld32(base)});
    if (wasOn != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    ret(ctx, taken);
}
