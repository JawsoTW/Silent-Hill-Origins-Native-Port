// 0x2950D8 BuildGsSetupPacket2950D8(packet, x0, y0, x1, y1, w, x2, y2) (GS packet): fills a 0x70-byte packet:
// DMA/VIF words (+4 0x06008000, +8 0x13000000, +0xC 0x50000006), a GIF tag (+0x10 NLOOP 5, EOP, NREG 1 at bit 60,
// +0x18 REGS 0xE = A+D), then register pairs: +0x20 {x0, y0 << 16, x1 << 24}, reg 0x50; +0x30 {y1, w << 16}, reg
// 0x51; +0x40 {x2, y2 << 32}, reg 0x52; +0x50 0, reg 0x61; +0x60 1, reg 0x53; +0 = 0. The 16-bit values are
// sign-extended as the game does. Returns 7 (quadwords).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x2950D8, BuildGsSetupPacket2950D8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t packet = arg(ctx, 0);
    const auto s16 = [&](int r) { return static_cast<int64_t>(static_cast<int16_t>(reg(ctx, r))); };
    const auto shl16 = [&](int r) { // sll by 16, the 32-bit result sign-extended
        return static_cast<int64_t>(static_cast<int32_t>(reg(ctx, r) << 16));
    };
    // sq $zero, 0x10(a0) (the quadword store ignores the low 4 address bits), then the tag is merged into what is
    // there now
    std::memset(mem(rdram, (packet + 0x10u) & ~0xFu), 0, 16);
    const uint64_t tag = ((((g.ld64(packet + 0x10u) & ~0x7FFFull) | 5u | 0x8000u) & (~0ull >> 4)) | (1ull << 60));
    const uint64_t regs = (g.ld64(packet + 0x18u) & ~0xFull) | 0xEu;
    const uint64_t first = static_cast<uint64_t>(shl16(6)) | static_cast<uint64_t>(s16(5)) |
                           (static_cast<uint64_t>(s16(7)) << 24);
    const uint64_t second = static_cast<uint64_t>(shl16(9)) | static_cast<uint64_t>(s16(8));
    const uint64_t third = static_cast<uint64_t>(s16(10)) | (static_cast<uint64_t>(s16(11)) << 32);
    g.st32(packet + 4u, 0x06008000u);
    g.st64(packet + 0x68u, 0x53);
    g.st32(packet + 8u, 0x13000000u);
    g.st32(packet + 0xCu, 0x50000006u);
    g.st64(packet + 0x10u, tag);
    g.st64(packet + 0x18u, regs);
    g.st64(packet + 0x20u, first);
    g.st64(packet + 0x28u, 0x50);
    g.st64(packet + 0x30u, second);
    g.st64(packet + 0x38u, 0x51);
    g.st64(packet + 0x40u, third);
    g.st64(packet + 0x48u, 0x52);
    g.st64(packet + 0x58u, 0x61);
    g.st64(packet + 0x60u, 1);
    g.st32(packet, 0);
    g.st64(packet + 0x50u, 0);
    // the registers as the game leaves them
    setReg(ctx, 3, 0x06008000u);
    setReg64(ctx, 5, first);
    setReg(ctx, 6, 0x50000006u);
    setReg(ctx, 7, 0x13000000u);
    setReg64(ctx, 8, second);
    setReg(ctx, 9, 0x50);
    setReg64(ctx, 10, third);
    setReg(ctx, 11, 0x51);
    setReg64(ctx, 12, tag);
    setReg64(ctx, 13, regs);
    setReg(ctx, 14, 0x52);
    setReg(ctx, 15, 0x61);
    return ret(ctx, 7);
}
