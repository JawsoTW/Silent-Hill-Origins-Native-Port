// rwa 0x11E00 void SamplePitchSet(Obj *o, uint32_t rate): stores the SPU2 pitch for a sample rate ((rate << 12) /
// 48000) as each of the object's voices' pending pitch (g_pendingPitch, applied by PitchesApply), interrupts off.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_pendingPitch = 0x1E8C8;

IOP_DECOMP(rwa, 0x11E00, SamplePitchSet)
{
    const uint32_t s = arg(c, 0) + 0x40;
    const uint32_t pitch = divu(arg(c, 1) << 12, 0xBB80);
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x18);
    call(c, mod(c, stub::CpuSuspendIntr), f + 0x24);
    for (uint32_t i = 0; i < ld32(c, s + 0x8C); i++)
        st16(c, mod(c, g_pendingPitch) + (ld32(c, ld32(c, s + 0x44) + (i << 4) + 0xC) << 1), pitch);
    ret(c, call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x24)));
}
