// 0x1F3040 FindFile_1F3040(name, path, ext, len): turns name's '\' into '/' and cuts it at its first '.'
// (in place); builds path = name + the first len characters (all with len 0) of the current folder (+4 of entry
// *0x33EAC4 of the 0x14-byte table at 0x33EA30) [+ "." + ext], 0x3175B0(path), and returns path when
// 0x205E08(path, path, 1, 1) finds it. Else tries once more with the same steps and returns path or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F3040, FindFile_1F3040, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0), path = arg(ctx, 1);
    const uint64_t extSet = reg64(ctx, 6);
    uint64_t len = reg64(ctx, 7);
    const uint32_t folder = static_cast<uint32_t>(static_cast<int32_t>(g.ld32(0x33EAC4u)) * 0x14) + 0x33EA30u;
    Frame f(ctx, 0x70);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which the string calls see next to the folder name
    {
        uint64_t q[10];
        std::memcpy(q, &ctx->r[16], 80);
        const uint32_t at[5] = {0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s4
        for (uint32_t k = 0; k < 5; ++k)
        {
            g.st64(f.at(at[k]), q[k * 2]);
            g.st64(f.at(at[k] + 8u), q[k * 2 + 1]);
        }
    }
    setReg(ctx, 8, 0x14u);
    uint32_t p = name;
    if (g.ld8(name) != 0)
    {
        do
        {
            if (static_cast<int8_t>(g.ld8(p)) == 0x5C)
                g.st8(p, 0x2F);
            if (static_cast<int8_t>(g.ld8(p)) == 0x2E)
                g.st8(p, 0);
            ++p;
        } while (g.ld8(p) != 0);
        setReg(ctx, 4, 0x2Fu);
        setReg(ctx, 6, 0x5Cu);
    }
    setReg(ctx, 5, p);
    if (len == 0)
        len = static_cast<int32_t>(call(rdram, ctx, runtime, 0x312AE0u, {g.ld32(folder + 4u)}));
    const uint32_t prefix = f.at(0);
    setReg64(ctx, 6, len);
    call(rdram, ctx, runtime, 0x312FA8u, {prefix, g.ld32(folder + 4u)});
    g.st8(prefix + static_cast<uint32_t>(len), 0);
    auto tryPath = [&](bool withPrefix) -> bool
    {
        call(rdram, ctx, runtime, 0x3129C8u, {path, name});
        if (withPrefix)
            call(rdram, ctx, runtime, 0x3125ACu, {path, prefix});
        if (extSet != 0)
        {
            call(rdram, ctx, runtime, 0x3125ACu, {path, 0x6A2578u});
            setReg64(ctx, 5, extSet);
            call(rdram, ctx, runtime, 0x3125ACu, {path});
        }
        else
            setReg(ctx, 5, 0x6A0000u);
        call(rdram, ctx, runtime, 0x3175B0u, {path});
        return call(rdram, ctx, runtime, 0x205E08u, {path, path, 1, 1}) != 0;
    };
    if (tryPath(true) || tryPath(false))
    {
        ret(ctx, path);
        return;
    }
    ret(ctx, 0);
}
