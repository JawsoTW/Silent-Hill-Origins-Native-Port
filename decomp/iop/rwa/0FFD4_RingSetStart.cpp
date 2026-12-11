// rwa 0xFFD4 int RingSetStart(short i, uint16_t mode, uint32_t buffer, uint32_t size): starts copy job i in ring mode
// over an IOP buffer. mode & 0xF picks the layout: 0 plays through two rings of 0x200-byte blocks (SPU2 slots 3/4,
// or 5/6 for job 1, odd blocks 0x200 further on), 1 one ring on slot s_ringSlots[(mode >> 8) & 0xF] with blocks of
// (mode >> 12) KB, 2 cancels the job instead (returning CopyJobCancel's result), 3 sets up no rings. Bit 4 loops the
// buffer. The job must be idle (-210 otherwise). Each ring gets 2 blocks, the set's position is primed with two
// RingSetAdvance steps, and the last ring's event calls RingSetAdvance(…, i) before all rings start. Returns 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t BufferRingInit = 0xE028, BufferRingStart = 0xE304, CopyJobCancel = 0xFBA8;
static constexpr uint32_t RingSetAdvance = 0xFE74;
static constexpr uint32_t g_copyJobs = 0x21E00, g_copyFlag = 0x21DFC, g_ringSets = 0x21ADC, s_ringSlots = 0x1E744;

IOP_DECOMP(rwa, 0xFFD4, RingSetStart)
{
    const uint32_t i0 = arg(c, 0), buffer = arg(c, 2), size = arg(c, 3);
    const int32_t i = static_cast<int16_t>(i0);
    const uint32_t mode = arg(c, 1) & 0xFFFF;
    const uint32_t f = frame(c, 0x58);
    st32(c, c.sp + 8, buffer); // the original keeps a2/a3 in its caller's argument slots
    st32(c, c.sp + 0xC, size);
    const uint32_t set = mod(c, g_ringSets) + i * 0x190;
    uint32_t slot = 0, kb = 0, blockBytes = 0, rings = 0;
    st32(c, f + 0x48, 0); // odd blocks' extra offset
    switch (mode & 0xF)
    {
    case 3:
        break;
    case 1:
        rings = 1;
        slot = ld32(c, mod(c, s_ringSlots) + ((mode & 0xF00) >> 8) * 4);
        kb = mode >> 12;
        blockBytes = kb << 10;
        break;
    case 0:
        rings = 2;
        slot = i != 0 ? 5 : 3;
        blockBytes = 0x200;
        kb = 1;
        st32(c, f + 0x48, blockBytes);
        break;
    case 2:
        call(c, mod(c, CopyJobCancel), i0);
        return;
    default:
        break;
    }
    st32(c, f + 0x44, 0);
    call(c, mod(c, stub::CpuSuspendIntr), f + 0x50);
    const uint32_t bit = 1u << i;
    call(c, mod(c, stub::PollEventFlag), ld32(c, mod(c, g_copyFlag)), bit, 1, f + 0x4C);
    if (ld32(c, f + 0x4C) & bit)
    {
        call(c, mod(c, stub::ClearEventFlag), ld32(c, mod(c, g_copyFlag)), ~bit);
        st32(c, mod(c, g_copyJobs) + i * 0x58 + 8, 3);
        st32(c, f + 0x44, 1);
    }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x50));
    if (ld32(c, f + 0x44) == 0)
        return ret(c, static_cast<uint32_t>(-210));
    st32(c, set + 0x188, (mode & 0x10) ? 1 : 0);
    st32(c, set + 0x18C, rings);
    st32(c, set + 0x17C, ld32(c, c.sp + 8));
    st32(c, set + 0x178, ld32(c, c.sp + 8));
    st32(c, set + 0x180, ld32(c, c.sp + 0xC));
    st32(c, set + 0x184, kb << 10);
    for (uint32_t r = 0; r < ld32(c, set + 0x18C); ++r)
        call(c, mod(c, BufferRingInit), set + r * 0x4C, slot + r, blockBytes, ld32(c, f + 0x48), 2,
             set + r * 0x70 + 0x98);
    st32(c, set + 0x178, ld32(c, set + 0x178) - ld32(c, set + 0x184));
    const uint32_t ii = static_cast<uint32_t>(i);
    for (int k = 0; k < 2; ++k)
        call(c, mod(c, RingSetAdvance), set + 0x14, 0, ii);
    const uint32_t last = set + (ld32(c, set + 0x18C) - 1) * 0x4C;
    st32(c, last + 8 + event::kind, event::kCall);
    st32(c, last + 8 + event::fn, mod(c, RingSetAdvance));
    st32(c, last + 8 + event::arg, ii);
    call(c, mod(c, stub::CpuSuspendIntr), f + 0x54);
    for (uint32_t r = 0; r < ld32(c, set + 0x18C); ++r)
        call(c, mod(c, BufferRingStart), set + r * 0x4C);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x54));
    ret(c, 0);
}
