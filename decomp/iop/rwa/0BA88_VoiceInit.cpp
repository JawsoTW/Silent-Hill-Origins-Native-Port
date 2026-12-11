// rwa 0xBA88 int VoiceInit(Voice *v, const uint32_t desc[2]): v becomes SPU voice desc[0] of device desc[1]: the
// device's voice slot (stopped, state 3, start and loop 0x5000, pitch 0x5622) is linked at v+0x24, v gets its
// index, the libsd voice number (core | voice << 1), pitch 0x5622 and full volume; then the start address is set
// and 0xBDF4 / 0xBEB4 run on it. Returns 1.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t VoiceSetup = 0xBDF4, VoiceKeyOn = 0xBEB4;

IOP_DECOMP(rwa, 0xBA88, VoiceInit)
{
    const uint32_t v = arg(c, 0), desc = arg(c, 1);
    frame(c, 0x18);
    const uint32_t slot = ld32(c, desc + 4) + ld32(c, desc) * spu::voiceSize;
    st32(c, v + 0x24, slot);
    st32(c, slot + 4, 0x5000);
    st32(c, slot + spu::vLoop, 0x5000);
    st32(c, slot + spu::vState, 3);
    st32(c, slot + 0xC, 0x5622);
    st32(c, slot + spu::vFlags, 0);
    st32(c, v + 0, ld32(c, desc));
    st32(c, v + 8, 0x5622);
    const int32_t index = static_cast<int32_t>(ld32(c, v));
    st32(c, v + 4, (index >= 24 ? 1u : 0u) | static_cast<uint32_t>(index % 24) << 1);
    st32(c, v + 0x28, ld32(c, desc + 4));
    st32(c, v + 0x20, 0);
    st32(c, v + 0x10, 0x7FFF);
    st32(c, v + 0x14, 0x7FFF);
    call(c, mod(c, stub::sceSdSetAddr), (ld32(c, v + 4) | 0x2040) & 0xFFFF, ld32(c, slot + 4));
    call(c, mod(c, VoiceSetup), v);
    call(c, mod(c, VoiceKeyOn), v);
    ret(c, 1);
}
