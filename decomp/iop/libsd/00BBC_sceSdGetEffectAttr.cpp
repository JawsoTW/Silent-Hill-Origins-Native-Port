// libsd 0x0BBC sceSdGetEffectAttr(core, attr): fills a sceSdEffectAttr {core, mode, depth_L, depth_R, delay,
// feedback} from the settings kept in g_effect and the core's effect depth registers (read straight from
// 0xBF900764/0xBF900766 + 0x28 per core, not through g_spu2). v0 is left holding depth_R.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x0BBC, sceSdGetEffectAttr)
{
    const uint32_t core = arg(c, 0), attr = arg(c, 1);
    const uint32_t state = mod(c, g_effect) + core * 0x14;
    st32(c, attr + 0x0, core);
    st32(c, attr + 0x4, ld32(c, state + effect::mode));
    st32(c, attr + 0xC, ld32(c, state + effect::delay));
    st32(c, attr + 0x10, ld32(c, state + effect::feedback));
    st16(c, attr + 0x8, ld16(c, 0xBF900764u + core * 0x28));
    c.v0 = ld16(c, 0xBF900766u + core * 0x28);
    st16(c, attr + 0xA, c.v0);
}
