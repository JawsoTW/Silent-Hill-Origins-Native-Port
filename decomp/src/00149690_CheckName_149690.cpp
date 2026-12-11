// 0x149690 CheckName_149690(obj): unless the name obj->+0x48 is set and not empty and fails the lookup
// (r = func_1F48D0 (0x1F48D0)(obj), func_1F4F58 (0x1F4F58)(r, *0x3384CC, 0), func_1F4D20 (0x1F4D20)(that, name,
// &word) all nonzero and word == obj->+0x4C): method 0x40 of obj's vtable at +0x34
#include "ps2x_decomp.h"

PS2X_DECOMP(0x149690, CheckName_149690, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t name = g.ld32(obj + 0x48);
    g.st32(frame.at(0), 0);
    bool go = true;
    if (name != 0)
    {
        setReg(ctx, 2, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(name)))));
        if (g.ld8(name) != 0)
        {
            const uint32_t table = g.ld32(0x3384CCu);
            uint32_t ok = 0;
            const uint32_t r = call(rdram, ctx, runtime, 0x1F48D0u, {obj});
            if (r != 0)
            {
                const uint32_t r2 = call(rdram, ctx, runtime, 0x1F4F58u, {r, table, 0});
                if (r2 != 0)
                    ok = call(rdram, ctx, runtime, 0x1F4D20u, {r2, name, frame.at(0)}) != 0 ? 1u : 0u;
            }
            setReg(ctx, 2, g.ld32(frame.at(0)));
            go = false;
            if (ok != 0)
            {
                setReg(ctx, 2, g.ld32(frame.at(0)) ^ g.ld32(obj + 0x4C));
                go = g.ld32(frame.at(0)) == g.ld32(obj + 0x4C);
            }
        }
    }
    if (!go)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x40));
    const uint32_t method = g.ld32(vtable + 0x44);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta});
    retVoid(ctx);
}
