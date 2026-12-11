// rwa 0x1312C SampleStop(Object *o, int now): makes the stream end after the slots it holds (o[0x154] =
// o[0xC8]) and takes the "held" flag (8) off a held block. With now set it also stops at once: the voices are keyed
// off (state 6 goes to 8 to wait for silence; states 4, 5 and 7 go straight to 3; by a jump table at 0x1DA6C), the
// stream is stopped, a held block given back and the slot positions reset (p[0x110] = 1, volumes to be set).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t SampleVoicesKeyOff = 0x11D14, SampleStreamStop = 0x114BC, SampleBlockRelease = 0x11540;

IOP_DECOMP(rwa, 0x1312C, SampleStop)
{
    const uint32_t o = arg(c, 0), now = arg(c, 1), p = o + 0x40;
    frame(c, 0x20);
    st32(c, o + 0x154, ld32(c, o + 0xC8));
    const uint32_t held = ld32(c, o + 0xD8);
    if (held != 0)
        st32(c, held, ld32(c, held) & ~8u);
    if (now == 0)
        return;
    switch (ld32(c, o + 0x68))
    {
    case 6:
        call(c, mod(c, SampleVoicesKeyOff), o);
        st32(c, o + 0x68, 8);
        break;
    case 4:
    case 5:
    case 7:
        call(c, mod(c, SampleVoicesKeyOff), o);
        st32(c, o + 0x68, 3);
        break;
    default:
        break;
    }
    call(c, mod(c, SampleStreamStop), o);
    if (ld32(c, p + 0x98) != 0)
        call(c, mod(c, SampleBlockRelease), o);
    st32(c, p + 0x108, 0);
    st32(c, p + 0xF8, 0);
    st32(c, p + 0xFC, 0);
    st32(c, p + 0x100, 0);
    st32(c, p + 0x10C, 0);
    st32(c, p + 0x110, 1);
}
