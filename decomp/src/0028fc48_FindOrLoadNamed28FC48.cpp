// 0x28FC48 FindOrLoadNamed28FC48(name): looks name up in the list at 0x7068C8 (entries {name, data, next +8}; the
// engine's strcmp hook, engine globals + 0xE8) and returns the entry. Not there: with the current path saved on the
// stack (0x227490, copied with the strcpy hook +0xCC), the loader at 0x706FC8 loads it (NULL = not added); a new
// entry from the free list at 0x7068C4 (RwFreeListAlloc, hint 0x30190) gets the data and a copy of name (strlen hook
// +0xF4, RwMalloc +0x108, strcpy) and goes at the front of the list. The path is restored (0x2273A0). Returns the
// entry or NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x28FC48, FindOrLoadNamed28FC48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xF0);
    const uint32_t name = arg(ctx, 0), gl = rw_engine::kGlobals, base = 0x7063B0u;
    for (uint32_t e = g.ld32(base + 0x518u); e != 0; e = g.ld32(e + 8u))
    {
        if (call(rdram, ctx, runtime, g.ld32(gl + 0xE8u), {name, g.ld32(e)}) == 0)
            return ret(ctx, e);
    }
    const uint32_t path = frame.at(0);
    const uint32_t current = call(rdram, ctx, runtime, 0x227490u, {});
    call(rdram, ctx, runtime, g.ld32(gl + 0xCCu), {path, current});
    const uint32_t data = call(rdram, ctx, runtime, g.ld32(base + 0xC18u), {name});
    uint32_t entry = 0;
    setReg(ctx, 5, 0x30000u); // the branch's delay slot (lui a1, 3) runs either way
    if (data != 0)
    {
        entry = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {g.ld32(base + 0x514u), 0x30190u});
        g.st32(entry + 4u, data);
        const uint32_t length = call(rdram, ctx, runtime, g.ld32(gl + 0xF4u), {name});
        const uint32_t copy = call(rdram, ctx, runtime, g.ld32(gl + 0x108u), {length + 1u, 0x30190u});
        g.st32(entry, copy);
        const uint32_t strcpyHook = g.ld32(gl + 0xCCu);
        call(rdram, ctx, runtime, strcpyHook, {copy, name, strcpyHook}); // a2 holds the hook (the game's jalr a2)
        g.st32(entry + 8u, g.ld32(base + 0x518u));
        g.st32(base + 0x518u, entry);
    }
    call(rdram, ctx, runtime, 0x2273A0u, {path});
    return ret(ctx, entry);
}
