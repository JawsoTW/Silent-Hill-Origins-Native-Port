// 0x181FE0 FeedIpuDma_181FE0(stream): keeps the movie ring buffer fed and sends the next block to the IPU.
// It writes the IPU_TO DMA registers (0x1000B400 CHCR, 0x1000B410 MADR, 0x1000B420 QWC). Tested in kit decomp-e
// with the hardware model (HWMODEL=1, batch 0877: the register stores are logged and compared); 4,000 cases match.
// The ring: base [0x6BFA80], 0x30000 bytes; read pointer [0x6BFA8C] (saved at [0x6BFA88]), write pointer
// [0x6BFA84]. While fewer than 0x1000 bytes are buffered it decodes more: the disc chunk buffer 0x6BFB80..0x6C3B80
// holds [0x6C3B80] bytes not yet used (refilled by ReadChunk_182ED0(0x6BFB80, 0x4000), retried until it gives
// some), and Demux_2FDAA8(stream, at, left) answers how many it used (none: stop, rounding the amount up by 15).
// Then it sends min(buffered & ~15, 0x1000) bytes (cut at the ring's end) from the saved read pointer as quadwords
// and moves the read pointer on (wrapping). Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x181FE0, FeedIpuDma_181FE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    enum { A0 = 4, A1 = 5, A2 = 6, A3 = 7, T0 = 8 };
    const auto R = [&](int r, uint32_t v) { setReg(ctx, r, v); };
    const uint32_t stream = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const uint32_t ringBase = 0x6BFA80u, writeAt = 0x6BFA84u, savedRead = 0x6BFA88u, readAt = 0x6BFA8Cu;
    const uint32_t chunk = 0x6BFB80u, chunkLeft = 0x6C3B80u; // the chunk buffer ends where its count is kept
    const uint32_t ringSize = 0x30000u;
    const auto buffered = [&] { // write - read, wrapped
        int32_t n = static_cast<int32_t>(g.ld32(writeAt) - g.ld32(readAt));
        if (n < 0)
            n += static_cast<int32_t>(ringSize);
        return n;
    };

    R(A1, 0x6C0000u);
    R(A2, g.ld32(readAt));
    int32_t have = static_cast<int32_t>(g.ld32(writeAt) - g.ld32(readAt));
    g.st32(savedRead, g.ld32(readAt));
    if (have < 0)
        have += static_cast<int32_t>(ringSize);
    while (have < 0x1000)
    {
        uint32_t left = g.ld32(chunkLeft);
        uint32_t at = chunkLeft - left; // the unused bytes end at the count
        if (left == 0u)
        {
            uint32_t got;
            do
                got = call(rdram, ctx, runtime, 0x182ED0u, {chunk, 0x4000u}); // ReadChunk
            while (g.st32(chunkLeft, got), got == 0u);
            at = chunk;
        }
        const uint32_t used = call(rdram, ctx, runtime, 0x2FDAA8u, {stream, at, g.ld32(chunkLeft)}); // Demux
        g.st32(chunkLeft, g.ld32(chunkLeft) - used);
        if (used == 0u)
        {
            have += 0xF;
            break;
        }
        have = buffered();
        R(A0, have > -1 ? 1u : 0u);
    }

    // the DMA: min(have & ~15, 0x1000) bytes, cut at the ring's end
    int32_t bytes = have & -16;
    const uint32_t base = g.ld32(ringBase);
    const uint32_t from = g.ld32(savedRead);
    if (!(bytes < 0x1001))
        bytes = 0x1000;
    const uint32_t end = base + ringSize;
    if (end < from + static_cast<uint32_t>(bytes))
        bytes = static_cast<int32_t>(base - (from - ringSize));
    const int32_t qwc = (bytes > -1 ? bytes : bytes + 0xF) >> 4;
    g.st32(0x1000B420u, static_cast<uint32_t>(qwc)); // D4_QWC
    g.st32(0x1000B410u, from);                       // D4_MADR
    g.st32(0x1000B400u, 0x101u);                     // D4_CHCR: start, from memory
    const uint32_t next = from + static_cast<uint32_t>(bytes);
    g.st32(readAt, next);
    if (!(next < end))
        g.st32(readAt, next - ringSize);
    R(A0, next < end ? 1u : 0u);
    R(A1, next);
    R(A2, from);
    R(A3, ringSize);
    R(T0, end);
    ret(ctx, 1u);
}
