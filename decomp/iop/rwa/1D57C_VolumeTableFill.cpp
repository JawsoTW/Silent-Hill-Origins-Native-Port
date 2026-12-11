// rwa 0x1D57C uint32_t VolumeTableFill(VolumeEntry *out, uint32_t room, const StreamHeader *h): one 16-byte entry
// { track, channel, speaker 0-3, 0x1000000 } for every speaker of every channel of every track (h[0x14] tracks of
// 40 bytes at h[0x18], channels = the byte at +0xD of each one's format +0x14). When room is below 4 * (all the
// channels) it writes nothing and returns 0; else returns the number of entries.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x1D57C, VolumeTableFill)
{
    const uint32_t out = arg(c, 0), room = arg(c, 1), h = arg(c, 2);
    const uint32_t tracks = ld32(c, h + 0x14);
    auto channels = [&](uint32_t t) { return ld8(c, ld32(c, ld32(c, h + 0x18) + t * 40 + 0x14) + 0xD); };
    uint32_t total = 0;
    for (uint32_t t = 0; t < tracks; ++t)
        total += channels(t);
    if (room < total * 4)
    {
        ret(c, 0);
        return;
    }
    uint32_t k = 0;
    for (uint32_t t = 0; t < ld32(c, h + 0x14); ++t)
        for (uint32_t ch = 0; ch < channels(t); ++ch, ++k)
            for (uint32_t sp = 0; sp < 4; ++sp)
            {
                const uint32_t e = out + (sp + k * 4) * 16;
                st32(c, e + 0, t);
                st32(c, e + 4, ch);
                st32(c, e + 8, sp);
                st32(c, e + 0xC, 0x1000000);
            }
    ret(c, k * 4);
}
