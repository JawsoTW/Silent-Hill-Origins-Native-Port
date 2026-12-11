// rwa 0x11770 int SampleVoicesCheck(Obj *o): checks whether all of the object's voices (masks s+0x60/s+0x64, s = o
// + 0x40) reached their end. When they did they count as handled; if the slot played (s+0xFC) is the one to come
// back to (s+0x114), the stream is at its end: the played position is taken (SampleLoopPosition), the state becomes
// 3 and the object finished (s+0x20 = 1, s+0x10C = 0). The played slot moves on (wrapping at s+0x88); when not at the
// end the next block is queued (0x11A10). Then s+0x104 tells whether the played slot caught up with s+0xF8, s+0x100
// is cleared, and at the end the end callback (s+0x11C) is called as fn(o, s+0x120). Returns 0 at the end, else 1.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t VoicesEndedGet = 0x118E4, SampleLoopPosition = 0x11920, SampleQueueNext = 0x11A10;
static constexpr uint32_t g_voicesHandled = 0x27540;

IOP_DECOMP(rwa, 0x11770, SampleVoicesCheck)
{
    const uint32_t o = arg(c, 0), s = o + 0x40;
    const uint32_t f = frame(c, 0x28);
    bool end = false;
    call(c, mod(c, VoicesEndedGet), f + 0x24, f + 0x20);
    st32(c, f + 0x24, ld32(c, f + 0x24) & ld32(c, s + 0x60));
    st32(c, f + 0x20, ld32(c, f + 0x20) & ld32(c, s + 0x64));
    if (ld32(c, f + 0x24) != ld32(c, s + 0x60) || ld32(c, f + 0x20) != ld32(c, s + 0x64))
        return ret(c, 1);
    st32(c, mod(c, g_voicesHandled), ld32(c, mod(c, g_voicesHandled)) | ld32(c, s + 0x60));
    st32(c, mod(c, g_voicesHandled) + 4, ld32(c, mod(c, g_voicesHandled) + 4) | ld32(c, s + 0x64));
    if (ld32(c, s + 0xFC) == ld32(c, s + 0x114))
    {
        call(c, mod(c, SampleLoopPosition), o);
        st32(c, s + 0x28, 3);
        end = true;
        st32(c, s + 0x20, 1);
        st32(c, s + 0x10C, 0);
    }
    st32(c, s + 0xFC, ld32(c, s + 0xFC) + 1);
    if (ld32(c, s + 0xFC) == ld32(c, s + 0x88))
        st32(c, s + 0xFC, 0);
    if (!end)
        call(c, mod(c, SampleQueueNext), o);
    st32(c, s + 0x104, ld32(c, s + 0xFC) == ld32(c, s + 0xF8) ? 1 : 0);
    st32(c, s + 0x100, 0);
    if (end && ld32(c, s + 0x11C) != 0)
    {
        c.v0 = ld32(c, s + 0x11C); // jalr v0
        call(c, c.v0, o, ld32(c, s + 0x120), arg(c, 2), arg(c, 3));
    }
    ret(c, end ? 0 : 1);
}
