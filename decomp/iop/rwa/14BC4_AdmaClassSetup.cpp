// rwa 0x14BC4 AdmaClassSetup(Class *cls): fills in the AutoDMA stream output class: its GUID (0x1DA94), data
// 0x280 bytes aligned to 0x40, init AdmaInit, suspend AdmaSuspend, no resume, destroy AdmaDestroy, defaults
// AdmaDefaults, 0x30 bytes of settings, and +0x54 = 0x1EB2C. v0 is left as
// LowestSetBit's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t IdentityInitNamed = 0x44CC;
static constexpr uint32_t AdmaInit = 0x14EA8, AdmaDestroy = 0x153E0, AdmaSuspend = 0x15510, AdmaDefaults = 0x1576C;
static constexpr uint32_t s_admaGuid = 0x1DA94, s_admaInfo = 0x1EB2C;

IOP_DECOMP(rwa, 0x14BC4, AdmaClassSetup)
{
    const uint32_t cls = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, IdentityInitNamed), cls, mod(c, s_admaGuid), 0);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) & 0xF0000000u);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) | 0x280);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) & 0x0FFFFFFFu);
    const uint32_t log2 = TableLog2(c, LowestBit16(c, 0x40));
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) | log2 << 28);
    st32(c, cls + rwclass::init, mod(c, AdmaInit));
    st32(c, cls + rwclass::destroy, mod(c, AdmaDestroy));
    st32(c, cls + rwclass::suspend, mod(c, AdmaSuspend));
    st32(c, cls + rwclass::resume, 0);
    st32(c, cls + rwclass::defaults, mod(c, AdmaDefaults));
    st16(c, cls + rwclass::settingsSize, 0x30);
    st32(c, cls + 0x54, mod(c, s_admaInfo));
}
