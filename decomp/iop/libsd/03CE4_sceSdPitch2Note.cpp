// libsd 0x3CE4 sceSdPitch2Note(centerNote, centerFine, pitch): the reverse of sceSdNote2Pitch: the note
// (high byte) and fine part (bits 1-6) that pitch (capped at 0x3FFF) plays, for a sample at centerNote/centerFine.
// The octave comes from pitch's highest set bit, the semitone and fine step from searching the two tables down.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x3CE4, sceSdPitch2Note)
{
    const uint32_t centerNote = arg(c, 0), centerFine = arg(c, 1);
    uint32_t pitch = arg(c, 2);
    if ((pitch & 0xFFFF) >= 0x4000)
        pitch = 0x3FFF;
    uint32_t top = 0, semi = 0, step = 0;
    const uint32_t p = pitch & 0xFFFF;
    for (uint32_t bit = 0; bit < 14; ++bit)
        if ((static_cast<int32_t>(p) >> bit) & 1)
            top = bit;
    const uint32_t norm = p << ((15 - top) & 31);
    for (int32_t i = 11; i >= 0; --i)
        if (!((norm & 0xFFFF) < ld16(c, mod(c, g_noteTable) + 2 * i)))
        {
            semi = i;
            break;
        }
    const uint32_t divisor = ld16(c, mod(c, g_noteTable) + 2 * (semi & 0xFFFF));
    const uint32_t dividend = (norm & 0xFFFF) << 15;
    uint32_t quotient;
    if (divisor == 0)
    {
        brk(c, 7);
        quotient = 0xFFFFFFFFu;
    }
    else
        quotient = dividend / divisor;
    quotient &= 0xFFFF;
    for (int32_t i = 127; i >= 0; --i)
        if (!(quotient < ld16(c, mod(c, g_fineTable) + 2 * i)))
        {
            step = i;
            break;
        }
    const uint32_t fine = centerFine + step + 1;
    const uint32_t noteValue = centerNote + (top - 12) * 12 + semi + ((fine & 0xFFFF) >> 7);
    ret(c, ((fine & 0x7E) + (noteValue << 8)) & 0xFFFE);
}
