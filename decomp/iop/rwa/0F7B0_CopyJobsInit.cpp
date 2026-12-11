// rwa 0xF7B0 int CopyJobsInit(): creates g_copyFlag (attr 2, bits 3: both jobs idle) and sets up the two copy jobs
// (g_copyJobs, 0x58 bytes each: callback 0, arg 4, done 8, +0xC 3, then a stream source at +0x10 whose done event
// calls CopyJobDone with the job's index). Both start done. Returns 1, or 0 when the flag could not be made.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t CopyJobDone = 0xF71C, g_copyJobs = 0x21E00, g_copyFlag = 0x21DFC;

IOP_DECOMP(rwa, 0xF7B0, CopyJobsInit)
{
    const uint32_t e = frame(c, 0x28) + 0x1C; // iop_event_t
    st32(c, e, 2);
    st32(c, e + 8, 3);
    st32(c, e + 4, 0x5D000D3A);
    const uint32_t flag = call(c, mod(c, stub::CreateEventFlag), e);
    st32(c, mod(c, g_copyFlag), flag);
    if (static_cast<int32_t>(flag) <= 0)
        return ret(c, 0);
    for (uint32_t i = 0; i < 2; ++i)
    {
        const uint32_t job = mod(c, g_copyJobs) + i * 0x58, src = job + 0x10;
        st32(c, job + 0xC, 3);
        st32(c, job + 8, 1);
        for (uint32_t k = 0; k < 2; ++k)
            st32(c, src + stream::sRequests + k * 4, 0);
        st32(c, src + stream::sState, 4);
        st32(c, src + stream::sStarted + event::kind, event::kNone);
        st32(c, src + stream::sDone + event::kind, event::kCall);
        st32(c, src + stream::sDone + event::fn, mod(c, CopyJobDone));
        st32(c, src + stream::sDone + event::arg, i);
    }
    ret(c, 1);
}
