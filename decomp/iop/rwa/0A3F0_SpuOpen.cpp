// rwa 0xA3F0 int SpuOpen(SpuDevice *d, const uint32_t *config): sets up the SPU2 device: clears the device state,
// sets master volumes, uploads silence and the default block to SPU2 RAM, gives all 48 voices pitch 0, start/loop
// address 0x5000 and ADSR 0xF/5, starts the voice thread (VoiceThread on g_voiceSema), registers the tick
// (0xF33C), sets the effect areas and sets effect mode 1, output mode 1 and master volume 0xFFFF. Returns 1, or 0 when 0x1A8B0
// fails.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t SpuSetMasterVolume = 0xAE70, SpuBufferInit = 0x1A8B0, SpuRamAddress = 0xDF04, TickAdd = 0xF33C,
                          SpuSetEffect = 0xB1F4, SpuSetOutputMode = 0xB4F4, VoiceThread = 0xA348;
static constexpr uint32_t s_silence = 0x1FFC0, s_defaultBlock = 0x1E240, s_voiceSemaParams = 0x1FF54,
                          s_tick = 0x1FF8C;

IOP_DECOMP(rwa, 0xA3F0, SpuOpen)
{
    const uint32_t d = arg(c, 0), config = arg(c, 1);
    const uint32_t f = frame(c, 0x40);
    st32(c, d + 0x680, 0);
    st32(c, d + 0x684, 0);
    st32(c, d + 0x688, 0x100000);
    st32(c, d + 0x68C, ld32(c, config));
    st32(c, d + 0x690, ld32(c, config + 4));
    st32(c, d + 0x694, 0);
    for (uint32_t o = 0x698; o < 0x6D0; o += 8) // 0x698-0x6CC, each pair high word first
    {
        st32(c, d + o + 4, 0);
        st32(c, d + o, 0);
    }
    call(c, mod(c, stub::sceSdSetParam), 0x980, 0x3FFF); // core 0/1 master volume
    call(c, mod(c, stub::sceSdSetParam), 0xA80, 0x3FFF);
    call(c, mod(c, SpuSetMasterVolume), d, 0);
    if (call(c, mod(c, SpuBufferInit), d + 0xB64, 1, 1) == 0)
    {
        ret(c, 0);
        return;
    }
    call(c, mod(c, stub::memset), mod(c, s_silence), 0, 0x800);
    call(c, mod(c, stub::sceSdVoiceTrans), 0, 8, mod(c, s_silence), call(c, mod(c, SpuRamAddress), 3), 0x800);
    call(c, mod(c, stub::sceSdVoiceTrans), 1, 8, mod(c, s_silence), call(c, mod(c, SpuRamAddress), 5), 0x800);
    call(c, mod(c, stub::sceSdVoiceTrans), 0, 8, mod(c, s_defaultBlock), 0x5010, 0x40);
    call(c, mod(c, stub::sceSdSetParam), 0xF80, 0x7FFF);
    call(c, mod(c, stub::sceSdSetParam), 0x1080, 0x7FFF);
    call(c, mod(c, stub::sceSdSetParam), 0xF81, 0x7FFF);
    call(c, mod(c, stub::sceSdSetParam), 0x1081, 0x7FFF);
    for (uint32_t i = 0; i < kVoiceCount; ++i)
    {
        const uint32_t v = (i >= 24 ? 1 : 0) | (i % 24) << 1; // core | voice << 1
        call(c, mod(c, stub::sceSdSetParam), (v | 0x200) & 0xFFFF, 0);    // pitch
        call(c, mod(c, stub::sceSdSetAddr), (v | 0x2040) & 0xFFFF, 0x5000); // start address
        call(c, mod(c, stub::sceSdSetAddr), (v | 0x2140) & 0xFFFF, 0x5000); // loop address
        call(c, mod(c, stub::sceSdSetParam), (v | 0x300) & 0xFFFF, 0xF);  // ADSR1
        call(c, mod(c, stub::sceSdSetParam), (v | 0x400) & 0xFFFF, 5);    // ADSR2
    }
    st32(c, mod(c, s_voiceSemaParams) + 8, 0);  // initial
    st32(c, mod(c, s_voiceSemaParams) + 12, 1); // max
    st32(c, mod(c, g_voiceSema), call(c, mod(c, stub::CreateSema), mod(c, s_voiceSemaParams)));
    const uint32_t thread = f + 0x2C;
    st32(c, thread + 0, 0x2000000);           // attr
    st32(c, thread + 8, mod(c, VoiceThread)); // entry
    st32(c, thread + 0x10, 0xA);              // priority
    st32(c, thread + 0xC, 0x800);             // stack size
    st32(c, thread + 4, 0);                   // option
    call(c, mod(c, stub::StartThread), call(c, mod(c, stub::CreateThread), thread), 0);
    st32(c, mod(c, s_tick) + 8, 0xAA);
    st32(c, mod(c, s_tick) + 0xC, 3);
    st32(c, mod(c, s_tick) + 0x14, ld32(c, mod(c, g_voiceSema)));
    call(c, mod(c, TickAdd), 0, mod(c, s_tick));
    call(c, mod(c, stub::sceSdSetAddr), 0x1C00, 0x1C0000); // effect areas: start/end per core
    call(c, mod(c, stub::sceSdSetAddr), 0x1D00, 0x1DFFFF);
    call(c, mod(c, stub::sceSdSetAddr), 0x1C01, 0x1E0000);
    call(c, mod(c, stub::sceSdSetAddr), 0x1D01, 0x1FFFFF);
    call(c, mod(c, stub::sceSdSetParam), 0xB80, 0); // effect volumes
    call(c, mod(c, stub::sceSdSetParam), 0xC80, 0);
    call(c, mod(c, stub::sceSdSetParam), 0xB81, 0);
    call(c, mod(c, stub::sceSdSetParam), 0xC81, 0);
    call(c, mod(c, SpuSetEffect), d, 1);
    call(c, mod(c, SpuSetOutputMode), d, 1);
    call(c, mod(c, SpuSetMasterVolume), d, 0xFFFF);
    ret(c, 1);
}
