// rwa 0xE028 BufferRingInit(Ring *ring, uint32_t slot, uint32_t bytes, uint32_t oddOffset, uint32_t n, Block *blocks):
// sets up a ring of n transfer blocks (0x38 bytes each) between one shared IOP buffer and SPU2 buffer slot `slot`.
// Slots below 7 play (IOP -> SPU2, buffer g_playBuffer, kept as big as the largest ring and cleared when it grows);
// slots 7 and up record (SPU2 -> IOP, buffer g_recordBuffer, not cleared). Odd blocks use the SPU2 address plus
// oddOffset. The ring's filler (+0x14) hands its blocks out with RingFillerNext. v0 is whatever the last call left.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MemAlloc = 0x5AFC, MemFree = 0x5B74, AtomicStore = 0x1A820;
static constexpr uint32_t RingFillerNext = 0xDF50, Nop_DF48 = 0xDF48;
static constexpr uint32_t PlayStarted = 0xE7A0, PlayDone = 0xE7D0, RecordStarted = 0xE89C, RecordDone = 0xE8CC;
static constexpr uint32_t g_playBytes = 0x1E6E0, g_recordBytes = 0x1E6E4;
static constexpr uint32_t g_playBuffer = 0x1E6E8, g_recordBuffer = 0x1E6EC;

IOP_DECOMP(rwa, 0xE028, BufferRingInit)
{
    const uint32_t ring = arg(c, 0), slot = arg(c, 1), bytes = arg(c, 2), oddOffset = arg(c, 3);
    const uint32_t n = arg(c, 4), blocks = arg(c, 5);
    frame(c, 0x28);
    st32(c, ring + 0x1C, mod(c, RingFillerNext));
    st32(c, ring + 0x20, ring);
    st32(c, ring + 8, 2);
    st32(c, ring + 0xC, mod(c, Nop_DF48));
    st32(c, ring + 4, 3);
    st8(c, ring, slot < 7 ? 1 : 0);
    st16(c, ring + 0x2A, 0);
    st16(c, ring + 0x2C, 0);
    st16(c, ring + 0x34, 0);
    call(c, mod(c, AtomicStore), ring + 0x30, 0);
    st32(c, ring + 0x38, 0);
    st32(c, ring + 0x40, 0);
    st32(c, ring + 0x3C, 0);
    const bool play = ld8(c, ring) == 1;
    const uint32_t buffer = mod(c, play ? g_playBuffer : g_recordBuffer);
    const uint32_t size = mod(c, play ? g_playBytes : g_recordBytes);
    if (ld32(c, buffer) == 0 || ld32(c, size) < bytes)
    {
        if (ld32(c, buffer) != 0)
            call(c, mod(c, MemFree), ld32(c, buffer));
        st32(c, buffer, call(c, mod(c, MemAlloc), bytes, 0x3080E));
        if (play)
            call(c, mod(c, stub::memset), ld32(c, buffer), 0, bytes);
        st32(c, size, bytes);
    }
    st16(c, ring + 0x28, n);
    st32(c, ring + 0x24, blocks);
    const uint32_t spu = slot >= 7 ? ((slot - 7) << 10) + 0x800 : slot >= 3 ? ((slot - 3) << 10) + 0x4000 : 0x4000;
    for (uint32_t i = 0; i < n; ++i)
    {
        const uint32_t b = ld32(c, ring + 0x24) + i * 0x38;
        st32(c, b, 2);
        const uint32_t odd = i & 1;
        const uint32_t offset = odd ? oddOffset : 0;
        if (ld8(c, ring) == 1)
        {
            st32(c, b + 0x24, mod(c, PlayStarted));
            st32(c, b + 0x30, mod(c, PlayDone));
            st32(c, b + dmaq::bIop, ld32(c, mod(c, g_playBuffer)));
            st32(c, b + dmaq::bSpu, spu + offset);
            st32(c, b + dmaq::bKind, 1);
        }
        else
        {
            st32(c, b + 0x24, mod(c, RecordStarted));
            st32(c, b + 0x30, mod(c, RecordDone));
            st32(c, b + dmaq::bIop, spu + offset);
            st32(c, b + dmaq::bSpu, ld32(c, mod(c, g_recordBuffer)));
            st32(c, b + dmaq::bKind, 2);
        }
        st32(c, b + dmaq::bStarted + event::kind, event::kCall);
        st32(c, b + dmaq::bDone + event::kind, event::kCall);
        st32(c, b + dmaq::bStarted + event::arg, ring);
        st32(c, b + dmaq::bDone + event::arg, ring);
        st32(c, b + dmaq::bBytes, bytes);
        st32(c, b + 0x1C, odd);
    }
}
