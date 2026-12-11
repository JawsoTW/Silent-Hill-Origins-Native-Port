// 0x19DAC8 NewKeyObject_19DAC8(unused, unused, unused, x): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2)),
// InitKeyObj_5C0168 (0x2015C8)(it), vtable +0x3C = 0x69AC48, +0x18 = func_253DD8 (0x253DD8)(x) (stored after
// SetField14_RetObj (0x2EE888)(0x686290, 0)); returns it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19DAC8, NewKeyObject_19DAC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 7);
    // port 5530: the game keeps these in s0 / s1 / s2 (saved on entry, put back on return); the librw bridge reads
    // the new object from one of them at the call it watches (ps2x_librw_bridge.cpp kAfter...), so it must be there
    struct KeepS5530
    {
        R5900Context *c;
        __m128i s[3];
        explicit KeepS5530(R5900Context *x) : c(x) { for (int i = 0; i < 3; ++i) s[i] = c->r[16 + i]; }
        ~KeepS5530() { for (int i = 0; i < 3; ++i) c->r[16 + i] = s[i]; }
    } keepS5530(ctx);
    setReg64(ctx, 17, x);
    call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    const uint64_t objWhole = reg64(ctx, 2);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    setReg64(ctx, 16, objWhole);
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x2015C8u);
    g.st32(obj + 0x3C, 0x69AC48u);
    setReg64(ctx, 4, x);
    const uint32_t value = call(rdram, ctx, runtime, 0x253DD8u);
    setReg64(ctx, 17, reg64(ctx, 2)); // s1 = the world at 0x19DB14 (kAfterWorld)
    call(rdram, ctx, runtime, 0x2EE888u, {0x686290u, 0});
    g.st32(obj + 0x18, value);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
