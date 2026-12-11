// rwa 0x16738 int EeSettingsExchange(const Guid **cls, Object *o, Settings *s): when o[0x90] is set and the
// class is one of the two with an EE side (GUID 0x1DA44 or 0x1DA94), sends the EE a settings record for a new
// object (command 0x3E, 0x80 bytes, block 0x2791C: kind 5, the class GUID, o's +0x90 and +0x98 words and the first
// settings word at s + 0x2C) and sleeps until it answers, then copies the answered word back. Returns 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t GuidCompare = 0x7F9C, EeRequest = 0x10EA0;
static constexpr uint32_t s_guid1DA44 = 0x1DA44, s_guid1DA94 = 0x1DA94;
static constexpr uint32_t g_2789C = 0x2789C, g_block = 0x2791C;

IOP_DECOMP(rwa, 0x16738, EeSettingsExchange)
{
    const uint32_t cls = arg(c, 0), o = arg(c, 1), s = arg(c, 2);
    frame(c, 0x38);
    const uint32_t q = o + 0x30;
    if (ld32(c, o + 0x90) != 0)
    {
        uint32_t word = 0; // for the two classes that have it: the settings word at s + 0x2C
        if (call(c, mod(c, GuidCompare), ld32(c, cls), mod(c, s_guid1DA44)) == 0 ||
            call(c, mod(c, GuidCompare), ld32(c, cls), mod(c, s_guid1DA94)) == 0)
            word = s + 0x2C;
        if (word != 0)
        {
            st32(c, mod(c, g_block + 0x4), 5);
            call(c, mod(c, stub::memcpy), mod(c, g_block + 0x8), ld32(c, cls), 0x10);
            st32(c, mod(c, g_block + 0x18), ld32(c, q + 0x60));
            st32(c, mod(c, g_block + 0x1C), ld32(c, q + 0x68));
            call(c, mod(c, stub::memcpy), mod(c, g_block + 0x20), word, 4);
            const uint32_t tid = call(c, mod(c, stub::GetThreadId));
            call(c, mod(c, EeRequest), ld32(c, mod(c, g_2789C)), mod(c, g_block), 0x80, 0x3E, 0, tid, 0, 0);
            call(c, mod(c, stub::SleepThread));
            call(c, mod(c, stub::memcpy), word, mod(c, g_block + 0x20), 4);
        }
    }
    ret(c, 0);
}
