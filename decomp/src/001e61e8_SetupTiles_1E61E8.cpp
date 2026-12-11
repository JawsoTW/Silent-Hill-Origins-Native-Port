// 0x1E61E8 SetupTiles_1E61E8(buf, width, height): buf = {width, height, ?, 0x1E73E8(0)}; then GS register writes
// through 0x1E7438: 0 = 0x156, 1 = 0x80808080, and for each 32-pixel column k: 3 = 8+k*0x200 | 0x80000, 5 =
// k*0x200, 3 = 0x208+k*0x200 | (height*16+8) << 16 and 5 = 0x200+k*0x200 | height*16 << 16; then 0x1E7280(0).
// Returns buf.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E61E8, SetupTiles_1E61E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t buf = arg(ctx, 0), width = arg(ctx, 1), height = arg(ctx, 2);
    g.st32(buf + 4u, height);
    g.st32(buf, width);
    g.st32(buf + 0xCu, call(rdram, ctx, runtime, 0x1E73E8u, {0}));
    auto gs = [&](uint32_t reg, uint64_t value)
    {
        setReg64(ctx, 5, value);
        call(rdram, ctx, runtime, 0x1E7438u, {reg});
    };
    gs(0, 0x156u);
    gs(1, 0x80808080u);
    const uint64_t top = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(height << 4))) << 16;
    const uint64_t bottom = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>((height << 4) + 8u))) << 16;
    for (int32_t k = 0; k < static_cast<int32_t>(g.ld32(buf)) / 32; ++k)
    {
        const uint32_t x = static_cast<uint32_t>(k) << 9;
        gs(3, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>((x + 8u) | 0x80000u))));
        gs(5, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(x))));
        gs(3, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(x + 0x208u))) | bottom);
        gs(5, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(x + 0x200u))) | top);
    }
    call(rdram, ctx, runtime, 0x1E7280u, {0});
    ret(ctx, buf);
}
