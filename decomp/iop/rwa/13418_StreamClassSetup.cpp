// rwa 0x13418 StreamClassSetup(Class *cls): fills in the stream player class: its GUID (0x1DA84), data 0x200
// bytes aligned to 0x40, init StreamPlayerInit, suspend StreamPlayerSuspend, destroy StreamPlayerDestroy, defaults
// StreamPlayerDefaults, 0x58 bytes of settings, and +0x54 = 0x1EB14. Unlike the other class setups it leaves the
// resume slot (+0x30) as it was. The inlined log2 macro is evaluated once here (no side effects; see
// SampleClassSetup). v0 is left as LowestSetBit's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t IdentityInitNamed = 0x44CC;
static constexpr uint32_t StreamPlayerInit = 0x136F8, StreamPlayerDestroy = 0x138AC, StreamPlayerSuspend = 0x139D4,
                          StreamPlayerDefaults = 0x13BD0;
static constexpr uint32_t s_streamPlayerGuid = 0x1DA84, s_streamPlayerInfo = 0x1EB14;

IOP_DECOMP(rwa, 0x13418, StreamClassSetup)
{
    const uint32_t cls = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, IdentityInitNamed), cls, mod(c, s_streamPlayerGuid), 0);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) & 0xF0000000u);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) | 0x200);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) & 0x0FFFFFFFu);
    const uint32_t log2 = TableLog2(c, LowestBit16(c, 0x40));
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) | log2 << 28);
    st32(c, cls + rwclass::init, mod(c, StreamPlayerInit));
    st32(c, cls + rwclass::destroy, mod(c, StreamPlayerDestroy));
    st32(c, cls + rwclass::suspend, mod(c, StreamPlayerSuspend));
    st32(c, cls + rwclass::defaults, mod(c, StreamPlayerDefaults));
    st16(c, cls + rwclass::settingsSize, 0x58);
    st32(c, cls + 0x54, mod(c, s_streamPlayerInfo));
}
