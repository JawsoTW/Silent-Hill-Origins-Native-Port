// 0x295218 GsSyncStoreImage(packet, dest) (graphics library, sceGsSyncStoreImage): reads a rectangle of GS memory back
// into main RAM through VIF1. packet is the 7-quadword GIF packet (BITBLTBUF at +0x20, TRXREG at +0x40 with the
// width in bits 0-11 and the height in bits 32-43).
//  1. Size by pixel format (BITBLTBUF bits 24-29): 32-bit, 24-bit, 16-bit (0x02 / 0x0A / 0x32 / 0x3A), 8-bit
//     (0x13 / 0x1B), 4-bit (0x14 / 0x24 / 0x2C); 0x30 / 0x31 as 32 / 24; other formats size 0. bytes = w * h * bpp:
//     whole quadwords split into blocks of 8 (s2) and the rest (s1), the odd bytes (s3). With odd bytes the height
//     is padded (to 4 rows for 32-bit, 16 for 24-bit, else 8) and written back to TRXREG (uncached), and the extra
//     quadwords of the padding (s6) are read and dropped.
//  2. Waits for VIF1 DMA (CHCR bit 8), masks the GS interrupts (GsGetIMR / GsPutIMR | 0x200), clears CSR FINISH,
//     sends the packet (QWC 7, CHCR 0x101) and waits for that DMA and for FINISH (CSR bit 1).
//  3. Turns the bus around (VIF1_STAT FDR, BUSDIR = 1), DMAs the 8-quadword blocks to dest (CHCR 0x100), then reads
//     the rest from the VIF1 FIFO by hand (each after FQC != 0), the odd bytes through the stack, drops the padding.
//  4. Turns the bus back (VIF1_STAT = 0, BUSDIR = 0), puts the IMR back, CSR = 2, sends the quadword at 0x67E7A0 to
//     the FIFO and returns 0.
// Every wait shares one budget of 0x1000000 polls (s0). Running out: VIF1 DMA -> message 0x6AD1F0; FINISH ->
// 0x6AD228 and the 0x67E7A0 quadword to the FIFO; the read-back DMA -> 0x6AD258, the FIFO -> 0x6AD298, both then
// resetting the GS side (CSR 0x100, BUSDIR 0, GIF CTRL 1, VIF1 FBRST 1). All return -1.
#include "ps2x_decomp.h"

namespace ps2x_decomp
{
    // port 5534 (ps2x_decomp.cpp): pollStop that also works inside an interrupt handler
    void pollStopAnyDepth(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt);
}
#include <cstring>

PS2X_DECOMP(0x295218, GsSyncStoreImage, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    static const int kSave[7] = {16, 17, 18, 19, 20, 21, 22};
    for (int i = 0; i < 7; ++i)
        st<uint64_t>(rdram, frame.at(0x10u * (i + 1)), reg64(ctx, kSave[i]));
    st<uint64_t>(rdram, frame.at(0x80), reg64(ctx, 31));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        for (int i = 0; i < 7; ++i)
            setReg64(ctx, kSave[i], ld<uint64_t>(rdram, frame.at(0x10u * (i + 1))));
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x80)));
        ctx->pc = reg(ctx, 31);
    };
    auto ld128 = [&](uint32_t addr) {
        __m128i v;
        if (PS2Runtime::isSpecialAddress(addr))
            v = runtime->Load128(rdram, ctx, addr);
        else
            std::memcpy(&v, rdram + (ps2xRamOff9711(addr & ~15u)), 16);
        return v;
    };
    auto st128 = [&](uint32_t addr, const __m128i &v) {
        if (PS2Runtime::isSpecialAddress(addr))
            runtime->Store128(rdram, ctx, addr, v);
        else
            std::memcpy(rdram + (ps2xRamOff9711(addr & ~15u)), &v, 16);
    };
    const uint32_t kVif1Chcr = 0x10009000u, kVif1Madr = 0x10009010u, kVif1Qwc = 0x10009020u;
    const uint32_t kVif1Stat = 0x10003C00u, kVif1Fbrst = 0x10003C10u, kVif1Fifo = 0x10005000u, kGifCtrl = 0x10003000u;
    const uint32_t kCsr = 0x12001000u, kBusDir = 0x12001040u, kEndPacket = 0x67E7A0u;
    const uint32_t packet = static_cast<uint32_t>(reg64(ctx, 4)), dest = static_cast<uint32_t>(reg64(ctx, 5));
    auto dmaAddress = [](uint32_t addr) {
        return (addr & 0x70000000u) == 0x70000000u ? (addr & 0x0FFFFFFFu) | 0x80000000u : addr & 0x0FFFFFFFu;
    };

    // 1. the size
    const uint64_t trxreg = g.ld64(packet + 0x40u);
    const uint32_t psm = static_cast<uint32_t>(g.ld64(packet + 0x20u) >> 24) & 0x3Fu;
    const int32_t width = static_cast<int32_t>(trxreg & 0xFFFu);
    const int32_t height = static_cast<int32_t>((trxreg >> 32) & 0xFFFu);
    int32_t blocks = 0, rest = 0, oddBytes = 0, padding = 0, paddedHeight = 0;
    // bytes (as the game shifts them) and how a padded height turns into quadwords
    int32_t bytes = 0, quadwords = 0;
    int32_t paddedQuadwords = 0;
    bool sized = true;
    switch (psm)
    {
    case 0x00: case 0x30: // 32 bits
        bytes = (width * height) << 2;
        quadwords = bytes >> 4;
        break;
    case 0x01: case 0x31: // 24 bits
        bytes = width * height * 3;
        quadwords = bytes >> 4;
        break;
    case 0x02: case 0x0A: case 0x32: case 0x3A: // 16 bits
        bytes = (width * height) << 1;
        quadwords = bytes >> 4;
        break;
    case 0x13: case 0x1B: // 8 bits
        bytes = width * height;
        quadwords = bytes >> 4;
        break;
    case 0x14: case 0x24: case 0x2C: // 4 bits
        bytes = (width * height) >> 1;
        quadwords = (width * height) >> 5;
        break;
    default:
        sized = false;
        break;
    }
    if (sized)
    {
        oddBytes = bytes & 0xF;
        blocks = quadwords & ~7;
        rest = quadwords & 7;
        if (oddBytes == 0)
            paddedHeight = height;
        else
        {
            switch (psm)
            {
            case 0x00: case 0x30:
                paddedHeight = (height + 3) & 0x1FFC;
                paddedQuadwords = (width * paddedHeight) >> 2;
                break;
            case 0x01: case 0x31:
                paddedHeight = (height + 15) & 0x1FF0;
                paddedQuadwords = (width * paddedHeight * 3) >> 4;
                break;
            case 0x02: case 0x0A: case 0x32: case 0x3A:
                paddedHeight = (height + 7) & ~7;
                paddedQuadwords = (width * paddedHeight) >> 3;
                break;
            case 0x13: case 0x1B:
                paddedHeight = (height + 7) & ~7;
                paddedQuadwords = (width * paddedHeight) >> 4;
                break;
            default:
                paddedHeight = (height + 7) & ~7;
                paddedQuadwords = (width * paddedHeight) >> 5;
                break;
            }
            padding = paddedQuadwords - blocks - rest - 1;
        }
    }
    setReg64(ctx, 22, sext(static_cast<uint32_t>(padding)));
    setReg64(ctx, 21, reg64(ctx, 5));
    setReg64(ctx, 20, reg64(ctx, 4));
    setReg64(ctx, 19, sext(static_cast<uint32_t>(oddBytes)));
    setReg64(ctx, 18, sext(static_cast<uint32_t>(blocks)));
    setReg64(ctx, 17, sext(static_cast<uint32_t>(rest)));
    if (oddBytes != 0) // the padded height into TRXREG, through the uncached view
        g.st64((packet + 0x40u) | 0x20000000u,
               (trxreg & 0xFFFu) | (static_cast<uint64_t>(static_cast<uint32_t>(paddedHeight)) << 32));

    uint32_t polls = 0; // s0, one budget for every wait
    auto outOfTime = [&]() { pollStopAnyDepth(rdram, ctx, runtime); /* port 5534 */ return polls++ > 0x1000000u; }; // port 5510: + a safe point
    auto stopped = [&](uint32_t message) {
        setReg64(ctx, 16, polls);
        call(rdram, ctx, runtime, 0x323AF0u, {message});
        return finish(~0ull);
    };
    auto resetGs = [&](uint32_t message) {
        setReg64(ctx, 16, polls);
        call(rdram, ctx, runtime, 0x323AF0u, {message});
        g.st64(kCsr, 0x100);
        g.st64(kBusDir, 0);
        g.st32(kGifCtrl, 1);
        g.st32(kVif1Fbrst, 1);
        return finish(~0ull);
    };

    // 2. send the packet
    uint64_t v0 = kVif1Chcr;
    if (g.ld32(kVif1Chcr) & 0x100u)
    {
        do
        {
            if (outOfTime())
                return stopped(0x6AD1F0u);
        } while (g.ld32(kVif1Chcr) & 0x100u);
        v0 = polls;
    }
    setReg64(ctx, 16, polls);
    setReg64(ctx, 2, v0); // GsGetIMR / GsPutIMR are syscall stubs: in the kit v0 stays what the game had there
    call(rdram, ctx, runtime, 0x321640u);
    const uint64_t imr = reg64(ctx, 2);
    call(rdram, ctx, runtime, 0x321660u, {static_cast<uint32_t>(imr) | 0x200u});
    const uint64_t oldImr = reg64(ctx, 2);
    g.st64(kCsr, 2);
    g.st32(kVif1Qwc, 7);
    g.st32(kVif1Madr, dmaAddress(packet));
    g.st32(kVif1Chcr, 0x101);
    if (g.ld32(kVif1Chcr) & 0x100u)
    {
        do
        {
            if (outOfTime())
                return stopped(0x6AD1F0u);
        } while (g.ld32(kVif1Chcr) & 0x100u);
    }
    if ((g.ld64(kCsr) & 2u) == 0)
    {
        do
        {
            if (outOfTime())
            {
                setReg64(ctx, 16, polls);
                call(rdram, ctx, runtime, 0x323AF0u, {0x6AD228u});
                st128(kVif1Fifo, ld128(kEndPacket));
                return finish(~0ull);
            }
        } while ((g.ld64(kCsr) & 2u) == 0);
    }

    // 3. read back
    g.st32(kVif1Stat, 0x800000u);
    g.st64(kBusDir, 1);
    if (blocks != 0)
    {
        g.st32(kVif1Qwc, static_cast<uint32_t>(blocks));
        g.st32(kVif1Madr, dmaAddress(dest));
        g.st32(kVif1Chcr, 0x100);
        if (g.ld32(kVif1Chcr) & 0x100u)
        {
            do
            {
                if (outOfTime())
                    return resetGs(0x6AD258u);
            } while (g.ld32(kVif1Chcr) & 0x100u);
        }
    }
    auto waitFifo = [&]() {
        if (g.ld32(kVif1Stat) & 0x1F000000u)
            return true;
        do
        {
            if (outOfTime())
                return false;
        } while ((g.ld32(kVif1Stat) & 0x1F000000u) == 0);
        return true;
    };
    for (int32_t i = 0; i < rest; ++i)
    {
        if (!waitFifo())
            return resetGs(0x6AD298u);
        st128(dest + static_cast<uint32_t>(blocks + i) * 16u, ld128(kVif1Fifo));
    }
    if (oddBytes != 0)
    {
        if (!waitFifo())
            return resetGs(0x6AD298u);
        const uint32_t odd = frame.at(0);
        st128(odd, ld128(kVif1Fifo));
        const uint32_t to = dest + static_cast<uint32_t>(blocks + rest) * 16u;
        for (int32_t i = 0; i < oddBytes; ++i)
            g.st8(to + i, g.ld8(odd + i));
        for (int32_t i = 0; i < padding; ++i)
        {
            if (!waitFifo())
                return resetGs(0x6AD298u);
            st128(odd, ld128(kVif1Fifo));
        }
    }

    // 4. done
    g.st32(kVif1Stat, 0);
    g.st64(kBusDir, 0);
    setReg64(ctx, 16, polls);
    call(rdram, ctx, runtime, 0x321660u, {static_cast<uint32_t>(oldImr)});
    g.st64(kCsr, 2);
    st128(kVif1Fifo, ld128(kEndPacket));
    return finish(0);
}
