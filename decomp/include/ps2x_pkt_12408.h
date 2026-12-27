// port 12408 (scratchpad step 1b): the GS driver's two 8 KB packet halves (the word at 0x6B3EA8 points at the one in
// use; the other is that address ^ 0x2000) were the scratchpad's 0x70000000 / 0x70002000, and every full half went to
// the RAM buffer (0x6B3EAC) by the scratchpad DMA (channel 8). Now InitDmaBuffers takes a 16 KB block of game memory
// (16 KB aligned, so ^ 0x2000 still flips between the halves; 16 KB more after it as room for an oversized packet)
// and a full half is copied to the RAM buffer in place: the same bytes land at the same place, with no scratchpad and
// no DMA. "In a half" tests ((p & 0xFFFFC000) == 0x70000000) ask the block instead.
// PS2X_12408_OFF=1: the scratchpad halves and the DMA as before (also when the block can't be had).
#pragma once
#include "ps2x_decomp.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace ps2x_pkt_12408
{
    constexpr uint32_t kScratchHalves = 0x70000000u;
    inline uint32_t &halvesRef()
    {
        static uint32_t base = kScratchHalves;
        return base;
    }
    // where the halves are (0x70000000: the scratchpad, as the game had it)
    inline uint32_t halvesStart() { return halvesRef(); }
    // the halves are in main RAM: a full half is copied, not sent by the scratchpad DMA
    inline bool halvesInRam() { return halvesRef() != kScratchHalves; }
    // the game's "is this pointer inside a packet half" test
    inline bool insideHalves(uint32_t p) { return (p & 0xFFFFC000u) == halvesRef(); }
    inline bool wanted()
    {
        static const bool on = []
        {
            const char *e = std::getenv("PS2X_12408_OFF");
            return !(e && e[0] == '1');
        }();
        return on;
    }
    // InitDmaBuffers: the halves' start (taken once from the game's memalign, 0x315168; kept for the whole run)
    inline uint32_t setUpHalves(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        if (!wanted() || halvesInRam())
            return halvesRef();
        const uint32_t block = ps2x_decomp::call(rdram, ctx, runtime, 0x315168u, {0x4000u, 0x8000u}); // WithMallocLock31E2B0 = memalign
        if (block != 0u && (block & 0x3FFFu) == 0u)
        {
            halvesRef() = block;
            std::fprintf(stderr, "[gs] port 12408: the GS packet halves are in game memory at 0x%x (no scratchpad, no scratchpad DMA)\n", block);
        }
        else
            std::fprintf(stderr, "[gs] port 12408: no game memory for the GS packet halves: the scratchpad as before\n");
        return halvesRef();
    }
    // a full half (bytes, a multiple of 16) to the RAM buffer, as the scratchpad DMA did
    inline void copyHalf(const ps2x_decomp::Guest &g, uint32_t from, uint32_t to, uint32_t bytes)
    {
        uint8_t *src = g.ram(from, bytes), *dst = g.ram(to, bytes);
        if (src && dst)
        {
            std::memmove(dst, src, bytes);
            return;
        }
        for (uint32_t k = 0; k < bytes; k += 8u)
            g.st64(to + k, g.ld64(from + k));
    }
}
