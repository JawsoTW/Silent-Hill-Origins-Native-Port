// 0x184778 Refresh_184778(obj): Reset_125690 (0x125690)(obj); then, depending on obj->+0x14C0:
// set: ForEachChild_13BBC0 (0x13BBC0)(obj, +0xC4, 1), obj's virtual method at vtable +0x34 slot 0xB0 (int16 delta
// at +0xB0, method at +0xB4) with +0x14C4, and SetField18AndNotify_1672B8 (0x1672B8)(+0xEAC, 1) when that is set;
// clear: ForEachChild_13BBC0(obj, +0xC4, 0), the same method with the word 0x338A1C, ClearFields1C8To208
// (0x1019F0)(obj) and SetField18AndNotify_1672B8(+0xEAC, 0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x184778, Refresh_184778, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x125690u);
    const bool on = g.ld32(obj + 0x14C0) != 0;
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, g.ld32(obj + 0xC4));
    setReg(ctx, 6, on ? 1u : 0u);
    call(rdram, ctx, runtime, 0x13BBC0u);
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xB0));
    const uint32_t method = g.ld32(vtable + 0xB4);
    setReg(ctx, 5, on ? g.ld32(obj + 0x14C4) : g.ld32(0x338A1Cu));
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    setReg(ctx, 4, obj + delta);
    call(rdram, ctx, runtime, method);
    if (!on)
    {
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x1019F0u);
    }
    if (const uint32_t target = g.ld32(obj + 0xEAC); target != 0)
        call(rdram, ctx, runtime, 0x1672B8u, {target, on ? 1u : 0u});
    retVoid(ctx);
}
