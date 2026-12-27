// 0x2A36D0 StreamWrite (s, buf, n): writes with 0x3218E8(s->+0x38, buf, left) until all n are out (-1 sets the error flag 0x20 in
// +0 and stops); the 64-bit position +0x40, when valid, grows by what was written; returns that count
#include "decomp_d.h"
#include "ps2x_br64_10804.h" // port 10804

PS2X_DECOMP(0x2A36D0, StreamWrite, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    const uint64_t n = reg64(ctx, 6);
    uint64_t buf = reg64(ctx, 5);
    uint64_t left = n;
    // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) blez on the 64-bit count left tests only its low 32 bits in PS2Recomp; the real EE tests all 64
    while (br64(left) > 0)
    {
        setReg(ctx, 4, g.ld32(s + 0x38));
        setReg64(ctx, 5, buf);
        setReg(ctx, 6, static_cast<uint32_t>(left));
        jal(rdram, ctx, runtime, 0x3218E8u);
        const uint64_t wrote = reg64(ctx, 2);
        if (wrote == ~0ull)
        {
            g.st32(s, g.ld32(s) | 0x20u);
            break;
        }
        left -= wrote;
        buf = sext(static_cast<uint32_t>(buf) + static_cast<uint32_t>(wrote));
    }
    const uint64_t pos = g.ld64(s + 0x40);
    const uint64_t done = n - left;
    // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) bltz on the 64-bit position tests only its low 32 bits in PS2Recomp; the real EE tests all 64
    if (br64(pos) >= 0)
        g.st64(s + 0x40, pos + done);
    setReg64(ctx, 2, done);
    retVoid(ctx);
}
