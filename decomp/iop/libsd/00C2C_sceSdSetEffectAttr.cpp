// libsd 0x0C2C sceSdSetEffectAttr(core, attr): sets the core's reverb from a sceSdEffectAttr {core, mode, depth_L,
// depth_R, delay, feedback}. mode's low byte is the effect mode (0-9, else returns -100); bit 0x100 also clears
// the work area (the old mode's before, the new one's after) on DMA channel 0, or 1 with bit 0x200. The mode's
// preset (g_effectPresets) is the register block; modes 7 and 8 (echo, delay) take attr's delay (and feedback)
// into it. Effects are switched off in the core's ATTR register meanwhile if they were on, and back on after.
// Sets the work area start registers (ESA) from g_effectStart. Returns 0 or the clear's error.
// Quirk kept: the code keeps a flag that is always 1 (every "if" on it is taken).
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x0C2C, sceSdSetEffectAttr)
{
    const uint32_t core = arg(c, 0), attr = arg(c, 1);
    const uint32_t f = frame(c, 0x98);
    saveRa(c, 0x94);
    const uint32_t params = f + 0x10, intrState = f + 0x5C, oldMode = f + 0x60, coreRegs = f + 0x64,
                   echo = f + 0x68, readBack = f + 0x58;
    st32(c, c.sp + 4, attr); // the original keeps attr in its caller's argument slot
    const uint32_t attrReg = 0xBF90019Au + (core << 10);
    st32(c, oldMode, 0);
    st32(c, echo, 0);
    st32(c, params, 0);

    uint32_t mode = ld32(c, attr + 0x4);
    bool clear = false;
    uint32_t channel = 0;
    if (mode & 0x100)
    {
        clear = true;
        st32(c, oldMode, ld32(c, mod(c, g_effect) + core * 0x14 + effect::mode));
        channel = (mode & 0x200) != 0;
    }
    mode &= 0xFF;
    if (mode >= 10)
    {
        ret(c, static_cast<uint32_t>(-100));
        return;
    }

    const uint32_t state = mod(c, g_effect) + core * 0x14;
    st32(c, state + effect::mode, mode);
    st32(c, coreRegs, core << 9);
    const uint32_t end = call(c, mod(c, fn_EffectAreaEnd), core);
    st32(c, mod(c, g_effectStart) + 4 * core, end - ((ld32(c, mod(c, g_effectBlocks) + 4 * mode) << 3) - 1));
    call(c, mod(c, fn_CopyBytes), params, mod(c, g_effectPresets) + ld32(c, state + effect::mode) * 0x44, 0x44);

    if (mode == 7)
    {
        st32(c, state + effect::feedback, 0x80);
        st32(c, state + effect::delay, 0x80);
    }
    else if (mode == 8)
    {
        st32(c, state + effect::feedback, 0);
        st32(c, state + effect::delay, 0x80);
    }
    else
    {
        st32(c, state + effect::feedback, 0);
        st32(c, state + effect::delay, 0);
    }

    if (mode == 7 || mode == 8)
    {
        // echo and delay: the delay moves the reverb's sound RAM offsets (halfwords of the block)
        st32(c, echo, 1);
        const uint32_t hw = params + 4;
        const uint32_t delay = ld32(c, attr + 0xC);
        st32(c, state + effect::delay, delay);
        const uint32_t d = delay + 1;
        st16(c, hw + 0x14, (d << 6) - ld16(c, hw + 0x0));
        st16(c, hw + 0x16, (d << 5) - ld16(c, hw + 0x2));
        st16(c, hw + 0x20, ld16(c, hw + 0x22) + (d << 5));
        st16(c, hw + 0x18, ld16(c, hw + 0x1A) + (d << 5));
        st16(c, hw + 0x36, ld16(c, hw + 0x3A) + (d << 5));
        st16(c, hw + 0x34, ld16(c, hw + 0x38) + (d << 5));
        const uint32_t feedback = ld32(c, attr + 0x10);
        st32(c, state + effect::feedback, feedback);
        st16(c, hw + 0xE, feedback * 258);
    }

    // switch effects off while the registers change, if they are on
    const bool wasOn = ((ld16(c, attrReg) >> 7) & 1) != 0;
    if (wasOn)
    {
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        st16(c, attrReg, ld16(c, attrReg) & 0xFF7F);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
    }
    int32_t result = 0;
    bool failed = false;
    if (wasOn && clear)
    {
        result = static_cast<int32_t>(call(c, mod(c, fn_sceSdClearEffectWorkArea), core, channel, ld32(c, oldMode)));
        failed = result < 0;
    }
    if (!failed)
    {
        st16(c, 0xBF900764u + core * 0x28, ld16(c, attr + 0x8));
        st16(c, 0xBF900766u + core * 0x28, ld16(c, attr + 0xA));
        call(c, mod(c, fn_SetEffectParams), core, params);
        const uint32_t esa = 0xBF9002E0u + (ld32(c, coreRegs) << 1);
        st16(c, esa, ld32(c, mod(c, g_effectStart) + 4 * core) >> 17);
        st16(c, esa + 2, ld32(c, mod(c, g_effectStart) + 4 * core) >> 1);
        st32(c, readBack, ld16(c, esa + 2));
        result = 0;
        if (clear)
            result = static_cast<int32_t>(call(c, mod(c, fn_sceSdClearEffectWorkArea), core, channel, mode));
    }
    if (wasOn)
    {
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        st16(c, attrReg, ld16(c, attrReg) | 0x80);
        st32(c, readBack, ld16(c, attrReg));
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
    }
    call(c, mod(c, fn_StackDelay));
    ret(c, static_cast<uint32_t>(result));
}
