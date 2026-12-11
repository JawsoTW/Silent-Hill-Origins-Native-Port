// rwa 0x18434 DemuxClassSetup(Class *cls): fills in the demultiplexer class: its GUID (0x1DC4C), data 0xC0 bytes
// aligned to 0x40, init DemuxInit, suspend DemuxUpdate, resume ReturnSelf_18B54, destroy DemuxDestroy, defaults
// DemuxDefaults, 0x20 bytes of settings. v0 is left as LowestSetBit's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t IdentityInitNamed = 0x44CC;
static constexpr uint32_t DemuxInit = 0x18714, DemuxDestroy = 0x189CC, DemuxUpdate = 0x18A44, ReturnSelf_18B54 = 0x18B54;
static constexpr uint32_t DemuxDefaults = 0x18B5C, s_demuxGuid = 0x1DC4C;

IOP_DECOMP(rwa, 0x18434, DemuxClassSetup)
{
    const uint32_t cls = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, IdentityInitNamed), cls, mod(c, s_demuxGuid), 0);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) & 0xF0000000u);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) | 0xC0);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) & 0x0FFFFFFFu);
    const uint32_t log2 = TableLog2(c, LowestBit16(c, 0x40));
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) | log2 << 28);
    st32(c, cls + rwclass::init, mod(c, DemuxInit));
    st32(c, cls + rwclass::destroy, mod(c, DemuxDestroy));
    st32(c, cls + rwclass::suspend, mod(c, DemuxUpdate));
    st32(c, cls + rwclass::resume, mod(c, ReturnSelf_18B54));
    st32(c, cls + rwclass::defaults, mod(c, DemuxDefaults));
    st16(c, cls + rwclass::settingsSize, 0x20);
}
