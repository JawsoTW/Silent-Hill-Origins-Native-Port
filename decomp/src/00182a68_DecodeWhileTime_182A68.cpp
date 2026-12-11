// 0x182A68 DecodeWhileTime_182A68(stream): spends the frame's decode time: while the EE timer 0 count
// (0x10000000) stays within [start, start + [0x338A00]), it feeds the demuxer the way FeedIpuDma_181FE0 does (the
// chunk buffer 0x6BFB80..0x6C3B80 with [0x6C3B80] bytes left, ReadChunk_182ED0 when empty, Demux_2FDAA8). Returns 1.
// It reads the timer register. Tested in kit decomp-e with the hardware model (HWMODEL=1, batch 0877: the timer
// reads climb per case); 4,000 cases match.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x182A68, DecodeWhileTime_182A68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t timer = 0x10000000u; // T0_COUNT
    const uint32_t chunk = 0x6BFB80u, chunkLeft = 0x6C3B80u;

    setReg(ctx, 6, timer);
    setReg(ctx, 5, 0x340000u);
    const uint32_t start = g.ld32(timer);
    const uint32_t stop = start + g.ld32(0x338A00u);
    if (!(g.ld32(timer) < stop) || g.ld32(timer) < start)
        return ret(ctx, 1u);
    setReg(ctx, 5, g.ld32(chunkLeft));
    for (;;)
    {
        const uint32_t left = g.ld32(chunkLeft);
        bool demux = true;
        uint32_t at = chunkLeft - left;
        setReg(ctx, 5, at);
        if (left == 0u)
        {
            const uint32_t got = call(rdram, ctx, runtime, 0x182ED0u, {chunk, 0x4000u}); // ReadChunk
            setReg(ctx, 5, 0x6C0000u);
            g.st32(chunkLeft, got);
            demux = got != 0u;
            at = chunk;
        }
        if (demux)
        {
            const uint32_t used = call(rdram, ctx, runtime, 0x2FDAA8u, {stream, at, g.ld32(chunkLeft)}); // Demux
            g.st32(chunkLeft, g.ld32(chunkLeft) - used);
        }
        if (!(g.ld32(timer) < stop))
            break;
        const bool wrapped = g.ld32(timer) < start;
        setReg(ctx, 5, g.ld32(chunkLeft));
        if (wrapped)
            break;
    }
    ret(ctx, 1u);
}
