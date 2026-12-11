// rwa 0x12370 Object *SampleInit(Object *o, parent, const SampleSettings *s, a3, arg4): the SPU2 sample voice
// class's init. The play state (PlayerInit) first, then the state at p = o + 0x40: a binding of the player port
// (GUID 0x1DAEC) to o's class (s[0x14], s[0x18]) at o+0x70; slot count s[0xC], voices from the format s[0x1C]
// (channels), slot bytes, the allocator s[0x20] { alloc, free, param }, the end callback s[0x24] and its argument
// s[0x28]. From the allocator: a slot table (16 bytes per voice and per slot), 0xC0 bytes and the voice table (16
// bytes per voice); a failure returns 0 and keeps what was got. Then it asks the EE side for voices (fn_10EA0
// command 0x1E, then 0x1F with s[0x2C], sleeping until each answer): the answer sets the voice masks p[0x60] /
// p[0x64] (voices 0-23 / 24-47) and p[0x6C]; no voice or no p[0x6C] returns 0. Each voice in the masks gets an
// entry { voice, core, voice on its core, SPU2 voice index (core | n << 1) }. Then the voices are stopped and set to
// the buffer start, the first loop address is queued, the rate set (0xBB80) and the pitch, the ended voices
// cleared; each voice is panned with fn_12EA8 (mono: both sides; stereo: even voices left, odd voices right), its
// ADSR set (0x1BFF / 7) with interrupts held off, and the pass starts (PlayerFinished). Returns o, or 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PlayerInit = 0x97FC, PlayerFinished = 0x98BC, PortFind = 0x7264, PortConnect = 0x6940;
static constexpr uint32_t EeRequest = 0x10EA0, SampleVoicesKeyOff = 0x11D14, SampleStartAddrsSet = 0x11C00;
static constexpr uint32_t SampleQueueNext = 0x11A10, SampleSetRate = 0x12E64, SamplePitchRestore = 0x11D54;
static constexpr uint32_t VoicesEndedClear = 0x118D0, SampleVoiceParam = 0x12EA8;
static constexpr uint32_t s_playerPortGuid = 0x1DAEC, g_sampleScratch = 0x27614;

IOP_DECOMP(rwa, 0x12370, SampleInit)
{
    const uint32_t o = arg(c, 0), parent = arg(c, 1), s = arg(c, 2), a3 = arg(c, 3), arg4 = arg(c, 4);
    const uint32_t f = frame(c, 0x48);
    const uint32_t p = o + 0x40;
    if (call(c, mod(c, PlayerInit), o, parent, s, a3, arg4) == 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t port = call(c, mod(c, PortFind), mod(c, s_playerPortGuid));
    st32(c, o + 0x70, call(c, mod(c, PortConnect), port, ld32(c, o + 0), ld32(c, s + 0x14), ld32(c, s + 0x18)));
    st32(c, p + 0x88, ld32(c, s + 0xC));
    st32(c, p + 0x8C, ld8(c, ld32(c, ld32(c, s + 0x1C) + 0x14) + 0xD));
    st32(c, p + 0x90, ld32(c, ld32(c, s + 0x1C) + 0x20));
    st32(c, p + 0x34, ld32(c, s + 0x20));
    st32(c, p + 0x11C, ld32(c, s + 0x24));
    st32(c, p + 0x120, ld32(c, s + 0x28));
    st32(c, p + 0x94, divu(ld32(c, p + 0x90), ld32(c, p + 0x8C)));

    // the tables, from the allocator { alloc(size, param), free, param }
    const uint32_t voiceBytes = ld32(c, p + 0x8C) << 4;
    uint32_t alloc = ld32(c, p + 0x34);
    c.v0 = ld32(c, alloc + 0);
    st32(c, p + 0x3C, call(c, c.v0, voiceBytes + (ld32(c, p + 0x88) << 4), ld32(c, alloc + 8)));
    st32(c, p + 0xAC, ld32(c, p + 0x3C) + voiceBytes);
    if (ld32(c, p + 0x3C) == 0)
    {
        ret(c, 0);
        return;
    }
    alloc = ld32(c, p + 0x34);
    c.v0 = ld32(c, alloc + 0);
    st32(c, p + 0x40, call(c, c.v0, 0xC0, ld32(c, alloc + 8)));
    if (ld32(c, p + 0x40) == 0)
    {
        ret(c, 0);
        return;
    }
    alloc = ld32(c, p + 0x34);
    c.v0 = ld32(c, alloc + 0);
    st32(c, p + 0x44, call(c, c.v0, ld32(c, p + 0x8C) << 4, ld32(c, alloc + 8)));
    if (ld32(c, p + 0x44) == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, p + 0x54, ld32(c, p + 0x88) * ld32(c, p + 0x90));
    st32(c, p + 0x58, ld32(c, p + 0x8C));
    st32(c, p + 0x5C, ld32(c, s + 0x2C));
    st32(c, p + 0x4C, p + 0x48);
    st32(c, p + 0x50, call(c, mod(c, stub::GetThreadId)));
    st32(c, p + 0x60, 0);
    st32(c, p + 0x64, 0);

    // which voices: ask the EE side and sleep until it answers
    call(c, mod(c, EeRequest), 0, 0, 0, 0x1E, 0, 0, ld32(c, p + 0x4C), 0);
    call(c, mod(c, stub::SleepThread));
    call(c, mod(c, EeRequest), ld32(c, p + 0x48), ld32(c, p + 0x4C), 0x40, 0x1F, 0, 0, 0, 0);
    call(c, mod(c, stub::SleepThread));
    if ((ld32(c, p + 0x60) == 0 && ld32(c, p + 0x64) == 0) || ld32(c, p + 0x6C) == 0)
    {
        ret(c, 0);
        return;
    }
    for (uint32_t voice = 0, n = 0; voice < 0x30; voice++)
    {
        const bool mine = voice < 0x18 ? (ld32(c, p + 0x60) & (1u << voice)) != 0
                                       : (ld32(c, p + 0x64) & (1u << ((voice - 0x18) & 31))) != 0;
        if (mine)
            st32(c, ld32(c, p + 0x44) + (n++ << 4), voice);
    }
    for (uint32_t i = 0; i < ld32(c, p + 0x8C); i++)
    {
        const uint32_t e = i << 4;
        st32(c, ld32(c, p + 0x44) + e + 4, ld32(c, ld32(c, p + 0x44) + e) >= 0x18 ? 1 : 0);
        st32(c, ld32(c, p + 0x44) + e + 8, ld32(c, ld32(c, p + 0x44) + e) % 0x18);
        const uint32_t v = ld32(c, p + 0x44) + e;
        st32(c, v + 0xC, ld32(c, v + 4) | ld32(c, v + 8) << 1);
    }
    call(c, mod(c, stub::memset), mod(c, g_sampleScratch), 0, 0xC0);
    call(c, mod(c, stub::memset), ld32(c, p + 0x3C), 0, ld32(c, p + 0x8C) << 4);
    call(c, mod(c, SampleVoicesKeyOff), o);
    st32(c, p + 0xF8, 0);
    st32(c, p + 0xFC, 0);
    st32(c, p + 0x114, ld32(c, p + 0x88));
    call(c, mod(c, SampleStartAddrsSet), o);
    call(c, mod(c, SampleQueueNext), o);
    call(c, mod(c, SampleSetRate), o, 0xBB80);
    call(c, mod(c, SamplePitchRestore), o);
    call(c, mod(c, VoicesEndedClear));

    // pan each voice: param { voice +0x3C, kind +0x40, value +0x44 }; kinds 0/1 the left/right volume, 2/3 zero
    const uint32_t param = f + 0x3C;
    auto set = [&](uint32_t kind, uint32_t value) {
        st32(c, param + 4, kind);
        st32(c, param + 8, value);
        call(c, mod(c, SampleVoiceParam), o, param);
    };
    for (uint32_t i = 0; i < ld32(c, p + 0x8C); i++)
    {
        st32(c, param, i);
        if (ld32(c, p + 0x8C) < 2)
        {
            set(0, 0x1000000);
            set(1, 0x1000000);
        }
        else if ((i & 1) == 0)
        {
            set(0, 0x1000000);
            set(1, 0);
        }
        else
        {
            set(0, 0);
            set(1, 0x1000000);
        }
        set(2, 0);
        set(3, 0);
    }

    call(c, mod(c, stub::CpuSuspendIntr), f + 0x38);
    for (uint32_t i = 0; i < ld32(c, p + 0x8C); i++)
    {
        call(c, mod(c, stub::sceSdSetParam), (ld32(c, ld32(c, p + 0x44) + (i << 4) + 0xC) | 0x300) & 0xFFFF, 0x1BFF);
        call(c, mod(c, stub::sceSdSetParam), (ld32(c, ld32(c, p + 0x44) + (i << 4) + 0xC) | 0x400) & 0xFFFF, 7);
    }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + 0x38));
    st32(c, p + 0x98, 0);
    st32(c, p + 0x100, 0);
    st32(c, p + 0x118, 0);
    st32(c, p + 0x104, 0);
    st32(c, p + 0x108, 0);
    st32(c, p + 0x10C, 0);
    st32(c, p + 0x110, 1);
    st32(c, p + 0xA8, 2);
    st32(c, p + 0xA4, 0);
    st32(c, p + 0xA0, 3);
    st32(c, p + 0x9C, 0);
    call(c, mod(c, PlayerFinished), o);
    ret(c, o);
}
