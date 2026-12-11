// 0x281730 SetPluginRegisterDefaults(object): sets 64-bit GS register words in the object's plugin record (object +
// the offset at gp - 0x77E8) for its mode (+0x80, jump table 0x6ACD20 in the game): 1: +0x28 = 0x80'00000048, +0x30 =
// +0x38 = 0; 2: +0x28 = 0x80'00000068, +0x30 = +0x38 = 0; 3: +0x68 = 0x58, +0x70 = +0x78 = 0, then as 1; 4: +0x30 =
// 0x1000000, +0x38 = 0; 6: +0x70 = 0x1000000, +0x78 = 0; 0, 5, 7 and up: nothing. v0 is left as the game leaves it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x281730, SetPluginRegisterDefaults, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t slot = arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x77E8u);
    setReg(ctx, 4, slot);
    const uint32_t record = g.ld32(slot);
    setReg(ctx, 5, record);
    const uint32_t mode = g.ld32(record + 0x80u);
    if (mode >= 7u)
        return ret(ctx, 0x6B0000u);
    setReg(ctx, 3, 0x6ACD20u + mode * 4u);
    uint64_t v0 = 0x6ACD20u;
    switch (mode)
    {
    case 3:
        g.st64(record + 0x70u, 0);
        g.st64(record + 0x68u, 0x58);
        g.st64(record + 0x78u, 0);
        [[fallthrough]];
    case 1:
        v0 = (0x80ull << 32) | 0x48u;
        g.st64(record + 0x38u, 0);
        g.st64(record + 0x28u, v0);
        g.st64(record + 0x30u, 0);
        break;
    case 2:
        v0 = (0x80ull << 32) | 0x68u;
        g.st64(record + 0x38u, 0);
        g.st64(record + 0x28u, v0);
        g.st64(record + 0x30u, 0);
        break;
    case 4:
        v0 = 0x1000000u;
        g.st64(record + 0x38u, 0);
        g.st64(record + 0x30u, v0);
        break;
    case 6:
        v0 = 0x1000000u;
        g.st64(record + 0x78u, 0);
        g.st64(record + 0x70u, v0);
        break;
    default: // 0, 5
        break;
    }
    setReg64(ctx, 2, v0);
    return retVoid(ctx);
}
