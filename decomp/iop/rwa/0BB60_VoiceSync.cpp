// rwa 0xBB60 VoiceSync(Voice *v): brings the voice in line with its slot: a starting slot with no sample becomes
// off; a starting or off slot is keyed off; a changed sample rate sets the pitch; the slot's packed volume is
// unpacked into the voice. Then a starting slot is started (VoiceStart); a playing slot whose envelope reached 0
// is keyed off and becomes off, and one still sounding without a loop gets its loop address 0x5010.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t VoiceKeyOff = 0xBCC4, VoiceStart = 0xBCF8, VoiceSetPitch = 0xBDF4;

IOP_DECOMP(rwa, 0xBB60, VoiceSync)
{
    const uint32_t v = arg(c, 0);
    frame(c, 0x20);
    const uint32_t slot = ld32(c, v + voice::slot);
    const uint32_t state = slot + voice::sState;
    if (ld32(c, slot + voice::sStart) == 0 && ld32(c, state) == 2)
        st32(c, state, 1);
    if (ld32(c, state) == 2)
        call(c, mod(c, VoiceKeyOff), v);
    if (ld32(c, state) == 1)
        call(c, mod(c, VoiceKeyOff), v);
    if (ld32(c, v + voice::pitchSent) != ld32(c, slot + voice::sRate))
        call(c, mod(c, VoiceSetPitch), v);
    st32(c, v + voice::pitchSent, ld32(c, slot + voice::sRate));
    const uint32_t left = static_cast<uint32_t>(static_cast<int32_t>(ld32(c, slot + voice::sVolume)) >> 16);
    if (ld32(c, v + voice::volumeL) != left)
        st32(c, v + voice::volumeL, left);
    const uint32_t right = ld16(c, slot + voice::sVolume);
    if (ld32(c, v + voice::volumeR) != right)
        st32(c, v + voice::volumeR, right);
    if (ld32(c, state) == 2)
    {
        call(c, mod(c, VoiceStart), v);
        return;
    }
    if (ld32(c, state) != 4)
        return;
    const uint32_t envelope = call(c, mod(c, stub::sceSdGetParam), (ld32(c, v + voice::sdVoice) | 0x500) & 0xFFFF);
    if ((envelope & 0xFFFF) == 0)
    {
        call(c, mod(c, VoiceKeyOff), v);
        st32(c, state, 1);
        return;
    }
    if ((ld32(c, slot + voice::sFlags) & 1) == 0)
        call(c, mod(c, stub::sceSdSetAddr), (ld32(c, v + voice::sdVoice) | 0x2140) & 0xFFFF, 0x5010);
}
