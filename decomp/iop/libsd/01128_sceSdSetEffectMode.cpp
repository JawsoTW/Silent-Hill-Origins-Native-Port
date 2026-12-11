// libsd 0x1128 sceSdSetEffectMode(core, param): sets the core's reverb to a mode's preset with delay, feedback and
// depth 0. param->mode's low byte is the mode (0-9, else returns -100); bit 0x100 also starts clearing the work area
// (sceSdCleanEffectWorkArea, not waited for) on DMA channel 0, or 1 with bit 0x200. Effects are switched off in
// ATTR meanwhile if they were on. Returns 0 or the clean's result.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x1128, sceSdSetEffectMode)
{
    const uint32_t core = arg(c, 0), param = arg(c, 1);
    const uint32_t f = frame(c, 0x80);
    saveRa(c, 0x7C);
    const uint32_t params = f + 0x10, intrState = f + 0x5C, readBack = f + 0x58;
    const uint32_t attrReg = SPU2_ATTR + (core << 10);
    st32(c, params, 0);
    uint32_t mode = ld32(c, param + 0x4);
    const bool clean = (mode & 0x100) != 0;
    const uint32_t channel = clean ? (mode & 0x200) != 0 : 0;
    mode &= 0xFF;
    if (mode >= 10)
    {
        ret(c, static_cast<uint32_t>(-100));
        return;
    }
    const uint32_t state = mod(c, g_effect) + core * 0x14;
    st32(c, state + effect::mode, mode);
    st32(c, state + effect::delay, 0);
    st32(c, state + effect::feedback, 0);
    const uint32_t end = call(c, mod(c, fn_EffectAreaEnd), core);
    st32(c, mod(c, g_effectStart) + 4 * core, end - ((ld32(c, mod(c, g_effectBlocks) + 4 * mode) << 3) - 1));
    CopyPreset(c, params, mode);

    const bool wasOn = ((ld16(c, attrReg) >> 7) & 1) != 0;
    if (wasOn)
    {
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        st16(c, attrReg, ld16(c, attrReg) & 0xFF7F);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
    }
    st16(c, SPU2_EVOL_L + core * 0x28, 0);
    st16(c, SPU2_EVOL_R + core * 0x28, 0);
    call(c, mod(c, fn_SetEffectParams), core, params);
    st16(c, SPU2_ESA + (core << 10), ld32(c, mod(c, g_effectStart) + 4 * core) >> 17);
    st16(c, SPU2_ESA + 2 + (core << 10), ld32(c, mod(c, g_effectStart) + 4 * core) >> 1);
    if (wasOn)
    {
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        st16(c, attrReg, ld16(c, attrReg) | 0x80);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
        st32(c, readBack, ld16(c, attrReg));
    }
    ret(c, 0);
    if (clean)
        call(c, mod(c, fn_sceSdCleanEffectWorkArea), core, channel, mode);
}
