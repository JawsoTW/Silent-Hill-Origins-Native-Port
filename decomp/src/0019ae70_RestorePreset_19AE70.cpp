// 0x19AE70 RestorePreset_19AE70(obj): for a started obj (+0x8C): with a source +0x74 the 0x30 bytes at obj+0x44 are
// copied to the block at Addr_339DD8 (0x1D9928)() and func_2EAD20 (0x2EAD20)(Global6F8A64 (0x1D9908)(), block) sets
// them; without one it applies its preset (ApplyPreset_19AFA0 (0x19AFA0)(obj, +0x40, +0x44)). Returns 0 when not
// started.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19AE70, RestorePreset_19AE70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x1D9928u);
    const uint64_t blockWhole = reg64(ctx, 2);
    const uint32_t block = static_cast<uint32_t>(blockWhole);
    if (g.ld32(obj + 0x8C) == 0)
        return ret(ctx, 0u);
    if (g.ld32(obj + 0x74) == 0)
    {
        setReg64(ctx, 4, objWhole);
        setReg(ctx, 5, g.ld32(obj + 0x40));
        setReg(ctx, 6, g.ld32(obj + 0x44));
        call(rdram, ctx, runtime, 0x19AFA0u);
        return retVoid(ctx);
    }
    // Copied as the game does it, 32 bytes then 16 (the two can overlap).
    uint64_t words[4];
    for (uint32_t i = 0; i < 4; ++i)
        words[i] = g.ldu64(obj + 0x44 + i * 8);
    for (uint32_t i = 0; i < 4; ++i)
        g.stu64(block + i * 8, words[i]);
    for (uint32_t i = 0; i < 2; ++i)
        words[i] = g.ldu64(obj + 0x64 + i * 8);
    for (uint32_t i = 0; i < 2; ++i)
        g.stu64(block + 0x20 + i * 8, words[i]);
    call(rdram, ctx, runtime, 0x1D9908u);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg64(ctx, 5, blockWhole);
    call(rdram, ctx, runtime, 0x2EAD20u);
    retVoid(ctx);
}
