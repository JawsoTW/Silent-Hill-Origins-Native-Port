// 0x2435C8 DrawTriangleStrip2435C8(handler, data, vertices, count): sends count - 2 triangles (none under 3) of a
// strip of 64-byte vertices: triangle i is vertex i with vertices i + k and i + (k ^ 3), k starting at 1 and
// flipping between 1 and 2 each triangle (so every other triangle keeps the winding). Grants, chunks of 16, tags and
// closing qwords as vertex_list::sendTriangles (vertex_list.h; 0x2424C8 LimitedTransferC), with its own register
// use: s0 the vertex, s1 k, s2 triangles left, s3 16, s4 0x5C0F40, s5 data, s6 handler, s7 0x5C0FE0.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
#include <cstring>

PS2X_DECOMP(0x2435C8, DrawTriangleStrip2435C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    for (int i = 0; i < 8; ++i) // s0 at 0x80 ... s7 at 0x10
        std::memcpy(&rdram[frame.at(0x10u * (8 - i))], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    constexpr uint32_t kPacket = 0x6B412Cu;
    const uint32_t packetGp = reg(ctx, 28) - 0x6F44u; // the same word as the game reaches it through gp
    const uint64_t handler = reg64(ctx, 4), data = reg64(ctx, 5), count = reg64(ctx, 7);
    uint32_t vertex = reg(ctx, 6);
    uint32_t k = 1;
    uint32_t left = count < 3 ? 0u : static_cast<uint32_t>(count) - 2u;
    setReg(ctx, 3, static_cast<uint32_t>(count) - 2u);
    setReg(ctx, 2, 0x5C0000u);
    setReg64(ctx, 7, count < 3);
    setReg64(ctx, 16, reg64(ctx, 6));
    setReg(ctx, 17, k);
    setReg(ctx, 18, left);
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
    constexpr uint64_t kVifHigh = 0x0100040400000000ull; // t6
    constexpr uint64_t kGifRegs = 0xC000C00020000000ull;

    while (true)
    {
        setReg64(ctx, 4, handler);
        setReg(ctx, 5, left);
        setReg64(ctx, 6, data);
        call(rdram, ctx, runtime, 0x2424C8u, {});
        uint64_t granted = reg64(ctx, 2); // t1
        setReg64(ctx, 9, granted);
        if (granted == 0)
            break;
        setReg(ctx, 2, 0x5C0000u);

        // the constants the chunks use
        set128(11, read128(0x5C0FE0u)); // t3: the qword closing the first chunk
        setReg(ctx, 20, 0x5C0F40u);
        left -= static_cast<uint32_t>(granted);
        setReg(ctx, 18, left);
        setReg(ctx, 19, 0x10);
        setReg(ctx, 25, 0xC);
        setReg(ctx, 24, 0x10000000u);
        setReg(ctx, 15, 0x04000000u);
        setReg64(ctx, 14, kVifHigh);
        setReg(ctx, 13, 0x7C008000u);
        setReg64(ctx, 12, ~0ull);
        do
        {
            const bool small = granted < 17;
            setReg(ctx, 2, small);
            const uint64_t chunk = small ? granted : 16u;
            const uint32_t c = static_cast<uint32_t>(chunk);
            const uint32_t qwords = mult(c, 12u);
            granted = sext(static_cast<uint32_t>(granted) - c);
            setReg64(ctx, 9, granted);
            const uint64_t tagHi = static_cast<uint64_t>(static_cast<uint32_t>(chunk | 0x04000000u)) | kVifHigh;
            const uint64_t tagLo = (static_cast<uint64_t>(qwords) + 2u) | 0x10000000u;
            const uint32_t p = g.ld32(kPacket);
            put(p, _mm_set_epi64x(static_cast<int64_t>(tagHi), static_cast<int64_t>(tagLo)));
            g.st32(kPacket, p + 0x10u);
            const uint64_t nloop = sext(qwords << 16) | 0x7C008000u;
            const uint64_t gifHi = nloop << 32;
            put(p + 0x10u, _mm_set_epi64x(static_cast<int64_t>(gifHi), static_cast<int64_t>(kGifRegs)));
            set128(3, _mm_set_epi64x(static_cast<int64_t>(gifHi), static_cast<int64_t>(kGifRegs)));
            setReg64(ctx, 4, nloop);
            setReg64(ctx, 5, gifHi);
            setReg(ctx, 2, p + 0x20u);
            g.st32(packetGp, p + 0x20u);
            uint32_t n = c - 1u;
            setReg(ctx, 8, n);
            if (n != 0xFFFFFFFFu)
            {
                setReg64(ctx, 10, ~0ull);
                // the triangles: vertex, vertex + k, vertex + (k ^ 3); 4 qwords each
                do
                {
                    const uint32_t other = k ^ 3u;
                    const uint32_t a = vertex + (k << 6), b = vertex + (other << 6);
                    const uint32_t to = g.ld32(kPacket);
                    const uint32_t from[3] = {vertex, a, b};
                    for (uint32_t q = 0; q < 12; ++q)
                    {
                        const __m128i v = read128(from[q / 4] + 0x10u * (q & 3u));
                        set128(2, v);
                        put(to + 0x10u * q, v);
                        g.st32(kPacket, to + 0x10u * (q + 1u));
                    }
                    setReg(ctx, 3, to + 0xB0u);
                    setReg(ctx, 4, to + 0xC0u);
                    setReg(ctx, 5, a);
                    setReg(ctx, 6, b);
                    setReg(ctx, 7, other);
                    vertex += 0x40u;
                    setReg(ctx, 16, vertex);
                    k = other;
                    setReg(ctx, 17, k);
                    setReg(ctx, 8, --n);
                } while (n != 0xFFFFFFFFu);
            }
            // the closing qword
            const uint32_t end = g.ld32(kPacket);
            __m128i closing;
            std::memcpy(&closing, &ctx->r[11], 16);
            put(end, closing);
            g.st32(kPacket, end + 0x10u);
            setReg(ctx, 2, end + 0x10u);
            set128(11, read128(0x5C0F40u));
        } while (granted != 0);
        call(rdram, ctx, runtime, 0x242380u, {});
    }
    for (int i = 0; i < 8; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(0x10u * (8 - i))], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
