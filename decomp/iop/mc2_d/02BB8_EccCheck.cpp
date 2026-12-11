// mc2_d 0x2BB8 EccCheck(): (data, size, eccBytes): checks (and mends) the data against the ECC stored after it: keeps
// the stored ECC, computes it again in its place, and compares the two per 128 bytes. A one-bit error is flipped
// back. 1 when all is well or mended (or there is no ECC, or the stored ECC is blank: all 0xFF), 0 when a piece
// has more than one bad bit.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x2BB8, EccCheck)
{
    const uint32_t f = frame(c, 0x38);
    saveRa(c, 0x34); // next to the stored ECC given to memcpy
    const uint32_t data = arg(c, 0), eccBytes = arg(c, 2);
    const int32_t size = static_cast<int32_t>(arg(c, 1));
    if (eccBytes == 0)
        return ret(c, 1);
    const uint32_t stored = f + 0x10;
    uint32_t fresh = data + size, old = stored;
    call(c, mod(c, stub::memcpy), stored, fresh, eccBytes);
    call(c, mod(c, fn::EccMake), data, size, eccBytes);
    if (ld32(c, stored) == 0xFFFFFFFF && ld32(c, stored + 4) == 0xFFFFFFFF && ld32(c, stored + 8) == 0xFFFFFFFF)
        return ret(c, 1);
    for (int32_t done = 0; size - done > 0; done += 0x80)
    {
        const uint32_t col = ld8(c, old) ^ ld8(c, fresh);
        const uint32_t lineA = ld8(c, old + 1) ^ ld8(c, fresh + 1);
        const uint32_t lineB = ld8(c, old + 2) ^ ld8(c, fresh + 2);
        fresh += 3;
        old += 3;
        if (lineB == 0 && lineA == 0 && col == 0)
            continue;
        if ((lineB ^ lineA) == 0x7F && ((col & 0xF) ^ (col >> 4)) == 7)
        {
            const uint32_t at = data + done + lineB; // one bit: byte lineB, bit col >> 4
            st8(c, at, ld8(c, at) ^ (1u << (col >> 4)));
            continue;
        }
        return ret(c, 0);
    }
    ret(c, 1);
}
