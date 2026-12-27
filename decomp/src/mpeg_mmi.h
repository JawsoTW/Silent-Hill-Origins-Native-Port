// The EE multimedia (MMI) operations that the game's MPEG picture helpers (0x300798-0x3017B0, batch 1115) use, on
// 128-bit values kept as 16 bytes (byte 0 = the lowest). Each helper is named after the instruction it stands for.
#pragma once
#include "ps2x_decomp.h"
#include <cstdint>
#include <cstring>

namespace mpeg_mmi
{
    struct Quad
    {
        uint8_t b[16] = {};
        int16_t h(int i) const { return static_cast<int16_t>(b[2 * i] | (b[2 * i + 1] << 8)); }
        void setH(int i, int v)
        {
            b[2 * i] = static_cast<uint8_t>(v);
            b[2 * i + 1] = static_cast<uint8_t>(v >> 8);
        }
    };

    // lq / sq: the low four address bits are ignored; scratchpad and registers go through the runtime
    inline Quad lq(const ps2x_decomp::Guest &g, uint32_t addr)
    {
        addr &= ~0xFu;
        Quad q;
        if (PS2Runtime::isSpecialAddress(addr))
        {
            const __m128i v = g.runtime->Load128(g.rdram, g.ctx, addr);
            std::memcpy(q.b, &v, 16);
        }
        else
            std::memcpy(q.b, g.rdram + (ps2xRamOff9711(addr)), 16);
        return q;
    }
    inline void sq(const ps2x_decomp::Guest &g, uint32_t addr, const Quad &q)
    {
        addr &= ~0xFu;
        if (PS2Runtime::isSpecialAddress(addr))
        {
            __m128i v;
            std::memcpy(&v, q.b, 16);
            g.runtime->Store128(g.rdram, g.ctx, addr, v);
        }
        else
            std::memcpy(g.rdram + (ps2xRamOff9711(addr)), q.b, 16);
    }
    // ld a; ld b; pcpyld: the eight bytes at a low, the eight at b high
    inline Quad ldPair(const ps2x_decomp::Guest &g, uint32_t a, uint32_t b)
    {
        Quad q;
        const uint64_t lo = g.ld64(a), hi = g.ld64(b);
        std::memcpy(q.b, &lo, 8);
        std::memcpy(q.b + 8, &hi, 8);
        return q;
    }
    // mtsab x, 0: the shift register holds (x & 15) bytes (as bits); qfsrv rd, hi, lo then takes 16 bytes of hi:lo
    // from that byte on
    inline uint32_t mtsab(R5900Context *ctx, uint32_t x)
    {
        ctx->sa = (x & 0xFu) << 3;
        return x & 0xFu;
    }
    inline Quad qfsrv(const Quad &hi, const Quad &lo, uint32_t bytes)
    {
        Quad q;
        for (uint32_t i = 0; i < 16; ++i)
            q.b[i] = i + bytes < 16 ? lo.b[i + bytes] : hi.b[i + bytes - 16];
        return q;
    }
    // pextlb / pextub rd, zero, x: the low / high eight bytes of x, each widened to a halfword
    inline Quad pextlb(const Quad &x)
    {
        Quad q;
        for (int i = 0; i < 8; ++i)
            q.setH(i, x.b[i]);
        return q;
    }
    inline Quad pextub(const Quad &x)
    {
        Quad q;
        for (int i = 0; i < 8; ++i)
            q.setH(i, x.b[8 + i]);
        return q;
    }
    // paddh (wraps), psrlh (logical), pminh / pmaxh (signed)
    inline Quad paddh(const Quad &x, const Quad &y)
    {
        Quad q;
        for (int i = 0; i < 8; ++i)
            q.setH(i, x.h(i) + y.h(i));
        return q;
    }
    inline Quad psrlh(const Quad &x, int n)
    {
        Quad q;
        for (int i = 0; i < 8; ++i)
            q.setH(i, static_cast<uint16_t>(x.h(i)) >> n);
        return q;
    }
    inline Quad pminh(const Quad &x, const Quad &y)
    {
        Quad q;
        for (int i = 0; i < 8; ++i)
            q.setH(i, x.h(i) < y.h(i) ? x.h(i) : y.h(i));
        return q;
    }
    inline Quad pmaxh(const Quad &x, const Quad &y)
    {
        Quad q;
        for (int i = 0; i < 8; ++i)
            q.setH(i, x.h(i) > y.h(i) ? x.h(i) : y.h(i));
        return q;
    }
    // pcgth t, x, zero; psrlh t, t, 15: 1 in each halfword of x above 0 (as a signed number), else 0
    inline Quad positiveBits(const Quad &x)
    {
        Quad q;
        for (int i = 0; i < 8; ++i)
            q.setH(i, x.h(i) > 0 ? 1 : 0);
        return q;
    }
    // ppacb rd, hi, lo: the low byte of each halfword, lo's eight bytes then hi's
    inline Quad ppacb(const Quad &hi, const Quad &lo)
    {
        Quad q;
        for (int i = 0; i < 8; ++i)
        {
            q.b[i] = lo.b[2 * i];
            q.b[8 + i] = hi.b[2 * i];
        }
        return q;
    }
    // the same value in every halfword (pnor zero, zero; psrlh 15 is 1; psllh 1 more is 2)
    inline Quad halves(int v)
    {
        Quad q;
        for (int i = 0; i < 8; ++i)
            q.setH(i, v);
        return q;
    }

    // The motion block all the put / average helpers take (a0): where to write, the byte offset into the source
    // rows, the row counts of the two parts, the source row stride (the destination steps twice that: halfwords),
    // and the two sources (the second holds the bytes that follow the first's 16, or for chroma the Cr rows)
    struct Motion
    {
        uint32_t dst, offset;
        int32_t rows, rows2;
        uint32_t stride, src, src2;
        Motion(const ps2x_decomp::Guest &g, uint32_t m)
            : dst(g.ld32(m)), offset(g.ld32(m + 4)), rows(static_cast<int32_t>(g.ld32(m + 8))),
              rows2(static_cast<int32_t>(g.ld32(m + 0xC))), stride(g.ld32(m + 0x10)), src(g.ld32(m + 0x14)),
              src2(g.ld32(m + 0x18))
        {
        }
    };
} // namespace mpeg_mmi
