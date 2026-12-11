// 0x191258 HasNamed_191258(obj, name): for a non-empty name, builds a string from it with the RenderWare string hooks
// (length engine +0x30 at 0x7310BC, a buffer of length + 5 from func_202490 (0x202490)(n, 2), then the sprintf hook
// at 0x73108C (buffer, the format 0x6994A8, name)) and looks it up with func_18D858 (0x18D858)(obj, obj + 0x2C,
// string, 0, 0, 0); the buffer is freed (OperatorDelete (0x2022E0)). Returns 1 when something was found and its
// count +0x58 is above 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x191258, HasNamed_191258, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), name = reg64(ctx, 5);
    const Frame frame(ctx, 0x60);
    uint64_t string = 0;
    if (name != 0 && g.ld8(static_cast<uint32_t>(name)) != 0)
    {
        setReg64(ctx, 4, name);
        call(rdram, ctx, runtime, g.ld32(0x7310BCu));
        call(rdram, ctx, runtime, 0x202490u, {reg(ctx, 2) + 5, 2});
        string = reg64(ctx, 2);
        setReg64(ctx, 4, string);
        setReg(ctx, 5, 0x6994A8u);
        setReg64(ctx, 6, name);
        call(rdram, ctx, runtime, g.ld32(0x73108Cu));
    }
    if (string == 0)
        return ret(ctx, 0u);
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, static_cast<uint32_t>(objWhole) + 0x2C);
    setReg64(ctx, 6, string);
    setReg(ctx, 7, 0);
    setReg(ctx, 8, 0);
    setReg(ctx, 9, 0);
    call(rdram, ctx, runtime, 0x18D858u);
    const uint64_t found = reg64(ctx, 2);
    setReg64(ctx, 4, string);
    call(rdram, ctx, runtime, 0x2022E0u);
    if (found == 0)
        return ret(ctx, 0u);
    ret(ctx, static_cast<int32_t>(g.ld32(static_cast<uint32_t>(found) + 0x58)) > 0 ? 1u : 0u);
}
