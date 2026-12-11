// 0x19DE00 NewKeyObject_19DE00(?, ?, ?, source): a 0x40-byte key object (func_2023C0 (0x2023C0)(0x40, 2),
// InitKeyObj_5C0168 (0x2015C8)) with vtable +0x3C = 0x69ABA8; clears +0x14 of the two slots GetSlotAt33E688
// (0x1DDB60) and GetSlotAt33E7C0 (0x1EE0D0) (SetField14_RetObj (0x2EE888)(slot, 0)); clump = func_2559F8
// (0x2559F8)(source), func_292D20 (0x292D20)(clump, Global6F89DC_1D8660 (0x1D8660)()), RpClumpForAllAtomics
// (0x255168)(clump, 0x19DBC0, source); +0x18 = clump; returns the object
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19DE00, NewKeyObject_19DE00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t source = reg64(ctx, 7);
    // port 5530: the game keeps these in s0 / s1 / s2 (saved on entry, put back on return); the librw bridge reads
    // the new object from one of them at the call it watches (ps2x_librw_bridge.cpp kAfter...), so it must be there
    struct KeepS5530
    {
        R5900Context *c;
        __m128i s[3];
        explicit KeepS5530(R5900Context *x) : c(x) { for (int i = 0; i < 3; ++i) s[i] = c->r[16 + i]; }
        ~KeepS5530() { for (int i = 0; i < 3; ++i) c->r[16 + i] = s[i]; }
    } keepS5530(ctx);
    setReg64(ctx, 18, source);
    call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    const uint64_t keyWhole = reg64(ctx, 2);
    const uint32_t key = static_cast<uint32_t>(keyWhole);
    setReg64(ctx, 17, keyWhole);
    setReg64(ctx, 4, keyWhole);
    call(rdram, ctx, runtime, 0x2015C8u);
    g.st32(key + 0x3C, 0x69ABA8u);
    for (const uint32_t getSlot : {0x1DDB60u, 0x1EE0D0u})
    {
        call(rdram, ctx, runtime, getSlot);
        setReg64(ctx, 4, reg64(ctx, 2));
        setReg(ctx, 5, 0);
        call(rdram, ctx, runtime, 0x2EE888u);
    }
    setReg64(ctx, 4, source);
    call(rdram, ctx, runtime, 0x2559F8u);
    const uint64_t clump = reg64(ctx, 2);
    setReg64(ctx, 16, clump); // s0 = the clump at 0x19DE68 (kAfterClump)
    call(rdram, ctx, runtime, 0x1D8660u);
    setReg64(ctx, 5, reg64(ctx, 2));
    setReg64(ctx, 4, clump);
    call(rdram, ctx, runtime, 0x292D20u);
    setReg64(ctx, 4, clump);
    setReg(ctx, 5, 0x19DBC0u);
    setReg64(ctx, 6, source);
    call(rdram, ctx, runtime, 0x255168u);
    g.st32(key + 0x18, static_cast<uint32_t>(clump));
    setReg64(ctx, 2, keyWhole);
    retVoid(ctx);
}
