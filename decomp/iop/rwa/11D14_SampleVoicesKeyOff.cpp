// rwa 0x11D14 void SampleVoicesKeyOff(Obj *o): adds the object's voice masks (o+0xA0/o+0xA4) to the key-off mask
// (g_keyOff), then clears o+0x14C. Leaf, v0 untouched.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_keyOff = 0x27530;

IOP_DECOMP(rwa, 0x11D14, SampleVoicesKeyOff)
{
    const uint32_t o = arg(c, 0);
    const uint32_t off0 = ld32(c, mod(c, g_keyOff)), off1 = ld32(c, mod(c, g_keyOff) + 4);
    st32(c, mod(c, g_keyOff), off0 | ld32(c, o + 0xA0));
    st32(c, mod(c, g_keyOff) + 4, off1 | ld32(c, o + 0xA4));
    st32(c, o + 0x14C, 0);
}
