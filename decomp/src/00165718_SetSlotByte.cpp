// 0x165718 SetSlotByte(unused, list, value): byte +4 of entry (byte +0x28) of the 4-byte-entry array at +0x24 = value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x165718, SetSlotByte, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 1);
    const uint32_t entry = g.ld32(list + 0x24) + g.ld8(list + 0x28) * 4u;
    g.st8(entry + 4, static_cast<uint8_t>(arg(ctx, 2)));
    retVoid(ctx);
}
