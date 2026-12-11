// rwa 0x11920 SampleLoopPosition(Obj *o): adds to the object's played-sample count (s+0xA4, s = o + 0x40) how far
// its voice got: the voice's next address (sceSdGetAddr SD_VA_NAX) as an offset into its slot (slots of s+0x90 bytes
// from s+0x68), in samples (28 per 16-byte ADPCM block), and takes that slot's 16-byte header into s+0x9C. When the
// address is below the slots, a whole block (s+0x94) is counted and the header of slot s+0x114 is taken.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x11920, SampleLoopPosition)
{
    const uint32_t s = arg(c, 0) + 0x40;
    const uint32_t state = frame(c, 0x28) + 0x24;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    const uint32_t addr =
        call(c, mod(c, stub::sceSdGetAddr), (ld32(c, ld32(c, s + 0x44) + 0xC) | 0x2240) & 0xFFFF); // SD_VA_NAX
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    uint32_t samples, slot;
    const uint32_t base = ld32(c, s + 0x68);
    if (addr >= base)
    {
        const uint32_t size = ld32(c, s + 0x90);
        slot = divu(addr - base, size);
        samples = ((addr - (base + slot * size)) >> 4) * 28;
    }
    else
    {
        slot = ld32(c, s + 0x114);
        samples = (ld32(c, s + 0x94) >> 4) * 28;
    }
    call(c, mod(c, stub::memcpy), s + 0x9C, ld32(c, s + 0xAC) + (slot << 4), 0x10);
    st32(c, s + 0xA4, ld32(c, s + 0xA4) + samples);
}
