// rwa 0x191C4 SpuOutClassSetup(Class *cls): fills in the second SPU output class: its GUID (0x1DC74), one pool
// slot, data 0x240 bytes aligned to 0x40, init SpuOutInit, suspend SpuOutUpdate, no resume, destroy SpuOutDestroy,
// defaults SpuOutDefaults, 0x30 bytes of settings, and +0x54 = 0x1F048. v0 is left as LowestSetBit's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t IdentityInitNamed = 0x44CC;
static constexpr uint32_t SpuOutInit = 0x194B0, SpuOutDestroy = 0x197E8, SpuOutUpdate = 0x19C38, SpuOutDefaults = 0x1A478;
static constexpr uint32_t s_spuOutGuid = 0x1DC74, s_spuOutInfo = 0x1F048;

IOP_DECOMP(rwa, 0x191C4, SpuOutClassSetup)
{
    const uint32_t cls = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, IdentityInitNamed), cls, mod(c, s_spuOutGuid), 0);
    st16(c, cls + rwclass::poolCount, 1);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) & 0xF0000000u);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) | 0x240);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) & 0x0FFFFFFFu);
    const uint32_t log2 = TableLog2(c, LowestBit16(c, 0x40));
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) | log2 << 28);
    st32(c, cls + rwclass::init, mod(c, SpuOutInit));
    st32(c, cls + rwclass::destroy, mod(c, SpuOutDestroy));
    st32(c, cls + rwclass::suspend, mod(c, SpuOutUpdate));
    st32(c, cls + rwclass::resume, 0);
    st32(c, cls + rwclass::defaults, mod(c, SpuOutDefaults));
    st16(c, cls + rwclass::settingsSize, 0x30);
    st32(c, cls + 0x54, mod(c, s_spuOutInfo));
}
