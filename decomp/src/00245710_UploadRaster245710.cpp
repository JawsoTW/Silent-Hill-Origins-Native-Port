// 0x245710 UploadRaster245710(raster, gsAddress, pending) (sends a raster's pixels, mip levels and palette to GS
// memory at gsAddress, in bytes / 64 for the block numbers). The raster's PS2 record is at raster + *(0x6B416C):
// +0 / +4 counters, +8 / +0xC TEX0, +0x10 CBP, +0x16 mip count << 2, +0x18 / +0x20 MIPTBP1 / 2, +0x2C palette bytes,
// +0x34 "from the heap" byte, +0x36 flags (1 prebuilt, 2 PSMT8 and 4 PSMT4 sent as 32-bit), +0x38 palette packet,
// +0x3C.. one cached packet per level. The raster: +4 pixels, +8 palette, +0xC / +0x10 width / height, +0x14 depth,
// +0x18 stride, +0x21 bit 6 has a palette, +0x24 prebuilt chain.
//   - Prebuilt (flags bit 0): pending goes to gp - 0x7AFC; 0x22FA28(pending, 4 * entries + 4 (+ palette bytes / 16))
//     makes room; the chain's 0x40-byte entries (count at +0, from +0x10) are copied to *(0x6B4160) with the GS
//     address (bytes & ~0x3F, << 26) added to the third quadword's low word; for a palette its five quadwords
//     (from the last entry's +4 pointer), then the rest of the palette bytes (- 0x50) from the raster's palette 0x40 at
//     a time (or two quadwords when fewer than 0x40 are left). Then the closing GIF tag, a DMA end tag and a 0x7F
//     quadword; gp - 0x6F10 keeps the end.
//   - Otherwise gp - 0x7AFC is cleared, and for each level 0 .. count (TBP / TBW from TEX0 and MIPTBP1/2 on the
//     stack, as many as the count needs; the rest is what the stack holds) of width >> level, height >> level and
//     stride >> level at GS block gsAddress / 64 + TBP: pixels not 16-byte aligned go to 0x245700 (does nothing);
//     rows packed tight (stride == width * depth / 8) are made into a packet once (0x244ED8, cached in +0x3C) and
//     sent with 0x2451C8; other rows go to 0x245438 one DMA reference per row. PSMT8 / PSMT4 (with flag 2 / 4) are
//     sent as PSMCT32 / PSMCT16 at half the width and height. A packet not from the heap is forgotten after use.
//     The pixel pointer moves on by stride * height (rounded up to 16). A palette (+0x2C, depth < 9) goes the same
//     way as an 8 x 2 or 16 x 16 image to CBP (+0x10) + gsAddress / 64, its packet cached in +0x38.
// Then, interrupts off, the first counter goes up; the second too, and when it reaches 1 the record is queued
// (0x22E5F8). Returns what the last callee leaves in v0 (1 when the queue is not called).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x245710, UploadRaster245710, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x100);
    static const uint32_t kSave[9] = {0xF0, 0xE0, 0xD0, 0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70}; // s0-s7, fp
    const uint32_t gp = reg(ctx, 28);
    const uint32_t raster = reg(ctx, 4), gsAddress = reg(ctx, 5);
    const uint64_t pending = reg64(ctx, 6);
    const uint32_t record = raster + g.ld32(0x6B416Cu);
    // the frame the original keeps (its tables are read per level, past their end for big mip counts)
    auto local = [&](uint32_t off) { return frame.at(off); };
    g.st32(local(0x40), raster);
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[local(kSave[i])], &ctx->r[i < 8 ? 16 + i : 30], 16);
    st<uint64_t>(rdram, local(0x60), reg64(ctx, 31));
    g.st32(local(0x44), gsAddress);
    auto sq = [&](uint32_t a, uint64_t lo, uint64_t hi) { st<uint64_t>(rdram, a & ~15u, lo); st<uint64_t>(rdram, (a & ~15u) + 8u, hi); };
    auto copyQ = [&](uint32_t to, uint32_t from) { sq(to, ld<uint64_t>(rdram, from & ~15u), ld<uint64_t>(rdram, (from & ~15u) + 8u)); };
    auto psmOf = [&]() { return (g.ld32(record + 8u) >> 20) & 0x3Fu; };

    if ((g.ld8(record + 0x36u) & 1u) != 0) // a prebuilt chain
    {
        const uint32_t chain = g.ld32(raster + 0x24u);
        const uint32_t entries = g.ld32(chain);
        uint32_t from = chain + 0x10u;
        g.st32(gp - 0x7AFCu, static_cast<uint32_t>(pending));
        uint32_t room = entries * 4u + 4u;
        if ((g.ld8(raster + 0x21u) & 0x40u) != 0)
            room += g.ld32(record + 0x2Cu) >> 4;
        setReg64(ctx, 4, pending);
        setReg64(ctx, 5, sext(room));
        setReg64(ctx, 8, sext(room));
        call(rdram, ctx, runtime, 0x22FA28u);
        const uint64_t address = static_cast<uint64_t>(g.ld32(local(0x44)) & 0xFFFFFFC0u) << 26;
        uint32_t to = g.ld32(0x6B4160u);
        for (uint32_t i = 0; i < entries; ++i)
        {
            copyQ(to, from);
            copyQ(to + 0x10u, from + 0x10u);
            sq(to + 0x20u, ld<uint64_t>(rdram, from + 0x20u) + address, ld<uint64_t>(rdram, from + 0x28u));
            copyQ(to + 0x30u, from + 0x30u);
            to += 0x40u;
            from += 0x40u;
        }
        if ((g.ld8(g.ld32(local(0x40)) + 0x21u) & 0x40u) != 0) // the palette
        {
            uint32_t left = g.ld32(record + 0x2Cu);
            uint32_t pal = g.ld32(from - 0xCu);
            for (int i = 0; i < 5; ++i)
                copyQ(to + 0x10u * i, pal + 0x10u * i);
            to += 0x50u;
            left -= 0x50u;
            pal = g.ld32(g.ld32(local(0x40)) + 8u);
            if (left < 0x40u)
            {
                const uint64_t lo1 = ld<uint64_t>(rdram, (pal + 0x10u) & ~15u), hi1 = ld<uint64_t>(rdram, ((pal + 0x10u) & ~15u) + 8u);
                copyQ(to, pal);
                sq(to + 0x10u, lo1, hi1);
                to += 0x20u;
            }
            else
                while (left != 0)
                {
                    uint64_t q[8];
                    for (int i = 0; i < 4; ++i)
                    {
                        q[2 * i] = ld<uint64_t>(rdram, (pal + 0x10u * i) & ~15u);
                        q[2 * i + 1] = ld<uint64_t>(rdram, ((pal + 0x10u * i) & ~15u) + 8u);
                    }
                    for (int i = 0; i < 4; ++i)
                        sq(to + 0x10u * i, q[2 * i], q[2 * i + 1]);
                    pal += 0x40u;
                    to += 0x40u;
                    left -= 0x40u;
                }
        }
        sq(to, 0x10000002u, (((0xA000ull << 29) | 0x8000u) << 18)); // the closing GIF tag
        sq(to + 0x10u, (0x8000ull << 45) | 0x8001u, 0xE);
        sq(to + 0x20u, 0, 0x7F);
        g.st32(gp - 0x6F10u, to + 0x30u);
    }
    else
    {
        uint32_t pixels = g.ld32(raster + 4u);
        g.st32(gp - 0x7AFCu, 0);
        const uint32_t depth = g.ld32(raster + 0x14u);
        g.st32(local(0x48), depth);
        const int32_t rowBytes = static_cast<int32_t>(g.ld32(raster + 0xCu) * depth) >> 3;
        g.st32(local(0x4C), psmOf());
        const uint32_t count = g.ld8(record + 0x16u) >> 2;
        g.st32(local(0x50), g.ld32(raster + 0x18u) == static_cast<uint32_t>(rowBytes) ? 1u : 0u);
        // the level table: TBP at sp + 4 * level, TBW 0x20 above (level 0 from TEX0; MIPTBP1 for 1-3, MIPTBP2 for 4-6)
        auto decode = [&](uint32_t mip, uint32_t tbpAt, uint32_t tbwAt)
        {
            const uint64_t v = static_cast<uint64_t>(g.ld32(mip)) | (static_cast<uint64_t>(g.ld32(mip + 4u)) << 32);
            const uint32_t tbp[3] = {static_cast<uint32_t>(v & 0x3FFFu), static_cast<uint32_t>((v >> 20) & 0x3FFFu),
                                     static_cast<uint32_t>((v >> 40) & 0x3FFFu)};
            const uint32_t tbw[3] = {static_cast<uint32_t>((v >> 14) & 0x3Fu), static_cast<uint32_t>((v >> 34) & 0x3Fu),
                                     static_cast<uint32_t>((v >> 54) & 0x3Fu)};
            for (int i = 0; i < 3; ++i)
                g.st32(local(tbpAt + 4u * i), tbp[i]);
            for (int i = 0; i < 3; ++i)
                g.st32(local(tbwAt + 4u * i), tbw[i]);
        };
        if (count >= 4u)
            decode(record + 0x20u, 0x10, 0x30);
        if (count >= 1u)
            decode(record + 0x18u, 0x04, 0x24);
        g.st32(local(0x54), 0);
        g.st32(local(0x00), 0);
        g.st32(local(0x20), (g.ld32(record + 8u) >> 14) & 0x3Fu);
        g.st32(local(0x58), g.ld32(local(0x44)) >> 6);
        g.st32(local(0x5C), 0);

        uint32_t level = 0;
        do
        {
            const uint32_t entry = local(0) + 4u * level; // s5
            const uint32_t r = g.ld32(local(0x40));
            const uint32_t width = static_cast<uint32_t>(static_cast<int32_t>(g.ld32(r + 0xCu)) >> (level & 31));
            const uint32_t height = static_cast<uint32_t>(static_cast<int32_t>(g.ld32(r + 0x10u)) >> (level & 31));
            const uint32_t stride = static_cast<uint32_t>(static_cast<int32_t>(g.ld32(r + 0x18u)) >> (level & 31));
            const uint32_t tbp = g.ld32(local(0x58)) + g.ld32(entry);
            const uint32_t slots = record + 0x3Cu;
            const uint8_t flags = g.ld8(record + 0x36u);
            const bool asT8 = (flags & 2u) != 0 && psmOf() == 0x13u;
            const bool asT4 = !asT8 && (flags & 4u) != 0 && psmOf() == 0x14u;
            // the image as the GS is told it: PSMT8 / PSMT4 at half size as CT32 / CT16
            auto imageArgs = [&](uint32_t sizeShift)
            {
                const uint32_t tbw = g.ld32(entry + 0x20u);
                setReg(ctx, 4, width >> sizeShift);
                setReg(ctx, 5, height >> sizeShift);
                return tbw >> sizeShift;
            };
            if ((pixels & 0xFu) != 0 || g.ld32(local(0x50)) == 0) // row by row (0x245700 when not 16-byte aligned)
            {
                const uint32_t fn = (pixels & 0xFu) != 0 ? 0x245700u : 0x245438u;
                uint32_t tbw;
                if (asT8 || asT4)
                {
                    tbw = imageArgs(1);
                    setReg(ctx, 9, asT8 ? 0x20u : 0x10u);
                    setReg(ctx, 10, asT8 ? 0u : 2u);
                }
                else
                {
                    tbw = imageArgs(0);
                    setReg(ctx, 9, g.ld32(local(0x48)));
                    setReg(ctx, 10, g.ld32(local(0x4C)));
                }
                setReg(ctx, 6, pixels);
                setReg(ctx, 7, tbp);
                setReg(ctx, 8, tbw);
                setReg(ctx, 11, stride);
                call(rdram, ctx, runtime, fn);
            }
            else // packed rows: one packet, made once
            {
                const uint32_t slot = slots + g.ld32(local(0x5C));
                if (g.ld32(slot) == 0)
                {
                    call(rdram, ctx, runtime, 0x244ED8u, {width, height, pixels, g.ld32(local(0x48)), g.ld8(record + 0x34u)});
                    g.st32(slot, reg(ctx, 2));
                }
                const uint32_t f = g.ld8(record + 0x36u);
                const bool t8 = (f & 2u) != 0 && psmOf() == 0x13u;
                const bool t4 = !t8 && (f & 4u) != 0 && psmOf() == 0x14u;
                uint32_t tbw;
                if (t8 || t4)
                {
                    tbw = imageArgs(1);
                    setReg(ctx, 8, t8 ? 0u : 2u);
                }
                else
                {
                    tbw = imageArgs(0);
                    setReg(ctx, 8, g.ld32(local(0x4C)));
                }
                setReg(ctx, 6, tbp);
                setReg(ctx, 7, tbw);
                setReg(ctx, 9, g.ld32(slots + g.ld32(local(0x5C))));
                setReg(ctx, 10, g.ld8(record + 0x34u));
                call(rdram, ctx, runtime, 0x2451C8u);
                if (g.ld8(record + 0x34u) == 0)
                    g.st32(slots + g.ld32(local(0x5C)), 0);
            }
            pixels += stride * height;
            if ((pixels & 0xFu) != 0)
                pixels = (pixels + 0xFu) & ~0xFu;
            ++level;
            g.st32(local(0x54), level);
            g.st32(local(0x5C), level * 4u);
        } while (!(static_cast<int32_t>(g.ld8(record + 0x16u) >> 2) < static_cast<int32_t>(level)));

        const uint32_t palDepth = g.ld32(g.ld32(local(0x40)) + 0x14u);
        if (g.ld32(record + 0x2Cu) != 0 && static_cast<int32_t>(palDepth) < 9) // the palette, as a small image
        {
            const uint32_t i = palDepth - 1u;
            const uint32_t dest = (g.ld32(local(0x44)) >> 6) + g.ld32(record + 0x10u);
            const uint32_t cpsm = (g.ld32(record + 0xCu) >> 19) & 0xFu;
            const uint32_t palW = g.ld32(0x6AB5F0u + i * 4u), palH = g.ld32(0x6AB610u + i * 4u);
            const uint32_t palBits = cpsm == 0 ? 0x20u : 0x10u;
            if (g.ld32(record + 0x38u) == 0)
            {
                call(rdram, ctx, runtime, 0x244ED8u,
                     {palW, palH, g.ld32(g.ld32(local(0x40)) + 8u), palBits, g.ld8(record + 0x34u)});
                g.st32(record + 0x38u, reg(ctx, 2));
            }
            call(rdram, ctx, runtime, 0x2451C8u, {palW, palH, dest, 1, cpsm, g.ld32(record + 0x38u), g.ld8(record + 0x34u)});
            if (g.ld8(record + 0x34u) == 0)
                g.st32(record + 0x38u, 0);
        }
    }

    call(rdram, ctx, runtime, 0x326E90u); // interrupts off
    const uint32_t uses = g.ld32(record) + 1u;
    g.st32(record, uses);
    call(rdram, ctx, runtime, 0x326EE0u);
    const uint32_t queued = g.ld32(record + 4u) + 1u;
    setReg64(ctx, 2, 1);
    g.st32(record + 4u, queued);
    if (queued == 1u)
        call(rdram, ctx, runtime, 0x22E5F8u, {record});
    setReg64(ctx, 31, ld<uint64_t>(rdram, local(0x60)));
    ctx->pc = reg(ctx, 31);
}
