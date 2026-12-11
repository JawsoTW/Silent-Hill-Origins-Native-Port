// mc2_d 0x1438 GetSpecOnce(): (port, slot, out): the spec query; when its xor byte (checked twice) and 0x55 are right,
// copies the 8 spec bytes (answer bytes 3..10: page size, block size, card size) to out. 1 then, else 0.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1438, GetSpecOnce)
{
    frame(c, 0x28);
    const uint32_t port = arg(c, 0), slot = arg(c, 1), out = arg(c, 2);
    call(c, mod(c, fn::SetGetSpec), port, slot, 0);
    call(c, mod(c, fn::SetCmdCount), 1);
    if (call(c, mod(c, fn::Transfer)) == 0)
        return ret(c, 0);
    const uint32_t spec = mod(c, g_reply) + 3;
    uint8_t sum = ld8(c, spec + 8);
    if (call(c, mod(c, fn::Checksum), spec, 8) != sum)
        return ret(c, 0);
    if (ld8(c, spec + 9) != 0x55)
        return ret(c, 0);
    sum = ld8(c, spec + 8);
    if (call(c, mod(c, fn::Checksum), spec, 8) != sum)
        return ret(c, 0);
    // PS2RECOMP-QUIRK: the 8 bytes are copied with lwl/lwr pairs from an address 3 mod 4. PS2Recomp's IOP has no
    // lwl->lwr forwarding, so each lwr merges into the register as it was before the lwl: only the lowest byte
    // comes from the card, the other three are what the registers held (a3 = 2 from SetGetSpec's length, t0 =
    // 0x0D00 from BuildCmd's answer length). The R3000 copies spec[0..7] straight.
    st8(c, out + 0, ld8(c, spec + 0));
    st8(c, out + 1, 0);
    st8(c, out + 2, 0);
    st8(c, out + 3, 0);
    st8(c, out + 4, ld8(c, spec + 4));
    st8(c, out + 5, 0x0D);
    st8(c, out + 6, 0);
    st8(c, out + 7, 0);
    ret(c, 1);
}
