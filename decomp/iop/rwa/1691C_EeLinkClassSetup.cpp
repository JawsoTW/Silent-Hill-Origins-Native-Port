// rwa 0x1691C EeLinkClassSetup(Class *cls): fills in the EE link device class: its GUID (0x1DC3C), data 0x1F40
// bytes aligned to 0x30's lowest bit (16), init EeLinkInit, suspend EeLinkSuspend, resume EeLinkResume, destroy
// EeLinkDestroy, no settings. v0 is left as LowestSetBit's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t IdentityInitNamed = 0x44CC;
static constexpr uint32_t EeLinkInit = 0x16BEC, EeLinkDestroy = 0x16C60, EeLinkSuspend = 0x16C6C, EeLinkResume = 0x16C98;
static constexpr uint32_t s_linkGuid = 0x1DC3C;

IOP_DECOMP(rwa, 0x1691C, EeLinkClassSetup)
{
    const uint32_t cls = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, IdentityInitNamed), cls, mod(c, s_linkGuid), 0);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) & 0xF0000000u);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) | 0x1F40);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) & 0x0FFFFFFFu);
    const uint32_t log2 = TableLog2(c, LowestBit16(c, 0x30));
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) | log2 << 28);
    st32(c, cls + rwclass::init, mod(c, EeLinkInit));
    st32(c, cls + rwclass::destroy, mod(c, EeLinkDestroy));
    st32(c, cls + rwclass::suspend, mod(c, EeLinkSuspend));
    st32(c, cls + rwclass::resume, mod(c, EeLinkResume));
    st16(c, cls + rwclass::settingsSize, 0);
}
