// rwa 0xF904 int CopyJobStart(short i, uint16_t mode, uint32_t a, uint32_t b, uint32_t bytes): starts copy job i
// (a 1-piece stream transfer of `bytes`): IOP a -> SPU2 b, or with mode bit 0 the other way (kind 2: SPU2 b -> IOP
// a). Mode bit 3 is refused (-201). The job must be idle (its bit in g_copyFlag, taken here); otherwise -210. Queued
// at the job's priority (+0xC); when StreamAdd fails the job goes back to idle and -210 is returned. Returns bytes.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t StreamAdd = 0xDBC8, g_copyJobs = 0x21E00, g_copyFlag = 0x21DFC;

IOP_DECOMP(rwa, 0xF904, CopyJobStart)
{
    const int32_t i = static_cast<int16_t>(arg(c, 0));
    const uint32_t mode = arg(c, 1) & 0xFFFF, a = arg(c, 2), b = arg(c, 3), bytes = arg(c, 4);
    const uint32_t f = frame(c, 0x38);
    const uint32_t job = mod(c, g_copyJobs) + i * 0x58, src = job + 0x10;
    if (mode & 8)
        return ret(c, static_cast<uint32_t>(-201));
    call(c, mod(c, stub::CpuSuspendIntr), f + 0x34);
    bool idle = false;
    const uint32_t bit = 1u << i;
    call(c, mod(c, stub::PollEventFlag), ld32(c, mod(c, g_copyFlag)), bit, 1, f + 0x30);
    if (ld32(c, f + 0x30) & bit)
    {
        call(c, mod(c, stub::ClearEventFlag), ld32(c, mod(c, g_copyFlag)), ~bit);
        st32(c, job + 8, 2);
        idle = true;
    }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x34));
    if (!idle)
        return ret(c, static_cast<uint32_t>(-210));
    st32(c, src + stream::sCut, 0);
    st32(c, src + stream::sState, 1);
    st32(c, src + stream::sBytes, bytes);
    if (mode & 1)
    {
        st32(c, src + 0xC, 2);
        st32(c, src + 0x10, b);
        st32(c, src + 0x14, a);
    }
    else
    {
        st32(c, src + 0xC, 1);
        st32(c, src + 0x10, a);
        st32(c, src + 0x14, b);
    }
    if (call(c, mod(c, StreamAdd), src, ld32(c, job + 0xC)) != 0)
        return ret(c, bytes);
    st32(c, job + 8, 1);
    call(c, mod(c, stub::SetEventFlag), ld32(c, mod(c, g_copyFlag)), bit);
    ret(c, static_cast<uint32_t>(-210));
}
