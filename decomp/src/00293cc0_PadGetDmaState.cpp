// 0x293CC0 PadGetDmaState(port, slot, copy) (pad library): with interrupts off (0x326E90, which gives 1 when they
// were on; 0x326EE0 turns them back on), takes the slot's DMA buffer (*(0x707690 + port * 0x70 + slot * 0x1C)),
// drops it from the data cache (0x321B90, 0x100 bytes) and picks the newer of its two 0x80-byte halves (the second
// when the first's frame count +0x58 is below the second's +0xD8). The half is copied to copy when copy is set.
// Returns the half's address.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x293CC0, PadGetDmaState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t port = arg(ctx, 0), slot = arg(ctx, 1), copy = arg(ctx, 2);
    const uint32_t wasOn = call(rdram, ctx, runtime, 0x326E90u);
    const uint32_t buffer = g.ld32(0x707690u + slot * 0x1Cu + port * 0x70u);
    call(rdram, ctx, runtime, 0x321B90u, {buffer, buffer + 0xFFu});
    const uint32_t half = static_cast<int32_t>(g.ld32(buffer + 0x58u)) < static_cast<int32_t>(g.ld32(buffer + 0xD8u))
                              ? 0x80u : 0u;
    if (copy != 0)
        for (uint32_t o = 0; o < 0x80u; o += 8) // the game copies by doublewords (ldl/ldr when not aligned)
            g.stu64(copy + o, g.ldu64(buffer + half + o));
    if (wasOn == 1)
        call(rdram, ctx, runtime, 0x326EE0u);
    return ret(ctx, buffer + half);
}
