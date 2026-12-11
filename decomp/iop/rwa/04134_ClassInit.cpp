// rwa 0x4134 Class *ClassInit(Class *cls): sets a class up empty: its port entries reset (both lists, when it has ports),
// no Identity, an empty PortTable and port list, no pool, data size 0 with the default alignment (the byte at
// 0x1E111, minus 1, as log2), 8 objects per pool block, no children, not linked, no functions.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PortEntriesInit = 0x4DDC, IdentityInit = 0x81D4;
static constexpr uint32_t s_defaultAlign = 0x1E111; // signed byte: data alignment log2 + 1

IOP_DECOMP(rwa, 0x4134, ClassInit)
{
    frame(c, 0x18);
    const uint32_t cls = arg(c, 0);
    if (ld32(c, cls + rwclass::flags) & 4)
    {
        call(c, mod(c, PortEntriesInit), cls, 1);
        call(c, mod(c, PortEntriesInit), cls, 2);
    }
    call(c, mod(c, IdentityInit), cls);
    if (ld32(c, cls + rwclass::flags) & 4)
    {
        const uint32_t t = ld32(c, cls + rwclass::ports);
        st32(c, t + 0x4, t + 0x4); // Link head of the port bindings
        st32(c, t + 0x8, t + 0x4);
        st32(c, t + 0x0, 0);
        st32(c, t + 0x10, 0);
        st32(c, t + 0x14, 0);
        st16(c, t + 0xC, 0);
        st16(c, t + 0xE, 0);
    }
    if (ld32(c, cls + rwclass::flags) & 8)
    {
        const uint32_t l = ld32(c, cls + 0x50);
        st32(c, l + link::next, l);
        st32(c, l + link::prev, l);
    }
    st32(c, cls + rwclass::pool, 0);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) & 0xF0000000);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) << 4 >> 4);
    const int32_t align = lds8(c, mod(c, s_defaultAlign));
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) | static_cast<uint32_t>(align - 1) << 28);
    st16(c, cls + rwclass::poolCount, 8);
    st16(c, cls + rwclass::settingsSize, 0);
    st32(c, cls + 0x54, 0);
    st32(c, cls + rwclass::children + link::next, cls + rwclass::children);
    st32(c, cls + rwclass::children + link::prev, cls + rwclass::children);
    st32(c, cls + rwclass::childLink + link::prev, 0);
    st32(c, cls + rwclass::childLink + link::next, 0);
    st32(c, cls + 0x20, cls + 0x20);
    st32(c, cls + 0x24, cls + 0x20);
    for (uint32_t o = rwclass::init; o <= rwclass::defaults; o += 4) // init .. defaults: no functions
        st32(c, cls + o, 0);
}
