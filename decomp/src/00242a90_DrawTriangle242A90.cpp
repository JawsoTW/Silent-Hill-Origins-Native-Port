// 0x242A90 DrawTriangle242A90(handler, data, v0, v1, v2): sends one triangle. First 0x2424C8 LimitedTransferC
// (handler, 1, data); when that sends nothing, returns its 0. Else writes at the packet pointer (the word at
// 0x6B412C; sq, low 4 address bits ignored) two header qwords ({0x1000000E, 0x0100040404000001} and
// {0xC000C00020000000, 0x7C0C800000000000}), the three 64-byte vertices (4 qwords each) and the qword at 0x5C0FE0,
// moving the pointer on after each qword but the last. The pointer just past them goes to the word at gp - 0x6F44
// (0x6B412C again in the game), then 0x242380 PacketAddHeader closes the packet (its result is returned).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
#include <cstring>

PS2X_DECOMP(0x242A90, DrawTriangle242A90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    std::memcpy(&rdram[frame.at(0x30)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[17], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[18], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    constexpr uint32_t kPacket = 0x6B412Cu;
    const uint32_t vertex[3] = {reg(ctx, 6), reg(ctx, 7), reg(ctx, 8)};
    setReg64(ctx, 16, reg64(ctx, 6));
    setReg64(ctx, 17, reg64(ctx, 7));
    setReg64(ctx, 18, reg64(ctx, 8));
    setReg64(ctx, 6, reg64(ctx, 5));
    setReg(ctx, 5, 1);
    call(rdram, ctx, runtime, 0x2424C8u, {});
    if (reg64(ctx, 2) != 0)
    {
        const uint32_t start = g.ld32(kPacket);
        WRITE128(start & ~0xFu, _mm_set_epi64x(0x0100040404000001ll, 0x1000000Ell));
        uint32_t p = start + 0x10u;
        g.st32(kPacket, p);
        WRITE128(p & ~0xFu, _mm_set_epi64x(0x7C0C800000000000ll, static_cast<int64_t>(0xC000C00020000000ull)));
        // the three vertices, one qword at a time
        for (int v = 0; v < 3; ++v)
            for (uint32_t q = 0; q < 4; ++q)
            {
                const uint32_t to = p + 0x10u * (4u * v + q + 1u);
                g.st32(kPacket, to);
                WRITE128(to & ~0xFu, READ128((vertex[v] + 0x10u * q) & ~0xFu));
            }
        g.st32(kPacket, p + 0xD0u);
        const __m128i last = READ128(0x5C0FE0u);
        WRITE128((p + 0xD0u) & ~0xFu, last);
        ctx->r[2] = last;
        setReg(ctx, 3, p + 0xE0u);
        setReg(ctx, 4, p);
        setReg(ctx, 5, 0x5C0FE0u);
        g.st32(reg(ctx, 28) - 0x6F44u, p + 0xE0u);
        call(rdram, ctx, runtime, 0x242380u, {});
    }
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x30)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x20)], 16);
    std::memcpy(&ctx->r[18], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
