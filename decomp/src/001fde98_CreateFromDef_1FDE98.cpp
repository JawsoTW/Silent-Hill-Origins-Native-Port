// 0x1FDE98 CreateFromDef(stream, def, arg): makes an object from its definition. Without a definition: 0. When
// 0x206058 (Global5C0290) is set, a plain 0x34-byte placeholder is made instead (0x2023C0(0x34, 2); its vtable +0x30
// = 0x6A34E0 (0x6A32D0 first), +0x1C = 0x68F7A8, the rest 0) and given the definition (+0). Otherwise the
// definition's create function (def+0, none = 0) makes it from arg; the new object reads itself from the stream and
// gets arg (vtable +0x30's +0x34 and +0x1C callbacks, with their this-deltas at +0x30 / +0x18), the definition's ref
// count goes up (IncRefAndChain) and the object keeps it (+0). When there is no object the definition is stored at
// address 0, as the game does. Returns the object or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FDE98, CreateFromDef, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0), def = arg(ctx, 1), a = arg(ctx, 2);
    const Frame frame(ctx, 0x50);
    const auto virtualCall = [&](uint32_t obj, uint32_t deltaOff, uint32_t fnOff, uint32_t a1) {
        const uint32_t vtable = g.ld32(obj + 0x30u);
        const int16_t delta = static_cast<int16_t>(g.ld16(vtable + deltaOff));
        const uint32_t fn = g.ld32(vtable + fnOff);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn, {obj + static_cast<uint32_t>(static_cast<int32_t>(delta)), a1});
    };

    if (def == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x206058u, {}) != 0) // Global5C0290_206058
    {
        const uint32_t obj = call(rdram, ctx, runtime, 0x2023C0u, {0x34u, 2u});
        g.st32(obj + 0x0u, 0);
        g.st32(obj + 0x30u, 0x6A32D0u);
        g.st32(obj + 0x4u, 0);
        g.st32(obj + 0x8u, 0);
        g.st32(obj + 0xCu, 0);
        g.st32(obj + 0x1Cu, 0x68F7A8u);
        g.st32(obj + 0x10u, 0);
        g.st32(obj + 0x18u, 0);
        g.st32(obj + 0x14u, 0);
        g.st32(obj + 0x20u, 0);
        g.st32(obj + 0x2Cu, 0);
        g.st32(obj + 0x24u, 0);
        g.st32(obj + 0x28u, 0);
        g.st32(obj + 0x30u, 0x6A34E0u);
        g.st32(obj, def);
        return ret(ctx, obj);
    }
    const uint32_t create = g.ld32(def);
    if (create == 0)
    {
        g.st32(0, def);
        return ret(ctx, 0);
    }
    const uint32_t obj = call(rdram, ctx, runtime, create, {a});
    if (obj == 0)
    {
        g.st32(0, def);
        return ret(ctx, 0);
    }
    virtualCall(obj, 0x30u, 0x34u, stream);
    virtualCall(obj, 0x18u, 0x1Cu, a);
    call(rdram, ctx, runtime, 0x1FE140u, {def}); // IncRefAndChain
    g.st32(obj, def);
    ret(ctx, obj);
}
