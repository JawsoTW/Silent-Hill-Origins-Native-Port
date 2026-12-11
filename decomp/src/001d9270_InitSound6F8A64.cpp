// 0x1D9270 InitSound6F8A64(): clears the sound tables (0x200 bytes at 0x6F8A68, 0x80 at 0x6F89E0, 0x3C at 0x6F8C68),
// 0x6F8A64 = 0x2EB630(0, 6, 0, 0), 0x2EB7C8(0x274A70()), 0x6F8A60 = 0x2E2D00(4, 0, 0) (also stored at +0x1418 of the
// 0x6F8A64 object), then sets up the stream at 0x7080E0: 0x2E0B40(it), 0x2E09C0(12, 0x80, 0, 0, it, 0x40804),
// 0x2E0600(it, 0x40804). Returns 1. 0x20-byte frame: return address at +0, s0 at +0x10.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D9270, InitSound6F8A64, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x10), s0[0]);
    g.st64(f.at(0x18), s0[1]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg(ctx, 16, 0x700000u);
    call(rdram, ctx, runtime, 0x3124F4u, {0x6F8A68u, 0u, 0x200u});
    call(rdram, ctx, runtime, 0x3124F4u, {0x6F89E0u, 0u, 0x80u});
    call(rdram, ctx, runtime, 0x3124F4u, {0x6F8C68u, 0u, 0x3Cu});
    call(rdram, ctx, runtime, 0x2EB630u, {0u, 6u, 0u, 0u});
    g.st32(0x6F8A64u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x274A70u);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x2EB7C8u);
    call(rdram, ctx, runtime, 0x2E2D00u, {4u, 0u, 0u});
    const uint32_t voice = reg(ctx, 2);
    const uint32_t sys = g.ld32(0x6F8A64u);
    g.st32(0x6F8A60u, voice);
    g.st32(sys + 0x1418u, voice);
    setReg(ctx, 3, 0x700000u);
    setReg(ctx, 16, 0x7080E0u);
    call(rdram, ctx, runtime, 0x2E0B40u, {0x7080E0u});
    call(rdram, ctx, runtime, 0x2E09C0u, {0xCu, 0x80u, 0u, 0u, 0x7080E0u, 0x40804u});
    call(rdram, ctx, runtime, 0x2E0600u, {0x7080E0u, 0x40804u});
    std::memcpy(&ctx->r[16], s0, 16);
    ret(ctx, 1u);
}
