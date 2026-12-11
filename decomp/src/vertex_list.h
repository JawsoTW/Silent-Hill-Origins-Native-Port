// sho decomp 0769 - 0771 (second decomp thread): the vertex list senders 0x242CB8 / 0x242EE0 / 0x243108 share one body
// and differ only in the transfer they ask (0x2423F8 or 0x242460), the count (count2 / 2 or count - 1) and the
// vertex step (0x80, or 0x40 for strips where each vertex reuses the second half of the one before).
//
// sendVertexList(transfer, count, step): repeats while transfer(handler, vertices left, data) grants n > 0: n is
// taken off the count and sent in chunks of at most 16, each chunk at the packet pointer (the word at 0x6B412C; sq,
// low 4 address bits ignored):
//   the tag {0x10000000 | (chunk * 8 + 2), 0x0100040400000000 | 0x04000000 | chunk},
//   the GIF tag {0xC000C00020000000, (chunk << 19 | 0x7C008000) << 32} (the pointer past it goes to gp - 0x6F44,
//   which is 0x6B412C again in the game; the word at 0x6B412C itself still points at this qword),
//   the chunk's vertices (8 qwords each, step bytes apart; the pointer moved on per qword), then the qword at
//   0x5C0FE0 for the first chunk of a grant and 0x5C0F40 for the rest.
// After each grant 0x242380 PacketAddHeader closes the packet. Returns 0 (the last grant).
#pragma once
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
#include <cstring>

namespace vertex_list
{
    inline void sendVertexList(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t transfer,
                               uint32_t count, uint32_t step)
    {
        using namespace ps2x_decomp;
        const ps2x_decomp::Guest g{rdram, ctx, runtime};
        Frame frame(ctx, 0x60);
        static const uint32_t kSave[5] = {0x50, 0x40, 0x30, 0x20, 0x10}; // s0-s4
        for (int i = 0; i < 5; ++i)
            std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
        st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
        constexpr uint32_t kPacket = 0x6B412Cu;
        const uint32_t packetGp = reg(ctx, 28) - 0x6F44u; // the same word as the game reaches it through gp
        const uint64_t handler = reg64(ctx, 4), data = reg64(ctx, 5);
        uint32_t vertex = reg(ctx, 6);
        uint32_t left = count;
        setReg64(ctx, 16, reg64(ctx, 6));
        setReg(ctx, 17, left);
        setReg64(ctx, 18, data);
        setReg64(ctx, 19, handler);
        setReg(ctx, 20, 0x5C0FE0u);
        setReg(ctx, 2, 0x5C0000u);
        auto set128 = [&](int n, __m128i v) { std::memcpy(&ctx->r[n], &v, 16); };
        auto read128 = [&](uint32_t addr) { return READ128(addr & ~0xFu); };
        auto put = [&](uint32_t to, __m128i v) { WRITE128(to & ~0xFu, v); };
        constexpr uint64_t kVifHigh = 0x0100040400000000ull; // t4
        constexpr uint64_t kGifRegs = 0xC000C00020000000ull;
    
        while (true)
        {
            setReg64(ctx, 4, handler);
            setReg(ctx, 5, left);
            setReg64(ctx, 6, data);
            call(rdram, ctx, runtime, transfer, {});
            uint64_t granted = reg64(ctx, 2); // t0
            setReg64(ctx, 8, granted);
            setReg(ctx, 11, 0x7C000000u);
            if (granted == 0)
                break;
    
            // the constants the chunks use
            set128(9, read128(0x5C0FE0u)); // the qword closing the first chunk
            setReg(ctx, 2, 0x5C0000u);
            setReg(ctx, 24, 0x5C0F40u);
            left -= static_cast<uint32_t>(granted);
            setReg(ctx, 17, left);
            setReg(ctx, 15, 0x10);
            setReg(ctx, 14, 0x10000000u);
            setReg(ctx, 13, 0x04000000u);
            setReg64(ctx, 12, kVifHigh);
            setReg(ctx, 11, 0x7C008000u);
            setReg64(ctx, 10, ~0ull);
            do
            {
                const bool small = granted < 17;
                const uint64_t chunk = small ? granted : 16u;
                const uint32_t c = static_cast<uint32_t>(chunk);
                setReg64(ctx, 6, chunk);
                granted = sext(static_cast<uint32_t>(granted) - c);
                setReg64(ctx, 8, granted);
                const uint64_t tagLo = (static_cast<uint64_t>(c << 3) + 2u) | 0x10000000u;
                const uint64_t tagHi = static_cast<uint64_t>(c | 0x04000000u) | kVifHigh;
                setReg64(ctx, 4, tagLo);
                set128(3, _mm_set_epi64x(static_cast<int64_t>(tagHi), static_cast<int64_t>(tagLo)));
                const uint32_t p = g.ld32(kPacket);
                put(p, _mm_set_epi64x(static_cast<int64_t>(tagHi), static_cast<int64_t>(tagLo)));
                g.st32(kPacket, p + 0x10u);
                const uint64_t gifHi = static_cast<uint64_t>(sext(c << 19) | 0x7C008000u) << 32;
                set128(3, _mm_set_epi64x(static_cast<int64_t>(gifHi), static_cast<int64_t>(kGifRegs)));
                setReg64(ctx, 4, kGifRegs);
                put(p + 0x10u, _mm_set_epi64x(static_cast<int64_t>(gifHi), static_cast<int64_t>(kGifRegs)));
                setReg(ctx, 2, p + 0x20u);
                g.st32(packetGp, p + 0x20u);
                uint32_t n = c - 1u;
                setReg(ctx, 6, n);
                if (n != 0xFFFFFFFFu)
                {
                    setReg64(ctx, 7, ~0ull);
                    // the vertices: 8 qwords each
                    do
                    {
                        const uint32_t to = g.ld32(kPacket);
                        for (uint32_t k = 0; k < 8; ++k)
                        {
                            const __m128i q = read128(vertex + 0x10u * k);
                            set128(2, q);
                            put(to + 0x10u * k, q);
                            g.st32(kPacket, to + 0x10u * (k + 1u));
                        }
                        setReg(ctx, 3, to + 0x70u);
                        setReg(ctx, 4, to + 0x80u);
                        setReg(ctx, 5, vertex + 0x40u + step);
                        vertex += step;
                        setReg(ctx, 16, vertex);
                        setReg(ctx, 6, --n);
                    } while (n != 0xFFFFFFFFu);
                }
                // the closing qword
                const uint32_t end = g.ld32(kPacket);
                __m128i closing;
                std::memcpy(&closing, &ctx->r[9], 16);
                put(end, closing);
                g.st32(kPacket, end + 0x10u);
                setReg(ctx, 2, end + 0x10u);
                set128(9, read128(0x5C0F40u));
            } while (granted != 0);
            call(rdram, ctx, runtime, 0x242380u, {});
        }
        for (int i = 0; i < 5; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        ctx->pc = reg(ctx, 31);
    }

    // sendIndexedList(transfer, count, indexStep): the indexed form (0x243B90 / 0x243DD8; handler, data, vertices,
    // indices, count). The same grants, chunks and tags, but each vertex sent is two 64-byte vertices picked by a
    // pair of halfword indices (vertices + i * 64); the index pointer moves on indexStep bytes per vertex (4 for
    // separate pairs, 2 for a strip). The registers are one up from sendVertexList's (s0 indices ... s5 0x5C0FE0,
    // t1 ... t9).
    inline void sendIndexedList(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t transfer,
                                uint32_t count, uint32_t indexStep)
    {
        using namespace ps2x_decomp;
        const Guest g{rdram, ctx, runtime};
        Frame frame(ctx, 0x70);
        static const uint32_t kSave[6] = {0x60, 0x50, 0x40, 0x30, 0x20, 0x10}; // s0-s5
        for (int i = 0; i < 6; ++i)
            std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
        st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
        constexpr uint32_t kPacket = 0x6B412Cu;
        const uint32_t packetGp = reg(ctx, 28) - 0x6F44u; // the same word as the game reaches it through gp
        const uint64_t handler = reg64(ctx, 4), data = reg64(ctx, 5);
        const uint32_t vertices = reg(ctx, 6);
        uint32_t index = reg(ctx, 7);
        uint32_t left = count;
        setReg64(ctx, 16, reg64(ctx, 7));
        setReg64(ctx, 17, reg64(ctx, 6));
        setReg(ctx, 18, left);
        setReg64(ctx, 19, data);
        setReg64(ctx, 20, handler);
        setReg(ctx, 21, 0x5C0FE0u);
        setReg(ctx, 2, 0x5C0000u);
        auto set128 = [&](int n, __m128i v) { std::memcpy(&ctx->r[n], &v, 16); };
        auto read128 = [&](uint32_t addr) { return READ128(addr & ~0xFu); };
        auto put = [&](uint32_t to, __m128i v) { WRITE128(to & ~0xFu, v); };
        constexpr uint64_t kVifHigh = 0x0100040400000000ull; // t5
        constexpr uint64_t kGifRegs = 0xC000C00020000000ull;

        while (true)
        {
            setReg64(ctx, 4, handler);
            setReg(ctx, 5, left);
            setReg64(ctx, 6, data);
            call(rdram, ctx, runtime, transfer, {});
            uint64_t granted = reg64(ctx, 2); // t0
            setReg64(ctx, 8, granted);
            setReg(ctx, 12, 0x7C000000u);
            if (granted == 0)
                break;

            // the constants the chunks use
            set128(10, read128(0x5C0FE0u)); // the qword closing the first chunk
            setReg(ctx, 2, 0x5C0000u);
            setReg(ctx, 25, 0x5C0F40u);
            left -= static_cast<uint32_t>(granted);
            setReg(ctx, 18, left);
            setReg(ctx, 24, 0x10);
            setReg(ctx, 15, 0x10000000u);
            setReg(ctx, 14, 0x04000000u);
            setReg64(ctx, 13, kVifHigh);
            setReg(ctx, 12, 0x7C008000u);
            setReg64(ctx, 11, ~0ull);
            do
            {
                const bool small = granted < 17;
                const uint64_t chunk = small ? granted : 16u;
                const uint32_t c = static_cast<uint32_t>(chunk);
                setReg64(ctx, 7, chunk);
                granted = sext(static_cast<uint32_t>(granted) - c);
                setReg64(ctx, 8, granted);
                const uint64_t tagLo = (static_cast<uint64_t>(c << 3) + 2u) | 0x10000000u;
                const uint64_t tagHi = static_cast<uint64_t>(c | 0x04000000u) | kVifHigh;
                setReg64(ctx, 4, tagLo);
                set128(3, _mm_set_epi64x(static_cast<int64_t>(tagHi), static_cast<int64_t>(tagLo)));
                const uint32_t p = g.ld32(kPacket);
                put(p, _mm_set_epi64x(static_cast<int64_t>(tagHi), static_cast<int64_t>(tagLo)));
                g.st32(kPacket, p + 0x10u);
                const uint64_t gifHi = static_cast<uint64_t>(sext(c << 19) | 0x7C008000u) << 32;
                set128(3, _mm_set_epi64x(static_cast<int64_t>(gifHi), static_cast<int64_t>(kGifRegs)));
                setReg64(ctx, 4, kGifRegs);
                put(p + 0x10u, _mm_set_epi64x(static_cast<int64_t>(gifHi), static_cast<int64_t>(kGifRegs)));
                setReg(ctx, 2, p + 0x20u);
                g.st32(packetGp, p + 0x20u);
                uint32_t n = c - 1u;
                setReg(ctx, 7, n);
                if (n != 0xFFFFFFFFu)
                {
                    setReg64(ctx, 9, ~0ull);
                    // each vertex sent: the two vertices an index pair picks, 4 qwords each
                    do
                    {
                        const uint32_t a = vertices + (static_cast<uint32_t>(g.ld16(index + 0u)) << 6);
                        const uint32_t b = vertices + (static_cast<uint32_t>(g.ld16(index + 2u)) << 6);
                        const uint32_t to = g.ld32(kPacket);
                        for (uint32_t k = 0; k < 8; ++k)
                        {
                            const __m128i q = read128((k < 4 ? a : b) + 0x10u * (k & 3u));
                            set128(2, q);
                            put(to + 0x10u * k, q);
                            g.st32(kPacket, to + 0x10u * (k + 1u));
                        }
                        setReg(ctx, 3, to + 0x70u);
                        setReg(ctx, 4, to + 0x80u);
                        setReg(ctx, 5, a);
                        setReg(ctx, 6, b);
                        index += indexStep;
                        setReg(ctx, 16, index);
                        setReg(ctx, 7, --n);
                    } while (n != 0xFFFFFFFFu);
                }
                // the closing qword
                const uint32_t end = g.ld32(kPacket);
                __m128i closing;
                std::memcpy(&closing, &ctx->r[10], 16);
                put(end, closing);
                g.st32(kPacket, end + 0x10u);
                setReg(ctx, 2, end + 0x10u);
                set128(10, read128(0x5C0F40u));
            } while (granted != 0);
            call(rdram, ctx, runtime, 0x242380u, {});
        }
        for (int i = 0; i < 6; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        ctx->pc = reg(ctx, 31);
    }

    // sendTriangles(count, fan): the triangle senders 0x243330 (a list: count triangles of 3 vertices of 64 bytes,
    // 0xC0 bytes apart) and 0x243888 (a fan: vertex 0 with vertices i + 1 and i + 2, the pointer moving 0x40 per
    // triangle). Grants come from 0x2424C8 LimitedTransferC(handler, triangles left, data); each grant goes out in
    // chunks of at most 16 triangles: the tag {0x10000000 | (chunk * 12 + 2), 0x0100040400000000 | 0x04000000 |
    // chunk}, the GIF tag {0xC000C00020000000, (chunk * 12 << 16 | 0x7C008000) << 32} (its end pointer to gp - 0x6F44
    // as in sendVertexList), the triangles' 12 qwords each and the closing qword (0x5C0FE0 first, then 0x5C0F40);
    // 0x242380 PacketAddHeader after each grant. The fan keeps vertex 0 in s0, so its other s registers are one up.
    // The caller has set v0 / v1 / a3 (and lo / hi) as its own entry code leaves them.
    inline void sendTriangles(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t count, bool fan)
    {
        using namespace ps2x_decomp;
        const Guest g{rdram, ctx, runtime};
        Frame frame(ctx, fan ? 0x70 : 0x60);
        const int saved = fan ? 6 : 5;
        for (int i = 0; i < saved; ++i)
            std::memcpy(&rdram[frame.at(0x10u * (saved - i))], &ctx->r[16 + i], 16);
        st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
        constexpr uint32_t kPacket = 0x6B412Cu;
        const uint32_t packetGp = reg(ctx, 28) - 0x6F44u; // the same word as the game reaches it through gp
        const uint64_t handler = reg64(ctx, 4), data = reg64(ctx, 5);
        const uint32_t first = reg(ctx, 6);
        uint32_t vertex = first;
        uint32_t left = count;
        // s registers: (fan: s0 vertex 0) then the vertex pointer, count, data, handler, 0x5C0FE0
        const int sv = fan ? 17 : 16;
        if (fan)
            setReg64(ctx, 16, reg64(ctx, 6));
        setReg64(ctx, sv, reg64(ctx, 6));
        setReg(ctx, sv + 1, left);
        setReg64(ctx, sv + 2, data);
        setReg64(ctx, sv + 3, handler);
        setReg(ctx, sv + 4, 0x5C0FE0u);
        auto set128 = [&](int n, __m128i v) { std::memcpy(&ctx->r[n], &v, 16); };
        auto read128 = [&](uint32_t addr) { return READ128(addr & ~0xFu); };
        auto put = [&](uint32_t to, __m128i v) { WRITE128(to & ~0xFu, v); };
        auto mult = [&](uint32_t x, uint32_t y) {
            const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
            ctx->lo = sext(static_cast<uint32_t>(p));
            ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
            return static_cast<uint32_t>(p);
        };
        constexpr uint64_t kVifHigh = 0x0100040400000000ull; // t4
        constexpr uint64_t kGifRegs = 0xC000C00020000000ull;

        while (true)
        {
            setReg64(ctx, 4, handler);
            setReg(ctx, 5, left);
            setReg64(ctx, 6, data);
            call(rdram, ctx, runtime, 0x2424C8u, {});
            uint64_t granted = reg64(ctx, 2); // a3
            setReg64(ctx, 7, granted);
            if (granted == 0)
                break;
            setReg(ctx, 2, 0x5C0000u);

            // the constants the chunks use
            set128(9, read128(0x5C0FE0u)); // t1: the qword closing the first chunk
            setReg(ctx, 25, 0x5C0F40u);
            left -= static_cast<uint32_t>(granted);
            setReg(ctx, sv + 1, left);
            setReg(ctx, 24, 0x10);
            setReg(ctx, 15, 0xC);
            setReg(ctx, 14, 0x10000000u);
            setReg(ctx, 13, 0x04000000u);
            setReg64(ctx, 12, kVifHigh);
            setReg(ctx, 11, 0x7C008000u);
            setReg64(ctx, 10, ~0ull);
            do
            {
                const bool small = granted < 17;
                setReg(ctx, 2, small);
                const uint64_t chunk = small ? granted : 16u;
                const uint32_t c = static_cast<uint32_t>(chunk);
                const uint32_t qwords = mult(c, 12u);
                granted = sext(static_cast<uint32_t>(granted) - c);
                setReg64(ctx, 7, granted);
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
                setReg(ctx, 6, n);
                if (n != 0xFFFFFFFFu)
                {
                    setReg64(ctx, 8, ~0ull);
                    // the triangles: 12 qwords each
                    do
                    {
                        const uint32_t to = g.ld32(kPacket);
                        for (uint32_t k = 0; k < 12; ++k)
                        {
                            const uint32_t from = fan ? (k < 4 ? first + 0x10u * k : vertex + 0x40u + 0x10u * (k - 4u))
                                                      : vertex + 0x10u * k;
                            const __m128i q = read128(from);
                            set128(2, q);
                            put(to + 0x10u * k, q);
                            g.st32(kPacket, to + 0x10u * (k + 1u));
                        }
                        setReg(ctx, 3, to + 0xB0u);
                        setReg(ctx, 4, to + 0xC0u);
                        const uint32_t step = fan ? 0x40u : 0xC0u;
                        setReg(ctx, 5, vertex + 0x80u + step);
                        vertex += step;
                        setReg(ctx, sv, vertex);
                        setReg(ctx, 6, --n);
                    } while (n != 0xFFFFFFFFu);
                }
                // the closing qword
                const uint32_t end = g.ld32(kPacket);
                __m128i closing;
                std::memcpy(&closing, &ctx->r[9], 16);
                put(end, closing);
                g.st32(kPacket, end + 0x10u);
                setReg(ctx, 2, end + 0x10u);
                set128(9, read128(0x5C0F40u));
            } while (granted != 0);
            call(rdram, ctx, runtime, 0x242380u, {});
        }
        for (int i = 0; i < saved; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(0x10u * (saved - i))], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        ctx->pc = reg(ctx, 31);
    }
}
