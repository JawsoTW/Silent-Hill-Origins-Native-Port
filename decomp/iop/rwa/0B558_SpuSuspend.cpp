// rwa 0xB558 SpuSuspend(SpuDevice *d, const uint32_t flags[2]): saves each core's SPU2 state so SpuResume can put it
// back: the main volume (0xF80/0x1080, unless flags[core] has bit 24), param 0x800, the master volume
// (0x980/0xA80) and core attributes 2 and 6; then core attribute 0xA.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xB558, SpuSuspend)
{
    const uint32_t flags = arg(c, 1);
    frame(c, 0x28);
    for (uint32_t core = 0; core < 2; ++core)
    {
        if ((ld32(c, flags + core * 4) & 0x1000000) == 0)
        {
            const uint32_t volume = mod(c, spusave::mainVolume) + core * 4;
            st16(c, volume, call(c, mod(c, stub::sceSdGetParam), (core | 0xF80) & 0xFFFF));
            st16(c, volume + 2, call(c, mod(c, stub::sceSdGetParam), (core | 0x1080) & 0xFFFF));
        }
        st16(c, mod(c, spusave::param800) + core * 2, call(c, mod(c, stub::sceSdGetParam), (core | 0x800) & 0xFFFF));
        const uint32_t master = mod(c, spusave::masterVolume) + core * 4;
        st16(c, master, call(c, mod(c, stub::sceSdGetParam), (core | 0x980) & 0xFFFF));
        st16(c, master + 2, call(c, mod(c, stub::sceSdGetParam), (core | 0xA80) & 0xFFFF));
        st16(c, mod(c, spusave::attr2) + core * 2, call(c, mod(c, stub::sceSdGetCoreAttr), (core | 2) & 0xFFFF));
        st16(c, mod(c, spusave::attr6) + core * 2, call(c, mod(c, stub::sceSdGetCoreAttr), (core | 6) & 0xFFFF));
    }
    st16(c, mod(c, spusave::attrA), call(c, mod(c, stub::sceSdGetCoreAttr), 0xA));
}
