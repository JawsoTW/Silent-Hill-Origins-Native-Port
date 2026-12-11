// rwa 0x14EA8 Object *AdmaInit(Object *o, parent, const AdmaSettings *s, a3, arg4): the AutoDMA stream output's
// init. The play state (PlayerInit) first, then the state at p = o + 0x40: a binding of the player port (GUID
// 0x1DAEC) to o's class at +0x30; counts and sizes from s (entries s[0xC], the format s[0x1C]: channels and bytes
// per block, the allocator s[0x20] { alloc, free, param }, s[0x24], s[0x28]); a 16-byte-per-channel buffer and a
// word table (s[0xC] words, cleared), both from the allocator (a failure frees what was got and returns 0). Then it
// asks the EE side which core to use (fn_10EA0 command 0x24, then 0x25 to core 0 when s[0x2C] & 2 and to core 1
// when s[0x2C] & 1, sleeping until each answer; p[0x40] = the core), clears the buffer, sets the rate (0xBB80) and
// makes the two buffer rings (slots 3/4 on core 0, 5/6 on core 1, 0x200 bytes each, 2 blocks); the second ring's
// filler is fn_15D4C. Finally the core's input volume is set to full (BVOLL / BVOLR 0x7FFF) and its MMIX gets the
// sound data input bits (0xC0, 0x30 cleared) with interrupts held off, and the pass starts (PlayerFinished).
// Returns o, or 0.
#include "rwa.h"
#include <initializer_list>
using namespace rwa;

static constexpr uint32_t PlayerInit = 0x97FC, PlayerFinished = 0x98BC, PortFind = 0x7264, PortConnect = 0x6940;
static constexpr uint32_t EeRequest = 0x10EA0, AdmaSetRate = 0x157D4, BufferRingInit = 0xE028, AdmaFill = 0x15D4C;
static constexpr uint32_t s_playerPortGuid = 0x1DAEC;

IOP_DECOMP(rwa, 0x14EA8, AdmaInit)
{
    const uint32_t o = arg(c, 0), parent = arg(c, 1), s = arg(c, 2), a3 = arg(c, 3), arg4 = arg(c, 4);
    const uint32_t fr = frame(c, 0x38);
    const uint32_t p = o + 0x40;
    if (call(c, mod(c, PlayerInit), o, parent, s, a3, arg4) == 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t port = call(c, mod(c, PortFind), mod(c, s_playerPortGuid));
    st32(c, o + 0x70, call(c, mod(c, PortConnect), port, ld32(c, o + 0), 0, 0));
    for (uint32_t off : {0x34u, 0x3Cu, 0x40u, 0x44u, 0x48u, 0x4Cu, 0x50u, 0x54u, 0x58u, 0x84u, 0x88u, 0x8Cu, 0x90u,
                         0x94u, 0xA4u, 0xA0u, 0x9Cu, 0x98u, 0xACu, 0xB0u, 0xB4u, 0xB8u, 0xBCu, 0x248u, 0xC0u, 0xC4u,
                         0xC8u})
        st32(c, p + off, 0);
    st32(c, p + 0xA8, 3);
    st32(c, p + 0x38, 0xBB80);
    st32(c, p + 0xCC, 0);
    st32(c, p + 0x84, ld32(c, s + 0xC));
    st32(c, p + 0x88, ld8(c, ld32(c, ld32(c, s + 0x1C) + 0x14) + wfmt::channels));
    st32(c, p + 0x8C, ld32(c, ld32(c, s + 0x1C) + 0x20));
    st32(c, p + 0x34, ld32(c, s + 0x20));
    st32(c, p + 0xBC, ld32(c, ld32(c, s + 0x1C) + 0x14));
    st32(c, p + 0x24C, ld32(c, s + 0x24));
    st32(c, p + 0x250, ld32(c, s + 0x28));
    st32(c, p + 0x90, divu(ld32(c, p + 0x8C), ld32(c, p + 0x88)));
    st32(c, p + 0xC4, ld32(c, p + 0x8C) >> 9);
    st32(c, p + 0xC4, divu(ld32(c, p + 0xC4), ld32(c, p + 0x88)));
    st32(c, p + 0xA4, 2);
    st32(c, p + 0xA0, 0);
    st32(c, p + 0x9C, 3);
    st32(c, p + 0x98, 0);

    // the buffers, from the allocator { alloc(size, param), free(ptr, param), param }
    uint32_t alloc = ld32(c, p + 0x34);
    c.v0 = ld32(c, alloc + 0);
    st32(c, p + 0x3C, call(c, c.v0, ld32(c, p + 0x88) << 4, ld32(c, alloc + 8)));
    if (ld32(c, p + 0x3C) == 0)
    {
        ret(c, 0);
        return;
    }
    alloc = ld32(c, p + 0x34);
    c.v0 = ld32(c, alloc + 0);
    st32(c, p + 0x94, call(c, c.v0, ld32(c, p + 0x84) << 2, ld32(c, alloc + 8)));
    auto dropBuffer = [&]() {
        const uint32_t a = ld32(c, p + 0x34);
        c.v0 = ld32(c, a + 4);
        call(c, c.v0, ld32(c, p + 0x3C), ld32(c, a + 8));
        st32(c, p + 0x3C, 0);
        ret(c, 0);
    };
    if (ld32(c, p + 0x94) == 0)
    {
        dropBuffer();
        return;
    }
    for (uint32_t i = 0; i < ld32(c, p + 0x84); ++i)
        st32(c, ld32(c, p + 0x94) + i * 4, 0);

    // which core: ask the EE side and sleep until it answers
    st32(c, p + 0x44, 0);
    st32(c, p + 0x48, p + 0x44);
    st32(c, p + 0x4C, call(c, mod(c, stub::GetThreadId)));
    st32(c, p + 0x50, ld8(c, ld32(c, ld32(c, s + 0x1C) + 0x14) + wfmt::channels));
    st32(c, p + 0x58, 0);
    call(c, mod(c, EeRequest), 0, 0, 0, 0x24, 0, 0, ld32(c, p + 0x48), 0);
    call(c, mod(c, stub::SleepThread));
    st32(c, p + 0x54, 0xC);
    if (ld32(c, s + 0x2C) & 2)
    {
        call(c, mod(c, EeRequest), ld32(c, p + 0x44), ld32(c, p + 0x48), 0x40, 0x25, 0, 0, 0, 0);
        call(c, mod(c, stub::SleepThread));
        if (ld32(c, p + 0x54) == ld32(c, p + 0x58))
            st32(c, p + 0x40, 1);
    }
    if (ld32(c, p + 0x54) != ld32(c, p + 0x58) && (ld32(c, s + 0x2C) & 1))
    {
        st32(c, p + 0x54, 3);
        call(c, mod(c, EeRequest), ld32(c, p + 0x44), ld32(c, p + 0x48), 0x40, 0x25, 0, 0, 0, 0);
        call(c, mod(c, stub::SleepThread));
        if (ld32(c, p + 0x54) == ld32(c, p + 0x58))
            st32(c, p + 0x40, 0);
    }
    if (ld32(c, p + 0x54) != ld32(c, p + 0x58))
    {
        dropBuffer();
        return;
    }

    call(c, mod(c, stub::memset), ld32(c, p + 0x3C), 0, ld32(c, p + 0x88) << 4);
    call(c, mod(c, AdmaSetRate), o, 0xBB80);
    const bool core1 = ld32(c, p + 0x40) != 0;
    call(c, mod(c, BufferRingInit), p + 0xD0, core1 ? 5 : 3, 0x200, 0x200, 2, p + 0x168);
    call(c, mod(c, BufferRingInit), p + 0x11C, core1 ? 6 : 4, 0x200, 0x200, 2, p + 0x1D8);
    st32(c, p + 0x124, 2);
    st32(c, p + 0x128, mod(c, AdmaFill));
    st32(c, p + 0x12C, p);
    st32(c, p + 0xC0, ld32(c, p + 0x178));
    call(c, mod(c, stub::sceSdSetParam), (ld32(c, p + 0x40) | 0xF80) & 0xFFFF, 0x7FFF);  // BVOLL
    call(c, mod(c, stub::sceSdSetParam), (ld32(c, p + 0x40) | 0x1080) & 0xFFFF, 0x7FFF); // BVOLR
    const uint32_t state = fr + 0x34;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    const uint32_t mmix = call(c, mod(c, stub::sceSdGetParam), (ld32(c, p + 0x40) | 0x800) & 0xFFFF);
    call(c, mod(c, stub::sceSdSetParam), (ld32(c, p + 0x40) | 0x800) & 0xFFFF, ((mmix & 0xFFCF) | 0xC0) & 0xFFFF);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    call(c, mod(c, PlayerFinished), o);
    ret(c, o);
}
