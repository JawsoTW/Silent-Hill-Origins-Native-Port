// rwa 0xBCF8 VoiceStart(Voice *v): for a slot whose sample starts at 0x5010 or later: sets the start address past
// the slot's size (size * 16 / 28), the ADSR (attack 0x1B, or 0 for size 0, sustain 0xFF; release 7), adds the
// voice to the device's key-on mask and, for a non-looping slot, parks the loop address at 0x5000.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xBCF8, VoiceStart)
{
    const uint32_t v = arg(c, 0);
    frame(c, 0x20);
    const uint32_t slot = ld32(c, v + voice::slot);
    const uint32_t start = ld32(c, slot + voice::sStart);
    if (start < 0x5010)
        return;
    const uint32_t skip = divu(ld32(c, slot + voice::sSize) << 4, 0x1C);
    call(c, mod(c, stub::sceSdSetAddr), (ld32(c, v + voice::sdVoice) | 0x2040) & 0xFFFF, start + skip);
    const uint32_t attack = ld32(c, slot + voice::sSize) != 0 ? 0x1B : 0;
    call(c, mod(c, stub::sceSdSetParam), (ld32(c, v + voice::sdVoice) | 0x300) & 0xFFFF,
         ((attack & 0x7F) << 8 | 0xFF) & 0xFFFF);
    call(c, mod(c, stub::sceSdSetParam), (ld32(c, v + voice::sdVoice) | 0x400) & 0xFFFF, 7);
    const int32_t sdv = static_cast<int32_t>(ld32(c, v + voice::sdVoice));
    const uint32_t mask = ld32(c, v + voice::device) + spu::keyOn + (sdv & 1) * 4;
    st32(c, mask, ld32(c, mask) | 1u << (sdv >> 1));
    if ((ld32(c, slot + voice::sFlags) & 1) == 0)
        st32(c, slot + voice::sLoop, 0x5000);
}
