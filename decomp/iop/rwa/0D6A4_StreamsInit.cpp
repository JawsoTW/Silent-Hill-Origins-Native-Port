// rwa 0xD6A4 StreamsInit(): empties the three stream lists at 0x21538 and sets up both channels' stream state
// (0x1CC bytes from 0x21534, its block at +0x1C): channel callback 0xD7A4 with that block, its two lists emptied
// and its 8 requests (56 bytes each) given kind 2 with handlers 0xDA8C and 0xDAC0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ChannelSetCallback = 0xD66C, StreamFill = 0xD7A4, StreamStarted = 0xDA8C,
                          StreamDone = 0xDAC0, g_streams = 0x21534;

IOP_DECOMP(rwa, 0xD6A4, StreamsInit)
{
    frame(c, 0x20);
    for (uint32_t i = 0; i < 3; ++i)
    {
        const uint32_t node = mod(c, g_streams) + i * 8 + 4;
        st32(c, node, node);
        st32(c, node + 4, node);
    }
    for (uint32_t ch = 0; ch < 2; ++ch)
    {
        const uint32_t state = mod(c, g_streams) + ch * 0x1CC;
        const uint32_t s = state + 0x1C;
        c.v0 = state; // the callee leaves v0 as the original had it
        call(c, mod(c, ChannelSetCallback), ch, mod(c, StreamFill), s);
        st32(c, s, s + 4);
        st32(c, s + 0x1C4, s + 0x1C4);
        st32(c, s + 0x1C8, s + 0x1C4);
        for (uint32_t j = 0; j < 8; ++j)
        {
            const uint32_t r = s + j * 56;
            st32(c, r + 4, 2);
            st32(c, r + 0x28, mod(c, StreamStarted));
            st32(c, r + 0x34, mod(c, StreamDone));
            st32(c, r + 0x2C, 0);
            st32(c, r + 0x38, 0);
        }
    }
}
