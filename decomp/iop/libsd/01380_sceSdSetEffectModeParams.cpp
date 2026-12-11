// libsd 0x1380 sceSdSetEffectModeParams(core, attr): changes the running reverb's depth, and for echo/delay (modes 7
// and 8) its delay and feedback, without switching it off. attr->mode's low byte must be the core's current mode
// (else returns -100). For 7/8 only the registers the delay and feedback move are rewritten (mask 0x0C011C80).
// Returns 0.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x1380, sceSdSetEffectModeParams)
{
    const uint32_t core = arg(c, 0), attr = arg(c, 1);
    const uint32_t f = frame(c, 0x68);
    saveRa(c, 0x60);
    const uint32_t params = f + 0x10;
    const uint32_t wanted = ld8(c, attr + 0x4);
    const uint32_t state = mod(c, g_effect) + core * 0x14;
    if (wanted >= 10 || ld32(c, state + effect::mode) != wanted)
    {
        ret(c, static_cast<uint32_t>(-100));
        return;
    }
    const uint32_t mode = ld32(c, state + effect::mode);
    if (static_cast<int32_t>(mode) < 9 && !(static_cast<int32_t>(mode) < 7))
    {
        CopyPreset(c, params, mode);
        st32(c, params, 0x0C011C80u);
        const uint32_t hw = params + 4;
        const uint32_t first = ld16(c, hw + 0x0);
        st32(c, state + effect::delay, ld32(c, attr + 0xC));
        const uint32_t d = ld32(c, state + effect::delay) + 1;
        st32(c, state + effect::feedback, ld32(c, attr + 0x10));
        st16(c, hw + 0x14, (d << 6) - first);
        st16(c, hw + 0x16, (d << 5) - ld16(c, hw + 0x2));
        st16(c, hw + 0x18, ld16(c, hw + 0x1A) + (d << 5));
        st16(c, hw + 0x20, ld16(c, hw + 0x22) + (d << 5));
        st16(c, hw + 0x34, ld16(c, hw + 0x38) + (d << 5));
        st16(c, hw + 0x36, ld16(c, hw + 0x3A) + (d << 5));
        st16(c, hw + 0xE, ld32(c, state + effect::feedback) * 258);
        call(c, mod(c, fn_SetEffectParams), core, params);
    }
    st16(c, SPU2_EVOL_L + core * 0x28, ld16(c, attr + 0x8));
    st16(c, SPU2_EVOL_R + core * 0x28, ld16(c, attr + 0xA));
    call(c, mod(c, fn_StackDelay));
    ret(c, 0);
}
