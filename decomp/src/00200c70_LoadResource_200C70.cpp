// 0x200C70 LoadResource_200C70(manager, a1, name, owner, source, flags, out): makes a resource from a file name.
// Unless flags (t1) are set it needs the name to be known (0x19F090(name)). With an owner it is first touched
// (0x2273A0). The loader object comes from 0x200680(manager, name, data): the data is 0 when the name is known or is
// the hook *0x7310B0's special name (compared with 0x6A3770), else what 0x249F48(source, &data) gives. Then the
// loader's method +0x2C (this adjusted by the short +0x28) makes the resource (with the stack buffer, a1, source,
// flags); the resource gets the loader at +0x38 and the bytes the load took (the growth of *0x5C0278, at least 0) at
// +0x24, added to the loader's +0xC and the total *0x5C0160; *out = flags. Returns the resource, or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x200C70, LoadResource_200C70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xD0); // the data / buffer at +0, out kept at +0x20
    const uint32_t manager = arg(ctx, 0), a1 = arg(ctx, 1), name = arg(ctx, 2), owner = arg(ctx, 3);
    const uint32_t source = arg(ctx, 4), flags = arg(ctx, 5), out = arg(ctx, 6);
    g.st32(frame.at(0x20u), out);
    const uint32_t known = call(rdram, ctx, runtime, 0x19F090u, {name});
    const bool special = call(rdram, ctx, runtime, g.ld32(0x7310B0u), {name, 0x6A3770u}) == 0;
    if (flags == 0 && known == 0)
        return ret(ctx, 0);
    if (owner != 0)
        call(rdram, ctx, runtime, 0x2273A0u, {owner});
    uint32_t loader;
    if (special || known != 0)
        loader = call(rdram, ctx, runtime, 0x200680u, {manager, name, 0u});
    else
    {
        call(rdram, ctx, runtime, 0x249F48u, {source, frame.at(0)});
        loader = call(rdram, ctx, runtime, 0x200680u, {manager, name, g.ld32(frame.at(0))});
    }
    if (loader == 0)
        return ret(ctx, 0);
    constexpr uint32_t kLoadBytes = 0x5C0278u, kTotal = 0x5C0160u;
    const uint32_t vt = g.ld32(loader + 0x10u);
    const uint32_t before = g.ld32(kLoadBytes);
    g.st32(loader + 8u, flags);
    const uint32_t resource = call(rdram, ctx, runtime, g.ld32(vt + 0x2Cu),
                                   {loader + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x28u))),
                                    frame.at(0), a1, source, flags});
    g.st32(resource + 0x38u, loader);
    int32_t took = static_cast<int32_t>(g.ld32(kLoadBytes) - before);
    if (!(took > -1))
        took = 0;
    g.st32(loader + 0xCu, g.ld32(loader + 0xCu) + static_cast<uint32_t>(took));
    g.st32(kTotal, g.ld32(kTotal) + static_cast<uint32_t>(took));
    g.st32(resource + 0x24u, static_cast<uint32_t>(took));
    g.st32(g.ld32(frame.at(0x20u)), flags);
    ret(ctx, resource);
}
