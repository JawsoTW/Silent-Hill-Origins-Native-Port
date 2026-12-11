// rwa 0x1208C SampleClassSetup(Class *cls): fills in the SPU2 sample voice class: its GUID (0x1DA44), data 0x140
// bytes aligned to 0x40, init SampleInit, suspend SampleSuspend, no resume, destroy SampleDestroy, defaults
// SampleDefaults, 0x30 bytes of settings, and +0x54 = 0x1E930. The original evaluates the inlined log2 macro with
// LowestSetBit several times over; it has no side effects, so it is called once here. v0 is left as LowestSetBit's
// result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t IdentityInitNamed = 0x44CC;
static constexpr uint32_t SampleInit = 0x12370, SampleDestroy = 0x12978, SampleSuspend = 0x12A70,
                          SampleDefaults = 0x12DFC;
static constexpr uint32_t s_sampleGuid = 0x1DA44, s_sampleInfo = 0x1E930;

IOP_DECOMP(rwa, 0x1208C, SampleClassSetup)
{
    const uint32_t cls = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, IdentityInitNamed), cls, mod(c, s_sampleGuid), 0);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) & 0xF0000000u);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) | 0x140);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) & 0x0FFFFFFFu);
    const uint32_t log2 = TableLog2(c, LowestBit16(c, 0x40));
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) | log2 << 28);
    st32(c, cls + rwclass::init, mod(c, SampleInit));
    st32(c, cls + rwclass::destroy, mod(c, SampleDestroy));
    st32(c, cls + rwclass::suspend, mod(c, SampleSuspend));
    st32(c, cls + rwclass::resume, 0);
    st32(c, cls + rwclass::defaults, mod(c, SampleDefaults));
    st16(c, cls + rwclass::settingsSize, 0x30);
    st32(c, cls + 0x54, mod(c, s_sampleInfo));
}
