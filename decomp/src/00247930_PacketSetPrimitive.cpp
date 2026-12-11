// 0x247930 PacketSetPrimitive(prim): 0x22EF58(0x80000000, prim + 1), then adds a GIF register quadword {prim | 0x8000
// | 1 << 60, register 0xE} at the packet write pointer 0x6B412C (moving it on by 16) and remembers prim at gp - 0x7AF8.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x247930, PacketSetPrimitive, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t prim = reg64(ctx, 4);
    setReg(ctx, 5, static_cast<uint32_t>(prim) + 1u);
    setReg(ctx, 4, 0x80000000u);
    call(rdram, ctx, runtime, 0x22EF58u);
    const uint64_t high = 0x8000ull << 45;
    const uint64_t lo = (prim | 0x8000u) | high;
    const uint32_t at = g.ld32(0x6B412Cu);
    g.st64(at, lo);
    g.st64(at + 8u, 0xE);
    setReg64(ctx, 4, lo);
    setReg64(ctx, 3, lo); // v1 = the whole quadword (pcpyld): low 64 bits lo, high 64 bits 0xE
    const uint64_t e = 0xE;
    std::memcpy(reinterpret_cast<uint8_t *>(&ctx->r[3]) + 8, &e, 8);
    setReg(ctx, 2, at + 0x10u);
    g.st32(0x6B412Cu, at + 0x10u);
    setReg(ctx, 1, 0x6B0000u);
    g.st32(reg(ctx, 28) - 0x7AF8u, static_cast<uint32_t>(prim));
    ctx->pc = reg(ctx, 31);
}
