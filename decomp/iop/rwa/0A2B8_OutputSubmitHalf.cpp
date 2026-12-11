// rwa 0xA2B8 OutputSubmitHalf(): hands the next half of the output buffer to 0x10EA0 (args 0, 0, 0, 0x19, 0, 0,
// buffer + half * (bytes / 2), bytes / 2) and flips g_outputHalf. v0 is left 1 (the constant of the flip).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t OutputTransfer = 0x10EA0;

IOP_DECOMP(rwa, 0xA2B8, OutputSubmitHalf)
{
    frame(c, 0x28);
    const uint32_t half = ld32(c, mod(c, g_outputHalf));
    const uint32_t start = ld32(c, mod(c, g_outputBuffer)) +
                           half * static_cast<uint32_t>(static_cast<int32_t>(ld32(c, mod(c, g_outputBytes))) >> 1);
    const uint32_t halfBytes = static_cast<uint32_t>(static_cast<int32_t>(ld32(c, mod(c, g_outputBytes))) >> 1);
    call(c, mod(c, OutputTransfer), 0, 0, 0, 0x19, 0, 0, start, halfBytes);
    st32(c, mod(c, g_outputHalf), 1 - ld32(c, mod(c, g_outputHalf)));
    ret(c, 1);
}
