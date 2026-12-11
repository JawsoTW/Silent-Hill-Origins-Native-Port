// libsd 0x2F4C BlockTransWrite(iop, size, channel, mode, start): starts a block (streaming) transfer to sound RAM
// from the buffer at iop (size bytes; with mode 0x10 it is two halves of size bytes, played in turn). start, when
// not 0, is where in the buffer to begin: in the first half, or with mode 0x10 in the second (g_blockHalf = 1);
// anywhere else returns -100. A start that leaves a part that isn't a whole 1 KB is moved back to the next 1 KB
// boundary below the end of its half. Switches the core to auto-DMA, then starts the IOP DMA in 64-byte blocks.
// Returns size.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x2F4C, BlockTransWrite)
{
    const uint32_t iop = arg(c, 0), size = arg(c, 1), ch = arg(c, 2) & 1, mode = arg(c, 3);
    const uint32_t start = arg(c, 4);
    const uint32_t f = frame(c, 0x38);
    saveRa(c, 0x30);
    const uint32_t core = ch << 10, dma = ch * 0x440;
    const uint32_t halfVar = mod(c, g_blockHalf) + 4 * ch;
    st32(c, mod(c, g_blockBuffer) + 4 * ch, iop);
    st32(c, halfVar, 0);
    st32(c, mod(c, g_blockHalfSize) + 4 * ch, size);

    uint32_t from = start, bytes;
    if (start == 0)
    {
        from = iop;
        bytes = size;
    }
    else
    {
        uint32_t offset = start - iop;
        bytes = size - offset;
        if (!(offset < size))
        {
            offset -= size;
            if (!(mode & 0x10) || !(offset < size))
            {
                ret(c, static_cast<uint32_t>(-100));
                return;
            }
            st32(c, halfVar, ld32(c, halfVar) + 1);
            bytes = size - offset;
        }
        const int32_t left = static_cast<int32_t>(bytes);
        if (left % 1024 > 0)
        {
            bytes = static_cast<uint32_t>(left / 1024 + 1) << 10;
            from = iop + ld32(c, halfVar) * size + (size - bytes);
        }
    }

    const uint32_t intrState = f + 0x14;
    call(c, mod(c, stub::CpuSuspendIntr), intrState);
    st16(c, SPU2_ATTR + core, ld16(c, SPU2_ATTR + core) & 0xFFCF);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
    st16(c, SPU2_TSA + core, 0);
    st16(c, SPU2_TSA + 2 + core, 0);
    st16(c, SPU2_ADMAS + core, 1u << ch);
    call(c, mod(c, fn_SpuDelayClear), ch);
    st32(c, DMA_MADR + dma, from);
    st16(c, DMA_BCR_SIZE + dma, 0x10);
    const int32_t n = static_cast<int32_t>(bytes);
    st16(c, DMA_BCR_COUNT + dma, (n / 64) + (n % 64 > 0));
    st32(c, DMA_CHCR + dma, 0x01000201u);
    st32(c, f + 0x10, ld32(c, DMA_CHCR + dma));
    ret(c, size);
}
