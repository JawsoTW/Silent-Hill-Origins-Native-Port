// 0x1957F8 FlushQuadBuffer(): sends the queued pairs of quadwords at [0x338BB8] (0xFE minus the free count
// [0x338BB4] of them) into the packet at [0x6B412C]: 0x22EF58 (0x80000000, 2n + 1) first, then a tag quadword
// (low dword 0x2400000000000000 | 0x8000 | 2n, high dword 0x53) and the 2n quadwords (lq / sq, so 16-byte aligned).
// A negative n still writes the tag. The free count becomes 0. Nothing happens without a buffer or with n == 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1957F8, FlushQuadBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const int saves[5][2] = {{18, 0x20}, {16, 0x40}, {17, 0x30}, {19, 0x10}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    constexpr uint32_t kBuffer = 0x338BB8u, kFree = 0x338BB4u, kPacket = 0x6B412Cu;
    // lq / sq: 16 bytes at the address rounded down to 16
    const auto copyQuad = [&](uint32_t to, uint32_t from) {
        std::memcpy(mem(rdram, to & ~15u), mem(rdram, from & ~15u), 16);
    };

    if (g.ld32(kBuffer) == 0)
        return finish(0u);
    const int32_t n = 0xFE - static_cast<int32_t>(g.ld32(kFree));
    if (n == 0)
        return finish(0x340000u);
    const uint64_t twice = sext(static_cast<uint32_t>(n) << 1);
    setReg64(ctx, 4, sext(0x80000000u));
    setReg64(ctx, 5, twice | 1u);
    call(rdram, ctx, runtime, 0x22EF58u, {});
    const uint64_t tag[2] = {(twice | 0x8000u) | 0x9000ull << 46, 0x53u};
    uint32_t out = g.ld32(kPacket);
    std::memcpy(mem(rdram, out & ~15u), tag, 16);
    out += 0x10u;
    g.st32(kPacket, out);
    uint32_t from = g.ld32(kBuffer);
    for (int32_t k = n; k > 0; --k, from += 0x20u)
    {
        out = g.ld32(kPacket);
        copyQuad(out, from);
        out += 0x10u;
        g.st32(kPacket, out);
        copyQuad(out, from + 0x10u);
        out += 0x10u;
        g.st32(kPacket, out);
    }
    g.st32(kFree, 0u);
    finish(out);
}
