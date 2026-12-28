// Hand-written game functions 0x245438 to 0x249FE8 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x245438 BuildImageUpload245438
//   0x245700 DoNothing_245700
//   0x245708 DoNothing_245708
//   0x245710 UploadRaster245710
//   0x245F78 TextureRingLoad245F78
//   0x2464B8 StartUploadQueue2464B8
//   0x2465B8 ResetRasterQueue2465B8
//   0x2466E8 DoNothing_2466E8
//   0x2466F0 UploadClut2466F0
//   0x246A20 SetRasterVramAddress246A20
//   0x246AF8 SetTextureContext246AF8
//   0x246F40 ReleaseQueueSlot246F40
//   0x247148 ClaimQueueSlot247148
//   0x247440 ClearPendingQueue
//   0x2474E8 ResendTextureRegs2474E8
//   0x247788 GetPairAt6B416C
//   0x2477B0 RasterTexFlags
//   0x247850 Global5C1198_247850
//   0x247860 AdvanceToSector247860
//   0x247930 PacketSetPrimitive
//   0x247990 DoNothing_247990
//   0x247998 PacketAddQword
//   0x2479C8 PacketFlushVif2479C8
//   0x247AA8 PacketClearStrips247AA8
//   0x247CF8 PacketUploadClut247CF8
//   0x247F70 SetDisplayParam247F70
//   0x247FA8 SendPacketToGs
//   0x248058 ClearCurrentRecord48
//   0x2480A8 Im2DRenderPrimitive2480A8
//   0x248250 RunPluginFunction248250
//   0x248420 GetPluginGlobal248420
//   0x248420 GetPluginOffset248420
//   0x248558 SetCurrent730FC8
//   0x2485B8 SetPluginFunction2485B8
//   0x2488F8 GetSlot731010
//   0x248910 CloseEngineLists
//   0x248980 OpenGsModule248980
//   0x248A40 SetGlobal6B4190AndCall248B20
//   0x248A78 PassTo248AB0
//   0x248AA0 Return1_248AA0
//   0x248AA8 DoNothing_248AA8
//   0x248AB0 ReleaseScratchState248AB0
//   0x248B20 OpenPacketModule
//   0x248BE0 RemoveArrayEntry248BE0
//   0x249008 GetWordGp7AE4
//   0x249038 StreamObjectWithState
//   0x249108 RxPipelineCreate
//   0x249198 DestroyPacketChain
//   0x249250 SlotArrayGrow249250
//   0x249358 SwapRemove8
//   0x2493A0 AllocAligned128
//   0x249400 RwFreeIfAny
//   0x249428 HeapInitBlock249428
//   0x249518 HeapFreeBlock249518
//   0x2496A0 ResolvePluginChain
//   0x249750 DestroyWithNodeChain
//   0x2497E0 NewStreamBuffer2497E0
//   0x2498C8 GetRasterFormatInfo2498C8
//   0x249A40 DoNothing_249A40
//   0x249A48 Return1_249A48
//   0x249A50 DoNothing_249A50
//   0x249A58 Return1_249A58
//   0x249A60 IsKnownChunkType249A60
//   0x249AA8 StreamReadChunkHeader249AA8
//   0x249BD0 RwStreamWriteVersionedChunkHeader
//   0x249C28 StreamFindChunk249C28
//   0x249D70 StreamWriteViaBuffer
//   0x249E08 RwStreamWriteInt32
//   0x249E30 RwStreamWriteReal
//   0x249E58 RwStreamReadInt16
//   0x249EA8 RwStreamReadReal
//   0x249EF8 RwStreamReadInt32
//   0x249F48 ReadChunkHeaderInfo
//   0x249FC8 IncrementCount6B3F54_249FC8
//   0x249FE8 DecrementCount6B3F54_249FE8

// ===== 0x245438 BuildImageUpload245438 (was 00245438_BuildImageUpload245438.cpp) =====
// 0x245438 BuildImageUpload245438(width, rows, source, dbp, dbw, bpp, psm, stride) (sends an image to GS memory, one
// DMA reference per row): each row is width * bpp bits (32-bit product), rounded up to quadwords (qwc). The row's
// width in pixels for TRXREG is (qwc << 7) / bpp (64-bit, through __udivdi3). After waiting for packet room
// (0x22E958(10)) it gets a 0x30 * rows + 0x30 byte chain from 0x22F778(that, 0) and waits again. To the packet at
// *(0x6B412C) go, a quadword at a time (the pointer moved after each): a DMA tag 0x50000006 with the chain's
// address above it, the template quadwords at 0x704170 and 0x704140, BITBLTBUF (register 0x50: DBP dbp & 0x3FFF,
// DBW dbw, DPSM and SPSM psm, SBW 10), the template at 0x704150, TRXREG (0x52: rows high, the pixel width low) and the
// template at 0x704160. The chain gets per row: a GIF tag (one A+D register), an IMAGE GIF tag of qwc quadwords, and
// a DMA "ref" tag for qwc quadwords at the source (then source += stride, 32-bit), with a VIF DIRECT of qwc above it;
// then the closing GIF tag, a DMA end tag with register 0xE, and the template at 0x704140. Last, the chain is written
// back from the cache (0x321B90(chain, last quadword + 0x8F)). Returns what that returns.
#include "ps2x_decomp.h"
namespace fn_00245438 {
PS2X_DECOMP(0x245438, BuildImageUpload245438, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xB0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    auto sq = [&](uint32_t a, uint64_t lo, uint64_t hi) { st<uint64_t>(rdram, a & ~15u, lo); st<uint64_t>(rdram, (a & ~15u) + 8u, hi); };
    auto copyQ = [&](uint32_t to, uint32_t from) { sq(to, ld<uint64_t>(rdram, from & ~15u), ld<uint64_t>(rdram, (from & ~15u) + 8u)); };

    const uint32_t width = reg(ctx, 4);
    const uint64_t rows = reg64(ctx, 5);
    uint32_t source = reg(ctx, 6);
    const uint32_t dbp = reg(ctx, 7);
    const uint64_t dbw = reg64(ctx, 8);
    const uint32_t bpp = reg(ctx, 9), psm = reg(ctx, 10), stride = reg(ctx, 11);
    const uint64_t qwc = ((((width * bpp) >> 3) + 0xFu) >> 4); // quadwords per row
    // the A+D GIF tag (one register, register list 0xE) each row starts with
    const uint64_t adTagHi = (((0xA000ull << 30) | 0x8000u) << 17);

    setReg64(ctx, 4, qwc << 7);
    setReg64(ctx, 5, bpp);
    call(rdram, ctx, runtime, 0x1F6C28u); // __udivdi3
    const uint32_t pixels = reg(ctx, 2);
    call(rdram, ctx, runtime, 0x22E958u, {10}); // room for the packet
    setReg64(ctx, 4, sext(static_cast<uint32_t>(rows) * 0x30u + 0x30u));
    setReg64(ctx, 5, 0);
    call(rdram, ctx, runtime, 0x22F778u);
    const uint32_t chain = reg(ctx, 2);
    setReg64(ctx, 4, 10);
    call(rdram, ctx, runtime, 0x22E958u);

    const uint32_t tmpl = 0x704140u;
    uint32_t q = g.ld32(0x6B412Cu);
    sq(q, (static_cast<uint64_t>(chain) << 32) | 0x50000006u, 0);
    q += 0x10u;
    g.st32(0x6B412Cu, q);
    copyQ(q, tmpl + 0x30u);
    g.st32(0x6B412Cu, q + 0x10u);
    copyQ(q + 0x10u, tmpl);
    g.st32(0x6B412Cu, q + 0x20u);
    const uint64_t p = psm;
    const uint64_t bitbltbuf = (p << 56) | (dbw << 48) | (static_cast<uint64_t>(dbp & 0x3FFFu) << 32) | (p << 24) | 0xA0000u;
    sq(q + 0x20u, bitbltbuf, 0x50);
    g.st32(0x6B412Cu, q + 0x30u);
    copyQ(q + 0x30u, tmpl + 0x10u);
    g.st32(0x6B412Cu, q + 0x40u);
    sq(q + 0x40u, (static_cast<uint64_t>(static_cast<uint32_t>(rows)) << 32) | pixels, 0x52);
    g.st32(0x6B412Cu, q + 0x50u);
    copyQ(q + 0x50u, tmpl + 0x20u);
    g.st32(0x6B412Cu, q + 0x60u);

    uint32_t at = chain;
    uint64_t row = 0;
    if (rows != 0)
    {
        const uint64_t direct = qwc | 0x50000000u; // VIF DIRECT qwc
        for (; row < rows; ++row)
        {
            sq(at, 0x10000001u, adTagHi);
            sq(at + 0x10u, qwc | (1ull << 59), 0); // IMAGE, qwc quadwords
            sq(at + 0x20u, (static_cast<uint64_t>(source) << 32) | qwc | 0x30000000u, direct << 32); // ref
            source += stride;
            at += 0x30u;
        }
        setReg64(ctx, 9, direct);
        setReg64(ctx, 10, sext(static_cast<uint32_t>(rows) - 1u));
        setReg64(ctx, 11, 0);
    }
    sq(at, 0x10000002u, (((0xA000ull << 29) | 0x8000u) << 18));
    sq(at + 0x10u, (0x8000ull << 45) | 0x8001u, 0xE);
    copyQ(at + 0x20u, tmpl);
    // the write-back sees the registers as the original leaves them
    setReg64(ctx, 6, at + 0x20u);
    setReg64(ctx, 7, 0x700000u);
    setReg64(ctx, 8, row);
    call(rdram, ctx, runtime, 0x321B90u, {chain, at + 0x20u + 0x8Fu});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00245438

// ===== 0x245700 DoNothing_245700 (was 00245700_DoNothing_245700.cpp) =====
// 0x245700 DoNothing_245700(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00245700 {
PS2X_DECOMP(0x245700, DoNothing_245700, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00245700

// ===== 0x245708 DoNothing_245708 (was 00245708_DoNothing_245708.cpp) =====
// 0x245708 DoNothing_245708(): does nothing (an empty stub; v0 is left as it was).
#include "ps2x_decomp.h"
namespace fn_00245708 {
PS2X_DECOMP(0x245708, DoNothing_245708, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00245708

// ===== 0x245710 UploadRaster245710 (was 00245710_UploadRaster245710.cpp) =====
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
namespace fn_00245710 {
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
} // namespace fn_00245710

// ===== 0x245F78 TextureRingLoad245F78 (was 00245f78_TextureRingLoad245F78.cpp) =====
// 0x245F78 TextureRingLoad245F78(raster, pending) (the texture ring's loader, ring + 0x20: finds GS memory for a
// raster and uploads it there). The ring at 0x5C1180: +4 current slot (-1 none), +8 oldest, +0xC / +0x10 slot count
// (the second wraps the indices), +0x14 the 12-byte slots (owner, address, size), +0x18 / +0x1C arena start / size,
// +0x24 current owner, +0x2C / +0x30 the slots GS contexts 1 / 2 use. The raster's record (raster + *(0x6B416C)):
// +0 / +4 counters, +0x17 "resident" byte, +0x30 bytes needed, +0x36 bit 0 prebuilt, +0x58 its slot.
//   - Not prebuilt with pending set: nothing (returns 0).
//   - Its slot is the current one: with pending, returns the slot index; else counts a use (as 0x245710 does, the
//     queue on the first) and makes it the ring's current owner.
//   - Resident (+0x17): returns that byte.
//   - Room: from the end of the current slot (or the arena start when there is none or it does not fit) to the next
//     slot's address (the arena end after the last). Too little: returns 1.
//   - With pending, slots of owners that went away are dropped from the two contexts first; then the slots from the
//     one after next on are checked against the new range: one in use by a GS context returns its index.
// Then the raster's old slot is let go, 0x245710(raster, address, pending) uploads it, and it takes the next slot
// (slot 0 when the ring is empty): every older slot the new range covers loses its owner (the owner's record, at
// owner + gp - 0x6F04, forgets its slot) and the oldest index moves past them. Returns the ring address, or the
// slot's size (rounded up to 2 KB) for the first one.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00245f78 {
PS2X_DECOMP(0x245F78, TextureRingLoad245F78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    static const uint32_t kSave[4] = {0x40, 0x30, 0x20, 0x10}; // s0-s3
    for (int i = 0; i < 4; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint64_t v0)
    {
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t ring = 0x5C1180u, none = 0xFFFFFFFFu;
    const uint32_t raster = reg(ctx, 4);
    const uint64_t pending = reg64(ctx, 5);
    const uint32_t record = raster + g.ld32(0x6B416Cu);
    auto slotAt = [&](uint32_t index) { return g.ld32(ring + 0x14u) + index * 12u; };
    auto wrap = [&](uint32_t index) { return index == g.ld32(ring + 0x10u) ? 0u : index; };
    auto rounded = [&]() { return (g.ld32(record + 0x30u) + 0x7FFu) & 0xFFFFF800u; };

    if ((g.ld8(record + 0x36u) & 1u) == 0 && pending != 0)
        return finish(0);
    if (const uint32_t mine = g.ld32(record + 0x58u); mine != 0)
    {
        const uint32_t index = static_cast<uint32_t>(static_cast<int32_t>((mine - g.ld32(ring + 0x14u)) * 0xAAAAAAABu) >> 2);
        if (g.ld32(ring + 4u) == index)
        {
            if (pending != 0)
                return finish(sext(index));
            call(rdram, ctx, runtime, 0x326E90u); // interrupts off
            const uint32_t uses = g.ld32(record) + 1u;
            g.st32(record, uses);
            call(rdram, ctx, runtime, 0x326EE0u);
            const uint32_t queued = g.ld32(record + 4u) + 1u;
            setReg64(ctx, 2, 1);
            g.st32(record + 4u, queued);
            if (queued == 1u)
                call(rdram, ctx, runtime, 0x22E5F8u, {record});
            g.st32(ring + 0x24u, raster);
            return finish(reg64(ctx, 2));
        }
    }
    if (const uint8_t resident = g.ld8(record + 0x17u); resident != 0)
        return finish(resident);

    // the room: up to the next slot (or the arena end), from the end of the current one or the arena start
    const uint32_t count = g.ld32(ring + 0x10u);
    const uint32_t limit = count == g.ld32(ring + 0xCu) ? g.ld32(ring + 0x18u) + g.ld32(ring + 0x1Cu) : g.ld32(slotAt(count) + 4u);
    const uint32_t need = g.ld32(record + 0x30u);
    uint32_t start = 0;
    bool fits = false;
    if (const uint32_t cur = g.ld32(ring + 4u); cur != none)
    {
        const uint32_t c = slotAt(cur);
        start = g.ld32(c + 4u) + g.ld32(c + 8u);
        fits = limit - start >= need;
    }
    if (!fits)
    {
        start = g.ld32(ring + 0x18u);
        if (limit - start < need)
            return finish(1);
    }

    uint64_t a3 = sext(need), t0 = reg64(ctx, 8), t1 = reg64(ctx, 9), t2 = reg64(ctx, 10), t3 = reg64(ctx, 11);
    if (pending != 0 && g.ld32(ring + 4u) != none)
    {
        const uint32_t oldest = g.ld32(ring + 8u);
        a3 = sext(oldest);
        for (uint32_t which : {0x2Cu, 0x30u}) // a GS context's slot whose owner went away is dropped
            if (const uint32_t s = g.ld32(ring + which); s != none && g.ld32(slotAt(s)) == 0)
                g.st32(ring + which, none);
        const uint32_t cur = g.ld32(ring + 4u);
        const uint32_t next = wrap(cur + 1u);
        t0 = sext(next);
        uint32_t idx = oldest;
        if (next == oldest)
        {
            if (next == g.ld32(ring + 0x2Cu))
                return finish(sext(g.ld32(ring + 0x2Cu)));
            if (next == g.ld32(ring + 0x30u))
                return finish(sext(g.ld32(ring + 0x30u)));
            idx = wrap(next + 1u);
        }
        const uint32_t newEnd = start + rounded();
        const uint32_t c = slotAt(cur);
        const uint32_t curAddr = g.ld32(c + 4u);
        const bool startBeforeCurEnd = start < curAddr + g.ld32(c + 8u);
        const bool curBeforeStart = curAddr < start;
        t1 = sext(newEnd);
        t2 = sext(ring);
        t3 = startBeforeCurEnd ? 1u : 0u;
        // every slot from idx up to next: one the new range runs into that a GS context uses stops the load
        while (idx != next)
        {
            const uint32_t s = slotAt(idx);
            bool inUse = false;
            if (g.ld32(s) != 0)
            {
                const uint32_t addr = g.ld32(s + 4u);
                bool stop;
                if (curAddr < addr)
                {
                    inUse = (!startBeforeCurEnd && addr < newEnd) || !curBeforeStart;
                    stop = !inUse;
                }
                else
                {
                    inUse = addr < newEnd && !(addr < start);
                    stop = !inUse;
                }
                if (stop)
                    break;
                if (idx == g.ld32(ring + 0x2Cu))
                    return finish(sext(g.ld32(ring + 0x2Cu)));
                if (idx == g.ld32(ring + 0x30u))
                    return finish(sext(g.ld32(ring + 0x30u)));
            }
            idx = wrap(idx + 1u);
        }
        a3 = sext(idx);
    }

    if (const uint32_t mine = g.ld32(record + 0x58u); mine != 0) // let go of the old slot
    {
        g.st32(mine, 0);
        g.st32(record + 0x58u, 0);
    }
    setReg64(ctx, 7, a3);
    setReg64(ctx, 8, t0);
    setReg64(ctx, 9, t1);
    setReg64(ctx, 10, t2);
    setReg64(ctx, 11, t3);
    setReg64(ctx, 6, pending);
    setReg(ctx, 5, start);
    setReg(ctx, 4, raster);
    call(rdram, ctx, runtime, 0x245710u);

    const uint32_t cur = g.ld32(ring + 4u);
    if (cur == none) // the first slot
    {
        const uint32_t slots = g.ld32(ring + 0x14u);
        g.st32(ring + 4u, 0);
        g.st32(ring + 8u, 0);
        g.st32(slots, raster);
        g.st32(record + 0x58u, g.ld32(ring + 0x14u));
        g.st32(g.ld32(ring + 0x14u) + 4u, start);
        const uint32_t size = rounded();
        g.st32(g.ld32(ring + 0x14u) + 8u, size);
        return finish(sext(size));
    }
    const uint32_t next = wrap(cur + 1u);
    if (next == g.ld32(ring + 8u)) // the oldest slot is taken over: its owner forgets it
    {
        const uint32_t owner = g.ld32(slotAt(next));
        const uint32_t offset = g.ld32(reg(ctx, 28) - 0x6F04u);
        if (owner != 0)
        {
            const uint32_t theirs = owner + offset;
            g.st32(g.ld32(theirs + 0x58u), 0);
            g.st32(theirs + 0x58u, 0);
        }
        g.st32(ring + 8u, wrap(g.ld32(ring + 8u) + 1u));
    }
    g.st32(slotAt(next), raster);
    g.st32(record + 0x58u, slotAt(next));
    g.st32(slotAt(next) + 4u, start);
    const uint32_t size = rounded();
    g.st32(slotAt(next) + 8u, size);
    const uint32_t newEnd = start + size;

    // older slots the new range covers lose their owners; the oldest index moves past them
    const uint32_t c = slotAt(cur);
    const uint32_t curAddr = g.ld32(c + 4u);
    const bool curBeforeStart = curAddr < start;
    const bool startBeforeCurEnd = start < curAddr + g.ld32(c + 8u);
    uint32_t s = slotAt(g.ld32(ring + 8u));
    bool compare = g.ld32(s) != 0; // an empty oldest slot is just passed
    if (compare && next == g.ld32(ring + 8u))
    {
        g.st32(ring + 4u, next);
        return finish(sext(ring));
    }
    for (;;)
    {
        if (compare)
        {
            const uint32_t addr = g.ld32(s + 4u);
            if (curAddr < addr)
            {
                if (!((!startBeforeCurEnd && addr < newEnd) || !curBeforeStart))
                    break;
            }
            else if (!(addr < newEnd) || addr < start)
                break;
            if (const uint32_t owner = g.ld32(s); owner != 0)
            {
                const uint32_t theirs = owner + g.ld32(reg(ctx, 28) - 0x6F04u);
                g.st32(g.ld32(theirs + 0x58u), 0);
                g.st32(theirs + 0x58u, 0);
            }
        }
        // the oldest index moves on, past empty slots
        do
        {
            g.st32(ring + 8u, wrap(g.ld32(ring + 8u) + 1u));
            s = slotAt(g.ld32(ring + 8u));
        } while (g.ld32(s) == 0);
        if (next == g.ld32(ring + 8u))
            break;
        compare = true;
    }
    g.st32(ring + 4u, next);
    finish(sext(ring));
}
} // namespace fn_00245f78

// ===== 0x2464B8 StartUploadQueue2464B8 (was 002464b8_StartUploadQueue2464B8.cpp) =====
// 0x2464B8 StartUploadQueue(start, size): uploader state at 0x5C1180: +0x34 / +0x18 = start, +0x1C = size,
// gp-0x7AFC = 0. When the uploader is open (+0), allocates a queue of (entries at gp-0x7B00) * 12 bytes (RwMalloc,
// hint 0x40411; NULL = return 0) into +0x14, sets the queue fields (+4/+8/+0x2C/+0x30 = -1, +0xC/+0x10 = entries,
// +0x24 = 0) and the callback +0x20 = 0x245F78; when closed the callback is 0x245708. Then writes the fixed GS
// register packet at 0x704140 and returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include "ps2_runtime_macros.h"
namespace fn_002464b8 {
PS2X_DECOMP(0x2464B8, StartUploadQueue2464B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t state = 0x5C1180u, gp = reg(ctx, 28);
    const uint32_t open = g.ld32(state);
    g.st32(state + 0x34u, arg(ctx, 0));
    g.st32(state + 0x1Cu, arg(ctx, 1));
    g.st32(state + 0x18u, arg(ctx, 0));
    g.st32(gp - 0x7AFCu, 0);
    if (open != 0) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(g.ld32(gp - 0x7B00u))) * 12; // mult
        ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
        const uint32_t queue = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc),
                                    {static_cast<uint32_t>(product), 0x40411u});
        g.st32(state + 0x14u, queue);
        if (queue == 0)
            return ret(ctx, 0);
        const uint32_t entries = g.ld32(gp - 0x7B00u);
        g.st32(state + 0x30u, 0xFFFFFFFFu);
        g.st32(state + 0x10u, entries);
        g.st32(state + 0x20u, 0x245F78u);
        g.st32(state + 4u, 0xFFFFFFFFu);
        g.st32(state + 8u, 0xFFFFFFFFu);
        g.st32(state + 0xCu, entries);
        g.st32(state + 0x24u, 0);
        g.st32(state + 0x2Cu, 0xFFFFFFFFu);
    } else {
        g.st32(state + 0x20u, 0x245708u);
    }
    const uint32_t packet = 0x704140u;
    const uint64_t tag = (uint64_t{0x8000} << 45) | 0x8005u;
    WRITE128(packet + 0x20u, _mm_set_epi64x(0x53, 0));
    WRITE128(packet + 0x30u, _mm_set_epi64x(0xE, static_cast<int64_t>(tag)));
    WRITE128(packet + 0x00u, _mm_set_epi64x(0x3F, 0));
    WRITE128(packet + 0x10u, _mm_set_epi64x(0x51, 0));
    return ret(ctx, 1);
}
} // namespace fn_002464b8

// ===== 0x2465B8 ResetRasterQueue2465B8 (was 002465b8_ResetRasterQueue2465B8.cpp) =====
// 0x2465B8 ResetRasterQueue2465B8(): resets the queue at 0x5C1180 (+0 in use, +4 head, +8 tail, +0xC entry count,
// +0x10 ring size, +0x14 12-byte entries). When it was in use, every raster still queued from tail to head (index
// wrapping at the ring size) and every entry from the ring size up to the count loses its back-link (raster ext
// +0x58, ext at raster + gp-0x6F04; the latter also clears ext+0x17), and the entries are RwFreed. Then: in use,
// empty, -1 at +0x18 / +0x1C / +0x34, 0 at +0x20 / +0x24 / +0x38. Always 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002465b8 {
namespace
{
uint32_t multLo(R5900Context* ctx, uint32_t a, uint32_t b) // mult: rd, lo and hi
{
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    return static_cast<uint32_t>(product);
}
} // namespace

PS2X_DECOMP(0x2465B8, ResetRasterQueue2465B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    const uint32_t queue = 0x5C1180u, gp = reg(ctx, 28);
    if (g.ld32(queue) != 0)
    {
        uint32_t index = g.ld32(queue + 8u);
        setReg(ctx, 6, 0); // a2 / a3 as the game leaves them for the free call
        if (index != g.ld32(queue + 4u))
        {
            setReg(ctx, 7, 12);
            uint32_t offset = multLo(ctx, index, 12u);
            for (;;)
            {
                const uint32_t raster = g.ld32(offset + g.ld32(queue + 0x14u));
                if (raster != 0)
                    g.st32(raster + g.ld32(gp - 0x6F04u) + 0x58u, 0);
                const uint32_t ring = g.ld32(queue + 0x10u);
                const uint32_t next = index + 1u;
                ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(next / ring))); // divu
                ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(next % ring)));
                index = next % ring;
                offset = multLo(ctx, index, 12u);
                if (index == g.ld32(queue + 4u))
                    break;
            }
        }
        uint32_t i = g.ld32(queue + 0x10u);
        if (i < g.ld32(queue + 0xCu))
        {
            setReg(ctx, 6, queue);
            for (uint32_t offset = multLo(ctx, i, 12u); i < g.ld32(queue + 0xCu); ++i, offset += 12u)
            {
                const uint32_t raster = g.ld32(offset + g.ld32(queue + 0x14u));
                if (raster != 0)
                {
                    const uint32_t ext = raster + g.ld32(gp - 0x6F04u);
                    g.st32(ext + 0x58u, 0);
                    g.st8(ext + 0x17u, 0);
                }
            }
        }
        const uint32_t freeFn = g.ld32(rw_engine::kFree);
        call(rdram, ctx, runtime, freeFn, {g.ld32(queue + 0x14u), freeFn});
    }
    g.st32(queue + 0x1Cu, 0xFFFFFFFFu);
    g.st32(queue, 1);
    g.st32(queue + 0x38u, 0);
    for (const uint32_t field : {4u, 8u, 0xCu, 0x10u, 0x14u})
        g.st32(queue + field, 0);
    g.st32(queue + 0x18u, 0xFFFFFFFFu);
    g.st32(queue + 0x34u, 0xFFFFFFFFu);
    g.st32(queue + 0x20u, 0);
    g.st32(queue + 0x24u, 0);
    return ret(ctx, 1);
}
} // namespace fn_002465b8

// ===== 0x2466E8 DoNothing_2466E8 (was 002466e8_DoNothing_2466E8.cpp) =====
// 0x2466E8 DoNothing_2466E8(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_002466e8 {
PS2X_DECOMP(0x2466E8, DoNothing_2466E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_002466e8

// ===== 0x2466F0 UploadClut2466F0 (was 002466f0_UploadClut2466F0.cpp) =====
// 0x2466F0 UploadClut2466F0(owner) (queues a texture's palette upload): returns 0 unless the owner's record (owner +
// *(0x6B416C)) has a slot (+0x58), the owner has a palette (+0x21 bit 0x40) and the record wants one (+0x36 bit 0).
// The DMA chain gets room (0x22FA28(0, record +0x2C / 16 + 8)), then at *(0x6B4160) go: the last 64-byte transfer
// header of the owner's list (owner +0x24: count at +0, headers from +0x10), its third quad's address word moved by
// the slot's address (rounded down to 64) << 26, then the 5 quads at that header's +4 pointer, then the palette
// itself (owner +8): 2 quads when the record's size less 0x50 is under 0x40, else that size in 64-byte steps
// (a size that is not a multiple of 0x40 never ends, in the game too). Three closing quads (GIF tag 0x10000002 /
// 0x5000000200000000, TEXFLUSH-style A+D 0x1000000000008001 / 0xE, a 0x7F end) follow and the pointer is kept.
// When the owner is the ring's current one (0x5C1180 +0x24) and its slot is the ring's marked entry (+0x30 while +0x28
// is set, else +0x2C), the GS is told to wait (0x22EF58(0x80000000, 3)) and TEX0 (record +8 / +0xC, register 6, or
// 7 when +0x28 is set) is queued at *(0x6B412C) behind an A+D tag. Returns 1.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002466f0 {
PS2X_DECOMP(0x2466F0, UploadClut2466F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    static const uint32_t kAt[4] = {0x40, 0x30, 0x20, 0x10}; // s0-s3
    for (int i = 0; i < 4; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 4; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        ret(ctx, v0);
    };
    struct Quad { uint64_t lo, hi; };
    auto lq = [&](uint32_t a) { return Quad{ld<uint64_t>(rdram, a & ~15u), ld<uint64_t>(rdram, (a & ~15u) + 8u)}; };
    auto sq = [&](uint32_t a, Quad q) { st<uint64_t>(rdram, a & ~15u, q.lo); st<uint64_t>(rdram, (a & ~15u) + 8u, q.hi); };

    const uint64_t owner64 = reg64(ctx, 4);
    const uint32_t owner = static_cast<uint32_t>(owner64);
    const uint32_t record = owner + g.ld32(0x6B416Cu);
    if (g.ld32(record + 0x58u) == 0 || (g.ld8(owner + 0x21u) & 0x40u) == 0 || (g.ld8(record + 0x36u) & 1u) == 0)
        return finish(0);

    const uint32_t list = g.ld32(owner + 0x24u);
    uint32_t from = list + 0x10u + ((g.ld32(list) - 1u) << 6); // the last header
    call(rdram, ctx, runtime, 0x22FA28u, {0u, (g.ld32(record + 0x2Cu) >> 4) + 8u});
    const uint64_t moved = static_cast<uint64_t>(g.ld32(g.ld32(record + 0x58u) + 4u) & 0xFFFFFFC0u) << 26;
    uint32_t to = g.ld32(0x6B4160u);
    auto put = [&](Quad q) { sq(to, q); to += 0x10u; };
    put(lq(from));
    from += 0x10u;
    put(lq(from));
    from += 0x10u;
    put(Quad{ld<uint64_t>(rdram, from) + moved, ld<uint64_t>(rdram, from + 8u)});
    from += 0x10u;
    put(lq(from));
    uint32_t left = g.ld32(record + 0x2Cu);
    uint32_t data = g.ld32(from + 4u);
    for (int i = 0; i < 4; ++i, data += 0x10u)
        put(lq(data));
    put(lq(data)); // the fifth quad (+0x40)
    left -= 0x50u;
    uint32_t palette = g.ld32(owner + 8u);
    if (left < 0x40u)
    {
        const Quad b = lq(palette + 0x10u), a = lq(palette);
        put(a);
        put(b);
    }
    else
    {
        while (left != 0)
        {
            const Quad a = lq(palette), b = lq(palette + 0x10u), c = lq(palette + 0x20u), d = lq(palette + 0x30u);
            palette += 0x40u;
            put(a);
            put(b);
            put(c);
            put(d);
            left -= 0x40u;
        }
    }
    put(Quad{0x10000002u, 0x5000000200000000ull});
    put(Quad{0x1000000000008001ull, 0xEu});
    put(Quad{0u, 0x7Fu});
    g.st32(0x6B4160u, to);

    const uint32_t ring = 0x5C1180u;
    if (sext(g.ld32(ring + 0x24u)) != owner64) // bne on the whole registers
        return finish(1);
    const uint32_t base = g.ld32(ring + 0x14u);
    const uint32_t slot = g.ld32(record + 0x58u);
    const uint32_t marked = g.ld32(ring + 0x28u) != 0 ? g.ld32(ring + 0x30u) : g.ld32(ring + 0x2Cu);
    if (slot != base + marked * 12u)
        return finish(1);
    setReg(ctx, 6, to); // a2 / a3 as the game leaves them
    setReg(ctx, 7, left);
    call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, 3u});
    uint32_t q = g.ld32(0x6B412Cu);
    sq(q, Quad{0x1000000000008002ull, 0xEu});
    q += 0x10u;
    g.st32(0x6B412Cu, q);
    sq(q, Quad{0u, 0x3Fu});
    g.st32(0x6B412Cu, q + 0x10u);
    const uint64_t tex0 = static_cast<uint64_t>(g.ld32(record + 8u)) | (static_cast<uint64_t>(g.ld32(record + 0xCu)) << 32);
    sq(q + 0x10u, Quad{tex0, g.ld32(ring + 0x28u) != 0 ? 7u : 6u});
    g.st32(0x6B412Cu, q + 0x20u);
    finish(1);
}
} // namespace fn_002466f0

// ===== 0x246A20 SetRasterVramAddress246A20 (was 00246a20_SetRasterVramAddress246A20.cpp) =====
// 0x246A20 SetRasterVramAddress(raster): ext = raster + plugin offset *0x6B416C. Skipped (returning the value
// tested) when raster is the current one (0x5C11A4), has flag 0x80 at +0x20, has no +4 data or ext+0x58 is
// already set. Otherwise asks the uploader callback (0x5C11A0)(raster, 1); when that gave ext+0x58 a block and
// the uploader is open (0x5C1180), puts the block's base ((+4 >> 6) & 0x3FFF) into the low 14 bits of ext+8 and
// (base + ext+0x10) & 0x3FFF into bits 5..18 of ext+0xC. Returns the last value computed, as the game does.
#include "ps2x_decomp.h"
namespace fn_00246a20 {
PS2X_DECOMP(0x246A20, SetRasterVramAddress246A20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t raster = arg(ctx, 0);
    const uint32_t uploader = 0x5C1180u;
    const uint32_t ext = raster + g.ld32(0x6B416Cu);
    const uint32_t current = g.ld32(uploader + 0x24u);
    if (raster == current)
        return ret(ctx, current);
    if (const uint32_t bit = g.ld8(raster + 0x20u) & 0x80u)
        return ret(ctx, bit);
    if (g.ld32(raster + 4u) == 0)
        return ret(ctx, 0);
    if (const uint32_t block = g.ld32(ext + 0x58u))
        return ret(ctx, block);
    call(rdram, ctx, runtime, g.ld32(uploader + 0x20u), {raster, 1});
    const uint32_t block = g.ld32(ext + 0x58u);
    const uint32_t open = g.ld32(uploader);
    if (block == 0 || open == 0)
        return ret(ctx, open);
    const uint32_t base = g.ld32(block + 4u) >> 6;
    const uint32_t second = ((base + g.ld32(ext + 0x10u)) & 0x3FFFu) << 5;
    g.st32(ext + 8u, (g.ld32(ext + 8u) & 0xFFFFC000u) | (base & 0x3FFFu));
    g.st32(ext + 0xCu, (g.ld32(ext + 0xCu) & 0xFFF8001Fu) | second);
    return ret(ctx, second);
}
} // namespace fn_00246a20

// ===== 0x246AF8 SetTextureContext246AF8 (was 00246af8_SetTextureContext246AF8.cpp) =====
// 0x246AF8 SetTextureContext246AF8(owner, context) (makes a texture current on GS context 1 or 2): the owner's record
// is at owner + *(0x6B416C) (+8 / +0xC TEX0, +0x10 width, +0x14 / +0x16 clamp bits, +0x17 has-slot, +0x18.. MIPTBP1/2,
// +0x58 slot). An owner that is not the ring's current one (0x5C1180 +0x24), has a source (+4), no bit 7 in +0x20
// and no slot asks the ring's loader (+0x20) for one. With a slot and the ring on, TEX0's base / width words follow
// the slot's address. Unless the format (+0x20 & 7) is 2, an owner still without a slot returns 0. An owner already
// current for this context (with the GS state 0x6B4138 valid) returns 1 at once, as does a format-2 one whose +0
// points at itself. Otherwise it becomes current (+0x24 / +0x28; its slot index goes to +0x2C for context 1, +0x30
// for 2); without a slot of its own (and no upload pending at gp - 0x7AFC) the ring's flag gp - 0x6F0C is cleared.
// The GS is told to wait (0x22EF58(0x80000000, 6 or 5)), then at *(0x6B412C) go an A+D tag (TEXFLUSH-style 0x...8005
// / 0x...8004), the register-list end 0x3F, TEX0 (register 6 / 7; format 2 takes its CLUT base from the CSM word at
// 0x735120, or 0x735290 when 0x6B3524 bit 0 is set), for context 1 CLAMP (0x14, merged into the copy at 0x6B34F8),
// and MIPTBP1 / MIPTBP2 (0x34 / 0x36, or 0x35 / 0x37) with the slot base added when the ring is on. gp - 0x6F44 keeps
// where TEX0 went; the pending upload gp - 0x7AFC is cleared. Returns 1.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00246af8 {
PS2X_DECOMP(0x246AF8, SetTextureContext246AF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    static const uint32_t kAt[4] = {0x40, 0x30, 0x20, 0x10}; // s0-s3
    for (int i = 0; i < 4; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 4; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        ret(ctx, v0);
    };
    auto sq = [&](uint32_t a, uint64_t lo, uint64_t hi) { st<uint64_t>(rdram, a & ~15u, lo); st<uint64_t>(rdram, (a & ~15u) + 8u, hi); };
    const uint32_t gp = reg(ctx, 28);
    const uint32_t ring = 0x5C1180u;
    const uint64_t owner64 = reg64(ctx, 4), context64 = reg64(ctx, 5);
    const uint32_t owner = static_cast<uint32_t>(owner64);
    const bool second = context64 != 0;
    const uint32_t record = owner + g.ld32(0x6B416Cu);
    uint64_t a2 = ring, a3 = reg64(ctx, 7), t0 = reg64(ctx, 8); // what the GS wait call will see

    if (sext(g.ld32(ring + 0x24u)) != owner64 && (g.ld8(owner + 0x20u) & 0x80u) == 0 && g.ld32(owner + 4u) != 0 &&
        g.ld32(record + 0x58u) == 0)
    {
        setReg(ctx, 5, 0);
        setReg(ctx, 6, ring);
        call(rdram, ctx, runtime, g.ld32(ring + 0x20u)); // the loader (a0 is still the owner)
    }
    const uint32_t slot = g.ld32(record + 0x58u);
    if (slot != 0 && g.ld32(ring) != 0) // TEX0's base and width words follow the slot
    {
        const uint32_t block = g.ld32(slot + 4u) >> 6;
        const uint32_t width = g.ld32(record + 0x10u);
        a3 = sext(width);
        t0 = block & 0x3FFFu;
        a2 = 0xFFFFFFFFFFFFC000ull;
        const uint32_t w8 = g.ld32(record + 8u), wC = g.ld32(record + 0xCu);
        g.st32(record + 8u, (w8 & 0xFFFFC000u) | (block & 0x3FFFu));
        g.st32(record + 0xCu, (wC & 0xFFF8001Fu) | (((block + width) & 0x3FFFu) << 5));
    }
    const uint32_t flags = g.ld8(owner + 0x20u);
    const bool clut = (flags & 7u) == 2u; // format 2: an indexed texture
    if (!clut && g.ld32(record + 0x58u) == 0)
        return finish(0);
    if (sext(g.ld32(ring + 0x24u)) == owner64 && g.ld32(0x6B4138u) != 0xFFFFFFFFu &&
        sext(g.ld32(ring + 0x28u)) == context64) // already current here
    {
        if (!clut)
            return finish(1);
        if (sext(g.ld32(owner)) == owner64)
            return finish(1);
    }
    g.st32(ring + 0x24u, owner);
    g.st32(ring + 0x28u, static_cast<uint32_t>(context64));
    const uint32_t mine = g.ld32(record + 0x58u);
    if (mine != 0 && g.ld32(ring) != 0)
    {
        const uint32_t index =
            static_cast<uint32_t>(static_cast<int32_t>((mine - g.ld32(ring + 0x14u)) * 0xAAAAAAABu) >> 2);
        g.st32(ring + (second ? 0x30u : 0x2Cu), index);
    }
    if (g.ld8(record + 0x17u) == 0 && g.ld32(gp - 0x7AFCu) == 0 && g.ld32(ring) != 0)
        g.st32(gp - 0x6F0Cu, 0);
    setReg64(ctx, 6, a2);
    setReg64(ctx, 7, a3);
    setReg64(ctx, 8, t0);
    call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, second ? 5u : 6u});

    uint32_t q = g.ld32(0x6B412Cu);
    sq(q, second ? 0x1000000000008004ull : 0x1000000000008005ull, 0xEu);
    q += 0x10u;
    g.st32(0x6B412Cu, q);
    sq(q, 0, 0x3Fu);
    g.st32(0x6B412Cu, q + 0x10u);
    uint64_t tex0 = static_cast<uint64_t>(g.ld32(record + 8u)) | (static_cast<uint64_t>(g.ld32(record + 0xCu)) << 32);
    if ((g.ld8(owner + 0x20u) & 7u) == 2u) // the CLUT base from the CSM word in use
    {
        const uint64_t csm = ld<uint64_t>(rdram, (g.ld32(0x6B3524u) & 1u) ? 0x735290u : 0x735120u);
        tex0 = (tex0 & 0xFFFFFFFFFFFFC000ull) | ((g.ld32(record + 8u) & 0x3FFFu) + ((csm & 0x1FFu) << 5));
    }
    uint32_t at = g.ld32(0x6B412Cu);
    sq(at, tex0, second ? 7u : 6u);
    at += 0x10u;
    g.st32(gp - 0x6F44u, at);
    if (!second) // CLAMP_1, kept in its copy at 0x6B34F8
    {
        uint64_t clamp = ld<uint64_t>(rdram, 0x6B34F8u) & 0xFFFFF000FFE7FDE3ull;
        st<uint64_t>(rdram, 0x6B34F8u, clamp);
        const uint32_t bits = g.ld16(record + 0x14u);
        clamp |= static_cast<uint64_t>(g.ld8(record + 0x16u)) | (static_cast<uint64_t>(bits & 0xFFFu) << 32) |
                 (static_cast<uint64_t>((bits >> 12) & 3u) << 19);
        st<uint64_t>(rdram, 0x6B34F8u, clamp);
        sq(at, clamp, 0x14u);
        g.st32(0x6B412Cu, at + 0x10u);
    }
    const uint32_t base = g.ld32(record + 8u) & 0x3FFFu;
    const uint64_t add = g.ld32(ring) != 0 ? (static_cast<uint64_t>(base) | (static_cast<uint64_t>(base) << 20) |
                                              (static_cast<uint64_t>(base) << 40))
                                           : 0;
    const uint64_t mip1 = static_cast<uint64_t>(g.ld32(record + 0x18u)) | (static_cast<uint64_t>(g.ld32(record + 0x1Cu)) << 32);
    uint32_t p = g.ld32(0x6B412Cu);
    sq(p, mip1 + add, second ? 0x35u : 0x34u);
    p += 0x10u;
    g.st32(0x6B412Cu, p);
    const uint64_t mip2 = static_cast<uint64_t>(g.ld32(record + 0x20u)) | (static_cast<uint64_t>(g.ld32(record + 0x24u)) << 32);
    sq(p, mip2 + add, second ? 0x37u : 0x36u);
    g.st32(0x6B412Cu, p + 0x10u);
    g.st32(gp - 0x7AFCu, 0);
    finish(1);
}
} // namespace fn_00246af8

// ===== 0x246F40 ReleaseQueueSlot246F40 (was 00246f40_ReleaseQueueSlot246F40.cpp) =====
// 0x246F40 ReleaseQueueSlot246F40(owner) (frees an owner's slot in the 12 byte entry ring at 0x5C1180): the owner's
// record is at owner + *(0x6B416C), its slot pointer at +0x58. With the ring on (+0: entries +0x14, head +4,
// tail +8, size +0x10, marks +0x2C / +0x30) the slot's first word is cleared, the marks naming it become -1,
// and when it is the head (or the tail) the head moves back (the tail forward), wrapping at the size, past the
// free entries until a used one or the other end; a ring whose head entry is then free is emptied (head and tail
// -1). With the ring off, the callback at +0x38 is called with the owner while it has a slot. Either way the
// slot pointer is cleared, and the ring's current owner (+0x24) too when it is this one; v0 is the old +0x24.
#include "ps2x_decomp.h"
namespace fn_00246f40 {
PS2X_DECOMP(0x246F40, ReleaseQueueSlot246F40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ring = 0x5C1180u;
    const uint64_t owner64 = reg64(ctx, 4);
    const uint32_t owner = static_cast<uint32_t>(owner64);
    const uint32_t recordOffset = g.ld32(0x6B416Cu);
    const uint32_t record = owner + recordOffset;
    auto entryUsed = [&](uint32_t index) { return g.ld32(index * 12u + g.ld32(ring + 0x14u)) != 0; };

    if (g.ld32(ring) != 0)
    {
        const uint32_t slot = g.ld32(record + 0x58u);
        if (slot != 0)
        {
            g.st32(slot, 0);
            const uint32_t index =
                static_cast<uint32_t>(static_cast<int32_t>((slot - g.ld32(ring + 0x14u)) * 0xAAAAAAABu) >> 2);
            if (index == g.ld32(ring + 0x2Cu))
                g.st32(ring + 0x2Cu, 0xFFFFFFFFu);
            if (index == g.ld32(ring + 0x30u))
                g.st32(ring + 0x30u, 0xFFFFFFFFu);
            const uint32_t head = g.ld32(ring + 4u);
            if (index == head)
            {
                const uint32_t tail = g.ld32(ring + 8u);
                if (index != tail && !entryUsed(index))
                {
                    for (;;) // the head steps back (wrapping) past free entries, stopping at the tail
                    {
                        uint32_t h = g.ld32(ring + 4u);
                        if (h == 0)
                        {
                            g.st32(ring + 4u, g.ld32(ring + 0x10u));
                            h = g.ld32(ring + 4u);
                        }
                        h -= 1u;
                        g.st32(ring + 4u, h);
                        if (h == tail || entryUsed(h))
                            break;
                    }
                }
            }
            else if (index == g.ld32(ring + 8u))
            {
                if (head != index && !entryUsed(index))
                {
                    const uint32_t stop = head;
                    const uint32_t size = g.ld32(ring + 0x10u);
                    for (;;) // the tail steps forward (wrapping) past free entries, stopping at the head
                    {
                        uint32_t t = g.ld32(ring + 8u) + 1u;
                        g.st32(ring + 8u, t);
                        if (t == size)
                            g.st32(ring + 8u, 0);
                        t = g.ld32(ring + 8u);
                        if (stop == t || entryUsed(t))
                            break;
                    }
                }
            }
            if (!entryUsed(g.ld32(ring + 4u))) // the head entry free: the ring is empty
            {
                g.st32(ring + 8u, 0xFFFFFFFFu);
                g.st32(ring + 4u, 0xFFFFFFFFu);
            }
        }
        g.st32(record + 0x58u, 0);
    }
    else
    {
        const uint32_t callback = g.ld32(ring + 0x38u);
        if (callback != 0 && g.ld32(record + 0x58u) != 0)
        {
            setReg(ctx, 5, recordOffset);
            setReg(ctx, 7, ring);
            setReg64(ctx, 4, owner64);
            call(rdram, ctx, runtime, callback);
        }
        g.st32(record + 0x58u, 0);
    }
    const uint32_t current = g.ld32(ring + 0x24u);
    if (owner64 == sext(current)) // beql on the whole registers
        g.st32(ring + 0x24u, 0);
    ret(ctx, current);
}
} // namespace fn_00246f40

// ===== 0x247148 ClaimQueueSlot247148 (was 00247148_ClaimQueueSlot247148.cpp) =====
// 0x247148 ClaimQueueSlot247148(owner, claim) (the 12 byte entry ring at 0x5C1180, the partner of 0x246F40): returns 0
// with the ring off (+0). The owner's record is at *owner + *(0x6B416C) (+0x17 has-slot flag, +0x30 size, +0x58 slot).
// claim set: an owner that has a slot returns 1; one fewer than 7 free entries (+0x10 the next entry, counting down)
// or too little room (the next entry's address +4 less the base +0x18, under the size) returns 0. Otherwise every
// queued entry from the tail (+8) on to the head (+4) is dropped (wrapping at +0x10; each owner there loses its slot
// at gp - 0x6F04 +0x58, the current owner +0x24 is cleared when it is one) and head and tail become -1; entry
// +0x10 - 1 becomes the owner's: its address (+4) is the end of the space (the next entry's address, or base +
// length +0x1C for the last of gp - 0x7B00 entries) less the size, its size +8. The slot is the owner's (+0x58,
// flag set); unless the owner's +0x20 has bit 7, a source at owner +4 is uploaded (0x245710(owner, address, 0)). The
// record's GS words +8 (base pointer, bits 0-13) and +0xC (bits 5-18: base + width +0x10) get the address / 64.
// claim clear: an owner with a slot gives it up (entry and slot cleared, +0x24 too when it is this owner); when its
// entry was the next one (+0x10), that moves on past the free entries up to gp - 0x7B00. Both return 1.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00247148 {
PS2X_DECOMP(0x247148, ClaimQueueSlot247148, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        std::memcpy(&ctx->r[16], &rdram[frame.at(0x10)], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0))); // ra comes back from the stack, as in the game
        ret(ctx, v0);
    };
    const uint32_t gp = reg(ctx, 28);
    const uint32_t ring = 0x5C1180u;
    const uint64_t owner64 = reg64(ctx, 4);
    const uint32_t owner = static_cast<uint32_t>(owner64);
    const bool claim = reg64(ctx, 5) != 0;
    const uint32_t record = g.ld32(owner) + g.ld32(0x6B416Cu);
    auto entry = [&](uint32_t index) { return index * 12u + g.ld32(ring + 0x14u); };

    if (g.ld32(ring) == 0)
        return finish(0);

    if (claim)
    {
        if (g.ld8(record + 0x17u) != 0)
            return finish(1);
        const uint32_t next = g.ld32(ring + 0x10u);
        if (next < 7u)
            return finish(0);
        if (g.ld32(next * 12u + g.ld32(ring + 0x14u) + 4u) - g.ld32(ring + 0x18u) < g.ld32(record + 0x30u))
            return finish(0);
        if (g.ld32(ring + 4u) != 0xFFFFFFFFu) // drop everything queued, tail to head
        {
            uint32_t i = g.ld32(ring + 8u) - 1u;
            do
            {
                ++i;
                if (i == g.ld32(ring + 0x10u))
                    i = 0;
                const uint32_t queued = g.ld32(entry(i));
                if (queued != 0)
                {
                    g.st32(queued + g.ld32(gp - 0x6F04u) + 0x58u, 0);
                    if (g.ld32(entry(i)) == g.ld32(ring + 0x24u))
                        g.st32(ring + 0x24u, 0);
                    g.st32(entry(i), 0);
                }
            } while (i != g.ld32(ring + 4u));
        }
        const uint32_t index = g.ld32(ring + 0x10u) - 1u;
        g.st32(ring + 8u, 0xFFFFFFFFu);
        g.st32(ring + 4u, 0xFFFFFFFFu);
        g.st32(index * 12u + g.ld32(ring + 0x14u), owner);
        const uint32_t mine = index * 12u + g.ld32(ring + 0x14u);
        const uint32_t size = g.ld32(record + 0x30u);
        const uint32_t following = g.ld32(ring + 0x10u);
        uint32_t address;
        if (following == g.ld32(gp - 0x7B00u)) // the last entry: up to the end of the space
            address = g.ld32(ring + 0x18u) + g.ld32(ring + 0x1Cu) - size;
        else
            address = g.ld32(following * 12u + g.ld32(ring + 0x14u) + 4u) - size;
        g.st32(mine + 4u, address);
        g.st32(entry(index) + 8u, g.ld32(record + 0x30u));
        g.st32(record + 0x58u, entry(index));
        g.st32(ring + 0x10u, index);
        g.st8(record + 0x17u, 1);
        if ((g.ld8(owner + 0x20u) & 0x80u) == 0 && g.ld32(owner + 4u) != 0)
        {
            setReg(ctx, 2, entry(index)); // the registers as the game leaves them
            setReg(ctx, 3, entry(index));
            setReg(ctx, 7, index * 12u);
            setReg64(ctx, 9, owner64);
            setReg(ctx, 8, ring);
            setReg(ctx, 10, 12);
            setReg(ctx, 11, 0x5C0000u);
            setReg64(ctx, 4, owner64);
            setReg(ctx, 5, g.ld32(entry(index) + 4u));
            setReg(ctx, 6, 0);
            call(rdram, ctx, runtime, 0x245710u);
        }
        const uint32_t block = g.ld32(g.ld32(record + 0x58u) + 4u) >> 6;
        const uint32_t width = g.ld32(record + 0x10u);
        g.st32(record + 8u, (g.ld32(record + 8u) & 0xFFFFC000u) | (block & 0x3FFFu));
        g.st32(record + 0xCu, (g.ld32(record + 0xCu) & 0xFFF8001Fu) | (((block + width) & 0x3FFFu) << 5));
        return finish(1);
    }

    if (g.ld8(record + 0x17u) == 0)
        return finish(1);
    g.st8(record + 0x17u, 0);
    const uint32_t slot = g.ld32(record + 0x58u);
    const uint32_t base = g.ld32(ring + 0x14u);
    g.st32(slot, 0);
    g.st32(record + 0x58u, 0);
    const uint32_t index = static_cast<uint32_t>(static_cast<int32_t>((slot - base) * 0xAAAAAAABu) >> 2);
    if (sext(g.ld32(ring + 0x24u)) == owner64) // bne on the whole registers
        g.st32(ring + 0x24u, 0);
    if (index != g.ld32(ring + 0x10u))
        return finish(1);
    const uint32_t entries = g.ld32(gp - 0x7B00u);
    if (index >= entries || g.ld32(entry(index)) != 0)
        return finish(1);
    for (;;) // the next entry moves on past the free ones
    {
        const uint32_t n = g.ld32(ring + 0x10u) + 1u;
        g.st32(ring + 0x10u, n);
        if (n >= entries || g.ld32(n * 12u + g.ld32(ring + 0x14u)) != 0)
            break;
    }
    finish(1);
}
} // namespace fn_00247148

// ===== 0x247440 ClearPendingQueue (was 00247440_ClearPendingQueue.cpp) =====
// 0x247440 ClearPendingQueue(): the ring queue at 0x5C1180 = {in use +0, last +4 (-1 = empty), first +8, size +0x10,
// entries +0x14 (12 bytes each, object +0)}: if it is in use and not empty, every entry from first through last
// (wrapping at size) that holds an object has the object's +0x58 (past the offset at gp-0x6F04) and the entry's
// object cleared; then first = last = -1. Always: the words at 0x6B4138 and 0x5C11A4 = 0. Returns 0x5C1180.
#include "ps2x_decomp.h"
namespace fn_00247440 {
PS2X_DECOMP(0x247440, ClearPendingQueue, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t q = 0x5C1180u;
    if (g.ld32(q) != 0)
    {
        if (g.ld32(q + 4) != 0xFFFFFFFFu)
        {
            uint32_t i = g.ld32(q + 8) - 1;
            do
            {
                ++i;
                if (i == g.ld32(q + 0x10))
                    i = 0;
                const uint32_t off = i * 0xCu;
                const uint32_t obj = g.ld32(off + g.ld32(q + 0x14));
                const uint32_t gpOff = g.ld32(reg(ctx, 28) - 0x6F04u);
                if (obj != 0)
                {
                    g.st32(obj + gpOff + 0x58, 0);
                    g.st32(off + g.ld32(q + 0x14), 0);
                }
            } while (i != g.ld32(q + 4));
        }
        g.st32(q + 8, 0xFFFFFFFFu);
        g.st32(q + 4, 0xFFFFFFFFu);
    }
    g.st32(0x6B4138u, 0);
    g.st32(q + 0x24, 0);
    ret(ctx, q);
}
} // namespace fn_00247440

// ===== 0x2474E8 ResendTextureRegs2474E8 (was 002474e8_ResendTextureRegs2474E8.cpp) =====
// 0x2474E8 ResendTextureRegs2474E8() (sends the ring's current texture to the GS again): with no current owner
// (0x5C1180 +0x24) it returns 0x5C0000 at once. Otherwise, for the owner's record (owner + *(0x6B416C)) and the
// current context (+0x28, 0 = context 1), the GS is told to wait (0x22EF58(0x80000000, 0x20)), then at *(0x6B412C)
// go an A+D tag (0x1000000000008004, 0xE), TEX0 (register 6 / 7; format 2 takes its CLUT base from the CSM word at
// 0x735120, or 0x735290 when 0x6B3524 bit 0 is set), TEX1 (0x14 / 0x15, merged into the copy at 0x6B34F8 from the
// record's +0x14 / +0x16 bits) and MIPTBP1 / MIPTBP2 (0x34 / 0x36, or 0x35 / 0x37) with the record's base block
// added to each level when the ring is on (0x5C1180 != 0). Returns the packet pointer after the 0x40 bytes.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002474e8 {
PS2X_DECOMP(0x2474E8, ResendTextureRegs2474E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    static const uint32_t kAt[4] = {0x40, 0x30, 0x20, 0x10}; // s0-s3
    for (int i = 0; i < 4; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 4; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        ret(ctx, v0);
    };
    auto sq = [&](uint32_t a, uint64_t lo, uint64_t hi) { st<uint64_t>(rdram, a & ~15u, lo); st<uint64_t>(rdram, (a & ~15u) + 8u, hi); };
    auto lwu64 = [&](uint32_t a) { return static_cast<uint64_t>(g.ld32(a)) | (static_cast<uint64_t>(g.ld32(a + 4u)) << 32); };
    const uint32_t ring = 0x5C1180u, packet = 0x6B412Cu, tex1Copy = 0x6B34F8u;

    const uint32_t owner = g.ld32(ring + 0x24u);
    if (owner == 0)
        return finish(0x5C0000u);
    const bool second = g.ld32(ring + 0x28u) != 0;
    const uint32_t record = owner + g.ld32(0x6B416Cu);
    call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, 0x20u}); // wait for the GS

    uint32_t at = g.ld32(packet);
    sq(at, 0x1000000000008004ull, 0xEu); // A+D tag
    g.st32(packet, at + 0x10u);

    uint64_t tex0 = lwu64(record + 8u);
    if ((g.ld8(owner + 0x20u) & 7u) == 2u) // CLUT base from the CSM word
    {
        const uint64_t csm = ld<uint64_t>(rdram, (g.ld32(0x6B3524u) & 1u) ? 0x735290u : 0x735120u);
        tex0 = (tex0 & 0xFFFFFFFFFFFFC000ull) | ((g.ld32(record + 8u) & 0x3FFFu) + ((csm & 0x1FFu) << 5));
    }
    at = g.ld32(packet);
    sq(at, tex0, second ? 7u : 6u);
    at += 0x10u;
    g.st32(packet, at);

    const uint16_t clamp = g.ld16(record + 0x14u);
    uint64_t tex1 = ld<uint64_t>(rdram, tex1Copy) & 0xFFFFF000FFE7FDE3ull;
    st<uint64_t>(rdram, tex1Copy, tex1);
    tex1 |= g.ld8(record + 0x16u) | (static_cast<uint64_t>(clamp & 0xFFFu) << 32) |
            (static_cast<uint64_t>((clamp >> 12) & 3u) << 19);
    st<uint64_t>(rdram, tex1Copy, tex1);
    sq(at, tex1, second ? 0x15u : 0x14u);
    g.st32(packet, at + 0x10u);

    const uint64_t base = g.ld32(record + 8u) & 0x3FFFu;
    const uint64_t levels = g.ld32(ring) != 0 ? (base | (base << 20) | (base << 40)) : 0u; // each MIPTBP level's base
    sq(at + 0x10u, lwu64(record + 0x18u) + levels, second ? 0x35u : 0x34u);
    g.st32(packet, at + 0x20u);
    sq(at + 0x20u, lwu64(record + 0x20u) + levels, second ? 0x37u : 0x36u);
    g.st32(packet, at + 0x30u);
    finish(at + 0x30u);
}
} // namespace fn_002474e8

// ===== 0x247788 GetPairAt6B416C (was 00247788_GetPairAt6B416C.cpp) =====
// 0x247788 GetPairAt6B416C(base, outB, outA): the two words +8 / +0xC at base + the offset held at 0x6B416C go to
// *outA / *outB; returns base.
#include "ps2x_decomp.h"
namespace fn_00247788 {
PS2X_DECOMP(0x247788, GetPairAt6B416C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t base = arg(ctx, 0), e = base + g.ld32(0x6B416Cu);
    g.st32(arg(ctx, 2), g.ld32(e + 8));
    g.st32(arg(ctx, 1), g.ld32(e + 0xC));
    setReg64(ctx, 2, reg64(ctx, 4)); // v0 = base
    retVoid(ctx);
}
} // namespace fn_00247788

// ===== 0x2477B0 RasterTexFlags (was 002477b0_RasterTexFlags.cpp) =====
// 0x2477B0 RasterTexFlags(raster, out, kind): builds a 64-bit GS word from the raster's plugin data (the raster plus
// the offset at 0x6B416C): byte +0x16 in bits 0-7, bits 12-13 of halfword +0x14 at bits 19-20 and its low 12 bits at
// bits 32-43, then ORs in a value chosen by kind: 2 -> 0x60, 3 -> 0x80, 4 -> 0x120, 6 -> 0x160, below 2 -> 0, any
// other -> 0xC0. Stores it at out (sd) and returns raster.
#include "ps2x_decomp.h"
namespace fn_002477b0 {
PS2X_DECOMP(0x2477B0, RasterTexFlags, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t raster = arg(ctx, 0), out = arg(ctx, 1);
    const int32_t kind = static_cast<int32_t>(arg(ctx, 2));
    const uint32_t ext = raster + g.ld32(0x6B416Cu);
    const uint32_t h = g.ld16(ext + 0x14);
    uint64_t word = g.ld8(ext + 0x16) | (static_cast<uint64_t>(h & 0xFFF) << 32) | (static_cast<uint64_t>((h >> 12) & 3) << 19);
    if (kind == 2)
        word |= 0x60;
    else if (kind < 2)
        word |= 0;
    else if (kind == 4)
        word |= 0x120;
    else if (kind == 3)
        word |= 0x80;
    else if (kind == 6)
        word |= 0x160;
    else
        word |= 0xC0;
    g.st64(out, word);
    setReg64(ctx, 2, reg64(ctx, 4));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002477b0

// ===== 0x247850 Global5C1198_247850 (was 00247850_Global5C1198_247850.cpp) =====
// 0x247850 Global5C1198_247850(): the word at 0x5C1198.
#include "ps2x_decomp.h"
namespace fn_00247850 {
PS2X_DECOMP(0x247850, Global5C1198_247850, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x5C1198u));
}
} // namespace fn_00247850

// ===== 0x247860 AdvanceToSector247860 (was 00247860_AdvanceToSector247860.cpp) =====
// 0x247860 AdvanceToSector(position): reader state at 0x5C1180 (+0 open, +0xC/+0x10 queue end/index, +0x14 queue
// of 12-byte entries, +0x18 current position (-1 = none), +0x1C bytes left, +0x34 start). Rounds position up to a
// 2048-byte sector; when it lies in [start, limit) (limit = the next queued entry's +4 word, or current + left
// when the queue is empty) it flushes (0x247440), makes it the current position, takes the skipped bytes off
// the bytes left and returns 1. Returns 0 otherwise.
#include "ps2x_decomp.h"
namespace fn_00247860 {
PS2X_DECOMP(0x247860, AdvanceToSector247860, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t state = 0x5C1180u;
    const uint32_t current = g.ld32(state + 0x18u);
    if (current == 0xFFFFFFFFu)
        return ret(ctx, 0);
    const uint32_t rounded = arg(ctx, 0) + 0x7FFu;
    if (g.ld32(state) == 0)
        return ret(ctx, 0);
    const int32_t position = static_cast<int32_t>(rounded & ~0x7FFu);
    const uint32_t index = g.ld32(state + 0x10u);
    uint32_t limit;
    if (index == g.ld32(state + 0xCu))
        limit = current + g.ld32(state + 0x1Cu);
    else {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(index)) * 12; // mult: sets lo/hi
        ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
        limit = g.ld32(static_cast<uint32_t>(product) + g.ld32(state + 0x14u) + 4u);
    }
    if (position < static_cast<int32_t>(g.ld32(state + 0x34u)))
        return ret(ctx, 0);
    if (!(position < static_cast<int32_t>(limit)))
        return ret(ctx, 0);
    setReg(ctx, 3, limit);
    call(rdram, ctx, runtime, 0x247440u, {rounded, index, state, current, 0x5C0000u});
    const uint32_t skipped = static_cast<uint32_t>(position) - g.ld32(state + 0x18u);
    const uint32_t left = g.ld32(state + 0x1Cu);
    g.st32(state + 0x18u, static_cast<uint32_t>(position));
    g.st32(state + 0x1Cu, left - skipped);
    return ret(ctx, 1);
}
} // namespace fn_00247860

// ===== 0x247930 PacketSetPrimitive (was 00247930_PacketSetPrimitive.cpp) =====
// 0x247930 PacketSetPrimitive(prim): 0x22EF58(0x80000000, prim + 1), then adds a GIF register quadword {prim | 0x8000
// | 1 << 60, register 0xE} at the packet write pointer 0x6B412C (moving it on by 16) and remembers prim at gp - 0x7AF8.
#include "ps2x_decomp.h"
namespace fn_00247930 {
PS2X_DECOMP(0x247930, PacketSetPrimitive, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t prim = reg64(ctx, 4);
    setReg(ctx, 5, static_cast<uint32_t>(prim) + 1u);
    setReg(ctx, 4, 0x80000000u);
    call(rdram, ctx, runtime, 0x22EF58u);
    const uint64_t high = 0x8000ull << 45;
    const uint64_t lo = (prim | 0x8000u) | high;
    const uint32_t at = g.ld32(0x6B412Cu);
    g.st64(at, lo);
    g.st64(at + 8u, 0xE);
    setReg64(ctx, 4, lo);
    setReg64(ctx, 3, lo); // v1 = the whole quadword (pcpyld): low 64 bits lo, high 64 bits 0xE
    const uint64_t e = 0xE;
    std::memcpy(reinterpret_cast<uint8_t *>(&ctx->r[3]) + 8, &e, 8);
    setReg(ctx, 2, at + 0x10u);
    g.st32(0x6B412Cu, at + 0x10u);
    setReg(ctx, 1, 0x6B0000u);
    g.st32(reg(ctx, 28) - 0x7AF8u, static_cast<uint32_t>(prim));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00247930

// ===== 0x247990 DoNothing_247990 (was 00247990_DoNothing_247990.cpp) =====
// 0x247990 DoNothing_247990(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00247990 {
PS2X_DECOMP(0x247990, DoNothing_247990, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00247990

// ===== 0x247998 PacketAddQword (was 00247998_PacketAddQword.cpp) =====
// 0x247998 PacketAddQword(hi, lo): writes the 128-bit qword {lo (64-bit a1) low, hi (64-bit a0) high} at the packet
// pointer (the word at 0x6B412C, as sq: the address's low 4 bits ignored), advances it by 16 and counts the word at
// gp-0x7AF8 down by one. Returns the new pointer. 26 call sites.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00247998 {
PS2X_DECOMP(0x247998, PacketAddQword, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const __m128i q = _mm_set_epi64x(static_cast<int64_t>(reg64(ctx, 4)), static_cast<int64_t>(reg64(ctx, 5)));
    const uint32_t p = g.ld32(0x6B412Cu);
    WRITE128(p & ~0xFu, q);
    g.st32(0x6B412Cu, p + 0x10);
    const uint32_t gp = reg(ctx, 28);
    g.st32(gp - 0x7AF8u, g.ld32(gp - 0x7AF8u) - 1);
    ret(ctx, p + 0x10);
}
} // namespace fn_00247998

// ===== 0x2479C8 PacketFlushVif2479C8 (was 002479c8_PacketFlushVif2479C8.cpp) =====
// 0x2479C8 PacketFlushVif2479C8() (puts VIF flushes in the DMA packet). Three times it opens a one-quad A+D GIF
// packet (0x247930(1)), adds the quad (0x3F, 0) (0x247998: register 0x3F, a no-op write), and calls the empty
// 0x247990. Between the rounds it makes room for one quad (0x22EF58(0, 1)) and puts a VIF quad at the packet pointer
// *(0x6B412C), moving it on by 0x10: first NOP / FLUSHE (0x10000000) / NOP / FLUSH (0x11000000), then NOP / FLUSHE /
// NOP / FLUSHA (0x13000000). The game builds them with ppacw from s0 = 0, s1 = 0x10000000 and the codes; only
// low words of zeroed registers reach the quads, so their upper halves (kept from the caller) never show.
// v0 is what the last 0x247998 left.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002479c8 {
PS2X_DECOMP(0x2479C8, PacketFlushVif2479C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    // the EE's ppacw rd, rs, rt: rd = {rt.w0, rt.w2, rs.w0, rs.w2}
    auto ppacw = [&](int rd, int rs, int rt)
    {
        uint32_t s[4], t[4];
        std::memcpy(s, &ctx->r[rs], 16);
        std::memcpy(t, &ctx->r[rt], 16);
        const uint32_t d[4] = {t[0], t[2], s[0], s[2]};
        std::memcpy(&ctx->r[rd], d, 16);
    };
    auto putVif = [&](int r) // the quad in register r at the packet pointer, which moves on
    {
        const uint32_t at = g.ld32(0x6B412Cu);
        std::memcpy(mem(rdram, at & ~15u), &ctx->r[r], 16); // port 5541: the packet is in the scratchpad
        setReg(ctx, 3, at + 0x10u);
        g.st32(0x6B412Cu, at + 0x10u);
    };
    auto openAD = [&]()
    {
        call(rdram, ctx, runtime, 0x247930u, {1});
        call(rdram, ctx, runtime, 0x247998u, {0x3F, 0});
    };

    openAD();
    setReg64(ctx, 16, 0); // s0 (low half; the upper half stays)
    call(rdram, ctx, runtime, 0x247990u);
    call(rdram, ctx, runtime, 0x22EF58u, {0, 1});
    setReg64(ctx, 4, 0x11000000u); // FLUSH
    setReg64(ctx, 17, 0x10000000u); // FLUSHE
    ppacw(4, 16, 4);
    ppacw(2, 16, 17);
    ppacw(4, 4, 2); // {FLUSHE, 0, FLUSH, 0}
    putVif(4);

    openAD();
    ppacw(17, 16, 17);
    call(rdram, ctx, runtime, 0x247990u);
    call(rdram, ctx, runtime, 0x22EF58u, {0, 1});
    setReg64(ctx, 3, 0x13000000u); // FLUSHA
    ppacw(16, 16, 3);
    ppacw(16, 16, 17); // {FLUSHE, 0, FLUSHA, 0}
    {
        const uint32_t at = g.ld32(0x6B412Cu);
        std::memcpy(mem(rdram, at & ~15u), &ctx->r[16], 16);
        setReg(ctx, 2, at + 0x10u);
        g.st32(0x6B412Cu, at + 0x10u);
    }

    openAD();
    call(rdram, ctx, runtime, 0x247990u);
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x20)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002479c8

// ===== 0x247AA8 PacketClearStrips247AA8 (was 00247aa8_PacketClearStrips247AA8.cpp) =====
// 0x247AA8 PacketClearStrips247AA8(skip): unless skip, adds a GS packet that fills the current camera raster
// (engine +0x60: width +0xC, height +0x10) in 16-pixel-wide strips: a flush (0x2479C8), a primitive block of
// width/16 * 4 + 0xC registers (0x247930), XYOFFSET 0, SCISSOR to the raster, FRAME / TEST / PRIM / RGBAQ settings
// built from the saved FRAME (0x6B34C8: base +0..8, width +16..21) and 0x6B34C0, then per strip two XYZ2 pairs
// (0x80 / 0x88 apart, 0x100 a strip), then the saved XYOFFSET / 0x42 / FRAME / SCISSOR values back (0x6B34D8,
// 0x6B3500, 0x6B34C8, 0x6B34E0), the block end (0x247990) and another flush. Always clears the word at 0x6B4138.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_00247aa8 {
PS2X_DECOMP(0x247AA8, PacketClearStrips247AA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[23], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t skip = arg(ctx, 0);

    const uint64_t savedFrame = g.ld64(0x6B34C8u);
    const uint64_t frameWidth = (static_cast<int64_t>(savedFrame) >> 16) & 0x3Fu;
    const uint64_t frameBase = savedFrame & 0x1FFu;
    const uint32_t engine = g.ld32(rw_engine::kGlobals);
    const uint32_t raster = g.ld32(engine + 0x60u);
    const int32_t height = static_cast<int32_t>(g.ld32(raster + 0x10u));
    const int32_t width = static_cast<int32_t>(g.ld32(raster + 0xCu));
    if (skip != 0)
    {
        setReg64(ctx, 3, frameWidth);
        setReg(ctx, 5, raster);
        setReg(ctx, 6, engine);
        g.st32(0x6B4138u, 0);
        return ret(ctx, static_cast<uint32_t>(frameBase));
    }

    auto add = [&](uint64_t reg, uint64_t value) // PacketAddQword(reg, value), both 64-bit
    {
        setReg64(ctx, 4, reg);
        setReg64(ctx, 5, value);
        call(rdram, ctx, runtime, 0x247998u, {});
    };
    auto sext = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const int32_t strips = width / 16;
    setReg(ctx, 5, raster);
    setReg(ctx, 6, engine);
    call(rdram, ctx, runtime, 0x2479C8u, {});
    call(rdram, ctx, runtime, 0x247930u, {static_cast<uint32_t>(strips) * 4u + 0xCu});
    add(0x18, 0);
    add(0x40, (sext(static_cast<uint32_t>(width)) << 16) | (sext(static_cast<uint32_t>(height) << 1) << 48));
    add(0x4E, g.ld64(0x6B34C0u) | 0x100000000ull);
    add(0x47, 0x30002u);
    add(0, 0x116u);
    add(1, 0x80808080u);
    add(0x4C, frameBase | (frameWidth << 16) | 0x3FFF0A000000ull);
    add(6, (frameWidth << 14) | (frameBase << 5) | 0xEA8A00000ull);
    add(0x14, 0x201u);
    if (strips > 0)
    {
        const uint64_t top = sext(static_cast<uint32_t>(height) << 5) << 16;
        const uint64_t bottom = sext((static_cast<uint32_t>(height) << 5) + 8u) << 16;
        uint64_t x0 = 8, x1 = 0x80, x2 = 0x88, x3 = 0x100;
        for (int32_t i = strips; i != 0; --i, x0 += 0x100, x1 += 0x100, x2 += 0x100, x3 += 0x100)
        {
            add(3, x0 | 0x80000u);
            add(5, x1);
            add(3, x2 | bottom);
            add(5, x3 | top);
        }
    }
    add(0x18, g.ld64(0x6B34D8u));
    add(0x42, g.ld64(0x6B3500u));
    add(0x4C, g.ld64(0x6B34C8u));
    add(0x40, g.ld64(0x6B34E0u));
    call(rdram, ctx, runtime, 0x247990u, {});
    call(rdram, ctx, runtime, 0x2479C8u, {});
    g.st32(0x6B4138u, 0);
    return retVoid(ctx);
}
} // namespace fn_00247aa8

// ===== 0x247CF8 PacketUploadClut247CF8 (was 00247cf8_PacketUploadClut247CF8.cpp) =====
// 0x247CF8 PacketUploadClut247CF8(palette, cbp, count): for a 16- or 256-entry palette (any other count does
// nothing), adds a GS image transfer to the packet: a flush (0x2479C8), a 4-register block (0x247930) with
// BITBLTBUF (destination cbp, width 1), TRXPOS 0, TRXREG 8x2 or 16x16 and TRXDIR 0, then an IMAGE GIF tag and the
// palette's quadwords: 4 as they are, or 64 with each 0x80-byte group in the GS CSM1 order (0, 1, 4, 5, 2, 3, 6, 7),
// with room asked for first (0x22EF58), and another flush. lq/sq: the low 4 address bits are ignored.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00247cf8 {
PS2X_DECOMP(0x247CF8, PacketUploadClut247CF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[19], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t palette = arg(ctx, 0), cbp = arg(ctx, 1), count = arg(ctx, 2);
    if (count != 0x100u && count != 0x10u)
        return ret(ctx, 0x10u); // v0 still holds the 16 it was compared with

    auto add = [&](uint64_t reg, uint64_t value) // PacketAddQword(reg, value)
    {
        setReg64(ctx, 4, reg);
        setReg64(ctx, 5, value);
        call(rdram, ctx, runtime, 0x247998u, {});
    };
    auto put = [&](uint64_t lo, uint64_t hi) // sq at the packet pointer (0x6B412C), which moves on
    {
        const uint32_t p = g.ld32(0x6B412Cu);
        g.st64(p & ~0xFu, lo);
        g.st64((p & ~0xFu) + 8u, hi);
        g.st32(0x6B412Cu, p + 0x10u);
    };
    auto copy = [&](uint32_t from) { put(g.ld64(from & ~0xFu), g.ld64((from & ~0xFu) + 8u)); };

    call(rdram, ctx, runtime, 0x2479C8u, {});
    call(rdram, ctx, runtime, 0x247930u, {4});
    add(0x50, (static_cast<uint64_t>(cbp) << 32) | 0x1000000000000ull);
    add(0x51, 0);
    if (count == 0x10u)
        add(0x52, 0x200000008ull);
    else
        add(0x52, 0x1000000010ull);
    add(0x53, 0);

    uint32_t from = palette;
    if (count == 0x10u)
    {
        call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, 5});
        put(0x1800000000008004ull, 0);
        for (int i = 0; i < 4; ++i, from += 0x10u)
            copy(from);
    }
    else
    {
        static const uint32_t kOrder[8] = {0x00, 0x10, 0x40, 0x50, 0x20, 0x30, 0x60, 0x70};
        call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, 0x41});
        put(0x1800000000008040ull, 0);
        for (int i = 0; i < 8; ++i, from += 0x80u)
            for (uint32_t at : kOrder)
                copy(from + at);
    }
    call(rdram, ctx, runtime, 0x2479C8u, {});
    return retVoid(ctx);
}
} // namespace fn_00247cf8

// ===== 0x247F70 SetDisplayParam247F70 (was 00247f70_SetDisplayParam247F70.cpp) =====
// 0x247F70 SetDisplayParam247F70(value): stores value at 0x6B34CC, calls 0x247930(1), then 0x247998(0x4C, the
// 64-bit word at 0x6B34C8, which now holds value in its high half).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_00247f70 {
PS2X_DECOMP(0x247F70, SetDisplayParam247F70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x10);
    g.st32(0x6B34CCu, arg(ctx, 0));
    call(rdram, ctx, runtime, 0x247930u, {1u});
    setReg64(ctx, 5, g.ld64(0x6B34C8u));
    return (static_cast<void>(call(rdram, ctx, runtime, 0x247998u, {0x4Cu})), retVoid(ctx));
}
} // namespace fn_00247f70

// ===== 0x247FA8 SendPacketToGs (was 00247fa8_SendPacketToGs.cpp) =====
// 0x247FA8 SendPacketToGs(data, size, extra, flags): sizes over 0x10000 report error {1, 0x24A120(0x32)} with
// 0x24A068 and return 0. Otherwise fills the request block in the engine globals at the offset in 0x6B4188 (+0x48
// size halfword, +0x4C data, +0x50 = 0x24, +0x54 = flags | 0x18, +0x58 extra) and sends it with
// 0x249038(block word +0, request, 1). Returns data when that worked, else 0.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00247fa8 {
PS2X_DECOMP(0x247FA8, SendPacketToGs, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint64_t data = reg64(ctx, 4);
    const uint32_t size = arg(ctx, 1), extra = arg(ctx, 2);
    setReg64(ctx, 8, reg64(ctx, 5));
    setReg64(ctx, 9, reg64(ctx, 6));
    if (size > 0x10000u)
    {
        const uint32_t error = stackFrame.at(0);
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        g.st32(error + 4, call(rdram, ctx, runtime, 0x24A120u, {0x32}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    const uint32_t offset = g.ld32(0x6B4188u);
    const uint32_t block = offset + rw_engine::kGlobals;
    const uint64_t flags = reg64(ctx, 7) | 0x18;
    setReg64(ctx, 7, flags);
    setReg(ctx, 3, 0x24);
    setReg(ctx, 2, block);
    const uint32_t channel = g.ld32(block);
    g.st32(block + 0x50, 0x24);
    g.st16(block + 0x48, static_cast<uint16_t>(size));
    g.st32(block + 0x58, extra);
    g.st32(block + 0x54, static_cast<uint32_t>(flags));
    g.st32(block + 0x4C, static_cast<uint32_t>(data));
    call(rdram, ctx, runtime, 0x249038u, {channel, offset + rw_engine::kGlobals + 0x48, 1});
    const uint64_t ok = reg64(ctx, 2);
    setReg64(ctx, 3, ok);
    if (ok == 0)
        return ret(ctx, 0);
    setReg64(ctx, 2, data);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00247fa8

// ===== 0x248058 ClearCurrentRecord48 (was 00248058_ClearCurrentRecord48.cpp) =====
// 0x248058 ClearCurrentRecord48(): in the current record (0x730FC8 + the offset at 0x6B4188): if its +0x4C is set,
// memset(+0x48, 0, 0x3C) and returns 1; else returns 0.
#include "ps2x_decomp.h"
namespace fn_00248058 {
PS2X_DECOMP(0x248058, ClearCurrentRecord48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t off = g.ld32(0x6B4188u);
    if (g.ld32(off + 0x730FC8u + 0x4C) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {off + 0x730FC8u + 0x48, 0, 0x3C});
    ret(ctx, 1);
}
} // namespace fn_00248058

// ===== 0x2480A8 Im2DRenderPrimitive2480A8 (was 002480a8_Im2DRenderPrimitive2480A8.cpp) =====
// 0x2480A8 Im2DRenderPrimitive2480A8(primType, vertices, count) (RenderWare RwIm2DRenderPrimitive, PS2 driver):
// with the Im2D module (engine + the word at 0x6B4188) open (+0x4C), fills its draw record at +0x54 {+0x20 the
// pipeline, +0x24 type, +0x28 vertices, +0x2C count}: lines (1) keep an even count, triangle lists (3) a multiple of
// 3 (C division, toward zero); the pipeline is the module's +0x10 / +0x14 / +4 / +0xC / +8 for types 1..5; another
// type reports error 0x25 and runs with a NULL pipeline. Then 0x249038(pipeline, record, 0) executes it: 1 when it
// ran, else 0. A closed module reports error 0x23 and gives 0.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_002480a8 {
PS2X_DECOMP(0x2480A8, Im2DRenderPrimitive2480A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t type = arg(ctx, 0), vertices = arg(ctx, 1);
    const int32_t count = static_cast<int32_t>(arg(ctx, 2));
    const uint32_t engine = rw_engine::kGlobals, error = frame.at(0);
    auto module = [&] { return engine + g.ld32(0x6B4188u); };
    // registers the game leaves for the callees (the fakes hash a0-t3)
    setReg(ctx, 7, static_cast<uint32_t>(count));
    setReg(ctx, 8, g.ld32(0x6B4188u));
    setReg(ctx, 9, engine);
    setReg(ctx, 10, 0x730000u);

    auto report = [&](uint32_t code)
    {
        g.st32(error, 1);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {code}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
    };
    if (g.ld32(module() + 0x4Cu) == 0)
    {
        report(0x23);
        return ret(ctx, 0);
    }
    const uint32_t record = module() + 0x54u;
    g.st32(record + 0x28u, vertices);
    g.st32(record + 0x20u, 0);
    g.st32(record + 0x24u, type);
    g.st32(record + 0x2Cu, static_cast<uint32_t>(count));
    switch (type)
    {
    case 1: // line list
        g.st32(record + 0x20u, g.ld32(module() + 0x10u));
        g.st32(record + 0x2Cu, static_cast<uint32_t>(count / 2 * 2));
        break;
    case 2:
        g.st32(record + 0x20u, g.ld32(module() + 0x14u));
        break;
    case 3: // triangle list
        g.st32(record + 0x20u, g.ld32(module() + 4u));
        g.st32(record + 0x2Cu, static_cast<uint32_t>(count - count % 3));
        break;
    case 4:
        g.st32(record + 0x20u, g.ld32(module() + 0xCu));
        break;
    case 5:
        g.st32(record + 0x20u, g.ld32(module() + 8u));
        break;
    default:
        g.st32(error, 1);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x25, type}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        break;
    }
    return ret(ctx, call(rdram, ctx, runtime, 0x249038u, {g.ld32(record + 0x20u), record, 0}) != 0 ? 1u : 0u);
}
} // namespace fn_002480a8

// ===== 0x248250 RunPluginFunction248250 (was 00248250_RunPluginFunction248250.cpp) =====
// 0x248250 RunPluginFunction248250(which) (runs one of an engine plugin's function slots through 0x249038): the
// plugin data is RwEngineInstance 0x730FC8 + *(0x6B4188). Unless its +0x4C is set (checked before the 0x249008 call)
// it reports error 0x23 and returns 0. Otherwise a request block at 0x730FC8 + gp - 0x6EE8 + 0x54 gets +0x20 the
// slot's function (which 1-7 = +0x10, +0x14, +4, +0xC, +8, -, +0x1C; 6 and others report error 0x25 and leave 0),
// +0x24 which, +0x28 0, +0x2C the halfword at +0x48 of the instance; then 0x249038(+0x20 function, block, 0) runs
// it. Returns 1 when that returns non-zero, else 0.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00248250 {
PS2X_DECOMP(0x248250, RunPluginFunction248250, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    static const uint32_t kAt[4] = {0x50, 0x40, 0x30, 0x20}; // s0-s3
    for (int i = 0; i < 4; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 4; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
        ret(ctx, v0);
    };
    const uint32_t sp = frame.at(0);
    const uint32_t gp = reg(ctx, 28);
    const uint32_t engine = 0x730FC8u;
    const uint64_t which64 = reg64(ctx, 4);
    const uint32_t which = static_cast<uint32_t>(which64);
    auto error = [&](uint32_t code)
    {
        g.st32(sp, 1);
        g.st32(sp + 4u, static_cast<uint32_t>(call(rdram, ctx, runtime, 0x24A120u, {code})));
        call(rdram, ctx, runtime, 0x24A068u, {sp});
    };

    const bool ready = g.ld32(g.ld32(0x6B4188u) + engine + 0x4Cu) != 0;
    call(rdram, ctx, runtime, 0x249008u);
    if (!ready)
    {
        error(0x23u);
        return finish(0);
    }
    const uint32_t at = g.ld32(gp - 0x6EE8u);
    const uint32_t block = engine + at + 0x54u;
    g.st32(block + 0x20u, 0);
    g.st32(block + 0x24u, which);
    g.st32(block + 0x28u, 0);
    g.st32(block + 0x2Cu, g.ld16(at + engine + 0x48u));
    static const uint32_t kSlot[8] = {0, 0x10, 0x14, 4, 0xC, 8, 0, 0x1C};
    if (which - 1u < 7u && which != 6u)
        g.st32(block + 0x20u, g.ld32(g.ld32(0x6B4188u) + engine + kSlot[which]));
    else
    {
        setReg64(ctx, 5, which64);
        error(0x25u);
    }
    setReg(ctx, 6, 0);
    if (call(rdram, ctx, runtime, 0x249038u, {g.ld32(block + 0x20u), block}) == 0)
        return finish(0);
    finish(1);
}
} // namespace fn_00248250

// ===== 0x248420 GetPluginGlobal248420 (was 00248420_GetPluginGlobal248420.cpp) =====
// Placeholder with no code (decomp cleanup thread, 2026-11-19): this address was written twice, by batch 0776 here and
// earlier in 00248420_GetPluginOffset248420.cpp, which stays. Both registered the same address. The removed copy is in
// decomp/removed/00248420_GetPluginGlobal248420.cpp. The file stays only because BATCHES.txt is append only and a 0776 line names it.
namespace fn_00248420 {
} // namespace fn_00248420

// ===== 0x248420 GetPluginOffset248420 (was 00248420_GetPluginOffset248420.cpp) =====
// 0x248420 GetPluginOffset248420(which): one of seven words (which 1-7) of the block at the engine instance
// (0x730FC8) + *(0x6B4188): 1 +0x10, 2 +0x14, 3 +4, 4 +0xC, 5 +8, 6 +0x18, 7 +0x1C. Any other value sets the error
// {1, 0x24A120(0x25, which)} (0x24A068) and gives 0.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00248420 {
PS2X_DECOMP(0x248420, GetPluginOffset248420, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    static const uint32_t kField[7] = {0x10, 0x14, 4, 0xC, 8, 0x18, 0x1C};
    const uint32_t which = reg(ctx, 4);
    uint32_t result = 0;
    if (static_cast<uint64_t>(sext(which - 1u)) < 7u)
        result = g.ld32(0x730FC8u + g.ld32(0x6B4188u) + kField[which - 1u]);
    else
    {
        setReg64(ctx, 16, 0); // s0 (callees save it)
        const uint32_t error = frame.at(0);
        g.st32(error, 1);
        setReg64(ctx, 5, reg64(ctx, 4));
        setReg64(ctx, 4, 0x25);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
    }
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x20)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
    setReg64(ctx, 2, sext(result));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00248420

// ===== 0x248558 SetCurrent730FC8 (was 00248558_SetCurrent730FC8.cpp) =====
// 0x248558 SetCurrent730FC8(p): p != 0: the word at 0x730FC8 + the offset at gp-0x6EE8 = p. p == 0: the current slot
// (0x730FC8 + the offset at 0x6B4188) goes back to its saved value (slot +0x20). Returns the current slot's value.
#include "ps2x_decomp.h"
namespace fn_00248558 {
PS2X_DECOMP(0x248558, SetCurrent730FC8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    const uint32_t off = g.ld32(reg(ctx, 28) - 0x6EE8u);
    if (p != 0)
        g.st32(0x730FC8u + off, p);
    else
    {
        const uint32_t slot = 0x730FC8u + g.ld32(0x6B4188u);
        g.st32(slot, g.ld32(slot + 0x20));
    }
    ret(ctx, g.ld32(0x730FC8u + g.ld32(0x6B4188u)));
}
} // namespace fn_00248558

// ===== 0x2485B8 SetPluginFunction2485B8 (was 002485b8_SetPluginFunction2485B8.cpp) =====
// 0x2485B8 SetPluginFunction2485B8(fn, which) (sets one of seven function slots in an engine plugin's data at
// RwEngineInstance 0x730FC8 + *(0x6B4188)): slots 1-7 are at +0x10, +0x14, +4, +0xC, +8, +0x18, +0x1C (the game's
// jump tables, 0x6AB6B0 / 0x6AB6D0), each with its default 0x20 further on. A function is stored and returned; NULL
// puts the default back (or 0 when there is none) and returns it (read back from the slot for +4 / +8, from the
// default for the others: the same value). Any other slot number reports
// error 0x25 (0x24A120 / 0x24A068) and returns 0.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002485b8 {
PS2X_DECOMP(0x2485B8, SetPluginFunction2485B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    auto finish = [&](uint64_t v0)
    {
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t sp = frame.at(0);
    const uint64_t fn = reg64(ctx, 4);
    static const uint32_t kSlot[8] = {0, 0x10, 0x14, 4, 0xC, 8, 0x18, 0x1C};
    auto data = [&]() { return g.ld32(0x6B4188u) + 0x730FC8u; };

    setReg64(ctx, 6, fn);
    if (reg(ctx, 5) - 1u >= 7u)
    {
        g.st32(sp, 1);
        g.st32(sp + 4u, static_cast<uint32_t>(call(rdram, ctx, runtime, 0x24A120u, {0x25u})));
        call(rdram, ctx, runtime, 0x24A068u, {sp});
        return finish(0);
    }
    if (fn != 0)
    {
        g.st32(data() + kSlot[reg(ctx, 5)], static_cast<uint32_t>(fn));
        return finish(fn);
    }
    const uint32_t slot = kSlot[reg(ctx, 5)];
    const uint32_t d = data();
    g.st32(d + slot, g.ld32(d + 0x20u + slot)); // the default, or 0
    finish(sext(g.ld32(data() + (slot <= 8u ? slot : 0x20u + slot))));
}
} // namespace fn_002485b8

// ===== 0x2488F8 GetSlot731010 (was 002488f8_GetSlot731010.cpp) =====
// 0x2488F8 GetSlot731010(): the word at 0x6B4188, plus 0x731010 (an address in the slot block at 0x730FC8).
#include "ps2x_decomp.h"
namespace fn_002488f8 {
PS2X_DECOMP(0x2488F8, GetSlot731010, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, 0x731010u + g.ld32(0x6B4188u));
}
} // namespace fn_002488f8

// ===== 0x248910 CloseEngineLists (was 00248910_CloseEngineLists.cpp) =====
// 0x248910 CloseEngineLists(x): 0x249A50(0x730FEC + offset) and 0x249A40(0x730FE8 + offset) for the module offset at
// 0x6B4188, then counts down 0x6B418C; returns x.
#include "ps2x_decomp.h"
namespace fn_00248910 {
PS2X_DECOMP(0x248910, CloseEngineLists, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x249A50u, {g.ld32(0x6B4188u) + 0x730FECu});
    call(rdram, ctx, runtime, 0x249A40u, {g.ld32(0x6B4188u) + 0x730FE8u});
    const uint32_t count = g.ld32(0x6B418Cu) - 1u;
    g.st32(0x6B418Cu, count);
    setReg(ctx, 3, count);
    setReg(ctx, 1, 0x6B0000u);
    return ret(ctx, x);
}
} // namespace fn_00248910

// ===== 0x248980 OpenGsModule248980 (was 00248980_OpenGsModule248980.cpp) =====
// 0x248980 OpenGsModule248980(x, offset, y): counts the open at 0x6B418C, stores offset at 0x6B4188 and the
// engine-globals block address at gp-0x7AF4, clears the 0x84-byte block (0x3124F4 memset), then initialises its
// +0x20 (0x249A48) and +0x24 (0x249A58, using the offset at gp-0x6EE8). Returns x when both worked; otherwise calls
// 0x248910(x, offset, y) and returns 0.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00248980 {
PS2X_DECOMP(0x248980, OpenGsModule248980, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50);
    const uint64_t x = reg64(ctx, 4);
    const uint32_t offset = arg(ctx, 1), y = arg(ctx, 2);
    const uint32_t gp = reg(ctx, 28);
    const uint32_t count = g.ld32(0x6B418Cu) + 1;
    const uint32_t block = offset + rw_engine::kGlobals;
    g.st32(0x6B418Cu, count);
    g.st32(0x6B4188u, offset);
    g.st32(gp - 0x7AF4u, block);
    setReg(ctx, 3, count);
    call(rdram, ctx, runtime, 0x3124F4u, {block, 0, 0x84});
    setReg(ctx, 3, g.ld32(0x6B4188u));
    call(rdram, ctx, runtime, 0x249A48u, {g.ld32(0x6B4188u) + rw_engine::kGlobals + 0x20});
    const uint64_t ok1 = reg64(ctx, 2);
    const uint32_t other = g.ld32(gp - 0x6EE8u);
    setReg(ctx, 2, other);
    if (ok1 != 0)
    {
        call(rdram, ctx, runtime, 0x249A58u, {other + rw_engine::kGlobals + 0x24});
        if (reg64(ctx, 2) != 0)
        {
            setReg64(ctx, 2, x);
            ctx->pc = reg(ctx, 31);
            return;
        }
    }
    call(rdram, ctx, runtime, 0x248910u, {static_cast<uint32_t>(x), offset, y});
    ret(ctx, 0);
}
} // namespace fn_00248980

// ===== 0x248A40 SetGlobal6B4190AndCall248B20 (was 00248a40_SetGlobal6B4190AndCall248B20.cpp) =====
// 0x248A40 SetGlobal6B4190AndCall248B20(obj, value): stores value at 0x6B4190, then 0x248B20(obj, value); returns obj
// when that gives non-zero, else 0.
#include "ps2x_decomp.h"
namespace fn_00248a40 {
PS2X_DECOMP(0x248A40, SetGlobal6B4190AndCall248B20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    g.st32(0x6B4190u, arg(ctx, 1));
    setReg(ctx, 1, 0x6B0000u);
    call(rdram, ctx, runtime, 0x248B20u);
    return ret(ctx, reg64(ctx, 2) != 0 ? obj : 0u);
}
} // namespace fn_00248a40

// ===== 0x248A78 PassTo248AB0 (was 00248a78_PassTo248AB0.cpp) =====
// 0x248A78 PassTo248AB0(x): calls 0x248AB0 with the same arguments. Returns x.
#include "ps2x_decomp.h"
namespace fn_00248a78 {
PS2X_DECOMP(0x248A78, PassTo248AB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t x = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x248AB0u);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00248a78

// ===== 0x248AA0 Return1_248AA0 (was 00248aa0_Return1_248AA0.cpp) =====
// 0x248AA0 Return1_248AA0(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_00248aa0 {
PS2X_DECOMP(0x248AA0, Return1_248AA0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_00248aa0

// ===== 0x248AA8 DoNothing_248AA8 (was 00248aa8_DoNothing_248AA8.cpp) =====
// 0x248AA8 DoNothing_248AA8(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00248aa8 {
PS2X_DECOMP(0x248AA8, DoNothing_248AA8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00248aa8

// ===== 0x248AB0 ReleaseScratchState248AB0 (was 00248ab0_ReleaseScratchState248AB0.cpp) =====
// 0x248AB0 ReleaseScratchState248AB0(): when the flag at gp-0x7AE8 is set: 0x24C418(the word at engine globals
// (0x730FC8) + *0x6B4190), clears that word, 0x249750(the word at gp-0x7AE4), then clears gp-0x7AE4 and gp-0x7AE8.
// Returns 1 either way.
#include "ps2x_decomp.h"
namespace fn_00248ab0 {
PS2X_DECOMP(0x248AB0, ReleaseScratchState248AB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t gp = reg(ctx, 28);
    if (g.ld32(gp - 0x7AE8u) == 0)
        return ret(ctx, 1);
    const uint32_t globals = 0x730FC8u;
    call(rdram, ctx, runtime, 0x24C418u, {g.ld32(g.ld32(0x6B4190u) + globals)});
    g.st32(g.ld32(0x6B4190u) + globals, 0);
    call(rdram, ctx, runtime, 0x249750u, {g.ld32(gp - 0x7AE4u)});
    g.st32(gp - 0x7AE4u, 0);
    g.st32(gp - 0x7AE8u, 0);
    return ret(ctx, 1);
}
} // namespace fn_00248ab0

// ===== 0x248B20 OpenPacketModule (was 00248b20_OpenPacketModule.cpp) =====
// 0x248B20 OpenPacketModule(): does nothing (returns 0) when already open (gp-0x7AE8). Otherwise opens the DMA
// channel 0x2497E0(gp-0x7AF0) into gp-0x7AE4 and creates the packet free list 0x24C338(0x34, gp-0x7AE0, 4,
// gp-0x7ADC, 0x704180, 0x40409) into the engine-globals word at the offset in 0x6B4190. If the list failed, closes
// the channel (0x249750) and returns 0. Else stores gp-0x7AEC at block +0x38, sets up the list at block +4
// (0x2498C8), marks the module open, clears block +0x30 / +0x34 and returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00248b20 {
PS2X_DECOMP(0x248B20, OpenPacketModule, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint32_t gp = reg(ctx, 28);
    if (g.ld32(gp - 0x7AE8u) != 0)
        return ret(ctx, 0);
    const uint32_t channel = call(rdram, ctx, runtime, 0x2497E0u, {g.ld32(gp - 0x7AF0u)});
    const uint64_t okc = reg64(ctx, 2);
    g.st32(gp - 0x7AE4u, channel);
    if (okc == 0)
        return ret(ctx, 0);
    const uint32_t list = call(rdram, ctx, runtime, 0x24C338u,
                               {0x34, g.ld32(gp - 0x7AE0u), 4, g.ld32(gp - 0x7ADCu), 0x704180u, 0x40409u});
    const uint64_t okl = reg64(ctx, 2);
    const uint32_t offset = g.ld32(0x6B4190u);
    const uint32_t block = offset + rw_engine::kGlobals;
    setReg(ctx, 5, offset);
    setReg(ctx, 3, block);
    g.st32(block, list);
    if (okl == 0)
    {
        call(rdram, ctx, runtime, 0x249750u, {g.ld32(gp - 0x7AE4u)});
        g.st32(gp - 0x7AE4u, 0);
        return ret(ctx, 0);
    }
    const uint32_t v = g.ld32(gp - 0x7AECu);
    setReg(ctx, 2, v);
    g.st32(block + 0x38, v);
    call(rdram, ctx, runtime, 0x2498C8u, {offset + rw_engine::kGlobals + 4});
    const uint32_t block2 = g.ld32(0x6B4190u) + rw_engine::kGlobals;
    g.st32(gp - 0x7AE8u, 1);
    setReg(ctx, 3, block2);
    g.st32(block2 + 0x30, 0);
    g.st32(block2 + 0x34, 0);
    ret(ctx, 1);
}
} // namespace fn_00248b20

// ===== 0x248BE0 RemoveArrayEntry248BE0 (was 00248be0_RemoveArrayEntry248BE0.cpp) =====
// 0x248BE0 RemoveArrayEntry248BE0(entry, array) (RenderWare, an array of 0x28-byte entries {+0 object, +4 index count,
// +8 index pointer, +0x1C pointer, +0x20 / +0x24 extra block and size}; array {+0 flag, +4 count, +8 entries}): takes
// entry out and returns it, with the count one less.
// With flag 0 the entry is only released: the object's +0x14 callback, its reference count (+0x3C) down, at 0 its +0xC
// callback and, when +0x38 is set, free and entry +0 cleared; the extra block freed; the entry zeroed (memset).
// Otherwise the extra block is freed, and the object too (entry +0 cleared) when its count is already 0 and +0x38 is
// set; then the entries after it move down, with their 0x80-byte blocks (after the entries, at entries + 0x28 * n,
// n = the module's +0x38, module offset at 0x6B4190) and 12-byte records (after the blocks; this copy starts at record
// 0, not at the entry's) and +8 / +0x1C pointed back by one block / record; last, every entry's indices: the removed
// index becomes -1, larger ones one less. The entry's index is (entry - entries) / 40 the game's way (times
// 0xCCCCCCCD, >> 3).
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_00248be0 {
PS2X_DECOMP(0x248BE0, RemoveArrayEntry248BE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t entry = reg(ctx, 4), array = reg(ctx, 5);
    const uint64_t entryv = reg64(ctx, 4);
    auto free = [&](uint32_t p) { call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {p}); };
    auto move = [&](uint32_t dst, uint32_t src, uint32_t n) // the game's ld / sd (or ldl / ldr) copies, forward
    {
        for (uint32_t i = 0; i < n; ++i)
            g.st8(dst + i, g.ld8(src + i));
    };

    if (g.ld32(array) == 0)
    {
        const uint32_t onDestroy = g.ld32(g.ld32(entry) + 0x14u);
        if (onDestroy != 0)
            call(rdram, ctx, runtime, onDestroy, {});
        const uint32_t object = g.ld32(entry);
        g.st32(object + 0x3Cu, g.ld32(object + 0x3Cu) - 1u);
        uint32_t o = g.ld32(entry);
        if (g.ld32(o + 0x3Cu) == 0)
        {
            const uint32_t onLast = g.ld32(o + 0xCu);
            if (onLast != 0)
            {
                call(rdram, ctx, runtime, onLast, {o});
                o = g.ld32(entry);
            }
            if (g.ld32(o + 0x38u) != 0)
            {
                free(o);
                g.st32(entry, 0);
            }
        }
        const uint32_t extra = g.ld32(entry + 0x20u);
        if (extra != 0)
        {
            free(extra);
            g.st32(entry + 0x20u, 0);
            g.st32(entry + 0x24u, 0);
        }
        call(rdram, ctx, runtime, 0x3124F4u, {entry, 0, 0x28});
    }
    else
    {
        const uint32_t extra = g.ld32(entry + 0x20u);
        if (extra != 0)
        {
            free(extra);
            g.st32(entry + 0x20u, 0);
            g.st32(entry + 0x24u, 0);
        }
        const uint32_t o = g.ld32(entry);
        if (g.ld32(o + 0x3Cu) == 0 && g.ld32(o + 0x38u) != 0)
        {
            free(o);
            g.st32(entry, 0);
        }
        const uint32_t entries = g.ld32(array + 8u);
        const uint32_t index = static_cast<uint32_t>(static_cast<int32_t>((entry - entries) * 0xCCCCCCCDu) >> 3);
        auto last = [&]() { return g.ld32(array + 4u) - 1u; };
        if (index < last())
        {
            auto slots = [&]() { return g.ld32(g.ld32(0x6B4190u) + rw_engine::kGlobals + 0x38u); };
            uint32_t n = slots();
            uint32_t at = entries + n * 0x28u + (index << 7);
            for (uint32_t i = index; i < last(); ++i, at += 0x80u) // the 0x80-byte blocks
                move(at, at + 0x80u, 0x80u);
            n = slots();
            at = g.ld32(array + 8u) + n * 0x28u + (n << 7);
            for (uint32_t i = index; i < last(); ++i, at += 0xCu) // the 12-byte records, from record 0
                move(at, at + 0xCu, 0xCu);
            for (uint32_t i = index; i < last(); ++i) // the entries, pointing one block / record back
            {
                const uint32_t e = g.ld32(array + 8u) + i * 0x28u;
                move(e, e + 0x28u, 0x28u);
                const uint32_t e8 = i * 0x28u + g.ld32(array + 8u);
                g.st32(e8 + 8u, g.ld32(e8 + 8u) - 0x80u);
                const uint32_t e1c = i * 0x28u + g.ld32(array + 8u);
                g.st32(e1c + 0x1Cu, g.ld32(e1c + 0x1Cu) - 0xCu);
            }
            if (last() != 0)
                for (uint32_t i = 0; i < last(); ++i) // the indices: the removed one -> -1, larger ones one less
                {
                    if (g.ld32(i * 0x28u + g.ld32(array + 8u) + 4u) == 0)
                        continue;
                    for (uint32_t k = 0;;)
                    {
                        const uint32_t p = g.ld32(i * 0x28u + g.ld32(array + 8u) + 8u) + (k << 2);
                        const uint32_t v = g.ld32(p);
                        if (v >= index)
                            g.st32(p, v == index ? 0xFFFFFFFFu : v - 1u);
                        ++k;
                        if (k >= g.ld32(i * 0x28u + g.ld32(array + 8u) + 4u))
                            break;
                    }
                }
        }
    }
    g.st32(array + 4u, g.ld32(array + 4u) - 1u);
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x20)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 2, entryv);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00248be0

// ===== 0x249008 GetWordGp7AE4 (was 00249008_GetWordGp7AE4.cpp) =====
// 0x249008 GetWordGp7AE4(): returns the word at gp-0x7AE4.
#include "ps2x_decomp.h"
namespace fn_00249008 {
PS2X_DECOMP(0x249008, GetWordGp7AE4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(reg(ctx, 28) - 0x7AE4u));
}
} // namespace fn_00249008

// ===== 0x249038 StreamObjectWithState (was 00249038_StreamObjectWithState.cpp) =====
// 0x249038 StreamObjectWithState(object, userData, resolveFirst): when resolveFirst and the context at gp-0x7AE4
// has +0x18 set, resolves it first (0x2496A0). Then fills the global stream state at 0x735600 (object, ok = 1,
// userData at +0x10, 0x249008() at +0x14), clears object+0x10 and calls object's handler (vtable +4 of the
// object at object+8) with (that object, &state+0x10); a 0 result clears ok. If object+0x10 is now 2 or more it is
// set to 2 and 0x24F9A0(object+0x14) runs. Clears the state and returns object when ok, else NULL.
#include "ps2x_decomp.h"
namespace fn_00249038 {
PS2X_DECOMP(0x249038, StreamObjectWithState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0), userData = arg(ctx, 1);
    if (reg64(ctx, 6) != 0) {
        const uint32_t context = g.ld32(reg(ctx, 28) - 0x7AE4u);
        setReg(ctx, 4, context);
        if (g.ld32(context + 0x18u) != 0)
            call(rdram, ctx, runtime, 0x2496A0u);
    }
    const uint32_t state = 0x735600u;
    g.st32(state, object);
    g.st32(state + 8u, 1);
    g.st32(state + 0x10u, userData);
    g.st32(state + 0x14u, call(rdram, ctx, runtime, 0x249008u));
    g.st32(object + 0x10u, 0);
    const uint32_t handlerObject = g.ld32(object + 8u);
    if (call(rdram, ctx, runtime, g.ld32(g.ld32(handlerObject) + 4u), {handlerObject, state + 0x10u}) == 0)
        g.st32(state + 8u, 0);
    if (g.ld32(object + 0x10u) >= 2) {
        g.st32(object + 0x10u, 2);
        call(rdram, ctx, runtime, 0x24F9A0u, {g.ld32(object + 0x14u)});
    }
    const uint32_t ok = g.ld32(state + 8u);
    g.st32(state, 0);
    g.st32(state + 0x10u, 0);
    g.st32(state + 0x14u, 0);
    setReg(ctx, 3, ok);
    return ret(ctx, ok != 0 ? object : 0);
}
} // namespace fn_00249038

// ===== 0x249108 RxPipelineCreate (was 00249108_RxPipelineCreate.cpp) =====
// 0x249108 RxPipelineCreate() (RenderWare): takes a pipeline (0x34 bytes) from the pipeline module's free list
// (module at RwEngineInstance + the offset in 0x6B4190, free list at +0; memoryFuncs freeListAlloc with hint
// 0x30409), clears it (0x3124F4 memset) and returns it. Out of memory: reports error 0x80000013 (E_RW_NOMEM,
// 0x24A120 with size 0x34, then 0x24A068 RwError on an error record {1, code} on the stack) and returns NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00249108 {
PS2X_DECOMP(0x249108, RxPipelineCreate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kModuleOffset = 0x6B4190u;
    const uint32_t module = g.ld32(kModuleOffset) + rw_engine::kGlobals;
    setReg(ctx, 3, module);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {g.ld32(module), 0x30409u});
    const uint64_t pipeline = reg64(ctx, 2);
    setReg64(ctx, 4, pipeline);
    if (pipeline == 0)
    {
        const uint32_t errorRecord = stackFrame.at(0);
        g.st32(errorRecord, 1);
        call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, 0x34u});
        g.st32(errorRecord + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {errorRecord});
        return ret(ctx, 0);
    }
    setReg64(ctx, 5, 0);
    setReg(ctx, 6, 0x34u);
    call(rdram, ctx, runtime, 0x3124F4u);
    g.st32(static_cast<uint32_t>(pipeline), 0);
    setReg64(ctx, 2, pipeline);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00249108

// ===== 0x249198 DestroyPacketChain (was 00249198_DestroyPacketChain.cpp) =====
// 0x249198 DestroyPacketChain(chain): NULL does nothing (v0 is left as it was). Otherwise releases each of its
// count (+4) 0x28-byte packets (array +8) with 0x248BE0(packet, chain), clears +8, frees the buffer at +0x20 (engine
// free hook) and clears +0x20 / +0x24, then returns chain to the free list in the engine-globals word at the offset
// in 0x6B4190 (RwFreeList free hook 0x7310E4), whose result it returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00249198 {
PS2X_DECOMP(0x249198, DestroyPacketChain, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60);
    const uint32_t chain = arg(ctx, 0);
    if (chain == 0)
    {
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t count = g.ld32(chain + 4);
    uint32_t packet = g.ld32(chain + 8);
    if (count != 0)
    {
        uint32_t i = 0;
        do
        {
            call(rdram, ctx, runtime, 0x248BE0u, {packet, chain});
            ++i;
            packet += 0x28;
        } while (i < count);
    }
    const uint32_t buffer = g.ld32(chain + 0x20);
    g.st32(chain + 8, 0);
    if (buffer != 0)
    {
        const uint32_t fn = g.ld32(rw_engine::kFree);
        setReg(ctx, 3, rw_engine::kGlobals);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {buffer});
        g.st32(chain + 0x20, 0);
        g.st32(chain + 0x24, 0);
    }
    const uint32_t slot = g.ld32(0x6B4190u) + rw_engine::kGlobals;
    setReg(ctx, 3, slot);
    const uint32_t fn = g.ld32(rw_engine::kFreeListFree);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {g.ld32(slot), chain});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00249198

// ===== 0x249250 SlotArrayGrow249250 (was 00249250_SlotArrayGrow249250.cpp) =====
// 0x249250 SlotArrayGrow249250(array) (engine heap bookkeeping): hands out the next 8-byte slot of an array (+0xC
// data, +0x10 capacity, +0x14 used). A full array grows by 0x20 slots (RwRealloc, engine globals + 0x110, hint
// 0x1030409); when it moved, each used slot's owner (slot +4) gets its back pointer (+0xC) updated. A failed realloc
// reports error 0x80000013 with the byte count (0x24A120 / 0x24A068), takes the capacity back and gives NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_00249250 {
PS2X_DECOMP(0x249250, SlotArrayGrow249250, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    // the game's own frame holds what its prologue saved (the error report gets a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16); // s2 (sq)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16); // s1 (sq)
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16); // s0 (sq)
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t array = arg(ctx, 0), used = g.ld32(array + 0x14u);
    uint32_t data = g.ld32(array + 0xCu);
    if (!(used < g.ld32(array + 0x10u)))
    {
        const uint32_t capacity = g.ld32(array + 0x10u) + 0x20u;
        g.st32(array + 0x10u, capacity);
        const uint32_t old = data;
        data = call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0x110u), {old, capacity << 3, 0x1030409u});
        if (data == 0)
        {
            const uint32_t error = frame.at(0);
            g.st32(error, 1);
            setReg(ctx, 2, 1);
            g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, g.ld32(array + 0x10u) << 3}));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            const uint32_t back = g.ld32(array + 0x10u) - 0x20u;
            setReg(ctx, 3, back);
            g.st32(array + 0x10u, back);
            return ret(ctx, 0);
        }
        setReg(ctx, 2, g.ld32(array + 0xCu));
        if (data != g.ld32(array + 0xCu) && used != 0)
        {
            uint32_t slot = data;
            for (uint32_t i = used; i != 0; --i, slot += 8u)
            {
                const uint32_t owner = g.ld32(slot + 4u);
                setReg(ctx, 2, owner);
                g.st32(owner + 0xCu, slot);
            }
            setReg(ctx, 3, slot);
        }
        g.st32(array + 0xCu, data);
    }
    if (data == 0)
        return ret(ctx, 0);
    const uint32_t n = g.ld32(array + 0x14u);
    setReg(ctx, 3, n << 3);
    g.st32(array + 0x14u, n + 1u);
    return ret(ctx, data + (n << 3));
}
} // namespace fn_00249250

// ===== 0x249358 SwapRemove8 (was 00249358_SwapRemove8.cpp) =====
// 0x249358 SwapRemove8(array, item): array = {..., entries +0xC, count +0x14} of 8-byte entries {?, owner +4}: the
// last entry is copied over item (unless item is the last), the moved entry's owner->+0xC is pointed at item, and
// the count goes down by one. Returns the new count.
#include "ps2x_decomp.h"
namespace fn_00249358 {
PS2X_DECOMP(0x249358, SwapRemove8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t array = arg(ctx, 0), item = arg(ctx, 1);
    const uint32_t last = g.ld32(array + 0xC) + (g.ld32(array + 0x14) << 3) - 8;
    if (last != item)
    {
        uint8_t buf[8];
        for (uint32_t i = 0; i < 8; ++i)
            buf[i] = g.ld8(last + i);
        for (uint32_t i = 0; i < 8; ++i)
            g.st8(item + i, buf[i]);
        g.st32(g.ld32(item + 4) + 0xC, item);
    }
    const uint32_t count = g.ld32(array + 0x14) - 1;
    g.st32(array + 0x14, count);
    ret(ctx, count);
}
} // namespace fn_00249358

// ===== 0x2493A0 AllocAligned128 (was 002493a0_AllocAligned128.cpp) =====
// 0x2493A0 AllocAligned128(size): block = RwMalloc(size + 0x8B, hint 0x01040409); if that worked, block->size (+4) =
// size, block->word_8 = 0 and block->aligned (+0) = (block + 0x8B) rounded down to 128 bytes. Returns block.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002493a0 {
PS2X_DECOMP(0x2493A0, AllocAligned128, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t size = arg(ctx, 0);
    const uint32_t rwMalloc = g.ld32(rw_engine::kMalloc);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, rwMalloc);
    call(rdram, ctx, runtime, rwMalloc, {size + 0x8Bu, 0x01040409u});
    const uint64_t block = reg64(ctx, 2);
    if (block != 0)
    {
        const uint32_t b = static_cast<uint32_t>(block);
        g.st32(b + 4u, size);
        g.st32(b + 8u, 0);
        g.st32(b, (b + 0x8Bu) & ~0x7Fu);
    }
    setReg64(ctx, 2, block);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002493a0

// ===== 0x249400 RwFreeIfAny (was 00249400_RwFreeIfAny.cpp) =====
// 0x249400 RwFreeIfAny(p): frees p with RenderWare's free function (memoryFuncs.rwfree) unless p (the whole
// register) is NULL. Returns what that returns; with NULL, v0 is left as it was.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00249400 {
PS2X_DECOMP(0x249400, RwFreeIfAny, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10);
    if (reg64(ctx, 4) == 0)
        return retVoid(ctx);
    const uint32_t rwFree = g.ld32(rw_engine::kFree);
    setReg(ctx, 2, rwFree);
    call(rdram, ctx, runtime, rwFree);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00249400

// ===== 0x249428 HeapInitBlock249428 (was 00249428_HeapInitBlock249428.cpp) =====
// 0x249428 HeapInitBlock249428(heap, prev, size) (RenderWare/engine heap): 0x249250(size) gives the free-list head
// (0 gives 0). The heap's memory (+0 base, +4 length) gets a cleared 16-byte header, copied with the next 16 bytes
// to a 32-byte footer at the end; the block at base + 0x20 links back to base (+0), forward to the footer (+4),
// has the free size (end - 0x40 - (base + 0x20)) at +8 and the head at +0xC, and becomes the head's first block
// (head +4, head +0 = its size). A previous heap (prev) gets linked to this one through its footer. Returns 1.
#include "ps2x_decomp.h"
namespace fn_00249428 {
PS2X_DECOMP(0x249428, HeapInitBlock249428, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    const uint32_t heap = arg(ctx, 0), prev = arg(ctx, 1);
    const uint32_t head = call(rdram, ctx, runtime, 0x249250u, {arg(ctx, 2)});
    setReg(ctx, 7, head);
    if (head == 0)
        return ret(ctx, 0);
    const uint32_t base = g.ld32(heap), end = base + g.ld32(heap + 4u);
    g.st32(base + 4u, 0);
    g.st32(base + 0u, 0);
    g.st32(base + 8u, 0);
    g.st32(base + 0xCu, 0);
    const uint32_t block = base + 0x20u, footer = end - 0x20u;
    uint64_t q[4];
    for (int i = 0; i < 4; ++i) // ldl/ldr then sdl/sdr: any alignment
    {
        uint64_t v = 0;
        for (int b = 7; b >= 0; --b)
            v = (v << 8) | g.ld8(base + 8u * i + b);
        q[i] = v;
    }
    for (int i = 0; i < 4; ++i)
        for (int b = 0; b < 8; ++b)
            g.st8(footer + 8u * i + b, static_cast<uint8_t>(q[i] >> (8 * b)));
    const uint32_t freeSize = (end - 0x40u) - block;
    g.st32(base + 4u, block);
    g.st32(base + 0x20u, base);
    g.st32(block + 4u, footer);
    g.st32(footer, block);
    g.st32(block + 8u, freeSize);
    g.st32(block + 0xCu, head);
    g.st32(head + 4u, block);
    g.st32(head, g.ld32(block + 8u));
    // the registers as the game leaves them
    setReg64(ctx, 8, q[0]);
    setReg64(ctx, 9, q[1]);
    setReg64(ctx, 10, q[2]);
    setReg64(ctx, 11, q[3]);
    setReg(ctx, 4, end);
    setReg(ctx, 5, footer);
    setReg(ctx, 6, base);
    setReg(ctx, 3, block);
    if (prev != 0)
    {
        const uint32_t link = g.ld32(prev) + g.ld32(prev + 4u) - 0x20u;
        setReg(ctx, 3, g.ld32(prev + 4u));
        g.st32(link + 4u, base);
        g.st32(base, link);
    }
    return ret(ctx, 1);
}
} // namespace fn_00249428

// ===== 0x249518 HeapFreeBlock249518 (was 00249518_HeapFreeBlock249518.cpp) =====
// 0x249518 HeapFreeBlock249518(heap, data): gives a heap block back (the 0x20-byte header sits before data: +0 prev
// block, +4 next block, +8 size, +0xC its slot in the heap's free-slot array, 0 while in use; a slot is {+0 size,
// +4 block}). A free neighbour is merged in (the header's 0x20 bytes join the size): with both free, the next
// block's slot is dropped (0x249358) and prev swallows both; with one free, it swallows / is swallowed; with
// neither, the block gets a new slot from 0x249250 (none left: it stays out of the list).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00249518 {
PS2X_DECOMP(0x249518, HeapFreeBlock249518, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t data = arg(ctx, 1);
    const uint32_t block = data - 0x20u;
    const uint32_t prev = g.ld32(block);
    const bool prevFree = prev != 0 && g.ld32(prev + 0xCu) != 0;
    const uint32_t next = g.ld32(block + 4u);
    const bool nextFree = next != 0 && g.ld32(next + 0xCu) != 0;
    if (prevFree)
    {
        uint32_t after, left; // left: the new neighbour pointer as first read (what v0 gives when there is none)
        if (nextFree)
        {
            // prev swallows this block and next; next's free slot goes
            setReg(ctx, 6, prev);
            call(rdram, ctx, runtime, 0x249358u, {arg(ctx, 0), g.ld32(next + 0xCu)});
            const uint32_t n = g.ld32(block + 4u), p = g.ld32(data - 0x20u);
            const uint32_t nextSize = g.ld32(n + 8u);
            g.st32(p + 8u, g.ld32(p + 8u) + 0x40u + (g.ld32(block + 8u) + nextSize));
            const uint32_t p2 = g.ld32(data - 0x20u);
            g.st32(g.ld32(p2 + 0xCu), g.ld32(p2 + 8u));
            const uint32_t n2 = g.ld32(block + 4u), p3 = g.ld32(data - 0x20u);
            left = g.ld32(n2 + 4u);
            g.st32(p3 + 4u, left);
            after = g.ld32(g.ld32(block + 4u) + 4u);
        }
        else
        {
            // prev swallows this block
            g.st32(prev + 8u, g.ld32(prev + 8u) + 0x20u + g.ld32(block + 8u));
            const uint32_t p = g.ld32(data - 0x20u);
            g.st32(g.ld32(p + 0xCu), g.ld32(p + 8u));
            const uint32_t p2 = g.ld32(data - 0x20u);
            left = g.ld32(block + 4u);
            g.st32(p2 + 4u, left);
            after = g.ld32(block + 4u);
        }
        if (after == 0)
            return ret(ctx, left);
        const uint32_t p = g.ld32(data - 0x20u);
        g.st32(after, p);
        return ret(ctx, p);
    }
    if (nextFree)
    {
        // this block swallows next and takes over its slot
        g.st32(block + 8u, g.ld32(block + 8u) + 0x20u + g.ld32(next + 8u));
        g.st32(block + 0xCu, g.ld32(next + 0xCu));
        g.st32(g.ld32(next + 0xCu) + 4u, block);
        g.st32(g.ld32(g.ld32(block + 4u) + 0xCu), g.ld32(block + 8u));
        const uint32_t after = g.ld32(g.ld32(block + 4u) + 4u);
        g.st32(block + 4u, after);
        if (after != 0)
            g.st32(after, block);
        return ret(ctx, after);
    }
    setReg(ctx, 3, 0);
    setReg(ctx, 6, prev);
    const uint32_t slot = call(rdram, ctx, runtime, 0x249250u, {arg(ctx, 0), next});
    if (slot == 0)
        return ret(ctx, 0);
    g.st32(slot + 4u, block);
    const uint32_t size = g.ld32(block + 8u);
    g.st32(slot, size);
    g.st32(block + 0xCu, slot);
    return ret(ctx, size); // v0 still holds the size the game just copied
}
} // namespace fn_00249518

// ===== 0x2496A0 ResolvePluginChain (was 002496a0_ResolvePluginChain.cpp) =====
// 0x2496A0 ResolvePluginChain(state): clears state +0x14, then calls 0x249428(item, previous, state) for each item
// of the chain at (state +4) -> +8 (next at +8), then for state +4 itself. The first item processed stores its first
// word at state +8. Stops with 0 as soon as 0x249428 fails; otherwise clears state +0x18 and returns 1.
#include "ps2x_decomp.h"
namespace fn_002496a0 {
PS2X_DECOMP(0x2496A0, ResolvePluginChain, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint32_t state = arg(ctx, 0);
    g.st32(state + 0x14, 0);
    uint32_t previous = 0;
    for (uint32_t item = g.ld32(g.ld32(state + 4) + 8); item != 0; item = g.ld32(item + 8))
    {
        call(rdram, ctx, runtime, 0x249428u, {item, previous, state});
        if (reg64(ctx, 2) == 0)
            return ret(ctx, 0);
        if (previous == 0)
            g.st32(state + 8, g.ld32(item));
        previous = item;
    }
    const uint32_t last = g.ld32(state + 4);
    call(rdram, ctx, runtime, 0x249428u, {last, previous, state});
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    if (previous == 0)
        g.st32(state + 8, g.ld32(last));
    g.st32(state + 0x18, 0);
    ret(ctx, 1);
}
} // namespace fn_002496a0

// ===== 0x249750 DestroyWithNodeChain (was 00249750_DestroyWithNodeChain.cpp) =====
// 0x249750 DestroyWithNodeChain(object): NULL does nothing. Otherwise frees the object's buffer (+0xC, memoryFuncs
// rwfree) if it has one and clears it, destroys each node on its chain (first +4, next at node+8, read before
// each call) with 0x249400, then frees the object itself; returns what that free returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00249750 {
PS2X_DECOMP(0x249750, DestroyWithNodeChain, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t object = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(object);
    if (object == 0)
    {
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t buffer = g.ld32(o + 0xCu);
    if (buffer != 0)
    {
        setReg(ctx, 2, rw_engine::kGlobals);
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {buffer});
        g.st32(o + 0xCu, 0);
    }
    for (uint32_t node = g.ld32(o + 4u); node != 0;)
    {
        const uint32_t next = g.ld32(node + 8u);
        call(rdram, ctx, runtime, 0x249400u, {node});
        node = next;
    }
    setReg64(ctx, 4, object);
    setReg(ctx, 3, rw_engine::kGlobals);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFree));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00249750

// ===== 0x2497E0 NewStreamBuffer2497E0 (was 002497e0_NewStreamBuffer2497E0.cpp) =====
// 0x2497E0 NewStreamBuffer(size): a 0x1C-byte header (RwMalloc, hint 0x40409) and a buffer of size rounded up
// to 32 bytes, at least 0x400 before rounding and 0x80 after (0x2493A0). Header = {size, buffer, ?, 0, 0, 0,
// 1}; then 0x2496A0(header) must work. On any failure frees what it made (0x249400 for the buffer, RwFree for
// the header) and returns NULL; else returns the header.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002497e0 {
PS2X_DECOMP(0x2497E0, NewStreamBuffer2497E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint64_t asked = reg64(ctx, 4);
    uint64_t size = asked > 0x3FF ? asked : 0x400;
    const uint32_t header = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc),
                                 {0x1C, 0x40409u});
    if (header == 0)
        return ret(ctx, 0);
    size = sx(static_cast<uint32_t>(size) + 0x1Fu) & ~uint64_t{0x1F};
    if (!(size > 0x7F))
        size = 0x80;
    const uint32_t buffer = call(rdram, ctx, runtime, 0x2493A0u, {static_cast<uint32_t>(size)});
    if (buffer == 0) {
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {header});
        return ret(ctx, 0);
    }
    g.st32(header, static_cast<uint32_t>(size));
    g.st32(header + 4u, buffer);
    g.st32(header + 0xCu, 0);
    g.st32(header + 0x10u, 0);
    g.st32(header + 0x14u, 0);
    g.st32(header + 0x18u, 1);
    if (call(rdram, ctx, runtime, 0x2496A0u, {header}) != 0)
        return ret(ctx, header);
    call(rdram, ctx, runtime, 0x249400u, {buffer});
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {header});
    return ret(ctx, 0);
}
} // namespace fn_002497e0

// ===== 0x2498C8 GetRasterFormatInfo2498C8 (was 002498c8_GetRasterFormatInfo2498C8.cpp) =====
// 0x2498C8 GetRasterFormatInfo2498C8(info): fills a 0x2C-byte format description. When the engine's mode
// (engine+0x124) is 3 it copies the engine's own one (engine + [gp-0x6EE0] + 4). Otherwise only that same engine
// block may be passed, and it gets the defaults 7, 2, 5, 6, 0, 1, 1, 2, then the word at 0x6B3598 at +0x20 and
// +0x28 with 0 at +0x24. Any other pointer reports error 0x80000018, NULL reports 0x80000016; both give NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002498c8 {
PS2X_DECOMP(0x2498C8, GetRasterFormatInfo2498C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t info = arg(ctx, 0);
    uint32_t error = 0x80000016u;
    if (info != 0)
    {
        const uint32_t engine = rw_engine::kGlobals;
        const uint32_t own = g.ld32(reg(ctx, 28) - 0x6EE0u) + engine;
        if (g.ld32(engine + 0x124u) == 3)
        {
            for (uint32_t i = 0; i < 0x28u; i += 8)
                g.stu64(info + i, g.ldu64(own + 4u + i));
            g.st32(info + 0x28u, g.ld32(own + 0x2Cu));
            return ret(ctx, info);
        }
        if (info == own + 4u)
        {
            const uint32_t word = g.ldu32(0x6B3598u);
            g.stu32(frame.at(0), word);
            g.st32(info + 0x00u, 7);
            g.st32(info + 0x08u, 5);
            g.st32(info + 0x0Cu, 6);
            g.st32(info + 0x18u, 1);
            g.st32(info + 0x1Cu, 2);
            g.st32(info + 0x04u, 2);
            g.st32(info + 0x10u, 0);
            g.st32(info + 0x14u, 1);
            g.stu32(info + 0x20u, word);
            g.st32(info + 0x24u, 0);
            g.stu32(info + 0x28u, word);
            return ret(ctx, info);
        }
        error = 0x80000018u;
        setReg(ctx, 5, 0x6B0000u); // the game's a1 here: the delay slot already began the 0x6B3598 address
    }
    g.st32(frame.at(0), 1);
    const uint32_t code = call(rdram, ctx, runtime, 0x24A120u, {error});
    g.st32(frame.at(4), code);
    call(rdram, ctx, runtime, 0x24A068u, {frame.at(0)});
    return ret(ctx, 0);
}
} // namespace fn_002498c8

// ===== 0x249A40 DoNothing_249A40 (was 00249a40_DoNothing_249A40.cpp) =====
// 0x249A40 DoNothing_249A40(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00249a40 {
PS2X_DECOMP(0x249A40, DoNothing_249A40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00249a40

// ===== 0x249A48 Return1_249A48 (was 00249a48_Return1_249A48.cpp) =====
// 0x249A48 Return1_249A48(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_00249a48 {
PS2X_DECOMP(0x249A48, Return1_249A48, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_00249a48

// ===== 0x249A50 DoNothing_249A50 (was 00249a50_DoNothing_249A50.cpp) =====
// 0x249A50 DoNothing_249A50(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00249a50 {
PS2X_DECOMP(0x249A50, DoNothing_249A50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00249a50

// ===== 0x249A58 Return1_249A58 (was 00249a58_Return1_249A58.cpp) =====
// 0x249A58 Return1_249A58(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_00249a58 {
PS2X_DECOMP(0x249A58, Return1_249A58, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_00249a58

// ===== 0x249A60 IsKnownChunkType249A60 (was 00249a60_IsKnownChunkType249A60.cpp) =====
// 0x249A60 IsKnownChunkType249A60(header): 1 when header->type (+0) is one of 5-11, 14-16, 18, 20 or 26, else 0 (the
// game's switch over types 1-26 through the jump table at 0x6AB720).
#include "ps2x_decomp.h"
namespace fn_00249a60 {
PS2X_DECOMP(0x249A60, IsKnownChunkType249A60, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t index = g.ld32(arg(ctx, 0)) - 1u;
    setReg(ctx, 4, index);
    if (index >= 26u)
    {
        setReg(ctx, 3, 0);
        return ret(ctx, 0);
    }
    const uint32_t entry = 0x6AB720u + (index << 2), target = g.ld32(entry);
    setReg(ctx, 3, entry);
    setReg(ctx, 4, target);
    switch (index + 1u)
    {
    case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 14: case 15: case 16: case 18: case 20: case 26:
        return ret(ctx, 1);
    default:
        return ret(ctx, 0);
    }
}
} // namespace fn_00249a60

// ===== 0x249AA8 StreamReadChunkHeader249AA8 (was 00249aa8_StreamReadChunkHeader249AA8.cpp) =====
// 0x249AA8 StreamReadChunkHeader249AA8(stream, &type, &length, &version, &build) (RenderWare
// _rwStreamReadChunkHeader; build in t0): reads the 12-byte header {type, length, libraryId} (0x24D518 RwStreamRead;
// short = error 0x8000001A (0x24A120 / 0x24A068), return 0). An old libraryId (high half 0) is a version << 8 with
// build 0; a new one packs version ((id >> 14) & 0x3FF00) + 0x30000 | (id >> 16) & 0x3F and build id & 0xFFFF.
// 0x249A60 then checks the decoded header {type, length, version, build} (its result kept next to it). Each
// non-NULL out pointer gets its value. Returns 1.
#include "ps2x_decomp.h"
namespace fn_00249aa8 {
PS2X_DECOMP(0x249AA8, StreamReadChunkHeader249AA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31)); // the game's save of ra (inside what callees are shown)
    const uint32_t typeOut = arg(ctx, 1), lengthOut = arg(ctx, 2), versionOut = arg(ctx, 3), buildOut = arg(ctx, 4);
    const uint32_t raw = frame.at(0), info = frame.at(0x10);
    if (call(rdram, ctx, runtime, 0x24D518u, {arg(ctx, 0), raw, 12u}) != 12u)
    {
        const uint32_t error = frame.at(0x30);
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x24A120u, {0x8000001Au});
        g.st32(error + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    const uint32_t id = g.ld32(raw + 8u);
    g.st32(info, g.ld32(raw));
    g.st32(info + 4u, g.ld32(raw + 4u));
    setReg(ctx, 6, id);
    setReg(ctx, 3, id & 0xFFFF0000u);
    if ((id & 0xFFFF0000u) == 0)
    {
        g.st32(info + 0xCu, 0);
        g.st32(info + 8u, id << 8);
    }
    else
    {
        g.st32(info + 8u, (((id >> 14) & 0x3FF00u) + 0x30000u) | ((id >> 16) & 0x3Fu));
        g.st32(info + 0xCu, id & 0xFFFFu);
        setReg(ctx, 5, 0x30000);
        setReg(ctx, 3, (id >> 16) & 0x3Fu);
    }
    g.st32(info + 0x10u, call(rdram, ctx, runtime, 0x249A60u, {info}));
    if (typeOut != 0)
        g.st32(typeOut, g.ld32(info));
    if (lengthOut != 0)
        g.st32(lengthOut, g.ld32(info + 4u));
    if (buildOut != 0)
        g.st32(buildOut, g.ld32(info + 0xCu));
    if (versionOut != 0)
        g.st32(versionOut, g.ld32(info + 8u));
    return ret(ctx, 1);
}
} // namespace fn_00249aa8

// ===== 0x249BD0 RwStreamWriteVersionedChunkHeader (was 00249bd0_RwStreamWriteVersionedChunkHeader.cpp) =====
// 0x249BD0 _rwStreamWriteVersionedChunkHeader(stream, type, size, version, buildNum) (RenderWare): writes the
// 12-byte chunk header {type, size, library ID} with 0x24D6A8 RwStreamWrite, the header in a 0x20-byte stack frame.
// The library ID packs the version as ((version - 0x30000) & 0x3FF00) << 14 | (version & 0x3F) << 16 and the build
// number in the low 16 bits. Returns what RwStreamWrite returns.
#include "ps2x_decomp.h"
namespace fn_00249bd0 {
PS2X_DECOMP(0x249BD0, RwStreamWriteVersionedChunkHeader, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t type = arg(ctx, 1), size = arg(ctx, 2), version = arg(ctx, 3), buildNum = arg(ctx, 4);
    const uint32_t libraryId = (((version - 0x30000u) & 0x3FF00u) << 14) | ((version & 0x3F) << 16) | (buildNum & 0xFFFF);
    Frame stackFrame(ctx, 0x20);
    const uint32_t header = stackFrame.at(0);
    g.st32(header + 0, type);
    g.st32(header + 4, size);
    g.st32(header + 8, libraryId);
    setReg(ctx, 7, (version & 0x3F) << 16); // a3 and t0 as the game leaves them from building the ID
    setReg(ctx, 8, buildNum & 0xFFFF);
    call(rdram, ctx, runtime, 0x24D6A8u, {arg(ctx, 0), header, 12});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00249bd0

// ===== 0x249C28 StreamFindChunk249C28 (was 00249c28_StreamFindChunk249C28.cpp) =====
// 0x249C28 StreamFindChunk249C28(stream, type, &length, &version) (RwStreamFindChunk): reads chunk headers
// (0x249AA8) and skips the bodies (0x24D880) of other types until one of the wanted type. Its length and version go
// out (either pointer may be NULL) when the version is one this engine reads (0x35000..0x37002); another version
// reports error 0x80000004 with the length and gives 0. 0 too when the stream runs out.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00249c28 {
PS2X_DECOMP(0x249C28, StreamFindChunk249C28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xA0);
    // the game's own frame holds what its prologue saved (the header reader gets pointers into it)
    const int kSaved[][2] = {{18, 0x70}, {20, 0x50}, {21, 0x40}, {22, 0x30}, {16, 0x90}, {17, 0x80}, {19, 0x60}};
    for (const auto& save : kSaved)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(save[1]))), &ctx->r[save[0]], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t stream = arg(ctx, 0), wanted = arg(ctx, 1), lengthOut = arg(ctx, 2), versionOut = arg(ctx, 3);
    const uint32_t type = frame.at(0x10), length = frame.at(0x14), version = frame.at(0x18);
    for (;;)
    {
        if (call(rdram, ctx, runtime, 0x249AA8u, {stream, type, length, version, 0u}) == 0)
            return ret(ctx, 0);
        if (g.ld32(type) == wanted)
            break;
        if (call(rdram, ctx, runtime, 0x24D880u, {stream, g.ld32(length)}) == 0)
            return ret(ctx, 0);
    }
    const uint32_t v = g.ld32(version);
    if (v < 0x35000u || v > 0x37002u)
    {
        const uint32_t error = frame.at(0);
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000004u, g.ld32(length)}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    if (lengthOut != 0)
        g.st32(lengthOut, g.ld32(length));
    if (versionOut != 0)
        g.st32(versionOut, g.ld32(version));
    return ret(ctx, 1);
}
} // namespace fn_00249c28

// ===== 0x249D70 StreamWriteViaBuffer (was 00249d70_StreamWriteViaBuffer.cpp) =====
// 0x249D70 StreamWriteViaBuffer(stream, data, size) (RenderWare): writes size bytes of data to the stream in pieces
// of at most 0x100 bytes, each first copied into a buffer on the stack with 0x1D7F70 (which may convert it) and
// then written with 0x24D6A8 RwStreamWrite. Returns stream, or NULL as soon as a write fails.
#include "ps2x_decomp.h"
namespace fn_00249d70 {
PS2X_DECOMP(0x249D70, StreamWriteViaBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x160); // the game's stack frame: callees see the same stack addresses
    const uint64_t stream = reg64(ctx, 4);
    uint64_t data = reg64(ctx, 5), size = reg64(ctx, 6);
    const uint32_t buffer = stackFrame.at(0);
    while (size != 0)
    {
        const uint64_t piece = size < 0x101u ? size : 0x100u;
        setReg(ctx, 4, buffer);
        setReg64(ctx, 5, data);
        setReg64(ctx, 6, piece);
        call(rdram, ctx, runtime, 0x1D7F70u);
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, buffer);
        setReg64(ctx, 6, piece);
        call(rdram, ctx, runtime, 0x24D6A8u);
        size = static_cast<uint32_t>(size) - static_cast<uint32_t>(piece);
        size = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(size)));
        if (reg64(ctx, 2) == 0)
            return ret(ctx, 0);
        data = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(data) + static_cast<uint32_t>(piece))));
    }
    setReg64(ctx, 2, stream);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00249d70

// ===== 0x249E08 RwStreamWriteInt32 (was 00249e08_RwStreamWriteInt32.cpp) =====
// 0x249E08 RwStreamWriteInt32(stream, ints, numBytes) (RenderWare, little-endian build: no byte swapping):
// 0x24D6A8 RwStreamWrite(stream, ints, numBytes), then returns stream whatever the write did. (Int32 or Real: the
// two are the same code; this one has 157 callers, 0x249E30 has 24.)
#include "ps2x_decomp.h"
namespace fn_00249e08 {
PS2X_DECOMP(0x249E08, RwStreamWriteInt32, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t stream = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x24D6A8u);
    setReg64(ctx, 2, stream);
    retVoid(ctx);
}
} // namespace fn_00249e08

// ===== 0x249E30 RwStreamWriteReal (was 00249e30_RwStreamWriteReal.cpp) =====
// 0x249E30 RwStreamWriteReal(stream, reals, numBytes) (RenderWare, little-endian build): 0x24D6A8 RwStreamWrite(
// stream, reals, numBytes), then returns stream whatever the write did. Same code as 0x249E08 RwStreamWriteInt32.
#include "ps2x_decomp.h"
namespace fn_00249e30 {
PS2X_DECOMP(0x249E30, RwStreamWriteReal, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t stream = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x24D6A8u);
    setReg64(ctx, 2, stream);
    retVoid(ctx);
}
} // namespace fn_00249e30

// ===== 0x249E58 RwStreamReadInt16 (was 00249e58_RwStreamReadInt16.cpp) =====
// 0x249E58 RwStreamReadInt16(stream, shorts, numBytes) (RenderWare, little-endian build: no byte swapping): reads numBytes
// into shorts with 0x24D518. When nothing could be read: reports E_RW_READ (0x8000001A, through 0x24A120 _rwerror and
// 0x24A068 RwErrorSet with {1, code} on the stack) and returns NULL; else returns stream. (Same code as 0x249EF8 RwStreamReadInt32; 26 callers.)
#include "ps2x_decomp.h"
namespace fn_00249e58 {
PS2X_DECOMP(0x249E58, RwStreamReadInt16, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the error record lives at its bottom, as in the game
    const uint64_t stream = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x24D518u);
    if (reg64(ctx, 2) != 0)
    {
        setReg64(ctx, 2, stream);
        return retVoid(ctx);
    }
    const uint32_t error = stackFrame.at(0);
    g.st32(error, 1);
    g.st32(error + 4, call(rdram, ctx, runtime, 0x24A120u, {0x8000001Au}));
    call(rdram, ctx, runtime, 0x24A068u, {error});
    ret(ctx, 0);
}
} // namespace fn_00249e58

// ===== 0x249EA8 RwStreamReadReal (was 00249ea8_RwStreamReadReal.cpp) =====
// 0x249EA8 RwStreamReadReal(stream, reals, numBytes) (RenderWare, little-endian build: no byte swapping): reads numBytes
// into reals with 0x24D518. When nothing could be read: reports E_RW_READ (0x8000001A, through 0x24A120 _rwerror and
// 0x24A068 RwErrorSet with {1, code} on the stack) and returns NULL; else returns stream. (Same code as 0x249EF8 RwStreamReadInt32; 74 callers.)
#include "ps2x_decomp.h"
namespace fn_00249ea8 {
PS2X_DECOMP(0x249EA8, RwStreamReadReal, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the error record lives at its bottom, as in the game
    const uint64_t stream = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x24D518u);
    if (reg64(ctx, 2) != 0)
    {
        setReg64(ctx, 2, stream);
        return retVoid(ctx);
    }
    const uint32_t error = stackFrame.at(0);
    g.st32(error, 1);
    g.st32(error + 4, call(rdram, ctx, runtime, 0x24A120u, {0x8000001Au}));
    call(rdram, ctx, runtime, 0x24A068u, {error});
    ret(ctx, 0);
}
} // namespace fn_00249ea8

// ===== 0x249EF8 RwStreamReadInt32 (was 00249ef8_RwStreamReadInt32.cpp) =====
// 0x249EF8 RwStreamReadInt32(stream, ints, numBytes) (RenderWare, little-endian build: no byte swapping): reads numBytes
// into ints with 0x24D518. When nothing could be read: reports E_RW_READ (0x8000001A, through 0x24A120 _rwerror and
// 0x24A068 RwErrorSet with {1, code} on the stack) and returns NULL; else returns stream. (The three readers 0x249E58 / 0x249EA8 / 0x249EF8 are the same code; named by how many callers each has: 224 here.)
#include "ps2x_decomp.h"
namespace fn_00249ef8 {
PS2X_DECOMP(0x249EF8, RwStreamReadInt32, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the error record lives at its bottom, as in the game
    const uint64_t stream = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x24D518u);
    if (reg64(ctx, 2) != 0)
    {
        setReg64(ctx, 2, stream);
        return retVoid(ctx);
    }
    const uint32_t error = stackFrame.at(0);
    g.st32(error, 1);
    g.st32(error + 4, call(rdram, ctx, runtime, 0x24A120u, {0x8000001Au}));
    call(rdram, ctx, runtime, 0x24A068u, {error});
    ret(ctx, 0);
}
} // namespace fn_00249ef8

// ===== 0x249F48 ReadChunkHeaderInfo (was 00249f48_ReadChunkHeaderInfo.cpp) =====
// 0x249F48 ReadChunkHeaderInfo(stream, info): reads a chunk header with 0x249AA8(stream, &type, &length, &version,
// &build) (four stack words) and copies the four words to info +0..+0xC; info +0x10 = 0x249A60(info) (the version
// decoder). Returns stream, or NULL when the header could not be read.
#include "ps2x_decomp.h"
namespace fn_00249f48 {
PS2X_DECOMP(0x249F48, ReadChunkHeaderInfo, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t info = arg(ctx, 1);
    const uint32_t words = stackFrame.at(0);
    call(rdram, ctx, runtime, 0x249AA8u, {static_cast<uint32_t>(stream), words, words | 4u, words | 8u, words | 0xCu});
    const uint64_t ok = reg64(ctx, 2);
    const uint32_t type = g.ld32(words);
    setReg(ctx, 6, type);
    if (ok == 0)
        return ret(ctx, 0);
    const uint32_t length = g.ld32(words + 4), version = g.ld32(words + 8), build = g.ld32(words + 0xC);
    g.st32(info + 0, type);
    g.st32(info + 4, length);
    g.st32(info + 8, version);
    g.st32(info + 0xC, build);
    setReg(ctx, 3, version);
    setReg(ctx, 2, length);
    g.st32(info + 0x10, call(rdram, ctx, runtime, 0x249A60u, {info, build}));
    setReg64(ctx, 2, stream);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00249f48

// ===== 0x249FC8 IncrementCount6B3F54_249FC8 (was 00249fc8_IncrementCount6B3F54_249FC8.cpp) =====
// 0x249FC8 IncrementCount6B3F54_249FC8(x): the counter word at 0x6B3F54 + 1; returns x unchanged (all 64 bits).
#include "ps2x_decomp.h"
namespace fn_00249fc8 {
PS2X_DECOMP(0x249FC8, IncrementCount6B3F54_249FC8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x6B3F54u, g.ld32(0x6B3F54u) + 1u);
    setReg64(ctx, 2, reg64(ctx, 4));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00249fc8

// ===== 0x249FE8 DecrementCount6B3F54_249FE8 (was 00249fe8_DecrementCount6B3F54_249FE8.cpp) =====
// 0x249FE8 DecrementCount6B3F54_249FE8(x): the counter word at 0x6B3F54 - 1; returns x unchanged (all 64 bits).
#include "ps2x_decomp.h"
namespace fn_00249fe8 {
PS2X_DECOMP(0x249FE8, DecrementCount6B3F54_249FE8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x6B3F54u, g.ld32(0x6B3F54u) - 1u);
    setReg64(ctx, 2, reg64(ctx, 4));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00249fe8
