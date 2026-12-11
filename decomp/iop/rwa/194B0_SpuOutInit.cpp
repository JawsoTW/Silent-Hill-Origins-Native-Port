// rwa 0x194B0 Object *SpuOutInit(Object *o, parent, const SpuOutSettings *s, a3, arg4): the play state
// (PlayerInit), a binding of the player port (GUID 0x1DAEC) to o's class at o + 0x70 (with s[0x14] and s[0x18]),
// then at p = o + 0x40: the allocator s[0x20] (+0x34), s[0x2C] (+0x3C), n = s[0xC] request slots (+0x58), the
// format's +0x1A (+0x5C) and +0x1C (+0x68) half-words, the done callback s[0x24] / s[0x28] (+0x20C / +0x210), the
// format's first word (+0x40), both volumes 0x7FFF (+0x1F8 / +0x1FA), the core's attributes (sceSdGetCoreAttr(10),
// +0x202; bit 0 picks flag 0x100, else 0x200, in the flags at +0x200) and the states +0x6C..+0x78 = 0, 3, 0, 2.
// The block rate (+0x7C) is the 64-bit product's low half of (0xFFFFFFFF / lo(0xAEC3 * rate)) and twice the rate
// (MulTo64, as the original computes it), +0x208 = rate / (+0x7C >> 9). One allocation of 0x200 + 4n bytes (none:
// returns 0) holds a 0x200-byte bounce buffer (+0x38) and the request slots (+0x44, cleared). Then two buffer rings:
// slot 3 at +0x80 (blocks at +0x118, done callback SpuOutBlockDone with o at +0x8C / +0x90) and slot 4 at +0xCC
// (blocks at +0x188); +0x204 = the shared play buffer (+0x128). The pause flag is set (SpuOutPauseSetter with 1),
// the pass starts (PlayerFinished) and o is taken off the list it was linked into at +0x14. Returns o.
#include <initializer_list>
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PlayerInit = 0x97FC, PlayerFinished = 0x98BC, PortFind = 0x7264, PortConnect = 0x6940;
static constexpr uint32_t MulTo64 = 0x59F4, BufferRingInit = 0xE028, SpuOutBlockDone = 0x198D8;
static constexpr uint32_t SpuOutPauseSetter = 0x1A4D8, s_playerPortGuid = 0x1DAEC;

IOP_DECOMP(rwa, 0x194B0, SpuOutInit)
{
    const uint32_t o = arg(c, 0), parent = arg(c, 1), s = arg(c, 2), a3 = arg(c, 3), arg4 = arg(c, 4);
    const uint32_t fr = frame(c, 0x40);
    const uint32_t p = o + 0x40;
    if (call(c, mod(c, PlayerInit), o, parent, s, a3, arg4) == 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t port = call(c, mod(c, PortFind), mod(c, s_playerPortGuid));
    st32(c, o + 0x70, call(c, mod(c, PortConnect), port, ld32(c, o + 0), ld32(c, s + 0x14), ld32(c, s + 0x18)));
    st32(c, p + 0x34, ld32(c, s + 0x20));
    st32(c, p + 0x3C, ld32(c, s + 0x2C));
    st32(c, p + 0x58, ld32(c, s + 0xC));
    st32(c, p + 0x5C, ld16(c, ld32(c, s + 0x1C) + 0x1A));
    st32(c, p + 0x68, ld16(c, ld32(c, s + 0x1C) + 0x1C));
    st32(c, p + 0x20C, ld32(c, s + 0x24));
    st32(c, p + 0x210, ld32(c, s + 0x28));
    for (uint32_t off : {0x4Cu, 0x50u, 0x54u, 0x48u, 0x60u, 0x64u})
        st32(c, p + off, 0);
    st16(c, p + 0x200, 0);
    st32(c, p + 0x40, ld32(c, ld32(c, ld32(c, s + 0x1C) + 0x14)));
    st16(c, p + 0x1F8, 0x7FFF);
    st16(c, p + 0x1FA, 0x7FFF);
    st16(c, p + 0x202, call(c, mod(c, stub::sceSdGetCoreAttr), 0xA));
    const uint32_t flag = (ld16(c, p + 0x202) & 1) ? 0x100 : 0x200;
    st16(c, p + 0x200, ld16(c, p + 0x200) | flag);
    st32(c, p + 0x6C, 0);
    st32(c, p + 0x70, 3);
    st32(c, p + 0x74, 0);
    st32(c, p + 0x78, 2);
    const uint32_t hi = fr + 0x34, lo = fr + 0x38, lo2 = fr + 0x3C;
    call(c, mod(c, MulTo64), ld32(c, ld32(c, ld32(c, s + 0x1C) + 0x14)), 0xAEC3, hi, lo);
    {
        const uint32_t q = divu(0xFFFFFFFFu, ld32(c, lo));
        const uint32_t twice = ld32(c, ld32(c, s + 0x1C) + 0xC) << 1;
        st32(c, lo2, twice);
        call(c, mod(c, MulTo64), q, twice, hi, lo2);
    }
    st32(c, p + 0x7C, ld32(c, lo2));
    st32(c, p + 0x208, divu(ld32(c, ld32(c, s + 0x1C) + 0xC), ld32(c, lo2) >> 9));
    {
        const uint32_t alloc = ld32(c, p + 0x34);
        const uint32_t bytes = ld32(c, p + 0x58) * 4 + 0x200;
        c.v0 = ld32(c, alloc + 0);
        st32(c, p + 0x38, call(c, c.v0, bytes, ld32(c, alloc + 8)));
    }
    if (ld32(c, p + 0x38) == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, p + 0x44, ld32(c, p + 0x38) + 0x200);
    const uint32_t i = fr + 0x34;
    for (st32(c, i, 0); ld32(c, i) < ld32(c, p + 0x58); st32(c, i, ld32(c, i) + 1))
        st32(c, ld32(c, p + 0x44) + ld32(c, i) * 4, 0);
    call(c, mod(c, BufferRingInit), p + 0x80, 3, 0x200, 0x200, 2, p + 0x118);
    st32(c, p + 0x8C, mod(c, SpuOutBlockDone));
    st32(c, p + 0x90, o);
    call(c, mod(c, BufferRingInit), p + 0xCC, 4, 0x200, 0x200, 2, p + 0x188);
    st32(c, p + 0x204, ld32(c, p + 0x128));
    {
        const uint32_t args = fr + 0x28;
        st32(c, args + 8, 1);
        st32(c, args + 0, 0);
        st32(c, args + 4, 0);
        call(c, mod(c, SpuOutPauseSetter), o, args);
    }
    call(c, mod(c, PlayerFinished), o);
    if (const uint32_t next = ld32(c, o + 0x14))
    {
        st32(c, ld32(c, o + 0x18), next);
        st32(c, ld32(c, o + 0x14) + 4, ld32(c, o + 0x18));
        st32(c, o + 0x18, 0);
        st32(c, o + 0x14, 0);
    }
    ret(c, o);
}
