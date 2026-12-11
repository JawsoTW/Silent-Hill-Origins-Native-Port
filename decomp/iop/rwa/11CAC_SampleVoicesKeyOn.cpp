// rwa 0x11CAC void SampleVoicesKeyOn(Obj *o): adds the object's voice masks (o+0xA0/o+0xA4, 48 bits as two words) to
// the key-on mask (g_keyOn) and to the handled mask (g_voicesHandled), then clears o+0x14C. Leaf, v0 untouched.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_keyOn = 0x27538, g_voicesHandled = 0x27540;

IOP_DECOMP(rwa, 0x11CAC, SampleVoicesKeyOn)
{
    const uint32_t o = arg(c, 0);
    const uint32_t on0 = ld32(c, mod(c, g_keyOn)), on1 = ld32(c, mod(c, g_keyOn) + 4);
    const uint32_t h0 = ld32(c, mod(c, g_voicesHandled)), h1 = ld32(c, mod(c, g_voicesHandled) + 4);
    st32(c, mod(c, g_keyOn), on0 | ld32(c, o + 0xA0));
    st32(c, mod(c, g_keyOn) + 4, on1 | ld32(c, o + 0xA4));
    st32(c, mod(c, g_voicesHandled), h0 | ld32(c, o + 0xA0));
    st32(c, mod(c, g_voicesHandled) + 4, h1 | ld32(c, o + 0xA4));
    st32(c, o + 0x14C, 0);
}
