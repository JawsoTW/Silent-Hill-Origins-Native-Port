// 0x13A328 Add_13A328(obj, x): with x set and fewer than 32 entries (+0x44): a new entry of 12 bytes at obj
// + 0x48 + count * 12 = {x, r = func_255658 (0x255658)(x)}; r is detached from its owner (func_25E668 (0x25E668)
// (func_25E7D8 (0x25E7D8)(r), r) when both are set); for each index i while func_207038 (0x207038)(x, i) gives a
// part, func_282DB8 (0x282DB8)(func_207038(r, i), func_282DD0 (0x282DD0)(part)); then func_255168 (0x255168)(r,
// 0x13A5D8, 0), func_2503D0 (0x2503D0)(func_206F90 (0x206F90)(r)) (func_206F90(x) also called) and the count goes up
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13A328, Add_13A328, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    if (x == 0)
    {
        retVoid(ctx);
        return;
    }
    const int32_t count = static_cast<int32_t>(g.ld32(obj + 0x44));
    setReg(ctx, 2, 0xC);
    if (count >= 0x20)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t entry = obj + static_cast<uint32_t>(count) * 12 + 0x48;
    const uint32_t r = call(rdram, ctx, runtime, 0x255658u, {x});
    g.st32(entry, x);
    g.st32(entry + 4, r);
    if (r != 0)
    {
        const uint32_t owner = call(rdram, ctx, runtime, 0x25E7D8u, {r});
        if (owner != 0)
            call(rdram, ctx, runtime, 0x25E668u, {owner, r});
    }
    call(rdram, ctx, runtime, 0x206F90u, {x});
    const uint32_t z = call(rdram, ctx, runtime, 0x206F90u, {g.ld32(entry + 4)});
    for (uint32_t i = 0;; ++i)
    {
        const uint32_t part = call(rdram, ctx, runtime, 0x207038u, {g.ld32(entry), i});
        if (part == 0)
            break;
        const uint32_t v = call(rdram, ctx, runtime, 0x282DD0u, {part});
        const uint32_t other = call(rdram, ctx, runtime, 0x207038u, {g.ld32(entry + 4), i});
        call(rdram, ctx, runtime, 0x282DB8u, {other, v});
    }
    call(rdram, ctx, runtime, 0x255168u, {g.ld32(entry + 4), 0x13A5D8u, 0});
    call(rdram, ctx, runtime, 0x2503D0u, {z});
    g.st32(obj + 0x44, g.ld32(obj + 0x44) + 1);
    retVoid(ctx);
}
