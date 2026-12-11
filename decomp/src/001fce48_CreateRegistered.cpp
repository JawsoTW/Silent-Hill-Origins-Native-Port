// 0x1FCE48 CreateRegistered(name, arg): makes an object of the registered kind name (the registry of
// RegisterDottedName 0x1FCC98). When the current entry *0x5C0110 has a name (+8) whose part before the first '.'
// equals name (0x31287C == 0), its full name is used instead. Not registered: 0. A kind without a maker (its +0)
// gets, when 0x206058() says so, a plain 0x34-byte object (new tagged 0x2023C0(0x34, 2): zeroed, the second
// vtable 0x68F7A8 at +0x1C, vtable 0x6A34E0 at +0x30); otherwise the kind is written to address 0 and 0 is
// returned. With a maker: obj = maker(arg) (0 also writes the kind to address 0), then the vtable's +0x34 method
// (this adjusted by its +0x30 short, 0) and +0x1C method (adjust +0x18, arg), 0x1FE140(kind). The object's +0
// is the kind. Returns the object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FCE48, CreateRegistered, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x460);
    uint32_t name = arg(ctx, 0);
    const uint32_t a1 = arg(ctx, 1);
    const uint32_t found = frame.at(0), prefix = frame.at(0), key = frame.at(0x400);
    constexpr uint32_t kCurrent = 0x5C0110u;
    if (const uint32_t current = g.ld32(kCurrent))
        if (const uint32_t full = g.ld32(current + 8u))
        {
            setReg(ctx, 7, prefix); // a3, left for the fakes below
            uint32_t in = full, out = prefix;
            while (g.ld8(in) != 0 && g.ld8(in) != '.')
                g.st8(out++, g.ld8(in++));
            g.st8(out, 0);
            if (call(rdram, ctx, runtime, 0x31287Cu, {name, prefix}) == 0)
                name = g.ld32(g.ld32(kCurrent) + 8u);
        }
    g.st32(key, name);
    call(rdram, ctx, runtime, 0x1FD888u, {found, call(rdram, ctx, runtime, 0x1FCBC8u, {}), key}); // find
    const uint32_t map = call(rdram, ctx, runtime, 0x1FCBC8u, {});
    const uint32_t end = g.ld32(map), node = g.ld32(found);
    setReg(ctx, 4, node); // a0, left for 0x206058
    g.st32(frame.at(0x10), end);
    const uint32_t kind = end == node ? 0u : g.ld32(node + 0x14u);
    if (kind == 0)
        return ret(ctx, 0);
    uint32_t obj = 0;
    if (call(rdram, ctx, runtime, 0x206058u, {}) != 0)
    {
        obj = call(rdram, ctx, runtime, 0x2023C0u, {0x34u, 2u});
        g.st32(obj, 0);
        g.st32(obj + 0x30u, 0x6A32D0u);
        g.st32(obj + 4u, 0);
        g.st32(obj + 8u, 0);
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
    }
    else
    {
        const uint32_t maker = g.ld32(kind);
        if (maker == 0)
        {
            g.st32(0, kind);
            return ret(ctx, 0);
        }
        obj = call(rdram, ctx, runtime, maker, {a1});
        if (obj != 0)
        {
            uint32_t vt = g.ld32(obj + 0x30u);
            call(rdram, ctx, runtime, g.ld32(vt + 0x34u),
                 {obj + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x30u))), 0u});
            vt = g.ld32(obj + 0x30u);
            call(rdram, ctx, runtime, g.ld32(vt + 0x1Cu),
                 {obj + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x18u))), a1});
            call(rdram, ctx, runtime, 0x1FE140u, {kind});
        }
    }
    g.st32(obj, kind);
    ret(ctx, obj);
}
