// rwa 0xA7CC SpuSetKeys(uint16_t reg, uint32_t *core0, uint32_t *core1): writes a key-on/key-off switch
// (reg = SD_S_KON 0x1500 or SD_S_KOFF 0x1600) for both cores from *core0/*core1 and clears them. Writes of the
// same kind are kept at least 0x2A system clocks apart: when the last one (its time in s_lastKeyOff/s_lastKeyOn)
// was sooner, the thread first sleeps for (0x2A - that time in microseconds) + 200 us.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t s_lastKeyOff = 0x1FF64, s_lastKeyOn = 0x1FF68;

IOP_DECOMP(rwa, 0xA7CC, SpuSetKeys)
{
    const uint32_t reg = arg(c, 0) & 0xFFFF, core0 = arg(c, 1), core1 = arg(c, 2);
    const uint32_t f = frame(c, 0x40);
    const uint32_t last = mod(c, reg == 0x1600 ? s_lastKeyOff : s_lastKeyOn);
    const uint32_t then = ld32(c, last);
    const uint32_t now = call(c, mod(c, stub::GetSystemTimeLow));
    const uint32_t elapsed = now >= then ? now - then : (0xFFFFFFFFu - then) + now;
    if (elapsed < 0x2A)
    {
        const uint32_t clock = f + 0x34, usec = f + 0x3C; // iop_sys_clock_t {lo, hi}, then the microseconds
        for (uint32_t i = 0; i < 8; ++i)
            st8(c, clock + i, 0);
        st32(c, clock, elapsed);
        call(c, mod(c, stub::SysClock2USec), clock, 0, usec);
        st32(c, usec, 0x2A - ld32(c, usec));
        call(c, mod(c, stub::DelayThread), ld32(c, usec) + 0xC8);
    }
    call(c, mod(c, stub::sceSdSetSwitch), arg(c, 0) & 0xFFFF, ld32(c, core0));
    call(c, mod(c, stub::sceSdSetSwitch), (reg | 1) & 0xFFFF, ld32(c, core1));
    st32(c, last, call(c, mod(c, stub::GetSystemTimeLow)));
    st32(c, core0, 0);
    st32(c, core1, 0);
}
