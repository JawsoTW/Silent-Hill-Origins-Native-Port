// rwa 0x1B610 StreamSetVolumes(Stream *st, StreamDesc *d, VolumeEntry *e): for each of the d[4] entries (16 bytes)
// with bit 31 set: clears the bit and hands the entry's +4 to input 1 of child e[0] (StreamChildAt; the binding
// comes from a second StreamChildAt call, BindingCallInput). v0 is left as the last call's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t StreamChildAt = 0x1B6E0, BindingCallInput = 0x9C0C;

IOP_DECOMP(rwa, 0x1B610, StreamSetVolumes)
{
    const uint32_t st = arg(c, 0), d = arg(c, 1), entries = arg(c, 2);
    frame(c, 0x30);
    for (uint32_t i = 0; i < ld32(c, d + 4); ++i)
    {
        const uint32_t e = entries + i * 16;
        if ((ld32(c, e) & 0x80000000u) == 0)
            continue;
        st32(c, e, ld32(c, e) & 0x7FFFFFFFu);
        const uint32_t x = call(c, mod(c, StreamChildAt), st, d, ld32(c, e));
        const uint32_t y = call(c, mod(c, StreamChildAt), st, d, ld32(c, e));
        call(c, mod(c, BindingCallInput), x, ld32(c, y + 0x70), 1, e + 4);
    }
}
