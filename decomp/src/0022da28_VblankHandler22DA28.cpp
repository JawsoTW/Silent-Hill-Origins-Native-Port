// 0x22DA28 VblankHandler22DA28(cause): the GS driver's interrupt handler (installed by 0x22FC60). Runs with the
// driver's gp (the word at 0x6B3F14), puts the caller's back and enables interrupts (ei) before returning 0.
//   Each call first counts frames in the byte at 0x6B3F09 while below the byte at gp - 0x7BFC (not past 0xFE);
//   below that limit it does nothing else.
//   Otherwise, for cause 2 with a buffer swap pending (byte 0x6B415C, cleared; the frame count restarts at 1): reads
//   the field bit from CSR (0x12001000 bit 13), sets the display registers through 0x294A80 with the record at
//   +0x350 / +0 (+0x28 for buffer 1, byte 0x6B4130) of the driver block (0x6B3EFC) and writes DISPFB / DISPLAY
//   (0x12000070 / 0x12000080) from block +0x3B0 / +0x340 (field set / not; buffer 1) or +0x3A0 / +0x330 (buffer 0).
//   With byte 0x6B4131 set it notes the field in 0x6B4132 (0 when set, else 1) and puts the other field (bit 3) into
//   the frame registers of the drawn buffer (+0x1F4 / +0x274 for buffer 1, +0x84 / +0x104 for buffer 0).
//   Then starts the next DMA chain from block +0x3C0 + 4 * (field | buffer) on channel 2 (TADR, QWC 0, CHCR 0x104)
//   and counts it (byte 0x6B3EF8), or with none calls 0x22D460(-1).
// The game reads the buffer byte 0x6B4130 also as gp - 0x6F40 on some paths (the same byte); the code keeps both.
#include "ps2x_decomp.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

// port 9612 (12-17 1:03 AM CT, native graphics list step 5: "let's continue with step 5"). The vblank's own GS
// chain (the display flip's field registers, below) was counted in flight like 9610's list transfers, so the paused
// list only went on once the emulated DMA-end interrupt ran the runner (0x22D460, mode 2). Our transfer ends inside
// the CHCR write: with the GS front end off it is now not counted, and the list goes on at once the way the game
// itself does when there is no chain (0x22D460(-1)). PS2X_9612_OFF=1: counted as before. Uses 9610's helpers
// (ps2_memory.cpp), so it is also off with PS2X_9610_OFF=1 or the GS front end on.
void ps2xKickBegin9610(void);
uint32_t ps2xKickEnd9610(uint32_t causes);
static int on9612(void)
{
    static int s_on = -1;
    if (s_on < 0)
    {
        const char *e = std::getenv("PS2X_9612_OFF");
        s_on = (e && e[0] == '1') ? 0 : 1;
        std::fprintf(stderr, "[gs] port 9612: the vblank's GS chain finishes in its own turn, the list goes on at once (PS2X_9612_OFF=1: off)%s\n",
                     s_on ? "" : " - OFF");
    }
    return s_on;
}

PS2X_DECOMP(0x22DA28, VblankHandler22DA28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    for (int i = 0; i < 3; ++i) // s0 at 0x30, s1 0x20, s2 0x10
        std::memcpy(&rdram[frame.at(0x10u * (3 - i))], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    constexpr uint32_t kFrames = 0x6B3F09u, kSwap = 0x6B415Cu, kBuffer = 0x6B4130u;
    const uint64_t callerGp = reg64(ctx, 28);
    setReg64(ctx, 18, callerGp);
    const uint32_t gp = g.ld32(0x6B3F14u);
    setReg(ctx, 28, gp);
    const uint32_t bufferGp = gp - 0x6F40u; // the byte at 0x6B4130 as the game also reaches it through gp
    auto finish = [&] {
        setReg64(ctx, 28, callerGp);
        ctx->cop0_status |= 0x10000u; // ei
        for (int i = 0; i < 3; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(0x10u * (3 - i))], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg(ctx, 2, 0);
        ctx->pc = reg(ctx, 31);
    };

    const uint32_t frames = g.ld8(kFrames), limit = g.ld8(gp - 0x7BFCu);
    setReg(ctx, 5, frames);
    setReg(ctx, 3, limit);
    if (frames < limit)
    {
        if (limit < 0xFFu)
            g.st8(kFrames, static_cast<uint8_t>(frames + 1u));
        return finish();
    }
    setReg(ctx, 2, 2);
    if (reg64(ctx, 4) != 2 || g.ld8(kSwap) == 0)
        return finish();
    g.st8(kSwap, 0);
    g.st8(kFrames, 1);

    // the field (CSR bit 13) and the display registers
    const uint32_t block = g.ld32(0x6B3EFCu);
    setReg(ctx, 16, block);
    setReg(ctx, 3, 0x12001000u);
    const uint64_t csr = g.ld64(0x12001000u);
    const uint32_t field = static_cast<uint32_t>(csr >> 12) & 2u;
    setReg(ctx, 17, field);
    setReg(ctx, 2, 0x28);
    const uint32_t buffer1 = g.ld8(kBuffer) & 1u;
    const uint32_t offset = buffer1 * 0x28u;
    ctx->lo = sext(offset);
    ctx->hi = 0;
    uint32_t buffer;
    if (field != 0)
    {
        call(rdram, ctx, runtime, 0x294A80u, {block + offset + 0x350u});
        buffer = g.ld8(bufferGp);
    }
    else
    {
        setReg(ctx, 3, offset);
        call(rdram, ctx, runtime, 0x294A80u, {offset + block});
        buffer = g.ld8(kBuffer);
    }
    const uint32_t regs = buffer != 0 ? (field != 0 ? 0x3B0u : 0x340u) : (field != 0 ? 0x3A0u : 0x330u);
    const uint64_t dispfb = g.ld64(block + regs);
    g.st64(0x12000070u, dispfb);
    const uint64_t display = g.ld64(block + regs + 8u);
    g.st64(0x12000080u, display);
    setReg64(ctx, 4, dispfb);
    setReg(ctx, 3, 0x12000080u);

    // the field for the next frame
    uint32_t bufferNow;
    if (g.ld8(0x6B4131u) == 0)
        bufferNow = g.ld8(bufferGp);
    else
    {
        uint32_t b;
        if (field != 0)
        {
            g.st8(0x6B4132u, 0);
            b = g.ld8(bufferGp);
        }
        else
        {
            g.st8(0x6B4132u, 1);
            b = g.ld8(kBuffer);
        }
        const uint32_t other = (field ^ 2u) << 2; // bit 3: the other field
        const uint32_t r1 = b != 0 ? 0x1F4u : 0x84u, r2 = b != 0 ? 0x274u : 0x104u;
        const uint32_t w1 = (g.ld32(block + r1) & 0xFFFFFFF7u) | other;
        const uint32_t w2 = (g.ld32(block + r2) & 0xFFFFFFF7u) | other;
        g.st32(block + r1, w1);
        g.st32(block + r2, w2);
        setReg(ctx, 3, other);
        setReg(ctx, 4, w2);
        setReg(ctx, 5, w1);
        bufferNow = g.ld8(kBuffer);
    }

    // the next DMA chain on channel 2
    const uint32_t slot = block + ((field | (bufferNow & 1u)) << 2);
    const uint32_t chain = g.ld32(slot + 0x3C0u);
    setReg(ctx, 3, chain);
    if (chain != 0)
    {
        const bool native9612 = on9612() != 0;
        if (native9612)
            ps2xKickBegin9610(); // port 9612
        g.st32(0x1000A030u, chain); // D2_TADR
        g.st32(0x1000A020u, 0);     // D2_QWC
        g.st32(0x1000A000u, 0x104); // D2_CHCR: chain mode, start
        if (native9612 && ps2xKickEnd9610(4u) != 0u) // port 9612: it ended in the write: not in flight, the list goes on
            call(rdram, ctx, runtime, 0x22D460u, {0xFFFFFFFFu});
        else
        {
            g.st8(0x6B3EF8u, static_cast<uint8_t>(g.ld8(0x6B3EF8u) + 1u));
            setReg(ctx, 4, 0x1000A020u);
            setReg(ctx, 3, 0x1000A000u);
        }
    }
    else
        call(rdram, ctx, runtime, 0x22D460u, {0xFFFFFFFFu});
    finish();
}
