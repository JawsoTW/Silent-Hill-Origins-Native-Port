// 0x1D5CE8 Dtor6A12B0(obj, flags): destructor: obj+8 = 0x6A12B0 (its table); frees (0x2022E0) the buffers at obj+0x10
// and obj+0x14 and the shared ones at 0x6F8834 and 0x6F8838 (then 0x6F8834..0x6F883C = 0), then obj+0x84's;
// 0x3211B0(0x321210(), obj+0xC word); 0x2F0DC8(0x7F); then 0x1D2C90(obj, flags) (the base class).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D5CE8, Dtor6A12B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    setReg(ctx, 2, 0x6A12B0u);
    g.st32(obj + 8u, 0x6A12B0u);
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x10u)});
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x14u)});
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(0x6F8834u)});
    const uint32_t shared = g.ld32(0x6F8838u);
    g.st32(0x6F8834u, 0);
    call(rdram, ctx, runtime, 0x2022E0u, {shared});
    setReg(ctx, 2, 0x700000u);
    g.st32(0x6F8838u, 0);
    g.st32(0x6F883Cu, 0);
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x84u)});
    call(rdram, ctx, runtime, 0x321210u);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, g.ld32(obj + 0xCu));
    call(rdram, ctx, runtime, 0x3211B0u);
    call(rdram, ctx, runtime, 0x2F0DC8u, {0x7Fu});
    setReg64(ctx, 4, obj64);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1D2C90u);
    retVoid(ctx);
}
