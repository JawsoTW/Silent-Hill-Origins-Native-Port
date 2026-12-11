// rwa 0xB680 SpuResume(SpuDevice *d, const uint32_t flags[2]): makes the next SpuUpdate send the effect settings
// again (each "sent" value bumped by 1), re-arms every voice not flagged in flags[core] (its saved values bumped
// by 1, then 0xBB60), and puts back the SPU2 state SpuSuspend saved (a core whose flags have bit 24 keeps its main
// volume; param 0x800 is read there and dropped).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t VoiceRestore = 0xBB60, g_voiceSlots = 0x2817C;

IOP_DECOMP(rwa, 0xB680, SpuResume)
{
    const uint32_t d = arg(c, 0), flags = arg(c, 1);
    frame(c, 0x30);
    st32(c, d + spu::effectSent, ld32(c, d + spu::effectSent) + 1);
    st16(c, d + spu::effectVolumeSent, lds16(c, d + spu::effectVolumeSent) + 1);
    st16(c, d + spu::effectVolumeSent + 2, lds16(c, d + spu::effectVolumeSent + 2) + 1);
    st32(c, d + spu::effectDelaySent, ld32(c, d + spu::effectDelaySent) + 1);
    st32(c, d + spu::effectFeedbackSent, ld32(c, d + spu::effectFeedbackSent) + 1);
    for (uint32_t i = 0; i < ld32(c, mod(c, g_voiceSlots)); ++i)
    {
        const uint32_t core = i >= 24 ? 1 : 0, bit = i < 24 ? i : i - 24;
        if ((ld32(c, flags + core * 4) & (1u << bit)) != 0)
            continue;
        const uint32_t v = mod(c, g_voices) + i * kVoiceSize;
        static constexpr uint32_t kBumped[4] = {0x8, 0xC, 0x18, 0x1C};
        for (uint32_t o : kBumped)
            st32(c, v + o, ld32(c, v + o) + 1);
        call(c, mod(c, VoiceRestore), v);
    }
    for (uint32_t core = 0; core < 2; ++core)
    {
        if ((ld32(c, flags + core * 4) & 0x1000000) == 0)
        {
            const uint32_t volume = mod(c, spusave::mainVolume) + core * 4;
            call(c, mod(c, stub::sceSdSetParam), (core | 0xF80) & 0xFFFF, ld16(c, volume));
            call(c, mod(c, stub::sceSdSetParam), (core | 0x1080) & 0xFFFF, ld16(c, volume + 2));
        }
        else
            call(c, mod(c, stub::sceSdGetParam), (core | 0x800) & 0xFFFF);
        call(c, mod(c, stub::sceSdSetParam), (core | 0x800) & 0xFFFF, ld16(c, mod(c, spusave::param800) + core * 2));
        const uint32_t master = mod(c, spusave::masterVolume) + core * 4;
        call(c, mod(c, stub::sceSdSetParam), (core | 0x980) & 0xFFFF, ld16(c, master));
        call(c, mod(c, stub::sceSdSetParam), (core | 0xA80) & 0xFFFF, ld16(c, master + 2));
        call(c, mod(c, stub::sceSdSetCoreAttr), (core | 2) & 0xFFFF, ld16(c, mod(c, spusave::attr2) + core * 2));
        call(c, mod(c, stub::sceSdSetCoreAttr), (core | 6) & 0xFFFF, ld16(c, mod(c, spusave::attr6) + core * 2));
    }
    call(c, mod(c, stub::sceSdSetCoreAttr), 0xA, ld16(c, mod(c, spusave::attrA)));
}
