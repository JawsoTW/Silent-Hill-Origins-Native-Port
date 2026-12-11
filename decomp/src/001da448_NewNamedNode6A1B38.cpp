// 0x1DA448 NewNamedNode6A1B38(unused, name, extra): m = 0x2023C0(0x40, 2) (a new 0x40-byte object), 0x2015C8(m) (its
// constructor), m+0x3C = 0x6A1B38 (its table); r = 0x2DC828(0, name, 0, 0, 0, extra); if r is set, 0x1D94D0(r);
// m+0x18 = r. Returns m (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DA448, NewNamedNode6A1B38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t name = reg64(ctx, 5), extra = reg64(ctx, 6);
    call(rdram, ctx, runtime, 0x2023C0u, {0x40u, 2u});
    const uint64_t m64 = reg64(ctx, 2);
    const uint32_t m = static_cast<uint32_t>(m64);
    setReg64(ctx, 4, m64);
    call(rdram, ctx, runtime, 0x2015C8u);
    setReg(ctx, 3, 0x6A1B38u);
    g.st32(m + 0x3Cu, 0x6A1B38u);
    setReg(ctx, 4, 0);
    setReg64(ctx, 5, name);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, 0);
    setReg(ctx, 8, 0);
    setReg64(ctx, 9, extra);
    call(rdram, ctx, runtime, 0x2DC828u);
    const uint64_t r = reg64(ctx, 2);
    if (r != 0)
    {
        setReg64(ctx, 4, r);
        call(rdram, ctx, runtime, 0x1D94D0u);
    }
    g.st32(m + 0x18u, static_cast<uint32_t>(r));
    setReg64(ctx, 2, m64);
    retVoid(ctx);
}
