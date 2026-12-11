// libsd 0x3BD0 sceSdNote2Pitch(centerNote, centerFine, note, fine): the SPU2 pitch (0x1000 = the sample's own rate)
// that plays note (+ fine / 128 semitones) for a sample recorded at centerNote (+ centerFine / 128). A semitone
// from g_noteTable times a fine step from g_fineTable, shifted down by the octave (rounding), never shifted up.
// Negative fine parts move the semitone by the fine quotient (this is how Sony's code does it).
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x3BD0, sceSdNote2Pitch)
{
    const uint32_t centerNote = arg(c, 0), centerFine = arg(c, 1) & 0xFFFF, note = arg(c, 2);
    int32_t fine = static_cast<int16_t>(arg(c, 3)) + static_cast<int32_t>(centerFine);
    const int32_t fineQ = fine / 128;
    const int32_t semis = static_cast<int16_t>(note + fineQ - centerNote);
    fine -= fineQ * 128;
    const int32_t q = semis / 12;
    int32_t rem = semis - q * 12;
    int32_t octave = q - 2, index = rem;
    if (static_cast<int16_t>(rem) < 0 || (static_cast<int16_t>(rem) == 0 && fine < 0))
    {
        index = rem + 12;
        octave = q - 3;
    }
    if (fine < 0)
    {
        index = index - 1 + fineQ;
        fine += (fineQ + 1) * 128;
    }
    const uint32_t a = ld16(c, mod(c, g_noteTable) + static_cast<uint32_t>(static_cast<int16_t>(index) * 2));
    const uint32_t b = ld16(c, mod(c, g_fineTable) + static_cast<uint32_t>(fine * 2));
    uint32_t pitch = static_cast<uint32_t>(static_cast<int32_t>(a * b) >> 16);
    const int32_t oct = static_cast<int16_t>(octave);
    if (oct < 0)
    {
        const uint32_t shift = static_cast<uint32_t>(-oct);
        pitch = (pitch + (1u << ((shift - 1) & 31))) >> (shift & 31);
    }
    ret(c, pitch & 0xFFFF);
}
