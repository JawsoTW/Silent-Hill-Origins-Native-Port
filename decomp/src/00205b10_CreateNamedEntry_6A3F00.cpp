// 0x205B10 CreateNamedEntry_6A3F00(name, a, b, c): unless name is in the registry already (0x2056C8, 0x205870 gives
// the entry found, which is returned), makes a 0x40-byte entry (0x2023C0(0x40, 2), base constructor 0x205728) with
// vtable 0x6A3F00 at +0x28, a at +0x2C and +0x38, b at +0x30 and +0x3C, c at +0x34, registers it under name with
// 0x204E10(entry, name, 0x24DAB8(3, 1, entry + 0x38)), and when it is not in use (+0x20 = 0) deletes it again
// through its virtual method at vtable +0xC (this adjusted by the short at +8, argument 3).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x205B10, CreateNamedEntry_6A3F00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2), c = arg(ctx, 3);
    const uint32_t registry = call(rdram, ctx, runtime, 0x2056C8u, {});
    const uint32_t existing = call(rdram, ctx, runtime, 0x205870u, {registry, name});
    if (existing != 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t entry = call(rdram, ctx, runtime, 0x2023C0u, {0x40u, 2u});
    call(rdram, ctx, runtime, 0x205728u, {entry});
    g.st32(entry + 0x34u, c);
    g.st32(entry + 0x38u, a);
    g.st32(entry + 0x28u, 0x6A3F00u);
    g.st32(entry + 0x3Cu, b);
    g.st32(entry + 0x2Cu, a);
    g.st32(entry + 0x30u, b);
    const uint32_t hash = call(rdram, ctx, runtime, 0x24DAB8u, {3u, 1u, entry + 0x38u});
    call(rdram, ctx, runtime, 0x204E10u, {entry, name, hash});
    if (entry == 0)
    {
        retVoid(ctx); // v0: 0x204E10's result
        return;
    }
    const uint32_t users = g.ld32(entry + 0x20u);
    if (users != 0)
    {
        ret(ctx, users);
        return;
    }
    {
        const uint32_t vtable = g.ld32(entry + 0x28u);
        setReg(ctx, 5, 3u);
        call(rdram, ctx, runtime, g.ld32(vtable + 0xCu),
             {entry + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vtable + 0x8u)))});
    }
    retVoid(ctx);
}
