// rwa 0x15FC RwsStreamRunCommand(RwsStream *st): runs the command at st+0xD8 unless a step is under way (flags
// 0x2FF8). Its flags (+0x10): 4 reads +8 bytes into +4 (flag 8, ReaderRead), else 1 seeks to +0xC (flag 0x20,
// ReaderSeek); the bit is taken off. Both report to RwsStreamOnRead. v0 is the reader's, or as it came in.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ReaderRead = 0x9468, ReaderSeek = 0x94C8, RwsStreamOnRead = 0x4C0;

IOP_DECOMP(rwa, 0x15FC, RwsStreamRunCommand)
{
    const uint32_t st = arg(c, 0), cmd = st + 0xD8;
    frame(c, 0x20);
    if (ld32(c, st + 0x188) & 0x2FF8)
        return;
    const uint32_t f = ld32(c, st + 0xE8);
    if (f & 4)
    {
        st32(c, cmd + 0x10, f & ~4u);
        st32(c, st + 0x188, ld32(c, st + 0x188) | 8);
        call(c, mod(c, ReaderRead), st + 0x28, ld32(c, cmd + 4), ld32(c, cmd + 8), mod(c, RwsStreamOnRead), st);
    }
    else if (f & 1)
    {
        st32(c, cmd + 0x10, f & ~1u);
        st32(c, st + 0x188, ld32(c, st + 0x188) | 0x20);
        call(c, mod(c, ReaderSeek), st + 0x28, ld32(c, cmd + 0xC), mod(c, RwsStreamOnRead), st);
    }
}
