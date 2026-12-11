// 0x17F878 SelectEntry3389A4(index): the word 0x3389A4 = index; for index 1..4, SetGlobal338484 (0x146A78)(the first
// word of func_1B44D0 (0x1B44D0)(table[index]), table at 0x338960), or SetGlobal338484(0) when that gives none or
// the index is out of range
#include "ps2x_decomp.h"

// PS2RECOMP-QUIRK: the "index > 0" test (blez) looks only at the low 32 bits of the register in PS2Recomp; the
// real EE tests all 64 bits (the same for the callers' sign-extended ints).

PS2X_DECOMP(0x17F878, SelectEntry3389A4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t indexWhole = reg64(ctx, 4);
    const uint32_t index = static_cast<uint32_t>(indexWhole);
    g.st32(0x3389A4u, index);
    const bool inRange = static_cast<int32_t>(index) > 0 && static_cast<int64_t>(indexWhole) < 5;
    uint32_t value = 0;
    if (inRange)
    {
        const uint32_t slot = (index << 2) + 0x338960u;
        setReg(ctx, 3, slot);
        call(rdram, ctx, runtime, 0x1B44D0u, {g.ld32(slot)});
        const uint32_t found = reg(ctx, 2);
        if (found != 0)
            value = g.ld32(found);
    }
    else
        setReg(ctx, 2, 0);
    call(rdram, ctx, runtime, 0x146A78u, {value});
    retVoid(ctx);
}
