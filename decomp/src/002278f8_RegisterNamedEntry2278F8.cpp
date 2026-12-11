// 0x2278F8 RegisterNamedEntry2278F8(name, first, second): makes the key "." + name (at most 18 characters, passed
// through the engine's +0xFC string function) and looks it up in the module's list (module +0x21C, linked by +0x30)
// with the engine's +0xE8 compare. A new entry (0x34 bytes, from the module's free list at +0x218, hint 0x30406)
// gets the key, a second copy at +0x14 passed through the engine's +0xF8 function, +0x28 / +0x2C 0, and goes to
// the head of the list. A non-zero first / second is then stored at +0x28 / +0x2C. Returns 1, or 0 when no entry
// can be had. (The module offset is read at 0x6B3E90, and once through [gp-0x71E0], as the game does.)
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x2278F8, RegisterNamedEntry2278F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0), first = arg(ctx, 1), second = arg(ctx, 2);
    const uint32_t engine = rw_engine::kGlobals, gp = reg(ctx, 28);
    Frame frame(ctx, 0xA0);
    const int saved[] = {16, 17, 18, 19, 20, 21, 22};
    const uint32_t at[] = {0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30};
    for (int i = 0; i < 7; ++i)
        std::memcpy(mem(rdram, frame.at(at[i])), &ctx->r[saved[i]], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t key = frame.at(0);
    g.st8(key, '.');
    call(rdram, ctx, runtime, g.ld32(engine + 0xD0u), {key + 1u, name, 0x12u});
    g.st8(key + 0x13u, 0);
    call(rdram, ctx, runtime, g.ld32(engine + 0xFCu), {key});
    uint32_t entry = 0;
    for (uint32_t at = g.ld32(engine + g.ld32(0x6B3E90u) + 0x21Cu); at != 0; at = g.ld32(at + 0x30u))
        if (call(rdram, ctx, runtime, g.ld32(engine + 0xE8u), {at, key}) == 0)
        {
            entry = at;
            break;
        }
    if (entry == 0)
    {
        const uint32_t module = g.ld32(gp - 0x71E0u) + engine;
        entry = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {g.ld32(module + 0x218u), 0x30406u});
        if (entry == 0)
            return ret(ctx, 0);
        const uint64_t lo = g.ldu64(key), hi = g.ldu64(key + 8u);
        const uint32_t tail = g.ld32(key + 0x10u);
        g.stu64(entry, lo);
        g.stu64(entry + 8u, hi);
        g.st32(entry + 0x10u, tail);
        g.st8(entry + 0x14u, '.');
        setReg64(ctx, 3, lo); // what the copy leaves in v1 / a0 for the next calls
        call(rdram, ctx, runtime, g.ld32(engine + 0xD0u), {entry + 0x15u, name, 0x12u});
        g.st8(entry + 0x27u, 0);
        call(rdram, ctx, runtime, g.ld32(engine + 0xF8u), {entry + 0x14u});
        g.st32(entry + 0x28u, 0);
        g.st32(entry + 0x2Cu, 0);
        g.st32(entry + 0x30u, g.ld32(engine + g.ld32(0x6B3E90u) + 0x21Cu));
        g.st32(engine + g.ld32(0x6B3E90u) + 0x21Cu, entry);
    }
    if (first != 0)
        g.st32(entry + 0x28u, first);
    if (second != 0)
        g.st32(entry + 0x2Cu, second);
    return ret(ctx, 1);
}
