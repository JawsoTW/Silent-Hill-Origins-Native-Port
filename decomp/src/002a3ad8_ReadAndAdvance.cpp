// 0x2A3AD8 ReadAndAdvance (obj, buf, n): r = 0x313AD0(buf, 1, n, obj->+0x58) (fread); the 64-bit position at obj->+0x40 += n
// when it is not negative; returns r zero-extended
#include "decomp_d.h"
#include "ps2x_br64_10804.h" // port 10804

PS2X_DECOMP(0x2A3AD8, ReadAndAdvance, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t n = reg64(ctx, 6);
    const uint32_t r = jal(rdram, ctx, runtime, 0x313AD0u, {arg(ctx, 1), 1u, arg(ctx, 2), g.ld32(obj + 0x58)});
    const uint64_t pos = g.ld64(obj + 0x40);
    // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) the game's bltz on the 64-bit position; PS2Recomp tests only its low 32 bits. The real EE tests
    // all 64 bits: it adds n whenever the whole position is >= 0 (low half negative, high half positive included).
    if (br64(pos) >= 0)
        g.st64(obj + 0x40, pos + n);
    setReg64(ctx, 2, r);
    retVoid(ctx);
}
