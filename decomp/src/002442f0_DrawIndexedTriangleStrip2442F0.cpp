// 0x2442F0 DrawIndexedTriangleStrip2442F0(handler, data, vertices, indices, count): sends count - 2 triangles (none
// under 3) of an indexed strip: triangle i takes the 64-byte vertices of indices i, i + k and i + (k ^ 3), k
// starting at 1 and flipping between 1 and 2 each triangle (the index pointer moves one halfword a triangle).
// Grants, chunks of 16, tags and closing qwords as vertex_list::sendTriangles (vertex_list.h; 0x2424C8
// LimitedTransferC), but this one stores the pointer past the GIF tag at 0x6B412C itself (the others go through
// gp - 0x6F44, the same word in the game). Registers: s0 the index pointer, s1 vertices, s2 k, s3 triangles left,
// s4 0x5C0F40, s5 data, s6 handler, s7 0x5C0FE0.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
#include <cstring>

PS2X_DECOMP(0x2442F0, DrawIndexedTriangleStrip2442F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    for (int i = 0; i < 8; ++i) // s0 at 0x80 ... s7 at 0x10
        std::memcpy(&rdram[frame.at(0x10u * (8 - i))], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    constexpr uint32_t kPacket = 0x6B412Cu;
    const uint32_t packetGp = reg(ctx, 28) - 0x6F44u;
    const uint64_t handler = reg64(ctx, 4), data = reg64(ctx, 5), count = reg64(ctx, 8);
    const uint32_t vertices = reg(ctx, 6);
    uint32_t index = reg(ctx, 7);
    uint32_t k = 1;
    uint32_t left = count < 3 ? 0u : static_cast<uint32_t>(count) - 2u;
    setReg(ctx, 3, static_cast<uint32_t>(count) - 2u);
    setReg(ctx, 2, 0x5C0000u);
    setReg64(ctx, 8, count < 3);
    setReg64(ctx, 16, reg64(ctx, 7));
    setReg64(ctx, 17, reg64(ctx, 6));
    setReg(ctx, 18, k);
    setReg(ctx, 19, left);
    setReg64(ctx, 21, data);
    setReg64(ctx, 22, handler);
    setReg(ctx, 23, 0x5C0FE0u);
    auto set128 = [&](int n, __m128i v) { std::memcpy(&ctx->r[n], &v, 16); };
    auto read128 = [&](uint32_t addr) { return READ128(addr & ~0xFu); };
    auto put = [&](uint32_t to, __m128i v) { WRITE128(to & ~0xFu, v); };
    auto mult = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    constexpr uint64_t kVifHigh = 0x0100040400000000ull; // t5
    constexpr uint64_t kGifRegs = 0xC000C00020000000ull;

    while (true)
    {
        setReg64(ctx, 4, handler);
        setReg(ctx, 5, left);
        setReg64(ctx, 6, data);
        call(rdram, ctx, runtime, 0x2424C8u, {});
        uint64_t granted = reg64(ctx, 2); // t2
        setReg64(ctx, 10, granted);
        if (granted == 0)
            break;
        setReg(ctx, 2, 0x5C0000u);

        // the constants the chunks use
        set128(12, read128(0x5C0FE0u)); // t4: the qword closing the first chunk
        setReg(ctx, 20, 0x5C0F40u);
        left -= static_cast<uint32_t>(granted);
        setReg(ctx, 19, left);
        setReg(ctx, 25, 0x10);
        setReg(ctx, 24, 0xC);
        setReg(ctx, 15, 0x10000000u);
        setReg(ctx, 14, 0x04000000u);
        setReg64(ctx, 13, kVifHigh);
        do
        {
            const bool small = granted < 17;
            setReg(ctx, 2, small);
            const uint64_t chunk = small ? granted : 16u;
            const uint32_t c = static_cast<uint32_t>(chunk);
            const uint32_t qwords = mult(c, 12u);
            granted = sext(static_cast<uint32_t>(granted) - c);
            setReg64(ctx, 10, granted);
            const uint64_t tagHi = static_cast<uint64_t>(static_cast<uint32_t>(chunk | 0x04000000u)) | kVifHigh;
            const uint64_t tagLo = (static_cast<uint64_t>(qwords) + 2u) | 0x10000000u;
            const uint32_t p = g.ld32(kPacket);
            put(p, _mm_set_epi64x(static_cast<int64_t>(tagHi), static_cast<int64_t>(tagLo)));
            g.st32(kPacket, p + 0x10u);
            const uint64_t nloop = sext(qwords << 16) | 0x7C008000u;
            const uint64_t gifHi = nloop << 32;
            put(p + 0x10u, _mm_set_epi64x(static_cast<int64_t>(gifHi), static_cast<int64_t>(kGifRegs)));
            g.st32(kPacket, p + 0x20u);
            set128(3, _mm_set_epi64x(static_cast<int64_t>(gifHi), static_cast<int64_t>(kGifRegs)));
            setReg64(ctx, 4, nloop);
            setReg64(ctx, 5, kGifRegs);
            uint32_t n = c - 1u;
            setReg(ctx, 9, n);
            setReg(ctx, 2, g.ld32(packetGp)); // read in a delay slot, not used
            if (n != 0xFFFFFFFFu)
            {
                setReg64(ctx, 11, ~0ull);
                // the triangles: the vertices of indices i, i + k, i + (k ^ 3); 4 qwords each
                do
                {
                    const uint32_t other = k ^ 3u;
                    const uint32_t ka = index + (k << 1), kb = index + (other << 1);
                    setReg(ctx, 3, kb);
                    const uint32_t from[3] = {vertices + (static_cast<uint32_t>(g.ld16(index)) << 6),
                                              vertices + (static_cast<uint32_t>(g.ld16(ka)) << 6),
                                              vertices + (static_cast<uint32_t>(g.ld16(kb)) << 6)};
                    const uint32_t to = g.ld32(kPacket);
                    for (uint32_t q = 0; q < 12; ++q)
                    {
                        const __m128i v = read128(from[q / 4] + 0x10u * (q & 3u));
                        set128(2, v);
                        put(to + 0x10u * q, v);
                        g.st32(kPacket, to + 0x10u * (q + 1u));
                    }
                    setReg(ctx, 3, to + 0xB0u);
                    setReg(ctx, 4, to + 0xC0u);
                    setReg(ctx, 5, from[0]);
                    setReg(ctx, 6, from[1]);
                    setReg(ctx, 7, from[2]);
                    setReg(ctx, 8, other);
                    index += 2u;
                    setReg(ctx, 16, index);
                    k = other;
                    setReg(ctx, 18, k);
                    setReg(ctx, 9, --n);
                } while (n != 0xFFFFFFFFu);
            }
            // the closing qword
            const uint32_t end = g.ld32(kPacket);
            __m128i closing;
            std::memcpy(&closing, &ctx->r[12], 16);
            put(end, closing);
            g.st32(kPacket, end + 0x10u);
            setReg(ctx, 2, end + 0x10u);
            set128(12, read128(0x5C0F40u));
        } while (granted != 0);
        call(rdram, ctx, runtime, 0x242380u, {});
    }
    for (int i = 0; i < 8; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(0x10u * (8 - i))], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
