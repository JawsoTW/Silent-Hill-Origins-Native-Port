// rwa 0x11A10 uint32_t SampleQueueNext(Obj *o): works out the SPU2 address the object's voices loop to next and
// stores it, per voice, in the pending loop address table (g_pendingLoopAddr, applied by LoopAddrsApply). s = o +
// 0x40. When the played slot (s+0xFC) is the end slot (s+0x114) the voices loop to 0x5010 (silence) with no step
// between voices; on the last slot (s+0x88 - 1) they loop to the buffer start (s+0x68); otherwise to the start plus
// (slot + 1) * slot size (s+0x90). Voice i (index at s+0x44 entry i +0xC) gets the address plus i * s+0x94.
// Marks s+0x10C and returns the address after the last voice.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t g_pendingLoopAddr = 0x27548; // 48 words

IOP_DECOMP(rwa, 0x11A10, SampleQueueNext)
{
    const uint32_t o = arg(c, 0), s = o + 0x40;
    const uint32_t f = frame(c, 0x28);
    saveRa(c, 0x1C);
    const uint32_t slot = ld32(c, o + 0x13C);
    uint32_t step = ld32(c, o + 0xD4), addr;
    if (slot == ld32(c, o + 0x154))
        addr = 0x5010, step = 0;
    else if (slot == ld32(c, s + 0x88) - 1)
        addr = ld32(c, s + 0x68);
    else
        addr = ld32(c, s + 0x68) + (slot + 1) * ld32(c, s + 0x90);
    call(c, mod(c, stub::CpuSuspendIntr), f + 0x24);
    for (uint32_t i = 0; i < ld32(c, s + 0x8C); i++)
    {
        st32(c, mod(c, g_pendingLoopAddr) + (ld32(c, ld32(c, s + 0x44) + (i << 4) + 0xC) << 2), addr);
        addr += step;
    }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x24));
    st32(c, s + 0x10C, 1);
    ret(c, addr);
}
