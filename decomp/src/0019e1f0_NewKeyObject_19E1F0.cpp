// 0x19E1F0 NewKeyObject_19E1F0(unused, unused, y, x): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2)),
// InitKeyObj_5C0168 (0x2015C8)(it), vtable +0x3C = 0x69AA68; v = func_223658 (0x223658)(x), StartWithCallback_19F330
// (0x19F330)(v, y), SetSlotField10 (0x22B050)(0); +0x18 = v; returns the new object
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19E1F0, NewKeyObject_19E1F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t y = reg64(ctx, 6), x = reg64(ctx, 7);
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
    setReg64(ctx, 18, y);
    call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    const uint64_t objWhole = reg64(ctx, 2);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    setReg64(ctx, 16, objWhole);
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x2015C8u);
    g.st32(obj + 0x3C, 0x69AA68u);
    setReg64(ctx, 4, x);
    call(rdram, ctx, runtime, 0x223658u);
    const uint64_t value = reg64(ctx, 2);
    setReg64(ctx, 17, value); // s1 = the dictionary at 0x19E240 (kAfterTexDict)
    setReg64(ctx, 4, value);
    setReg64(ctx, 5, y);
    call(rdram, ctx, runtime, 0x19F330u);
    call(rdram, ctx, runtime, 0x22B050u, {0});
    g.st32(obj + 0x18, static_cast<uint32_t>(value));
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
