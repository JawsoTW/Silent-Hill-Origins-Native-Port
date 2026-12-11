// 0x2E2688 InitSoundGroupHeader (grp): names it (0x2E3E48(grp, 0x6AF5A0, 0)), sets +0x40 = 0x80 plus, in the top 4 bits, the position of the
// highest bit of the 0x40-block size from 0x2E1120 (a macro that asks 0x2E1120(0x40) again for every step, using the
// signed byte table at 0x5C0300); +0x28 = 0x2E2E48, +0x44 = 0, +0x46 = 1; returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2E2688, InitSoundGroupHeader, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t grp64 = reg64(ctx, 4);
    const uint32_t grp = static_cast<uint32_t>(grp64);
    const uint32_t table = 0x5C0300u;
    setReg64(ctx, 4, grp64);
    setReg(ctx, 5, 0x6AF5A0u);
    setReg(ctx, 6, 0);
    jal(rdram, ctx, runtime, 0x2E3E48u);
    g.st32(grp + 0x40, 0x80);
    auto bits = [&]() {
        setReg(ctx, 4, 0x40);
        jal(rdram, ctx, runtime, 0x2E1120u);
        return 1u << (static_cast<uint32_t>(reg64(ctx, 2)) & 31);
    };
    if ((bits() & 0xFFFF) != 0)
        bits();
    int32_t top;
    if ((bits() & 0xFFFF) != 0 && (bits() & 0xFF00) != 0)
    {
        const uint32_t v = bits() & 0xFFFF;
        const uint32_t hi = v != 0 ? (bits() & 0xFFFF) >> 8 : 0;
        top = static_cast<int8_t>(g.ld8(table + hi)) + 7;
    }
    else
    {
        const uint32_t v = bits() & 0xFFFF;
        const uint32_t lo = v != 0 ? (bits() & 0xFFFF) : 1;
        top = static_cast<int8_t>(g.ld8(table + lo)) - 1;
    }
    g.st32(grp + 0x40, 0x80u | (static_cast<uint32_t>(top) << 28));
    g.st32(grp + 0x28, 0x2E2E48u);
    g.st16(grp + 0x44, 0);
    g.st16(grp + 0x46, 1);
    ret(ctx, 1);
}
