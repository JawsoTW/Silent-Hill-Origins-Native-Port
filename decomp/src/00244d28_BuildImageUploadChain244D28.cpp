// 0x244D28 BuildImageUploadChain244D28(buf, data, size, flag): builds a DMA chain at buf rounded up to 64 bytes
// that sends size bytes (rounded up to quadwords) from data to the GS in pieces of at most 0x7FEE quadwords. Each
// piece is a CNT tag (1 qword, VIF DIRECT 1) with an IMAGE GIFtag of n quadwords, then a REF tag to the data with
// VIF DIRECT n. The chain ends with a CNT tag (2 qwords, DIRECT 2), a GIFtag (A+D, 1 reg, EOP) holding the TEXFLUSH
// register (0xE) and the quadword at 0x704140. 0x321B90(start, last qword + 0x8F) then flushes the chain.
// The flag (a3 & 0xFF) is not used. Returns buf.
#include "ps2x_decomp.h"
#include <cstring>

namespace
{
void putQword(uint8_t *rdram, uint32_t addr, uint64_t lo, uint64_t hi)
{
    using namespace ps2x_decomp;
    st<uint64_t>(rdram, addr & ~15u, lo);
    st<uint64_t>(rdram, (addr & ~15u) + 8u, hi);
}
}

PS2X_DECOMP(0x244D28, BuildImageUploadChain244D28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0x50);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t buf = arg(ctx, 0);
    uint32_t data = arg(ctx, 1);
    // quadwords: (size + 15) >> 4, taken from the 64-bit register
    int32_t left = static_cast<int32_t>(static_cast<int64_t>((reg64(ctx, 6) + 0xFu) << 28) >> 32);
    const int32_t roundUp = static_cast<int32_t>(static_cast<uint32_t>(left) + 0x7FEDu);
    const int32_t pieces = roundUp / 0x7FEE;
    const uint64_t cntTagLo = 0x10000001u, cntTagHi = 0x5000000100000000ull;
    uint32_t p = (buf + 0x3Fu) & ~0x3Fu;
    uint64_t a3 = reg64(ctx, 7);
    for (int32_t i = 0; i < pieces; ++i)
    {
        putQword(rdram, p, cntTagLo, cntTagHi);
        p += 0x10u;
        const uint32_t n = static_cast<uint32_t>(left < 0x7FEF ? left : 0x7FEE);
        putQword(rdram, p, static_cast<uint64_t>(n) | 0x0800000000000000ull, 0); // GIFtag, IMAGE, NLOOP n
        p += 0x10u;
        const uint64_t refLo = static_cast<uint64_t>(n | 0x30000000u) | (reg64(ctx, 5) << 32);
        putQword(rdram, p, refLo, static_cast<uint64_t>(n | 0x50000000u) << 32); // REF tag, DIRECT n
        p += 0x10u;
        data += 0x7FEE0u;
        setReg(ctx, 5, data);
        left = static_cast<int32_t>(static_cast<uint32_t>(left) - 0x7FEEu);
        a3 = 0x50000000u;
    }
    putQword(rdram, p, 0x60000002u, 0x5000000200000000ull); // CNT tag, 2 qwords, DIRECT 2
    p += 0x10u;
    const uint64_t texflushTag = 0x1000000000008001ull;
    putQword(rdram, p, texflushTag, 0xEu);
    p += 0x10u;
    uint64_t last[2];
    std::memcpy(last, mem(rdram, 0x704140u), 16);
    putQword(rdram, p, last[0], last[1]);

    // registers as the game leaves them for the flush call
    setReg64(ctx, 7, a3);
    const uint64_t a2[2] = {texflushTag, 0xEu};
    std::memcpy(&ctx->r[6], a2, 16);
    setReg64(ctx, 8, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(p))));
    setReg64(ctx, 9, texflushTag);
    setReg64(ctx, 10, static_cast<uint64_t>(static_cast<int64_t>(left)));
    setReg64(ctx, 11, static_cast<uint64_t>(static_cast<int64_t>(roundUp)));
    std::memcpy(&ctx->r[2], last, 16);
    setReg(ctx, 3, 0x704140u);
    call(rdram, ctx, runtime, 0x321B90u, {(buf + 0x3Fu) & ~0x3Fu, p + 0x8Fu});
    return ret(ctx, buf);
}
