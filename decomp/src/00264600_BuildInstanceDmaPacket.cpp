// 0x264600 BuildInstanceDmaPacket(instance): writes an instance's DMA chain (a leaf; returns 1). The instance has
// its pipeline description D (+4; entries of 8 bytes at D+0x20, flags bit 0 = used, 0x2000 = sent by value, the top
// byte the VIF unpack command), a flags word (*(+0xC), bits 9 = per-vertex batch sizes from D+0xB9), the entry
// count beyond 10 (+0x24, nonzero picks the second address table) and the batch block B (**(+0x30) + 0x18: the
// packet +8, the vertex total +0xC, vertices per batch +0x18, the batch count +0x1C, batches per chain +0x20, the
// per-entry address tables +0x98 / +0x9C and unpack addresses +0xA6, 0x18 apart). For each batch (its vertex count
// t3, the last one gets the rest): every "per chain" batches a CNT tag (the first or with D+0xB4 clear also a VIF
// flush qword); each referenced entry a REF tag + unpack, each by-value entry (jump table 0x6AB960 by index:
// 0..5, 10, 11) an inline unpack header followed by its space and a zero qword; then the batch's MSCAL / MSCNT
// (0x15 / 0x17 << 24) word. Last the chain's closing tag and RET.
// 0xC0-byte frame: D +0, per chain +4, vertex total +8, its batch size +0xC, the unpack word +0x10, the next batch
// +0x18, the address table +0x20, fp +0x30, s7 +0x40, s6..s0 +0x50..+0xB0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x264600, BuildInstanceDmaPacket, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint64_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(v)))); };
    const auto mult = [&](uint64_t a, uint64_t b) { // mult: lo / hi = the 64-bit product, returns lo
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sx(static_cast<uint64_t>(p));
        ctx->hi = sx(static_cast<uint64_t>(p) >> 32);
        return ctx->lo;
    };
    const auto sq = [&](uint32_t addr, uint64_t lo, uint64_t hi) {
        g.st64(addr, lo);
        g.st64(addr + 8u, hi);
    };
    const uint32_t inst = reg(ctx, 4); // s6
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const uint32_t sp = reg(ctx, 29) - 0xC0u;
    const int slotOf[9] = {0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const auto hiHalf = [&](int r) { uint64_t w[2]; std::memcpy(w, &ctx->r[r], 16); return w[1]; };
    // registers that survive to the return
    uint64_t a1 = reg64(ctx, 5), a1hi = hiHalf(5), a2 = reg64(ctx, 6), t0 = reg64(ctx, 8),
             t2 = reg64(ctx, 10), t3 = reg64(ctx, 11), t4 = reg64(ctx, 12), t5 = reg64(ctx, 13), t8 = reg64(ctx, 24),
             t9 = reg64(ctx, 25);
    const uint64_t closeTag = ((0x8800ull << 32) | 0x8800u) << 13;

    const uint32_t D = g.ld32(inst + 4u);
    g.st32(sp, D);
    const uint32_t unpackMode = g.ld8(D + 0xB6u); // s3
    const uint32_t B = g.ld32(g.ld32(inst + 0x30u)) + 0x18u; // t6
    const uint32_t vertexTotal = g.ld32(B + 0xCu);
    const uint32_t perChain = g.ld32(B + 0x20u);
    a1 = sx(perChain);
    g.st32(sp + 4u, perChain);
    uint32_t t1 = g.ld32(B + 8u); // the write position
    if (g.ld32(g.ld32(inst + 0xCu)) & 9u)
    {
        const uint32_t extra = g.ld8(D + 0xB9u), batches = g.ld32(B + 0x1Cu);
        // mtlo / madd: the accumulator keeps hi
        const uint64_t acc = (static_cast<uint64_t>(static_cast<uint32_t>(ctx->hi)) << 32) | vertexTotal;
        const int64_t r = static_cast<int64_t>(acc + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(extra)) * static_cast<int32_t>(batches - 1u)));
        ctx->lo = sx(static_cast<uint64_t>(r));
        ctx->hi = sx(static_cast<uint64_t>(r) >> 32);
        g.st32(sp + 0xCu, extra);
        g.st32(sp + 8u, static_cast<uint32_t>(ctx->lo));
    }
    else
    {
        a1 = g.ld8(D + 0x1F1u);
        g.st32(sp + 8u, vertexTotal);
        g.st32(sp + 0xCu, static_cast<uint32_t>(a1));
    }
    uint32_t tag = t1; // s4: where the current tag goes
    bool tagHalfWritten = false; // s1: the tag's low half written, the next by-value header reads it back
    uint32_t batch = 0; // s5
    const auto entryCount = [&]() { return static_cast<int32_t>(g.ld32(inst + 0x24u) + 0xAu); };
    if (static_cast<int32_t>(g.ld32(B + 0x1Cu)) > 0)
    {
        do
        {
            // this batch's vertices: the last batch gets the rest
            if (static_cast<int32_t>(batch) < static_cast<int32_t>(g.ld32(B + 0x1Cu) - 1u))
                t3 = sx(g.ld32(B + 0x18u));
            else
                t3 = sx(g.ld32(sp + 8u) - static_cast<uint32_t>(mult(g.ld32(B + 0x1Cu) - 1u, g.ld32(B + 0x18u))));
            const uint32_t per = g.ld32(sp + 4u);
            ctx->lo = sx(batch / per);
            ctx->hi = sx(batch % per);
            if (batch % per == 0) // a new chain: its CNT tag (and the flush before the first)
            {
                const uint64_t cnt = sx(sx(static_cast<uint64_t>(static_cast<int32_t>(t1 - tag) >> 4)) - 1u) | 0x10000000u;
                const uint64_t flush = batch != 0 ? 0 : closeTag;
                a1 = cnt;
                a1hi = flush;
                if (g.ld8(D + 0xB4u) == 0 || batch == 0)
                {
                    sq(tag, cnt, flush);
                    tag = t1;
                    t1 = tag + 0x10u;
                }
                else
                {
                    g.st64(tag, cnt);
                    tagHalfWritten = true;
                    tag = t1;
                }
            }
            g.st32(sp + 0x18u, batch + 1u);
            t5 = 0;
            // the referenced entries: a REF tag to their data, then a CNT tag
            if (entryCount() > 0)
            {
                const uint64_t unpackWord = unpackMode | 0x01000100u;
                g.st64(sp + 0x10u, unpackWord);
                g.st32(sp + 0x20u, B + 0x98u);
                t8 = t9 = sx(D + 0x20u);
                for (; static_cast<int32_t>(t5) < entryCount(); ++t5, t8 = sx(t8 + 8u), t9 = sx(t9 + 8u))
                {
                    const uint32_t e = static_cast<uint32_t>(t5), word = g.ld32(static_cast<uint32_t>(t8));
                    if ((word & 1u) == 0 || (word & 0x2000u) != 0)
                        continue;
                    switch (word >> 24) // components of the unpack
                    {
                    case 0x60: case 0x65: case 0x6E: t2 = 1; break;
                    case 0x64: case 0x6D: t2 = 2; break;
                    case 0x68: t2 = 3; break;
                    default: t2 = 4; break;
                    }
                    const uint32_t table = g.ld32(sp + 0x20u) + (g.ld32(inst + 0x24u) != 0 ? 4u : 0u);
                    t4 = sx(g.ld32(table + e * 0x18u));
                    const uint64_t words = mult(t3, t2); // a2
                    const uint32_t step = g.ld32(B + 0x18u) - g.ld32(sp + 0xCu); // a1
                    t0 = g.ld8(B + e * 0x18u + 0xA6u);
                    const uint64_t rowBytes = mult(batch, sx(static_cast<uint32_t>(t2) << 2)); // v0
                    const uint64_t rounded = sx(words + 3u); // a3
                    uint64_t pad = sx(sx((rounded & sx(0xFFFFFFFCu)) - words) - 1u); // v1
                    uint64_t qwc = sx(static_cast<uint64_t>(static_cast<int32_t>(rounded) >> 2));
                    const uint64_t offset = mult(rowBytes, sx(step)); // v0
                    pad = sx(pad + t2);
                    const int32_t padQ = static_cast<int32_t>(pad) / static_cast<int32_t>(t2);
                    ctx->lo = sx(static_cast<uint32_t>(padQ));
                    ctx->hi = sx(static_cast<uint32_t>(static_cast<int32_t>(pad) % static_cast<int32_t>(t2)));
                    const uint64_t vif = (((sx(g.ld32(static_cast<uint32_t>(t9))) & 0xFFFFFFFFFF004000ull) | 0x8000u) & 0xFFFFFFFFu) | t0;
                    a2 = sx(g.ld32(B + 8u) + (static_cast<uint32_t>(t4) << 4));
                    const uint64_t address = ((offset & 0xFFFFFFFFu) + a2) << 32;
                    qwc = (qwc | 0x30000000u) | address;
                    const uint64_t num = sx(sx(t3 + static_cast<uint64_t>(padQ)) << 16);
                    const uint64_t hi = ((num | vif) << 32) | g.ld64(sp + 0x10u);
                    sq(tag, qwc, hi);
                    a1 = 0x10000000u;
                    a1hi = 0;
                    sq(t1, 0x10000000u, 0);
                    tag = t1 + 0x10u;
                    t1 = tag + 0x10u;
                }
            }
            // the by-value entries: an unpack header in the tag's upper half, their space, a zero qword
            const int32_t count = entryCount();
            t5 = 0;
            for (; count > 0 && static_cast<int32_t>(t5) < entryCount(); ++t5)
            {
                const uint32_t e = static_cast<uint32_t>(t5), word = g.ld32(g.ld32(sp) + e * 8u + 0x20u);
                if ((word & 1u) == 0 || (word & 0x2000u) == 0 || e >= 0xCu)
                    continue;
                static const int kCase[12] = {0, 1, 2, 1, 4, 5, -1, -1, -1, -1, 10, 11}; // 0x6AB960 (1 and 3 alike)
                if (kCase[e] < 0)
                    continue;
                uint64_t lo;
                if (tagHalfWritten)
                {
                    lo = g.ld64(t1);
                    tagHalfWritten = false;
                }
                else
                    lo = 0xA000ull << 43;
                const uint32_t n = static_cast<uint32_t>(t3);
                const uint64_t mode = unpackMode | 0x01000100u;
                const auto header = [&](uint32_t cmd) {
                    a2 = sx(static_cast<uint32_t>(mult(t5, 0x18)) + B);
                    return (static_cast<uint64_t>((n << 16) | cmd | g.ld8(static_cast<uint32_t>(a2) + 0xA6u)) << 32) | mode;
                };
                uint32_t size;
                uint64_t hi;
                switch (kCase[e])
                {
                case 0: hi = header(0x68008000u); size = static_cast<uint32_t>((static_cast<int32_t>(n * 3u + 3u) >> 2) << 4); break;
                case 1:
                    a2 = sx(n << 4);
                    hi = (static_cast<uint64_t>((n << 16) | 0x6C008000u | g.ld8(static_cast<uint32_t>(mult(t5, 0x18)) + B + 0xA6u)) << 32) | mode;
                    size = n << 4;
                    break;
                case 2: hi = header(0x64008000u); size = static_cast<uint32_t>((static_cast<int32_t>(n * 2u + 3u) >> 2) << 4); break;
                case 4: hi = header(0x6E00C000u); size = static_cast<uint32_t>((static_cast<int32_t>(n + 3u) >> 2) << 4); break;
                case 5: hi = header(0x6A008000u); size = static_cast<uint32_t>((static_cast<int32_t>(n * 3u + 0xFu) >> 4) << 4); break;
                case 10:
                    hi = (static_cast<uint64_t>(static_cast<uint32_t>(mult(t3, unpackMode)) | (n << 16) | 0x68008000u) << 32) | 0x01000404u;
                    size = static_cast<uint32_t>((static_cast<int32_t>(n * 3u + 3u) >> 2) << 4);
                    break;
                default: // 11
                    hi = (static_cast<uint64_t>((static_cast<uint32_t>(mult(unpackMode, t3)) + n) | (n << 16) | 0x6A008000u) << 32) | 0x01000404u;
                    size = static_cast<uint32_t>((static_cast<int32_t>(n * 3u + 0xFu) >> 4) << 4);
                    break;
                }
                a1 = lo;
                a1hi = hi;
                sq(t1, lo, hi);
                t1 += size;
                sq(t1, 0, 0);
                t1 += 0x10u;
            }
            // the batch's microprogram call: MSCAL for the first, MSCNT after
            const uint64_t mscal = (batch == 0 ? 0xA800ull : 0xB800ull) << 45;
            const uint64_t end = (t3 | 0x04000000u) | mscal;
            a1 = end;
            a1hi = 0;
            sq(t1, end, 0);
            t1 += 0x10u;
            batch = g.ld32(sp + 0x18u);
        } while (static_cast<int32_t>(batch) < static_cast<int32_t>(g.ld32(B + 0x1Cu)));
    }
    // the chain's last tag (RET) and the closing words
    const uint64_t qwc = sx(sx(static_cast<uint64_t>(static_cast<int32_t>(t1 - tag) >> 4)) - 1u);
    g.st64(t1 - 8u, closeTag);
    const uint64_t ret = qwc | 0x60000000u;
    g.st64(tag, ret);
    if (g.ld8(g.ld32(sp) + 0xB4u) == 0)
        g.st64(tag + 8u, 0);
    // the registers as the game leaves them
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 2, 1);
    setReg64(ctx, 3, sx(g.ld32(sp)));
    setReg64(ctx, 4, closeTag);
    const uint64_t a1Full[2] = {a1, a1hi}, zero[2] = {0, 0};
    std::memcpy(&ctx->r[5], a1Full, 16);
    setReg64(ctx, 6, a2);
    setReg64(ctx, 7, ret);
    setReg64(ctx, 8, t0);
    setReg64(ctx, 9, sx(t1));
    setReg64(ctx, 10, t2);
    setReg64(ctx, 11, t3);
    setReg64(ctx, 12, t4);
    setReg64(ctx, 13, t5);
    setReg64(ctx, 14, sx(B));
    std::memcpy(&ctx->r[15], zero, 16); // t7 = pcpyld of zeroes
    setReg64(ctx, 24, t8);
    setReg64(ctx, 25, t9);
    retVoid(ctx);
}
