// 0x22D460 RunGsCommandList(mode): runs the queued GS transfer commands {word0 (kind in the low byte), word1} from
// the current one *0x6B3F00 up to the end, until a transfer is in flight. Called with mode -1 from normal code and
// with 0 / 1 / 2 from the DMA interrupt (then it uses the library's gp *0x6B3F14, puts the caller's back and turns
// interrupts on after; 1 and 2 also count one finished transfer off the in-flight count, byte *0x6B3EF8).
// Nothing runs while transfers are in flight, at the end (gp-0x716C, = 0x6B3F04) or while paused (*0x6B415C).
// The kinds:
//  0x01 / 0x02: a VIF1 (0x10009000) / GIF (0x1000A000) DMA of word1: a chain (word0 & 0x300: TADR = word1, CHCR
//       0x101 / 0x100 | (word0 & 0x1300) >> 6) or a normal one (MADR = word1, QWC = (word0 & 0x0FFFF000) >> 12);
//       0x02 first waits until no channel / path is busy and clears GIF mode. One more in flight.
//  0x21: both at once after the wait: a GIF tag {0x06008000} into the GIF FIFO, then (once GIF path 3 is masked,
//       GIF_STAT bit 1) GIF chain from the next command's word1 and, once the GIF FIFO has data, VIF1 chain from
//       this one's word1; uses two commands, two in flight.
//  0x40 / 0x41: pause with word1 as the resume command (*0x6B3EFC), count down *0x6B415D; 0x40 clears the flag at
//       gp-0x6F40, 0x41 sets the one at 0x6B4130.
//  0x42: a counter at word1 goes down by (word0 & 0x0FFFF000) >> 12, or by 1 when that is 0.
//  0x4F: a callback word1(interrupt?) whose 0 result puts one transfer in flight (so the list waits for it).
//  0x7F: jump: the next command is word1.  Others (0x43 included): skipped.
// Returns -1.
#include "ps2x_decomp.h"
#include <chrono> // port 5535
#include <cstdio>

// port 9610 (ps2_memory.cpp): a transfer that ends inside the CHCR write isn't counted in flight (GS front end off)
void ps2xKickBegin9610(void);
uint32_t ps2xKickEnd9610(uint32_t causes);

namespace ps2x_decomp
{
    // port 5534 (ps2x_decomp.cpp): pollStop that also works inside an interrupt handler (this runs from the vblank one)
    void pollStopAnyDepth(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt);
}

// port 5535 (12-03, log only): with all hand-written code (and 5534) the vblank handler still spun here forever with
// the clock running. When one wait or the command loop goes on for over 2 s this says which, with the registers
// it reads, the queue (current / end / in flight / paused) and the command words; again every 5 s while it lasts.
static bool say5535(const char *where, uint64_t spins)
{
    static std::chrono::steady_clock::time_point s_last{};
    const auto now = std::chrono::steady_clock::now();
    if (s_last.time_since_epoch().count() != 0 && now - s_last < std::chrono::seconds(5))
        return false;
    s_last = now;
    std::fprintf(stderr, "[decomp] port 5535: RunGsCommandList stuck in %s (%llu turns): ", where, static_cast<unsigned long long>(spins));
    return true;
}

PS2X_DECOMP(0x22D460, RunGsCommandList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xE0); // the caller's gp at +0, the GIF tag at +0x10, mode / 1 kept at +0x20 / +0x30
    const uint32_t mode = arg(ctx, 0);
    constexpr uint32_t kInFlight = 0x6B3EF8u, kCurrent = 0x6B3F00u, kPaused = 0x6B415Cu;
    // DMA / GIF / VIF1 registers
    constexpr uint32_t kVif1Chcr = 0x10009000u, kVif1Madr = 0x10009010u, kVif1Qwc = 0x10009020u, kVif1Tadr = 0x10009030u;
    constexpr uint32_t kGifChcr = 0x1000A000u, kGifMadr = 0x1000A010u, kGifQwc = 0x1000A020u, kGifTadr = 0x1000A030u;
    constexpr uint32_t kGifMode = 0x10003010u, kGifStat = 0x10003020u, kVif1Stat = 0x10003C00u, kGifFifo = 0x10005000u;

    g.st32(frame.at(0), 0);
    if (mode != 0xFFFFFFFFu)
    {
        g.st32(frame.at(0), reg(ctx, 28));
        setReg(ctx, 28, g.ld32(0x6B3F14u)); // the library's gp
    }
    const uint32_t gp = reg(ctx, 28);
    auto finish = [&] {
        if (mode != 0xFFFFFFFFu)
        {
            setReg(ctx, 28, g.ld32(frame.at(0)));
            ctx->cop0_status |= 0x10000u; // sync; ei
        }
        ret(ctx, 0xFFFFFFFFu);
    };
    if (mode - 1 < 2 && g.ld8(kInFlight) != 0)
        g.st8(kInFlight, static_cast<uint8_t>(g.ld8(kInFlight) - 1));
    if (g.ld8(kInFlight) != 0 || g.ld32(kCurrent) == g.ld32(0x6B3F04u) || g.ld8(kPaused) != 0)
        return finish();

    const uint64_t tag[2] = {0x06008000u, 0}; // pcpyld: a GIF tag, PATH3 image mode
    g.st64(frame.at(0x10u), tag[0]);
    g.st64(frame.at(0x18u), tag[1]);
    // waits until VIF1 / GIF DMA, the VIF1 FIFO and VU1 are idle and GIF paths 1-2 are not busy; leaves the registers
    // as the game's loop does
    auto waitIdle = [&] {
        const auto start5535 = std::chrono::steady_clock::now();
        uint64_t spins5535 = 0;
        for (;;)
        {
            if ((++spins5535 & 0xFFFFu) == 0 && std::chrono::steady_clock::now() - start5535 > std::chrono::seconds(2) &&
                say5535("the wait for idle", spins5535))
                std::fprintf(stderr, "VIF1_CHCR %08x GIF_CHCR %08x VIF1_STAT %08x VPU_STAT %08x GIF_STAT %08x\n",
                             g.ld32(kVif1Chcr), g.ld32(kGifChcr), g.ld32(kVif1Stat), ctx->vu0_vpu_stat, g.ld32(kGifStat));
            uint32_t busy = (g.ld32(kVif1Chcr) >> 8) & 1;
            if (g.ld32(kGifChcr) & 0x100u)
                busy |= 2;
            if (g.ld32(kVif1Stat) & 0x1F000003u)
                busy |= 4;
            if (ctx->vu0_vpu_stat & 0x100u)
                busy |= 8;
            if ((g.ld32(kGifStat) & 0xC00u) == 0 && busy == 0)
                break;
            pollStopAnyDepth(rdram, ctx, runtime); // port 5534: the clock and the DMA / GS ends go on meanwhile
        }
        setReg(ctx, 4, 0); // a0-a2 as the loop leaves them, a3 / t0-t3 the registers' addresses
        setReg(ctx, 5, 0);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, kGifStat);
        setReg(ctx, 8, 0x1F000003u);
        setReg(ctx, 9, kVif1Stat);
        setReg(ctx, 10, kGifChcr);
        setReg(ctx, 11, kVif1Chcr);
    };
    // a DMA of a command's word1 on a channel (chain or normal by word0)
    auto startDma = [&](uint32_t command, uint32_t chcr, uint32_t madr, uint32_t qwc, uint32_t tadr, uint32_t direction) {
        const uint32_t word0 = g.ld32(command);
        if (word0 & 0x300u)
        {
            g.st32(tadr, g.ld32(command + 4u));
            g.st32(qwc, 0);
            g.st32(chcr, ((g.ld32(command) & 0x1300u) >> 6) | direction);
        }
        else
        {
            setReg(ctx, 4, g.ld32(command + 4u));
            setReg(ctx, 5, direction);
            g.st32(madr, g.ld32(command + 4u));
            g.st32(qwc, (g.ld32(command) & 0x0FFFF000u) >> 12);
            g.st32(chcr, direction);
        }
    };

    uint32_t command = g.ld32(kCurrent);
    setReg(ctx, 6, command); // a2 (a callback sees it)
    const auto start5535 = std::chrono::steady_clock::now();
    uint64_t turns5535 = 0;
    for (;;)
    {
        if ((++turns5535 & 0xFFFFu) == 0 && std::chrono::steady_clock::now() - start5535 > std::chrono::seconds(2) &&
            say5535("the command loop", turns5535))
            std::fprintf(stderr, "command %08x: %08x %08x %08x %08x, end %08x, in flight %u, paused %u\n", command,
                         g.ld32(command), g.ld32(command + 4u), g.ld32(command + 8u), g.ld32(command + 0xCu),
                         g.ld32(gp - 0x716Cu), g.ld8(kInFlight), g.ld8(kPaused));
        const uint32_t word0 = g.ld32(command);
        uint32_t next = g.ld32(gp - 0x7170u) + 8u; // the current command (gp-relative), + 8
        switch (word0 & 0xFFu)
        {
        case 0x21:
        {
            waitIdle();
            runtime->Store128(rdram, ctx, kGifFifo, _mm_set_epi64x(static_cast<int64_t>(tag[1]), static_cast<int64_t>(tag[0])));
            for (uint64_t spins5535 = 0; (g.ld32(kGifStat) & 2u) == 0; ++spins5535)
            {
                if ((spins5535 & 0xFFFFFu) == 0xFFFFFu && say5535("the wait for PATH3 masked", spins5535))
                    std::fprintf(stderr, "GIF_STAT %08x GIF_CHCR %08x VIF1_CHCR %08x\n", g.ld32(kGifStat), g.ld32(kGifChcr), g.ld32(kVif1Chcr));
                pollStopAnyDepth(rdram, ctx, runtime); // port 5534; until PATH3 is masked
            }
            g.st32(kGifMode, 4);
            const uint32_t at = g.ld32(kCurrent);
            g.st32(kGifTadr, g.ld32(at + 0xCu));
            g.st32(kGifQwc, 0);
            ps2xKickBegin9610(); // port 9610
            g.st32(kGifChcr, 0x104u);
            const uint32_t gifDone9610 = ps2xKickEnd9610(4u);
            g.st32(kVif1Tadr, g.ld32(at + 4u));
            g.st32(kVif1Qwc, 0);
            for (uint64_t spins5535 = 0; (g.ld32(kGifStat) & 0x1F000000u) == 0; ++spins5535)
            {
                if ((spins5535 & 0xFFFFFu) == 0xFFFFFu && say5535("the wait for GIF FIFO data", spins5535))
                    std::fprintf(stderr, "GIF_STAT %08x GIF_CHCR %08x VIF1_CHCR %08x\n", g.ld32(kGifStat), g.ld32(kGifChcr), g.ld32(kVif1Chcr));
                pollStopAnyDepth(rdram, ctx, runtime); // port 5534; until the GIF FIFO has data (GIF_STAT FQC)
            }
            ps2xKickBegin9610(); // port 9610
            g.st32(kVif1Chcr, 0x145u);
            const uint32_t done9610 = gifDone9610 | ps2xKickEnd9610(2u);
            const uint32_t after = g.ld32(kCurrent) + 8u;
            const uint8_t inFlight = static_cast<uint8_t>(g.ld8(kInFlight) + 2 - ((done9610 >> 1) & 1u) - ((done9610 >> 2) & 1u));
            g.st32(kCurrent, after);
            g.st8(kInFlight, inFlight);
            next = g.ld32(gp - 0x7170u) + 8u;
            break;
        }
        case 0x02:
            waitIdle();
            g.st32(kGifMode, 0);
            setReg(ctx, 6, g.ld32(kCurrent));
            ps2xKickBegin9610(); // port 9610
            startDma(g.ld32(kCurrent), kGifChcr, kGifMadr, kGifQwc, kGifTadr, 0x100u);
            if (ps2xKickEnd9610(4u) == 0u)
                g.st8(kInFlight, static_cast<uint8_t>(g.ld8(kInFlight) + 1));
            next = g.ld32(gp - 0x7170u) + 8u;
            break;
        case 0x01:
            ps2xKickBegin9610(); // port 9610
            startDma(command, kVif1Chcr, kVif1Madr, kVif1Qwc, kVif1Tadr, 0x101u);
            if (ps2xKickEnd9610(2u) == 0u)
                g.st8(kInFlight, static_cast<uint8_t>(g.ld8(kInFlight) + 1));
            next = g.ld32(gp - 0x7170u) + 8u;
            break;
        case 0x40:
        case 0x41:
        {
            const uint32_t resume = g.ld32(command + 4u);
            g.st8(kPaused, 1);
            g.st32(0x6B3EFCu, resume);
            const uint8_t count = g.ld8(0x6B415Du);
            if ((word0 & 0xFFu) == 0x40)
                g.st8(gp - 0x6F40u, 0);
            else
                g.st8(0x6B4130u, 1);
            g.st8(0x6B415Du, static_cast<uint8_t>(count - 1));
            next = g.ld32(gp - 0x7170u) + 8u;
            break;
        }
        case 0x42:
        {
            const uint32_t by = (word0 & 0x0FFFF000u) >> 12;
            const uint32_t counter = g.ld32(command + 4u);
            setReg(ctx, 4, counter);
            g.st32(counter, g.ld32(counter) - (by != 0 ? by : 1u));
            next = g.ld32(kCurrent) + 8u;
            break;
        }
        case 0x43:
            next = g.ld32(kCurrent) + 8u;
            break;
        case 0x4F:
        {
            const uint32_t result = call(rdram, ctx, runtime, g.ld32(command + 4u), {mode != 0xFFFFFFFFu ? 1u : 0u});
            g.st8(kInFlight, result == 0 ? 1 : 0);
            next = g.ld32(kCurrent) + 8u;
            break;
        }
        case 0x7F:
            next = g.ld32(command + 4u);
            break;
        default:
            break;
        }
        g.st32(kCurrent, next);
        if (g.ld8(kInFlight) != 0)
            return finish();
        command = g.ld32(kCurrent);
        setReg(ctx, 6, command);
        if (command == g.ld32(gp - 0x716Cu) || g.ld8(kPaused) != 0)
            return finish();
    }
}
