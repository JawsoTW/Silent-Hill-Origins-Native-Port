// 0x19AFA0 ApplyPreset_19AFA0(obj, index, value): copies the 0x30-byte preset index of the table at 0x338BE0 into the
// settings at Addr_339DD8 (0x1D9928)() (any alignment), sets its first word to value and hands it to func_2EAD20
// (0x2EAD20)(Global6F8A64 (0x1D9908)(), settings)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19AFA0, ApplyPreset_19AFA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t index = arg(ctx, 1), value = arg(ctx, 2);
    call(rdram, ctx, runtime, 0x1D9928u);
    const uint64_t settingsWhole = reg64(ctx, 2);
    const uint32_t settings = static_cast<uint32_t>(settingsWhole);
    const uint32_t preset = index * 0x30u + 0x338BE0u;
    uint64_t words[6];
    for (uint32_t i = 0; i < 4; ++i)
        words[i] = g.ldu64(preset + 8 * i);
    for (uint32_t i = 0; i < 4; ++i)
        g.stu64(settings + 8 * i, words[i]);
    for (uint32_t i = 4; i < 6; ++i)
        words[i] = g.ldu64(preset + 8 * i);
    for (uint32_t i = 4; i < 6; ++i)
        g.stu64(settings + 8 * i, words[i]);
    g.st32(settings, value);
    setReg64(ctx, 4, words[2]);
    setReg64(ctx, 5, words[3]);
    call(rdram, ctx, runtime, 0x1D9908u);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg64(ctx, 5, settingsWhole);
    call(rdram, ctx, runtime, 0x2EAD20u);
    retVoid(ctx);
}
