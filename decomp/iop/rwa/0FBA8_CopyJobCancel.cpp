// rwa 0xFBA8 uint32_t CopyJobCancel(short i): stops copy job i. An idle job returns 0 at once. A job in ring mode
// (+8 is 3) stops each of its buffer rings (g_ringSets + i * 0x190: rings 0x4C apart, count at +0x18C); of the
// first two blocks after each ring (+0x98 + ring * 0x70, 0x38 apart) one still moving (state 4) gets
// CopyJobDoneQuiet as its done callback and one waiting (state 3) is taken off its queue. The result is the
// ring set's level (+0x178 minus +0x17C), with bit 24 set when it is at least half of +0x180. When a block was
// still moving it waits for the job to go idle, else marks it idle itself. A stream-mode job is taken off its stream
// list (StreamRemove): idle at once when that worked, else after waiting; then 0 is returned.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t StreamRemove = 0xDD54, BufferRingStop = 0xE3D8, CopyJobDoneQuiet = 0xFB68;
static constexpr uint32_t g_copyJobs = 0x21E00, g_copyFlag = 0x21DFC, g_ringSets = 0x21ADC;

IOP_DECOMP(rwa, 0xFBA8, CopyJobCancel)
{
    const int32_t i = static_cast<int16_t>(arg(c, 0));
    const uint32_t f = frame(c, 0x40);
    const uint32_t bit = 1u << i;
    const uint32_t flag = mod(c, g_copyFlag);
    call(c, mod(c, stub::PollEventFlag), ld32(c, flag), bit, 1, f + 0x3C);
    if (ld32(c, f + 0x3C) & bit)
        return ret(c, 0);
    const uint32_t job = mod(c, g_copyJobs) + i * 0x58;
    if (ld32(c, job + 8) != 3)
    {
        if (call(c, mod(c, StreamRemove), job + 0x10) != 0)
        {
            st32(c, job + 8, 1);
            call(c, mod(c, stub::SetEventFlag), ld32(c, flag), bit);
        }
        else
            call(c, mod(c, stub::WaitEventFlag), ld32(c, flag), bit, 1, f + 0x34);
        return ret(c, 0);
    }
    const uint32_t set = mod(c, g_ringSets) + i * 0x190;
    bool moving = false;
    for (uint32_t r = 0; r < ld32(c, set + 0x18C); ++r)
    {
        call(c, mod(c, BufferRingStop), set + r * 0x4C);
        for (uint32_t k = 0; k < 2; ++k)
        {
            const uint32_t b = set + r * 0x70 + k * 0x38 + 0x98;
            if (ld32(c, b) == 4)
            {
                st32(c, b + 0x30, mod(c, CopyJobDoneQuiet));
                moving = true;
            }
            else if (ld32(c, b) == 3)
            {
                st32(c, ld32(c, b + 8), ld32(c, b + 4));     // prev->next = next
                st32(c, ld32(c, b + 4) + 4, ld32(c, b + 8)); // next->prev = prev
            }
        }
    }
    uint32_t level = 0;
    if (ld32(c, job + 8) == 3)
    {
        const uint32_t fill = ld32(c, set + 0x178) - ld32(c, set + 0x17C);
        level = (fill < (ld32(c, set + 0x180) >> 1) ? 0 : 0x1000000) | fill;
    }
    if (moving)
        call(c, mod(c, stub::WaitEventFlag), ld32(c, flag), bit, 1, f + 0x38);
    else
    {
        st32(c, job + 8, 1);
        call(c, mod(c, stub::SetEventFlag), ld32(c, flag), bit);
    }
    ret(c, level);
}
