// Hand-written game functions 0x22E3E0 to 0x238C68 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x22E3E0 QueueDisplayList22E3E0
//   0x22E5F8 PushEventQueue
//   0x22E6B8 SendFlushPacket22E6B8
//   0x22E840 SyncPacketState22E840
//   0x22E958 BeginVu1Packet22E958
//   0x22EF58 BeginPacket22EF58
//   0x22F4F8 FlushScratchPacket22F4F8
//   0x22F680 ReservePacketSpace22F680
//   0x22F778 ReservePacketSpaceFlush22F778
//   0x22FA28 OpenDirectPacket22FA28
//   0x22FC60 InstallGsHandlers22FC60
//   0x22FD98 ShutdownGsDriver22FD98
//   0x22FF38 RemoveInterruptHandlers
//   0x22FFD0 InitDmaBuffers22FFD0
//   0x2302C8 CloseResourceBuffer
//   0x230310 HighestBitIndex
//   0x230338 RenderStateSet230338
//   0x230E78 RenderStateGet230E78
//   0x2312A8 SetRenderState2312A8
//   0x2314C0 GetEngineInfo2314C0
//   0x231570 SetColorRange
//   0x2315C8 SetGlobal6B3560_Ret1
//   0x2315D8 SetWord6B3564
//   0x231600 SetRasterLodBias
//   0x231690 ReadRasterShort14
//   0x231710 WriteShort14OfPlugin
//   0x231768 NonEmptyFlag231768
//   0x231788 CameraBeginUpdate231788
//   0x232240 UploadCameraRaster232240
//   0x2324A0 ClearCameraRaster2324A0
//   0x232918 CameraClearSprites232918
//   0x232DA0 FlushFrame232DA0
//   0x232E38 StoreWordReturnOne232E38
//   0x232E48 RasterCheckFormat232E48
//   0x233228 TextureMemLayout233228
//   0x234408 PsmPageSize234408
//   0x2344A0 RasterCreate2344A0
//   0x235C70 RasterSubRaster235C70
//   0x235FA8 RasterDestroy235FA8
//   0x2360F8 SwizzleRows8Bit2360F8
//   0x236340 SwizzleRows4Bit236340
//   0x236650 SwizzlePixels8_236650
//   0x2368B8 UnswizzleRows4Bit2368B8
//   0x236BE0 RasterLock236BE0
//   0x2373D0 RasterUnlock2373D0
//   0x2375E0 LockRasterForRead
//   0x237698 PaletteUnlock237698
//   0x2377A0 GetLevelCount
//   0x237800 GetEntryEnd
//   0x237820 StreamWriteRaster237820
//   0x237A80 NativeRasterStreamRead237A80
//   0x237DA8 SumStreamSizes
//   0x237E28 WriteTextureChunk237E28
//   0x237F10 ReadNativeTexture237F10
//   0x238150 ReturnOne238150
//   0x238158 ReturnZero238158
//   0x238160 FillAndScatter
//   0x2381E0 ResetGsDrawState2381E0
//   0x238390 SelectColorEntry
//   0x2384D0 SetWordTo90
//   0x2384E0 GetColorEntry
//   0x238580 GetGlobal6B3F18Into
//   0x238598 Return1_238598
//   0x2385A0 RegisterPlugins2385A0
//   0x238668 CopyStateBlockAndSetMode
//   0x238718 InitFadeTables238718
//   0x238A88 Return1_238A88
//   0x238A90 ResetImageModuleState
//   0x238AE0 EngineStartDevice238AE0
//   0x238BD0 CloseThreeModules
//   0x238C00 SetWordTo400
//   0x238C10 GetFreeSpace
//   0x238C38 Return1_238C38
//   0x238C40 InstallHandlers5C0D78
//   0x238C68 BuildDisplayCopyPackets238C68

// ===== 0x22E3E0 QueueDisplayList22E3E0 (was 0022e3e0_QueueDisplayList22E3E0.cpp) =====
// 0x22E3E0 QueueDisplayList22E3E0(address, tag): adds a DMA chain entry (tag word, address) to the list the GS
// interrupt walks (0x6B3EE4 its end, 0x6B3EE0 its limit). Before that it sends what is queued (0x22DCE8, when
// there is a packet at 0x6B412C or 0x6B4160) and closes an open DMA chain the same way 0x22FD98 does.
//   - Room in the list: the entry goes at the end.
//   - Else a new list block starts at the next 64-byte boundary of gp - 0x7194 (the block area's free pointer; in
//     the game 0x6B3EDC), if 0x80 bytes still fit below 0x6B3ED8: the old end gets a 0x7F link word pointing to it
//     and the limit becomes the block + 0x78.
//   - Else the entry is written at the end anyway, the end moves (through gp - 0x718C, in the game 0x6B3EE4) and
//     the GS is let drain (0x22E120).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0022e3e0 {
PS2X_DECOMP(0x22E3E0, QueueDisplayList22E3E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28);
    const uint32_t address = reg(ctx, 4), tag = reg(ctx, 5);
    setReg64(ctx, 16, reg64(ctx, 5)); // s0 / s1 as the game keeps them (callees save them)
    setReg64(ctx, 17, reg64(ctx, 4));
    if ((g.ld32(0x6B412Cu) | g.ld32(0x6B4160u)) != 0)
        call(rdram, ctx, runtime, 0x22DCE8u, {});

    const uint32_t chainAddr = 0x6B3EB0u, chainAddr2 = 0x6B3EB4u, chainFirst = 0x6B3EB8u, lastTag = 0x6B3EBCu;
    if (g.ld32(chainFirst) != 0) // close the open chain
    {
        if ((g.ld32(0x1000D000u) & 0x100u) != 0) // a running scratchpad-to-RAM DMA: CPCOND0 follows it
            g.st32(0x1000E020u, 0x100);
        // PS2RECOMP-QUIRK: the recompiler takes bc0f as never branching (CPCOND0 always true): no wait
        const uint32_t tagAt = g.ld32(gp - 0x71B4u); // the game's gp - 0x71B4 is 0x6B3EBC
        if (g.ld32(chainAddr2) != 0)
        {
            g.st32(tagAt, 0x1121);
            g.st32(g.ld32(lastTag) + 4u, g.ld32(chainAddr));
            const uint32_t last = g.ld32(lastTag);
            g.st32(lastTag, last + 8u);
            g.st32(last + 8u, 0x122);
            g.st32(g.ld32(lastTag) + 4u, g.ld32(chainAddr2));
        }
        else
        {
            g.st32(g.ld32(lastTag), g.ld32(chainFirst));
            g.st32(g.ld32(lastTag) + 4u, g.ld32(chainAddr));
        }
        g.st32(chainAddr, 0);
        g.st32(chainAddr2, 0);
        g.st32(chainFirst, 0);
        g.st32(lastTag, 0);
    }

    const uint32_t listEnd = 0x6B3EE4u, listLimit = 0x6B3EE0u;
    const uint32_t end = g.ld32(listEnd);
    const uint32_t freeAt = g.ld32(gp - 0x7194u);
    uint64_t v0;
    auto append = [&]() // the address half of the entry at the end, which moves on
    {
        g.st32(g.ld32(listEnd) + 4u, address);
        v0 = sext(g.ld32(listEnd) + 8u);
        g.st32(listEnd, static_cast<uint32_t>(v0));
    };
    if (end < g.ld32(listLimit))
    {
        g.st32(end, tag);
        append();
    }
    else
    {
        const uint32_t block = (freeAt + 0x3Fu) & ~0x3Fu;
        if (!(g.ld32(0x6B3ED8u) < block + 0x80u))
        {
            g.st32(gp - 0x7194u, block + 0x80u);
            g.st32(listLimit, block + 0x78u);
            g.st32(end, 0x7F); // link to the new block
            g.st32(g.ld32(listEnd) + 4u, block);
            g.st32(listEnd, block);
            g.st32(block, tag);
            append();
        }
        else
        {
            g.st32(end, tag);
            g.st32(g.ld32(listEnd) + 4u, address);
            g.st32(gp - 0x718Cu, g.ld32(listEnd) + 8u); // the game's gp - 0x718C is 0x6B3EE4
            setReg64(ctx, 4, 1);
            setReg64(ctx, 5, sext(block));
            setReg64(ctx, 6, sext(end));
            call(rdram, ctx, runtime, 0x22E120u, {});
            v0 = reg64(ctx, 2);
        }
    }
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x20)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, v0);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0022e3e0

// ===== 0x22E5F8 PushEventQueue (was 0022e5f8_PushEventQueue.cpp) =====
// 0x22E5F8 PushEventQueue(event): appends event to the ring buffer of words at 0x6B3F0C (write index halfword
// 0x6B3F12, read index 0x6B3F10, size halfword gp-0x7BFA). A write index that reaches the size wraps the saved
// index at gp-0x715E to 0. When the buffer is then full (read == write), it moves the read index on by half the size
// (gp-0x715E, wrapping) and flushes with 0x22DCE8 before restoring the indices. v0 is left as the game leaves it.
#include "ps2x_decomp.h"
namespace fn_0022e5f8 {
PS2X_DECOMP(0x22E5F8, PushEventQueue, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint32_t gp = reg(ctx, 28);
    const uint32_t index = g.ld16(0x6B3F12u);
    const uint32_t buffer = g.ld32(0x6B3F0Cu);
    g.st16(0x6B3F12u, static_cast<uint16_t>(index + 1));
    g.st32((index << 2) + buffer, arg(ctx, 0));
    const uint32_t size = g.ld16(gp - 0x7BFAu);
    if (g.ld16(0x6B3F12u) == size)
        g.st16(gp - 0x715Eu, 0);
    const uint32_t head = g.ld16(0x6B3F10u);
    const uint32_t tail = g.ld16(0x6B3F12u);
    setReg(ctx, 6, size);
    setReg(ctx, 5, size);
    setReg(ctx, 4, head);
    if (head != tail)
        return ret(ctx, tail);
    const uint32_t moved = head + (size >> 1);
    setReg(ctx, 3, size >> 1);
    setReg(ctx, 4, moved);
    g.st16(gp - 0x715Eu, static_cast<uint16_t>(moved));
    if (!((moved & 0xFFFF) < size))
        g.st16(0x6B3F12u, static_cast<uint16_t>(moved - size));
    const uint32_t saved = g.ld16(gp - 0x715Eu);
    call(rdram, ctx, runtime, 0x22DCE8u);
    g.st16(0x6B3F10u, static_cast<uint16_t>(saved));
    g.st16(0x6B3F12u, static_cast<uint16_t>(tail));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0022e5f8

// ===== 0x22E6B8 SendFlushPacket22E6B8 (was 0022e6b8_SendFlushPacket22E6B8.cpp) =====
// 0x22E6B8 SendFlushPacket22E6B8(target, flags): reserves room (0x22EF58(0, 0x18)) and writes 24 quadwords at the
// packet pointer (0x6B412C): a DMA cnt tag of 0x17 quadwords with VIF FLUSH / DIRECT 2, a GIF tag (one A+D) with a
// write of 0 to register 0x7F, VIF FLUSHA, and 20 quadwords of VIF NOPs. If the GS is behind (0x6B3F08) it lets it
// drain (0x22E120). Marks gp - 0x7168, ends the packet with 0x22E3E0(target, 0x40, or 0x41 with flags bit 0), and
// with interrupts off counts 0x6B415D up and, when no DMA handler is running (0x6B3EF8 and 0x6B415C clear), starts
// the next transfer (0x22D460(-1)). Interrupts back on.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0022e6b8 {
PS2X_DECOMP(0x22E6B8, SendFlushPacket22E6B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint64_t target = reg64(ctx, 4);
    const uint32_t flags = reg(ctx, 5) & 0xFFu;
    setReg64(ctx, 16, target); // s0 / s1 as the game keeps them (callees save them)
    setReg64(ctx, 17, flags);
    call(rdram, ctx, runtime, 0x22EF58u, {0u, 0x18u});

    uint32_t p = g.ld32(0x6B412Cu);
    auto put = [&](uint64_t lo, uint64_t hi)
    {
        const uint32_t at = p & ~0xFu; // sq
        g.st64(at, lo);
        g.st64(at + 8u, hi);
        p += 0x10u;
    };
    put(0x10000017ull, 0x5000000211000000ull); // DMA cnt, 0x17 qw | VIF FLUSH, DIRECT 2
    put(0x1000000000008001ull, 0xEull);        // GIF tag: NLOOP 1, EOP, one A+D
    put(0, 0x7F);                              // A+D: 0 to register 0x7F
    put(0, 0x13000000ull);                     // VIF NOP, NOP, NOP, FLUSHA
    for (int i = 0; i < 20; ++i)
        put(0, 0);
    g.st32(0x6B412Cu, p);
    setReg64(ctx, 4, 0);
    setReg64(ctx, 5, sext(p));
    if (g.ld8(0x6B3F08u) != 0)
        call(rdram, ctx, runtime, 0x22E120u, {});
    g.st8(reg(ctx, 28) - 0x7168u, 1);
    setReg64(ctx, 4, target); // all 64 bits, as the game passes s0
    setReg64(ctx, 5, (flags & 1u) ? 0x41u : 0x40u);
    call(rdram, ctx, runtime, 0x22E3E0u, {});

    ctx->cop0_status &= ~0x10000u; // di (it waits until Status shows interrupts off)
    g.st8(0x6B415Du, static_cast<uint8_t>(g.ld8(0x6B415Du) + 1));
    // v0 is left as the last flag read (nonzero) or the handler's answer
    uint64_t v0 = g.ld8(0x6B3EF8u);
    if (v0 == 0)
        v0 = g.ld8(0x6B415Cu);
    if (v0 == 0)
        v0 = g.ld8(0x6B3EF8u);
    if (v0 == 0)
    {
        call(rdram, ctx, runtime, 0x22D460u, {0xFFFFFFFFu});
        v0 = reg64(ctx, 2);
    }
    ctx->cop0_status |= 0x10000u; // ei
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x20)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, v0);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0022e6b8

// ===== 0x22E840 SyncPacketState22E840 (was 0022e840_SyncPacketState22E840.cpp) =====
// 0x22E840 SyncPacketState22E840(): only while the byte at 0x6B3F08 is set (else returns 0). Clears the byte at
// gp-0x7168, then picks a slot index: by default the byte at gp-0x71A4; but when the words it compares differ
// (0x6B3F00 vs 0x6B3F04 if the byte at 0x6B3EF8 is set; the word at gp-0x7170 vs 0x6B3F04 if the byte at 0x6B415C
// is set; else 0x6B3F00 vs gp-0x716C) and none of the flag bytes 0x6B3EF8 / 0x6B415C is set, it first calls
// 0x22D460(-1) and takes the byte at 0x6B3ECC instead. When the slot's word (0x6B3EC0 + 4 * index) isn't the one at
// 0x6B3EE4 it calls 0x22E120(). The game reads 0x6B3EF8 twice in a row; both reads are kept.
#include "ps2x_decomp.h"
namespace fn_0022e840 {
PS2X_DECOMP(0x22E840, SyncPacketState22E840, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame
    const uint32_t gp = reg(ctx, 28);
    const uint32_t enabled = g.ld8(0x6B3F08u);
    if (enabled == 0)
        return ret(ctx, 0);
    g.st8(gp - 0x7168u, 0);
    bool same;
    if (g.ld8(0x6B3EF8u) != 0)
        same = g.ld32(0x6B3F00u) == g.ld32(0x6B3F04u);
    else
    {
        const uint32_t counter = g.ld32(gp - 0x7170u);
        setReg(ctx, 3, counter);
        if (g.ld8(0x6B415Cu) != 0)
            same = counter == g.ld32(0x6B3F04u);
        else if (g.ld8(0x6B3EF8u) != 0)
            same = counter == g.ld32(gp - 0x716Cu);
        else
            same = g.ld32(0x6B3F00u) == g.ld32(gp - 0x716Cu);
    }
    uint32_t index;
    if (same || g.ld8(0x6B3EF8u) != 0 || g.ld8(0x6B415Cu) != 0 || g.ld8(0x6B3EF8u) != 0)
        index = g.ld8(gp - 0x71A4u);
    else
    {
        call(rdram, ctx, runtime, 0x22D460u, {0xFFFFFFFFu});
        index = g.ld8(0x6B3ECCu);
    }
    const uint32_t slot = 0x6B3EC0u + (index << 2);
    const uint32_t current = g.ld32(0x6B3EE4u), word = g.ld32(slot);
    setReg(ctx, 4, 0x6B3EC0u);
    setReg(ctx, 5, current);
    setReg(ctx, 3, word);
    setReg(ctx, 2, slot);
    if (word != current)
        call(rdram, ctx, runtime, 0x22E120u, {});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0022e840

// ===== 0x22E958 BeginVu1Packet22E958 (was 0022e958_BeginVu1Packet22E958.cpp) =====
// 0x22E958 BeginVu1Packet(quadwords): 0x22EF58 for the VU1 path (state word 0x6B3EF4 = 0x102: packets go
// into a scratchpad half that the DMA sends to the RAM buffer 0x6B3EAC). Makes room for quadwords + 1. Returns 1,
// or 0 when even an empty buffer could not hold it.
//   - Already 0x102 with room in the RAM buffer: the half is sent first if the packet does not fit in it (8 KB),
//     and the block area start (gp - 0x7194, the game's 0x6B3EDC) moves past where the packet will land.
//   - Else, with an open GIF-direct part (0x6B4160) and room after it, that chain is ended where it is: an open cnt
//     tag (state bit 31) is closed (or dropped when empty), four quadwords go at the write pointer (DMA end tag of
//     3 with VIF FLUSH / DIRECT 2, a GIF tag with one A+D writing 0 to register 0x7F, VIF FLUSHA and MSKPATH3), the
//     half is sent, the part's tag becomes a DMA next to the RAM buffer rounded up to 128 bytes (- 0x10), and the
//     packet goes there in state 0x102.
//   - Else the queue is sent (0x22DCE8, unless the state was 0), the DMA list gets a new block when its end
//     reached its limit (as 0x22E3E0), and a new 0x102 chain starts at the block area + 0x8F rounded down to 128
//     bytes, - 0x10, if the packet fits below the buffer end (0x6B3ED8).
//   - If it does not fit, the GS is let drain (0x22E120) and it starts over, unless the packet would not fit in
//     0x6B3EC8 - 0x130 bytes at all: then 0.
// Several of the words are read or written through gp as well (gp - 0x717C 0x6B3EF4, gp - 0x6F10 0x6B4160,
// gp - 0x71C8 0x6B3EA8, gp - 0x71C4 0x6B3EAC, gp - 0x6F44 0x6B412C, gp - 0x7194 0x6B3EDC, gp - 0x718C 0x6B3EE4 in
// the game).
#include "ps2x_decomp.h"
#include "ps2x_pkt_12408.h" // port 12408
#include <cstring>
namespace fn_0022e958 {
PS2X_DECOMP(0x22E958, BeginVu1Packet, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28);
    const uint32_t kChcr = 0x1000D000u, kMadr = 0x1000D010u, kQwc = 0x1000D020u, kSadr = 0x1000D080u;
    const uint32_t kPcr = 0x1000E020u, kStat = 0x1000E010u;
    const uint32_t half = 0x6B3EA8u, ramBuffer = 0x6B3EACu, write = 0x6B412Cu, pending = 0x6B4164u;
    const uint32_t state = 0x6B3EF4u, cntTag = 0x6B3EF0u, bufferEnd = 0x6B3ED8u, blockArea = 0x6B3EDCu;
    const uint32_t listEnd = 0x6B3EE4u, listLimit = 0x6B3EE0u, directPart = 0x6B4160u;
    const uint32_t kVu1 = 0x102u;
    // PS2RECOMP-QUIRK: the recompiler takes bc0f as never branching (CPCOND0 always true): no wait for the DMA
    auto sendHalf = [&](uint32_t bytes) // the half's bytes to the RAM buffer (as 0x22F4F8)
    {
        if ((g.ld32(kChcr) & 0x100u) != 0)
            g.st32(kPcr, 0x100);
        g.st32(kStat, 0x100);
        const uint32_t from = g.ld32(half), to = g.ld32(ramBuffer);
        if (ps2x_pkt_12408::halvesInRam()) // port 12408: the halves are in main RAM: copied, no scratchpad DMA
            ps2x_pkt_12408::copyHalf(g, from, to, bytes);
        else
        {
            g.st32(kSadr, from);
            g.st32(kMadr, to);
            g.st32(kQwc, bytes >> 4);
            g.st32(kChcr, 0x100);
        }
        const uint32_t p = g.ld32(pending);
        uint32_t ramBufferNow;
        if (p != 0 && !ps2x_pkt_12408::insideHalves(p))
            ramBufferNow = g.ld32(gp - 0x71C4u);
        else
        {
            if (p != 0)
                g.st32(pending, (to + (p - from)) | 0x20000000u);
            ramBufferNow = g.ld32(ramBuffer);
        }
        g.st32(ramBuffer, ramBufferNow + bytes);
        const uint32_t other = g.ld32(half) ^ 0x2000u;
        g.st32(write, other);
        g.st32(half, other);
    };
    auto put = [&](uint32_t at, uint64_t lo, uint64_t hi) // sq
    {
        g.st64(at & ~0xFu, lo);
        g.st64((at & ~0xFu) + 8u, hi);
    };
    auto finish = [&](uint32_t v0)
    {
        std::memcpy(&ctx->r[16], &rdram[frame.at(0x10)], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };

    uint32_t quadwords = reg(ctx, 4);
    uint64_t now = sext(g.ld32(state));
    for (;;)
    {
        quadwords += 1;
        setReg64(ctx, 16, sext(quadwords)); // s0 (callees save it)
        const uint32_t bytes = quadwords << 4;
        if (now != 0)
        {
            uint32_t part = g.ld32(gp - 0x6F10u);
            if (now == kVu1)
            {
                const uint32_t at = g.ld32(write), used = at - g.ld32(half);
                if (g.ld32(ramBuffer) + used + bytes < g.ld32(bufferEnd))
                {
                    uint32_t ramNow;
                    if (used + bytes < 0x2001u) // fits in the half
                        ramNow = g.ld32(gp - 0x71C4u);
                    else
                    {
                        if (at != 0 && used != 0)
                            sendHalf(used);
                        ramNow = g.ld32(ramBuffer);
                    }
                    g.st32(gp - 0x7194u, ramNow + bytes + g.ld32(write) - g.ld32(half));
                    return finish(1);
                }
                setReg64(ctx, 4, sext(g.ld32(bufferEnd)));
                setReg64(ctx, 5, sext(bytes));
                setReg64(ctx, 6, sext(at));
                part = g.ld32(directPart);
            }
            if (part != 0) // end the GIF-direct chain and go on in VU1 mode
            {
                const uint32_t used = g.ld32(write) - g.ld32(gp - 0x71C8u);
                const uint32_t ramNow = g.ld32(ramBuffer);
                setReg64(ctx, 4, ~0x7Full);
                setReg64(ctx, 5, sext(bytes));
                setReg64(ctx, 6, sext(used));
                setReg64(ctx, 7, sext(ramNow));
                if (!(g.ld32(bufferEnd) < ((ramNow + used + 0xFFu) & ~0x7Fu) + bytes))
                {
                    uint32_t p;
                    if (static_cast<int64_t>(now) < 0) // close the open cnt tag
                    {
                        const uint32_t tagAt = g.ld32(cntTag);
                        const uint32_t qwc = ((ramNow - tagAt + used) >> 4) - 1u;
                        if (qwc == 0)
                            g.st32(ramBuffer, ramNow - 0x10u);
                        else
                            put(tagAt | 0x20000000u, 0x10000000ull | qwc, static_cast<uint64_t>(0x50000000u | qwc) << 32);
                        g.st32(cntTag, 0);
                        p = g.ld32(write);
                    }
                    else
                        p = g.ld32(gp - 0x6F44u);
                    put(p, 0x70000003ull, 0x5000000211000000ull);    // DMA end, 3 qw | VIF FLUSH, DIRECT 2
                    g.st32(write, p + 0x10u);
                    put(p + 0x10u, 0x1000000000008001ull, 0xEull);   // GIF tag: NLOOP 1, EOP, one A+D
                    g.st32(write, p + 0x20u);
                    put(p + 0x20u, 0, 0x7F);                         // A+D: 0 to register 0x7F
                    g.st32(write, p + 0x30u);
                    put(p + 0x30u, 0x13000000ull, 0x06000000ull);    // VIF FLUSHA, MSKPATH3
                    g.st32(write, p + 0x40u);
                    const uint32_t end = p + 0x40u;
                    const uint32_t sent = end != 0 ? end - g.ld32(half) : 0;
                    if (sent != 0)
                        sendHalf(sent);
                    const uint32_t chain = ((g.ld32(ramBuffer) + 0xCFu) & ~0x7Fu) - 0x10u;
                    const uint32_t partAt = g.ld32(directPart);
                    g.st32(write, chain);
                    g.st32(blockArea, chain + bytes);
                    put(partAt, (static_cast<uint64_t>(chain) << 32) | 0x20000000ull, 0); // DMA next
                    g.st32(state, kVu1);
                    g.st32(ramBuffer, g.ld32(write));
                    g.st32(gp - 0x6F44u, g.ld32(half));
                    return finish(1);
                }
            }
            call(rdram, ctx, runtime, 0x22DCE8u, {});
        }
        // a new block for the DMA list when it is full (as 0x22E3E0)
        const uint32_t end = g.ld32(listEnd);
        uint32_t area;
        setReg64(ctx, 5, sext(end));
        if (end != g.ld32(listLimit))
            area = g.ld32(gp - 0x7194u);
        else
        {
            const uint32_t block = (g.ld32(blockArea) + 0x3Fu) & ~0x3Fu;
            if (block + 0x80u < g.ld32(bufferEnd))
            {
                g.st32(blockArea, block + 0x80u);
                g.st32(listLimit, block + 0x78u);
                g.st32(end, 0x7F); // link to the new block
                g.st32(g.ld32(listEnd) + 4u, block);
                g.st32(gp - 0x718Cu, block);
                area = g.ld32(blockArea);
            }
            else
                area = 0;
        }
        setReg64(ctx, 6, sext(area));
        setReg64(ctx, 4, sext(area + 0x8Fu));
        if (area != 0)
        {
            const uint32_t start = (area + 0x8Fu) & ~0x7Fu;
            setReg64(ctx, 4, sext(start));
            if (!(g.ld32(bufferEnd) < start + ((quadwords - 1u) << 4))) // a new VU1 chain
            {
                const uint32_t chain = start - 0x10u;
                g.st32(blockArea, chain + bytes);
                g.st32(write, g.ld32(half));
                g.st32(state, kVu1);
                g.st32(0x6B3EE8u, chain);
                g.st32(gp - 0x71C4u, chain);
                return finish(1);
            }
        }
        if (g.ld32(0x6B3EC8u) < bytes + 0x130u)
            return finish(0);
        quadwords -= 1;
        setReg64(ctx, 16, sext(quadwords));
        call(rdram, ctx, runtime, 0x22E120u, {});
        now = sext(g.ld32(gp - 0x717Cu));
    }
}
} // namespace fn_0022e958

// ===== 0x22EF58 BeginPacket22EF58 (was 0022ef58_BeginPacket22EF58.cpp) =====
// 0x22EF58 BeginPacket(mode, quadwords): makes room for a packet of quadwords (+ 4) and opens it. The driver's
// state word (0x6B3EF4): 0x1101 while packets go into a scratchpad half (sent to the RAM buffer 0x6B3EAC by DMA),
// bit 31 while an open DMA cnt tag in the RAM buffer (0x6B3EF0) collects them; mode bit 31 asks for that tag (one
// more quadword). Returns 1, or 0 when even an empty buffer could not hold the packet.
//   - Scratchpad chain open and the RAM buffer (0x6B3ED8 its end) has room: if it does not fit in the half (8 KB),
//     the half is sent first (as 0x22F4F8). The block area start (0x6B3EDC) moves past where the packet will land.
//     Then the cnt tag follows the mode: an open one that is not wanted is closed (DMA cnt + VIF DIRECT of the
//     quadwords since it, uncached; an empty one is dropped), and a wanted one is opened after sending the half.
//   - Else the queue is sent (0x22DCE8; the extra quadword is dropped again unless a tag is wanted and none is
//     open), the DMA list gets a new block if it is full (as 0x22E3E0), and a new scratchpad chain starts at the
//     block area rounded up to 128 bytes if the packet fits below the buffer end (with a cnt tag there for mode).
//   - If it does not fit, the GS is let drain (0x22E120) and it starts over (with quadwords 4 more each time, as
//     the game does), unless the packet would not fit in 0x6B3EC8 - 0xC0 bytes at all: then 0.
// Several of the words are read or written through gp as well (gp - 0x717C 0x6B3EF4, gp - 0x7180 0x6B3EF0,
// gp - 0x71C4 0x6B3EAC, gp - 0x6F44 0x6B412C, gp - 0x7194 0x6B3EDC, gp - 0x718C 0x6B3EE4 in the game).
#include "ps2x_decomp.h"
#include "ps2x_pkt_12408.h" // port 12408
#include <cstring>
namespace fn_0022ef58 {
PS2X_DECOMP(0x22EF58, BeginPacket, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28);
    const uint32_t kChcr = 0x1000D000u, kMadr = 0x1000D010u, kQwc = 0x1000D020u, kSadr = 0x1000D080u;
    const uint32_t kPcr = 0x1000E020u, kStat = 0x1000E010u;
    const uint32_t half = 0x6B3EA8u, ramBuffer = 0x6B3EACu, write = 0x6B412Cu, pending = 0x6B4164u;
    const uint32_t state = 0x6B3EF4u, cntTag = 0x6B3EF0u, bufferEnd = 0x6B3ED8u, blockArea = 0x6B3EDCu;
    const uint32_t listEnd = 0x6B3EE4u, listLimit = 0x6B3EE0u;
    const uint64_t kBit31 = 0xFFFFFFFF80000000ull; // lui 0x8000: and-ing with it keeps a word's top bits
    // PS2RECOMP-QUIRK: the recompiler takes bc0f as never branching (CPCOND0 always true): no wait for the DMA
    auto waitScratchDma = [&]()
    {
        if ((g.ld32(kChcr) & 0x100u) != 0)
            g.st32(kPcr, 0x100);
    };
    auto sendHalf = [&](uint32_t bytes) // the half's bytes to the RAM buffer (as 0x22F4F8)
    {
        waitScratchDma();
        g.st32(kStat, 0x100);
        const uint32_t from = g.ld32(half), to = g.ld32(ramBuffer);
        if (ps2x_pkt_12408::halvesInRam()) // port 12408: the halves are in main RAM: copied, no scratchpad DMA
            ps2x_pkt_12408::copyHalf(g, from, to, bytes);
        else
        {
            g.st32(kSadr, from);
            g.st32(kMadr, to);
            g.st32(kQwc, bytes >> 4);
            g.st32(kChcr, 0x100);
        }
        const uint32_t p = g.ld32(pending);
        uint32_t ramBufferNow;
        if (p != 0 && !ps2x_pkt_12408::insideHalves(p))
            ramBufferNow = g.ld32(gp - 0x71C4u);
        else
        {
            if (p != 0)
                g.st32(pending, (to + (p - from)) | 0x20000000u);
            ramBufferNow = g.ld32(ramBuffer);
        }
        g.st32(ramBuffer, ramBufferNow + bytes);
        const uint32_t other = g.ld32(half) ^ 0x2000u;
        g.st32(write, other);
        g.st32(half, other);
    };
    auto finish = [&](uint32_t v0)
    {
        std::memcpy(&ctx->r[16], &rdram[frame.at(0x20)], 16);
        std::memcpy(&ctx->r[17], &rdram[frame.at(0x10)], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };

    const uint64_t mode = reg64(ctx, 4);
    const uint64_t wantTag = mode & kBit31;
    uint32_t quadwords = reg(ctx, 5);
    setReg64(ctx, 16, reg64(ctx, 5)); // s0 / s1 as the game keeps them (callees save them)
    setReg64(ctx, 17, reg64(ctx, 4));
    uint64_t now = sext(g.ld32(state));
    for (;;)
    {
        quadwords += 4;
        if ((wantTag & ~now) != 0) // a tag wanted and none open: one quadword for it
            quadwords += 1;
        setReg64(ctx, 16, sext(quadwords));
        setReg64(ctx, 7, now); // a3 (the fakes see it)
        if (now != 0)
        {
            const uint32_t at = g.ld32(gp - 0x6F44u);
            bool reopen = (static_cast<uint32_t>(now) & 0x7FFFFFFFu) != 0x1101u;
            if (!reopen)
            {
                const uint32_t bytes = quadwords << 4, used = at - g.ld32(half);
                if (!(g.ld32(ramBuffer) + used + bytes < g.ld32(bufferEnd)))
                {
                    reopen = true;
                    setReg64(ctx, 5, sext(bytes));
                }
                else
                {
                    uint32_t ramNow;
                    if (used + bytes < 0x2001u || at == 0 || used == 0) // fits in the half (or it is empty)
                        ramNow = g.ld32(gp - 0x71C4u);
                    else
                    {
                        sendHalf(used);
                        ramNow = g.ld32(ramBuffer);
                    }
                    const uint32_t w = g.ld32(write), h = g.ld32(half);
                    g.st32(blockArea, ramNow + bytes + w - h);
                    const uint64_t open = sext(g.ld32(state)) & kBit31;
                    if (open == mode)
                        return finish(1);
                    const uint32_t tagAt = g.ld32(gp - 0x7180u);
                    if ((sext(g.ld32(state)) & ~mode & kBit31) != 0) // close the open tag
                    {
                        const uint32_t qwc = ((ramNow - tagAt + (w - h)) >> 4) - 1u;
                        if (qwc == 0)
                            g.st32(ramBuffer, ramNow - 0x10u); // nothing in it: drop it
                        else
                        {
                            const uint32_t t = tagAt | 0x20000000u;
                            g.st64(t & ~0xFu, 0x10000000ull | qwc);                         // DMA cnt
                            g.st64((t & ~0xFu) + 8u, static_cast<uint64_t>(0x50000000u | qwc) << 32); // VIF DIRECT
                        }
                        g.st32(cntTag, 0);
                        g.st32(state, g.ld32(state) & 0x7FFFFFFFu);
                    }
                    if ((~sext(g.ld32(state)) & mode & kBit31) != 0) // open a tag
                    {
                        const uint32_t at2 = g.ld32(gp - 0x6F44u);
                        const uint32_t used2 = at2 != 0 ? at2 - g.ld32(half) : 0;
                        if (used2 != 0)
                            sendHalf(used2);
                        const uint32_t tag = g.ld32(ramBuffer);
                        const uint32_t s = g.ld32(state);
                        g.st32(cntTag, tag);
                        g.st32(ramBuffer, tag + 0x10u);
                        g.st32(gp - 0x717Cu, s | 0x80000000u);
                    }
                    return finish(1);
                }
            }
            // send what is queued and start a new chain
            if ((wantTag & ~now) != 0)
                quadwords -= 1;
            setReg64(ctx, 4, ~now);
            setReg64(ctx, 6, sext(at));
            setReg64(ctx, 7, now);
            setReg64(ctx, 16, sext(quadwords));
            call(rdram, ctx, runtime, 0x22DCE8u, {});
        }
        // a new block for the DMA list if it is full (as 0x22E3E0)
        const uint32_t end = g.ld32(listEnd);
        uint32_t area;
        setReg64(ctx, 6, sext(end));
        if (end < g.ld32(listLimit) - 8u)
            area = g.ld32(gp - 0x7194u);
        else
        {
            const uint32_t block = (g.ld32(blockArea) + 0x3Fu) & ~0x3Fu;
            if (block + 0x80u < g.ld32(bufferEnd))
            {
                g.st32(blockArea, block + 0x80u);
                g.st32(listLimit, block + 0x78u);
                g.st32(end, 0x7F); // link to the new block
                g.st32(g.ld32(listEnd) + 4u, block);
                g.st32(gp - 0x718Cu, block);
                area = g.ld32(blockArea);
            }
            else
                area = 0;
        }
        if (mode != 0)
            quadwords += 1;
        if (area != 0)
        {
            const uint32_t start = (area + 0x7Fu) & ~0x7Fu, after = start + (quadwords << 4);
            if (!(g.ld32(bufferEnd) < after)) // a new scratchpad chain
            {
                g.st32(blockArea, after);
                g.st32(write, g.ld32(half));
                g.st32(state, 0x1101);
                g.st32(0x6B3EE8u, start);
                g.st32(gp - 0x71C4u, start);
                if (mode != 0) // with its cnt tag
                {
                    g.st32(ramBuffer, start + 0x10u);
                    g.st32(state, 0x80001101u);
                    g.st32(cntTag, start);
                }
                return finish(1);
            }
            setReg64(ctx, 5, sext(after));
        }
        else
            setReg64(ctx, 5, 0);
        const uint32_t undo = quadwords - 1u;
        setReg64(ctx, 4, sext(undo));
        if (mode != 0)
            quadwords = undo;
        setReg64(ctx, 16, sext(quadwords));
        if (g.ld32(0x6B3EC8u) < (quadwords << 4) + 0xC0u)
            return finish(0);
        call(rdram, ctx, runtime, 0x22E120u, {});
        now = sext(g.ld32(gp - 0x717Cu));
    }
}
} // namespace fn_0022ef58

// ===== 0x22F4F8 FlushScratchPacket22F4F8 (was 0022f4f8_FlushScratchPacket22F4F8.cpp) =====
// 0x22F4F8 SendFullPacketHalf(): the PS2 driver builds packets in one of two 8 KB scratchpad halves
// (0x6B3EA8 the half's start, 0x6B412C the write pointer). When something was written, it waits for the last
// scratchpad-to-RAM DMA (channel 8), clears its D_STAT bit and sends the bytes to the RAM buffer at 0x6B3EAC
// (D8_SADR = the half, D8_MADR = 0x6B3EAC, D8_QWC = bytes / 16, D8_CHCR = 0x100 start). A pending pointer into that
// half (0x6B4164, a scratchpad address) is moved to where it lands in RAM (uncached, | 0x20000000). Then the RAM
// buffer moves on by the bytes sent and the other half becomes current. Ends by waiting for the DMA again.
#include "ps2x_decomp.h"
#include "ps2x_pkt_12408.h" // port 12408
namespace fn_0022f4f8 {
PS2X_DECOMP(0x22F4F8, SendFullPacketHalf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kChcr = 0x1000D000u, kMadr = 0x1000D010u, kQwc = 0x1000D020u, kSadr = 0x1000D080u;
    const uint32_t kPcr = 0x1000E020u, kStat = 0x1000E010u;
    const uint32_t half = 0x6B3EA8u, ramBuffer = 0x6B3EACu, write = 0x6B412Cu, pending = 0x6B4164u;
    // a running channel 8: CPCOND0 follows it (D_PCR), wait until it ends
    // PS2RECOMP-QUIRK: the recompiler takes bc0f as never branching (CPCOND0 always true): no wait
    auto waitScratchDma = [&]()
    {
        if ((g.ld32(kChcr) & 0x100u) == 0)
            return false;
        g.st32(kPcr, 0x100);
        return true;
    };
    const uint32_t at = g.ld32(write);
    const uint32_t bytes = at != 0 ? at - g.ld32(half) : 0;
    if (bytes != 0)
    {
        waitScratchDma();
        g.st32(kStat, 0x100);
        const uint32_t from = g.ld32(half), to = g.ld32(ramBuffer);
        if (ps2x_pkt_12408::halvesInRam()) // port 12408: the halves are in main RAM: copied, no scratchpad DMA
            ps2x_pkt_12408::copyHalf(g, from, to, bytes);
        else
        {
            g.st32(kSadr, from);
            g.st32(kMadr, to);
            g.st32(kQwc, bytes >> 4);
            g.st32(kChcr, 0x100);
        }
        const uint32_t p = g.ld32(pending);
        uint32_t ramBufferNow;
        if (p != 0 && !ps2x_pkt_12408::insideHalves(p))
            ramBufferNow = g.ld32(reg(ctx, 28) - 0x71C4u); // the game's gp - 0x71C4 is 0x6B3EAC too
        else
        {
            if (p != 0)
                g.st32(pending, (to + (p - from)) | 0x20000000u);
            ramBufferNow = g.ld32(ramBuffer);
        }
        g.st32(ramBuffer, ramBufferNow + bytes);
        const uint32_t other = g.ld32(half) ^ 0x2000u;
        g.st32(write, other);
        g.st32(half, other);
    }
    setReg64(ctx, 2, waitScratchDma() ? kPcr : 0x10000000u); // v0 as the register address math leaves it
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0022f4f8

// ===== 0x22F680 ReservePacketSpace22F680 (was 0022f680_ReservePacketSpace22F680.cpp) =====
// 0x22F680 ReservePacketSpace22F680(size, waitScratch): rounds size up to 64 bytes (128 above 0x7F) and returns how
// much room the packet buffer has below its end (0x6B3ED8, rounded down the same way) after it. If that room is
// above the minimum (0x6B3EDC, unsigned), the end is copied to 0x6B3ED0, the room to gp - 0x7198, and the room is
// returned. Else, when the rounded size + 0xC0 is more than the buffer size (0x6B3EC8) it returns 0; otherwise it
// lets the GS drain (0x22E120) and tries again. With waitScratch, each try first waits for a running
// scratchpad-to-RAM DMA (channel 8 CHCR STR bit): D_PCR = 0x100, then until CPCOND0.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0022f680 {
PS2X_DECOMP(0x22F680, ReservePacketSpace22F680, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    uint32_t size = reg(ctx, 4);
    const uint64_t waitScratch = reg64(ctx, 5);
    setReg64(ctx, 16, reg64(ctx, 4)); // s0 / s1 as the game keeps them (the callee saves them)
    setReg64(ctx, 17, reg64(ctx, 5));
    uint32_t result;
    for (;;)
    {
        if (waitScratch != 0 && (g.ld32(0x1000D000u) & 0x100u) != 0) // D8_CHCR STR
        {
            g.st32(0x1000E020u, 0x100); // D_PCR: CPCOND0 follows channel 8
            // PS2RECOMP-QUIRK: the recompiler takes bc0f as never branching (CPCOND0 always true), so the wait for
            // the DMA to end is skipped here.
        }
        const uint32_t align = size > 0x7Fu ? 0x7Fu : 0x3Fu;
        const uint32_t end = g.ld32(0x6B3ED8u);
        size = (size + align) & ~align;
        setReg64(ctx, 16, sext(size));
        const uint32_t room = (end & ~align) - size;
        if (g.ld32(0x6B3EDCu) < room)
        {
            g.st32(0x6B3ED0u, end);
            g.st32(reg(ctx, 28) - 0x7198u, room);
            result = room;
            break;
        }
        if (g.ld32(0x6B3EC8u) < size + 0xC0u)
        {
            result = 0;
            break;
        }
        call(rdram, ctx, runtime, 0x22E120u, {});
    }
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x20)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, sext(result));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0022f680

// ===== 0x22F778 ReservePacketSpaceFlush22F778 (was 0022f778_ReservePacketSpaceFlush22F778.cpp) =====
// 0x22F778 ReservePacketSpace(size, flush): 0x22F680 with more effort. size is rounded to 64 bytes (128
// above 0x7F); the room left below the buffer end (0x6B3ED8, rounded the same way) is returned when it is above
// the minimum (0x6B3EDC), as 0x22F680 does (0x6B3ED0 = the end, gp - 0x7198 = the room). Else, unless even a
// fresh buffer could not hold it (size + the used part of the RAM buffer, 0x6B3EDC - 0x6B3EAC + 0x9F rounded to
// 128, + 0x80 above 0x6B3EC8: return 0), it sends what is queued (0x22DCE8), lets the GS drain if the frame counters
// differ (0x22E120), and asks for that many quadwords: 0x22E958 when gp - 0x717C is 0x102, else 0x22EF58(its bit 31,
// ...). Then it tries again. With flush, each try first sends the current scratchpad half to RAM as 0x22F4F8 does
// (the write pointer read through gp - 0x6F44, the game's 0x6B412C).
#include "ps2x_decomp.h"
#include "ps2x_pkt_12408.h" // port 12408
#include <cstring>
namespace fn_0022f778 {
PS2X_DECOMP(0x22F778, ReservePacketSpace, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    static const uint32_t kSave[4] = {0x40, 0x30, 0x20, 0x10}; // s0-s3
    for (int i = 0; i < 4; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28);
    const uint32_t kChcr = 0x1000D000u, kMadr = 0x1000D010u, kQwc = 0x1000D020u, kSadr = 0x1000D080u;
    const uint32_t kPcr = 0x1000E020u, kStat = 0x1000E010u;
    const uint32_t half = 0x6B3EA8u, ramBuffer = 0x6B3EACu, pending = 0x6B4164u;
    // PS2RECOMP-QUIRK: the recompiler takes bc0f as never branching (CPCOND0 always true): no wait for the DMA
    auto waitScratchDma = [&]()
    {
        if ((g.ld32(kChcr) & 0x100u) != 0)
            g.st32(kPcr, 0x100);
    };
    uint32_t size = reg(ctx, 4);
    const uint64_t flush = reg64(ctx, 5);
    setReg64(ctx, 18, reg64(ctx, 4)); // s2 / s3 as the game keeps them (callees save them)
    setReg64(ctx, 19, reg64(ctx, 5));
    uint32_t result;
    for (;;)
    {
        if (flush != 0)
        {
            const uint32_t at = g.ld32(gp - 0x6F44u);
            const uint32_t bytes = at != 0 ? at - g.ld32(half) : 0;
            if (bytes != 0)
            {
                waitScratchDma();
                g.st32(kStat, 0x100);
                const uint32_t from = g.ld32(half), to = g.ld32(ramBuffer);
                if (ps2x_pkt_12408::halvesInRam()) // port 12408: the halves are in main RAM: copied, no scratchpad DMA
                    ps2x_pkt_12408::copyHalf(g, from, to, bytes);
                else
                {
                    g.st32(kSadr, from);
                    g.st32(kMadr, to);
                    g.st32(kQwc, bytes >> 4);
                    g.st32(kChcr, 0x100);
                }
                setReg64(ctx, 7, sext(to)); // a3 (the fakes see it)
                const uint32_t p = g.ld32(pending);
                uint32_t ramBufferNow;
                if (p != 0 && !ps2x_pkt_12408::insideHalves(p))
                    ramBufferNow = g.ld32(gp - 0x71C4u); // the game's gp - 0x71C4 is 0x6B3EAC
                else
                {
                    if (p != 0)
                        g.st32(pending, (to + (p - from)) | 0x20000000u);
                    ramBufferNow = g.ld32(ramBuffer);
                }
                g.st32(ramBuffer, ramBufferNow + bytes);
                const uint32_t other = g.ld32(half) ^ 0x2000u;
                g.st32(0x6B412Cu, other);
                g.st32(half, other);
            }
            waitScratchDma();
        }
        const uint32_t align = size > 0x7Fu ? 0x7Fu : 0x3Fu;
        const uint32_t end = g.ld32(0x6B3ED8u), minimum = g.ld32(0x6B3EDCu);
        size = (size + align) & ~align;
        setReg64(ctx, 18, sext(size));
        const uint32_t room = (end & ~align) - size;
        if (minimum < room)
        {
            g.st32(0x6B3ED0u, end);
            g.st32(gp - 0x7198u, room);
            result = room;
            break;
        }
        const uint32_t used = (minimum - g.ld32(ramBuffer) + 0x9Fu) & ~0x7Fu;
        setReg64(ctx, 16, sext(used));
        if (g.ld32(0x6B3EC8u) < size + used + 0x80u)
        {
            result = 0;
            break;
        }
        const uint32_t mode = g.ld32(gp - 0x717Cu);
        setReg64(ctx, 17, sext(mode));
        setReg64(ctx, 4, ~0x7Full);
        setReg64(ctx, 5, 0);
        setReg64(ctx, 6, sext(minimum));
        call(rdram, ctx, runtime, 0x22DCE8u, {});
        const uint32_t shown = g.ld32(0x6B3EE4u);
        setReg64(ctx, 4, 0x6B3EC0u);
        setReg64(ctx, 5, sext(shown));
        if (g.ld32(0x6B3EC0u + 4u * g.ld8(0x6B3ECCu)) != shown)
            call(rdram, ctx, runtime, 0x22E120u, {});
        setReg64(ctx, 5, used >> 4);
        if (mode == 0x102u)
        {
            setReg64(ctx, 4, used >> 4);
            call(rdram, ctx, runtime, 0x22E958u, {});
        }
        else
        {
            setReg64(ctx, 4, sext(mode) & 0xFFFFFFFF80000000ull);
            call(rdram, ctx, runtime, 0x22EF58u, {});
        }
    }
    for (int i = 0; i < 4; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, sext(result));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0022f778

// ===== 0x22FA28 OpenDirectPacket22FA28 (was 0022fa28_OpenDirectPacket22FA28.cpp) =====
// 0x22FA28 OpenDirectPacket(restart, quadwords): starts a GIF-direct part of the DMA chain big enough for
// quadwords + 3. After 0x22EF58(0, 2) (0 back: return 0) it continues the open part (gp - 0x6F10, the game's
// 0x6B4160) when its room (gp - 0x719C minus it) still holds quadwords + 4, at that part + 0x10 (uncached bits
// cleared); else it reserves new space (0x22F778((quadwords + 3) * 16, 0); 0 back: return 0) and marks it
// (gp - 0x719C = gp - 0x71A0 | 0x30000000).
//   - With an open part at 0x6B4160 that one is closed: a VIF DIRECT tag (0x50000003 with the count at gp - 0x7C04
//     + 0x3F0) 0x30 bytes back, a GIF tag (NLOOP 0x40, A+D) and a DMA ref word to the new space, and gp - 0x6F10
//     moves 0x20 on. Else the new space goes to 0x6B3EEC.
//   - gp - 0x6F10 becomes the space | 0x30000000.
//   - Then the packet gets its opening quadwords from the templates at 0x703670...: with restart and a pending
//     tag (0x6B4164), that tag becomes the 0x703670 one (after waiting for the scratchpad DMA unless the tag is in
//     the scratchpad) and 0x703680 goes at 0x6B412C (the next write through gp - 0x6F44, the game's 0x6B412C);
//     else 0x703690 goes at 0x6B412C. Last 0x7036A0 at 0x6B412C, which becomes the pending tag. Returns 1.
#include "ps2x_decomp.h"
#include "ps2x_pkt_12408.h" // port 12408
#include <cstring>
namespace fn_0022fa28 {
PS2X_DECOMP(0x22FA28, OpenDirectPacket, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        std::memcpy(&ctx->r[16], &rdram[frame.at(0x20)], 16);
        std::memcpy(&ctx->r[17], &rdram[frame.at(0x10)], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    auto put = [&](uint32_t at, uint64_t lo, uint64_t hi) // sq
    {
        g.st64(at & ~0xFu, lo);
        g.st64((at & ~0xFu) + 8u, hi);
    };
    auto copy = [&](uint32_t at, uint32_t from) { put(at, g.ld64(from), g.ld64(from + 8u)); };
    const uint32_t gp = reg(ctx, 28);
    const uint64_t restart = reg64(ctx, 4);
    const uint32_t quadwords = reg(ctx, 5);
    setReg64(ctx, 16, reg64(ctx, 5)); // s0 / s1 as the game keeps them (callees save them)
    setReg64(ctx, 17, reg64(ctx, 4));
    if (call(rdram, ctx, runtime, 0x22EF58u, {0u, 2u}) == 0)
        return finish(0);
    const uint32_t open = g.ld32(gp - 0x6F10u);
    uint32_t space;
    if (open != 0 && !(g.ld32(gp - 0x719Cu) - open < (quadwords + 4u) << 4))
        space = (open + 0x10u) & 0xCFFFFFFFu;
    else
    {
        space = call(rdram, ctx, runtime, 0x22F778u, {(quadwords + 3u) << 4, 0u});
        if (space == 0)
            return finish(0);
        g.st32(gp - 0x719Cu, g.ld32(gp - 0x71A0u) | 0x30000000u);
    }
    if (const uint32_t part = g.ld32(0x6B4160u); part != 0)
    {
        const uint64_t count = static_cast<uint64_t>(sext(g.ld32(gp - 0x7C04u) + 0x3F0u));
        put(part - 0x30u, (count << 32) | 0x50000003ull, 0);              // VIF DIRECT
        put(g.ld32(0x6B4160u), 0x1000000000000040ull, 0xE);              // GIF tag: NLOOP 0x40, one A+D
        const uint32_t next = g.ld32(0x6B4160u) + 0x10u;
        g.st32(0x6B4160u, next);
        put(next, (static_cast<uint64_t>(space) << 32) | 0x20000000ull, 0); // DMA ref to the space
        g.st32(gp - 0x6F10u, next + 0x10u);
    }
    else
        g.st32(0x6B3EECu, space);
    g.st32(gp - 0x6F10u, space | 0x30000000u);

    const uint32_t write = 0x6B412Cu, pending = 0x6B4164u;
    const uint32_t tag = g.ld32(pending);
    if (restart != 0 && tag != 0)
    {
        if (!ps2x_pkt_12408::insideHalves(tag) && (g.ld32(0x1000D000u) & 0x100u) != 0)
            g.st32(0x1000E020u, 0x100); // wait for the scratchpad DMA: CPCOND0 follows channel 8
        // PS2RECOMP-QUIRK: the recompiler takes bc0f as never branching (CPCOND0 always true): no wait
        copy(g.ld32(pending), 0x703670u);
        const uint32_t p = g.ld32(write);
        copy(p, 0x703680u);
        g.st32(gp - 0x6F44u, p + 0x10u);
    }
    else
    {
        const uint32_t p = g.ld32(write);
        copy(p, 0x703690u);
        g.st32(write, p + 0x10u);
    }
    copy(g.ld32(write), 0x7036A0u);
    const uint32_t last = g.ld32(write);
    g.st32(pending, last);
    g.st32(write, last + 0x10u);
    finish(1);
}
} // namespace fn_0022fa28

// ===== 0x22FC60 InstallGsHandlers22FC60 (was 0022fc60_InstallGsHandlers22FC60.cpp) =====
// 0x22FC60 InstallGsHandlers22FC60(): the PS2 driver's interrupt setup. Keeps gp at 0x6B3F14 (for the handlers),
// adds 0x22DA28 as the VBLANK-start interrupt handler (AddIntcHandler(2, ..., 0), id at gp - 0x7BF0) and 0x22D460
// as the DMA handler of channels 1 (VIF1, id at gp - 0x7BEC) and 2 (GIF, gp - 0x7BE8). If one fails (-1) the ones
// added before it are removed, their ids become -1, and it returns 0. Else it marks the handlers on
// (gp - 0x7167), enables them (EnableIntc / EnableDmac answers at gp - 0x7BE4 / -0x7BE3 / -0x7BE2), sets VIF0_ERR
// bit 1 (and writes the same word to VIF1_ERR), clears D_CTRL bits 1 and 8-10, and returns 1.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0022fc60 {
PS2X_DECOMP(0x22FC60, InstallGsHandlers22FC60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        std::memcpy(&ctx->r[16], &rdram[frame.at(0x20)], 16);
        std::memcpy(&ctx->r[17], &rdram[frame.at(0x10)], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t gp = reg(ctx, 28);
    const uint32_t vblankId = gp - 0x7BF0u, vif1Id = gp - 0x7BECu, gifId = gp - 0x7BE8u;
    const uint32_t kFailed = 0xFFFFFFFFu;
    const uint32_t kDmaHandler = 0x22D460u;
    g.st32(0x6B3F14u, gp);
    setReg64(ctx, 2, 0x6B3F14u); // v0 as the game leaves it (the kernel call's answer replaces it)

    const uint32_t vblank = call(rdram, ctx, runtime, 0x321000u, {2u, 0x22DA28u, 0u}); // AddIntcHandler
    setReg64(ctx, 17, sext(kFailed)); // s1
    g.st32(vblankId, vblank);
    if (vblank == kFailed)
        return finish(0);
    setReg64(ctx, 16, sext(kDmaHandler)); // s0
    setReg64(ctx, 2, 0x230000u); // v0 as the game leaves it (it builds the handler address there)
    const uint32_t vif1 = call(rdram, ctx, runtime, 0x321030u, {1u, kDmaHandler, 0u}); // AddDmacHandler
    g.st32(vif1Id, vif1);
    if (vif1 == kFailed)
    {
        call(rdram, ctx, runtime, 0x321020u, {2u, g.ld32(vblankId)}); // RemoveIntcHandler
        g.st32(vblankId, kFailed);
        return finish(0);
    }
    const uint32_t gif = call(rdram, ctx, runtime, 0x321030u, {2u, kDmaHandler, 0u});
    setReg64(ctx, 16, sext(gif));
    g.st32(gifId, gif);
    if (gif == kFailed)
    {
        call(rdram, ctx, runtime, 0x321050u, {1u, g.ld32(vif1Id)}); // RemoveDmacHandler
        const uint32_t id = g.ld32(vblankId);
        g.st32(vif1Id, kFailed);
        call(rdram, ctx, runtime, 0x321020u, {2u, id});
        g.st32(vblankId, kFailed);
        return finish(0);
    }
    g.st8(gp - 0x7167u, 1);
    g.st8(gp - 0x7BE4u, static_cast<uint8_t>(call(rdram, ctx, runtime, 0x321DC0u, {2u}))); // EnableIntc
    g.st8(gp - 0x7BE3u, static_cast<uint8_t>(call(rdram, ctx, runtime, 0x321E90u, {1u}))); // EnableDmac
    g.st8(gp - 0x7BE2u, static_cast<uint8_t>(call(rdram, ctx, runtime, 0x321E90u, {2u})));
    const uint32_t err = g.ld32(0x10003820u) | 2u; // VIF0_ERR
    g.st32(0x10003820u, err);
    g.st32(0x10003C20u, err); // VIF1_ERR
    g.st32(0x1000E000u, g.ld32(0x1000E000u) & 0xFFFFF8FDu); // D_CTRL
    finish(1);
}
} // namespace fn_0022fc60

// ===== 0x22FD98 ShutdownGsDriver22FD98 (was 0022fd98_ShutdownGsDriver22FD98.cpp) =====
// 0x22FD98 ShutdownGsDriver22FD98(): the PS2 driver's last frame. Sends what is queued (0x22DCE8), then closes an
// open DMA chain (0x6B3EB8 its first tag word, 0x6B3EBC the last tag, 0x6B3EB0 / 0x6B3EB4 addresses): with a
// second part (0x6B3EB4) the last tag becomes 0x1121 (with 0x6B3EB0) and an end tag 0x122 follows it (with
// 0x6B3EB4); else the last tag gets the first word and 0x6B3EB0. The four words are cleared. Then the pending
// queue is flushed (0x22D380), the GS is let drain (0x22E120) unless the frame counters already match
// (0x6B3EC0[*(0x6B3ECC)] vs 0x6B3EE4), it waits for the interrupt handlers to go idle (0x6B3EF8 and 0x6B415C both
// 0), and the handlers are removed (0x22FF38, whose answer it returns).
#include "ps2x_decomp.h"
namespace fn_0022fd98 {
PS2X_DECOMP(0x22FD98, ShutdownGsDriver22FD98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x10);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t chainAddr = 0x6B3EB0u, chainAddr2 = 0x6B3EB4u, chainFirst = 0x6B3EB8u, lastTag = 0x6B3EBCu;
    call(rdram, ctx, runtime, 0x22DCE8u, {});
    if (g.ld32(chainFirst) != 0)
    {
        if ((g.ld32(0x1000D000u) & 0x100u) != 0) // a running scratchpad-to-RAM DMA: CPCOND0 follows it
            g.st32(0x1000E020u, 0x100);
        // PS2RECOMP-QUIRK: the recompiler takes bc0f as never branching (CPCOND0 always true): no wait
        const uint32_t tag = g.ld32(reg(ctx, 28) - 0x71B4u); // the game's gp - 0x71B4 is 0x6B3EBC
        setReg64(ctx, 4, sext(tag));
        if (g.ld32(chainAddr2) != 0)
        {
            g.st32(tag, 0x1121);
            g.st32(g.ld32(lastTag) + 4u, g.ld32(chainAddr));
            const uint32_t last = g.ld32(lastTag);
            g.st32(lastTag, last + 8u);
            g.st32(last + 8u, 0x122);
            g.st32(g.ld32(lastTag) + 4u, g.ld32(chainAddr2));
            setReg64(ctx, 4, sext(last));
            setReg64(ctx, 5, 0x122);
        }
        else
        {
            g.st32(g.ld32(lastTag), g.ld32(chainFirst));
            const uint32_t last = g.ld32(lastTag);
            g.st32(last + 4u, g.ld32(chainAddr));
            setReg64(ctx, 4, sext(last));
        }
        g.st32(chainAddr, 0);
        g.st32(chainAddr2, 0);
        g.st32(chainFirst, 0);
        g.st32(lastTag, 0);
    }
    call(rdram, ctx, runtime, 0x22D380u, {});
    const uint32_t frames = 0x6B3EC0u;
    const uint32_t shown = g.ld32(0x6B3EE4u);
    setReg64(ctx, 4, frames);
    setReg64(ctx, 5, sext(shown));
    if (g.ld32(frames + 4u * g.ld8(0x6B3ECCu)) != shown)
        call(rdram, ctx, runtime, 0x22E120u, {});
    while (g.ld8(0x6B3EF8u) != 0 || g.ld8(0x6B415Cu) != 0) // the interrupt handlers are still busy
    {
        pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
    }
    call(rdram, ctx, runtime, 0x22FF38u, {});
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0022fd98

// ===== 0x22FF38 RemoveInterruptHandlers (was 0022ff38_RemoveInterruptHandlers.cpp) =====
// 0x22FF38 RemoveInterruptHandlers(): undoes the handlers a graphics module put in. Turns off the interrupts and
// DMA channel it had turned on (flags at gp-0x7BE2: 0x321E28 DisableIntc(2), gp-0x7BE3: DisableIntc(1), gp-0x7BE4:
// 0x321D58 DisableDmac(2); each flag cleared), then removes its handlers (0x321050 RemoveIntcHandler(2, id at
// gp-0x7BE8), RemoveIntcHandler(1, id at gp-0x7BEC), 0x321020 RemoveDmacHandler(2, id at gp-0x7BF0)), setting
// each id to -1.
#include "ps2x_decomp.h"
namespace fn_0022ff38 {
PS2X_DECOMP(0x22FF38, RemoveInterruptHandlers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t gp = reg(ctx, 28);
    const uint32_t vblankOn = gp - 0x7BE2u, sbusOn = gp - 0x7BE3u, dmaOn = gp - 0x7BE4u;
    const uint32_t vblankId = gp - 0x7BE8u, sbusId = gp - 0x7BECu, dmaId = gp - 0x7BF0u;
    setReg(ctx, 2, g.ld8(vblankOn)); // v0 keeps the flag unless a call below replaces it
    if (reg64(ctx, 2) != 0)
    {
        call(rdram, ctx, runtime, 0x321E28u, {2u});
        g.st8(vblankOn, 0);
    }
    setReg(ctx, 2, g.ld8(sbusOn)); // v0 keeps the flag unless a call below replaces it
    if (reg64(ctx, 2) != 0)
    {
        call(rdram, ctx, runtime, 0x321E28u, {1u});
        g.st8(sbusOn, 0);
    }
    setReg(ctx, 2, g.ld8(dmaOn)); // v0 keeps the flag unless a call below replaces it
    if (reg64(ctx, 2) != 0)
    {
        call(rdram, ctx, runtime, 0x321D58u, {2u, g.ld32(vblankId)});
        g.st8(dmaOn, 0);
    }
    call(rdram, ctx, runtime, 0x321050u, {2u, g.ld32(vblankId)});
    const uint32_t sbusHandler = g.ld32(sbusId);
    g.st32(vblankId, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x321050u, {1u, sbusHandler});
    const uint32_t dmaHandler = g.ld32(dmaId);
    g.st32(sbusId, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x321020u, {2u, dmaHandler});
    g.st32(dmaId, 0xFFFFFFFFu);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0022ff38

// ===== 0x22FFD0 InitDmaBuffers22FFD0 (was 0022ffd0_InitDmaBuffers22FFD0.cpp) =====
// 0x22FFD0 InitDmaBuffers() (sets up the render DMA buffers): without a buffer yet (gp - 0x7BF8) one of the
// requested size (gp - 0x7BF4, default 1 MB) + 0x80 is allocated (0x7310D0, hint 0x40411; NULL returns 0) and the
// size word cleared (the buffer is then ours). The buffer is aligned to 0x80 and the DMA hardware set up
// (0x22FC60); if that fails our own buffer is freed (0x7310D4) and 0 returned. The first 0x800 bytes (gp - 0x7C04)
// become the fixed packet: cleared, a GIF tag at +0x70, DMA tags at +0x200 / +0x210 / +0x3F0 and 0x7F-tag ends from
// +0x400; after them come two half buffers (rest less 4 per entry of gp - 0x7BFA, halved and rounded to 0x80) whose
// pointers and cursors go to 0x6B3EC0..0x6B3F12. Four DMA chain heads at 0x703670..0x7036A0 point at the packet, the
// data cache over it is written back (0x321B90), and the remaining state (0x6B3EA8..0x6B4164) reset. Returns 1.
#include "ps2x_decomp.h"
#include "ps2x_pkt_12408.h" // port 12408
#include <cstring>
namespace fn_0022ffd0 {
PS2X_DECOMP(0x22FFD0, InitDmaBuffers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    static const uint32_t kAt[3] = {0x30, 0x20, 0x10}; // s0-s2
    for (int i = 0; i < 3; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 3; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        ret(ctx, v0);
    };
    auto sq = [&](uint32_t a, uint64_t lo, uint64_t hi) { st<uint64_t>(rdram, a & ~15u, lo); st<uint64_t>(rdram, (a & ~15u) + 8u, hi); };
    const uint32_t gp = reg(ctx, 28);
    const uint32_t bufferAt = gp - 0x7BF8u, sizeAt = gp - 0x7BF4u, packetAt = gp - 0x7C04u;

    uint32_t size = g.ld32(sizeAt) != 0 ? g.ld32(sizeAt) : 0x100000u;
    if (g.ld32(bufferAt) == 0)
    {
        const uint32_t buffer = call(rdram, ctx, runtime, g.ld32(0x7310D0u), {size + 0x80u, 0x40411u});
        g.st32(bufferAt, buffer);
        if (buffer == 0)
            return finish(0);
        g.st32(sizeAt, 0);
    }
    uint32_t base = (g.ld32(bufferAt) + 0x7Fu) & 0xFFFFFF80u;
    if (call(rdram, ctx, runtime, 0x22FC60u) == 0)
    {
        if (g.ld32(sizeAt) == 0) // our own buffer
            call(rdram, ctx, runtime, g.ld32(0x7310D4u), {g.ld32(bufferAt)});
        return finish(0);
    }

    const uint32_t reserved = static_cast<uint32_t>(g.ld16(gp - 0x7BFAu)) << 2;
    g.st32(packetAt, base);
    base += 0x800u;
    size = size - 0x800u - reserved;
    g.st32(0x6B3EC0u, base);
    const uint32_t half = (size >> 1) & 0xFFFFFF80u;
    g.st8(0x6B3ECCu, 0);
    g.st16(0x6B3F10u, 0);
    const uint32_t second = base + half;
    g.st32(0x6B3EC8u, half);
    g.st32(0x6B3EC4u, second);
    g.st32(0x6B3F0Cu, second + half);
    g.st16(0x6B3F12u, 0);
    g.st32(0x6B3EE4u, base);
    g.st32(0x6B412Cu, 0);
    g.st32(0x6B3EE0u, base + 0x78u);
    g.st32(0x6B3EDCu, base + 0x80u);
    g.st32(0x6B3ED0u, second);
    g.st32(0x6B3ED8u, second);
    g.st32(0x6B4160u, 0);
    g.st32(0x6B3EE8u, 0);
    g.st32(0x6B3EF0u, 0);
    g.st32(0x6B3EF4u, 0);
    for (uint32_t i = 0; i < 0x80u; ++i) // the fixed packet cleared
        sq((i << 4) + g.ld32(packetAt), 0, 0);
    const uint64_t kTags = 0x1300000011000000ull; // two GS register descriptors (the pair used below)
    sq(g.ld32(packetAt) + 0x70u, 0x11000000u, 0x0600000000000000ull);
    sq(g.ld32(packetAt) + 0x200u, 0x06008000u, 0);
    sq(g.ld32(packetAt) + 0x210u, kTags, kTags);
    sq(g.ld32(packetAt) + 0x3F0u, 0x60000040u, 0);
    for (uint32_t i = 0x40; i < 0x80u; ++i)
        sq((i << 4) + g.ld32(packetAt), 0, 0x7Fu);
    const uint64_t packet = static_cast<uint64_t>(g.ld32(packetAt)) << 32; // lwu
    sq(0x703670u, packet | 0x30000021u, kTags);
    const uint32_t halfNow = g.ld32(0x6B3EC8u);
    sq(0x703690u, packet | 0x30000022u, kTags);
    sq(0x703680u, 0x10000000u, kTags);
    const uint32_t start = g.ld32(packetAt);
    sq(0x7036A0u, 0x10000000u, 0);
    setReg64(ctx, 6, kTags); // a2 / a3 / t0 as the game leaves them for the (faked) cache call
    setReg(ctx, 7, 0x10000000u);
    {
        const uint64_t t0[2] = {0x10000000u, 0};
        std::memcpy(&ctx->r[8], t0, 16);
    }
    call(rdram, ctx, runtime, 0x321B90u, {start, (halfNow << 1) + start + 0x7FFu});
    g.st8(0x6B3EF8u, 0);
    g.st32(0x6B3EA8u, ps2x_pkt_12408::setUpHalves(rdram, ctx, runtime)); // port 12408 (was the scratchpad 0x70000000)
    g.st32(0x6B3EACu, 0);
    g.st32(0x6B3EB0u, 0);
    g.st32(0x6B3EB4u, 0);
    g.st32(0x6B3EB8u, 0);
    g.st8(0x6B415Cu, 0);
    g.st32(0x6B4164u, 0);
    g.st8(0x6B3F08u, 0);
    finish(1);
}
} // namespace fn_0022ffd0

// ===== 0x2302C8 CloseResourceBuffer (was 002302c8_CloseResourceBuffer.cpp) =====
// 0x2302C8 CloseResourceBuffer(): calls 0x22FD98, clears gp-0x7C04, frees the buffer at gp-0x7BF8 with RwFree
// unless gp-0x7BF4 says it is not owned (nonzero), then clears gp-0x7BF8, gp-0x7BF4, gp-0x7C00 and the byte at
// gp-0x7BFC. v0 as the last callee leaves it.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002302c8 {
PS2X_DECOMP(0x2302C8, CloseResourceBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x22FD98u);
    const uint32_t gp = reg(ctx, 28);
    const uint32_t notOwned = g.ld32(gp - 0x7BF4u);
    setReg(ctx, 2, notOwned);
    g.st32(gp - 0x7C04u, 0);
    if (notOwned == 0)
    {
        const uint32_t rwFree = g.ld32(rw_engine::kFree);
        setReg(ctx, 3, 0x730000u);
        setReg(ctx, 2, rwFree);
        call(rdram, ctx, runtime, rwFree, {g.ld32(gp - 0x7BF8u)});
    }
    g.st32(gp - 0x7BF8u, 0);
    g.st32(gp - 0x7BF4u, 0);
    g.st32(gp - 0x7C00u, 0);
    g.st8(gp - 0x7BFCu, 0);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002302c8

// ===== 0x230310 HighestBitIndex (was 00230310_HighestBitIndex.cpp) =====
// 0x230310 HighestBitIndex(x): the index of the highest set bit of x (0 for 1, 31 for 0x80000000), -1 for 0.
// Shifts x right one bit at a time and counts, as the original loop does.
#include "ps2x_decomp.h"
namespace fn_00230310 {
PS2X_DECOMP(0x230310, HighestBitIndex, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    int32_t index = -1;
    if (reg64(ctx, 4) != 0)
    {
        uint32_t x = reg(ctx, 4);
        do
        {
            x >>= 1;
            index++;
        } while (x != 0);
        setReg(ctx, 4, 0);
    }
    return ret(ctx, static_cast<uint32_t>(index));
}
} // namespace fn_00230310

// ===== 0x230338 RenderStateSet230338 (was 00230338_RenderStateSet230338.cpp) =====
// 0x230338 RenderStateSet230338(state, value) (RenderWare's PS2 render state set): states 1-30 (the game's jump table
// at 0x6AA800) update the GS register copies in gp-relative memory and, for most, send the changed registers at once
// as an A+D packet at *(0x6B412C) after telling the GS to wait (0x22EF58(0x80000000, register count + 1)). The copies:
// gp - 0x7B60 the renderer's flags, gp - 0x7BA0 TEST_1, gp - 0x7BB0 ZBUF_1, gp - 0x7B80 CLAMP_1, gp - 0x7B78 TEX1_1,
// gp - 0x7B70 ALPHA_1 (from the blend table 0x5C0CE8, 6 x 6 words, by source gp - 0x7B54 / destination gp - 0x7B58),
// gp - 0x7B88 FOGCOL. After most packets the running end goes to gp - 0x6F44 (as the game does; state 1 updates
// 0x6B412C itself).
//   1 texture raster (0x246A20 then 0x246AF8 make it current; the alpha test follows a palettised raster),
//   2 / 3 / 4 texture address (both / U / V: 1 = wrap, 3 = clamp; 0 and 2 are refused), 5 (only clears flag 0x100),
//   6 Z test, 7 shade mode (1 = flat, 2 = Gouraud), 8 Z write, 9 texture filter (1-6), 10 / 11 blend source /
//   destination (1, 2, 5-8), 12 vertex alpha, 14 (flag 0x20 and bit 0 of 0x6B3550 into gp - 0x7B20), 15 fog colour
//   (R and B swapped), 16 (1 only: gp - 0x6F08 = 0x703CD0), 20 (bit 5 of gp - 0x7B20 into 0x6B3550, gp - 0x6F30 =
//   value), 29 alpha test function (1-8), 30 alpha reference (value * 0.502). Others return 0; done returns 1 (state 1
//   returns 0 when the raster could not be made current).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00230338 {
PS2X_DECOMP(0x230338, RenderStateSet230338, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint64_t v0)
    {
        std::memcpy(&ctx->r[16], &rdram[frame.at(0x20)], 16);
        std::memcpy(&ctx->r[17], &rdram[frame.at(0x10)], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    auto sq = [&](uint32_t a, uint64_t lo, uint64_t hi) { st<uint64_t>(rdram, a & ~15u, lo); st<uint64_t>(rdram, (a & ~15u) + 8u, hi); };
    const uint32_t gp = reg(ctx, 28);
    const uint32_t packetPtr = 0x6B412Cu, end = gp - 0x6F44u;
    const uint32_t flags = gp - 0x7B60u, test = gp - 0x7BA0u, zbuf = gp - 0x7BB0u, clamp = gp - 0x7B80u,
                   tex1 = gp - 0x7B78u, alpha = gp - 0x7B70u, fogcol = gp - 0x7B88u;
    auto get = [&](uint32_t a) { return ld<uint64_t>(rdram, a); };
    auto put = [&](uint32_t a, uint64_t v) { st<uint64_t>(rdram, a, v); };
    const uint32_t state = reg(ctx, 4);
    const uint64_t value = reg64(ctx, 5);
    const uint32_t value32 = static_cast<uint32_t>(value);
    auto wait = [&](uint32_t n) { call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, n}); };
    // an A+D tag for one register then the register; the end goes to gp - 0x6F44
    auto send = [&](uint64_t data, uint32_t reg)
    {
        wait(2);
        const uint32_t at = g.ld32(packetPtr);
        sq(at, 0x1000000000008001ull, 0xEu);
        g.st32(packetPtr, at + 0x10u);
        sq(at + 0x10u, data, reg);
        g.st32(end, at + 0x20u);
        finish(1);
    };
    auto blend = [&]() // ALPHA_1 from the blend table by source / destination
    {
        const int32_t src = static_cast<int32_t>(g.ld32(gp - 0x7B54u)), dst = static_cast<int32_t>(g.ld32(gp - 0x7B58u));
        setReg64(ctx, 6, sext(static_cast<uint32_t>(src)));
        const uint64_t a = sext(g.ld32(static_cast<uint32_t>(dst) * 4u + static_cast<uint32_t>(src) * 0x18u + 0x5C0CE8u));
        put(alpha, a);
        if (static_cast<int64_t>(a) < 0)
            return finish(0);
        if (dst == 1 && src == 1)
            put(alpha, a | 0x8000000000ull);
        send(get(alpha), 0x42u);
    };
    static const uint32_t kBlend[9] = {0, 0, 1, ~0u, ~0u, 2, 3, 4, 5}; // value -> table index (~0 = refused)

    switch (state)
    {
    case 1: // texture raster
    {
        uint32_t ok = 1;
        g.st32(gp - 0x6F38u, value32);
        if (value != 0)
        {
            setReg64(ctx, 4, value);
            call(rdram, ctx, runtime, 0x246A20u);
            if (call(rdram, ctx, runtime, 0x246AF8u, {g.ld32(0x6B4138u), 0u}) != 0)
            {
                put(flags, get(flags) | 0x10u);
                g.st32(gp - 0x6F3Cu, (g.ld8(g.ld32(0x6B4138u) + 0x23u) & 0xFu) != 6u ? 1u : 0u);
            }
            else
            {
                g.st32(0x6B4134u, 0);
                ok = 0;
                g.st32(gp - 0x6F38u, 0);
                put(flags, get(flags) & ~0x10ull);
            }
        }
        else
        {
            g.st32(0x6B4134u, 0);
            put(flags, get(flags) & ~0x10ull);
        }
        if (g.ld32(0x6B413Cu) != 0 || g.ld32(0x6B4134u) != 0)
            put(flags, get(flags) | 0x40u);
        else
            put(flags, get(flags) & ~0x40ull);
        const uint64_t t = get(test);
        const bool palettised = g.ld32(0x6B4134u) != 0;
        if (palettised ? (t & 1u) != 0 : (t & 1u) == 0)
            return finish(ok);
        put(test, palettised ? (t | 1u) : (t & ~1ull)); // the alpha test follows
        wait(2);
        const uint32_t at = g.ld32(packetPtr);
        sq(at, 0x1000000000008001ull, 0xEu);
        g.st32(packetPtr, at + 0x10u);
        sq(at + 0x10u, get(test), 0x47u);
        g.st32(packetPtr, at + 0x20u);
        return finish(ok);
    }
    case 2: case 3: case 4: // texture address: both, U, V
    {
        if (value != 1u && value != 3u)
            return finish(0);
        const bool clampIt = value == 3u;
        if (state == 2)
            put(clamp, clampIt ? 5u : 0u);
        else if (state == 3)
            put(clamp, clampIt ? (get(clamp) | 1u) : (get(clamp) & ~3ull));
        else
            put(clamp, clampIt ? (get(clamp) | 4u) : (get(clamp) & ~0xCull));
        return send(get(clamp), 8u);
    }
    case 5:
        if (value == 0)
            return finish(0);
        put(flags, get(flags) & ~0x100ull);
        return finish(1);
    case 6: // Z test
        put(test, (get(test) & 0xFFFFFFFFFFF8FFFFull) | (value == 0 ? 0x30000u : 0x50000u));
        return send(get(test), 0x47u);
    case 7: // shade mode
        if (value == 1u)
            put(flags, get(flags) & ~8ull);
        else if (value == 2u)
            put(flags, get(flags) | 8u);
        else
            return finish(0);
        return finish(1);
    case 8: // Z write
    {
        if (value == 0)
            put(zbuf, get(zbuf) | 0x100000000ull);
        else
        {
            put(zbuf, get(zbuf) & 0xFFFFFFFEFFFFFFFFull);
            const uint64_t t = get(test);
            if ((t & 0x10000u) == 0) // Z writes need the Z test on
                put(test, (t & 0xFFFFFFFFFFF8FFFFull) | 0x30000u);
        }
        wait(3);
        const uint32_t at = g.ld32(packetPtr);
        sq(at, 0x1000000000008002ull, 0xEu);
        g.st32(packetPtr, at + 0x10u);
        sq(at + 0x10u, get(zbuf), 0x4Eu);
        g.st32(packetPtr, at + 0x20u);
        sq(at + 0x20u, get(test), 0x47u);
        g.st32(end, at + 0x30u);
        return finish(1);
    }
    case 9: // texture filter
    {
        static const uint32_t kFilter[7] = {0, 0, 0x60, 0x80, 0x120, 0xC0, 0x160};
        if (value32 - 1u >= 6u)
            return finish(0);
        put(tex1, (get(tex1) & ~0x1E0ull) | kFilter[value32]);
        return send(get(tex1), 0x14u);
    }
    case 10: case 11: // blend source / destination
        if (value32 - 1u >= 8u || kBlend[value32] == ~0u)
            return finish(0);
        g.st32(state == 10 ? gp - 0x7B58u : gp - 0x7B54u, kBlend[value32]);
        return blend();
    case 12: // vertex alpha
        g.st32(gp - 0x6F34u, value != 0 ? 1u : 0u);
        if (value != 0 || g.ld32(0x6B4134u) != 0)
            put(flags, get(flags) | 0x40u);
        else
            put(flags, get(flags) & ~0x40ull);
        return finish(1);
    case 14:
    {
        const uint8_t b = g.ld8(0x6B3550u);
        put(flags, value != 0 ? (get(flags) | 0x20u) : (get(flags) & ~0x20ull));
        g.st8(gp - 0x7B20u, static_cast<uint8_t>(value != 0 ? (b | 1u) : (b & 0xFEu)));
        return finish(1);
    }
    case 15: // fog colour, R and B swapped
    {
        wait(2);
        const uint64_t colour = ((value32 >> 16) & 0xFFu) | (value32 & 0xFF00u) | ((value32 & 0xFFu) << 16);
        put(fogcol, colour);
        const uint32_t at = g.ld32(packetPtr);
        sq(at, 0x1000000000008001ull, 0xEu);
        g.st32(packetPtr, at + 0x10u);
        sq(at + 0x10u, get(fogcol), 0x3Du);
        g.st32(end, at + 0x20u);
        return finish(1);
    }
    case 16:
        if (value != 1u)
            return finish(0);
        g.st32(gp - 0x6F08u, 0x703CD0u);
        return finish(1);
    case 20:
    {
        const uint8_t b = g.ld8(gp - 0x7B20u);
        g.st8(0x6B3550u, static_cast<uint8_t>(value != 1u ? (b | 0x20u) : (b & 0xDFu)));
        g.st32(gp - 0x6F30u, value32);
        return finish(1);
    }
    case 29: // alpha test function
    {
        static const uint32_t kTest[9] = {0, 1, 5, 9, 7, 0xD, 0xF, 0xB, 2};
        if (value32 - 1u >= 8u)
            return finish(0);
        put(test, (get(test) & ~0xFull) | kTest[value32]);
        const uint64_t t = get(test);
        if (t & 1u)
            put(test, t & 0xFFFFFFFFFFFFCFFFull);
        return send(get(test), 0x47u);
    }
    case 30: // alpha reference
    {
        ctx->f[0] = mul_s(cvtsw(static_cast<int32_t>(value32)), fbits(0x3F008088u));
        const int32_t ref = cvtws(ctx->f[0]);
        std::memcpy(&ctx->f[1], &ref, 4);
        put(test, sext(static_cast<uint32_t>(ref) << 4) | (get(test) & 0xFFFFFFFFFFFFF00Full));
        setReg64(ctx, 6, 0xFFFFFFFFFFFFF00Full);
        return send(get(test), 0x47u);
    }
    default:
        return finish(0);
    }
}
} // namespace fn_00230338

// ===== 0x230E78 RenderStateGet230E78 (was 00230e78_RenderStateGet230E78.cpp) =====
// 0x230E78 RenderStateGet230E78(state, out) (RenderWare's PS2 render state get, the partner of 0x230338): writes the
// state's value to *out from the same GS register copies (states 1-30 by the jump table at 0x6AA900; 13, 17-19 and
// 21-28 return 0). 1 the current raster (0x6B4138, -1 = none -> 0), 2 texture address (1 when CLAMP's U and V bits
// are both clear, else 0, as the game compares them), 3 / 4 U / V (3 clamp, 1 wrap), 5 (1 while flag 0x100 is
// clear), 6 Z test, 7 shade mode (2 Gouraud, 1 flat), 8 (bit 0 of 0x6B34C4 inverted), 9 texture filter (1-6, others
// return 0), 10 / 11 blend destination / source (1, 2, 5-8; 0 returned when ALPHA_1 no longer matches the table),
// 12 0x6B413C, 14 flag 0x20, 15 fog colour (R and B swapped back, alpha 0xFF), 16 which of the fade packets is
// current (1-3, else 0), 20 0x6B4140, 29 alpha test function (8 = off), 30 alpha reference (AREF / 0.502, through the
// soft-float 0x1F6B40). Returns 1.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstdlib>
#include <cstring>
namespace fn_00230e78 {
PS2X_DECOMP(0x230E78, RenderStateGet230E78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        std::memcpy(&ctx->r[16], &rdram[frame.at(0x10)], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        ret(ctx, v0);
    };
    const uint32_t gp = reg(ctx, 28);
    auto get = [&](uint32_t a) { return ld<uint64_t>(rdram, a); };
    const uint64_t flags = get(gp - 0x7B60u);
    const uint32_t state = reg(ctx, 4), out = reg(ctx, 5);
    auto answer = [&](uint32_t v) { g.st32(out, v); finish(1); };
    // which blend table entry ALPHA_1 still matches, for the index the game holds (dst for 10, src for 11)
    auto blend = [&](bool source)
    {
        static const uint32_t kValue[6] = {1, 2, 5, 6, 7, 8};
        const uint64_t a = get(gp - 0x7B70u);
        if (static_cast<int64_t>(a) < 0)
            return finish(0);
        const int32_t src = static_cast<int32_t>(g.ld32(gp - 0x7B54u)), dst = static_cast<int32_t>(g.ld32(gp - 0x7B58u));
        const uint64_t entry = sext(g.ld32(static_cast<uint32_t>(dst) * 4u + static_cast<uint32_t>(src) * 0x18u + 0x5C0CE8u));
        if (a != (dst == 1 && src == 1 ? (entry | 0x8000000000ull) : entry))
            return finish(0);
        const uint64_t index = sext(static_cast<uint32_t>(source ? src : dst));
        if (index >= 6u)
            return finish(0);
        answer(kValue[index]);
    };

    switch (state)
    {
    case 1:
    {
        const uint32_t raster = g.ld32(0x6B4138u);
        return answer(raster == 0xFFFFFFFFu ? 0u : raster);
    }
    case 2:
    {
        const uint64_t c = get(gp - 0x7B80u);
        if ((c & 3u) != (c & 0xCu))
            return answer(0);
        return answer((c & 3u) != 0 ? 3u : 1u);
    }
    case 3:
        return answer((get(gp - 0x7B80u) & 3u) != 0 ? 3u : 1u);
    case 4:
        return answer((get(gp - 0x7B80u) & 0xCu) != 0 ? 3u : 1u);
    case 5:
        return answer((flags & 0x100u) == 0 ? 1u : 0u);
    case 6:
        return answer(((get(gp - 0x7BA0u) & 0x60000u) ^ 0x40000u) == 0 ? 1u : 0u);
    case 7:
        return answer((flags & 8u) ? 2u : 1u);
    case 8:
        return answer((g.ld32(0x6B34C4u) ^ 1u) & 1u);
    case 9:
        switch (get(gp - 0x7B78u) & 0x1E0u)
        {
        case 0: return answer(1);
        case 0x60: return answer(2);
        case 0x80: return answer(3);
        case 0x120: return answer(4);
        case 0xC0: return answer(5);
        case 0x160: return answer(6);
        default: return finish(0);
        }
    case 10:
        return blend(false);
    case 11:
        return blend(true);
    case 12:
        return answer(g.ld32(0x6B413Cu));
    case 14:
        return answer(static_cast<uint32_t>((flags >> 5) & 1u));
    case 15:
    {
        const uint64_t c = get(gp - 0x7B88u);
        return answer(static_cast<uint32_t>(((c & 0xFFu) << 16) | (c & 0xFF00u) | ((c >> 16) & 0xFFu) | 0xFF000000u));
    }
    case 16:
    {
        const uint32_t packet = g.ld32(0x6B4168u);
        return answer(packet == 0x703CD0u ? 1u : packet == 0x703DB0u ? 2u : packet == 0x703E90u ? 3u : 0u);
    }
    case 20:
        return answer(g.ld32(0x6B4140u));
    case 29:
    {
        const uint64_t t = get(gp - 0x7BA0u);
        if ((t & 1u) == 0)
            return answer(8); // alpha test off: always
        const uint32_t k = static_cast<uint32_t>(t & 0x300Eu);
        static const uint32_t kFunction[7] = {1, 8, 2, 4, 3, 7, 5};
        return answer(k < 0xEu ? kFunction[k >> 1] : 0u);
    }
    case 30:
    {
        setReg64(ctx, 4, (get(gp - 0x7BA0u) & 0xFF0u) >> 4);
        // port 5537 (12-03, the search's culprit for the freeze and the 2 GB leak after OK): the game calls the
        // soft-float 0x1F6B40 (int64 -> float) here. AREF is 0-255, so its answer is exactly (float)AREF; the
        // hand-written call into it stopped before each of its 6 helper calls (port 5504) and let other threads
        // and the vblank interrupt run in the middle of the shadow drawing (DrawShadow 0x166278 asks for state 30
        // each shadow, each frame), where the recompiled game never gives way. Now worked out here, same value,
        // no stops. PS2X_5537_OFF=1: the call as before.
        static const bool s_off5537 = []
        {
            const char *e = std::getenv("PS2X_5537_OFF");
            return e && e[0] == '1';
        }();
        if (s_off5537)
            call(rdram, ctx, runtime, 0x1F6B40u);
        else
            ctx->f[0] = static_cast<float>(static_cast<int64_t>(reg64(ctx, 4)));
        ctx->f[1] = fbits(0x3FFF0007u);
        ctx->f[0] = mul_s(ctx->f[0], ctx->f[1]);
        const int32_t ref = cvtws(ctx->f[0]);
        std::memcpy(&ctx->f[1], &ref, 4);
        g.st32(out, static_cast<uint32_t>(ref));
        return finish(1);
    }
    default:
        return finish(0);
    }
}
} // namespace fn_00230e78

// ===== 0x2312A8 SetRenderState2312A8 (was 002312a8_SetRenderState2312A8.cpp) =====
// 0x2312A8 SetRenderState2312A8(state, value): GS render states. 1 (blend; only when the flag at 0x6B3F20 is set),
// 2 (fog colour) and 3 (alpha test reference) wait for packet room (0x22EF58(0x80000000, 2)), put an A+D GIFtag
// (one register, EOP) at the packet pointer and then the register: ALPHA_1 (0x44) as off (0 -> the "add"
// equation, as the game picks 0x6071243571603524), 0x55555555 (0x1212303012123030) or anything else (the add one);
// FOGCOL (0x42) from value's bytes 0 and 3 (also kept at gp-0x7B70); TEST_1 (0x47) with value's low 16 bits
// merged into the copy at gp-0x7BA0. 4 copies the float at [value] to gp-0x6EEC and clears 0x6B4180; 5 keeps
// [value] at gp-0x7B50 when it is 1 ... 7. Returns 1, or 0 for an unknown state, a full packet or a bad 5.
// As in the game, state 1 reads the packet pointer at 0x6B412C but moves the one at gp-0x6F44; it sets 0x6B3F24 to 1
// for values other than 0 and 0x55555555, and keeps value at gp-0x714C for 0 and 0x55555555.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002312a8 {
namespace
{
void putQword(uint8_t *rdram, uint32_t addr, uint64_t lo, uint64_t hi)
{
    using namespace ps2x_decomp;
    st<uint64_t>(rdram, addr & ~15u, lo);
    st<uint64_t>(rdram, (addr & ~15u) + 8u, hi);
}
}

PS2X_DECOMP(0x2312A8, SetRenderState2312A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t state = arg(ctx, 0), value = arg(ctx, 1);
    const uint64_t value64 = reg64(ctx, 5); // state 1 tests the whole register
    const uint32_t gp = reg(ctx, 28);
    const uint64_t adTag = 0x1000000000008001ull; // NLOOP 1, EOP, NREG 1 (A+D)

    auto waitRoom = [&]() { return call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, 2u}) != 0; };
    switch (state)
    {
    case 1:
    {
        if (g.ld32(0x6B3F20u) == 0 || !waitRoom())
            return ret(ctx, 0);
        uint32_t p = g.ld32(0x6B412Cu);
        putQword(rdram, p, adTag, 0xEu);
        p += 0x10u;
        g.st32(gp - 0x6F44u, p);
        uint64_t alpha;
        if (value64 == 0)
        {
            alpha = 0;
            g.st32(gp - 0x714Cu, 0);
        }
        else if (value64 == 0x55555555u)
        {
            alpha = 0x1212303012123030ull;
            g.st32(gp - 0x714Cu, value);
        }
        else
        {
            alpha = 0x6071243571603524ull;
            g.st32(0x6B3F24u, 1);
        }
        p = g.ld32(gp - 0x6F44u);
        putQword(rdram, p, alpha, 0x44u);
        g.st32(gp - 0x6F44u, p + 0x10u);
        return ret(ctx, 1);
    }
    case 2:
    {
        if (!waitRoom())
            return ret(ctx, 0);
        uint32_t p = g.ld32(0x6B412Cu);
        putQword(rdram, p, adTag, 0xEu);
        p += 0x10u;
        g.st32(0x6B412Cu, p);
        const uint64_t colour = (value & 0xFFu) | (static_cast<uint64_t>(value & 0xFF000000u) << 8);
        g.st64(gp - 0x7B70u, colour);
        putQword(rdram, p, colour, 0x42u);
        g.st32(gp - 0x6F44u, p + 0x10u);
        return ret(ctx, 1);
    }
    case 3:
    {
        if (!waitRoom())
            return ret(ctx, 0);
        uint32_t p = g.ld32(0x6B412Cu);
        putQword(rdram, p, adTag, 0xEu);
        p += 0x10u;
        g.st32(0x6B412Cu, p);
        const uint64_t test = (g.ld64(gp - 0x7BA0u) & 0xFFFFFFFFFFFF0000ull) | (value & 0xFFFFu);
        g.st64(gp - 0x7BA0u, test);
        putQword(rdram, p, test, 0x47u);
        g.st32(gp - 0x6F44u, p + 0x10u);
        return ret(ctx, 1);
    }
    case 4:
        g.st32(0x6B4180u, 0);
        ctx->f[0] = g.ldf(value);
        g.stf(gp - 0x6EECu, ctx->f[0]);
        return ret(ctx, 1);
    case 5:
    {
        const uint32_t v = g.ld32(value);
        if (v - 1u >= 7u)
            return ret(ctx, 0);
        g.st32(gp - 0x7B50u, v);
        return ret(ctx, 1);
    }
    default:
        return ret(ctx, 0);
    }
}
} // namespace fn_002312a8

// ===== 0x2314C0 GetEngineInfo2314C0 (was 002314c0_GetEngineInfo2314C0.cpp) =====
// 0x2314C0 GetEngineInfo2314C0(what, out): a switch over what 1-5 (jump table at 0x6AAA20) that stores one value at
// out and returns 1: 1 = the word at gp-0x714C, only when the mode record's (*(gp-0x7BD8)) depth (+8) isn't 32 and the
// word at gp-0x7150 is set (else returns 0); 2 = the low byte of the doubleword at gp-0x7B70 with bits 32-39 of it
// moved to bits 24-31; 3 = the word at gp-0x7BA0; 4 = 0 when the word at 0x6B4180 is set, else the float at
// gp-0x6EEC (also left in f0); 5 = the word at gp-0x7B50. Anything else returns 0.
#include "ps2x_decomp.h"
namespace fn_002314c0 {
PS2X_DECOMP(0x2314C0, GetEngineInfo2314C0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28), out = arg(ctx, 1);
    switch (arg(ctx, 0))
    {
    case 1:
        if (g.ld32(g.ld32(gp - 0x7BD8u) + 8u) == 0x20u || g.ld32(gp - 0x7150u) == 0)
            return ret(ctx, 0);
        g.st32(out, g.ld32(gp - 0x714Cu));
        return ret(ctx, 1);
    case 2:
    {
        const uint64_t word = g.ld64(gp - 0x7B70u);
        const uint64_t high = static_cast<uint64_t>(static_cast<int64_t>(word) >> 8) & 0xFF000000ull;
        g.st32(out, static_cast<uint32_t>((word & 0xFFu) | high));
        return ret(ctx, 1);
    }
    case 3:
        g.st32(out, g.ld32(gp - 0x7BA0u));
        return ret(ctx, 1);
    case 4:
        ctx->f[0] = g.ldf(gp - 0x6EECu);
        if (g.ld32(0x6B4180u) != 0)
            g.st32(out, 0);
        else
            g.stf(out, ctx->f[0]);
        return ret(ctx, 1);
    case 5:
        g.st32(out, g.ld32(gp - 0x7B50u));
        return ret(ctx, 1);
    default:
        return ret(ctx, 0);
    }
}
} // namespace fn_002314c0

// ===== 0x231570 SetColorRange (was 00231570_SetColorRange.cpp) =====
// 0x231570 SetColorRange(wide): unless the word at 0x6B3F20 is set (then returns 0): the word at gp-0x7B34 = 0x20
// and the float at 0x730FE0 = 16777215 (0x4B7FFFFF) when wide, else 0x10 and 65535 (0x477FFF00). Returns 1; f0 =
// the float.
#include "upper_fpu.h"
namespace fn_00231570 {
PS2X_DECOMP(0x231570, SetColorRange, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x6B3F20u) != 0)
        return ret(ctx, 0);
    const bool wide = reg64(ctx, 4) != 0;
    const float f = wide ? fbits(0x4B7FFFFFu) : fbits(0x477FFF00u);
    ctx->f[0] = f;
    g.st32(reg(ctx, 28) - 0x7B34u, wide ? 0x20 : 0x10);
    g.stf(0x730FE0u, f);
    ret(ctx, 1);
}
} // namespace fn_00231570

// ===== 0x2315C8 SetGlobal6B3560_Ret1 (was 002315c8_SetGlobal6B3560_Ret1.cpp) =====
// 0x2315C8 SetGlobal6B3560_Ret1(value): the word at 0x6B3560 = value; returns 1.
#include "ps2x_decomp.h"
namespace fn_002315c8 {
PS2X_DECOMP(0x2315C8, SetGlobal6B3560_Ret1, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x6B3560u, value);
    ret(ctx, 1);
}
} // namespace fn_002315c8

// ===== 0x2315D8 SetWord6B3564 (was 002315d8_SetWord6B3564.cpp) =====
// 0x2315D8 SetWord6B3564(value): stores value at 0x6B3564. Returns 1.
#include "ps2x_decomp.h"
namespace fn_002315d8 {
PS2X_DECOMP(0x2315D8, SetWord6B3564, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x6B3564u, reg(ctx, 4));
    return ret(ctx, 1);
}
} // namespace fn_002315d8

// ===== 0x231600 SetRasterLodBias (was 00231600_SetRasterLodBias.cpp) =====
// 0x231600 SetRasterLodBias(ref, bias): for the raster *ref, stores bias * 16 (cvt.w.s, clamped to -0x800..0x7FF)
// as a 12-bit field in the low bits of halfword +0x14 of its plugin data (offset at 0x6B416C), keeping the top 4
// bits. Returns ref, or 0 when ref or *ref is NULL.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include <cstring>
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00231600 {
PS2X_DECOMP(0x231600, SetRasterLodBias, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ref = arg(ctx, 0);
    if (ref == 0 || g.ld32(ref) == 0)
        return ret(ctx, 0);
    const uint32_t raster = g.ld32(ref);
    const float scaled = mul_s(ctx->f[12], fbits(0x41800000u)); // 16.0
    ctx->f[0] = scaled;
    int32_t n = cvtws(scaled);
    std::memcpy(&ctx->f[1], &n, 4);
    if (n < -0x800)
        n = -0x800;
    else if (n >= 0x800)
        n = 0x7FF;
    const uint32_t field = static_cast<uint32_t>(n) & 0xFFF;
    const uint32_t ext = raster + g.ld32(0x6B416Cu);
    g.st16(ext + 0x14, static_cast<uint16_t>(g.ld16(ext + 0x14) & 0xF000));
    const uint32_t ext2 = g.ld32(ref) + g.ld32(0x6B416Cu);
    const uint32_t value = g.ld16(ext2 + 0x14) | field;
    g.st16(ext2 + 0x14, static_cast<uint16_t>(value));
    setReg(ctx, 3, value);
    setReg64(ctx, 2, reg64(ctx, 4));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00231600

// ===== 0x231690 ReadRasterShort14 (was 00231690_ReadRasterShort14.cpp) =====
// 0x231690 ReadRasterShort14(stream, length, raster): plugin read callback. Only for length 4 and a non-NULL
// pointer whose raster (*raster) is set: reads one word from the stream (0x249EF8 read(stream, buffer, 4)) and stores
// its low halfword at +0x14 of the raster's plugin data (offset at 0x6B416C). Returns stream, or NULL.
#include "ps2x_decomp.h"
namespace fn_00231690 {
PS2X_DECOMP(0x231690, ReadRasterShort14, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t ref = arg(ctx, 2);
    if (reg64(ctx, 5) != 4 || ref == 0 || g.ld32(ref) == 0)
        return ret(ctx, 0);
    const uint32_t buffer = stackFrame.at(0);
    call(rdram, ctx, runtime, 0x249EF8u, {static_cast<uint32_t>(stream), buffer, 4});
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    const uint32_t value = g.ld16(buffer);
    const uint32_t ext = g.ld32(ref) + g.ld32(0x6B416Cu);
    g.st16(ext + 0x14, static_cast<uint16_t>(value));
    setReg(ctx, 4, g.ld32(0x6B416Cu));
    setReg(ctx, 5, value);
    setReg(ctx, 3, ext);
    setReg64(ctx, 2, stream);
    ctx->pc = reg(ctx, 31);
}

// port 5547: the game's own entry for this callback is 0x231698 (the pointer RegisterPlugins2385A0 hands over; the two
// instructions at 0x231690 only belong to the function list's split, "move v0, 0; nop", and run on into it). The
// census (5546b) found the game going in at 0x231698, which had no hand-written function: recompiled code ran.
PS2X_DECOMP(0x231698, ReadRasterShort14_231698, ps2x_decomp::Calls)
{
    ps2xDecomp_ReadRasterShort14(rdram, ctx, runtime);
}
} // namespace fn_00231690

// ===== 0x231710 WriteShort14OfPlugin (was 00231710_WriteShort14OfPlugin.cpp) =====
// 0x231710 WriteShort14OfPlugin(stream, unused, holder): 0 when holder or *holder is NULL; else writes the short at
// +0x14 of *holder's plugin data (offset at gp - 0x6F04), as a 4-byte word on the stack, with 0x249E08(stream, &word,
// 4); returns stream when that worked, else NULL.
#include "ps2x_decomp.h"
namespace fn_00231710 {
PS2X_DECOMP(0x231710, WriteShort14OfPlugin, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), holder = arg(ctx, 2);
    if (reg64(ctx, 6) == 0)
        return ret(ctx, 0);
    const uint32_t obj = g.ld32(holder);
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x6F04u);
    setReg(ctx, 2, obj);
    setReg(ctx, 3, offset);
    if (obj == 0)
        return ret(ctx, 0);
    const uint32_t value = g.ld16(obj + offset + 0x14u);
    g.st32(stackFrame.at(0), value);
    setReg(ctx, 3, obj + offset);
    call(rdram, ctx, runtime, 0x249E08u, {stream, stackFrame.at(0), 4});
    return ret(ctx, reg64(ctx, 2) != 0 ? stream : 0u);
}
} // namespace fn_00231710

// ===== 0x231768 NonEmptyFlag231768 (was 00231768_NonEmptyFlag231768.cpp) =====
// 0x231768 NonEmptyFlag231768(p): 4 if p is not NULL and the word at p is not 0, else 0.
#include "ps2x_decomp.h"
namespace fn_00231768 {
PS2X_DECOMP(0x231768, NonEmptyFlag231768, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    if (p == 0)
        return ret(ctx, 0);
    return ret(ctx, g.ld32(p) != 0 ? 4u : 0u);
}
} // namespace fn_00231768

// ===== 0x231788 CameraBeginUpdate231788 (was 00231788_CameraBeginUpdate231788.cpp) =====
// 0x231788 CameraBeginUpdate231788(unused, camera): starts drawing to a camera (its raster at +0x60, its PS2
// plugin data at camera + the offset at 0x6B4170).
// - A raster wider or taller than the screen size (the two words the word at gp - 0x7BD8 points at) is an error:
//   RwError {1, 0x24A120(0x80000010)} through 0x24A068, and the result is 0.
// - Otherwise, after 0x22E840 SyncPacketState (and the word at gp - 0x7BB8 set to 1 when it was 0), the frame-buffer
//   word (gp - 0x7BA8) is picked as 0x2324A0 ClearCameraRaster does (a type 5 sub-raster whose record byte +0x17 is 0
//   returns 0 here), 0x2474E8 runs once when the word at gp - 0x7B2C is set (then cleared), and a 10-qword packet
//   (0x22EF58 BeginPacket(0x80000000, 10)) gets the GIF tag {0x1000000000008009, 0xE} and XYOFFSET_1 / _2 (0x18,
//   0x19): for a type 5 raster, (0x800 - parent width / 2) << 4 and (0x800 - parent height / 2) << 36 (the parent
//   is the raster's word +0), otherwise the words at gp - 0x7B48 << 4 and gp - 0x7B40 << 36, with bit 35 from the
//   field flags (*(0x6B4132) ^ (*(0x6B415D) & 1) ^ *(0x6B415C), interrupts off, when *(0x6B4131) is set); the
//   word is saved at gp - 0x7B98. SCISSOR_1 / _2 (0x40, 0x41) from the raster's x / y (s16 +0x1C / +0x1E) and size,
//   saved at gp - 0x7B90; TEST_1 / _2 (0x47, 0x48) the word at gp - 0x7BA0; DTHE (0x45) on for depth 16 or 4;
//   FRAME_1 / _2 (0x4C, 0x4D) the frame-buffer word.
// - 0x244960(camera) then builds the camera's matrices, and the frustum is worked out in the plugin data: the
//   near and far corner quads (camera +0x124 and +0x154, four points each, made 2047.94 / half size bigger: by
//   kx = ((2047.94 - w/2) / (w/2) - 1) / 2 across, ky the same down) into plugin +0x00 / +0x30, camera +0x94 /
//   +0xA8 (20 bytes each) copied to plugin +0x60 / +0x74, and four side planes (plugin +0x88, +0x9C, +0xB0, +0xC4:
//   normal by 0x24E998 Normalize, distance, and three bytes "component >= 0" for each).
// - The camera's 64 bytes at +0x20 are copied to 0x735580, the word at 0x6B4174 counts up, and the result is 1.
// PS2RECOMP-QUIRK: the float maths uses the recompiler's FPU macros (round to nearest, not the EE's chop).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00231788 {
PS2X_DECOMP(0x231788, CameraBeginUpdate231788, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t screen = g.ld32(gp - 0x7BD8u);
    Frame frame(ctx, 0xC0);
    for (int i = 0; i < 4; ++i) // s0 at 0xB0 ... s3 at 0x80
        std::memcpy(&rdram[frame.at(0xB0u - 0x10u * i)], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0x70), reg64(ctx, 31));
    constexpr uint32_t kPacket = 0x6B412Cu;
    const uint32_t camera = reg(ctx, 5);
    setReg64(ctx, 18, reg64(ctx, 5));
    setReg64(ctx, 19, reg64(ctx, 5));
    const uint32_t plugin = camera + g.ld32(0x6B4170u);
    setReg(ctx, 17, plugin);
    auto raster = [&] { return g.ld32(camera + 0x60u); };
    auto finish = [&](uint32_t result) {
        for (int i = 0; i < 4; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(0xB0u - 0x10u * i)], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x70)));
        setReg(ctx, 2, result);
        ctx->pc = reg(ctx, 31);
    };
    auto put = [&](uint32_t p, uint64_t data, uint64_t reg) { // one GIF A+D qword; the game builds it in a0
        WRITE128(p & ~0xFu, _mm_set_epi64x(static_cast<int64_t>(reg), static_cast<int64_t>(data)));
        const uint64_t q[2] = {data, reg};
        std::memcpy(&ctx->r[4], q, 16);
    };

    // the raster must fit the screen
    const uint32_t r0 = raster();
    const int32_t width = static_cast<int32_t>(g.ld32(r0 + 0xCu));
    setReg(ctx, 5, r0);
    setReg(ctx, 6, screen);
    setReg(ctx, 4, width);
    bool tooBig = static_cast<int32_t>(g.ld32(screen)) < width;
    setReg(ctx, 3, tooBig ? 1u : 0u);
    if (!tooBig)
    {
        const int32_t height = static_cast<int32_t>(g.ld32(r0 + 0x10u));
        setReg(ctx, 3, height);
        tooBig = static_cast<int32_t>(g.ld32(screen + 4u)) < height;
        setReg(ctx, 2, tooBig ? 1u : 0u);
    }
    if (tooBig)
    {
        setReg(ctx, 2, 1);
        st<uint32_t>(rdram, frame.at(0x60), 1);
        call(rdram, ctx, runtime, 0x24A120u, {0x80000010u});
        st<uint32_t>(rdram, frame.at(0x64), reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {frame.at(0x60)});
        return finish(0);
    }

    call(rdram, ctx, runtime, 0x22E840u, {});
    if (g.ld32(gp - 0x7BB8u) == 0)
        g.st32(gp - 0x7BB8u, 1);
    // the frame-buffer word, as ClearCameraRaster2324A0 picks it
    uint32_t r = raster();
    setReg(ctx, 4, r);
    setReg(ctx, 3, 5);
    const uint32_t pick = g.ld32(gp - 0x7B4Cu);
    setReg(ctx, 2, pick);
    bool fromSaved = true;
    const bool sub = (g.ld8(r + 0x20u) & 7u) == 5u;
    if (sub)
    {
        const uint32_t offset = g.ld32(0x6B416Cu);
        const uint32_t record = g.ld32(r) + offset;
        setReg(ctx, 2, record);
        setReg(ctx, 3, offset);
        const uint8_t ready = g.ld8(record + 0x17u);
        setReg(ctx, 4, ready);
        if (ready == 0)
            return finish(0);
        const uint32_t tex0 = g.ld32(record + 8u);
        const uint64_t frameWord = ((tex0 >> 5) & 0x1FFu) | ((tex0 << 2) & 0x3F0000u) | ((tex0 << 4) & 0x3F000000u);
        g.st64(gp - 0x7BA8u, frameWord);
        setReg(ctx, 4, (tex0 << 2) & 0x3F0000u);
        setReg(ctx, 5, 0x3F0000);
        setReg(ctx, 6, 0x3F000000);
        setReg(ctx, 3, raster());
        fromSaved = (g.ld8(raster() + 0x23u) & 0x60u) != 0;
        setReg(ctx, 2, pick);
    }
    if (fromSaved)
    {
        setReg(ctx, 2, 0x730000);
        const uint64_t v = g.ld64((pick & 1u) ? 0x735120u : 0x735290u);
        setReg64(ctx, 3, v);
        g.st64(gp - 0x7BA8u, v);
    }
    const uint32_t refresh = g.ld32(gp - 0x7B2Cu);
    setReg(ctx, 2, refresh);
    if (refresh != 0)
    {
        call(rdram, ctx, runtime, 0x2474E8u, {});
        g.st32(gp - 0x7B2Cu, 0);
    }
    call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, 0xAu});

    uint32_t p = g.ld32(kPacket);
    setReg64(ctx, 5, 0x1000000000008009ull);
    setReg(ctx, 10, 0xE);
    put(p, 0x1000000000008009ull, 0xE); // GIF tag: NLOOP 9, EOP, one A+D register
    g.st32(kPacket, p + 0x10u);
    setReg(ctx, 2, p + 0x10u);

    // XYOFFSET: the drawing offset
    r = raster();
    setReg(ctx, 5, r);
    setReg(ctx, 3, 5);
    uint64_t offset;
    if ((g.ld8(r + 0x20u) & 7u) == 5u)
    {
        const uint32_t parent = g.ld32(r);
        const int64_t w = static_cast<int32_t>(g.ld32(parent + 0xCu)), h = static_cast<int32_t>(g.ld32(parent + 0x10u));
        const uint64_t y = static_cast<uint64_t>(0x800 - (h >> 1)) << 36;
        offset = (static_cast<uint64_t>(0x800 - (w >> 1)) << 4) | y;
        setReg64(ctx, 5, parent);
        setReg64(ctx, 4, static_cast<uint64_t>(w));
        setReg64(ctx, 2, y);
        setReg64(ctx, 3, offset);
    }
    else
    {
        const uint64_t x = g.ld64(gp - 0x7B48u) << 4, y = g.ld64(gp - 0x7B40u) << 36;
        offset = x | y;
        const uint8_t field = g.ld8(0x6B4131u);
        setReg64(ctx, 2, x);
        setReg64(ctx, 3, y);
        setReg(ctx, 4, field);
        if (field != 0)
        {
            ctx->cop0_status &= ~0x10000u; // di, then wait for Status.EIE to read back clear
            while ((ctx->cop0_status & 0x10000u) != 0)
                ctx->cop0_status &= ~0x10000u;
            const uint32_t odd = g.ld8(0x6B415Du) & 1u;
            const uint32_t flip = g.ld8(0x6B415Cu);
            const uint64_t bit = static_cast<uint64_t>(g.ld8(0x6B4132u) ^ odd ^ flip) << 35;
            ctx->cop0_status |= 0x10000u; // ei
            offset |= bit;
            setReg(ctx, 3, odd);
            setReg(ctx, 4, flip);
            setReg64(ctx, 2, bit);
        }
    }
    if ((g.ld8(r + 0x20u) & 7u) != 5u)
        setReg64(ctx, 5, offset);
    g.st64(gp - 0x7B98u, offset);
    p = g.ld32(kPacket);
    put(p, g.ld64(gp - 0x7B98u), 0x18); // XYOFFSET_1
    g.st32(kPacket, p + 0x10u);
    put(p + 0x10u, g.ld64(gp - 0x7B98u), 0x19); // XYOFFSET_2
    g.st32(kPacket, p + 0x20u);

    // SCISSOR: the raster's rectangle
    r = raster();
    const uint16_t x0 = g.ld16(r + 0x1Cu), y0 = g.ld16(r + 0x1Eu);
    const int32_t sx = static_cast<int16_t>(x0), sy = static_cast<int16_t>(y0);
    const uint64_t right = sext(static_cast<uint32_t>(g.ld32(r + 0xCu) + sx - 1u) << 16);
    const uint64_t bottom = (sext(g.ld32(r + 0x10u) + static_cast<uint32_t>(sy)) - 1u) << 48;
    const uint64_t top = static_cast<uint64_t>(y0 & 0x7FFu) << 32;
    const uint64_t scissor = right | (x0 & 0x7FFu) | top | bottom;
    g.st64(gp - 0x7B90u, scissor);
    put(p + 0x20u, scissor, 0x40); // SCISSOR_1
    g.st32(kPacket, p + 0x30u);
    put(p + 0x30u, g.ld64(gp - 0x7B90u), 0x41); // SCISSOR_2
    g.st32(kPacket, p + 0x40u);
    put(p + 0x40u, g.ld64(gp - 0x7BA0u), 0x47); // TEST_1
    g.st32(kPacket, p + 0x50u);
    put(p + 0x50u, g.ld64(gp - 0x7BA0u), 0x48); // TEST_2
    g.st32(kPacket, p + 0x60u);
    setReg(ctx, 8, r);
    setReg64(ctx, 9, top);
    setReg64(ctx, 6, scissor);
    setReg64(ctx, 7, bottom);

    const uint32_t depth = g.ld32(raster() + 0x14u);
    setReg(ctx, 2, depth == 16u ? 0x10u : 4u);
    p = g.ld32(kPacket);
    put(p, (depth == 16u || depth == 4u) ? 1u : 0u, 0x45); // DTHE
    g.st32(kPacket, p + 0x10u);
    const uint64_t frameWord = g.ld64(gp - 0x7BA8u);
    put(p + 0x10u, frameWord, 0x4C); // FRAME_1
    g.st32(kPacket, p + 0x20u);
    put(p + 0x20u, frameWord, 0x4D); // FRAME_2
    g.st32(kPacket, p + 0x30u);
    setReg64(ctx, 5, frameWord);
    setReg(ctx, 10, 0x4D);
    setReg(ctx, 2, p + 0x20u);
    setReg(ctx, 3, p + 0x30u);
    setReg64(ctx, 4, sext(camera));
    call(rdram, ctx, runtime, 0x244960u, {});

    // the frustum
    const uint32_t planes = plugin + 0x60u;
    setReg(ctx, 16, planes);
    r = raster();
    const int32_t halfW = static_cast<int32_t>(g.ld32(r + 0xCu)) >> 1, halfH = static_cast<int32_t>(g.ld32(r + 0x10u)) >> 1;
    const float edge = fbits(0x44FFFDFFu), one = fbits(0x3F800000u), half = fbits(0x3F000000u);
    const float fw = cvtsw(halfW), fh = cvtsw(halfH);
    const float kx = mul_s(sub_s(div_s(sub_s(edge, fw), fw), one), half);
    const float ky = mul_s(sub_s(div_s(sub_s(edge, fh), fh), one), half);
    auto lf = [&](uint32_t a) { return std::bit_cast<float>(g.ld32(a)); };
    auto sf = [&](uint32_t a, float v) { g.st32(a, std::bit_cast<uint32_t>(v)); };
    // four corners A, B, C, D at camera + base: out A + (u + v), B + (u - v), C - (u + v), D - (u - v),
    // u = (B - C) * ky, v = (D - C) * kx
    float u[3], v[3], pl[3], mi[3];
    auto corners = [&](uint32_t base, uint32_t out, bool keep) {
        for (int i = 0; i < 3; ++i)
        {
            u[i] = mul_s(sub_s(lf(camera + base + 0xC + 4 * i), lf(camera + base + 0x18 + 4 * i)), ky);
            v[i] = mul_s(sub_s(lf(camera + base + 0x24 + 4 * i), lf(camera + base + 0x18 + 4 * i)), kx);
            pl[i] = add_s(u[i], v[i]);
            mi[i] = sub_s(u[i], v[i]);
            if (keep) // the second quad's terms go to the stack too
            {
                sf(frame.at(4 * i), u[i]);
                sf(frame.at(0x10 + 4 * i), v[i]);
                sf(frame.at(0x20 + 4 * i), pl[i]);
                sf(frame.at(0x30 + 4 * i), mi[i]);
            }
        }
        for (int i = 0; i < 3; ++i)
            sf(out + 4 * i, add_s(lf(camera + base + 4 * i), pl[i]));
        for (int i = 0; i < 3; ++i)
            sf(out + 0xC + 4 * i, add_s(lf(camera + base + 0xC + 4 * i), mi[i]));
        for (int i = 0; i < 3; ++i)
            sf(out + 0x18 + 4 * i, sub_s(lf(camera + base + 0x18 + 4 * i), pl[i]));
        for (int i = 0; i < 3; ++i)
            sf(out + 0x24 + 4 * i, sub_s(lf(camera + base + 0x24 + 4 * i), mi[i]));
    };
    corners(0x124u, plugin, false);
    corners(0x154u, plugin + 0x30u, true);
    uint8_t copy[20];
    std::memcpy(copy, &rdram[camera + 0x94u], 20);
    std::memcpy(&rdram[plugin + 0x60u], copy, 20);
    std::memcpy(copy, &rdram[camera + 0xA8u], 20);
    std::memcpy(&rdram[planes + 0x14u], copy, 20);

    // the side planes: point k of the corners is at plugin + 0xC * k
    auto pt = [&](int k, int i) { return lf(plugin + 0xCu * k + 4u * i); };
    float e1[3], e2[3];
    auto edge1 = [&](int a, int b) {
        for (int i = 0; i < 3; ++i)
            e1[i] = sub_s(pt(a, i), pt(b, i));
        for (int i = 0; i < 3; ++i)
            sf(frame.at(0x40 + 4 * i), e1[i]);
    };
    auto edge2 = [&](int a, int b) {
        for (int i = 0; i < 3; ++i)
            e2[i] = sub_s(pt(a, i), pt(b, i));
        for (int i = 0; i < 3; ++i)
            sf(frame.at(0x50 + 4 * i), e2[i]);
    };
    float last[3] = {}; // the cross terms the game leaves in f5 / f6 / f7
    auto plane = [&](uint32_t at, int through, const float (&a)[3], const float (&b)[3]) { // normal a x b
        const float n[3] = {sub_s(mul_s(a[1], b[2]), mul_s(a[2], b[1])), sub_s(mul_s(a[2], b[0]), mul_s(a[0], b[2])),
                            sub_s(mul_s(a[0], b[1]), mul_s(a[1], b[0]))};
        last[0] = n[0];
        for (int i = 0; i < 3; ++i)
            sf(at + 4 * i, n[i]);
        setReg(ctx, 5, at);
        call(rdram, ctx, runtime, 0x24E998u, {at, at});
        const float p0 = pt(through, 0), p1 = pt(through, 1), p2 = pt(through, 2);
        const float d = add_s(add_s(mul_s(p0, lf(at)), mul_s(p1, lf(at + 4))), mul_s(p2, lf(at + 8)));
        sf(at + 0xC, d);
        for (int i = 0; i < 3; ++i)
            rdram[at + 0x10 + i] = static_cast<uint8_t>((static_cast<int32_t>(g.ld32(at + 4 * i)) >> 31) + 1);
        ctx->f[0] = lf(at + 8);
        ctx->f[1] = d;
        ctx->f[2] = mul_s(p1, lf(at + 4));
        ctx->f[3] = lf(at + 4);
        ctx->f[4] = mul_s(p2, lf(at + 8));
        setReg(ctx, 4, (static_cast<int32_t>(g.ld32(at)) >> 31) + 1);
        setReg(ctx, 2, (static_cast<int32_t>(g.ld32(at + 4)) >> 31) + 1);
        setReg(ctx, 3, (static_cast<int32_t>(g.ld32(at + 8)) >> 31) + 1);
    };
    edge1(1, 5);
    edge2(6, 5);
    plane(plugin + 0x88u, 1, e1, e2);
    edge2(4, 5);
    plane(plugin + 0x9Cu, 1, e2, e1);
    edge1(3, 7);
    edge2(4, 7);
    plane(plugin + 0xB0u, 3, e1, e2);
    const float cx = last[0];
    edge2(6, 7);
    plane(plugin + 0xC4u, 3, e2, e1);
    setReg(ctx, 5, (static_cast<int32_t>(g.ld32(plugin + 0xC8u)) >> 31) + 1);
    ctx->f[5] = e1[1];
    ctx->f[6] = mul_s(e2[0], e1[2]);
    ctx->f[7] = cx;
    ctx->f[8] = pt(7, 1);
    ctx->f[9] = ky;
    ctx->f[10] = kx;

    // the camera's frame matrix for the renderer, and the begin-update count
    for (int i = 0; i < 4; ++i)
    {
        std::memcpy(&rdram[0x735580u + 0x10u * i], &rdram[camera + 0x20u + 0x10u * i], 16);
        if (i == 2)
            std::memcpy(&ctx->r[4], &rdram[camera + 0x40u], 16);
        else
            std::memcpy(&ctx->r[3], &rdram[camera + 0x20u + 0x10u * i], 16);
    }
    const uint32_t count = g.ld32(0x6B4174u) + 1u;
    g.st32(0x6B4174u, count);
    setReg(ctx, 5, count);
    setReg(ctx, 6, 0x735580u);
    finish(1);
}
} // namespace fn_00231788

// ===== 0x232240 UploadCameraRaster232240 (was 00232240_UploadCameraRaster232240.cpp) =====
// 0x232240 UploadCameraRaster232240(unused, object): when the raster at object +0x60 is of type 5 (byte +0x20 & 7):
// opens a packet (0x22EF58 BeginPacket(0x80000000, 2)) with {0x1000000000008001, 0xE} and TEXFLUSH {0, 0x3F};
// with both bits 0x90 of the raster's byte +0x23 set it builds the mip levels (0x23AAE0). With either bit 0x60 set
// it then sends a local-to-local copy into it from the frame buffer (0x22EF58(0x80000000, 5), {...8004, 0xE}):
//   BITBLTBUF (0x50): source base / width / format from the 64-bit word at gp - 0x7BA8 (bits 0-8 << 5, bits 16-21
//   << 16), destination base / width from the raster's record (raster +0 + the offset at gp - 0x6F04: TEX0 word +8,
//   bits 0-13 and 14-19), destination format 0x1B (bit 0x20) or 0x2C, tag bits 0x13 / 0x14 << 56;
//   TRXPOS (0x51) 0, TRXREG (0x52) width +0xC / height +0x10, TRXDIR (0x53) 2.
// With bit 0x20 the BITBLTBUF goes to the pointer in the word at gp - 0x6F44 (0x6B412C in the game), else to the
// word at 0x6B412C. Always clears the flag at gp - 0x7BB8 if set. Returns 1.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
#include <cstring>
namespace fn_00232240 {
PS2X_DECOMP(0x232240, UploadCameraRaster232240, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x80);
    for (int i = 0; i < 7; ++i) // s0 at 0x70 ... s6 at 0x10
        std::memcpy(&rdram[frame.at(0x10u * (7 - i))], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    constexpr uint32_t kPacket = 0x6B412Cu;
    const uint32_t gp = reg(ctx, 28);
    const uint32_t object = reg(ctx, 5);
    setReg64(ctx, 16, reg64(ctx, 5));
    auto set128 = [&](int n, uint64_t lo, uint64_t hi) {
        const __m128i v = _mm_set_epi64x(static_cast<int64_t>(hi), static_cast<int64_t>(lo));
        std::memcpy(&ctx->r[n], &v, 16);
    };
    // one qword at the packet pointer, kept in a1 as the game builds it there
    auto put = [&](uint32_t at, uint64_t lo, uint64_t hi) {
        set128(5, lo, hi);
        WRITE128(at & ~0xFu, _mm_set_epi64x(static_cast<int64_t>(hi), static_cast<int64_t>(lo)));
    };
    auto raster = [&] { return g.ld32(object + 0x60u); };

    setReg(ctx, 4, 5);
    setReg(ctx, 3, raster());
    if ((g.ld8(raster() + 0x20u) & 7u) == 5u)
    {
        call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, 2u});
        uint32_t p = g.ld32(kPacket);
        setReg64(ctx, 4, 0x1000000000008001ull);
        setReg(ctx, 3, 0xE);
        put(p, 0x1000000000008001ull, 0xE);
        p += 0x10u;
        g.st32(kPacket, p);
        setReg64(ctx, 4, 0);
        setReg(ctx, 3, 0x3F);
        put(p, 0, 0x3F); // TEXFLUSH
        setReg(ctx, 2, p + 0x10u);
        g.st32(kPacket, p + 0x10u);

        setReg(ctx, 4, raster());
        setReg(ctx, 3, 0x90);
        setReg(ctx, 2, g.ld8(raster() + 0x23u) & 0x90u);
        if ((g.ld8(raster() + 0x23u) & 0x90u) == 0x90u)
            call(rdram, ctx, runtime, 0x23AAE0u, {});
        uint32_t r = raster();
        setReg(ctx, 8, r);
        setReg(ctx, 2, g.ld8(r + 0x23u) & 0x60u);
        if ((g.ld8(r + 0x23u) & 0x60u) != 0)
        {
            // the copy's source (the frame buffer) and destination (the raster's record)
            const uint32_t record = g.ld32(r) + g.ld32(gp - 0x6F04u);
            const uint64_t frameBuf = g.ld64(gp - 0x7BA8u);
            const uint32_t tex0 = g.ld32(record + 0x8u);
            const uint64_t srcWidth = (static_cast<int64_t>(frameBuf) >> 16) & 0x3Fu;   // s2
            const uint64_t srcBase = (frameBuf & 0x1FFu) << 5;                          // s3
            const uint64_t dstWidth = (tex0 >> 14) & 0x3Fu;                             // s4
            const uint64_t dstBase = tex0 & 0x3FFFu;                                    // s1
            const uint32_t width = g.ld32(r + 0xCu), height = g.ld32(r + 0x10u);   // s5, s6
            setReg(ctx, 22, height);
            setReg64(ctx, 18, srcWidth);
            setReg64(ctx, 19, srcBase);
            setReg64(ctx, 20, dstWidth);
            setReg64(ctx, 17, dstBase);
            setReg(ctx, 21, width);
            setReg(ctx, 2, tex0 >> 14);
            setReg64(ctx, 3, frameBuf & 0x1FFu);
            setReg(ctx, 6, record);
            setReg(ctx, 7, tex0);
            call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, 5u});
            p = g.ld32(kPacket);
            setReg64(ctx, 4, 0x1000000000008004ull);
            setReg(ctx, 3, 0xE);
            put(p, 0x1000000000008004ull, 0xE);
            g.st32(kPacket, p + 0x10u);

            const bool toFormat1B = (g.ld8(raster() + 0x23u) & 0x20u) != 0;
            const uint64_t dstFormat = toFormat1B ? 0x1B000000u : 0x2C000000u;
            const uint64_t tagBits = toFormat1B ? 0x1300000000000000ull : 0x1400000000000000ull;
            const uint64_t bitbltbuf = srcBase | (srcWidth << 16) | (dstBase << 32) | dstFormat | (dstWidth << 48) | tagBits;
            setReg64(ctx, 4, tagBits);
            setReg64(ctx, 2, bitbltbuf);
            uint32_t q = toFormat1B ? g.ld32(gp - 0x6F44u) : g.ld32(kPacket);
            put(q, bitbltbuf, 0x50);
            q += 0x10u;
            g.st32(kPacket, q);
            put(q, 0, 0x51); // TRXPOS
            g.st32(kPacket, q + 0x10u);
            put(q + 0x10u, sext(width) | (static_cast<uint64_t>(height) << 32), 0x52); // TRXREG (the width word sign-extended)
            g.st32(kPacket, q + 0x20u);
            put(q + 0x20u, 2, 0x53); // TRXDIR
            g.st32(kPacket, q + 0x30u);
            setReg(ctx, 4, 0x53);
            setReg(ctx, 2, 2);
            setReg(ctx, 3, q + 0x30u);
        }
    }
    if (g.ld32(gp - 0x7BB8u) != 0)
        g.st32(gp - 0x7BB8u, 0);
    for (int i = 0; i < 7; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(0x10u * (7 - i))], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg(ctx, 2, 1);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00232240

// ===== 0x2324A0 ClearCameraRaster2324A0 (was 002324a0_ClearCameraRaster2324A0.cpp) =====
// 0x2324A0 ClearCameraRaster2324A0(camera, color, flags): clears the camera's raster (camera +0x60) by drawing
// sprites over it, 32 pixels wide each. After 0x22E840 SyncPacketState:
// - the frame-buffer word (64-bit, gp - 0x7BA8) is set: for a raster of type 5 (byte +0x20 & 7) whose record (raster
//   +0 + the offset at 0x6B416C) has byte +0x17 set, from the record's TEX0 word +8 (base bits 0-13 >> 5 into bits 0-8,
//   width bits 14-19 into 16-21, format bits 20-25 into 24-29), and when the raster's byte +0x23 has a bit of 0x60,
//   or for any other raster type, the word at 0x735120 (bit 0 of the word at gp - 0x7B4C set) or 0x735290 instead.
//   A type 5 raster whose record byte +0x17 is 0 returns 0 here.
// - a packet (0x22EF58 BeginPacket(0x80000000, n | 1), n = 14 + the 16-pixel columns the raster spans) with
//   {0x1000000000008000 | n, 0xE}, then FRAME_1 (0x4C) = that word, its top half 0xFFFFFFFF (all planes masked) unless
//   flags bit 0, ZBUF_1 (0x4E) = the word at gp - 0x7BB0 with bit 32 (the z mask) clear for flags bit 1, set
//   otherwise, DTHE (0x45) = (raster depth +0x14 == 16), TEST_1 (0x47) = the word at gp - 0x7BA0 with the z test
//   always passing, XYOFFSET_1 (0x18) 0, SCISSOR_1 (0x40) 0..0x7FFF, PRIM (0) 6 (sprite), RGBAQ (1) = color's bytes
//   0-2 and its alpha * 0.502 (flags bit 0; else 0), then for x from the raster's x (s16 +0x1C) in 32-pixel steps
//   (x rounded down to 32 after the first) while x < x + width: XYZ2 (5) x << 4, XYZ2 (5) (min(x + 32, width) << 4) |
//   (height << 4) << 16; last FRAME_1 / ZBUF_1 / TEST_1 / XYOFFSET_1 (0x18 and 0x19, both the word at gp - 0x7B98) /
//   SCISSOR_1 back from their saved words (gp - 0x7BA8 / 0x7BB0 / 0x7BA0 / 0x7B98 / 0x7B90). Returns 1.
// The packet pointer is stored to the word at gp - 0x6F44 three times and to 0x6B412C otherwise (the same word in
// the game), and read from 0x6B412C each time, as the game does.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_002324a0 {
PS2X_DECOMP(0x2324A0, ClearCameraRaster2324A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    for (int i = 0; i < 4; ++i) // s0 at 0x40 ... s3 at 0x10
        std::memcpy(&rdram[frame.at(0x10u * (4 - i))], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    constexpr uint32_t kPacket = 0x6B412Cu;
    const uint32_t gp = reg(ctx, 28);
    const uint32_t camera = reg(ctx, 4), color = reg(ctx, 5), flags = reg(ctx, 6);
    setReg64(ctx, 17, reg64(ctx, 4));
    setReg64(ctx, 18, reg64(ctx, 5));
    setReg64(ctx, 19, reg64(ctx, 6));
    auto raster = [&] { return g.ld32(camera + 0x60u); };
    auto finish = [&](uint32_t result) {
        for (int i = 0; i < 4; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(0x10u * (4 - i))], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg(ctx, 2, result);
        ctx->pc = reg(ctx, 31);
    };
    // one GIF A+D qword at p
    auto put = [&](uint32_t p, uint64_t data, uint64_t reg) {
        WRITE128(p & ~0xFu, _mm_set_epi64x(static_cast<int64_t>(reg), static_cast<int64_t>(data)));
    };

    call(rdram, ctx, runtime, 0x22E840u, {});
    const uint32_t r0 = raster();
    setReg(ctx, 4, r0);
    setReg(ctx, 3, 5);
    const uint32_t pick = g.ld32(gp - 0x7B4Cu);
    setReg(ctx, 2, pick);
    bool fromSaved = true;
    if ((g.ld8(r0 + 0x20u) & 7u) == 5u)
    {
        const uint32_t offset = g.ld32(0x6B416Cu);
        const uint32_t record = g.ld32(r0) + offset;
        setReg(ctx, 3, offset);
        const uint8_t ready = g.ld8(record + 0x17u);
        setReg(ctx, 4, ready);
        if (ready == 0)
            return finish(0);
        const uint32_t tex0 = g.ld32(record + 8u);
        const uint64_t frameWord = ((tex0 >> 5) & 0x1FFu) | ((tex0 << 2) & 0x3F0000u) | ((tex0 << 4) & 0x3F000000u);
        g.st64(gp - 0x7BA8u, frameWord);
        setReg(ctx, 5, 0x3F0000);
        setReg(ctx, 6, 0x3F000000);
        setReg(ctx, 3, raster());
        fromSaved = (g.ld8(raster() + 0x23u) & 0x60u) != 0;
        setReg(ctx, 2, pick);
    }
    if (fromSaved)
    {
        const uint32_t from = (pick & 1u) ? 0x735120u : 0x735290u;
        if (!(pick & 1u))
            setReg(ctx, 2, 0x730000);
        const uint64_t v = g.ld64(from);
        g.st64(gp - 0x7BA8u, v);
    }

    // the packet: 14 qwords plus two per 32-pixel sprite
    uint32_t r = raster();
    const int32_t x0 = static_cast<int16_t>(g.ld16(r + 0x1Cu));
    const uint32_t width = g.ld32(r + 0xCu);
    const uint32_t first = static_cast<uint32_t>(static_cast<int16_t>(g.ld16(r + 0x1Cu) & 0xFFE0u));
    const uint32_t n = static_cast<uint32_t>(static_cast<int32_t>(((width + x0 + 0x1Fu) & ~0x1Fu) - first) >> 4) + 0xEu;
    setReg(ctx, 16, n);
    setReg(ctx, 3, r);
    setReg(ctx, 6, 0xFFFFFFE0u);
    call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, n | 1u});
    uint32_t p = g.ld32(kPacket);
    put(p, 0x1000000000000000ull | n | 0x8000u, 0xE);
    g.st32(gp - 0x6F44u, p + 0x10u);
    const uint64_t frameWord = (flags & 1u) ? g.ld32(gp - 0x7BA8u) : g.ld64(gp - 0x7BA8u) | 0xFFFFFFFF00000000ull;
    p = g.ld32(kPacket);
    put(p, frameWord, 0x4C); // FRAME_1
    g.st32(gp - 0x6F44u, p + 0x10u);
    const uint64_t zbuf = (flags & 2u) ? g.ld64(gp - 0x7BB0u) & ~0x100000000ull : g.ld64(gp - 0x7BB0u) | 0x100000000ull;
    p = g.ld32(kPacket);
    put(p, zbuf, 0x4E); // ZBUF_1
    p += 0x10u;
    g.st32(kPacket, p);
    put(p, g.ld32(raster() + 0x14u) == 16u ? 1u : 0u, 0x45); // DTHE
    g.st32(kPacket, p + 0x10u);
    const uint64_t test = (g.ld64(gp - 0x7BA0u) & 0xFFFFFFFFFFFABFFEull) | 0x30000u; // ZTE on, ZTST always
    put(p + 0x10u, test, 0x47); // TEST_1
    g.st32(kPacket, p + 0x20u);
    put(p + 0x20u, 0, 0x18); // XYOFFSET_1
    g.st32(kPacket, p + 0x30u);
    put(p + 0x30u, 0x7FFF00007FFF0000ull, 0x40); // SCISSOR_1
    g.st32(kPacket, p + 0x40u);
    put(p + 0x40u, 6, 0); // PRIM: sprite
    g.st32(gp - 0x6F44u, p + 0x50u);
    setReg(ctx, 5, 0);
    setReg(ctx, 4, 6);
    setReg(ctx, 3, p + 0x50u);
    setReg(ctx, 2, p + 0x40u);
    setReg(ctx, 6, flags & 1u);
    uint64_t rgbaq = 0;
    if (flags & 1u)
    {
        const uint8_t alpha = g.ld8(color + 3u);
        setReg(ctx, 2, g.ld8(color + 2u) << 16);
        setReg(ctx, 3, g.ld8(color + 1u) << 8);
        ctx->f[0] = cvtsw(alpha);
        ctx->f[12] = mul_s(ctx->f[0], fbits(0x3F008312u));
        rgbaq = g.ld8(color) | (g.ld8(color + 1u) << 8) | (g.ld8(color + 2u) << 16);
        setReg64(ctx, 16, rgbaq);
        call(rdram, ctx, runtime, 0x1F69B0u, {});
        rgbaq |= reg64(ctx, 2) << 24;
        setReg64(ctx, 2, reg64(ctx, 2) << 24);
    }
    p = g.ld32(kPacket);
    put(p, rgbaq, 1); // RGBAQ
    g.st32(kPacket, p + 0x10u);
    setReg(ctx, 3, 1);

    // the sprites, 32 pixels at a time
    r = raster();
    uint32_t x = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(r + 0x1Cu))));
    setReg(ctx, 7, x);
    if (static_cast<int32_t>(x) < static_cast<int32_t>(g.ld32(r + 0xCu) + x))
    {
        setReg(ctx, 8, 5);
        setReg(ctx, 9, 0xFFFFFFE0u);
        do
        {
            p = g.ld32(kPacket);
            put(p, sext(x << 4), 5); // XYZ2: the left edge
            p += 0x10u;
            g.st32(kPacket, p);
            r = raster();
            const uint32_t height = g.ld32(r + 0x10u), w = g.ld32(r + 0xCu);
            uint32_t right = x + 0x20u;
            const bool clamp = static_cast<int32_t>(w) < static_cast<int32_t>(right);
            setReg(ctx, 5, clamp ? 1 : 0);
            setReg(ctx, 6, w);
            x = right;
            if (clamp)
                right = w;
            const uint64_t xyz = sext(right << 4) | (sext(height << 4) << 16);
            put(p, xyz, 5); // XYZ2: the right edge and the bottom
            g.st32(kPacket, p + 0x10u);
            setReg(ctx, 4, p + 0x10u);
            x &= 0xFFFFFFE0u;
            setReg(ctx, 7, x);
            r = raster();
            setReg(ctx, 3, static_cast<int16_t>(g.ld16(r + 0x1Cu)));
        } while (static_cast<int32_t>(x) < static_cast<int32_t>(g.ld32(r + 0xCu) + static_cast<int16_t>(g.ld16(r + 0x1Cu))));
    }

    // the drawing environment back
    p = g.ld32(kPacket);
    put(p, g.ld64(gp - 0x7BA8u), 0x4C);
    g.st32(kPacket, p + 0x10u);
    put(p + 0x10u, g.ld64(gp - 0x7BB0u), 0x4E);
    g.st32(kPacket, p + 0x20u);
    put(p + 0x20u, g.ld64(gp - 0x7BA0u), 0x47);
    g.st32(kPacket, p + 0x30u);
    put(p + 0x30u, g.ld64(gp - 0x7B98u), 0x18);
    g.st32(kPacket, p + 0x40u);
    put(p + 0x40u, g.ld64(gp - 0x7B98u), 0x19);
    g.st32(kPacket, p + 0x50u);
    put(p + 0x50u, g.ld64(gp - 0x7B90u), 0x40);
    g.st32(kPacket, p + 0x60u);
    setReg(ctx, 3, p + 0x60u);
    setReg(ctx, 4, 0x40);
    finish(1);
}
} // namespace fn_002324a0

// ===== 0x232918 CameraClearSprites232918 (was 00232918_CameraClearSprites232918.cpp) =====
// 0x232918 CameraClearSprites232918(flags) (clears the current camera raster with GS sprites; flags bit 0 = colour,
// bit 1 = Z, bit 2 = alpha): the raster is RwEngineInstance (0x730FC8) +0x60. After a packet sync
// (0x22E840), FRAME (kept at gp - 0x7BA8) comes from the raster's TEX0 base / width for a camera texture (type 5),
// or from the CSM word (0x735120 when gp - 0x7B4C bit 0 is set, else 0x735290) for a palettised one or any other
// type. The GS is told to wait (0x22EF58(0x80000000, n | 1), n = the packet's quad count), then at *(0x6B412C) go
// an A+D tag, FRAME with the colour mask (all colour channels masked without bit 0, alpha without bit 2), ZBUF
// (gp - 0x7BB0, Z writes masked without bit 1), DTHE (on for a 16-bit raster), TEST_1 (gp - 0x7BA0, Z always,
// alpha test off), XYOFFSET 0, SCISSOR all, PRIM sprite, RGBAQ (the colour, alpha * 0.502 rounded by 0x1F69B0,
// with bit 0; else 0), then XYZ2 pairs for 32-pixel strips across the raster (from +0x1C to +0x1C + width,
// height +0x10), and last FRAME / ZBUF / TEST_1 / XYOFFSET_1 / XYOFFSET_2 (gp - 0x7B98) / SCISSOR (gp - 0x7B90) put
// back. The packet pointer is re-read from 0x6B412C between the parts while gp - 0x6F44 gets the running end of
// the first part, as the game does. Returns the scissor word.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00232918 {
PS2X_DECOMP(0x232918, CameraClearSprites232918, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    static const uint32_t kAt[3] = {0x40, 0x30, 0x20}; // s0-s2
    for (int i = 0; i < 3; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    auto sq = [&](uint32_t a, uint64_t lo, uint64_t hi) { st<uint64_t>(rdram, a & ~15u, lo); st<uint64_t>(rdram, (a & ~15u) + 8u, hi); };
    const uint32_t gp = reg(ctx, 28);
    const uint32_t sp = frame.at(0);
    const uint32_t packetPtr = 0x6B412Cu, frameReg = gp - 0x7BA8u, zbuf = gp - 0x7BB0u, test = gp - 0x7BA0u;
    const uint64_t flags = reg64(ctx, 4);
    const uint32_t engine = g.ld32(0x730FC8u);
    auto raster = [&]() { return g.ld32(engine + 0x60u); };
    for (uint32_t k = 0; k < 4; ++k) // the clear colour (r, g, b, a)
        g.st8(sp + k, 0);
    call(rdram, ctx, runtime, 0x22E840u); // sync the packet state

    uint32_t r = raster();
    auto csm = [&]() { return ld<uint64_t>(rdram, (g.ld32(gp - 0x7B4Cu) & 1u) ? 0x735120u : 0x735290u); };
    if ((g.ld8(r + 0x20u) & 7u) == 5u) // camera texture: from TEX0's base and width
    {
        const uint32_t tex0 = g.ld32(g.ld32(r) + g.ld32(0x6B416Cu) + 8u);
        st<uint64_t>(rdram, frameReg, ((tex0 >> 5) & 0x1FFu) | ((tex0 << 2) & 0x3F0000u) | ((tex0 << 4) & 0x3F000000u));
        if (g.ld8(raster() + 0x23u) & 0x60u)
            st<uint64_t>(rdram, frameReg, csm());
    }
    else
        st<uint64_t>(rdram, frameReg, csm());

    r = raster();
    const int32_t x0 = static_cast<int16_t>(g.ld16(r + 0x1Cu));
    const int32_t first = static_cast<int16_t>(g.ld16(r + 0x1Cu) & 0xFFE0u);
    const int32_t quads = (static_cast<int32_t>((g.ld32(r + 0xCu) + static_cast<uint32_t>(x0) + 0x1Fu) & ~0x1Fu) -
                           first) >> 4;
    const uint64_t n = sext(static_cast<uint32_t>(quads + 0xE));
    setReg64(ctx, 6, 0xFFFFFFFFFFFFFFE0ull);
    call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, static_cast<uint32_t>(n) | 1u}); // wait for the GS

    uint32_t at = g.ld32(packetPtr);
    sq(at, n | 0x8000u | 0x1000000000000000ull, 0xEu); // A+D tag
    at += 0x10u;
    g.st32(packetPtr, at);
    uint64_t fr = g.ld32(frameReg);
    if ((flags & 1u) == 0)
        fr |= 0x00FFFFFF00000000ull; // colour masked
    if ((flags & 4u) == 0)
        fr |= 0xFF00000000000000ull; // alpha masked
    sq(at, fr, 0x4Cu);
    g.st32(gp - 0x6F44u, at + 0x10u);
    const uint64_t z = (flags & 2u) ? (ld<uint64_t>(rdram, zbuf) & 0xFFFFFFFEFFFFFFFFull) : (ld<uint64_t>(rdram, zbuf) | 0x100000000ull);
    at = g.ld32(packetPtr);
    sq(at, z, 0x4Eu);
    at += 0x10u;
    g.st32(packetPtr, at);
    sq(at, g.ld32(raster() + 0x14u) == 0x10u ? 1u : 0u, 0x45u); // DTHE
    g.st32(packetPtr, at + 0x10u);
    sq(at + 0x10u, (ld<uint64_t>(rdram, test) & 0xFFFFFFFFFFFABFFEull) | 0x30000u, 0x47u);
    g.st32(packetPtr, at + 0x20u);
    sq(at + 0x20u, 0, 0x18u);
    g.st32(packetPtr, at + 0x30u);
    sq(at + 0x30u, 0x7FFF00007FFF0000ull, 0x40u);
    g.st32(packetPtr, at + 0x40u);
    sq(at + 0x40u, 6u, 0); // PRIM sprite
    g.st32(gp - 0x6F44u, at + 0x50u);

    uint64_t colour = 0;
    if (flags & 1u)
    {
        ctx->f[0] = cvtsw(g.ld8(sp + 3u));
        ctx->f[12] = mul_s(ctx->f[0], fbits(0x3F008312u));
        colour = static_cast<uint64_t>(g.ld8(sp)) | (static_cast<uint64_t>(g.ld8(sp + 1u)) << 8) |
                 (static_cast<uint64_t>(g.ld8(sp + 2u)) << 16);
        setReg64(ctx, 4, 6);
        setReg64(ctx, 5, 0);
        setReg64(ctx, 6, 1);
        call(rdram, ctx, runtime, 0x1F69B0u);
        colour |= reg64(ctx, 2) << 24;
    }
    at = g.ld32(packetPtr);
    sq(at, colour, 1u); // RGBAQ
    g.st32(packetPtr, at + 0x10u);

    r = raster();
    int32_t x = static_cast<int16_t>(g.ld16(r + 0x1Cu));
    if (x < static_cast<int32_t>(g.ld32(r + 0xCu) + static_cast<uint32_t>(x)))
    {
        do // one sprite per 32-pixel strip
        {
            at = g.ld32(packetPtr);
            sq(at, sext(static_cast<uint32_t>(x) << 4), 5u);
            at += 0x10u;
            g.st32(packetPtr, at);
            r = raster();
            const uint32_t h = g.ld32(r + 0x10u);
            const int32_t right = x + 0x20;
            const int32_t w = static_cast<int32_t>(g.ld32(r + 0xCu));
            const int32_t end = w < right ? w : right;
            sq(at, sext(static_cast<uint32_t>(end) << 4) | (sext(h << 4) << 16), 5u);
            g.st32(packetPtr, at + 0x10u);
            x = right & ~0x1F;
            r = raster();
        } while (x < static_cast<int32_t>(g.ld32(r + 0xCu) + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(r + 0x1Cu)))));
        setReg64(ctx, 7, sext(static_cast<uint32_t>(x)));
        setReg64(ctx, 8, 5);
        setReg64(ctx, 9, 0xFFFFFFFFFFFFFFE0ull);
    }

    // the saved state back
    at = g.ld32(packetPtr);
    sq(at, ld<uint64_t>(rdram, frameReg), 0x4Cu);
    at += 0x10u;
    g.st32(packetPtr, at);
    sq(at, ld<uint64_t>(rdram, zbuf), 0x4Eu);
    g.st32(packetPtr, at + 0x10u);
    sq(at + 0x10u, ld<uint64_t>(rdram, test), 0x47u);
    g.st32(packetPtr, at + 0x20u);
    sq(at + 0x20u, ld<uint64_t>(rdram, gp - 0x7B98u), 0x18u);
    g.st32(packetPtr, at + 0x30u);
    sq(at + 0x30u, ld<uint64_t>(rdram, gp - 0x7B98u), 0x19u);
    g.st32(packetPtr, at + 0x40u);
    const uint64_t scissor = ld<uint64_t>(rdram, gp - 0x7B90u);
    sq(at + 0x40u, scissor, 0x40u);
    for (int i = 0; i < 3; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
    g.st32(packetPtr, at + 0x50u);
    setReg64(ctx, 2, scissor);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00232918

// ===== 0x232DA0 FlushFrame232DA0 (was 00232da0_FlushFrame232DA0.cpp) =====
// 0x232DA0 FlushFrame232DA0(): clears the pending flags (the 64-bit word at gp - 0x7BC0 and the word at
// gp - 0x7BB8) when the first is set, calls 0x2466E8 (does nothing), sends the flush packet of the draw-buffer block
// at 0x7350C0 (0x22E6B8(block, low byte of the frame counter at gp - 0x7B4C), the counter then counted up), links
// the draw buffers (0x23A588), and sets the word at gp - 0x7B2C to 1 when any of the block's four chain words
// (+0x3C0 .. +0x3CC) is set. Returns 1.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00232da0 {
PS2X_DECOMP(0x232DA0, FlushFrame232DA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28);
    constexpr uint32_t kBlock = 0x7350C0u;
    const uint64_t pending = g.ld64(gp - 0x7BC0u);
    setReg64(ctx, 2, pending);
    if (pending != 0)
    {
        g.st64(gp - 0x7BC0u, 0);
        g.st32(gp - 0x7BB8u, 0);
    }
    call(rdram, ctx, runtime, 0x2466E8u, {});
    const uint32_t counter = g.ld32(gp - 0x7B4Cu);
    setReg(ctx, 16, kBlock);
    setReg(ctx, 2, 0x730000);
    setReg(ctx, 3, counter + 1u);
    g.st32(gp - 0x7B4Cu, counter + 1u);
    call(rdram, ctx, runtime, 0x22E6B8u, {kBlock, counter & 0xFFu});
    call(rdram, ctx, runtime, 0x23A588u, {});
    for (uint32_t i = 0; i < 4; ++i)
        if (g.ld32(kBlock + 0x3C0u + 4u * i) != 0)
        {
            g.st32(gp - 0x7B2Cu, 1u);
            break;
        }
    setReg(ctx, 2, 1);
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00232da0

// ===== 0x232E38 StoreWordReturnOne232E38 (was 00232e38_StoreWordReturnOne232E38.cpp) =====
// 0x232E38 StoreWordReturnOne232E38(p, value): *p = value; returns 1.
#include "ps2x_decomp.h"
namespace fn_00232e38 {
PS2X_DECOMP(0x232E38, StoreWordReturnOne232E38, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0), arg(ctx, 1));
    return ret(ctx, 1);
}
} // namespace fn_00232e38

// ===== 0x232E48 RasterCheckFormat232E48 (was 00232e48_RasterCheckFormat232E48.cpp) =====
// 0x232E48 RasterCheckFormat232E48(?, raster, flags) (checks a new raster's type / format / depth and fills in the
// defaults): +0x20 = the type (flags & 7), +0x21 = flags & 0xF8. The format is flags & 0xF00, the mip bits
// flags & 0x9000 and the palette bits flags & 0x6000.
//   Normal (0, no mip or palette bits) and texture (4 / 5) rasters: with no format one is picked from the depth (+0x14:
//   4 = PAL4 1555, 8 = PAL8 1555, 24 = 888, 32 = 8888, else 1555), +0x23 = (format | mip | palette) >> 8, and the
//   format must match the depth (1555 -> 16, 888 -> 24, 8888 -> 32; PAL4 / PAL8 need 1555 or 8888 and depth 4 / 8);
//   depth 0 takes the format's own.
//   Camera rasters (2): no mip / palette bits, depth 0 (the video mode's, from gp - 0x7BD8 +8) or one of the two at
//   0x703C98 / 0x703CB0, format 0 (the default gp - 0x7154) or gp - 0x7154 / 0x703CA4 / 0x703CBC; then depth 32 needs
//   8888 and anything else 1555; +0x23 = format >> 8.
//   Z buffers (1): no mip / palette bits, depth 0 or the Z depth gp - 0x7B34 (stored), format 0 or the one for that
//   depth (0x700 for 16, 0x900 otherwise), +0x23 = 7 / 9 by the depth.
//   Type 3 and 6-7 return 0. A bad depth reports error 0x8000000C, any other mismatch 0x8000000D (0x24A120 /
//   0x24A068), and returns 0; otherwise 1.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00232e48 {
PS2X_DECOMP(0x232E48, RasterCheckFormat232E48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t sp = frame.at(0);
    const uint32_t gp = reg(ctx, 28);
    const uint32_t raster = reg(ctx, 5);
    const uint32_t flags = reg(ctx, 6);
    const uint32_t depthAt = raster + 0x14u, formatAt = raster + 0x23u;
    // the game's registers: a3 the format, t0 the mip bits, a2 the palette bits (all mirrored for the error calls)
    uint32_t format = flags & 0xF00u, mip = flags & 0x9000u, palette = flags & 0x6000u;
    auto done = [&](uint32_t v0)
    {
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
        ret(ctx, v0);
    };
    auto error = [&](uint32_t code) // 0x8000000C bad depth, 0x8000000D bad format
    {
        g.st32(sp, 1);
        setReg(ctx, 6, palette);
        setReg(ctx, 7, format);
        setReg(ctx, 8, mip);
        const uint32_t e = static_cast<uint32_t>(call(rdram, ctx, runtime, 0x24A120u, {code}));
        g.st32(sp + 4u, e);
        call(rdram, ctx, runtime, 0x24A068u, {sp});
        done(0);
    };
    auto depthIs = [&](int32_t want) // depth 0 takes want; any other must be want
    {
        const int32_t d = static_cast<int32_t>(g.ld32(depthAt));
        if (d != 0 && d != want)
            return false;
        g.st32(depthAt, static_cast<uint32_t>(want));
        return true;
    };

    const uint32_t type = flags & 7u;
    g.st8(raster + 0x20u, static_cast<uint8_t>(type));
    g.st8(raster + 0x21u, static_cast<uint8_t>(flags & 0xF8u));
    if (type >= 6u || type == 3u)
        return done(0);

    if (type == 1u) // Z buffer
    {
        if (mip != 0 || palette != 0)
            return error(0x8000000Du);
        const int32_t d = static_cast<int32_t>(g.ld32(depthAt));
        if (d != 0 && static_cast<uint64_t>(sext(static_cast<uint32_t>(d))) != sext(g.ld32(gp - 0x7B34u)))
            return error(0x8000000Cu);
        g.st32(depthAt, g.ld32(gp - 0x7B34u));
        if (format != 0)
        {
            const uint32_t want = g.ld32(gp - 0x7B34u) == 0x10u ? 0x700u : 0x900u;
            if (format != want)
                return error(0x8000000Du);
        }
        format = g.ld32(gp - 0x7B34u) == 0x10u ? 0x700u : 0x900u;
        g.st8(formatAt, static_cast<uint8_t>(format >> 8));
        return done(1);
    }

    if (type == 2u) // camera
    {
        if (mip != 0 || palette != 0)
            return error(0x8000000Du);
        const uint64_t d = sext(g.ld32(depthAt));
        if (d != 0 && d != sext(g.ld32(0x703C98u)) && d != sext(g.ld32(0x703CB0u)))
            return error(0x8000000Cu);
        if (d == 0)
            g.st32(depthAt, g.ld32(g.ld32(gp - 0x7BD8u) + 8u));
        const uint32_t standard = g.ld32(gp - 0x7154u);
        if (format != 0 && format != standard && format != g.ld32(0x703CA4u) && format != g.ld32(0x703CBCu))
            return error(0x8000000Du);
        if (format == 0)
            format = standard;
        if (g.ld32(depthAt) == 0x20u ? format != 0x500u : format != 0x100u)
            return error(0x8000000Du);
        g.st8(formatAt, static_cast<uint8_t>(static_cast<int32_t>(format) >> 8));
        return done(1);
    }

    // normal (0) and texture (4 / 5)
    if (type == 0u && (palette != 0 || mip != 0))
        return error(0x8000000Du);
    if (format == 0) // from the depth
    {
        switch (static_cast<int32_t>(g.ld32(depthAt)))
        {
        case 4: format = 0x100u; palette = 0x4000u; break;
        case 8: format = 0x100u; palette = 0x2000u; break;
        case 24: format = 0x600u; break;
        case 32: format = 0x500u; break;
        default: format = 0x100u; break;
        }
    }
    g.st8(formatAt, static_cast<uint8_t>(static_cast<int32_t>(format | mip | palette) >> 8));
    if (palette == 0x2000u || palette == 0x4000u) // PAL8 / PAL4
    {
        const int32_t bits = palette == 0x2000u ? 8 : 4;
        const int32_t d = static_cast<int32_t>(g.ld32(depthAt));
        if (d != 0 && d != bits)
            return error(0x8000000Cu);
        palette = format & 0xF00u;
        g.st32(depthAt, static_cast<uint32_t>(bits));
        if (palette != 0x100u && palette != 0x500u)
            return error(0x8000000Du);
        return done(1);
    }
    if (palette != 0)
        return error(0x8000000Du);
    int32_t want;
    if (format == 0x500u)
        want = 0x20;
    else if (format == 0x600u)
        want = 0x18;
    else if (format == 0x100u)
        want = 0x10;
    else
        return error(0x8000000Du);
    if (!depthIs(want))
        return error(0x8000000Cu);
    done(1);
}
} // namespace fn_00232e48

// ===== 0x233228 TextureMemLayout233228 (was 00233228_TextureMemLayout233228.cpp) =====
// 0x233228 TextureMemLayout233228(width, height, psm, tbp, tbw, offsets, size, clut) (lays out a texture's mip levels
// in GS memory). psm is the GS pixel format; it picks the block and page size in pixels (32-bit formats 8 x 8 blocks in
// 64 x 32 pages, PSMT8 16 x 16 in 128 x 64, PSMT4 32 x 16 in 128 x 128, the rest 16 x 8 in 64 x 64; psm >= 0x3B also
// takes the last). The level count starts at 1 and grows while the smaller side, halved each time (signed), is still
// >= 9 and the count is below the limit at gp - 0x7B50. Per level it fills tbp[] (u64 block address), tbw[] (u64
// buffer width in 64-pixel units) and four stack tables: pages high, a u32 copy of the base block, and up to eight
// "free corner" slots (x, height, width, block). Level 0 is at block 0. Each next level (from the previous one's w, h)
//   - both sides >= a page: after the previous level's blocks, with its own width and page count;
//   - narrower than a page but tall: keeps the previous width / pages; if it fits on the row (row x + w < page width)
//     it is placed there (see below), else into the last free slot (then marks the row used), or with no slot, below;
//   - wide but shorter than a page: next to it down the page while it fits, else across;
//   - smaller both ways: placed on the row while x + w < the buffer width, else below once (while it fits and no
//     level went below before), else into the last free slot - with none left, slot -1, the word under the table.
// Placing on the row remembers the corner under it as a free slot. The second pass gives each level its position
// inside the current buffer (offsets[], y << 16 | x, 0 when a new buffer starts: another width or y >= 0x800), turns
// the block address of a buffer two or more pages wide into the GS page order, then swizzles its low five bits for the
// format (and sign-extends the word). For PSMT8 / PSMT4 a CLUT block goes to *clut (right after the image when the
// last level fills its buffer exactly, else at the buffer's end: 2 / 1 blocks before the next page row), with the same
// page and swizzle steps; *size gets the end of the last level in 64-byte words. Returns the size pointer.
// The 64-bit divisions and products go through the game's __udivdi3 / __muldi3 / __umoddi3.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00233228 {
namespace
{
// The five low block-number bits reordered for the GS block layout (kind 1-3); kinds 4-6 also flip bits 3 and 4.
uint32_t SwizzleBlock(uint32_t kind, uint32_t x)
{
    uint32_t v;
    switch (kind)
    {
    case 1: case 4:
        v = (x & ~0x1Fu) | ((x & 1u) << 1) | ((x & 2u) << 3) | ((x & 4u) >> 2) | (x & 8u) | ((x & 0x10u) >> 2);
        break;
    case 2: case 5:
        v = (x & ~0x1Eu) | ((x & 2u) << 1) | ((x & 4u) << 2) | ((x & 8u) >> 2) | ((x & 0x10u) >> 1);
        break;
    case 3: case 6:
        v = (x & ~0x1Fu) | ((x & 1u) << 1) | ((x & 2u) << 2) | ((x & 4u) >> 2) | ((x & 8u) >> 1) | (x & 0x10u);
        break;
    default:
        return x;
    }
    return kind >= 4 ? v ^ 0x18u : v;
}

uint32_t SwizzleKind(uint32_t psm)
{
    switch (psm)
    {
    case 0x00: case 0x01: case 0x13: case 0x1B: case 0x24: case 0x2C: return 2; // CT32 / CT24 / T8 / T8H / T4HL / T4HH
    case 0x02: case 0x14: return 3;                                            // CT16 / T4
    case 0x0A: return 1;                                                       // CT16S
    case 0x30: case 0x31: return 5;                                            // Z32 / Z24
    case 0x32: return 6;                                                       // Z16
    case 0x3A: return 4;                                                       // Z16S
    default: return 0;
    }
}
} // namespace

PS2X_DECOMP(0x233228, TextureMemLayout233228, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t ra = reg64(ctx, 31);
    Frame frame(ctx, 0x240);
    static const uint32_t kSave[9] = {0x230, 0x220, 0x210, 0x200, 0x1F0, 0x1E0, 0x1D0, 0x1C0, 0x1B0}; // s0-s7, fp
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[i < 8 ? 16 + i : 30], 16);
    st<uint64_t>(rdram, frame.at(0x1A0), ra);

    auto udiv = [&](uint64_t a, uint64_t b) { setReg64(ctx, 4, a); setReg64(ctx, 5, b); call(rdram, ctx, runtime, 0x1F6C28u); return reg64(ctx, 2); };
    auto umul = [&](uint64_t a, uint64_t b) { setReg64(ctx, 4, a); setReg64(ctx, 5, b); call(rdram, ctx, runtime, 0x1F9390u); return reg64(ctx, 2); };
    auto umod = [&](uint64_t a, uint64_t b) { setReg64(ctx, 4, a); setReg64(ctx, 5, b); call(rdram, ctx, runtime, 0x3299C8u); return reg64(ctx, 2); };
    auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    auto atLeast = [](uint32_t v, uint32_t min) { return min < v ? v : min; };
    auto ceilDiv = [](uint32_t v, uint32_t d) { return (v + d - 1u) / d; };

    uint32_t w = reg(ctx, 4), h = reg(ctx, 5);
    const uint32_t psm = reg(ctx, 6);
    const uint32_t tbpOut = reg(ctx, 7), tbwOut = reg(ctx, 8), offOut = reg(ctx, 9);
    const uint32_t sizeOut = reg(ctx, 10), clutOut = reg(ctx, 11);
    // the stack tables (u32 each, 8 entries); slot -1 of one table is the last word of the one before it
    const uint32_t pagesHigh = frame.at(0x00), baseTbp = frame.at(0x20), freeX = frame.at(0x40);
    const uint32_t freeH = frame.at(0x60), freeW = frame.at(0x80), freePos = frame.at(0xA0);
    auto slot = [](uint32_t table, int32_t i) { return table + static_cast<uint32_t>(i) * 4u; };
    auto tbp = [&](int32_t i) { return tbpOut + static_cast<uint32_t>(i) * 8u; };
    auto tbw = [&](int32_t i) { return tbwOut + static_cast<uint32_t>(i) * 8u; };

    uint32_t blockW = 0x10, blockH = 8, pageW = 0x40, pageH = 0x40;
    switch (psm < 0x3Bu ? psm : 0xFFu)
    {
    case 0x00: case 0x01: case 0x1B: case 0x24: case 0x2C: case 0x30: case 0x31:
        blockW = 8; blockH = 8; pageW = 0x40; pageH = 0x20;
        break;
    case 0x13:
        blockW = 0x10; blockH = 0x10; pageW = 0x80; pageH = 0x40;
        break;
    case 0x14:
        blockW = 0x20; blockH = 0x10; pageW = 0x80; pageH = 0x80;
        break;
    default:
        break;
    }
    const bool knownPsm = psm < 0x3Bu;
    const uint32_t pageWords = pageW >> 6, blocksPerPageRow = pageW / blockW;

    int32_t size = static_cast<int32_t>(w < h ? w : h), levels = 1;
    const int32_t maxLevels = static_cast<int32_t>(g.ld32(reg(ctx, 28) - 0x7B50u));
    while (size >= 9 && levels < maxLevels)
    {
        size >>= 1;
        ++levels;
    }

    st<uint64_t>(rdram, tbp(0), 0);
    st<uint64_t>(rdram, tbw(0), static_cast<uint32_t>(ceilDiv(w, pageW) * pageWords));
    g.st32(slot(pagesHigh, 0), ceilDiv(h, pageH));
    g.st32(slot(baseTbp, 0), 0);

    // pass 1: where each level goes
    uint32_t rowX = 0, rowY = 0, wentBelow = 0;
    int32_t used = 0; // free slots in use
    for (int32_t i = 1; i < levels; ++i)
    {
        const uint32_t nw = w >> 1, nh = h >> 1;
        const uint32_t cw = atLeast(w, blockW), ch = atLeast(h, blockH);
        // the last free slot takes the level if it is wider than it, or taller (moving its block down); else drop it
        auto intoFreeSlot = [&]()
        {
            const int32_t k = used - 1;
            const uint32_t needW = atLeast(nw, blockW);
            const uint32_t haveW = g.ld32(slot(freeW, k));
            const uint32_t pos = g.ld32(slot(freePos, k));
            st<uint64_t>(rdram, tbp(i), pos);
            if (needW < haveW)
            {
                g.st32(slot(freePos, k), pos + ceilDiv(nw, blockW));
                g.st32(slot(freeW, k), g.ld32(slot(freeW, k)) - needW);
                return;
            }
            const uint32_t needH = atLeast(nh, blockH);
            if (needH < g.ld32(slot(freeH, k)))
            {
                g.st32(slot(freePos, k), pos + ceilDiv(nh, blockH) * blocksPerPageRow);
                g.st32(slot(freeH, k), g.ld32(slot(freeH, k)) - needH);
                return;
            }
            used = k;
        };
        // next to the previous level on its row; the corner under it becomes a free slot
        auto onTheRow = [&](uint32_t x2)
        {
            g.st32(slot(freeX, used), rowX);
            g.st32(slot(freeH, used), ch);
            g.st32(slot(freeW, used), cw);
            rowX = x2;
            g.st32(slot(freePos, used), g.ld32(tbp(i - 1)) + ceilDiv(h, blockH) * blocksPerPageRow);
            st<uint64_t>(rdram, tbp(i), ld<uint64_t>(rdram, tbp(i - 1)) + ceilDiv(w, blockW));
            ++used;
        };

        if (w >= pageW && h >= pageH) // whole pages: straight after the previous level
        {
            const uint64_t prev = ld<uint64_t>(rdram, tbp(i - 1));
            st<uint64_t>(rdram, tbp(i), prev + static_cast<uint32_t>((w / blockW) * (h / blockH)));
            st<uint64_t>(rdram, tbw(i), static_cast<uint32_t>(ceilDiv(nw, pageW) * pageWords));
            const uint32_t low = g.ld32(tbp(i));
            g.st32(slot(pagesHigh, i), ceilDiv(nh, pageH));
            g.st32(slot(baseTbp, i), low);
        }
        else if (w < pageW && h >= pageH) // narrow and tall
        {
            g.st32(slot(baseTbp, i), g.ld32(slot(baseTbp, i - 1)));
            const uint64_t prevTbw = ld<uint64_t>(rdram, tbw(i - 1));
            const uint32_t prevPages = g.ld32(slot(pagesHigh, i - 1));
            st<uint64_t>(rdram, tbw(i), prevTbw);
            g.st32(slot(pagesHigh, i), prevPages);
            const uint32_t x2 = rowX + cw;
            if (x2 < pageW)
                onTheRow(x2);
            else if (used != 0)
            {
                intoFreeSlot();
                wentBelow = 1;
            }
            else // below the previous level
            {
                const uint64_t prev = ld<uint64_t>(rdram, tbp(i - 1));
                rowY += ch;
                st<uint64_t>(rdram, tbp(i), prev + static_cast<uint32_t>(ceilDiv(h, blockH) * blocksPerPageRow));
            }
        }
        else if (w >= pageW) // wide and short
        {
            g.st32(slot(baseTbp, i), g.ld32(slot(baseTbp, i - 1)));
            const uint32_t y2 = rowY + ch;
            const uint64_t prevTbw = ld<uint64_t>(rdram, tbw(i - 1));
            const uint32_t prevPages = g.ld32(slot(pagesHigh, i - 1));
            st<uint64_t>(rdram, tbw(i), prevTbw);
            g.st32(slot(pagesHigh, i), prevPages);
            if (y2 < pageH) // down the page: one block row per page across the buffer
            {
                rowY = y2;
                const uint64_t rows = static_cast<uint32_t>(ceilDiv(h, blockH) * blocksPerPageRow);
                const uint64_t step = umul(rows, udiv(prevTbw, pageWords));
                st<uint64_t>(rdram, tbp(i), ld<uint64_t>(rdram, tbp(i - 1)) + step);
            }
            else // across
            {
                const uint64_t prev = ld<uint64_t>(rdram, tbp(i - 1));
                rowX += cw;
                st<uint64_t>(rdram, tbp(i), prev + ceilDiv(w, blockW));
            }
        }
        else // smaller than a page both ways
        {
            g.st32(slot(baseTbp, i), g.ld32(slot(baseTbp, i - 1)));
            const uint32_t x2 = rowX + cw;
            const uint64_t prevTbw = ld<uint64_t>(rdram, tbw(i - 1));
            const uint32_t prevPages = g.ld32(slot(pagesHigh, i - 1));
            g.st32(slot(pagesHigh, i), prevPages);
            st<uint64_t>(rdram, tbw(i), prevTbw);
            if (static_cast<uint64_t>(x2) < (prevTbw << 6))
                onTheRow(x2);
            else if (rowY + ch < prevPages * pageH && wentBelow == 0) // below, once
            {
                const uint64_t prev = ld<uint64_t>(rdram, tbp(i - 1));
                rowY += h; // the level's own height, not rounded up to a block
                wentBelow = static_cast<uint32_t>(i);
                st<uint64_t>(rdram, tbp(i), prev + static_cast<uint32_t>(ceilDiv(h, blockH) * blocksPerPageRow));
            }
            else
                intoFreeSlot();
        }
        w = nw;
        h = nh;
    }

    // the CLUT's block
    const int32_t last = levels - 1;
    uint64_t clut = 0;
    const uint64_t lastBufW = ld<uint64_t>(rdram, tbw(last)) << 6;
    const bool exact = lastBufW == w && g.ld32(slot(pagesHigh, last)) * pageH == h;
    if (exact && psm - 0x13u < 2u) // right after the last level
    {
        uint64_t blocks = udiv(lastBufW, blockW);
        blocks = umul(blocks, h);
        blocks = udiv(blocks, blockH);
        clut = sx(g.ld32(slot(baseTbp, last)) + static_cast<uint32_t>(blocks));
    }
    else if (!exact && psm == 0x13u) // PSMT8: two blocks before the end of the buffer's page row
    {
        const uint64_t bufW = ld<uint64_t>(rdram, tbw(last)) << 6;
        const uint64_t base = sx(g.ld32(slot(baseTbp, last)));
        uint64_t end = base + (umul(udiv(bufW, pageW), sx(g.ld32(slot(pagesHigh, last)))) << 5);
        end -= umul(udiv(bufW, pageW), blocksPerPageRow);
        clut = sx(static_cast<uint32_t>(end - 2u));
    }
    else if (!exact && psm == 0x14u) // PSMT4: the block before the end
    {
        const uint64_t bufW = ld<uint64_t>(rdram, tbw(last)) << 6;
        const uint64_t base = sx(g.ld32(slot(baseTbp, last)));
        const uint64_t end = base + (umul(udiv(bufW, pageW), sx(g.ld32(slot(pagesHigh, last)))) << 5);
        clut = sx(static_cast<uint32_t>(end - 1u));
    }

    // a buffer two or more pages wide holds its blocks in GS page order
    auto pageOrder = [&](uint64_t block, uint32_t bufTbw, bool wide64) -> uint64_t
    {
        const uint32_t rowBlocks = (bufTbw << 6) / blockW;
        const uint32_t pageBlocks = pageW / blockW;
        const uint32_t span = (bufTbw << 11) / pageW;
        if (wide64)
        {
            const uint64_t across = block & static_cast<uint32_t>(rowBlocks - pageBlocks);
            const uint64_t high = block & static_cast<uint32_t>(~(span - pageBlocks));
            uint64_t v = high | umul(across, static_cast<uint32_t>(span / rowBlocks));
            return v | udiv(block & static_cast<uint32_t>(span - rowBlocks), static_cast<uint32_t>(rowBlocks / pageBlocks));
        }
        const uint32_t b = static_cast<uint32_t>(block);
        return (b & ~(span - pageBlocks)) | ((b & (rowBlocks - pageBlocks)) * (span / rowBlocks)) |
               ((b & (span - rowBlocks)) / (rowBlocks / pageBlocks));
    };

    // pass 2: each level's place in its buffer, then the block order
    uint32_t curTbw = static_cast<uint32_t>(ld<uint64_t>(rdram, tbw(0)));
    uint32_t bufBase = g.ld32(slot(baseTbp, 0));
    for (int32_t j = 0; j < levels; ++j)
    {
        const uint64_t levelTbw = ld<uint64_t>(rdram, tbw(j));
        bool fresh = static_cast<uint64_t>(curTbw) != levelTbw;
        if (!fresh)
        {
            const uint64_t rel = ld<uint64_t>(rdram, tbp(j)) - bufBase;
            const uint64_t bufW = static_cast<uint32_t>(curTbw << 6);
            const uint64_t y = umul(udiv(umul(rel, blockW), bufW), blockH);
            if (y < 0x800u)
            {
                const uint32_t x = static_cast<uint32_t>(umod(umul(rel, blockW), bufW));
                const uint32_t y2 = static_cast<uint32_t>(umul(udiv(umul(rel, blockW), bufW), blockH));
                g.st32(offOut + static_cast<uint32_t>(j) * 4u, (y2 << 16) | x);
            }
            else
                fresh = true;
        }
        if (fresh) // a new buffer starts here
        {
            curTbw = static_cast<uint32_t>(levelTbw);
            bufBase = g.ld32(slot(baseTbp, j));
            g.st32(offOut + static_cast<uint32_t>(j) * 4u, 0);
        }
        if ((curTbw << 6) / pageW >= 2u)
            st<uint64_t>(rdram, tbp(j), pageOrder(ld<uint64_t>(rdram, tbp(j)), curTbw, true));
        const uint32_t low = g.ld32(tbp(j));
        st<uint64_t>(rdram, tbp(j), sx(knownPsm ? SwizzleBlock(SwizzleKind(psm), low) : low));
    }

    uint32_t clutBlock = static_cast<uint32_t>(clut);
    if ((curTbw << 6) / pageW >= 2u)
        clutBlock = static_cast<uint32_t>(pageOrder(clutBlock, curTbw, false));
    if (knownPsm)
        clutBlock = SwizzleBlock(SwizzleKind(psm), clutBlock);
    g.st32(clutOut, clutBlock);

    // the end of the last level, in 64-byte words
    const uint64_t perRow = udiv(ld<uint64_t>(rdram, tbw(last)) << 6, blockW);
    const uint32_t base = g.ld32(slot(baseTbp, last));
    const uint32_t blockRows = (g.ld32(slot(pagesHigh, last)) * pageH) / blockH;
    const uint64_t blocks = umul(perRow, blockRows);
    g.st32(sizeOut, (base + static_cast<uint32_t>(blocks)) << 6);

    for (int i = 0; i < 9; ++i)
        std::memcpy(&ctx->r[i < 8 ? 16 + i : 30], &rdram[frame.at(kSave[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x1A0)));
    setReg64(ctx, 3, sx(frame.at(static_cast<uint32_t>(last) * 4u)));
    setReg64(ctx, 2, sx(sizeOut));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00233228

// ===== 0x234408 PsmPageSize234408 (was 00234408_PsmPageSize234408.cpp) =====
// 0x234408 PsmPageSize234408(psm, flags, &a, &b) (a GS format's two layout numbers): a is 2 for PSM 0 / 0x30,
// 4 for 2 / 0xA / 0x32 / 0x3A, 8 for 1 / 0x13 / 0x14 / 0x1B / 0x24 / 0x2C / 0x31, else 0 (the game's jump table
// at 0x6AADB0, psm below 0x3B); b is 1. With flags bit 1 a PSMT8 (0x13) gives 0x10 / 4, with bit 2 a PSMT4 (0x14)
// gives 0x20 / 4 (flags' low byte only). v0 is left 0x14 (a delay slot's constant). Like the game, t1 = psm,
// t0 = a, t2 = b, and for psm below 0x3B v1 = the table 0x6AADB0 and a0 = the table entry it jumped through.
#include "ps2x_decomp.h"
namespace fn_00234408 {
PS2X_DECOMP(0x234408, PsmPageSize234408, ps2x_decomp::Calls) // port 5513: not checked: PS2Recomp stops the recompiled one at its jump table (pc 0x234444), so the checker compared a half-run
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t psm = reg64(ctx, 4);
    const uint32_t flags = reg(ctx, 5) & 0xFFu;
    uint32_t a = 0, b = 1;
    if (psm < 0x3Bu)
    {
        setReg64(ctx, 3, 0x6AADB0u);
        setReg64(ctx, 4, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(0x6AADB0u + static_cast<uint32_t>(psm) * 4u)))));
        switch (static_cast<uint32_t>(psm))
        {
        case 0x00: case 0x30: a = 2; break;
        case 0x02: case 0x0A: case 0x32: case 0x3A: a = 4; break;
        case 0x01: case 0x13: case 0x14: case 0x1B: case 0x24: case 0x2C: case 0x31: a = 8; break;
        default: break;
        }
    }
    if ((flags & 2u) != 0 && psm == 0x13u)
    {
        a = 0x10;
        b = 4;
    }
    if ((flags & 4u) != 0 && psm == 0x14u)
    {
        a = 0x20;
        b = 4;
    }
    g.st32(reg(ctx, 6), a);
    g.st32(reg(ctx, 7), b);
    setReg64(ctx, 5, flags);
    setReg64(ctx, 8, a);
    setReg64(ctx, 9, psm);
    setReg64(ctx, 10, b);
    setReg64(ctx, 2, 0x14);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00234408

// ===== 0x2344A0 RasterCreate2344A0 (was 002344a0_RasterCreate2344A0.cpp) =====
// 0x2344A0 RasterCreate2344A0(?, raster, flags) (the sky driver's raster create): 0x232E48 checks the type / format /
// depth first (0 when it fails). Then pixels / palette = 0, the "keep pixels" flag (+0x21 bit 0x40) is cleared unless
// the format has palette bits, the driver's extension (raster + the word at 0x6B416C) is cleared (+0x17 / +0x34 /
// +0x36 bytes, +0x38..+0x58 words), the original pixels / width / height are copied (+0x24 / +0x28 / +0x2C), and a
// raster of width or height 0 is just marked "not allocated" (+0x21 = 0x80, stride / +0x30 = 0). By type:
//   0 normal: stride = depth * width / 8, extension +0x28 the bytes and +0x30 the GS pages (page sizes by depth from
//     0x6AAEA0 / 0x6AAF20) << 11; the pixels come from the allocator hook (0x7310D0, size, 0x30411) unless +0x21 has
//     0x80; error 0x80000013 when it fails.
//   1 Z buffer / 2 camera: only marked not allocated, after checking the size against the video mode (gp - 0x7BD8:
//     64-pixel columns * height, or both sides unless the byte gp - 0x7BCC is set; error 0x80000010). A camera gets
//     stride = (mode depth + 7) / 8 * (mode width + 63) / 64 * 64.
//   3, 6, 7: 0.
//   4 texture / 5 camera texture (5 first checks the size like 1, error 0x8000000D): builds the GS TEX0 words
//     (+8 / +0xC: buffer width, log2 sizes, the pixel format and the palette format / load bits; palettes are 8 x 2
//     (PAL4) or 16 x 16 (PAL8) entries of 16 or 32 bits) and the stride, then lays the levels out in GS memory:
//     - mip maps (format bit 0x80): per level (while both sides are non-zero, below the limit gp - 0x7B50, and
//       either the raster is under 8 pixels on a side or the level is at least 8 x 8) the bytes (+0x28), the buffer
//       width and the block address (a new buffer starts on a new page when the width changes; the block numbers
//       from the five tables at 0x6AAFA0.. by format), then 0x233228 places them and MIPTBP1 / MIPTBP2 (+0x18..+0x24)
//       and the palette's block (+0x10) are filled in; +0x16 = (levels - 1) << 2;
//     - one level: whole pages; the palette goes 4 blocks before the end when the image does not fill its last
//       page, else after it (+0x30 grows by the palette's pages).
//     Small textures (height * width * depth / 128 below 0x7FFF, gp - 0x7BC8 clear, +0x21 without 0x80) get a
//     ready-made upload packet: GIF / DMA tags (BITBLTBUF / TRXPOS / TRXREG / TRXDIR / image) per level and for the
//     palette, PSMT8 / PSMT4 textures with buffer width 2 sent as 32 / 16-bit (halved), the extension's +0x28 / +0x2C
//     the level and palette sizes, a TEXCLUT word for them; the packet comes from the allocator hook and is flushed
//     from the data cache (0x321B90); pixels then point past the packet's header (+0x50). The others allocate the
//     bytes (+0x28 + +0x2C) the same way and build their upload packets with 0x244FC8 (depth 8 marks +0x36 bit 2).
//     A big texture (that size check failing) gets +0x21 = 0 (the game uses the compare result as the flags).
// Returns 1 (0 on errors), after clearing the two extension words +0 / +4 (the first through the word at gp - 0x6F04
// when the raster has no packet or is not allocated: the same word in the game).
// The leftovers in the argument registers the faked allocator / cache flush see in the test are set as the game
// leaves them.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002344a0 {
PS2X_DECOMP(0x2344A0, RasterCreate2344A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    Frame frame(ctx, 0x220);
    static const int kSave[9] = {16, 17, 18, 19, 20, 21, 22, 23, 30};
    static const uint32_t kAt[9] = {0x210, 0x200, 0x1F0, 0x1E0, 0x1D0, 0x1C0, 0x1B0, 0x1A0, 0x190};
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[kSave[i]], 16);
    st<uint64_t>(rdram, frame.at(0x180), reg64(ctx, 31));
    auto finish = [&](uint32_t result) {
        for (int i = 0; i < 9; ++i)
            std::memcpy(&ctx->r[kSave[i]], &rdram[frame.at(kAt[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x180)));
        setReg(ctx, 2, result);
        ctx->pc = reg(ctx, 31);
    };
    auto ldi = [&](uint32_t a) { return static_cast<int32_t>(g.ld32(a)); };
    auto sq = [&](uint32_t a, uint64_t lo, uint64_t hi) {
        g.st64(a & ~0xFu, lo);
        g.st64((a & ~0xFu) + 8u, hi);
    };
    auto sra = [](uint32_t v, int n) { return static_cast<uint32_t>(static_cast<int32_t>(v) >> n); };
    // the frame's tables (0x233228 and the packet builder use them in place)
    const uint32_t sp = frame.at(0);
    const uint32_t tbpAt = sp + 0x10u, tbwAt = sp + 0x50u, offsetAt = sp + 0x90u; // 7 u64 / 7 u64 / u32 per level
    const uint32_t sizeAt = sp + 0xB0u, clutAt = sp + 0xB4u, minWAt = sp + 0xB8u, minHAt = sp + 0xBCu;
    const uint32_t palBpeAt = sp + 0xC0u, palHAt = sp + 0xD0u, palWAt = sp + 0xE0u, totalAt = sp + 0xF0u;
    const uint32_t texclutAt = sp + 0xF8u;
    const uint32_t mallocHook = 0x7310D0u;
    // a faked callee sees a0-t3: set a2-t3 to what the game has in them there
    auto argRegs = [&](uint64_t a2, uint64_t a3, uint64_t t0, uint64_t t1, uint64_t t2, uint64_t t3) {
        setReg64(ctx, 6, a2);
        setReg64(ctx, 7, a3);
        setReg64(ctx, 8, t0);
        setReg64(ctx, 9, t1);
        setReg64(ctx, 10, t2);
        setReg64(ctx, 11, t3);
    };
    // a register the game keeps on the stack (sq: all 128 bits; the upper half is whatever the register holds)
    auto spill = [&](uint32_t offset, uint64_t low, int r) {
        uint8_t q[16];
        std::memcpy(q, &ctx->r[r], 16);
        std::memcpy(q, &low, 8);
        std::memcpy(&rdram[frame.at(offset)], q, 16);
    };
    auto fail = [&](uint32_t code) {
        g.st32(sp, 1);
        g.st32(sp + 4u, call(rdram, ctx, runtime, 0x24A120u, {code}));
        call(rdram, ctx, runtime, 0x24A068u, {sp});
        finish(0);
    };
    const uint32_t raster = reg(ctx, 5);
    const uint32_t ext = raster + g.ld32(0x6B416Cu);
    // the end: the extension's first two words cleared (the first through offsetWord's offset)
    auto succeed = [&](uint32_t offsetWord) {
        g.st32(raster + g.ld32(offsetWord), 0);
        g.st32(raster + g.ld32(0x6B416Cu) + 4u, 0);
        finish(1);
    };

    if (call(rdram, ctx, runtime, 0x232E48u, {}) == 0) // a0, the raster and the flags go on as they came
        return finish(0);
    const uint64_t leftT0 = reg64(ctx, 8), leftT1 = reg64(ctx, 9), leftT2 = reg64(ctx, 10), leftT3 = reg64(ctx, 11);

    if ((g.ld8(raster + 0x23u) & 0x60u) == 0)
        g.st8(raster + 0x21u, g.ld8(raster + 0x21u) & 0xBFu);
    g.st32(raster + 4u, 0);
    g.st32(raster + 8u, 0);
    g.st8(ext + 0x17u, 0);
    g.st8(ext + 0x34u, 0);
    for (uint32_t o = 0x38u; o <= 0x58u; o += 4u)
        g.st32(ext + o, 0);
    g.st8(ext + 0x36u, 0);
    const int32_t width = ldi(raster + 0xCu), height = ldi(raster + 0x10u);
    const uint32_t uw = static_cast<uint32_t>(width), uh = static_cast<uint32_t>(height);
    g.st32(raster + 0x28u, uw);
    g.st32(raster + 0x24u, g.ld32(raster + 4u));
    g.st32(raster + 0x2Cu, uh);
    if (width == 0 || height == 0)
    {
        g.st32(raster + 0x18u, 0);
        g.st8(raster + 0x21u, 0x80u);
        g.st32(raster + 0x30u, 0);
        return succeed(0x6B416Cu);
    }
    const uint8_t type = g.ld8(raster + 0x20u);
    // the video mode's size in 64-pixel columns * height against the raster's
    auto tooBigForMode = [&]() {
        const uint32_t mode = g.ld32(gp - 0x7BD8u);
        const int32_t have = static_cast<int32_t>(sra(g.ld32(mode) + 0x3Fu, 6) * g.ld32(mode + 4u));
        const int32_t want = static_cast<int32_t>(sra(uw + 0x3Fu, 6) * uh);
        return have < want;
    };
    if (type >= 6u || type == 3u)
        return finish(0);
    if (type == 1u) // Z buffer
    {
        if (tooBigForMode())
            return fail(0x80000010u);
        g.st32(raster + 0x18u, 0);
        g.st8(raster + 0x21u, 0x80u);
        g.st32(raster + 4u, 0);
        g.st32(raster + 0x24u, 0);
        g.st32(raster + 0x30u, 0);
        return succeed(0x6B416Cu);
    }
    if (type == 2u) // camera
    {
        const uint32_t mode = g.ld32(gp - 0x7BD8u);
        if ((ldi(mode) < width || ldi(mode + 4u) < height) && g.ld8(gp - 0x7BCCu) == 0)
            return fail(0x80000010u);
        g.st8(raster + 0x21u, 0x80u);
        g.st32(raster + 4u, 0);
        g.st32(raster + 0x24u, 0);
        const uint32_t stride = (sra(g.ld32(mode + 8u) + 7u, 3) * sra(g.ld32(mode) + 0x3Fu, 6)) << 6;
        g.st32(raster + 0x30u, stride);
        g.st32(raster + 0x18u, stride);
        return succeed(0x6B416Cu);
    }
    if (type == 0u) // normal
    {
        const uint32_t depth = g.ld32(raster + 0x14u);
        const uint32_t stride = sra(depth * uw, 3);
        const uint32_t pageW = g.ld32(0x6AAEA0u + (depth - 1u) * 4u), pageH = g.ld32(0x6AAF20u + (depth - 1u) * 4u);
        const uint32_t bytes = uh * stride;
        g.st32(raster + 0x18u, stride);
        g.st32(ext + 0x28u, bytes);
        g.st32(ext + 0x30u, ((uw - 1u + pageW) / pageW * ((uh - 1u + pageH) / pageH)) << 11);
        if (g.ld8(raster + 0x21u) & 0x80u)
            g.st32(raster + 4u, 0);
        else
        {
            argRegs(sext(pageW), sext(bytes), leftT0, leftT1, leftT2, leftT3);
            const uint32_t pixels = call(rdram, ctx, runtime, g.ld32(mallocHook), {bytes, 0x30411u});
            g.st32(raster + 4u, pixels);
            if (pixels == 0)
                return fail(0x80000013u);
        }
        g.st32(raster + 0x24u, g.ld32(raster + 4u));
        g.st32(raster + 0x30u, g.ld32(raster + 0x18u));
        return succeed(0x6B416Cu);
    }

    // texture (4) / camera texture (5)
    if (type == 5u && tooBigForMode())
        return fail(0x8000000Du);
    const uint32_t depthIndex = g.ld32(raster + 0x14u) - 1u;
    const uint32_t pageH = g.ld32(0x6AAF20u + depthIndex * 4u), pageW = g.ld32(0x6AAEA0u + depthIndex * 4u);
    spill(0x170, sext(pageH), 14); // t6 / t1 kept around the two calls below
    spill(0x120, sext(pageW), 9);
    auto log2Up = [&](uint32_t side) {
        const uint32_t l = call(rdram, ctx, runtime, 0x230310u, {side});
        return static_cast<int32_t>(1u << (l & 31u)) < static_cast<int32_t>(side) ? l + 1u : l;
    };
    const uint32_t wLog = log2Up(g.ld32(raster + 0xCu));
    const uint32_t hLog = log2Up(g.ld32(raster + 0x10u));
    const uint32_t texWidth = g.ld32(raster + 0xCu);
    uint32_t tex0Lo = ((pageW < texWidth ? texWidth : pageW) >> 6) << 14 | (wLog & 0xFu) << 26 | hLog << 30;
    uint32_t tex0Hi = (hLog & 0xFu) >> 2;
    g.st32(ext + 8u, tex0Lo);
    g.st32(ext + 0xCu, tex0Hi);
    g.st8(ext + 0x34u, 1);
    g.st16(ext + 0x14u, g.ld16(gp - 0x7B38u));
    // the palette: entries wide / high, bytes per entry, and its GS page size (t5 / t3 in the game)
    uint32_t palPageW = 0, palPageH = 0;
    const uint8_t palBits = g.ld8(raster + 0x23u) & 0x60u;
    if (palBits == 0)
    {
        g.st32(palHAt, 0);
        g.st32(palWAt, 0);
        g.st32(palBpeAt, 0);
        switch (g.ld8(raster + 0x23u) & 0xFu)
        {
        case 5: // 8888: PSMCT32 with alpha
            g.st32(ext + 0xCu, tex0Hi | 4u);
            break;
        case 1: // 1555: PSMCT16S with alpha
            g.st32(ext + 0xCu, tex0Hi | 4u);
            g.st32(ext + 8u, tex0Lo | 0xA00000u);
            break;
        case 6: // 888: PSMCT24
            g.st32(ext + 8u, tex0Lo | 0x100000u);
            break;
        default:
            return fail(0x8000000Du);
        }
    }
    else if (palBits == 0x40u || palBits == 0x20u) // PAL4 (PSMT4, 8 x 2) / PAL8 (PSMT8, 16 x 16), CLUT load on
    {
        const bool pal4 = palBits == 0x40u;
        tex0Lo |= pal4 ? 0x1400000u : 0x1300000u;
        tex0Hi |= 0x20000004u;
        g.st32(ext + 8u, tex0Lo);
        g.st32(ext + 0xCu, tex0Hi);
        g.st32(palHAt, pal4 ? 2u : 0x10u);
        g.st32(palWAt, pal4 ? 8u : 0x10u);
        switch (g.ld8(raster + 0x23u) & 0xFu)
        {
        case 1: // 1555 entries (PSMCT16S)
            g.st32(palBpeAt, 2);
            g.st32(ext + 0xCu, tex0Hi | 0x500000u);
            palPageW = 0x40;
            palPageH = 0x40;
            break;
        case 5: // 8888 entries
            g.st32(palBpeAt, 4);
            palPageW = 0x40;
            palPageH = 0x20;
            break;
        default:
            return fail(0x8000000Du);
        }
    }
    else
        return fail(0x8000000Du);
    const uint32_t depth = g.ld32(raster + 0x14u);
    const uint32_t stride = sra(depth * g.ld32(raster + 0xCu), 3);
    g.st32(raster + 0x18u, stride);

    // the argument registers as the layout leaves them (seen by the faked allocator / packet builder)
    uint64_t leftA3, leftLayoutT0, leftLayoutT1, leftLayoutT2 = leftT2, leftLayoutT3;
    if (g.ld8(raster + 0x23u) & 0x80u)
    {
        // mip levels
        for (uint32_t i = 0; i < 7u; ++i)
        {
            g.st64(tbpAt + 8u * i, 0);
            g.st64(tbwAt + 8u * i, 1);
        }
        g.st32(totalAt, 0);
        g.st32(sizeAt, 0);
        uint32_t levelW = g.ld32(raster + 0xCu), levelH = g.ld32(raster + 0x10u);
        uint32_t level = 0, blockEnd = 0;
        uint64_t prevWidth = (pageW < levelW ? levelW : pageW) >> 6;
        const uint32_t maxLevels = g.ld32(gp - 0x7B50u);
        auto more = [&]() {
            return levelW != 0 && levelH != 0 && level < maxLevels &&
                   (ldi(raster + 0xCu) < 8 || ldi(raster + 0x10u) < 8 || (levelW >= 8u && levelH >= 8u));
        };
        while (more())
        {
            const uint32_t d = g.ld32(raster + 0x14u);
            g.st32(totalAt, g.ld32(totalAt) + ((((d * levelW * levelH) >> 3) + 0xFu) & ~0xFu));
            const uint64_t bufWidth = (pageW < levelW ? levelW : pageW) >> 6;
            g.st64(tbwAt + 8u * level, bufWidth);
            // a3, t0-t6 are kept on the stack around the call (the packet code below can read that far when the
            // level count comes out 64)
            spill(0x100, sext(levelH), 7);
            spill(0x110, prevWidth, 8);
            spill(0x120, sext(pageW), 9);
            spill(0x130, sizeAt, 10);
            spill(0x140, clutAt, 11);
            spill(0x150, sext(blockEnd), 12);
            spill(0x160, level, 13);
            spill(0x170, sext(pageH), 14);
            setReg64(ctx, 5, bufWidth << 6);
            call(rdram, ctx, runtime, 0x1F9390u, {d}); // 64-bit product depth * buffer width in pixels
            const uint32_t rowBytes = static_cast<uint32_t>(reg64(ctx, 2) >> 3);
            if (bufWidth != prevWidth)
            {
                // another width: a new buffer after the pages the previous level's buffer used
                const uint32_t shift = (level - 1u) & 31u;
                const uint32_t pagesW = (static_cast<uint32_t>(width >> shift) - 1u + pageW) / pageW;
                const uint32_t pagesH = (static_cast<uint32_t>(height >> shift) - 1u + pageH) / pageH;
                g.st32(sizeAt, (blockEnd + ((pagesW * pagesH) << 11)) & ~0x7FFu);
            }
            const uint32_t end = g.ld32(sizeAt) + 0x3Fu;
            prevWidth = g.ld64(tbwAt + 8u * level);
            g.st32(sizeAt, end & ~0x3Fu);
            uint32_t table = 0;
            switch ((g.ld32(ext + 8u) >> 20) & 0x3Fu)
            {
            case 0x00: case 0x01: table = 0x6AAFA0u; break;
            case 0x02: table = 0x6AAFC0u; break;
            case 0x0A: table = 0x6AAFE0u; break;
            case 0x13: table = 0x6AB000u; break;
            case 0x14: table = 0x6AB020u; break;
            default: break;
            }
            if (table != 0)
                g.st64(tbpAt + 8u * level,
                       static_cast<uint32_t>(((g.ld32(sizeAt) >> 11) << 5) + g.ld32(table + ((end & 0x7C0u) >> 8) * 4u)));
            const uint32_t levelBytes = (levelH * rowBytes) >> 2;
            blockEnd = g.ld32(sizeAt);
            ++level;
            levelW >>= 1;
            levelH >>= 1;
            g.st32(sizeAt, (blockEnd + levelBytes + 0x3Fu) & ~0x3Fu);
        }
        // the level count (t5) kept around the call; with no level at all the count below comes out 64 and the
        // packet code reads that far into the frame
        spill(0x160, level, 13);
        call(rdram, ctx, runtime, 0x233228u,
             {g.ld32(raster + 0xCu), g.ld32(raster + 0x10u), (g.ld32(ext + 8u) >> 20) & 0x3Fu, tbpAt, tbwAt, offsetAt, sizeAt,
              clutAt});
        const uint32_t palBytes = g.ld32(palWAt) * g.ld32(palHAt) * g.ld32(palBpeAt);
        auto tbp = [&](uint32_t i) { return g.ld64(tbpAt + 8u * i) & 0x3FFFu; };
        auto tbw = [&](uint32_t i) { return g.ld64(tbwAt + 8u * i); };
        const uint64_t mip1 = tbp(1) | tbw(1) << 14 | tbp(2) << 20 | tbw(2) << 34 | tbp(3) << 40 | tbw(3) << 54;
        const uint64_t mip2 = tbp(4) | tbw(4) << 14 | tbp(5) << 20 | tbw(5) << 34 | tbp(6) << 40 | tbw(6) << 54;
        leftA3 = mip2;
        leftLayoutT0 = tbw(4) << 14;
        leftLayoutT1 = tbw(3) << 54;
        leftLayoutT2 = tbw(5) << 34;
        leftLayoutT3 = tbw(2) << 34;
        const uint32_t size = g.ld32(sizeAt);
        g.st32(ext + 0x28u, g.ld32(totalAt));
        g.st8(ext + 0x16u, static_cast<uint8_t>((level - 1u) << 2));
        g.st32(ext + 0x18u, static_cast<uint32_t>(mip1));
        g.st32(ext + 0x1Cu, static_cast<uint32_t>(mip1 >> 32));
        g.st32(ext + 0x20u, static_cast<uint32_t>(mip2));
        g.st32(ext + 0x24u, static_cast<uint32_t>(mip2 >> 32));
        g.st32(ext + 0x2Cu, palBytes);
        g.st32(ext + 0x30u, size);
        if (palBytes == 0)
            g.st32(ext + 0x10u, 0);
        else
        {
            const uint32_t clut = g.ld32(clutAt);
            g.st32(ext + 0x10u, clut);
            if ((clut << 6) == size) // the palette right at the end: one more page
                g.st32(ext + 0x30u, (clut << 6) + 0x800u);
        }
    }
    else
    {
        // one level in whole pages; MIPTBP1 / 2 fixed
        g.st32(ext + 0x24u, 0x400004u);
        g.st32(ext + 0x1Cu, 0x400004u);
        g.st32(ext + 0x20u, 0x4000u);
        g.st32(ext + 0x18u, 0x4000u);
        g.st32(ext + 0x28u, (g.ld32(raster + 0x10u) * stride + 0xFu) & ~0xFu);
        const uint32_t palW = g.ld32(palWAt), palH = g.ld32(palHAt);
        g.st8(ext + 0x16u, 0);
        g.st64(tbpAt, 0);
        const uint32_t palBytes = palW * palH * g.ld32(palBpeAt);
        g.st32(offsetAt, 0);
        const uint32_t pagesW = (g.ld32(raster + 0xCu) + pageW - 1u) / pageW;
        g.st64(tbwAt, static_cast<uint32_t>(pagesW * (pageW >> 6)));
        g.st32(ext + 0x2Cu, palBytes);
        const uint32_t pagesH = (g.ld32(raster + 0x10u) - 1u + pageH) / pageH;
        const uint32_t size = (pagesW * pagesH) << 11;
        g.st32(ext + 0x30u, size);
        if (palBytes == 0)
            g.st32(ext + 0x10u, 0);
        else if (ldi(raster + 0xCu) < static_cast<int32_t>(pagesW * pageW) ||
                 ldi(raster + 0x10u) < static_cast<int32_t>(pagesH * pageH))
            g.st32(ext + 0x10u, (size >> 6) - 4u); // in the unused corner of the last page
        else
        {
            const uint32_t pw = g.ld32(palWAt), ph = g.ld32(palHAt);
            const uint32_t palPages = (pw - 1u + palPageW) / palPageW * ((ph - 1u + palPageH) / palPageH);
            g.st32(ext + 0x10u, size >> 6);
            g.st32(ext + 0x30u, (size + (palPages << 11)) & ~0x7FFu);
        }
        leftA3 = sext(palBytes);
        leftLayoutT0 = sext(0xFFFFF800u);
        leftLayoutT1 = sext(pageW);
        leftLayoutT3 = palPageH;
    }
    g.st32(ext + 0x28u, (g.ld32(ext + 0x28u) + 0xFu) & ~0xFu);

    // the end for a raster with pixels set: originals copied; a raster with a packet points past its header
    auto pixelsDone = [&]() {
        g.st32(raster + 0x24u, g.ld32(raster + 4u));
        g.st32(raster + 0x30u, g.ld32(raster + 0x18u));
        if ((g.ld8(ext + 0x36u) & 1u) == 0 || (g.ld8(raster + 0x21u) & 0x80u))
            return succeed(gp - 0x6F04u);
        g.st32(raster + 4u, g.ld32(g.ld32(raster + 4u) + 4u) + 0x50u);
        return succeed(0x6B416Cu);
    };
    // no packet: allocate the pixels (and palette) and build the upload packets
    auto allocate = [&](uint8_t flags) {
        flags &= 0xBFu;
        g.st8(raster + 0x21u, flags);
        if (flags & 0x80u)
        {
            g.st32(raster + 4u, 0);
            g.st32(raster + 8u, 0);
            g.st32(raster + 0x18u, 0);
            return pixelsDone();
        }
        const uint32_t bytes = g.ld32(ext + 0x28u);
        argRegs(sext(bytes), leftA3, leftLayoutT0, leftLayoutT1, leftLayoutT2, leftLayoutT3);
        const uint32_t pixels = call(rdram, ctx, runtime, g.ld32(mallocHook), {bytes + g.ld32(ext + 0x2Cu), 0x30411u});
        g.st32(raster + 4u, pixels);
        if (pixels == 0)
            return fail(0x80000013u);
        if (g.ld32(ext + 0x2Cu) != 0)
            g.st32(raster + 8u, pixels + g.ld32(ext + 0x28u));
        if (g.ld32(raster + 0x14u) == 8u)
            g.st8(ext + 0x36u, g.ld8(ext + 0x36u) | 2u);
        call(rdram, ctx, runtime, 0x244FC8u, {raster}); // a1-t3 as the allocator call left them
        return pixelsDone();
    };
    if (g.ld32(gp - 0x7BC8u) != 0 || (g.ld8(raster + 0x21u) & 0x80u))
        return allocate(g.ld8(raster + 0x21u));
    if (!(static_cast<int32_t>(g.ld32(raster + 0x10u) * g.ld32(raster + 0xCu) * g.ld32(raster + 0x14u)) >> 7 < 0x7FFF))
        return allocate(0); // the game passes the compare result (0) as the flags byte

    // a small texture: one packet with everything
    g.st64(texclutAt, 0);
    auto psmNow = [&]() { return (g.ld32(ext + 8u) >> 20) & 0x3Fu; };
    auto cpsmNow = [&]() { return (g.ld32(ext + 0xCu) >> 19) & 0xFu; };
    uint64_t leftPacketT3 = leftLayoutT3;
    uint8_t f36 = g.ld8(ext + 0x36u) | 1u;
    g.st8(ext + 0x36u, f36);
    if (psmNow() == 0x13u)
    {
        // PSMT8 with a 32-bit palette: sent as PSMCT32 when the last level's buffer is 2 wide
        g.st8(ext + 0x36u, f36 | 2u);
        const uint32_t last = g.ld8(ext + 0x16u) >> 2;
        if (cpsmNow() == 0 && g.ld64(tbwAt + 8u * last) == 2u)
        {
            const uint64_t b = g.ld64(tbpAt + 8u * last);
            const uint32_t block = static_cast<uint32_t>((b & ~0x1Eull) | (b & 2u) << 2 | (b & 4u) >> 1 | (b & 8u) << 1 |
                                                         (b & 0x10u) >> 2);
            const uint32_t c = g.ld32(ext + 0x10u);
            const uint32_t clut = (c & 0xFFFFFFE1u) | (c & 2u) << 2 | (c & 4u) >> 1 | (c & 8u) << 1 | (c & 0x10u) >> 2;
            const uint32_t off = g.ld32(offsetAt + 4u * last);
            const uint32_t diff = clut - (block - ((off & 0x7FFu) >> 4) - ((off >> 17) & 0x3F8u));
            const uint32_t row = diff >> 3, col = (diff << 3) & 0x3Fu;
            if ((row << 3) < 0x800u)
                g.st64(texclutAt, static_cast<uint64_t>(row << 19 | col) << 32);
        }
    }
    if (psmNow() == 0x14u)
    {
        // PSMT4 with a 16-bit palette: sent as PSMCT16 when the last level's buffer is 2 wide
        g.st8(ext + 0x36u, g.ld8(ext + 0x36u) | 4u);
        if (cpsmNow() == 2u)
        {
            const uint32_t last = g.ld8(ext + 0x16u) >> 2;
            if (g.ld64(tbwAt + 8u * last) != 2u)
                g.st64(texclutAt, 0);
            else
            {
                const uint64_t b = g.ld64(tbpAt + 8u * last);
                const uint32_t c = g.ld32(ext + 0x10u);
                const uint32_t block = static_cast<uint32_t>((b & ~0x1Full) | (b & 1u) << 2 | (b & 2u) >> 1 | (b & 4u) << 1 |
                                                             (b & 8u) >> 2 | (b & 0x10u));
                const uint32_t clut = (c & 0xFFFFFFE0u) | (c & 1u) << 2 | (c & 2u) >> 1 | (c & 4u) << 1 | (c & 8u) >> 2 |
                                      (c & 0x10u);
                const uint32_t off = g.ld32(offsetAt + 4u * last);
                leftPacketT3 = sp + last * 4u;
                const uint32_t diff = clut - (block - ((off & 0x7FFu) >> 5) - ((off >> 18) & 0x1FCu));
                const uint32_t row = diff >> 2, col = (diff << 4) & 0x3Fu;
                g.st64(texclutAt, (row << 3) < 0x800u ? static_cast<uint64_t>(row << 19 | col) << 32 : 0u);
            }
        }
    }
    // the levels' GS sizes (at least the format's minimum transfer size)
    const uint32_t levels = (g.ld8(ext + 0x16u) >> 2) + 1u;
    const uint32_t psm = psmNow(), flags36 = g.ld8(ext + 0x36u);
    g.st32(ext + 0x28u, levels * 0x50u);
    call(rdram, ctx, runtime, 0x234408u, {psm, flags36, minWAt, minHAt});
    const uint64_t leftPacketT2 = reg64(ctx, 10); // 0x234408 leaves its second number there
    {
        int32_t lw = ldi(raster + 0xCu), lh = ldi(raster + 0x10u);
        const int32_t minW = ldi(minWAt), minH = ldi(minHAt);
        for (uint32_t n = levels; n != 0; --n)
        {
            const int32_t w = lw < minW ? minW : lw;
            const int32_t h = lh < minH ? minW : lh; // the game takes the minimum width here
            const uint32_t bytes = sra(static_cast<uint32_t>(w) * static_cast<uint32_t>(h) * g.ld32(raster + 0x14u), 3);
            g.st32(ext + 0x28u, g.ld32(ext + 0x28u) + ((bytes + 0xFu) & ~0xFu));
            lw >>= 1;
            lh >>= 1;
        }
    }
    if (g.ld32(ext + 0x2Cu) != 0)
    {
        uint32_t palH = g.ld32(palHAt);
        if (palH == 2u)
            palH = 3;
        g.st32(palHAt, palH);
        g.st32(ext + 0x2Cu, g.ld32(palWAt) * palH * g.ld32(palBpeAt) + 0x50u);
    }
    // DMA list room: 0x10 + 0x40 per buffer (each level at offset 0 starts one; the palette another)
    uint32_t listBytes = 0x10, buffers = 0;
    {
        const uint32_t n = (g.ld8(ext + 0x16u) >> 2) + 1u;
        for (uint32_t i = 0; i < n; ++i)
            if (g.ld32(offsetAt + 4u * i) == 0)
            {
                listBytes += 0x40u;
                ++buffers;
            }
    }
    const uint32_t dataBytes = g.ld32(ext + 0x28u), palBytes = g.ld32(ext + 0x2Cu);
    const uint64_t texclut = g.ld64(texclutAt);
    if (palBytes != 0)
    {
        listBytes += 0x40u;
        ++buffers;
    }
    uint32_t packetBytes;
    uint64_t leftA2;
    if (palBytes != 0 && texclut == 0)
    {
        packetBytes = listBytes + ((dataBytes + 0x7Fu) & ~0x7Fu) + 0x70u + ((palBytes + 0x3Fu) & ~0x3Fu);
        leftA2 = 0x730FC8u;
    }
    else
    {
        packetBytes = ((dataBytes + palBytes + 0x3Fu) & ~0x3Fu) + 0x70u + listBytes;
        leftA2 = texclut;
    }
    argRegs(leftA2, sext(g.ld32(minHAt)), sext(0xFFFFFFF0u), 0x730000u, leftPacketT2, leftPacketT3);
    g.st32(raster + 4u, call(rdram, ctx, runtime, g.ld32(mallocHook), {packetBytes, 0x30411u}));
    if (g.ld32(raster + 4u) == 0)
        return fail(0x80000013u);
    // header: buffer count, the data start (after 64 bytes per buffer, 128-aligned), the count again
    g.st32(g.ld32(raster + 4u), buffers);
    {
        const uint32_t p = g.ld32(raster + 4u);
        g.st32(p + 4u, (p + (buffers << 6) + 0x10u + 0x7Fu) & ~0x7Fu);
        g.st32(g.ld32(raster + 4u) + 8u, buffers);
    }
    if (g.ld32(ext + 0x2Cu) != 0 && g.ld64(texclutAt) == 0)
        g.st32(raster + 8u, ((g.ld32(raster + 4u) + listBytes + 0x70u) & ~0x7Fu) + ((g.ld32(ext + 0x28u) + 0x7Fu) & ~0x7Fu) + 0x50u);

    // per level: GIF tag (3 x A+D), TRXPOS / TRXREG / TRXDIR, an image GIF tag and room for the pixels in the data;
    // a DMA cnt tag (+ GIF tag, BITBLTBUF) and a ref tag to that data in the list for each new buffer, else the
    // previous ref tag grows by this level
    const uint64_t kGifAD3 = 0x1000000000000003ull, kGifAD1 = 0x1000000000000001ull, kAD = 0xE;
    const uint64_t kCntTag = 0x10000002u, kCntTagHi = 0x5000000200000000ull, kImage = 0x0800000000000000ull;
    uint32_t list = g.ld32(raster + 4u) + 0x10u, data = g.ld32(g.ld32(raster + 4u) + 4u);
    int32_t lw = ldi(raster + 0xCu), lh = ldi(raster + 0x10u);
    uint64_t r_a2 = 0, r_a3 = 0, r_t0 = 0, r_t1 = 0; // what the last level leaves in a2 / a3 / t0 / t1
    auto halved = [&]() {
        const uint8_t f = g.ld8(ext + 0x36u);
        return ((f & 2u) && psmNow() == 0x13u) || ((f & 4u) && psmNow() == 0x14u);
    };
    for (uint32_t level = 0;; )
    {
        const int32_t minW = ldi(minWAt), minH = ldi(minHAt);
        sq(data, kGifAD3, kAD);
        data += 0x10u;
        const int32_t w = lw < minW ? minW : lw, h = lh < minH ? minH : lh;
        const uint32_t offsetWord = offsetAt + 4u * level;
        const uint64_t trxpos = halved() ? static_cast<uint64_t>(g.ld32(offsetWord) & 0xFFFEFFFEu) << 31
                                         : static_cast<uint64_t>(g.ld32(offsetWord)) << 32;
        sq(data, trxpos, 0x51);
        data += 0x10u;
        const uint64_t trxreg = halved() ? sext(static_cast<uint32_t>(w >> 1)) | static_cast<uint64_t>(static_cast<uint32_t>(h >> 1)) << 32
                                         : sext(static_cast<uint32_t>(w)) | static_cast<uint64_t>(static_cast<uint32_t>(h)) << 32;
        sq(data, trxreg, 0x52);
        data += 0x10u;
        sq(data, 0, 0x53);
        data += 0x10u;
        const uint32_t qwords = sra(sra(static_cast<uint32_t>(w) * static_cast<uint32_t>(h) * g.ld32(raster + 0x14u), 3) + 0xFu, 4);
        const uint64_t imageTag = sext(qwords) | kImage;
        sq(data, imageTag, 0);
        const uint32_t qwc = qwords & 0x7FFFu;
        data += 0x10u;
        const uint32_t tagQwc = qwc + 5u;
        if (g.ld32(offsetWord) == 0)
        {
            sq(list, kCntTag, kCntTagHi);
            list += 0x10u;
            sq(list, kGifAD1, kAD);
            list += 0x10u;
            const uint64_t tbp = g.ld64(tbpAt + 8u * level), tbw = g.ld64(tbwAt + 8u * level);
            uint64_t bitblt;
            if ((g.ld8(ext + 0x36u) & 2u) && psmNow() == 0x13u) // PSMT8 as PSMCT32, half the width
                bitblt = (tbw & 0x3Eu) << 15 | tbp << 32 | (tbw & 0x3Eu) << 47;
            else if ((g.ld8(ext + 0x36u) & 4u) && psmNow() == 0x14u) // PSMT4 as PSMCT16
                bitblt = (tbw & 0x3Eu) << 15 | tbp << 32 | 0x2000000u | (tbw & 0x3Eu) << 47 | 0x0200000000000000ull;
            else
            {
                const uint64_t p = psmNow();
                bitblt = tbw << 16 | p << 24 | tbp << 32 | tbw << 48 | p << 56;
            }
            sq(list, bitblt, 0x50);
            list += 0x10u;
            const uint64_t ref = (tagQwc | 0x30000000u) | static_cast<uint64_t>(data - 0x50u) << 32;
            const uint64_t direct = static_cast<uint64_t>(tagQwc | 0x50000000u) << 32;
            sq(list, ref, direct);
            list += 0x10u;
            r_a2 = 0x30000000u;
            r_a3 = ref;
            r_t0 = ref;
            r_t1 = direct;
        }
        else
        {
            const uint32_t refQwc = g.ld16(list - 0x10u) + tagQwc, directQwc = g.ld16(list - 4u) + tagQwc;
            g.st32(list - 0x10u, refQwc | 0x30000000u);
            g.st32(list - 4u, directQwc | 0x50000000u);
            r_a2 = 0x50000000u;
            r_a3 = imageTag;
            r_t0 = directQwc | 0x50000000u;
            r_t1 = 0x53;
        }
        data += qwc << 4;
        ++level;
        const int32_t last = g.ld8(ext + 0x16u) >> 2;
        lw >>= 1;
        lh >>= 1;
        if (last < static_cast<int32_t>(level))
            break;
    }
    uint32_t cacheEnd;
    if (g.ld32(ext + 0x2Cu) != 0)
    {
        // the palette: its transfer in front of it, then sent with the last level's buffer (texclut set) or alone
        if (g.ld64(texclutAt) != 0)
            g.st32(raster + 8u, data + 0x50u);
        const uint32_t palW = g.ld32(palWAt), palH = g.ld32(palHAt);
        const uint32_t pal = g.ld32(raster + 8u);
        sq(pal - 0x40u, g.ld64(texclutAt), 0x51);
        sq(pal - 0x30u, sext(palW) | static_cast<uint64_t>(palH) << 32, 0x52);
        sq(pal - 0x20u, 0, 0x53);
        sq(pal - 0x50u, kGifAD3, kAD);
        const uint32_t qwords = sra(palW * palH * g.ld32(palBpeAt), 4);
        sq(pal - 0x10u, sext(qwords) | kImage, 0);
        const uint32_t tagQwc = (qwords & 0x7FFFu) + 5u;
        sq(list, kCntTag, kCntTagHi);
        list += 0x10u;
        sq(list, kGifAD1, kAD);
        list += 0x10u;
        r_a2 = sext(palW);
        if (g.ld64(texclutAt) != 0)
        {
            const uint64_t lo = g.ld64((list - 0x40u) & ~0xFu), hi = g.ld64(((list - 0x40u) & ~0xFu) + 8u);
            sq(list, lo, hi); // the last level's BITBLTBUF again
            list += 0x10u;
            if ((g.ld8(raster + 0x21u) & 0x40u) == 0)
            {
                // into the last level's ref tag: one buffer less
                const uint32_t p = g.ld32(raster + 4u);
                g.st32(p, g.ld32(p) - 1u);
                const uint32_t refQwc = g.ld16(list - 0x40u) + tagQwc, directQwc = g.ld16(list - 0x34u) + tagQwc;
                g.st32(list - 0x40u, refQwc | 0x30000000u);
                g.st32(list - 0x34u, directQwc | 0x50000000u);
                r_a2 = 0x30000000u;
            }
        }
        else
        {
            const uint64_t cpsm = cpsmNow();
            const uint64_t bitblt = cpsm << 24 | static_cast<uint64_t>(g.ld32(ext + 0x10u)) << 32 | 0x10000u | cpsm << 56 |
                                    0x0001000000000000ull;
            sq(list, bitblt, 0x50);
            list += 0x10u;
            r_a2 = 0x0001000000000000ull;
        }
        const uint64_t id = (g.ld8(raster + 0x21u) & 0x40u) ? 0x10000000u : 0x30000000u; // cnt / ref
        const uint64_t tag = (tagQwc | id) | static_cast<uint64_t>(pal - 0x50u) << 32;
        const uint64_t direct = static_cast<uint64_t>(tagQwc | 0x50000000u) << 32;
        sq(list, tag, direct);
        r_a3 = tag;
        r_t0 = tag;
        r_t1 = direct;
        data = pal;
    }
    if (g.ld32(raster + 8u) != 0)
    {
        cacheEnd = g.ld32(ext + 0x2Cu) + g.ld32(raster + 8u) + 0x2Fu;
        argRegs(r_a2, r_a3, r_t0, r_t1, sext(data), sext(list));
    }
    else
    {
        cacheEnd = ((g.ld32(raster + 4u) + listBytes + 0x70u) & ~0x7Fu) + ((g.ld32(ext + 0x28u) + 0x7Fu) & ~0x7Fu);
        argRegs(sext(0xFFFFFF80u), r_a3, r_t0, r_t1, sext(data), sext(list));
    }
    call(rdram, ctx, runtime, 0x321B90u, {g.ld32(raster + 4u), cacheEnd}); // flush the packet from the data cache
    return pixelsDone();
}
} // namespace fn_002344a0

// ===== 0x235C70 RasterSubRaster235C70 (was 00235c70_RasterSubRaster235C70.cpp) =====
// 0x235C70 RasterSubRaster235C70(raster, parent) (the PS2 driver's sub-raster: raster becomes a window into parent,
// at its +0x1C / +0x1E x / y and +0xC / +0x10 size). The records are at + *(0x6B416C).
//   - A texture (type 4) takes parent's swizzle bit (record +0x36 bit 1; bit 0 cleared).
//   - With that bit set the window must start on a swizzle block (x & 0x15 and y & 7 zero) or it returns 0, and the
//     raster keeps bit 1.
//   - Format (+0x23), stride (+0x18) and depth (+0x14) come from parent. A camera-texture window (raster type 5 on
//     a camera parent, type 2) becomes type 5 | 0x80: x moves down to a multiple of 64 and y to a multiple of
//     0x140 / (stride >> 8) (the width / height growing by the same), each size not a power of two is rounded down
//     to its top bit and doubled, and a window running past parent's edge is cut (when the overrun is less than the
//     offset). Its record then gets TEX0 low (TBP0 from y * (stride >> 8) + (x & 0xFFF) / 2, TBW and PSM from the
//     word at gp - 0x7BA8 bits 16 / 24, TW / TH from the sizes' top bits), TEX0 high (TH's high bits) and no levels.
//     Any other raster takes parent's type byte.
//   - The pixels are the top raster's (parent + 0) plus y * stride + x * ((depth + 3) / 4) / 2; +8 from the top
//     raster, and the level view (+0x24 pixels, +0x28 / +0x2C size, +0x30 stride) is set to match. Returns 1.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00235c70 {
PS2X_DECOMP(0x235C70, RasterSubRaster235C70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    static const uint32_t kSave[3] = {0x30, 0x20, 0x10}; // s0-s2
    for (int i = 0; i < 3; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 3; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    // the s registers as the game keeps them: callees save them where later stack reads can see them
    auto s = [&](int n, uint32_t v) { setReg64(ctx, 16 + n, sext(v)); };
    const uint32_t raster = reg(ctx, 4), parent = reg(ctx, 5);
    setReg64(ctx, 16, reg64(ctx, 5));
    setReg64(ctx, 17, reg64(ctx, 4));
    const uint32_t offset = g.ld32(0x6B416Cu);
    const uint32_t record = raster + offset, parentRecord = parent + offset;
    const uint32_t top = g.ld32(parent);
    s(2, top);
    auto ld16s = [&](uint32_t a) { return static_cast<int32_t>(static_cast<int16_t>(g.ld16(a))); };
    auto highestBit = [&](uint32_t x) { return call(rdram, ctx, runtime, 0x230310u, {x}); };

    if ((g.ld8(raster + 0x20u) & 7u) == 4u)
    {
        const uint8_t flags = g.ld8(record + 0x36u) & 0xFEu;
        g.st8(record + 0x36u, flags);
        g.st8(record + 0x36u, (g.ld8(parentRecord + 0x36u) & 2u) ? static_cast<uint8_t>(flags | 2u) : static_cast<uint8_t>(flags & 0xFDu));
    }
    if ((g.ld8(parentRecord + 0x36u) & 2u) != 0)
    {
        if ((g.ld32(raster + 0x1Cu) & 0x70015u) != 0) // not on a swizzle block
            return finish(0);
        g.st8(record + 0x36u, g.ld8(record + 0x36u) | 2u);
    }
    g.st8(raster + 0x23u, g.ld8(parent + 0x23u));
    g.st32(raster + 0x18u, g.ld32(parent + 0x18u));
    g.st32(raster + 0x14u, g.ld32(parent + 0x14u));
    const uint8_t parentType = g.ld8(parent + 0x20u);
    if ((parentType & 7u) == 2u && (g.ld8(raster + 0x20u) & 7u) == 5u)
    {
        // x down to a multiple of 64
        const uint32_t x = g.ld16(raster + 0x1Cu), dx = x & 0x3Fu;
        g.st8(raster + 0x20u, static_cast<uint8_t>(parentType | 0x80u));
        g.st32(raster + 0xCu, g.ld32(raster + 0xCu) + dx);
        g.st16(raster + 0x1Cu, static_cast<uint16_t>(x - dx));
        auto roundSize = [&](uint32_t at) // a size that is not a power of two: its top bit, doubled
        {
            const uint32_t bit = highestBit(g.ld32(at));
            const uint32_t size = g.ld32(at), rest = size & ((1u << (bit & 31u)) - 1u);
            if (rest != 0)
                g.st32(at, (size - rest) << 1);
        };
        auto cut = [&](uint32_t posAt, uint32_t sizeAt, uint32_t parentSizeAt) // a window past parent's edge
        {
            const int32_t pos = ld16s(posAt);
            const int32_t over = static_cast<int32_t>(static_cast<uint32_t>(pos) + g.ld32(sizeAt) - g.ld32(parentSizeAt));
            if (over > 0 && over < pos)
                g.st16(posAt, static_cast<uint16_t>(g.ld16(posAt) - static_cast<uint32_t>(over)));
        };
        roundSize(raster + 0xCu);
        cut(raster + 0x1Cu, raster + 0xCu, parent + 0xCu);
        // y down to a multiple of 0x140 / (stride >> 8)
        const int32_t strideHi = static_cast<int32_t>(g.ld32(parent + 0x18u)) >> 8;
        const uint32_t dy = static_cast<uint32_t>(ld16s(raster + 0x1Eu)) & static_cast<uint32_t>(0x140 / strideHi - 1);
        g.st16(raster + 0x1Eu, static_cast<uint16_t>(g.ld16(raster + 0x1Eu) - dy));
        g.st32(raster + 0x10u, g.ld32(raster + 0x10u) + dy);
        roundSize(raster + 0x10u);
        cut(raster + 0x1Eu, raster + 0x10u, parent + 0x10u);

        // the record's TEX0
        const int32_t rowsHi = ld16s(raster + 0x1Eu) * (static_cast<int32_t>(g.ld32(parent + 0x18u)) >> 8);
        s(0, record);
        const uint32_t gp = reg(ctx, 28);
        uint32_t tex0 = static_cast<uint32_t>(rowsHi + static_cast<int32_t>((g.ld16(raster + 0x1Cu) & 0xFFFu) >> 1)) & 0x1FFu;
        g.st32(record + 8u, tex0);
        tex0 |= (static_cast<uint32_t>(static_cast<int64_t>(ld<uint64_t>(rdram, gp - 0x7BA8u)) >> 16) & 0x3Fu) << 14;
        g.st32(record + 8u, tex0);
        tex0 |= (static_cast<uint32_t>(static_cast<int64_t>(ld<uint64_t>(rdram, gp - 0x7BA8u)) >> 24) & 0x3Fu) << 20;
        g.st32(record + 8u, tex0);
        const uint32_t tw = highestBit(g.ld32(raster + 0xCu));
        g.st32(record + 0xCu, 0);
        g.st32(record + 8u, g.ld32(record + 8u) | ((tw & 0xFu) << 26));
        const uint32_t th = highestBit(g.ld32(raster + 0x10u));
        g.st32(record + 8u, g.ld32(record + 8u) | (th << 30));
        const uint32_t th2 = highestBit(g.ld32(raster + 0x10u));
        g.st8(record + 0x16u, 0);
        g.st32(record + 0xCu, g.ld32(record + 0xCu) | static_cast<uint32_t>(static_cast<int32_t>(th2 & 0xFu) >> 2));
    }
    else
        g.st8(raster + 0x20u, parentType);

    // the window into the top raster's pixels
    const int32_t bytesX = (static_cast<int32_t>(g.ld32(top + 0x14u)) + 3) >> 2;
    const uint32_t pixels = g.ld32(top + 4u) + g.ld32(top + 0x18u) * static_cast<uint32_t>(ld16s(raster + 0x1Eu)) +
                            static_cast<uint32_t>((ld16s(raster + 0x1Cu) * bytesX) >> 1);
    g.st32(raster + 4u, pixels);
    g.st32(raster + 0x30u, g.ld32(raster + 0x18u));
    g.st32(raster + 8u, g.ld32(top + 8u));
    g.st32(raster + 0x24u, pixels);
    g.st32(raster + 0x28u, g.ld32(raster + 0xCu));
    g.st32(raster + 0x2Cu, g.ld32(raster + 0x10u));
    finish(1);
}
} // namespace fn_00235c70

// ===== 0x235FA8 RasterDestroy235FA8 (was 00235fa8_RasterDestroy235FA8.cpp) =====
// 0x235FA8 RasterDestroy235FA8(unused, raster) (the PS2 driver's raster destructor). The record is at
// raster + *(0x6B416C).
//   - A raster with a queue slot (record +0x17) gives it up (0x247148 ClaimQueueSlot(raster, 0)); then
//     0x246F40 ReleaseQueueSlot(raster).
//   - A sub-raster (+0x21 bit 7) owns nothing: return 1.
//   - Else it waits (0x22E120, twice a turn) while the GS still uses it (record +0 above 0), clears that count,
//     and frees (the memory hook at 0x730FC8 + 0x10C) its pixels (+0x24), the record's packet (+0x38) and its
//     seven level packets (+0x3C...), clearing each. If the count came back nonzero by then (a free that used the
//     raster again), it only clears those pointers. Returns 1.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00235fa8 {
PS2X_DECOMP(0x235FA8, RasterDestroy235FA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    static const uint32_t kSave[3] = {0x30, 0x20, 0x10}; // s0-s2
    for (int i = 0; i < 3; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&]()
    {
        for (int i = 0; i < 3; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 2, 1);
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t freeHook = 0x730FC8u + 0x10Cu;
    const uint32_t raster = reg(ctx, 5);
    setReg64(ctx, 17, reg64(ctx, 5)); // s1 (callees save it)
    if (g.ld8(raster + g.ld32(0x6B416Cu) + 0x17u) != 0)
    {
        call(rdram, ctx, runtime, 0x247148u, {raster, 0u});
    }
    call(rdram, ctx, runtime, 0x246F40u, {raster});
    if ((g.ld8(raster + 0x21u) & 0x80u) != 0)
        return finish();

    const uint32_t record = raster + g.ld32(0x6B416Cu);
    setReg64(ctx, 16, sext(record)); // s0
    while (static_cast<int32_t>(g.ld32(record)) > 0) // the GS still draws from it
    {
        call(rdram, ctx, runtime, 0x22E120u, {});
        call(rdram, ctx, runtime, 0x22E120u, {});
    }
    g.st32(record, 0);
    if (const uint32_t pixels = g.ld32(raster + 0x24u); pixels != 0)
        call(rdram, ctx, runtime, g.ld32(freeHook), {pixels});
    if (g.ld32(record) == 0)
    {
        if (const uint32_t packet = g.ld32(record + 0x38u); packet != 0)
        {
            call(rdram, ctx, runtime, g.ld32(freeHook), {packet});
            g.st32(record + 0x38u, 0);
        }
        setReg64(ctx, 18, sext(0x730FC8u)); // s2
        for (int32_t left = 6; left >= 0; --left) // the seven level packets
        {
            const uint32_t at = record + 0x3Cu + 4u * static_cast<uint32_t>(6 - left);
            setReg64(ctx, 16, sext(at));
            setReg64(ctx, 17, sext(static_cast<uint32_t>(left - 1)));
            if (const uint32_t packet = g.ld32(at); packet != 0)
            {
                call(rdram, ctx, runtime, g.ld32(freeHook), {packet});
                g.st32(at, 0);
            }
        }
    }
    else // the count came back: only forget the packets
    {
        if (g.ld32(record + 0x38u) != 0)
            g.st32(record + 0x38u, 0);
        for (uint32_t i = 0; i < 7; ++i)
            if (g.ld32(record + 0x3Cu + 4u * i) != 0)
                g.st32(record + 0x3Cu + 4u * i, 0);
    }
    finish();
}
} // namespace fn_00235fa8

// ===== 0x2360F8 SwizzleRows8Bit2360F8 (was 002360f8_SwizzleRows8Bit2360F8.cpp) =====
// 0x2360F8 SwizzleRows8Bit2360F8(image) (texture upload helper, the 8-bit sibling of 0x236340): reorders an 8-bit image
// in place, four rows at a time, for the GS memory layout. image: +0x04 pixels, +0x0C row bytes (w), +0x10 rows (h),
// +0x18 stride. For each group of rows r..r+3 and each 16-byte column c: the 32 bytes at 2c of row r and of row r + 2
// (lq, so 16-byte aligned) go to a 64-byte temp (sp + 0x1000); then each byte n of the temp goes to row idx >> 4,
// byte c + (idx & 0xF) of a 4 x 0x400-byte stack buffer, where idx is n's bits shuffled (bit 0 <- 2, 1 <- 3, 2 <- 4,
// 3 <- 1, 4 <- 5) xor (n bit 0) << 5 xor (n bit 0, inverted for rows with bit 2 set) << 2. Last, w bytes of each
// buffer row are copied back to rows r..r+3 (sq). Nothing stops a w over 0x400 from running past the buffer.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002360f8 {
PS2X_DECOMP(0x2360F8, SwizzleRows8Bit2360F8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x1080);
    auto sq = [&](uint32_t a, const uint64_t q[2]) { st<uint64_t>(rdram, a & ~15u, q[0]); st<uint64_t>(rdram, (a & ~15u) + 8u, q[1]); };
    auto lq = [&](uint32_t a, uint64_t q[2]) { q[0] = ld<uint64_t>(rdram, a & ~15u); q[1] = ld<uint64_t>(rdram, (a & ~15u) + 8u); };
    auto saveQ = [&](uint32_t at, int r) { std::memcpy(&rdram[frame.at(at)], &ctx->r[r], 16); };
    auto loadQ = [&](uint32_t at, int r) { std::memcpy(&ctx->r[r], &rdram[frame.at(at)], 16); };
    saveQ(0x1070, 16);
    saveQ(0x1060, 17);
    saveQ(0x1050, 18);
    saveQ(0x1040, 19);

    const uint32_t image = reg(ctx, 4);
    const uint32_t sp = frame.at(0);
    const uint32_t temp = sp + 0x1000u;
    auto width = [&]() { return static_cast<int32_t>(g.ld32(image + 0x0Cu)); };
    auto height = [&]() { return static_cast<int32_t>(g.ld32(image + 0x10u)); };
    auto rowAt = [&](int32_t row) // base + row * stride (mult keeps the low 32 bits)
    {
        return g.ld32(image + 0x04u) + static_cast<uint32_t>(row) * g.ld32(image + 0x18u);
    };

    int32_t h = height();
    uint64_t v0 = static_cast<uint64_t>(static_cast<int64_t>(h));
    for (int32_t row = 0; row < h; row += 4)
    {
        const int32_t w = width();
        if (w > 0)
        {
            const bool odd = (row & 4) != 0;
            const uint32_t row0 = rowAt(row), row2 = rowAt(row + 2);
            for (int32_t col = 0; col < w; col += 0x10)
            {
                const uint32_t src0 = row0 + static_cast<uint32_t>(col) * 2u;
                const uint32_t src2 = row2 + static_cast<uint32_t>(col) * 2u;
                uint64_t q[2];
                lq(src0, q);
                sq(temp, q);
                lq(src0 + 0x10u, q);
                sq(temp + 0x10u, q);
                lq(src2, q);
                sq(temp + 0x20u, q);
                lq(src2 + 0x10u, q);
                sq(temp + 0x30u, q);
                for (uint32_t n = 0; n < 0x40; ++n)
                {
                    const uint32_t shuffled = ((n & 2u) << 2) | ((n & 4u) >> 2) | ((n & 8u) >> 2) | ((n & 0x10u) >> 2) |
                                              ((n & 0x20u) >> 1);
                    const uint32_t low = n & 1u;
                    // the "inverted" bit comes from ~n, which at n's bit 0 is the same as low ^ 1
                    const uint32_t idx = shuffled ^ ((low << 5) | ((odd ? low ^ 1u : low) << 2));
                    const uint32_t at = sp + static_cast<uint32_t>(col) + (idx & 0xFu) + ((idx >> 4) << 10);
                    g.st8(at, g.ld8(temp + n));
                }
            }
        }
        for (int32_t k = 0; k < 4; ++k) // the buffer back to rows row..row+3
            for (int32_t col = 0; col < width(); col += 0x10)
            {
                uint64_t q[2];
                lq(sp + (static_cast<uint32_t>(k) << 10) + static_cast<uint32_t>(col), q);
                sq(rowAt(row + k) + static_cast<uint32_t>(col), q);
            }
        h = height();
        v0 = 0; // slt: row + 4 < h is false on the way out
    }
    loadQ(0x1070, 16);
    loadQ(0x1060, 17);
    loadQ(0x1050, 18);
    loadQ(0x1040, 19);
    setReg64(ctx, 2, v0);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002360f8

// ===== 0x236340 SwizzleRows4Bit236340 (was 00236340_SwizzleRows4Bit236340.cpp) =====
// 0x236340 SwizzleRows4Bit236340(image) (texture upload helper): reorders a 4-bit image in place, four rows at a time,
// for the GS memory layout. image: +0x04 pixels, +0x0C row bytes (w), +0x10 rows (h), +0x18 stride. For each group of
// rows r..r+3 and each 32-byte column c: the 32 bytes of row r and the 32 of row r + 2 at c (lq, so 16-byte aligned)
// go to a 64-byte temp (sp + 0x800); the 4 x 16 bytes at c / 2 in a 4 x 0x200-byte stack buffer are cleared; then
// each of the 128 nibbles n of the temp goes to buffer row idx >> 5, byte (c + (idx & 0x1F)) >> 1, low nibble when idx
// is even, high when odd, where idx is n's bits shuffled (bit 0 <- 2, 1 <- 3, 2 <- 4, 3 <- 1, 4 <- 5, 5 <- 6) xor
// (n bit 0) << 6 xor (n bit 0, inverted for rows with bit 2 set) << 2. The nibble taken is the low one of temp byte
// n / 2 for even nibble steps, the high one for odd. Last, w / 2 bytes of each buffer row are copied back to rows r..r+3
// (sq). Nothing stops a wide w from running past the buffer into the temp and the saved registers; that is copied too.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00236340 {
PS2X_DECOMP(0x236340, SwizzleRows4Bit236340, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x880);
    auto sq = [&](uint32_t a, const uint64_t q[2]) { st<uint64_t>(rdram, a & ~15u, q[0]); st<uint64_t>(rdram, (a & ~15u) + 8u, q[1]); };
    auto lq = [&](uint32_t a, uint64_t q[2]) { q[0] = ld<uint64_t>(rdram, a & ~15u); q[1] = ld<uint64_t>(rdram, (a & ~15u) + 8u); };
    auto saveQ = [&](uint32_t at, int r) { std::memcpy(&rdram[frame.at(at)], &ctx->r[r], 16); };
    auto loadQ = [&](uint32_t at, int r) { std::memcpy(&ctx->r[r], &rdram[frame.at(at)], 16); };
    saveQ(0x870, 16);
    saveQ(0x860, 17);
    saveQ(0x850, 18);
    saveQ(0x840, 19);

    const uint32_t image = reg(ctx, 4);
    const uint32_t sp = frame.at(0);
    const uint32_t temp = sp + 0x800u;
    auto width = [&]() { return static_cast<int32_t>(g.ld32(image + 0x0Cu)); };
    auto height = [&]() { return static_cast<int32_t>(g.ld32(image + 0x10u)); };
    auto rowAt = [&](int32_t row) // base + row * stride (mult keeps the low 32 bits)
    {
        return g.ld32(image + 0x04u) + static_cast<uint32_t>(row) * g.ld32(image + 0x18u);
    };

    int32_t h = height();
    uint64_t v0 = static_cast<uint64_t>(static_cast<int64_t>(h));
    for (int32_t row = 0; row < h; row += 4)
    {
        if (width() > 0)
        {
            const uint32_t row0 = rowAt(row), row2 = rowAt(row + 2);
            const bool odd = (row & 4) != 0;
            for (int32_t col = 0; col < width(); col += 0x20)
            {
                uint64_t q[2];
                lq(row0 + static_cast<uint32_t>(col), q);
                sq(temp, q);
                lq(row0 + static_cast<uint32_t>(col) + 0x10u, q);
                sq(temp + 0x10u, q);
                lq(row2 + static_cast<uint32_t>(col), q);
                sq(temp + 0x20u, q);
                lq(row2 + static_cast<uint32_t>(col) + 0x10u, q);
                sq(temp + 0x30u, q);
                const uint32_t clear = sp + static_cast<uint32_t>(col >> 1);
                for (uint32_t o : {0x608u, 0x000u, 0x008u, 0x200u, 0x208u, 0x400u, 0x408u, 0x600u})
                    st<uint64_t>(rdram, clear + o, 0);
                for (uint32_t n = 0; n < 0x80; ++n)
                {
                    const uint32_t step = n & 0x1Fu; // the nibble step inside each 32-step group
                    const uint32_t shuffled = ((n & 2u) << 2) | ((n & 0x20u) >> 1) | ((n & 4u) >> 2) | ((n & 8u) >> 2) |
                                              ((n & 0x10u) >> 2) | ((n & 0x40u) >> 1);
                    const uint32_t low = n & 1u;
                    const uint32_t idx = shuffled ^ ((low << 6) | ((odd ? low ^ 1u : low) << 2));
                    const uint32_t at = sp + (static_cast<uint32_t>(col + static_cast<int32_t>(idx & 0x1Fu) +
                                                                    static_cast<int32_t>((idx >> 5) << 10)) >> 1);
                    const uint8_t old = g.ld8(at);
                    const uint8_t src = g.ld8(temp + (n >> 1));
                    uint8_t nibble;
                    if (idx & 1u)
                        nibble = (step & 1u) ? static_cast<uint8_t>(src & 0xF0u) : static_cast<uint8_t>((src & 0xFu) << 4);
                    else
                        nibble = (step & 1u) ? static_cast<uint8_t>(src >> 4) : static_cast<uint8_t>(src & 0xFu);
                    g.st8(at, static_cast<uint8_t>(old | nibble));
                }
            }
        }
        for (int32_t k = 0; k < 4; ++k) // the buffer back to rows row..row+3
            for (int32_t col = 0; col < (width() >> 1); col += 0x10)
            {
                uint64_t q[2];
                lq(sp + (static_cast<uint32_t>(k) << 9) + static_cast<uint32_t>(col), q);
                sq(rowAt(row + k) + static_cast<uint32_t>(col), q);
            }
        h = height();
        v0 = 0; // slt: row + 4 < h is false on the way out
    }
    loadQ(0x870, 16);
    loadQ(0x860, 17);
    loadQ(0x850, 18);
    loadQ(0x840, 19);
    setReg64(ctx, 2, v0);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00236340

// ===== 0x236650 SwizzlePixels8_236650 (was 00236650_SwizzlePixels8_236650.cpp) =====
// 0x236650 SwizzlePixels8_236650(raster): reorders an 8-bit raster's pixels in place into the GS 8-bit block order
// (+0x4 pixels, +0xC width in bytes, +0x10 height, +0x18 stride). Four rows at a time are copied into a stack buffer
// (rows 0x400 apart, whole quadwords: lq/sq ignore the low 4 address bits), then each 16-pixel column becomes 64
// shuffled bytes, written back as 32 bytes into row 0 and 32 bytes into row 2 of the group at twice the column offset.
// Rows past the height are read when the height is not a multiple of 4, as in the game.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00236650 {
PS2X_DECOMP(0x236650, SwizzlePixels8_236650, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x1070);
    std::memcpy(mem(rdram, frame.at(0x1060)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x1050)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x1040)), &ctx->r[18], 16);
    const uint32_t raster = arg(ctx, 0);
    const uint32_t buffer = frame.at(0), block = frame.at(0x1000);

    // lq/sq: a whole aligned quadword
    auto copyQuad = [&](uint32_t to, uint32_t from)
    {
        from &= ~0xFu;
        to &= ~0xFu;
        const uint64_t lo = g.ld64(from), hi = g.ld64(from + 8u);
        g.st64(to, lo);
        g.st64(to + 8u, hi);
    };
    auto rowAddress = [&](int32_t row)
    {
        return g.ld32(raster + 4u) + static_cast<uint32_t>(row) * g.ld32(raster + 0x18u);
    };

    int32_t height = static_cast<int32_t>(g.ld32(raster + 0x10u));
    if (height <= 0)
        return ret(ctx, static_cast<uint32_t>(height));
    for (int32_t row = 0; row < static_cast<int32_t>(g.ld32(raster + 0x10u)); row += 4)
    {
        const int32_t width = static_cast<int32_t>(g.ld32(raster + 0xCu));
        for (int32_t line = 0; line < 4; ++line)
            for (int32_t x = 0; width > 0 && x < width; x += 0x10)
                copyQuad(buffer + (static_cast<uint32_t>(line) << 10) + x, rowAddress(row + line) + x);

        for (int32_t column = 0; column < static_cast<int32_t>(g.ld32(raster + 0xCu)); column += 0x10)
        {
            for (uint32_t i = 0; i < 0x40u; ++i)
            {
                uint32_t index = ((i & 2u) << 2) | ((i & 4u) >> 2) | ((i & 8u) >> 2) | ((i & 0x10u) >> 2) | ((i & 0x20u) >> 1);
                if (row & 4)
                    index ^= ((i & 1u) << 5) | ((~i & 1u) << 2);
                else
                    index ^= ((i & 1u) << 5) | ((i & 1u) << 2);
                g.st8(block + i, g.ld8(buffer + column + (index & 0xFu) + ((index >> 4) << 10)));
            }
            const uint32_t to = static_cast<uint32_t>(column) * 2u;
            copyQuad(rowAddress(row) + to, block);
            copyQuad(rowAddress(row) + to + 0x10u, block + 0x10u);
            copyQuad(rowAddress(row + 2) + to, block + 0x20u);
            copyQuad(rowAddress(row + 2) + to + 0x10u, block + 0x30u);
        }
    }
    return ret(ctx, 0);
}
} // namespace fn_00236650

// ===== 0x2368B8 UnswizzleRows4Bit2368B8 (was 002368b8_UnswizzleRows4Bit2368B8.cpp) =====
// 0x2368B8 UnswizzleRows4Bit2368B8(image) (texture helper, the inverse of 0x236340): puts a 4-bit image that is in
// the GS memory order back into plain rows, in place, four rows at a time. image: +0x04 pixels, +0x0C row bytes (w),
// +0x10 rows (h), +0x18 stride. For each group of rows r..r+3, w / 2 bytes of each row are copied (lq / sq) into a
// 4 x 0x200-byte stack buffer. Then for each 32-byte column c, each of the 128 nibbles n of a 64-byte temp
// (sp + 0x800) is fetched from buffer row idx >> 5, byte (c + (idx & 0x1F)) >> 1 (low nibble when idx is even, high
// when odd), idx being n's bits shuffled as in 0x236340 (bit 0 <- 2, 1 <- 3, 2 <- 4, 3 <- 1, 4 <- 5, 5 <- 6) xor
// (n bit 0) << 6 xor (n bit 0, inverted for rows with bit 2 set) << 2. Even nibbles set their temp byte, odd ones
// add the high half. The temp's 32 + 32 bytes go back to rows r and r + 2 at c. Nothing stops a wide w from running
// past the buffer into the temp and the saved s0 / s1; those come back from the stack as they then are.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002368b8 {
PS2X_DECOMP(0x2368B8, UnswizzleRows4Bit2368B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x860);
    auto sq = [&](uint32_t a, const uint64_t q[2]) { st<uint64_t>(rdram, a & ~15u, q[0]); st<uint64_t>(rdram, (a & ~15u) + 8u, q[1]); };
    auto lq = [&](uint32_t a, uint64_t q[2]) { q[0] = ld<uint64_t>(rdram, a & ~15u); q[1] = ld<uint64_t>(rdram, (a & ~15u) + 8u); };
    std::memcpy(&rdram[frame.at(0x850)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x840)], &ctx->r[17], 16);

    const uint32_t image = reg(ctx, 4);
    const uint32_t sp = frame.at(0), temp = sp + 0x800u;
    auto width = [&]() { return static_cast<int32_t>(g.ld32(image + 0x0Cu)); };
    auto height = [&]() { return static_cast<int32_t>(g.ld32(image + 0x10u)); };
    auto rowAt = [&](int32_t row) { return g.ld32(image + 0x04u) + static_cast<uint32_t>(row) * g.ld32(image + 0x18u); };

    uint64_t v0 = static_cast<uint64_t>(static_cast<int64_t>(height()));
    if (height() > 0)
    {
        for (int32_t row = 0; row < height(); row += 4)
        {
            const int32_t half = width() >> 1;
            for (int32_t k = 0; k < 4; ++k) // rows row..row+3 into the buffer
                if (half > 0)
                {
                    const uint32_t src = rowAt(row + k);
                    for (int32_t col = 0; col < half; col += 0x10)
                    {
                        uint64_t q[2];
                        lq(src + static_cast<uint32_t>(col), q);
                        sq(sp + (static_cast<uint32_t>(k) << 9) + static_cast<uint32_t>(col), q);
                    }
                }
            if (width() <= 0)
                continue;
            const bool odd = (row & 4) != 0;
            for (int32_t col = 0; col < width(); col += 0x20)
            {
                for (uint32_t n = 0; n < 0x80; ++n)
                {
                    const uint32_t shuffled = ((n & 2u) << 2) | ((n & 0x20u) >> 1) | ((n & 4u) >> 2) | ((n & 8u) >> 2) |
                                              ((n & 0x10u) >> 2) | ((n & 0x40u) >> 1);
                    const uint32_t low = n & 1u;
                    const uint32_t idx = shuffled ^ ((low << 6) | ((odd ? low ^ 1u : low) << 2));
                    const uint32_t from = sp + (static_cast<uint32_t>(col + static_cast<int32_t>(idx & 0x1Fu) +
                                                                      static_cast<int32_t>((idx >> 5) << 10)) >> 1);
                    const uint32_t to = temp + (n >> 1);
                    const uint8_t b = g.ld8(from);
                    const uint8_t nibble = (idx & 1u) ? static_cast<uint8_t>(b >> 4) : static_cast<uint8_t>(b & 0xFu);
                    if ((n & 1u) == 0) // the step inside the group of 32 is even: n's own parity
                        g.st8(to, nibble);
                    else
                        g.st8(to, static_cast<uint8_t>(g.ld8(to) | (nibble << 4)));
                }
                uint64_t q[2];
                lq(temp, q);
                sq(rowAt(row) + static_cast<uint32_t>(col), q);
                lq(temp + 0x10u, q);
                sq(rowAt(row) + static_cast<uint32_t>(col) + 0x10u, q);
                lq(temp + 0x20u, q);
                sq(rowAt(row + 2) + static_cast<uint32_t>(col), q);
                lq(temp + 0x30u, q);
                sq(rowAt(row + 2) + static_cast<uint32_t>(col) + 0x10u, q);
            }
        }
        v0 = 0; // slt: row + 4 < h is false on the way out
    }
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x850)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x840)], 16);
    setReg64(ctx, 2, v0);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002368b8

// ===== 0x236BE0 RasterLock236BE0 (was 00236be0_RasterLock236BE0.cpp) =====
// 0x236BE0 RasterLock236BE0(pixelsOut, raster, flags): the PS2 driver's raster lock. flags bit 0 = read, bit 1 =
// write, bit 3 = keep swizzled (no unswizzle), bits 8-15 = the mip level. *pixelsOut gets the pixels; returns 1, or
// 0 when it cannot (error 0x8000000E for a bad mode, 0x8000000F for a bad level, reported through 0x24A120 /
// 0x24A068 with {1, message} on the stack).
// - Type 2 (camera) and type 5 (camera texture, record +0x58 set, not while byte +0x21 bit 7 is set) rasters, only
//   for level 0 and no write-only use: the image is read back from GS memory into the raster's own 16-byte aligned
//   buffer (+4), in chunks of at most 0xFFFF0 bytes (rows trimmed so that a chunk is a multiple of 16 bytes): a
//   transfer packet at 0x704080 (0x2950D8 from the frame word at gp - 0x7BA8, or the record's TEX0 for type 5) is
//   sent and the result fetched with 0x295218 (tried twice), after the DMA channels 1 / 2 are idle. Then the stride
//   (+0x18) is set and byte +0x22 bit 1 marked.
// - Type 1 rasters are an error; other types: the pixel pointer of the level asked for: for each level below it the
//   size of that level (16-byte aligned; for a record with byte +0x36 bit 0 the GS page sizes from 0x234408 and 0x50
//   more per level), the raster's width / height / stride halved to that level. Reading releases the raster's upload
//   slot (0x246F40) first. When writing, 8- and 4-bit textures that were swizzled for the GS (record byte +0x36 bits
//   1 / 2, PSMT8 0x13 / PSMT4 0x14, stride 16 or more) are unswizzled (0x2360F8 / 0x236340) unless flags bit 3.
//   Record byte +0x35 = the level; byte +0x22 marks write (bit 1), read (bit 2) and kept swizzled (bit 5).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00236be0 {
PS2X_DECOMP(0x236BE0, RasterLock236BE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xC0);
    static const uint32_t kSave[9] = {0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30}; // s0-s7, fp
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[i < 8 ? 16 + i : 30], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t sp = frame.at(0), gp = reg(ctx, 28);
    auto set = [&](int n, uint32_t v) { setReg(ctx, n, v); };
    auto mult = [&](uint32_t x, uint32_t y) { // mult rd
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    auto sra = [](uint32_t v, int k) { return static_cast<uint32_t>(static_cast<int32_t>(v) >> k); };
    auto finish = [&](uint32_t result) {
        for (int i = 0; i < 9; ++i)
            std::memcpy(&ctx->r[i < 8 ? 16 + i : 30], &rdram[frame.at(kSave[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x20)));
        set(2, result);
        ctx->pc = reg(ctx, 31);
    };
    auto fail = [&](uint32_t message) { // report the error and return 0
        g.st32(sp, 1u);
        set(4, message);
        call(rdram, ctx, runtime, 0x24A120u, {});
        g.st32(sp + 4u, reg(ctx, 2));
        set(4, sp);
        call(rdram, ctx, runtime, 0x24A068u, {});
        finish(0);
    };

    const uint32_t out = reg(ctx, 4), raster = reg(ctx, 5), flagsIn = reg(ctx, 6);
    const uint32_t flags = flagsIn & 0xFBu, level = (flagsIn & 0xFF00u) >> 8;
    set(16, flags);
    set(17, raster);
    set(18, level);
    g.st32(sp + 0x18u, out);
    const uint32_t type = g.ld8(raster + 0x20u) & 7u;
    set(3, type);
    set(2, type < 3u ? 1u : 5u);
    const uint32_t offset = g.ld32(gp - 0x6F04u);

    if (type == 1u)
        return fail(0x8000000Eu);

    if (type == 2u || type == 5u)
    {
        // read the image back from GS memory
        const uint32_t record = raster + offset;
        if (type == 5u)
        {
            set(3, offset);
            set(30, record);
            set(2, g.ld8(raster + 0x21u) & 0x80u);
            if (g.ld8(raster + 0x21u) & 0x80u)
                return finish(0);
        }
        set(2, 1);
        if ((flags & ~2u) != 0)
            return fail(0x8000000Eu);
        if (type == 5u && g.ld32(record + 0x58u) == 0)
            return fail(0x8000000Eu);
        if (level != 0)
            return fail(0x8000000Fu);
        const uint32_t pixels = g.ld32(raster + 4u);
        if (pixels == 0 || (pixels & 0xFu) != 0)
            return finish(0);
        call(rdram, ctx, runtime, 0x22E120u, {});
        call(rdram, ctx, runtime, 0x22E120u, {});
        call(rdram, ctx, runtime, 0x294DC0u, {0u, 0u});
        const uint32_t depth = g.ld32(raster + 0x14u);
        uint32_t rowsLeft = g.ld32(raster + 0x10u);
        uint32_t y = static_cast<uint32_t>(static_cast<int16_t>(g.ld16(raster + 0x1Eu)));
        uint32_t dest = pixels;
        set(2, depth);
        set(3, 0xFFFF0u);
        set(20, rowsLeft);
        set(22, y);
        set(21, dest);
        const uint32_t rowBytes = sra(mult(g.ld32(raster + 0xCu), depth), 3);
        set(4, rowBytes);
        // rows per chunk (the game traps, break 7, on a zero row size; real rasters never have one)
        const int32_t q = rowBytes != 0 ? static_cast<int32_t>(0xFFFF0) / static_cast<int32_t>(rowBytes) : 0;
        if (rowBytes != 0)
        {
            ctx->lo = sext(static_cast<uint32_t>(q));
            ctx->hi = sext(static_cast<uint32_t>(static_cast<int32_t>(0xFFFF0) % static_cast<int32_t>(rowBytes)));
        }
        uint32_t chunk = static_cast<uint32_t>(q);
        set(3, chunk);
        set(18, chunk);
        uint32_t bytes = mult(chunk, rowBytes); // done either way
        set(3, bytes);
        if (static_cast<int32_t>(chunk) < static_cast<int32_t>(rowsLeft))
        {
            set(2, bytes & 0xFu);
            if (bytes & 0xFu)
            {
                set(4, 0u - rowBytes);
                do
                {
                    bytes -= rowBytes;
                    --chunk;
                } while (bytes & 0xFu);
                set(3, bytes);
                set(2, 0);
                set(18, chunk);
            }
            if (chunk == 0)
                return finish(0);
        }
        else
        {
            chunk = rowsLeft;
            set(18, chunk);
        }
        {
            set(2, depth);
            set(3, g.ld32(raster + 0x10u));
            const uint32_t stride = sra(mult(g.ld32(raster + 0xCu), depth), 3);
            const uint32_t size = mult(stride, g.ld32(raster + 0x10u));
            set(2, size);
            call(rdram, ctx, runtime, 0x321B90u, {pixels, size + pixels});
        }
        set(2, 0x700000u);
        constexpr uint32_t kPacket = 0x704080u;
        while (rowsLeft != 0)
        {
            set(23, kPacket);
            uint32_t a1, a2, a3;
            if (type == 2u)
            {
                const uint64_t frameWord = g.ld64(gp - 0x7BA8u); // FRAME_1: FBP, FBW, PSM
                a1 = static_cast<uint32_t>(frameWord & 0x1FFu) << 5;
                a2 = static_cast<uint32_t>(frameWord >> 16) & 0x3Fu;
                a3 = static_cast<uint32_t>(frameWord >> 24) & 0x3Fu;
            }
            else
            {
                const uint32_t tex0 = g.ld32(record + 8u); // TEX0: TBP0, TBW, PSM
                a1 = g.ld16(record + 8u) & 0x3FFFu;
                a2 = (tex0 >> 14) & 0x3Fu;
                a3 = (tex0 >> 20) & 0x3Fu;
            }
            set(5, a1);
            set(6, a2);
            set(7, a3);
            set(8, g.ld16(raster + 0x1Cu) & 0x7FFu);
            set(9, y & 0x7FFu);
            set(10, static_cast<uint32_t>(static_cast<int16_t>(g.ld16(raster + 0xCu))));
            set(11, static_cast<uint32_t>(static_cast<int16_t>(chunk)));
            set(4, kPacket);
            call(rdram, ctx, runtime, 0x2950D8u, {});
            call(rdram, ctx, runtime, 0x321B90u, {kPacket, kPacket + 0x70u});
            for (uint32_t channel = 1; channel <= 2; ++channel) // wait for the DMA channels to be idle
                do
                {
                    call(rdram, ctx, runtime, 0x297330u, {channel});
                    set(3, g.ld32(reg(ctx, 2)) & 0x100u);
                    if (channel == 2)
                        set(4, 0);
                } while (reg(ctx, 3) != 0);
            call(rdram, ctx, runtime, 0x294DC0u, {0u, 0u});
            set(3, 0x700000u);
            set(19, kPacket);
            call(rdram, ctx, runtime, 0x295218u, {kPacket, dest});
            const uint32_t got = reg(ctx, 2);
            set(16, got);
            set(2, 0xFFFFFFFFu);
            if (got == 0xFFFFFFFFu)
            {
                call(rdram, ctx, runtime, 0x295218u, {kPacket, dest});
                if (reg(ctx, 2) == got)
                    return finish(0);
            }
            set(3, depth);
            rowsLeft -= chunk;
            set(20, rowsLeft);
            y += chunk;
            set(22, y);
            const bool last = static_cast<int32_t>(rowsLeft) < static_cast<int32_t>(chunk);
            set(4, last ? 1u : 0u);
            const uint32_t stride = sra(mult(g.ld32(raster + 0xCu), depth), 3);
            const uint32_t step = mult(stride, chunk);
            set(2, stride);
            set(3, step);
            if (last)
                chunk = rowsLeft;
            set(18, chunk);
            dest += step;
            set(21, dest);
        }
        set(4, depth);
        set(5, g.ld32(raster + 4u));
        const uint32_t stride = sra(mult(g.ld32(raster + 0xCu), depth), 3);
        g.st32(raster + 0x18u, stride);
        g.st32(g.ld32(sp + 0x18u), g.ld32(raster + 4u));
        const uint8_t marks = g.ld8(raster + 0x22u) | 2u;
        g.st8(raster + 0x22u, marks);
        set(3, marks);
        return finish(1);
    }

    // a raster in main memory: the pixels of the level asked for
    const uint32_t record = raster + offset;
    set(3, offset);
    set(19, record);
    set(2, 1);
    if ((g.ld8(record + 0x16u) >> 2) < level)
        return fail(0x8000000Fu);
    const uint32_t reading = flags & 1u;
    set(21, reading);
    if (reading)
        call(rdram, ctx, runtime, 0x246F40u, {raster});
    const uint32_t keepSwizzled = flags & 8u, writing = flags & 2u;
    if (!(g.ld8(record + 0x36u) & 1u))
    {
        const uint32_t parent = g.ld32(raster);
        set(2, parent);
        set(20, keepSwizzled);
        set(9, 0);
        set(16, writing);
        uint32_t ph = g.ld32(parent + 0x10u), pw = g.ld32(parent + 0xCu);
        if (level != 0)
        {
            const uint32_t depth = g.ld32(raster + 0x14u);
            uint32_t pixels = g.ld32(raster + 4u), w = g.ld32(raster + 0xCu), h = g.ld32(raster + 0x10u);
            uint32_t stride = 0, i = 0;
            set(11, 0xFFFFFFF0u);
            set(12, depth);
            do
            {
                stride = sra(mult(depth, pw), 3);
                i = (i + 1u) & 0xFFu;
                w = sra(w, 1);
                h = sra(h, 1);
                pw = sra(pw, 1);
                const uint32_t size = mult(stride, ph);
                ph = sra(ph, 1);
                pixels = ((pixels + 0xFu) & 0xFFFFFFF0u) + size;
                set(2, size);
                set(3, i < level ? 1u : 0u);
            } while (i < level);
            set(9, i);
            set(8, w);
            set(7, h);
            set(5, pixels);
            g.st32(raster + 0x10u, h);
            g.st32(raster + 0xCu, w);
            g.st32(raster + 4u, pixels);
            g.st32(raster + 0x18u, stride);
        }
        set(6, pw);
        set(10, ph);
        const uint32_t stride = sra(mult(g.ld32(raster + 0x14u), pw), 3);
        const uint32_t pixels = (g.ld32(raster + 4u) + 0xFu) & 0xFFFFFFF0u;
        set(4, stride);
        set(3, 0xFFFFFFF0u);
        set(2, pixels);
        g.st32(raster + 4u, pixels);
        g.st32(raster + 0x18u, stride);
    }
    else
    {
        // a record laid out in GS pages
        const uint32_t tex0 = g.ld32(record + 8u);
        set(20, keepSwizzled);
        set(16, writing);
        call(rdram, ctx, runtime, 0x234408u, {(tex0 >> 20) & 0x3Fu, g.ld8(record + 0x36u), sp + 0x10u, sp + 0x14u});
        const uint32_t parent = g.ld32(raster);
        set(2, parent);
        set(9, 0);
        uint32_t w = g.ld32(raster + 0xCu), ph = g.ld32(parent + 0x10u), pw = g.ld32(parent + 0xCu),
                 h = g.ld32(raster + 0x10u);
        if (level != 0)
        {
            const uint32_t pageW = g.ld32(sp + 0x10u), pageH = g.ld32(sp + 0x14u), depth = g.ld32(raster + 0x14u);
            uint32_t pixels = g.ld32(raster + 4u), i = 0;
            set(10, pageW);
            set(15, 0xFFFFFFF0u);
            set(14, pageH);
            set(13, depth);
            do
            {
                const bool narrow = static_cast<int32_t>(pw) < static_cast<int32_t>(pageW);
                const bool shortRows = static_cast<int32_t>(ph) < static_cast<int32_t>(pageH);
                const uint32_t across = narrow ? pageW : pw;
                const uint32_t down = shortRows ? pageW : ph; // the page width again, as the game has it
                set(5, shortRows ? 1u : 0u);
                const uint32_t area = mult(across, down);
                (void)area;
                set(3, i + 1u);
                i = (i + 1u) & 0xFFu;
                w = sra(w, 1);
                pw = sra(pw, 1);
                h = sra(h, 1);
                ph = sra(ph, 1);
                set(2, i < level ? 1u : 0u);
                const uint32_t size = (sra(mult(area, depth), 3) + 0xFu) & 0xFFFFFFF0u;
                set(4, size);
                pixels += size + 0x50u;
            } while (i < level);
            set(9, i);
            set(6, pixels);
            g.st32(raster + 4u, pixels);
        }
        set(12, w);
        set(8, ph);
        set(7, pw);
        set(11, h);
        const uint32_t pageW = g.ld32(sp + 0x10u);
        const bool narrow = static_cast<int32_t>(pw) < static_cast<int32_t>(pageW);
        set(4, narrow ? 1u : 0u);
        g.st32(raster + 0xCu, w);
        g.st32(raster + 0x10u, h);
        const uint32_t stride = sra(mult(g.ld32(raster + 0x14u), narrow ? pageW : pw), 3);
        set(3, narrow ? pageW : pw);
        set(2, stride);
        g.st32(raster + 0x18u, stride);
    }

    // unswizzle for writing
    uint32_t pixels = 0;
    if (writing)
    {
        const uint8_t layout = g.ld8(record + 0x36u);
        set(4, layout);
        auto psm = [&] { return (g.ld32(record + 8u) >> 20) & 0x3Fu; };
        auto wide = [&] { return static_cast<int32_t>(g.ld32(raster + 0x18u)) >= 16; };
        bool done = false;
        set(3, 0x13);
        if (layout & 2u)
        {
            set(2, psm());
            if (psm() == 0x13u)
            {
                set(2, wide() ? 0u : 1u);
                if (wide() && !keepSwizzled)
                {
                    call(rdram, ctx, runtime, 0x2360F8u, {raster});
                    done = true;
                }
            }
        }
        if (!done)
        {
            set(2, layout & 4u);
            set(3, 0x14);
            if ((layout & 4u) && psm() == 0x14u && wide() && !keepSwizzled)
                call(rdram, ctx, runtime, 0x236340u, {raster});
        }
    }
    pixels = g.ld32(raster + 4u);
    set(2, pixels);
    set(3, g.ld32(sp + 0x18u));
    g.st32(g.ld32(sp + 0x18u), pixels);
    g.st8(record + 0x35u, static_cast<uint8_t>(level));
    if (writing)
        g.st8(raster + 0x22u, g.ld8(raster + 0x22u) | 2u);
    if (reading)
        g.st8(raster + 0x22u, g.ld8(raster + 0x22u) | 4u);
    if (keepSwizzled)
        g.st8(raster + 0x22u, g.ld8(raster + 0x22u) | 0x20u);
    finish(1);
}
} // namespace fn_00236be0

// ===== 0x2373D0 RasterUnlock2373D0 (was 002373d0_RasterUnlock2373D0.cpp) =====
// 0x2373D0 RasterUnlock2373D0(unused, raster) (ends a raster lock): with no lock bits (+0x22 & 6) returns 0.
// Camera-like types 1, 2 and 5 (+0x20 & 7) only write their pixels back from the cache (0x321B90(pixels,
// pixels + w * h * depth / 8 + 0x7F), the division rounding toward zero). Textures (type 0, record at
// raster + *(0x6B416C); other types use gp - 0x6F04 for the offset) with pixels: a PSMT8 raster sent as 32-bit
// (record +0x36 bit 1) or a PSMT4 one sent as 16-bit (bit 2), of stride >= 16 and without +0x22 bit 5, is swizzled
// into the GS order again (0x236650 / 0x2368B8), then written back. The locked level's view is undone: width,
// height, stride and pixels come back from +0x28 / +0x2C / +0x30 / +0x24 (a prebuilt one's pixels from its chain's
// +4, plus 0x50). Last the lock bits (+0x22 & ~0x26) are cleared, and a raster whose +0x20 word has all of
// 0x90040000 tells its device (0x22B298(raster, 0)). Returns 1.
#include "ps2x_decomp.h"
namespace fn_002373d0 {
PS2X_DECOMP(0x2373D0, RasterUnlock2373D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t raster = reg(ctx, 5);
    auto writeBack = [&](uint32_t pixels)
    {
        const int32_t bitsTotal = static_cast<int32_t>(g.ld32(raster + 0xCu) * g.ld32(raster + 0x10u) * g.ld32(raster + 0x14u));
        return pixels + static_cast<uint32_t>(bitsTotal / 8) + 0x7Fu;
    };

    if ((g.ld8(raster + 0x22u) & 6u) == 0)
        return ret(ctx, 0);
    const uint32_t type = g.ld8(raster + 0x20u) & 7u;
    if (type == 1u || type == 2u || type == 5u)
    {
        const uint32_t pixels = g.ld32(raster + 4u);
        setReg(ctx, 7, pixels);
        if (pixels != 0)
        {
            setReg(ctx, 6, g.ld32(raster + 0x10u));
            call(rdram, ctx, runtime, 0x321B90u, {pixels, writeBack(pixels)});
        }
    }
    else
    {
        const uint32_t offset = type == 0 ? g.ld32(0x6B416Cu) : g.ld32(reg(ctx, 28) - 0x6F04u);
        const uint32_t record = raster + offset;
        if (g.ld32(raster + 4u) != 0)
        {
            const uint8_t flags = g.ld8(record + 0x36u);
            const uint32_t psm = (g.ld32(record + 8u) >> 20) & 0x3Fu;
            auto swizzleable = [&]()
            {
                return static_cast<int32_t>(g.ld32(raster + 0x18u)) >= 0x10 && (g.ld8(raster + 0x22u) & 0x20u) == 0;
            };
            if ((flags & 2u) != 0 && psm == 0x13u && swizzleable())
                call(rdram, ctx, runtime, 0x236650u, {raster});
            else if ((flags & 4u) != 0 && ((g.ld32(record + 8u) >> 20) & 0x3Fu) == 0x14u && swizzleable())
                call(rdram, ctx, runtime, 0x2368B8u, {raster});
            const int32_t bitsTotal = static_cast<int32_t>(g.ld32(raster + 0xCu) * g.ld32(raster + 0x10u) * g.ld32(raster + 0x14u));
            const uint32_t pixels = g.ld32(raster + 4u);
            setReg(ctx, 6, bitsTotal >= 0 ? 1u : 0u);
            setReg(ctx, 7, g.ld32(raster + 0x14u));
            call(rdram, ctx, runtime, 0x321B90u, {pixels, pixels + static_cast<uint32_t>(bitsTotal / 8) + 0x7Fu});
        }
        const uint32_t w = g.ld32(raster + 0x28u), h = g.ld32(raster + 0x2Cu);
        const uint32_t stride = g.ld32(raster + 0x30u), pixels = g.ld32(raster + 0x24u);
        g.st32(raster + 0xCu, w);
        g.st32(raster + 0x10u, h);
        g.st32(raster + 0x18u, stride);
        g.st32(raster + 4u, pixels);
        if ((g.ld8(record + 0x36u) & 1u) != 0) // a prebuilt chain: the pixels follow its header
            g.st32(raster + 4u, g.ld32(pixels + 4u) + 0x50u);
    }
    const uint8_t lockBits = static_cast<uint8_t>(g.ld8(raster + 0x22u) & 0xD9u);
    if ((g.ld32(raster + 0x20u) & 0x90040000u) == 0x90040000u)
    {
        g.st8(raster + 0x22u, lockBits);
        call(rdram, ctx, runtime, 0x22B298u, {raster, 0});
    }
    else
        g.st8(raster + 0x22u, lockBits);
    ret(ctx, 1);
}
} // namespace fn_002373d0

// ===== 0x2375E0 LockRasterForRead (was 002375e0_LockRasterForRead.cpp) =====
// 0x2375E0 LockRasterForRead(out, raster, mode): 0 unless the raster's flags byte +0x23 has a bit of 0x60 and byte
// +0x21 lacks 0x80. For a read lock (mode bit 0) of a raster not yet in memory (+0x21 bit 0x40 clear) it first
// fetches it with 0x246F40(raster). Stores the pixels pointer (+8) at *out, then marks the lock in byte +0x22
// (0x10 for read, 0x08 for write = mode bit 1). Returns 1.
#include "ps2x_decomp.h"
namespace fn_002375e0 {
PS2X_DECOMP(0x2375E0, LockRasterForRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50);
    const uint32_t out = arg(ctx, 0), raster = arg(ctx, 1), mode = arg(ctx, 2);
    if ((g.ld8(raster + 0x23) & 0x60) == 0)
        return ret(ctx, 0);
    const uint32_t state = g.ld8(raster + 0x21);
    setReg(ctx, 3, state);
    if ((state & 0x80) != 0)
        return ret(ctx, 0);
    const bool read = (mode & 1) != 0;
    if (read && (state & 0x40) == 0)
        call(rdram, ctx, runtime, 0x246F40u, {raster});
    g.st32(out, g.ld32(raster + 8));
    if (read)
        g.st8(raster + 0x22, static_cast<uint8_t>(g.ld8(raster + 0x22) | 0x10));
    if ((mode & 2) != 0)
        g.st8(raster + 0x22, static_cast<uint8_t>(g.ld8(raster + 0x22) | 8));
    ret(ctx, 1);
}
} // namespace fn_002375e0

// ===== 0x237698 PaletteUnlock237698 (was 00237698_PaletteUnlock237698.cpp) =====
// 0x237698 PaletteUnlock(unused, raster): only for a palettised raster (format bits 0x6000 at byte +0x23 << 8;
// else returns 0) with palette memory (+8; else returns 1). The palette has 16 (4-bit) or 256 entries of 2 (1555)
// or 4 (8888) bytes; other formats report error {1, 0x24A120(0x8000000D, entries)} and return 0. A raster kept in
// VRAM (+0x21 bit 0x40) with a pending upload (+0x22 bit 0) and a VRAM block (extension at *0x6B416C, +0x58) is
// re-uploaded (0x2466F0); otherwise the palette's cache lines are flushed (0x321B90). Clears lock bits 0x18 of +0x22
// and returns 1.
#include "ps2x_decomp.h"
namespace fn_00237698 {
PS2X_DECOMP(0x237698, PaletteUnlock237698, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t raster = arg(ctx, 1);
    const uint32_t format = static_cast<uint32_t>(g.ld8(raster + 0x23u)) << 8;
    if ((format & 0x6000u) == 0)
        return ret(ctx, 0);
    const uint32_t palette = g.ld32(raster + 8u);
    if (palette == 0)
        return ret(ctx, 1);
    const uint32_t entries = (format & 0x4000u) ? 0x10u : 0x100u;
    uint32_t bytes;
    if ((format & 0xF00u) == 0x100)
        bytes = entries << 1;
    else if ((format & 0xF00u) == 0x500)
        bytes = entries << 2;
    else {
        const uint32_t error = stackFrame.at(0);
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x24A120u, {0x8000000Du, entries, format & 0xF00u, palette});
        g.st32(error + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    if ((g.ld8(raster + 0x21u) & 0x40u) == 0) {
        call(rdram, ctx, runtime, 0x321B90u, {palette, palette + bytes + 0x7Fu, format & 0xF00u, palette});
    } else if ((g.ld8(raster + 0x22u) & 1u) != 0 && g.ld32(raster + g.ld32(0x6B416Cu) + 0x58u) != 0) {
        call(rdram, ctx, runtime, 0x2466F0u, {raster, palette + bytes, format & 0xF00u, palette});
    }
    g.st8(raster + 0x22u, g.ld8(raster + 0x22u) & 0xE7u);
    return ret(ctx, 1);
}
} // namespace fn_00237698

// ===== 0x2377A0 GetLevelCount (was 002377a0_GetLevelCount.cpp) =====
// 0x2377A0 GetLevelCount(out, obj): 0 when obj has nothing at +4; else 1, with *out = 1, or (when flag 0x80 of the
// byte at +0x23 is set and obj has plugin data at obj + the offset in 0x6B416C) the byte at +0x16 of it / 4 + 1.
#include "ps2x_decomp.h"
namespace fn_002377a0 {
PS2X_DECOMP(0x2377A0, GetLevelCount, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), obj = arg(ctx, 1);
    const uint32_t offset = g.ld32(0x6B416Cu);
    const uint32_t data = obj + offset;
    const uint32_t w4 = g.ld32(obj + 4u);
    setReg(ctx, 3, w4);
    setReg(ctx, 6, data);
    if (w4 == 0)
        return ret(ctx, 0);
    if ((g.ld8(obj + 0x23u) & 0x80u) == 0 || data == 0)
    {
        g.st32(out, 1);
        return ret(ctx, 1);
    }
    g.st32(out, (g.ld8(data + 0x16u) >> 2) + 1u);
    return ret(ctx, 1);
}
} // namespace fn_002377a0

// ===== 0x237800 GetEntryEnd (was 00237800_GetEntryEnd.cpp) =====
// 0x237800 GetEntryEnd(value): with e = p + the offset held at 0x6B416C: e+0x28 + e+0x2C + 0x58.
#include "ps2x_decomp.h"
namespace fn_00237800 {
PS2X_DECOMP(0x237800, GetEntryEnd, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    const uint32_t t1 = value + g.ld32(0x6B416Cu);
    ret(ctx, g.ld32(t1 + 0x28) + g.ld32(t1 + 0x2C) + 0x58);
}
} // namespace fn_00237800

// ===== 0x237820 StreamWriteRaster237820 (was 00237820_StreamWriteRaster237820.cpp) =====
// 0x237820 StreamWriteRaster237820(stream, raster): writes a raster as chunk 1 (version 0x37002, 0x249BD0): a
// 0x40-byte header (width, height, depth +0xC ... +0x14, format bytes +0x20 / +0x23, a palette flag, then the
// extension's words +8 ... +0x30, the byte +0x16 and the half +0x14), then a second chunk 1 of palette + pixel
// bytes (extension +0x28 + +0x2C) with the data (0x24D6A8). The palette flag is 1 for an 8-bit raster whose
// extension type (+0x36) is 2 and 2 when that type has bit 0; with flag 2 the palette ([raster+0x24]+4, +0x28
// bytes) goes first and, for a raster with bit 6 of +0x21 whose palette pixels are elsewhere, the pixel block
// (+0x2C - 0x50 bytes) is first copied in place by quadwords; then the pixels from raster+8 - 0x50. Flags 0 / 1
// write raster+4 directly. Returns the raster, or 0 when it is locked (+0x22 & 0x1E), a write fails or the flag
// is above 2.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00237820 {
PS2X_DECOMP(0x237820, StreamWriteRaster237820, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xC0);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0xB0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[22], 16);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    const uint32_t stream = arg(ctx, 0), raster = arg(ctx, 1);

    if (g.ld8(raster + 0x22u) & 0x1Eu)
        return ret(ctx, 0);
    const uint32_t ext = raster + g.ld32(0x6B416Cu);
    const uint32_t dataSize = g.ld32(ext + 0x28u) + g.ld32(ext + 0x2Cu);
    const uint32_t header = frame.at(0);
    g.st32(header, g.ld32(raster + 0xCu));
    g.st32(header + 4u, g.ld32(raster + 0x10u));
    g.st16(header + 0xCu, static_cast<uint16_t>(g.ld8(raster + 0x20u) | (g.ld8(raster + 0x23u) << 8)));
    g.st32(header + 8u, g.ld32(raster + 0x14u));
    g.st16(header + 0xEu, 0);
    if (g.ld8(ext + 0x36u) == 2 && g.ld32(raster + 0x14u) == 8)
        g.st16(header + 0xEu, 1);
    if (g.ld8(ext + 0x36u) & 1u)
        g.st16(header + 0xEu, 2);
    static const uint32_t kWords[] = {0x8u, 0xCu, 0x10u};
    for (uint32_t i = 0; i < 3; ++i)
        g.st32(header + 0x10u + 4u * i, g.ld32(ext + kWords[i]));
    g.st32(header + 0x1Cu, g.ld8(ext + 0x16u));
    for (uint32_t o = 0x18u; o <= 0x30u; o += 4u)
        g.st32(header + o + 8u, g.ld32(ext + o));
    g.st32(header + 0x3Cu, g.ld16(ext + 0x14u));

    setReg64(ctx, 8, 0x65u);
    if (call(rdram, ctx, runtime, 0x249BD0u, {stream, 1u, 0x40u, 0x37002u}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x249E08u, {stream, header, 0x40u}) == 0)
        return ret(ctx, 0);
    setReg64(ctx, 8, 0x65u);
    if (call(rdram, ctx, runtime, 0x249BD0u, {stream, 1u, dataSize, 0x37002u}) == 0)
        return ret(ctx, 0);

    const uint32_t flag = g.ld16(header + 0xEu);
    if (flag < 2)
        return ret(ctx, call(rdram, ctx, runtime, 0x24D6A8u, {stream, g.ld32(raster + 4u), dataSize}) ? raster : 0);
    if (flag != 2)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, g.ld32(g.ld32(raster + 0x24u) + 4u), g.ld32(ext + 0x28u)}) == 0)
        return ret(ctx, 0);
    if (g.ld8(raster + 0x21u) & 0x40u)
    {
        const uint32_t palette = g.ld32(raster + 0x24u);
        uint32_t from = g.ld32(raster + 8u);
        uint32_t to = g.ld32(palette + (g.ld32(palette) << 6) + 4u);
        if (to != from)
        {
            // copies (+0x2C - 0x50) bytes by quadwords
            for (uint32_t left = g.ld32(ext + 0x2Cu) - 0x50u; left != 0; left -= 0x10u, from += 0x10u, to += 0x10u)
            {
                uint8_t q[16];
                std::memcpy(q, mem(rdram, from & ~15u), 16);
                std::memcpy(mem(rdram, to & ~15u), q, 16);
            }
        }
    }
    const uint32_t pixels = g.ld32(ext + 0x2Cu);
    if (pixels == 0)
        return ret(ctx, raster);
    return ret(ctx, call(rdram, ctx, runtime, 0x24D6A8u, {stream, g.ld32(raster + 8u) - 0x50u, pixels}) ? raster : 0);
}
} // namespace fn_00237820

// ===== 0x237A80 NativeRasterStreamRead237A80 (was 00237a80_NativeRasterStreamRead237A80.cpp) =====
// 0x237A80 NativeRasterStreamRead237A80(stream) (reads a PS2 native texture's raster): finds a struct chunk
// (0x249C28(stream, 1, &length, &version), version 0x35000-0x37002 or a "bad version" error 0x80000004 and 0), reads
// the 0x40-byte raster header (cleared first; 0x249EF8(stream, header, length)): +0 / +4 / +8 width / height / depth,
// +0xC type, +0xE kind (0 / 1 = plain, 2 = palettised), +0x10.. the GS words, +0x1C mip count * 4 in its low bits.
// The raster is created (0x2286C0(w, h, d, type)) with gp - 0x7B50 set to the mip level count and, for kind 0 / 1,
// gp - 0x7BC8 = 1 for the call. The header's GS words go to the raster's record (raster + *(0x6B416C): +8 / +0xC
// TEX0, +0x10, +0x14 clamp, +0x16, +0x18.. MIPTBP, +0x28 / +0x2C sizes); kind 0 / 1 also sets the raster's +8 (pixels
// + header +0x30) and bit 1 of the record's +0x36 (set for kind 1, cleared for 0, failing if bit 0 is set). A second
// struct chunk holds the pixels: kind 0 / 1 reads `length` bytes to the pixels; kind 2 reads the texels (+0x28 bytes)
// to the image at raster +0x24 and the palette (+0x2C bytes, if any) to raster +8 - 0x50. The data read is written back
// from the cache (0x321B90) and the raster returned; any failure destroys it (0x228388) and returns 0.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00237a80 {
PS2X_DECOMP(0x237A80, NativeRasterStreamRead237A80, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xC0);
    static const uint32_t kAt[5] = {0xB0, 0xA0, 0x90, 0x80, 0x70}; // s0-s4
    for (int i = 0; i < 5; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0x60), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 5; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x60)));
        ret(ctx, v0);
    };
    const uint32_t gp = reg(ctx, 28);
    const uint32_t sp = frame.at(0);
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t header = sp + 0u, length = sp + 0x50u, version = sp + 0x54u;
    auto findChunk = [&]() // 0x249C28(stream, 1, &length, &version)
    {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, 1);
        setReg(ctx, 6, length);
        setReg(ctx, 7, version);
        return call(rdram, ctx, runtime, 0x249C28u);
    };
    auto versionOk = [&]() { return g.ld32(version) - 0x35000u < 0x2003u; };
    auto reportBadVersion = [&]()
    {
        g.st32(sp + 0x40u, 1);
        g.st32(sp + 0x44u, call(rdram, ctx, runtime, 0x24A120u, {0x80000004u}));
        call(rdram, ctx, runtime, 0x24A068u, {sp + 0x40u});
        finish(0);
    };
    auto read = [&](uint32_t to, uint32_t n) // 0x24D518(stream, to, n)
    {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, to);
        setReg(ctx, 6, n);
        return call(rdram, ctx, runtime, 0x24D518u);
    };
    uint32_t raster = 0;
    auto fail = [&]() // destroy the raster (a1 is whatever the last call left)
    {
        setReg(ctx, 4, raster);
        call(rdram, ctx, runtime, 0x228388u);
        finish(0);
    };

    if (findChunk() == 0)
        return finish(0);
    if (!versionOk())
    {
        setReg(ctx, 5, 0);
        return reportBadVersion();
    }
    call(rdram, ctx, runtime, 0x3124F4u, {header, 0u, 0x40u}); // clear the header
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, header);
    setReg(ctx, 6, g.ld32(length));
    if (call(rdram, ctx, runtime, 0x249EF8u) == 0)
        return finish(0);

    if (g.ld16(header + 0xEu) < 2u)
        g.st32(gp - 0x7BC8u, 1);
    const uint32_t savedLevels = g.ld32(gp - 0x7B50u);
    g.st32(gp - 0x7B50u, (g.ld32(header + 0x1Cu) >> 2) + 1u);
    raster = static_cast<uint32_t>(call(rdram, ctx, runtime, 0x2286C0u,
                                        {g.ld32(header), g.ld32(header + 4u), g.ld32(header + 8u), g.ld16(header + 0xCu)}));
    g.st32(gp - 0x7B50u, savedLevels);
    g.st32(gp - 0x7BC8u, 0);
    if (raster == 0)
        return finish(0);

    const uint32_t record = raster + g.ld32(0x6B416Cu);
    g.st32(record + 8u, g.ld32(header + 0x10u));
    g.st32(record + 0xCu, g.ld32(header + 0x14u));
    g.st32(record + 0x10u, g.ld32(header + 0x18u));
    g.st8(record + 0x16u, g.ld8(header + 0x1Cu));
    for (uint32_t k = 0; k < 7; ++k)
        g.st32(record + 0x18u + 4u * k, g.ld32(header + 0x20u + 4u * k));
    const uint32_t palOffset = g.ld32(header + 0x30u);
    g.st16(record + 0x14u, g.ld16(header + 0x3Cu));
    if (g.ld16(header + 0xEu) < 2u)
    {
        g.st32(raster + 8u, g.ld32(raster + 4u) + palOffset);
        const uint32_t kind = g.ld16(header + 0xEu);
        const uint8_t flags = g.ld8(record + 0x36u);
        if (flags & 1u)
        {
            setReg64(ctx, 5, sext(palOffset));
            return fail();
        }
        g.st8(record + 0x36u, static_cast<uint8_t>(kind == 1u ? (flags | 2u) : (flags & 0xFDu)));
    }

    if (findChunk() == 0)
        return fail();
    if (!versionOk())
        return reportBadVersion();
    const uint32_t kind = g.ld16(header + 0xEu);
    if (kind < 2u)
    {
        const uint64_t got = read(g.ld32(raster + 4u), g.ld32(length));
        if (got != sext(g.ld32(length)))
            return fail();
        const uint32_t pixels = g.ld32(raster + 4u);
        call(rdram, ctx, runtime, 0x321B90u, {pixels, pixels + static_cast<uint32_t>(got) + 0x7Fu});
        return finish(raster);
    }
    if (kind != 2u)
        return fail();
    const uint64_t gotTexels = read(g.ld32(g.ld32(raster + 0x24u) + 4u), g.ld32(record + 0x28u));
    if (gotTexels != sext(g.ld32(record + 0x28u)))
        return fail();
    const uint32_t palBytes = g.ld32(record + 0x2Cu);
    setReg(ctx, 6, palBytes);
    if (palBytes != 0)
    {
        const uint64_t gotPalette = read(g.ld32(raster + 8u) - 0x50u, palBytes);
        if (gotPalette != sext(g.ld32(record + 0x2Cu)))
            return fail();
    }
    const uint32_t texels = g.ld32(g.ld32(raster + 0x24u) + 4u);
    call(rdram, ctx, runtime, 0x321B90u, {texels, g.ld32(record + 0x2Cu) + g.ld32(raster + 8u) + 0x2Fu});
    finish(raster);
}
} // namespace fn_00237a80

// ===== 0x237DA8 SumStreamSizes (was 00237da8_SumStreamSizes.cpp) =====
// 0x237DA8 SumStreamSizes(size, obj): *size = 0x14 + (12 + 0x24F328(obj + 0x10)) + (12 + 0x24F328(obj + 0x30)) +
// (12 + 0x237800(*obj)), adding each part as it goes. Returns 1.
#include "ps2x_decomp.h"
namespace fn_00237da8 {
PS2X_DECOMP(0x237DA8, SumStreamSizes, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint32_t size = arg(ctx, 0), obj = arg(ctx, 1);
    g.st32(size, 0x14);
    setReg(ctx, 2, 0x14);
    uint32_t part = call(rdram, ctx, runtime, 0x24F328u, {obj + 0x10});
    g.st32(size, g.ld32(size) + 0xC + part);
    part = call(rdram, ctx, runtime, 0x24F328u, {obj + 0x30});
    g.st32(size, g.ld32(size) + 0xC + part);
    part = call(rdram, ctx, runtime, 0x237800u, {g.ld32(obj)});
    g.st32(size, g.ld32(size) + 0xC + part);
    ret(ctx, 1);
}
} // namespace fn_00237da8

// ===== 0x237E28 WriteTextureChunk237E28 (was 00237e28_WriteTextureChunk237E28.cpp) =====
// 0x237E28 WriteTextureChunk(stream, texture): writes the texture's struct chunk (0x249BD0(stream, 1, 8, 0x37002,
// 0x65)) holding {*0x6B3548, the +0x50 halfword}, its two names (0x24F360(texture+0x10 / +0x30, stream)), then a
// second struct chunk sized 0x237800(raster) for the raster (texture+0) written by 0x237820(stream, raster,
// size). Returns 1 when everything was written, else 0.
#include "ps2x_decomp.h"
namespace fn_00237e28 {
PS2X_DECOMP(0x237E28, WriteTextureChunk237E28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), texture = arg(ctx, 1);
    const uint32_t raster = g.ld32(texture);
    if (call(rdram, ctx, runtime, 0x249BD0u, {stream, 1, 8, 0x37002u, 0x65}) == 0)
        return ret(ctx, 0);
    const uint32_t header = stackFrame.at(0);
    g.st32(header + 4u, g.ld16(texture + 0x50u));
    g.st32(header, g.ld32(0x6B3548u));
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, header, 8}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x24F360u, {texture + 0x10u, stream}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x24F360u, {texture + 0x30u, stream}) == 0)
        return ret(ctx, 0);
    const uint32_t size = call(rdram, ctx, runtime, 0x237800u, {raster});
    if (call(rdram, ctx, runtime, 0x249BD0u, {stream, 1, size, 0x37002u, 0x65}) == 0)
        return ret(ctx, 0);
    return ret(ctx, call(rdram, ctx, runtime, 0x237820u, {stream, raster, size}) != 0 ? 1 : 0);
}
} // namespace fn_00237e28

// ===== 0x237F10 ReadNativeTexture237F10 (was 00237f10_ReadNativeTexture237F10.cpp) =====
// 0x237F10 ReadNativeTexture237F10(stream, &texture): reads a PS2 native texture. Clears *texture, then:
//   a struct chunk (0x249C28 RwStreamFindChunk type 1; version 0x35000-0x37002, else error 0x80000004) whose
//   body (its whole length, 0x24D518 RwStreamRead into an 8-byte buffer) starts with the platform id 0x325350
//   ("PS2") and a word of filter / addressing bits;
//   the name and the mask name (0x24F648, 0x80 bytes each);
//   another struct chunk (same version check) holding the raster (0x237A80 NativeRasterStreamRead).
// Makes a texture of the raster (0x22AD40 RwTextureCreate; on failure destroys the raster with 0x228388), names it
// (0x22AE08 / 0x22AEA8) and puts the bits into its +0x50: filter mode = bits 0-7, U addressing = bits 8-11 and V
// addressing = bits 12-15 (V = U when 0). Returns the new +0x50 word, or 0 on any failure (the texture stays in
// *texture only on success).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00237f10 {
PS2X_DECOMP(0x237F10, ReadNativeTexture237F10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x1C0);
    static const uint32_t kSave[8] = {0x1B0, 0x1A0, 0x190, 0x180, 0x170, 0x160, 0x150, 0x140}; // s0-s7
    for (int i = 0; i < 8; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0x130), reg64(ctx, 31));
    const uint32_t header = frame.at(0x0), name = frame.at(0x10), maskName = frame.at(0x90);
    const uint32_t error = frame.at(0x110), length = frame.at(0x120), version = frame.at(0x124);
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t out = reg(ctx, 5);
    setReg64(ctx, 17, stream);
    setReg64(ctx, 18, reg64(ctx, 5));
    setReg(ctx, 22, length);
    setReg(ctx, 23, version);
    auto finish = [&](uint64_t result) {
        for (int i = 0; i < 8; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x130)));
        setReg64(ctx, 2, result);
        ctx->pc = reg(ctx, 31);
    };
    auto findStruct = [&]() {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, 1);
        setReg(ctx, 6, length);
        setReg(ctx, 7, version);
        return call(rdram, ctx, runtime, 0x249C28u, {}) != 0;
    };
    auto versionOk = [&]() { return g.ld32(version) + 0xFFFCB000u < 0x2003u; }; // 0x35000 <= version <= 0x37002
    auto badVersion = [&]() {
        g.st32(error + 0x0u, 1);
        setReg(ctx, 2, 1);
        g.st32(error + 0x4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000004u}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
    };

    g.st32(out, 0);
    const bool found = findStruct();
    setReg(ctx, 2, g.ld32(version));
    if (!found)
        return finish(0);
    setReg(ctx, 16, 0xFFFCB000u);
    const bool ok = versionOk();
    setReg(ctx, 19, ok);
    setReg(ctx, 6, g.ld32(length));
    if (!ok)
    {
        badVersion();
        return finish(0); // s3
    }
    // the header: platform id and the filter / addressing bits
    st<uint64_t>(rdram, header, 0);
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, header);
    const uint64_t got = (call(rdram, ctx, runtime, 0x24D518u, {}), reg64(ctx, 2));
    setReg(ctx, 3, g.ld32(length));
    if (got != sext(g.ld32(length)))
        return finish(0);
    setReg(ctx, 3, g.ld32(header));
    if (g.ld32(header) != 0x325350u)
        return finish(0);
    // the name and the mask name
    setReg(ctx, 21, name);
    setReg64(ctx, 5, stream);
    setReg(ctx, 4, name);
    const bool gotName = call(rdram, ctx, runtime, 0x24F648u, {}) != 0;
    setReg(ctx, 20, maskName);
    if (!gotName)
        return finish(0);
    setReg64(ctx, 5, stream);
    setReg(ctx, 4, maskName);
    if (call(rdram, ctx, runtime, 0x24F648u, {}) == 0)
        return finish(0);
    if (!findStruct())
        return finish(0);
    setReg(ctx, 2, g.ld32(version) + 0xFFFCB000u);
    setReg(ctx, 2, versionOk());
    setReg(ctx, 5, g.ld32(length));
    if (!versionOk())
    {
        badVersion();
        return finish(0);
    }
    setReg64(ctx, 4, stream);
    call(rdram, ctx, runtime, 0x237A80u, {});
    const uint64_t raster = reg64(ctx, 2);
    setReg64(ctx, 16, raster);
    if (raster == 0)
        return finish(0);
    setReg64(ctx, 4, raster);
    const uint32_t texture = call(rdram, ctx, runtime, 0x22AD40u, {});
    g.st32(out, texture);
    if (texture == 0)
    {
        setReg64(ctx, 4, raster);
        call(rdram, ctx, runtime, 0x228388u, {});
        return finish(0);
    }
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, name);
    call(rdram, ctx, runtime, 0x22AE08u, {});
    call(rdram, ctx, runtime, 0x22AEA8u, {g.ld32(out), maskName});

    // the filter mode and the addressing
    const uint32_t bits = g.ld32(header + 0x4u);
    uint32_t t = g.ld32(out);
    g.st32(t + 0x50u, (g.ld32(t + 0x50u) & 0xFFFFFF00u) | (bits & 0xFFu));
    t = g.ld32(out);
    const uint32_t u = (static_cast<int32_t>(bits) >> 8) & 0xFu;
    const uint32_t withU = (g.ld32(t + 0x50u) & 0xFFFFF0FFu) | (u << 8);
    g.st32(t + 0x50u, withU);
    uint32_t v = (static_cast<int32_t>(bits) >> 12) & 0xFu;
    if (v == 0)
        v = u;
    t = g.ld32(out);
    const uint32_t flags = (g.ld32(t + 0x50u) & 0xFFFF0FFFu) | (v << 12);
    g.st32(t + 0x50u, flags);
    setReg(ctx, 3, v << 12);
    setReg(ctx, 4, withU);
    setReg(ctx, 5, u << 8);
    setReg(ctx, 6, 0xFFFFF0FFu);
    setReg(ctx, 7, 0xFFFF0FFFu);
    setReg(ctx, 8, t);
    finish(sext(flags));
}
} // namespace fn_00237f10

// ===== 0x238150 ReturnOne238150 (was 00238150_ReturnOne238150.cpp) =====
// 0x238150 ReturnOne238150(): returns 1 (a device callback that always succeeds).
#include "ps2x_decomp.h"
namespace fn_00238150 {
PS2X_DECOMP(0x238150, ReturnOne238150, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, 1);
}
} // namespace fn_00238150

// ===== 0x238158 ReturnZero238158 (was 00238158_ReturnZero238158.cpp) =====
// 0x238158 ReturnZero238158(): returns 0 (a device callback that always fails / has nothing).
#include "ps2x_decomp.h"
namespace fn_00238158 {
PS2X_DECOMP(0x238158, ReturnZero238158, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, 0);
}
} // namespace fn_00238158

// ===== 0x238160 FillAndScatter (was 00238160_FillAndScatter.cpp) =====
// 0x238160 FillAndScatter(table, size, pairs, pairCount): fills the size words of table with 0x238158 (a default
// handler address), then for each {index, value} word pair stores value at table[index] when 0 <= index < size.
// Returns 0.
#include "ps2x_decomp.h"
namespace fn_00238160 {
PS2X_DECOMP(0x238160, FillAndScatter, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0);
    const int64_t size = static_cast<int64_t>(reg64(ctx, 5));
    uint32_t pairs = arg(ctx, 2);
    if (size > 0)
    {
        uint32_t p = table, left = static_cast<uint32_t>(size);
        do
        {
            g.st32(p, 0x238158u);
            p += 4;
        } while (--left != 0);
    }
    uint64_t left = reg64(ctx, 7);
    while (left != 0)
    {
        left = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(left) - 1)));
        const int32_t index = static_cast<int32_t>(g.ld32(pairs));
        if (index < size && index >= 0)
            g.st32((static_cast<uint32_t>(index) << 2) + table, g.ld32(pairs + 4));
        pairs += 8;
    }
    ret(ctx, 0);
}
} // namespace fn_00238160

// ===== 0x2381E0 ResetGsDrawState2381E0 (was 002381e0_ResetGsDrawState2381E0.cpp) =====
// 0x2381E0 ResetGsDrawState2381E0(): resets the cached draw state (gp-0x7B54 3, gp-0x7B58 2, 0x6B4140 2,
// 0x6B3F24 1, the 64-bit copies gp-0x7B78 0x60 / gp-0x7B70 the word at 0x5C0D38 / gp-0x7B60 8 / gp-0x7B80 0,
// 0x6B4134 / 0x6B4138 / 0x6B413C 0), makes room in the GS packet (0x22EF58(0x80000000, 7)) and writes an A+D GIFtag
// with six registers: 0x42 (ALPHA_1) the 0x5C0D38 word, 8 (TEX1_1) 0, 0x49 0, 0x3B 0x8000000000, 0x44 and 0x46 1;
// then 0x230338(6, 1) and 0x230338(8, 1). Gives back what the last call leaves in v0.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002381e0 {
namespace
{
void sq(const ps2x_decomp::Guest &g, uint32_t addr, uint64_t lo, uint64_t hi) // sq: the low 4 address bits are ignored
{
    addr &= ~15u;
    g.st64(addr, lo);
    g.st64(addr + 8u, hi);
}
} // namespace

PS2X_DECOMP(0x2381E0, ResetGsDrawState2381E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint64_t test = sext(g.ld32(0x5C0D38u));
    const uint64_t big = 0x6071243571603524ull;
    {
        Frame frame(ctx, 0x80);
        const int saved[] = {19, 22, 16, 18, 17, 20, 21};
        const uint32_t at[] = {0x40, 0x10, 0x70, 0x50, 0x60, 0x30, 0x20};
        for (int i = 0; i < 7; ++i)
            std::memcpy(mem(rdram, frame.at(at[i])), &ctx->r[saved[i]], 16);
        st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
        g.st32(gp - 0x7B54u, 3);
        g.st64(gp - 0x7B78u, 0x60);
        g.st32(0x6B4140u, 2);
        g.st32(0x6B3F24u, 1);
        g.st32(gp - 0x7B58u, 2);
        g.st64(gp - 0x7B70u, test);
        g.st64(gp - 0x7B60u, 8);
        g.st32(0x6B413Cu, 0);
        g.st32(0x6B4134u, 0);
        g.st32(0x6B4138u, 0);
        g.st64(gp - 0x7B80u, 0);
        setReg64(ctx, 8, test); // what the setup leaves in t0 / t1 for the call
        setReg64(ctx, 9, big);
        setReg(ctx, 2, 1);
        setReg(ctx, 3, 1);
        call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, 7u, 2u, 8u});
    }
    uint32_t at = g.ld32(0x6B412Cu);
    sq(g, at, 0x1000000000008006ull, 0xE); // NLOOP 6, EOP, 1 register: A+D
    at += 0x10u;
    g.st32(0x6B412Cu, at);
    const uint64_t data[6][2] = {{test, 0x42}, {0, 8}, {0, 0x49}, {0x8000000000ull, 0x3B}, {big, 0x44}, {1, 0x46}};
    for (uint32_t i = 0; i < 6; ++i)
    {
        sq(g, at + 0x10u * i, data[i][0], data[i][1]);
        g.st32(0x6B412Cu, at + 0x10u * (i + 1));
    }
    call(rdram, ctx, runtime, 0x230338u, {6u, 1u});
    call(rdram, ctx, runtime, 0x230338u, {8u, 1u});
    retVoid(ctx); // v0: what 0x230338 left
}
} // namespace fn_002381e0

// ===== 0x238390 SelectColorEntry (was 00238390_SelectColorEntry.cpp) =====
// 0x238390 SelectColorEntry(i): makes i (-1..89) the current entry (word at 0x6B3F18), unless the word at 0x6B3F20 is
// set or i is out of range (returns 0). For i >= 0 the 24-byte entry i of the table at 0x5C0478 (see 0x2384E0
// GetColorEntry) is copied to both halves of the current record at 0x703C90, then: with +0x24 bit 0x100 the u8s
// +0x30/+0x31 = 1, +0x1C halved (signed), +0x18 shared with the word at gp-0x7B30 (taken from it if that is set,
// else given to it), u8 +0x33 = 0; without it u8 +0x33 = 1 and +0x30/+0x31 = 2; u8 +0x32 = 0. Always then: the
// word at 0x6B3F1C = 0x500 if record +8 is 0x20, else 0x100. Returns 1.
#include "ps2x_decomp.h"
namespace fn_00238390 {
PS2X_DECOMP(0x238390, SelectColorEntry, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int32_t i = static_cast<int32_t>(arg(ctx, 0));
    bool ok = false;
    if (g.ld32(0x6B3F20u) == 0 && i < 0x5A)
        ok = !(i < -1);
    if (!ok)
        return ret(ctx, 0);
    g.st32(0x6B3F18u, static_cast<uint32_t>(i));
    const uint32_t cur = 0x703C90u;
    if (i != -1)
    {
        const uint32_t src = 0x5C0478u + static_cast<uint32_t>(i) * 0x18u;
        for (uint32_t half = 0; half < 0x30; half += 0x18) // read, then written, once per half
        {
            uint8_t buf[24];
            for (uint32_t k = 0; k < 24; ++k)
                buf[k] = g.ld8(src + k);
            for (uint32_t k = 0; k < 24; ++k)
                g.st8(cur + half + k, buf[k]);
        }
        if (g.ld32(cur + 0x24) & 0x100u)
        {
            const uint32_t half = static_cast<uint32_t>(static_cast<int32_t>(g.ld32(cur + 0x1C)) >> 1);
            const uint32_t shared = g.ld32(reg(ctx, 28) - 0x7B30u);
            g.st8(cur + 0x31, 1);
            g.st32(cur + 0x1C, half);
            g.st8(cur + 0x30, 1);
            if (shared != 0)
                g.st32(cur + 0x18, shared);
            else
                g.st32(reg(ctx, 28) - 0x7B30u, g.ld32(cur + 0x18));
            g.st8(cur + 0x33, 0);
        }
        else
        {
            g.st8(cur + 0x33, 1);
            g.st8(cur + 0x31, 2);
            g.st8(cur + 0x30, 2);
        }
        g.st8(cur + 0x32, 0);
    }
    g.st32(0x6B3F1Cu, g.ld32(cur + 8) != 0x20 ? 0x100u : 0x500u);
    ret(ctx, 1);
}
} // namespace fn_00238390

// ===== 0x2384D0 SetWordTo90 (was 002384d0_SetWordTo90.cpp) =====
// 0x2384D0 SetWordTo90(obj): *p = 90; returns 1.
#include "ps2x_decomp.h"
namespace fn_002384d0 {
PS2X_DECOMP(0x2384D0, SetWordTo90, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 90u);
    ret(ctx, 1);
}
} // namespace fn_002384d0

// ===== 0x2384E0 GetColorEntry (was 002384e0_GetColorEntry.cpp) =====
// 0x2384E0 GetColorEntry(out, i): copies 24 bytes to out: entry i of the table at 0x5C0478 (24 bytes each), or for
// i = -1 the one at 0x703C90. Returns 1, or 0 (nothing copied) if i is not in -1..89.
#include "ps2x_decomp.h"
namespace fn_002384e0 {
PS2X_DECOMP(0x2384E0, GetColorEntry, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), i = arg(ctx, 1);
    if (!(i + 1 < 0x5B))
        return ret(ctx, 0);
    const uint32_t src = static_cast<int32_t>(i) < 0 ? 0x703C90u : 0x5C0478u + i * 0x18u;
    uint8_t buf[24];
    for (uint32_t k = 0; k < 24; ++k)
        buf[k] = g.ld8(src + k);
    for (uint32_t k = 0; k < 24; ++k)
        g.st8(out + k, buf[k]);
    ret(ctx, 1);
}
} // namespace fn_002384e0

// ===== 0x238580 GetGlobal6B3F18Into (was 00238580_GetGlobal6B3F18Into.cpp) =====
// 0x238580 GetGlobal6B3F18Into(obj): *out = the word at 0x6B3F18; returns 1.
#include "ps2x_decomp.h"
namespace fn_00238580 {
PS2X_DECOMP(0x238580, GetGlobal6B3F18Into, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(0x6B3F18u);
    g.st32(obj, t1);
    ret(ctx, 1);
}
} // namespace fn_00238580

// ===== 0x238598 Return1_238598 (was 00238598_Return1_238598.cpp) =====
// 0x238598 Return1_238598(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_00238598 {
PS2X_DECOMP(0x238598, Return1_238598, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_00238598

// ===== 0x2385A0 RegisterPlugins2385A0 (was 002385a0_RegisterPlugins2385A0.cpp) =====
// 0x2385A0 RegisterPlugins2385A0(): registers three plugins (0x228478(0x5C, 0x40C) -> offset at 0x6B416C,
// 0x2251C0(0xD8, 0x40C) -> 0x6B4170, 0x22B1E8(0, 0x110) -> 0x6B3F28), then the stream callbacks for 0x110
// (0x223240(0x110, 0x231698, 0x231710, 0x231768), result again at 0x6B3F28). Stops at the first negative
// result. Returns 1 when all worked, else 0.
#include "ps2x_decomp.h"
namespace fn_002385a0 {
PS2X_DECOMP(0x2385A0, RegisterPlugins2385A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    int32_t r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x228478u, {0x5C, 0x40C, 0, 0, 0}));
    g.st32(0x6B416Cu, static_cast<uint32_t>(r));
    if (r < 0)
        return ret(ctx, 0);
    r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x2251C0u, {0xD8, 0x40C, 0, 0, 0}));
    g.st32(0x6B4170u, static_cast<uint32_t>(r));
    if (r < 0)
        return ret(ctx, 0);
    r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x22B1E8u, {0, 0x110, 0, 0, 0}));
    g.st32(0x6B3F28u, static_cast<uint32_t>(r));
    if (r < 0)
        return ret(ctx, 0);
    r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x223240u, {0x110, 0x231698u, 0x231710u, 0x231768u}));
    g.st32(0x6B3F28u, static_cast<uint32_t>(r));
    return ret(ctx, r >= 0 ? 1 : 0);
}
} // namespace fn_002385a0

// ===== 0x238668 CopyStateBlockAndSetMode (was 00238668_CopyStateBlockAndSetMode.cpp) =====
// 0x238668 CopyStateBlockAndSetMode(dst, mode): copies the 0x38-byte block that 0x23A4B8 returns into dst (with
// unaligned 8-byte moves: four, then three), stores mode in 0x6B417C and returns 1.
#include "ps2x_decomp.h"
namespace fn_00238668 {
PS2X_DECOMP(0x238668, CopyStateBlockAndSetMode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t dst = arg(ctx, 0), mode = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x23A4B8u);
    const uint32_t src = reg(ctx, 2);
    uint64_t moved[4] = {};
    for (uint32_t part = 0, offset = 0; part < 2; ++part)
    {
        const uint32_t words = part == 0 ? 4u : 3u;
        for (uint32_t w = 0; w < words; ++w)
        {
            moved[w] = 0;
            for (int b = 7; b >= 0; --b)
                moved[w] = (moved[w] << 8) | g.ld8(src + offset + 8u * w + static_cast<uint32_t>(b));
        }
        for (uint32_t w = 0; w < words; ++w)
            for (uint32_t b = 0; b < 8; ++b)
                g.st8(dst + offset + 8u * w + b, static_cast<uint8_t>(moved[w] >> (8 * b)));
        if (part == 0)
            setReg64(ctx, 6, moved[3]);
        offset += 8u * words;
    }
    setReg64(ctx, 3, moved[0]);
    setReg64(ctx, 4, moved[1]);
    setReg64(ctx, 5, moved[2]);
    // a2 keeps the first part's fourth word: the second part only moves three
    g.st32(0x6B417Cu, mode);
    setReg(ctx, 1, 0x6B0000u);
    return ret(ctx, 1);
}
} // namespace fn_00238668

// ===== 0x238718 InitFadeTables238718 (was 00238718_InitFadeTables238718.cpp) =====
// 0x238718 InitFadeTables238718() (builds four 0xE0-byte GS packets at 0x703CD0 / 0x703DB0 / 0x703E90 / 0x703F70):
// COP2 is made usable (Status bit 30), each packet gets the same three header quads (+0, +0x10, +0x70), then for
// i = 0..95 three 96-step ramps go in as halfwords << 4: 255 - i * 2.6842 (float, truncated), and 255 - 256 * x and
// 255 - 256 * x * x in double precision (x = i / 95; the soft-float helpers 0x1F8150 float to double, 0x26C850 multiply,
// 0x1F7970 subtract, 0x1F7CF8 double to int). Entry (95 - i) / 2 of each ramp is filled from +0x1C (packets 1, 2, 3)
// when 95 - i is even, from +0x80 when odd. The packets are written back from the cache (0x321B90) and the GS state
// set: 0x6B4168 = the first packet, 0x6B3F18 = 0x59, 0x6B3F20 = 0, 0x6B3F1C = 0x500 when 0x5C0CD8 is 0x20 else 0x100.
// Returns 1.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: PS2Recomp's mtc0 Status keeps only the bits in 0xFF57FFFF (cop0_status); the EE's register has its
// own read-only bits.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00238718 {
PS2X_DECOMP(0x238718, InitFadeTables238718, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xC0);
    static const uint32_t kAt[9] = {0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20, 0x10}; // s0-s7, fp
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[i < 8 ? 16 + i : 30], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    for (int k = 0; k < 4; ++k)
        g.stf(frame.at(0xA0u + 8u * k), ctx->f[20 + k]);
    auto sq = [&](uint32_t a, uint64_t lo, uint64_t hi) { st<uint64_t>(rdram, a & ~15u, lo); st<uint64_t>(rdram, (a & ~15u) + 8u, hi); };
    auto setQ = [&](int r, uint64_t lo, uint64_t hi) { std::memcpy(&ctx->r[r], &lo, 8); std::memcpy(reinterpret_cast<uint8_t *>(&ctx->r[r]) + 8, &hi, 8); };

    ctx->cop0_status = (ctx->cop0_status | 0x40000000u) & 0xFF57FFFFu; // COP2 usable
    const uint32_t p[4] = {0x703CD0u, 0x703DB0u, 0x703E90u, 0x703F70u};
    static const uint32_t kOrder[4] = {0, 3, 2, 1}; // the order the game stores the header quads in
    for (uint32_t k : kOrder)
        sq(p[k], 0xF000000Dull, 0x0500000001000102ull);
    for (uint32_t k : {0u, 3u, 2u, 1u})
        sq(p[k] + 0x10u, 0x3F3F3F3F20000000ull, 0x71304001ull);
    for (uint32_t k : {3u, 0u, 2u, 1u})
        sq(p[k] + 0x70u, 0, 0x7130420200000000ull);
    // what the registers hold going into the loop (the helpers may keep or change them)
    setReg64(ctx, 4, p[0]);
    setReg64(ctx, 5, p[3]);
    setReg64(ctx, 6, 0);
    setQ(7, 0, 0x7130420200000000ull);
    setReg64(ctx, 8, 0x7130420200000000ull);
    setReg64(ctx, 9, 0x3F3F3F3F20000000ull);

    const float step = fbits(0x402BC9EFu), top = 255.0f, last = 95.0f;
    ctx->f[23] = step; // the loop's constants and x live in f20-f23 across the helper calls
    ctx->f[22] = top;
    ctx->f[21] = last;
    const uint64_t d256 = 0x4070000000000000ull, d255 = 0x406FE00000000000ull; // 256.0, 255.0
    auto ramp = [&](float x) // (int)(255.0 - 256.0 * (double)x), soft-float
    {
        ctx->f[12] = x;
        call(rdram, ctx, runtime, 0x1F8150u);
        setReg64(ctx, 5, reg64(ctx, 2));
        setReg64(ctx, 4, d256);
        call(rdram, ctx, runtime, 0x26C850u);
        setReg64(ctx, 5, reg64(ctx, 2));
        setReg64(ctx, 4, d255);
        call(rdram, ctx, runtime, 0x1F7970u);
        setReg64(ctx, 4, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x1F7CF8u);
        return static_cast<uint16_t>(reg(ctx, 2) << 4);
    };
    for (int32_t i = 0; i < 0x60; ++i)
    {
        const int32_t back = 0x5F - i;
        const uint32_t at = static_cast<uint32_t>(back >> 1) << 1;
        const bool odd = (back & 1) != 0;
        const uint32_t a = odd ? p[0] + 0x80u : p[0] + 0x1Cu, b = odd ? p[1] + 0x80u : p[1] + 0x1Cu,
                       c = odd ? p[2] + 0x80u : p[2] + 0x1Cu;
        float fi = cvtsw(i);
        ctx->f[0] = mul_s(fi, step);
        const float x = div_s(fi, last);
        ctx->f[20] = x;
        ctx->f[0] = sub_s(top, ctx->f[0]);
        const int32_t lin = cvtws(ctx->f[0]);
        std::memcpy(&ctx->f[1], &lin, 4);
        g.st16(a + at, static_cast<uint16_t>(static_cast<uint32_t>(lin) << 4));
        const uint16_t r1 = ramp(x);
        g.st16(b + at, r1);
        const uint16_t r2 = ramp(mul_s(x, x));
        g.st16(c + at, r2);
    }
    for (uint32_t k = 0; k < 4; ++k)
        call(rdram, ctx, runtime, 0x321B90u, {p[k], p[k] + 0x15Fu}); // write the packets back from the cache
    const uint32_t mode = g.ld32(0x5C0CD8u);
    g.st32(0x6B4168u, p[0]);
    g.st32(0x6B3F18u, 0x59);
    g.st32(0x6B3F20u, 0);
    g.st32(0x6B3F1Cu, mode == 0x20u ? 0x500u : 0x100u);

    for (int i = 0; i < 9; ++i)
        std::memcpy(&ctx->r[i < 8 ? 16 + i : 30], &rdram[frame.at(kAt[i])], 16);
    for (int k = 0; k < 4; ++k)
        ctx->f[20 + k] = g.ldf(frame.at(0xA0u + 8u * k));
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ret(ctx, 1);
}
} // namespace fn_00238718

// ===== 0x238A88 Return1_238A88 (was 00238a88_Return1_238A88.cpp) =====
// 0x238A88 Return1_238A88(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_00238a88 {
PS2X_DECOMP(0x238A88, Return1_238A88, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_00238a88

// ===== 0x238A90 ResetImageModuleState (was 00238a90_ResetImageModuleState.cpp) =====
// 0x238A90 ResetImageModuleState(): 0x2302C8 CloseResourceBuffer(); clears the four words at 0x735480..0x73548C
// (0x7350C0 + 0x3C0..0x3CC); 0x2465B8(); then clears 0x6B3F20 and gp-0x7BD4 and sets gp-0x7BD0 to 1. Returns 1.
#include "ps2x_decomp.h"
namespace fn_00238a90 {
PS2X_DECOMP(0x238A90, ResetImageModuleState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2302C8u);
    const uint32_t state = 0x7350C0u;
    setReg(ctx, 2, state);
    g.st32(state + 0x3C0u, 0);
    g.st32(state + 0x3CCu, 0);
    g.st32(state + 0x3C8u, 0);
    g.st32(state + 0x3C4u, 0);
    call(rdram, ctx, runtime, 0x2465B8u);
    const uint32_t gp = reg(ctx, 28);
    g.st32(0x6B3F20u, 0);
    g.st32(gp - 0x7BD0u, 1);
    g.st32(gp - 0x7BD4u, 0);
    setReg(ctx, 1, 0x6B0000u);
    setReg(ctx, 3, 1);
    ret(ctx, 1);
}
} // namespace fn_00238a90

// ===== 0x238AE0 EngineStartDevice238AE0 (was 00238ae0_EngineStartDevice238AE0.cpp) =====
// 0x238AE0 EngineStartDevice(): 0x244908(); when 0x23B490() works, ok = 0x23A9F8() != 0. If ok, installs the
// matrix routines (0x24B0B8(0x23B248), 0x24E940(0x23B2C0, 0x23B320, 0x23B3B0, 0x23B408)), else 0x244958().
// Either way resets the identity matrix at 0x735580 (1.0 on the diagonal at +0 / +0x14 / +0x28, 0 elsewhere,
// flags |= 0x20003) and marks 0x6B4174 with 0xDEADDEAD. Returns ok.
#include "ps2x_decomp.h"
namespace fn_00238ae0 {
PS2X_DECOMP(0x238AE0, EngineStartDevice238AE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    uint32_t ok = 0;
    call(rdram, ctx, runtime, 0x244908u);
    if (call(rdram, ctx, runtime, 0x23B490u) != 0)
        ok = call(rdram, ctx, runtime, 0x23A9F8u) != 0 ? 1 : 0;
    if (ok) {
        call(rdram, ctx, runtime, 0x24B0B8u, {0x23B248u});
        call(rdram, ctx, runtime, 0x24E940u, {0x23B2C0u, 0x23B320u, 0x23B3B0u, 0x23B408u});
    } else {
        call(rdram, ctx, runtime, 0x244958u);
    }
    const uint32_t m = 0x735580u;
    ctx->f[0] = 0.0f;
    ctx->f[1] = 1.0f;
    const uint32_t flags = g.ld32(m + 0xCu) | 0x20003u;
    g.stf(m + 0x30u, 0.0f);
    g.stf(m, 1.0f);
    g.st32(m + 0xCu, flags);
    g.stf(m + 0x28u, 1.0f);
    g.stf(m + 0x14u, 1.0f);
    for (const uint32_t zero : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
        g.stf(m + zero, 0.0f);
    g.st32(0x6B4174u, 0xDEADDEADu);
    return ret(ctx, ok);
}
} // namespace fn_00238ae0

// ===== 0x238BD0 CloseThreeModules (was 00238bd0_CloseThreeModules.cpp) =====
// 0x238BD0 CloseThreeModules(): calls 0x23B508, 0x23A6D8 and 0x244958 one after the other (each gets the registers
// the one before left) and returns 1.
#include "ps2x_decomp.h"
namespace fn_00238bd0 {
PS2X_DECOMP(0x238BD0, CloseThreeModules, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x23B508u);
    call(rdram, ctx, runtime, 0x23A6D8u);
    call(rdram, ctx, runtime, 0x244958u);
    ret(ctx, 1);
}
} // namespace fn_00238bd0

// ===== 0x238C00 SetWordTo400 (was 00238c00_SetWordTo400.cpp) =====
// 0x238C00 SetWordTo400(obj): *p = 0x400; returns 1.
#include "ps2x_decomp.h"
namespace fn_00238c00 {
PS2X_DECOMP(0x238C00, SetWordTo400, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0x400u);
    ret(ctx, 1);
}
} // namespace fn_00238c00

// ===== 0x238C10 GetFreeSpace (was 00238c10_GetFreeSpace.cpp) =====
// 0x238C10 GetFreeSpace(out): when the buffer held at 0x6B3F20 exists, *out = (0x100000 - the count at gp-0x7144) *
// 4; returns the buffer.
#include "ps2x_decomp.h"
namespace fn_00238c10 {
PS2X_DECOMP(0x238C10, GetFreeSpace, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t buf = g.ld32(0x6B3F20u);
    const uint32_t used = g.ld32(gp - 0x7144);
    if (buf != 0)
        g.st32(arg(ctx, 0), (0x100000u - used) << 2);
    ret(ctx, buf);
}
} // namespace fn_00238c10

// ===== 0x238C38 Return1_238C38 (was 00238c38_Return1_238C38.cpp) =====
// 0x238C38 Return1_238C38(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_00238c38 {
PS2X_DECOMP(0x238C38, Return1_238C38, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_00238c38

// ===== 0x238C40 InstallHandlers5C0D78 (was 00238c40_InstallHandlers5C0D78.cpp) =====
// 0x238C40 InstallHandlers5C0D78(table, n): 0x238160(table, n, 0x5C0D78, 28): fills the n-entry function table with
// the default handler, then sets the entries listed by the 28 {index, handler} pairs at 0x5C0D78. Returns 1.
#include "ps2x_decomp.h"
namespace fn_00238c40 {
PS2X_DECOMP(0x238C40, InstallHandlers5C0D78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x238160u, {arg(ctx, 0), arg(ctx, 1), 0x5C0D78u, 0x1Cu});
    ret(ctx, 1);
}
} // namespace fn_00238c40

// ===== 0x238C68 BuildDisplayCopyPackets238C68 (was 00238c68_BuildDisplayCopyPackets238C68.cpp) =====
// 0x238C68 BuildDisplayCopyPackets238C68(display) (builds the four GS packets that copy a rendered frame to the
// display buffer, at 0x7036C0 / 0x703800 / 0x703940 / 0x703A80, and stores them at display +0x3C0..+0x3CC): the video
// mode at 0x703C90 has +0 / +4 the output width / height, +0x18 / +0x1C the frame width / height, +0x20 the depth and
// +0x24 bit 1 = no field offset. Texel steps are worked out first (width * 8 / frame width + 0.5, height * 8 and
// height * 16 / frame height + 0.5, through the soft-float 0x1F8088). Each packet n: a GIF tag (0x70000013) and A+D
// tag, FRAME (from display +0x10, or +0x360 for the second field of n = 2 / 3 when field offsets are on), XYOFFSET 0,
// SCISSOR all, TEST (Z always), ZBUF (display +0x1E0, no writes), DTHE (on for 16- or 4-bit), CLAMP region (the
// output size), TEX0 (display +0x60, or +0x1D0 for odd n; width / 64 as TBW, format 0xAA8 bits, the frame's
// pointer), TEX1 0x61, PRIM 0x16 (sprite, textured, UV), RGBAQ with Q 1.0, then the sprite: UV (step, 0) and
// (width * 16 + step, height * 16 + step) as fixed-point * 2^-14 (0x1F6B40 makes the steps floats; unsigned values
// with the top bit set convert in halves), XYZ2 0 and (frame width * 16, frame height * 16 << 16), then XYOFFSET_1
// (gp - 0x7B98), FRAME (display +0x60) and ZBUF (display +0x70) back. Each packet is written back from the cache
// (0x321B90(packet, packet + 0x1BF)). Returns the last packet's address.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00238c68 {
PS2X_DECOMP(0x238C68, BuildDisplayCopyPackets238C68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xE0);
    static const uint32_t kAt[9] = {0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30}; // s0-s7, fp
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[i < 8 ? 16 + i : 30], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    for (int k = 0; k < 3; ++k)
        g.stf(frame.at(0xC0u + 8u * k), ctx->f[20 + k]);
    auto sq = [&](uint32_t a, uint64_t lo, uint64_t hi) { st<uint64_t>(rdram, a & ~15u, lo); st<uint64_t>(rdram, (a & ~15u) + 8u, hi); };
    auto setQ = [&](int r, uint64_t lo, uint64_t hi) { std::memcpy(&ctx->r[r], &lo, 8); std::memcpy(reinterpret_cast<uint8_t *>(&ctx->r[r]) + 8, &hi, 8); };
    auto ld64 = [&](uint32_t a) { return ld<uint64_t>(rdram, a); };
    auto bits = [](float f) { uint32_t b; std::memcpy(&b, &f, 4); return b; };
    float *f = ctx->f;
    const uint32_t gp = reg(ctx, 28);
    const uint32_t sp = frame.at(0);
    const uint32_t display = reg(ctx, 4);
    const uint32_t mode = 0x703C90u;
    auto word = [&](uint32_t o) { return static_cast<int32_t>(g.ld32(mode + o)); };
    auto toInt = [&](float x) // 0x1F8088: float to int
    {
        f[12] = x;
        return static_cast<uint32_t>(call(rdram, ctx, runtime, 0x1F8088u));
    };
    auto toFloat = [&](uint32_t u) // 0x1F6B40: unsigned int to float
    {
        setReg64(ctx, 4, u);
        call(rdram, ctx, runtime, 0x1F6B40u);
        return f[0];
    };

    f[21] = 8.0f;
    f[20] = 0.5f;
    f[22] = fbits(0x38800000u); // 2^-14
    f[12] = cvtsw(word(0));
    f[0] = cvtsw(word(0x18));
    g.st32(sp, toInt(add_s(div_s(mul_s(f[12], f[21]), f[0]), f[20])));
    f[12] = cvtsw(word(4));
    f[0] = cvtsw(word(0x1C));
    g.st32(sp + 0x10u, toInt(add_s(div_s(mul_s(f[12], f[21]), f[0]), f[20])));
    f[0] = 16.0f;
    f[12] = cvtsw(word(4));
    f[1] = cvtsw(word(0x1C));
    const uint32_t step16 = toInt(add_s(div_s(mul_s(f[12], f[0]), f[1]), f[20]));

    static const uint32_t kPacket[4] = {0x7036C0u, 0x703800u, 0x703940u, 0x703A80u};
    // an unsigned value as a float, scaled by 2^-14 (cvt.s.w on a halved value when the top bit is set)
    auto fixed = [&](uint32_t v)
    {
        if (static_cast<int32_t>(v) >= 0)
            f[0] = mul_s(cvtsw(static_cast<int32_t>(v)), f[22]);
        else
        {
            f[0] = cvtsw(static_cast<int32_t>((v >> 1) | (v & 1u)));
            f[0] = add_s(f[0], f[0]);
            f[0] = mul_s(f[0], f[22]);
        }
        return bits(f[0]);
    };
    for (uint32_t n = 0; n < 4; ++n)
    {
        const uint32_t p = kPacket[n];
        const bool field = (g.ld32(mode + 0x24u) & 2u) == 0 && ((n >> 1) & 1u) != 0;
        sq(p, 0x70000013u, 0);
        sq(p + 0x10u, 0x1000000000008012ull, 0xEu); // A+D
        const uint32_t frameAt = display + (field ? 0x360u : 0x10u);
        const uint64_t fbp = static_cast<uint64_t>(static_cast<int64_t>(ld64(frameAt) << 17) >> 32);
        const uint64_t fr = sext(((static_cast<uint32_t>(fbp) & 0x1Fu) << 24) |
                                 (static_cast<uint32_t>(word(0x18) >> 6) << 16)) | (g.ld32(frameAt) & 0x1FFu);
        sq(p + 0x20u, fr, 0x4Cu);
        sq(p + 0x30u, 0, 0x18u);
        sq(p + 0x40u, 0x7FFF00007FFF0000ull, 0x40u);
        sq(p + 0x50u, 0x30000u, 0x47u);
        const uint64_t z = ld64(display + 0x1E0u);
        sq(p + 0x60u, (((z >> 24) & 0xFu) << 24) | (z & 0x1FFu) | 0x100000000ull, 0x4Eu);
        const int32_t depth = word(0x20);
        sq(p + 0x70u, (depth == 0x10 || depth == 4) ? 1u : 0u, 0x45u);
        const uint64_t clamp = (static_cast<uint64_t>(static_cast<int64_t>(word(4)) - 1) << 34) |
                               (static_cast<uint64_t>(static_cast<int64_t>(word(0)) - 1) << 14) | 0xAu;
        sq(p + 0x80u, clamp, 8u);
        const uint64_t t = ld64(display + ((n & 1u) ? 0x1D0u : 0x60u));
        const uint64_t tbw = static_cast<uint32_t>((static_cast<uint32_t>(word(0)) >> 6) << 14);
        const uint64_t tex0 = (static_cast<uint64_t>(sext(static_cast<uint32_t>((t >> 24) & 0x3Fu))) << 20) |
                              tbw | 0xAA8000000ull | sext(static_cast<uint32_t>(t & 0x1FFu) << 5);
        sq(p + 0x90u, tex0, 6u);
        sq(p + 0xA0u, 0x61u, 0x14u);
        sq(p + 0xB0u, 0x16u, 0);
        sq(p + 0xC0u, 0x3F80000000000000ull, 1u);

        f[20] = f[22];
        f[0] = mul_s(toFloat(g.ld32(sp)), f[20]);
        const uint32_t s0 = bits(f[0]);
        f[0] = mul_s(toFloat(field ? step16 : g.ld32(sp + 0x10u)), f[20]);
        const uint32_t t0 = bits(f[0]);
        sq(p + 0xD0u, (static_cast<uint64_t>(t0) << 32) | s0, 2u); // UV
        sq(p + 0xE0u, 0, 5u);
        const uint32_t u1 = fixed((static_cast<uint32_t>(word(0)) << 4) + g.ld32(sp));
        const uint32_t v1 = fixed((static_cast<uint32_t>(word(4)) << 4) + (field ? step16 : g.ld32(sp + 0x10u)));
        sq(p + 0xF0u, (static_cast<uint64_t>(v1) << 32) | u1, 2u);
        sq(p + 0x100u, sext((static_cast<uint32_t>(word(0x1C)) << 20) | (static_cast<uint32_t>(word(0x18)) << 4)), 5u);
        sq(p + 0x110u, ld64(gp - 0x7B98u), 0x18u);
        sq(p + 0x120u, ld64(display + 0x60u), 0x4Cu);
        const uint64_t zb = ld64(display + 0x70u);
        sq(p + 0x130u, zb, 0x4Eu);
        setReg64(ctx, 6, sext(p + 0x110u));
        setReg64(ctx, 7, sext(p + 0x120u));
        setQ(8, zb, 0x4Eu);
        setReg64(ctx, 9, 0x4Eu);
        call(rdram, ctx, runtime, 0x321B90u, {p, p + 0x1BFu}); // write the packet back from the cache
    }
    for (uint32_t n = 0; n < 4; ++n)
        g.st32(display + 0x3C0u + 4u * n, kPacket[n]);

    for (int i = 0; i < 9; ++i)
        std::memcpy(&ctx->r[i < 8 ? 16 + i : 30], &rdram[frame.at(kAt[i])], 16);
    for (int k = 0; k < 3; ++k)
        f[20 + k] = g.ldf(frame.at(0xC0u + 8u * k));
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x20)));
    ret(ctx, kPacket[3]);
}
} // namespace fn_00238c68
