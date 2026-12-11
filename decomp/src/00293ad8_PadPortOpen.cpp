// 0x293AD8 PadPortOpen(port, slot, buffer) (pad library, scePadPortOpen): the DMA buffer must be 64-byte aligned and
// the port / slot entry (0x707690 + port * 0x70 + slot * 0x1C) not already open (+0x10 == 1), else a message is
// printed (0x323AF0, when 0x67E724 is set) and 0 returned. Both 0x80-byte halves of the buffer are reset (+0x58 0,
// +0x70 5, +0x71 2, +0x67 0, the first 0x20 bytes 0xFF by 0x3124F4, +0x60 0), then the open command {1, port, slot,
// _, buffer} at 0x707880 goes to the pad module (0x324BB8 sceSifCallRpc on 0x707640, function 1, 0x80 bytes each
// way; < 0 gives 0). The entry is then marked open with the buffer, the module's reply +0x14 at +8, +0xC 0 and its
// own word at 0x707780 + port * 0x80 + slot * 0x20 (cleared) at +4. Returns the reply's +0xC.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x293AD8, PadPortOpen, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xB0); // the game's stack frame: the RPC call's 9th argument (0) is at its +0
    constexpr uint32_t kCommand = 0x707880u;
    const uint32_t port = arg(ctx, 0), slot = arg(ctx, 1), buffer = arg(ctx, 2);
    const bool debug = g.ld32(0x67E724u) != 0;
    if ((buffer & 0x3Fu) != 0)
    {
        if (debug)
            call(rdram, ctx, runtime, 0x323AF0u, {0x6ACF58u, buffer});
        return ret(ctx, 0);
    }
    const uint32_t entry = 0x707690u + slot * 0x1Cu + port * 0x70u;
    if (g.ld32(entry + 0x10u) == 1)
    {
        if (debug)
            call(rdram, ctx, runtime, 0x323AF0u, {0x6ACF88u, port, slot});
        return ret(ctx, 0);
    }
    for (uint32_t half = buffer; half < buffer + 0x100u; half += 0x80u)
    {
        g.st32(half + 0x58u, 0);
        g.st8(half + 0x70u, 5);
        g.st8(half + 0x71u, 2);
        g.st8(half + 0x67u, 0);
        call(rdram, ctx, runtime, 0x3124F4u, {half, 0xFFu, 0x20u});
        g.st32(half + 0x60u, 0);
    }
    g.st32(kCommand, 1);
    g.st32(kCommand + 4u, port);
    g.st32(kCommand + 8u, slot);
    g.st32(kCommand + 0x10u, buffer);
    g.st32(stackFrame.at(0), 0);
    if (static_cast<int32_t>(call(rdram, ctx, runtime, 0x324BB8u,
                                  {0x707640u, 1, 0, kCommand, 0x80u, kCommand, 0x80u, 0})) < 0)
        return ret(ctx, 0);
    const uint32_t word = 0x707780u + slot * 0x20u + port * 0x80u;
    const uint32_t reply = g.ld32(kCommand + 0x14u);
    g.st32(entry + 0x10u, 1);
    g.st32(word, 0);
    g.st32(entry + 0xCu, 0);
    g.st32(entry + 8u, reply);
    g.st32(entry, buffer);
    g.st32(entry + 4u, word);
    return ret(ctx, g.ld32(kCommand + 0xCu));
}
