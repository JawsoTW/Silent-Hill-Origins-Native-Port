// 0x294B40 GsSetDefDrawEnv2(env, psm, width, height, ztest, zpsm) (GS library, sceGsSetDefDrawEnv2; the shorts are
// sign-extended): 0x2958A8 for the second drawing context: FRAME_2 (0x4C: buffer width rounded up to 64, psm),
// ZBUF_2 (0x4E: the z buffer's block from 0x295AE8(psm, width, height), zpsm, ZMSK when ztest is 0), XYOFFSET_2
// (0x18: the centre of the 4096 space minus half the size, in 1/16 pixels), SCISSOR_2 (0x40: 0..w-1, 0..h-1),
// PRMODECONT (0x1A, bit 0 set), COLCLAMP (0x46, bit 0 set), DTHE (0x45: bit 0 = psm bit 1) and TEST_2 (0x47: ZTE
// with the given ztest, or always-pass when 0). Returns 8 (the number of pairs).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x294B40, GsSetDefDrawEnv2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: callees see the same stack addresses
    const uint32_t env = arg(ctx, 0);
    const int32_t psm = static_cast<int16_t>(arg(ctx, 1)), width = static_cast<int16_t>(arg(ctx, 2));
    const int32_t height = static_cast<int16_t>(arg(ctx, 3)), ztest = static_cast<int16_t>(arg(ctx, 4));
    const int32_t zpsm = static_cast<int16_t>(arg(ctx, 5));
    auto sext16 = [](int64_t v) { return static_cast<int64_t>(static_cast<int16_t>(v)); };
    g.st64(env + 8u, 0x4C);
    g.st64(env, (static_cast<uint64_t>(((width + 0x3F) >> 6) & 0x3F) << 16) | (static_cast<uint64_t>(psm & 0xF) << 24));
    g.st64(env + 0x18u, 0x4E);
    setReg(ctx, 7, arg(ctx, 3) << 16); // the game's shifted copies stay in a3 / t0 / t1
    setReg(ctx, 8, arg(ctx, 4) << 16);
    setReg(ctx, 9, arg(ctx, 5) << 16);
    const uint32_t block = call(rdram, ctx, runtime, 0x295AE8u,
                                {static_cast<uint32_t>(psm), static_cast<uint32_t>(width), static_cast<uint32_t>(height)});
    uint64_t zbuf = static_cast<uint64_t>(sext16(static_cast<int32_t>(block))) | (static_cast<uint64_t>(zpsm & 0xF) << 24);
    if (ztest == 0)
        zbuf |= 1ull << 32;
    g.st64(env + 0x10u, zbuf);
    const int64_t halfH = sext16(height >> 1), halfW = sext16(width >> 1);
    const uint64_t prmodecont = g.ld64(env + 0x40u), colclamp = g.ld64(env + 0x50u);
    g.st64(env + 0x28u, 0x18);
    g.st64(env + 0x20u, (static_cast<uint64_t>(0x800 - halfW) << 4) | (static_cast<uint64_t>(0x800 - halfH) << 36));
    g.st64(env + 0x38u, 0x40);
    g.st64(env + 0x30u, (static_cast<uint64_t>(static_cast<int64_t>(width - 1)) << 16) |
                            (static_cast<uint64_t>(static_cast<int64_t>(height - 1)) << 48));
    g.st64(env + 0x48u, 0x1A);
    g.st64(env + 0x40u, prmodecont | 1u);
    g.st64(env + 0x58u, 0x46);
    g.st64(env + 0x50u, colclamp | 1u);
    g.st64(env + 0x68u, 0x45);
    const uint64_t dthe = g.ld64(env + 0x60u);
    g.st64(env + 0x60u, (psm & 2) ? (dthe | 1u) : (dthe & ~1ull));
    g.st64(env + 0x78u, 0x47);
    g.st64(env + 0x70u, ztest != 0 ? ((static_cast<uint64_t>(ztest & 3) << 17) | 0x10000u) : 0x30000u);
    return ret(ctx, 8);
}
