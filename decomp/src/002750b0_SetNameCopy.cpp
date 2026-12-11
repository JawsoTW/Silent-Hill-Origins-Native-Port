// 0x2750B0 SetNameCopy(object, name): 7 when 0x273870(name) says no (non-zero); else replaces the object's name
// (+0x0C, freed first) with a fresh copy (RwEngineInstance strlen +0xF4, malloc +0x108 with hint 0x401BE, strcpy +0xCC)
// and returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2750B0, SetNameCopy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kEngine = 0x730FC8u;
    const uint32_t object = arg(ctx, 0), name = arg(ctx, 1);
    if (call(rdram, ctx, runtime, 0x273870u, {name}) != 0)
        return ret(ctx, 7);
    const uint32_t old = g.ld32(object + 0x0Cu);
    if (old != 0)
    {
        setReg(ctx, 4, old);
        call(rdram, ctx, runtime, g.ld32(kEngine + 0x10Cu));
    }
    setReg(ctx, 4, name);
    const uint32_t length = call(rdram, ctx, runtime, g.ld32(kEngine + 0xF4u));
    const uint32_t copy = call(rdram, ctx, runtime, g.ld32(kEngine + 0x108u), {length + 1u, 0x401BE});
    g.st32(object + 0x0Cu, copy);
    call(rdram, ctx, runtime, g.ld32(kEngine + 0xCCu), {copy, name});
    return ret(ctx, 1);
}
