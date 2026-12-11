// rwa 0xB3C4 SpuApplyEffect(SpuDevice *d): on each core in use, sets the device's sceSdEffectAttr and turns effects
// on (off for mode -1, i.e. SpuSetEffect mode 0), with interrupts off.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xB3C4, SpuApplyEffect)
{
    const uint32_t d = arg(c, 0);
    const uint32_t state = frame(c, 0x28) + 0x24;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    for (uint32_t core = 0; core < 2; ++core)
        if ((ld32(c, d + spu::cores) & (1u << core)) != 0)
        {
            call(c, mod(c, stub::sceSdSetEffectAttr), core, d + spu::effectAttr);
            const bool on = ld32(c, d + spu::effectAttr + 4) + 2 != 1;
            call(c, mod(c, stub::sceSdSetCoreAttr), (core | 2) & 0xFFFF, on ? 1 : 0);
        }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
}
