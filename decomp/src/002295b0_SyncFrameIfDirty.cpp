// 0x2295B0 SyncFrameIfDirty(frame): when flag 4 of the byte at +3 is set, copies the 64-byte matrix at +0x10 to +0x50
// (four quadwords); then 0x229528(the root at +0x98, the flags) and clears flags 1 and 4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2295B0, SyncFrameIfDirty, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t frame = arg(ctx, 0);
    const uint32_t flags = g.ld8(frame + 3u);
    if (flags & 4u)
    {
        // lq / sq through v0, v1, a0, a1 (the EE ignores the low 4 address bits); the registers keep the quadwords
        static const int kRegs[4] = {2, 3, 4, 5};
        for (int i = 0; i < 4; i++)
        {
            const uint32_t from = (frame + 0x10u + i * 0x10u) & ~0xFu, to = (frame + 0x50u + i * 0x10u) & ~0xFu;
            const uint64_t lo = g.ld64(from), hi = g.ld64(from + 8u);
            std::memcpy(reinterpret_cast<uint8_t *>(&ctx->r[kRegs[i]]), &lo, 8);
            std::memcpy(reinterpret_cast<uint8_t *>(&ctx->r[kRegs[i]]) + 8, &hi, 8);
        }
        for (int i = 0; i < 4; i++)
        {
            const uint32_t to = (frame + 0x50u + i * 0x10u) & ~0xFu;
            uint64_t lo, hi;
            std::memcpy(&lo, reinterpret_cast<uint8_t *>(&ctx->r[kRegs[i]]), 8);
            std::memcpy(&hi, reinterpret_cast<uint8_t *>(&ctx->r[kRegs[i]]) + 8, 8);
            g.st64(to, lo);
            g.st64(to + 8u, hi);
        }
    }
    setReg(ctx, 4, g.ld32(frame + 0x98u));
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x229528u);
    const uint32_t cleared = flags & 0xFAu;
    g.st8(frame + 3u, static_cast<uint8_t>(cleared));
    return ret(ctx, cleared);
}
