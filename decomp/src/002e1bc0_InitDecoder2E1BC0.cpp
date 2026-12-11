// 0x2E1BC0 InitDecoder2E1BC0 (obj): 0x2E3E48(obj, 0x6AF590, 0), then reads a few codes through 0x2E1120(0x40) (each answer n stands for the bit
// 1 << n of a 16-bit mask) to pick an entry of the signed byte table at 0x5C0300 (+7 on the long path, -1 on the short
// one), which goes into the top nibble of obj +0x40 = 0x80 | (value << 28). Then fills in the handlers (+0x28 0x2E1F48,
// +0x34 0x2E2000, +0x2C 0x2E2050, +0x3C 0x2E20D0) and +0x44 = 4, which it returns
#include "decomp_d.h"

PS2X_DECOMP(0x2E1BC0, InitDecoder2E1BC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t table = 0x5C0300u;
    auto bit = [&]() { return (1u << (jal(rdram, ctx, runtime, 0x2E1120u, {0x40}) & 31)) & 0xFFFF; };
    jal(rdram, ctx, runtime, 0x2E3E48u, {obj, 0x6AF590u, 0});
    g.st32(obj + 0x40, 0x80);
    if (bit() != 0)
        jal(rdram, ctx, runtime, 0x2E1120u, {0x40}); // skipped
    int32_t value;
    bool longPath = bit() != 0;
    if (longPath)
        longPath = (1u << (jal(rdram, ctx, runtime, 0x2E1120u, {0x40}) & 31) & 0xFF00) != 0;
    if (longPath)
    {
        uint32_t index = 0;
        if (bit() != 0)
            index = bit() >> 8;
        value = static_cast<int8_t>(g.ld8(table + index)) + 7;
    }
    else
    {
        uint32_t index = 1;
        if (bit() != 0)
            index = bit();
        value = static_cast<int8_t>(g.ld8(table + index)) - 1;
    }
    g.st32(obj + 0x40, 0x80u | (static_cast<uint32_t>(value) << 28));
    g.st32(obj + 0x28, 0x2E1F48u);
    g.st32(obj + 0x34, 0x2E2000u);
    g.st32(obj + 0x2C, 0x2E2050u);
    g.st32(obj + 0x3C, 0x2E20D0u);
    g.st16(obj + 0x44, 4);
    ret(ctx, 4);
}
