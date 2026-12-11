// rwa 0xB8E4 OutputOpen(uint32_t bytes): when bytes is a multiple of 0x400 and no output buffer is open, allocates
// it (MemAlloc, 128-byte aligned inside the block), clears it and starts the double-buffered output: 0xF8C8 gets
// OutputSubmitHalf, 0xFFD4 (0, 0x10, buffer, bytes) starts it. g_outputAlloc keeps the block itself.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MemAlloc = 0x5AFC, OutputSetHandler = 0xF8C8, OutputControl = 0xFFD4,
                          OutputSubmitHalf = 0xA2B8, g_outputAlloc = 0x1FF48;

IOP_DECOMP(rwa, 0xB8E4, OutputOpen)
{
    const uint32_t bytes = arg(c, 0);
    frame(c, 0x18);
    if ((bytes & 0x3FF) != 0 || ld32(c, mod(c, g_outputBuffer)) != 0)
        return;
    const uint32_t block = call(c, mod(c, MemAlloc), bytes, 0x3080C);
    st32(c, mod(c, g_outputAlloc), block);
    st32(c, mod(c, g_outputBuffer), block);
    if (block == 0)
        return;
    st32(c, mod(c, g_outputBytes), bytes);
    st32(c, mod(c, g_outputBuffer), (block + 0x7F) & ~0x7Fu);
    call(c, mod(c, stub::memset), ld32(c, mod(c, g_outputBuffer)), 0, ld32(c, mod(c, g_outputBytes)));
    call(c, mod(c, OutputSetHandler), 0, mod(c, OutputSubmitHalf), bytes);
    call(c, mod(c, OutputControl), 0, 0x10, ld32(c, mod(c, g_outputBuffer)), ld32(c, mod(c, g_outputBytes)));
}
