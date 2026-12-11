// rwa 0x16BEC Object *EeLinkInit(Object *o): sets up the EE link at o + 0x30 (fn_1AA9C with its two buffers at
// +0x1E00 and +0x11C0, rate 0xBB80, the settings exchange EeSettingsExchange and Nop_16868 as callbacks, o as
// their argument), and marks both last-seen counters (+0xF18, +0x1F08) as none (-1). Returns o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t LinkInit = 0x1AA9C, EeSettingsExchange = 0x16738, Nop_16868 = 0x16868;

IOP_DECOMP(rwa, 0x16BEC, EeLinkInit)
{
    const uint32_t o = arg(c, 0);
    frame(c, 0x30);
    const uint32_t l = o + 0x30;
    call(c, mod(c, LinkInit), l, l + 0x1E00, l + 0x11C0, o, 0xBB80, mod(c, EeSettingsExchange), mod(c, Nop_16868), o);
    st32(c, l + 0xF18, 0xFFFFFFFFu);
    st32(c, l + 0x1F08, 0xFFFFFFFFu);
    ret(c, o);
}
