// 0x17C868 HandleMessage_17C868(obj, msg): by the id *msg:
//  - 0x6BF880: for each of the ten slots at 0x338758 (0x18 bytes: +4 busy, +8 flag, +0xC -> ref) that is not busy,
//    notifies the ref (NotifyAndRelease) with the slot's flag as 0 / 1;
//  - 0x6BF928: adds 1 to setting 9 (GetFloat6BF9A0 / SetFloat6BF9A0);
//  - 0x6BF930: unlocks all fifteen map pages: sets each variable "map_Mp_Asylum1D" .. "map_Mp_Town" (0x697260, 16
//    bytes apart) to 1 (mode 1) in the shared group (FindOrCreate_6B4144) under the name 0x338740.
// Returns the value left in v0 (0x6C0000 from a lui in a delay slot for other ids).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x17C868, HandleMessage_17C868, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t msg = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const uint32_t refPair = frame.at(0);
    const uint32_t id = g.ld32(msg);

    if (id == g.ld32(0x6BF880u))
    {
        uint32_t v0 = 0;
        for (uint32_t k = 0; k < 10; ++k)
        {
            const uint32_t slot = 0x338758u + 0x18 * k;
            if (const uint32_t busy = g.ld32(slot + 4); busy != 0)
            {
                v0 = busy;
                continue;
            }
            const uint32_t ref = g.ld32(g.ld32(slot + 0xC));
            v0 = g.ld32(slot + 8) != 0 ? 1u : 0u;
            g.st32(refPair + 4, v0);
            g.st32(refPair, ref);
            if (ref == g.ld32(0x701A70u))
                continue;
            if ((v0 = g.ld32(ref)) == 0)
                continue;
            v0 = call(rdram, ctx, runtime, 0x1FF460u, {refPair}); // NotifyAndRelease
        }
        return ret(ctx, v0);
    }
    if (id == g.ld32(0x6BF928u))
    {
        // PS2RECOMP-QUIRK: add.s goes through the recompiler's FPU helper.
        call(rdram, ctx, runtime, 0x17E428u, {9}); // GetFloat6BF9A0
        ctx->f[12] = add_s(ctx->f[0], fbits(0x3F800000u));
        return (static_cast<void>(call(rdram, ctx, runtime, 0x17E440u, {9})), retVoid(ctx)); // SetFloat6BF9A0
    }
    if (id != g.ld32(0x6BF930u))
        return ret(ctx, 0x6C0000u);
    uint32_t v0 = 0;
    for (uint32_t k = 0; k < 15; ++k)
    {
        const uint32_t groupName = g.ld32(0x338740u);
        const uint32_t group = v0 = call(rdram, ctx, runtime, 0x1F48D0u, {}); // FindOrCreate_6B4144
        if (group == 0)
            continue;
        const uint32_t var = v0 = call(rdram, ctx, runtime, 0x1F4F58u, {group, groupName, 1}); // FindOrAddByName
        if (var == 0)
            continue;
        v0 = call(rdram, ctx, runtime, 0x1F4BB8u, {var, 0x697260u + 0x10 * k, 1}); // Call1F5080Mode1Ref
    }
    ret(ctx, v0);
}
