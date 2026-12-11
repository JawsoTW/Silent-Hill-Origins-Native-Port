// 0x2638B8 SetupPacketLayout2638B8(object) (the PS2 pipeline's per-object packet layout): from the 12 attribute
// descriptors at +0x20 (8 bytes each, flags at +0; bit 0 = present, 0x2000 = in the batch, 0x10 = kept without data)
// works out two layout blocks, +0x1F0 and +0xB8. First the vertex sizes: +0x1F0 = 12 / 4, +0xB8 = 4, +0xB9 = 2 / 1 /
// 0 by +0xB0's flags, +0x1F1 = 0; descriptors 10 and 11 are set to 0x68002001 / 0x6E002001. The descriptors with
// bit 0 or 0x10 among the first 10 must number +0xB6 (else 0); +0xB4 = 1 when every present one has 0x2000.
// For each block (+0 stride, +1 skip, +4 budget): with +0xB4 set, batch = budget / count / stride * stride (at least
// the stride, else 0) and a second batch from budget / (count + 2), and +0xC / +0x14 = 0xFFFF / their sizes in
// quadwords; without it, batch = (budget / count - skip) / stride * stride + skip (at least stride + skip, else 0),
// the second likewise from count + 2, and +0xC = +0x14 = 1. Then +8 / +0x10 are the batches, and for the first 10
// (and then all 12) descriptors each present attribute's entry (+0x18 + 0x18 i) gets its number (+0x2E), batch
// (+0x18 / +0x1C), quadword offset (+0x20 / +0x24) and the running size of the packet header (+0x28 / +0x2A), the
// sizes coming from each attribute's packing (12 / 8 / 6 / 4 / 2 / 1.5 bytes per vertex by its slot; slots 6-9 of the
// second pass take one quadword). The divisions copy the game's own breaks (break 7 when count is 0 or a size is 0).
// PS2RECOMP-QUIRK: a division by 0 gives lo = -1 (or 1 for a negative dividend) as PS2Recomp does and goes on after
// handleBreak; on the PS2 the break 7 traps (only where the game checks), the other divisions by 0 are undefined.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x2638B8, SetupPacketLayout2638B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    std::memcpy(&rdram[frame.at(0x00)], &ctx->r[17], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[16], 16);
    auto finish = [&](uint32_t v)
    {
        std::memcpy(&ctx->r[16], &rdram[frame.at(0x10)], 16);
        std::memcpy(&ctx->r[17], &rdram[frame.at(0x00)], 16);
        ret(ctx, v);
    };
    // the EE's divu / div as PS2Recomp gives them (lo only; hi is not used)
    auto divu = [](uint32_t a, uint32_t b) { return b != 0 ? a / b : 0xFFFFFFFFu; };
    auto divs = [](int32_t a, int32_t b) -> int32_t
    {
        if (b == 0)
            return a < 0 ? 1 : -1;
        if (b == -1 && a == INT32_MIN)
            return INT32_MIN;
        return a / b;
    };
    auto brk = [&]() { runtime->handleBreak(rdram, ctx); }; // break 0, 7
    auto mul = [](uint32_t a, uint32_t b) { return static_cast<uint32_t>(static_cast<int32_t>(a) * static_cast<int64_t>(static_cast<int32_t>(b))); };
    auto sra = [](uint32_t v, int n) { return static_cast<uint32_t>(static_cast<int32_t>(v) >> n); };
    // bytes per vertex by slot, in quadword units the game's way
    auto twelve = [&](uint32_t n) { return sra(n * 3u + 3u, 2); };    // 3 words
    auto two = [&](uint32_t n) { return sra(n * 2u + 3u, 2); };       // 2 words
    auto quarter = [&](uint32_t n) { return sra(n + 3u, 2); };        // 1 word
    auto sixteenth = [&](uint32_t n) { return sra(n * 3u + 15u, 4); }; // 3 halfwords

    const uint32_t o = reg(ctx, 4);
    const uint32_t flags = g.ld32(o + 0xB0u);
    if ((flags & 1u) != 0 || (flags & 0xFFu) == 0)
    {
        g.st8(o + 0x1F0u, 0xC);
        g.st8(o + 0xB8u, 4);
        g.st8(o + 0xB9u, 2);
        g.st8(o + 0x1F1u, 0);
    }
    else if ((flags & 0xCu) != 0)
    {
        g.st8(o + 0xB9u, 1);
        g.st8(o + 0xB8u, 4);
        g.st8(o + 0x1F0u, 4);
        g.st8(o + 0x1F1u, 0);
    }
    else
    {
        g.st8(o + 0x1F1u, 0);
        g.st8(o + 0xB8u, 4);
        g.st8(o + 0x1F0u, 4);
        g.st8(o + 0xB9u, 0);
    }
    const uint32_t desc = o + 0x20u;
    g.st32(o + 0x70u, 0x68002001u);
    g.st32(o + 0x78u, 0x6E002001u);
    uint32_t allBatched = 1, count = 0;
    for (uint32_t i = 0; i < 10; ++i)
    {
        const uint32_t f = g.ld32(desc + 8u * i);
        if (f & 1u)
        {
            if ((f & 0x2000u) == 0)
                allBatched = 0;
            count = (count + 1u) & 0xFFu;
        }
        else if (f & 0x10u)
            count = (count + 1u) & 0xFFu;
    }
    g.st8(o + 0xB4u, static_cast<uint8_t>(allBatched));
    if (count != g.ld8(o + 0xB6u))
        return finish(0);

    for (uint32_t pass = 1, blk = o + 0x1F0u; pass < 3; ++pass, blk = o + 0xB8u)
    {
        if (allBatched)
        {
            const uint32_t budget = g.ld32(blk + 4u);
            if (count == 0)
                brk();
            const uint32_t stride = g.ld8(blk);
            const uint32_t batch = mul(stride, divu(divu(budget, count), stride));
            g.st32(blk + 8u, batch);
            if (static_cast<int32_t>(batch) < static_cast<int32_t>(stride))
                return finish(0);
            const uint32_t q = divu(budget, count + 2u);
            const uint32_t size = sra(batch << 2, 1) + 5u + sra(batch + 3u, 2) + sra(batch * 3u + 15u, 4);
            if (size == 0)
                brk();
            const uint32_t stride2 = g.ld8(blk);
            g.st32(blk + 0xCu, static_cast<uint32_t>(divs(0xFFFF, static_cast<int32_t>(size))));
            const uint32_t batch2 = mul(stride2, divu(q, stride2));
            // port 5506: slot 11's 3 halfwords per vertex count too (sixteenth twice: slots 5 and 11). Without it the
            // checker found +0x14 = 0xFFFF / 148 = 0x1BA where the game has 0xFFFF / 157 = 0x1A1 (batch 44)
            const uint32_t size2 = sra(batch2 << 2, 1) + 7u + sra(batch2 + 3u, 2) + sra(batch2 * 3u + 15u, 4) +
                                   sra(batch2 * 3u + 3u, 2) + sra(batch2 * 3u + 15u, 4);
            g.st32(blk + 0x10u, batch2);
            g.st32(blk + 0x14u, static_cast<uint32_t>(divs(0xFFFF, static_cast<int32_t>(size2))));
        }
        else
        {
            const uint32_t budget = g.ld32(blk + 4u);
            if (count == 0)
                brk();
            const uint32_t skip = g.ld8(blk + 1u), stride = g.ld8(blk);
            const uint32_t rest = divu(budget, count) - skip;
            const int32_t r = divs(static_cast<int32_t>(rest), static_cast<int32_t>(stride));
            g.st32(blk + 8u, rest);
            const uint32_t batch = skip + mul(stride, static_cast<uint32_t>(r));
            g.st32(blk + 8u, batch);
            if (static_cast<int32_t>(batch) < static_cast<int32_t>(stride + skip))
                return finish(0);
            const uint32_t q = divu(budget, count + 2u);
            g.st32(blk + 0xCu, 1);
            if (count + 2u == 0)
                brk();
            const uint32_t skip2 = g.ld8(blk + 1u), stride2 = g.ld8(blk);
            const uint32_t rest2 = q - skip2;
            const int32_t r2 = divs(static_cast<int32_t>(rest2), static_cast<int32_t>(stride2));
            g.st32(blk + 0x10u, rest2);
            g.st32(blk + 0x14u, 1);
            g.st32(blk + 0x10u, skip2 + mul(stride2, static_cast<uint32_t>(r2)));
        }

        // the header size, then the entries, for the first 10 descriptors (batch +8) and then all 12 (batch +0x10)
        const uint32_t headerStart = allBatched ? 1u : 2u;
        for (int round = 0; round < 2; ++round)
        {
            const uint32_t n = round == 0 ? 10u : 12u;
            const uint32_t batchAt = round == 0 ? 8u : 0x10u;
            const uint32_t sizeAt = round == 0 ? 0x18u : 0x1Cu, offsetAt = round == 0 ? 0x20u : 0x24u;
            const uint32_t headerAt = round == 0 ? 0x28u : 0x2Au;
            const uint32_t extra = g.ld8(o + 0xB5u);
            uint32_t header = headerStart;
            for (uint32_t i = 0; i < n; ++i)
            {
                const uint32_t f = g.ld32(desc + 8u * i);
                if ((f & 1u) == 0)
                    continue;
                if ((f & 0x2000u) == 0)
                {
                    header += 2u;
                    continue;
                }
                const uint32_t v = g.ld32(blk + batchAt);
                uint32_t add;
                switch (i)
                {
                case 0: add = twelve(v); break;
                case 1: add = v; break;
                case 2: add = two(v); break;
                case 3: add = v; break;
                case 4: add = quarter(v); break;
                case 5: add = sixteenth(v); break;
                case 10: add = twelve(v); break;
                case 11: add = sixteenth(v); break;
                default: add = 0; break; // slots 6-9: only the one quadword
                }
                header += add + 1u;
            }
            uint32_t last = 0, offset = extra * 2u + 1u, number = 0;
            for (uint32_t i = 0; i < n; ++i)
            {
                const uint32_t f = g.ld32(desc + 8u * i);
                const uint32_t e = blk + 0x18u * i;
                if ((f & 1u) == 0)
                {
                    if (f & 0x10u)
                    {
                        g.st8(e + 0x2Eu, static_cast<uint8_t>(number));
                        g.st32(e + sizeAt, 0);
                        g.st32(e + offsetAt, 0);
                        number = (number + 1u) & 0xFFu;
                        g.st16(e + 0x2Cu, 0);
                        g.st16(e + headerAt, 0);
                    }
                    continue;
                }
                g.st8(e + 0x2Eu, static_cast<uint8_t>(number));
                if ((g.ld32(desc + 8u * i) & 0x2000u) == 0)
                {
                    g.st32(e + sizeAt, 0);
                    g.st32(e + offsetAt, 0);
                    number = (number + 1u) & 0xFFu;
                    g.st16(e + 0x2Cu, 0);
                    g.st16(e + headerAt, 0);
                    continue;
                }
                const uint32_t v = g.ld32(blk + batchAt);
                offset = offset + 1u + last;
                g.st32(e + sizeAt, v);
                g.st32(e + offsetAt, offset);
                number = (number + 1u) & 0xFFu;
                g.st16(e + 0x2Cu, 0);
                g.st16(e + headerAt, static_cast<uint16_t>(header));
                switch (i)
                {
                case 0: last = twelve(v); break;
                case 1: last = v; break;
                case 2: last = two(v); break;
                case 3: last = v; break;
                case 4: last = quarter(v); break;
                case 5: last = sixteenth(v); break;
                case 10: last = twelve(v); break;
                case 11: last = sixteenth(v); break;
                default: break; // slots 6-9 keep the last size (the first pass has no case for them either)
                }
            }
        }
    }
    finish(1);
}
