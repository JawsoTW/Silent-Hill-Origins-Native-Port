// rwa 0x15C88 AdmaStopRings(Object *o): stops both buffer rings (BufferRingStop) and clears p[0x248] bit 0x80.
// v0 is the second BufferRingStop's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t BufferRingStop = 0xE3D8;

IOP_DECOMP(rwa, 0x15C88, AdmaStopRings)
{
    const uint32_t o = arg(c, 0);
    frame(c, 0x18);
    const uint32_t p = o + 0x40;
    call(c, mod(c, BufferRingStop), p + 0xD0);
    call(c, mod(c, BufferRingStop), p + 0x11C);
    st32(c, p + 0x248, ld32(c, p + 0x248) & ~0x80u);
}
