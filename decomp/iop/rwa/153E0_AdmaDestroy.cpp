// rwa 0x153E0 AdmaDestroy(Object *o, a1, a2): the AutoDMA stream output's destroy: the core's input volume to 0
// (BVOLL / BVOLR), fn_15C88 when p[0x248] & 0x80, both buffer slots cleared (SpuSlotClear core * 2 + 3 and + 4),
// AdmaFlush(o, 1), the word table and the buffer given back to the allocator, the EE told (EeRequest command 0x28,
// sleeping until it answers), and the binding released (PlayerReleaseBinding(o, a1, a2), whose result it returns).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t EeRequest = 0x10EA0, SpuSlotClear = 0xE508, AdmaFlush = 0x159F0, fn_15C88 = 0x15C88;
static constexpr uint32_t PlayerReleaseBinding = 0x9A20;

IOP_DECOMP(rwa, 0x153E0, AdmaDestroy)
{
    const uint32_t o = arg(c, 0), a1 = arg(c, 1), a2 = arg(c, 2);
    frame(c, 0x38);
    const uint32_t p = o + 0x40;
    call(c, mod(c, stub::sceSdSetParam), (ld32(c, p + 0x40) | 0xF80) & 0xFFFF, 0);
    call(c, mod(c, stub::sceSdSetParam), (ld32(c, p + 0x40) | 0x1080) & 0xFFFF, 0);
    if (ld32(c, p + 0x248) & 0x80)
        call(c, mod(c, fn_15C88), o);
    call(c, mod(c, SpuSlotClear), ld32(c, p + 0x40) * 2 + 3);
    call(c, mod(c, SpuSlotClear), ld32(c, p + 0x40) * 2 + 4);
    call(c, mod(c, AdmaFlush), o, 1);
    uint32_t alloc = ld32(c, p + 0x34);
    c.v0 = ld32(c, alloc + 4);
    call(c, c.v0, ld32(c, p + 0x94), ld32(c, alloc + 8));
    alloc = ld32(c, p + 0x34);
    c.v0 = ld32(c, alloc + 4);
    call(c, c.v0, ld32(c, p + 0x3C), ld32(c, alloc + 8));
    call(c, mod(c, EeRequest), ld32(c, p + 0x44), ld32(c, p + 0x48), 0x40, 0x28, 0, 0, 0, 0);
    call(c, mod(c, stub::SleepThread));
    call(c, mod(c, PlayerReleaseBinding), o, a1, a2);
}
