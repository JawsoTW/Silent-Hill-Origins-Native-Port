// 0x22DCE8 FlushPacketBuffer(): ends the frame's double-buffered GS packet (a scratchpad half at *0x6B3EA8, written
// up to *0x6B412C) and sends it to main RAM, then moves the chain bookkeeping on. With nothing open (*0x6B3EF4 == 0)
// it only runs the queued kicks (0x22D380, when *0x6B3F10 != *0x6B3F12).
//  - an open packet that was started as a chain (state < 0): its tag at *0x6B3EF0 (uncached, | 0x20000000) gets the
//    qword count {0x10000000 | n, 0x50000000 | n} (n = the packet's qwords - 1); an empty one is taken back off the
//    RAM end *0x6B3EAC (-16). The open mark is cleared and the sign bit of the state taken off.
//  - the packet's end: with the open tag *(gp-0x6F10) / *0x6B4160 set (and *(gp-0x717C) not 0x102) a DMA END tag
//    {0x70000000, 0} goes there and a 4-qword trailer at the buffer (a DMA END tag for 3 qwords with GIF data, then
//    the register writes 0xE / 0x7F, then the VIF codes 0x13000000 FLUSHA / 0x06000000); else just one END tag
//    {0x70000000, 0 or 0x06000000}. The buffer's write end (gp-0x6F44) is set after the trailer.
//  - when the buffer holds anything, it goes by DMA channel 8 (scratchpad -> RAM: 0x1000D000; a busy channel is first
//    held with D_PCR 0x100 and waited for) from the half's start to the RAM end, which moves on; the halves swap.
//  - the chain lists: the last record (*0x6B3EBC) is closed with {0x1121 tag at *(gp-0x71B4), next 0x122} when
//    *(gp-0x71BC) is set, else its first word = the state; its second word = *0x6B3EB0. The new frame's record
//    pointers move on from *0x6B3EE4 / *0x6B3EE8 / *0x6B3EEC / *0x6B3EF4, which are cleared.
// Then the queued kicks run (0x22D380) as above.
#include "ps2x_decomp.h"
#include "ps2x_pkt_12408.h" // port 12408

PS2X_DECOMP(0x22DCE8, FlushPacketBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    const uint32_t gp = reg(ctx, 28);
    constexpr uint32_t kBufStart = 0x6B3EA8u, kRamEnd = 0x6B3EACu, kOpenTag = 0x6B3EF0u, kState = 0x6B3EF4u;
    constexpr uint32_t kBufEnd = 0x6B412Cu, kEndTag = 0x6B4160u, kKickHead = 0x6B3F10u, kKickTail = 0x6B3F12u;
    auto st128 = [&](uint32_t addr, uint64_t lo, uint64_t hi) {
        addr &= ~0xFu;
        if (PS2Runtime::isSpecialAddress(addr))
            runtime->Store128(rdram, ctx, addr, _mm_set_epi64x(static_cast<int64_t>(hi), static_cast<int64_t>(lo)));
        else
        {
            std::memcpy(rdram + (ps2xRamOff9711(addr)), &lo, 8);
            std::memcpy(rdram + (ps2xRamOff9711(addr + 8u)), &hi, 8);
        }
    };
    auto runKicks = [&](uint16_t head, uint16_t tail) {
        if (head == tail)
            return ret(ctx, tail);
        call(rdram, ctx, runtime, 0x22D380u);
        retVoid(ctx);
    };

    const int32_t state = static_cast<int32_t>(g.ld32(kState));
    if (state == 0)
        return runKicks(g.ld16(kKickHead), g.ld16(kKickTail));
    uint32_t endTag = g.ld32(gp - 0x6F10u);
    if (state < 0)
    {
        const uint32_t start = g.ld32(kBufStart), ramEnd = g.ld32(kRamEnd), open = g.ld32(kOpenTag);
        const uint32_t qwords = ((ramEnd - open) + (g.ld32(kBufEnd) - start)) >> 4;
        const uint32_t n = qwords - 1;
        if (n != 0)
            st128(open | 0x20000000u, n | 0x10000000u, static_cast<uint64_t>(n | 0x50000000u) << 32);
        else
            g.st32(kRamEnd, ramEnd - 0x10u);
        setReg(ctx, 5, ramEnd); // a1 / a2 as the game leaves them (the kick code's callee sees them)
        setReg(ctx, 6, open);
        g.st32(kOpenTag, 0);
        g.st32(kState, g.ld32(kState) & 0x7FFFFFFFu);
        endTag = g.ld32(kEndTag);
    }
    if (endTag != 0)
        setReg(ctx, 8, 0); // t0
    if (endTag != 0 && g.ld32(gp - 0x717Cu) != 0x102u)
    {
        setReg(ctx, 6, 0x13000000u); // a2 / a3: the trailer's words
        setReg(ctx, 7, 0x06000000u);
        st128(endTag, 0x70000000u, 0); // END
        const uint32_t at = g.ld32(kBufEnd);
        st128(at, 0x70000003u, 0x5000000211000000ull);       // DMA END, 3 qwords; GIF tag data
        g.st32(kBufEnd, at + 0x10u);
        st128(at + 0x10u, 0x1000000000008001ull, 0xEu);       // a register write (0xE)
        g.st32(kBufEnd, at + 0x20u);
        st128(at + 0x20u, 0, 0x7Fu);                          // and 0x7F
        g.st32(kBufEnd, at + 0x30u);
        st128(at + 0x30u, 0x13000000u, 0x06000000u);          // VIF codes: FLUSHA, MSKPATH3 0
        g.st32(gp - 0x6F44u, at + 0x40u);
    }
    else
    {
        const uint32_t at = g.ld32(kBufEnd);
        st128(at, 0x70000000u, endTag != 0 ? 0u : 0x06000000u);
        g.st32(kBufEnd, at + 0x10u);
    }
    g.st32(0x6B4164u, 0);
    const uint32_t bufEnd = g.ld32(kBufEnd);
    const uint32_t bytes = bufEnd != 0 ? bufEnd - g.ld32(kBufStart) : 0u;
    setReg(ctx, 9, bytes); // t1
    if (bytes != 0)
    {
        if (g.ld32(0x1000D000u) & 0x100u)
        {
            g.st32(0x1000E020u, 0x100u); // D_PCR: hold channel 8; sync; sync.p
            // PS2RECOMP-QUIRK: the game then waits (bc0f) until the channel stops; PS2Recomp never takes bc0f, so
            // there is no wait here (no state changes either way).
        }
        g.st32(0x1000E010u, 0x100u); // D_STAT: clear channel 8
        const uint32_t start = g.ld32(kBufStart), ramEnd = g.ld32(kRamEnd);
        if (ps2x_pkt_12408::halvesInRam()) // port 12408: the halves are in main RAM: copied, no scratchpad DMA
            ps2x_pkt_12408::copyHalf(g, start, ramEnd, bytes);
        else
        {
            g.st32(0x1000D080u, start);       // SADR
            g.st32(0x1000D010u, ramEnd);      // MADR
            g.st32(0x1000D020u, bytes >> 4);  // QWC
            g.st32(0x1000D000u, 0x100u);      // CHCR: start
        }
        setReg(ctx, 6, 0x100u);           // a2 / a3 / t0 as the game leaves them
        setReg(ctx, 7, ramEnd);
        setReg(ctx, 8, start);
        uint32_t newRamEnd = g.ld32(kRamEnd);
        const uint32_t tag = g.ld32(0x6B4164u); // (always 0 here: cleared above)
        if (tag != 0)
        {
            if (ps2x_pkt_12408::insideHalves(tag))
            {
                g.st32(0x6B4164u, (ramEnd + (tag - start)) | 0x20000000u);
                newRamEnd = g.ld32(kRamEnd);
            }
            else
                newRamEnd = g.ld32(gp - 0x71C4u);
        }
        const uint32_t other = g.ld32(kBufStart) ^ 0x2000u;
        g.st32(kRamEnd, newRamEnd + bytes);
        g.st32(kBufEnd, other);
        g.st32(kBufStart, other);
    }
    if (const uint32_t closeWith = g.ld32(0x6B3EB8u))
    {
        uint32_t second;
        if (g.ld32(gp - 0x71BCu) != 0)
        {
            g.st32(g.ld32(gp - 0x71B4u), 0x1121u);
            g.st32(g.ld32(0x6B3EBCu) + 4u, g.ld32(0x6B3EB0u));
            const uint32_t record = g.ld32(0x6B3EBCu);
            g.st32(0x6B3EBCu, record + 8u);
            g.st32(record + 8u, 0x122u);
            second = g.ld32(gp - 0x71BCu);
        }
        else
        {
            g.st32(g.ld32(0x6B3EBCu), closeWith);
            second = g.ld32(0x6B3EB0u);
        }
        g.st32(g.ld32(0x6B3EBCu) + 4u, second);
    }
    const uint32_t records = g.ld32(0x6B3EE4u), firstWord = g.ld32(0x6B3EE8u), third = g.ld32(0x6B3EECu);
    const uint32_t newState = g.ld32(kState);
    g.st32(0x6B3EBCu, records);
    g.st32(0x6B3EB0u, firstWord);
    g.st32(0x6B3EB8u, newState);
    g.st32(0x6B3EB4u, third);
    g.st32(gp - 0x718Cu, records + 8u);
    if (third != 0)
        g.st32(0x6B3EE4u, records + 0x10u);
    setReg(ctx, 4, third); // a0 / a1
    setReg(ctx, 5, records + 8u);
    const uint16_t head = g.ld16(kKickHead), tail = g.ld16(kKickTail);
    g.st32(kEndTag, 0);
    g.st32(kBufEnd, 0);
    g.st32(0x6B3EE8u, 0);
    g.st32(0x6B3EECu, 0);
    g.st32(gp - 0x717Cu, 0);
    runKicks(head, tail);
}
