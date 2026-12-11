// 0x16A380 HandleMessage_16A380(obj, msg): after DoNothing_13C2F0 (0x13C2F0)(obj, msg), a message for obj's id +0x4C
// is logged (VarArgsStub1691F0 (0x1691F0)(2, 0x6944E8, 0, its name +0x14 or 0)); an obj with +0x54 set then goes to
// DoNothing_16A470 (0x16A470)(obj); otherwise the entry named by the word 0x3386BC in the set FindOrCreate_6B4144
// (0x1F48D0)() (FindOrAddByName (0x1F4F58)(set, name, 1)) gets Call1F5080Mode1Ref (0x1F4BB8)(entry, +0x44, +0x48),
// and it logs VarArgsStub1691F0(1, 0x694508, 0, +0x44, +0x48 ? 0x694528 : 0x694530).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16A380, HandleMessage_16A380, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(msg);
    if (const uint32_t mine = g.ld32(obj + 0x4C); id != mine)
        return ret(ctx, mine);
    setReg(ctx, 7, id != 0 ? g.ld32(id + 0x14) : 0u);
    setReg(ctx, 4, 2);
    setReg(ctx, 5, 0x6944E8u);
    setReg(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x1691F0u);
    if (g.ld32(obj + 0x54) != 0)
    {
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x16A470u);
        return retVoid(ctx);
    }
    const uint32_t value = g.ld32(obj + 0x44), name = g.ld32(0x3386BCu);
    call(rdram, ctx, runtime, 0x1F48D0u);
    if (const uint64_t set = reg64(ctx, 2); set != 0)
    {
        setReg64(ctx, 4, set);
        setReg(ctx, 5, name);
        setReg(ctx, 6, 1);
        call(rdram, ctx, runtime, 0x1F4F58u);
        if (const uint64_t entry = reg64(ctx, 2); entry != 0)
        {
            setReg64(ctx, 4, entry);
            setReg(ctx, 5, value);
            setReg(ctx, 6, g.ld32(obj + 0x48));
            call(rdram, ctx, runtime, 0x1F4BB8u);
        }
    }
    call(rdram, ctx, runtime, 0x1691F0u,
         {1, 0x694508u, 0, g.ld32(obj + 0x44), g.ld32(obj + 0x48) != 0 ? 0x694528u : 0x694530u});
    retVoid(ctx);
}
