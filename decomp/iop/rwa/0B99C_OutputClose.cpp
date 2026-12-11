// rwa 0xB99C OutputClose(): when the output buffer is open, stops the output (0xFFD4 with 2), frees the buffer and
// plays silence through 0x10EA0 on 0x4000 and 0x4800 before the closing call (0x1D).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74, OutputControl = 0xFFD4, OutputTransfer = 0x10EA0,
                          g_outputAlloc = 0x1FF48, s_silence = 0x1FFC0;

IOP_DECOMP(rwa, 0xB99C, OutputClose)
{
    frame(c, 0x28);
    if (ld32(c, mod(c, g_outputAlloc)) == 0)
        return;
    call(c, mod(c, OutputControl), 0, 2, 0, 0);
    call(c, mod(c, MemFree), ld32(c, mod(c, g_outputAlloc)));
    st32(c, mod(c, g_outputAlloc), 0);
    st32(c, mod(c, g_outputBuffer), 0);
    call(c, mod(c, stub::memset), mod(c, s_silence), 0, 0x800);
    call(c, mod(c, OutputTransfer), 0x4000, mod(c, s_silence), 0x800, 5, 0, 0, 0, 0);
    call(c, mod(c, OutputTransfer), 0x4800, mod(c, s_silence), 0x800, 5, 0, 0, 0, 0);
    call(c, mod(c, OutputTransfer), 0, 0, 0, 0x1D, 0, 0, 0, 0);
}
