// 0x2A2B70 CloseStream (s): -1 when it is not open (+0x38 negative); else flushes (0x2A2E98(s, +0x10, +0x14 - +0x10)), 0x29D558(s),
// closes the file with the vtable (+0x50) +0x84 slot, 0x29CB80(s, 0, 0, 0), clears the buffer fields, 0x29C5C0(s), and marks
// it closed (+0 = 0xFBAD240C, +0x38 = -1, the 64-bit +0x40 = -1); returns the close result, or the flush result when that was 0
#include "decomp_d.h"

PS2X_DECOMP(0x2A2B70, CloseStream, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t s64 = reg64(ctx, 4);
    const uint32_t s = static_cast<uint32_t>(s64);
    if (static_cast<int32_t>(g.ld32(s + 0x38)) < 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    const uint32_t start = g.ld32(s + 0x10);
    setReg64(ctx, 4, s64);
    setReg(ctx, 5, start);
    setReg(ctx, 6, g.ld32(s + 0x14) - start);
    jal(rdram, ctx, runtime, 0x2A2E98u);
    const uint64_t flushed = reg64(ctx, 2);
    setReg64(ctx, 4, s64);
    jal(rdram, ctx, runtime, 0x29D558u);
    setReg64(ctx, 4, s64);
    jal(rdram, ctx, runtime, g.ld32(g.ld32(s + 0x50) + 0x84));
    const uint64_t closed = reg64(ctx, 2);
    setReg64(ctx, 4, s64);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, 0);
    jal(rdram, ctx, runtime, 0x29CB80u);
    g.st32(s + 0xC, 0);
    g.st32(s + 4, 0);
    g.st32(s + 8, 0);
    g.st32(s + 0x14, 0);
    g.st32(s + 0x10, 0);
    g.st32(s + 0x18, 0);
    setReg64(ctx, 4, s64);
    jal(rdram, ctx, runtime, 0x29C5C0u);
    g.st64(s + 0x40, ~0ull);
    g.st32(s, 0xFBAD240Cu);
    g.st32(s + 0x38, 0xFFFFFFFFu);
    setReg64(ctx, 2, closed != 0 ? closed : flushed);
    retVoid(ctx);
}
