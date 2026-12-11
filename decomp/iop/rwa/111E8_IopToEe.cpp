// rwa 0x111E8 IopToEe(uint32_t ee, uint32_t iop, uint32_t bytes, int wait): copies IOP memory to the EE with SIF
// DMA, in pieces of at most 0xFFC00 bytes (each rounded up to whole words); with wait, waits until the last one is
// through. Quirk kept: a size that isn't a whole number of words never counts down to 0 (the rounded-up piece is
// subtracted), so the loop runs on. v0 is whatever the last call left.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x111E8, IopToEe)
{
    uint32_t ee = arg(c, 0), iop = arg(c, 1), bytes = arg(c, 2);
    const uint32_t wait = arg(c, 3);
    const uint32_t f = frame(c, 0x48);
    const uint32_t dma = f + 0x38; // SifDmaTransfer_t: src, dest, size, attr
    uint32_t id = 0;
    while (bytes != 0)
    {
        const uint32_t n = bytes < 0xFFC00 ? (bytes + 3) & ~3u : 0xFFC00;
        st32(c, dma, iop);
        st32(c, dma + 4, ee);
        st32(c, dma + 8, n);
        st32(c, dma + 0xC, 0);
        id = call(c, mod(c, stub::sceSifSetDma), dma, 1);
        bytes -= n;
        iop += n;
        ee += n;
    }
    if (id != 0 && wait != 0)
        while (static_cast<int32_t>(call(c, mod(c, stub::sceSifDmaStat), id)) >= 0)
        {
        }
}
