// rwa 0x11E94 void SpuSwitchSetBit(uint16_t sw, int on, int bit): reads an SPU2 switch register (sceSdGetSwitch),
// sets or clears one bit and writes it back (sceSdSetSwitch).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x11E94, SpuSwitchSetBit)
{
    const uint32_t sw = arg(c, 0), on = arg(c, 1), bit = arg(c, 2);
    frame(c, 0x20);
    uint32_t v = call(c, mod(c, stub::sceSdGetSwitch), sw & 0xFFFF);
    if (on != 0)
        v |= 1u << (bit & 31);
    else
        v &= ~(1u << (bit & 31));
    ret(c, call(c, mod(c, stub::sceSdSetSwitch), sw & 0xFFFF, v));
}
