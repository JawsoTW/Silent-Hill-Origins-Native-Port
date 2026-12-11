// 0x1FD040 FindOrCreateEntry(key): looks key up in the map returned by 0x1FCBC8 with 0x1FD888(&it, map, &key) (find);
// an iterator equal to the map's header (the end) means not found. When not found or its value (+0x14) is 0,
// 0x1FCC98(key) creates the entry and the lookup is repeated. Returns the value (0 when still not found).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FD040, FindOrCreateEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t key = arg(ctx, 0);
    Frame frame(ctx, 0x50);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    const uint32_t it = frame.at(0x0), end = frame.at(0x10);
    auto lookup = [&](uint32_t keyCopy) -> uint32_t
    {
        const uint32_t map = call(rdram, ctx, runtime, 0x1FCBC8u, {});
        call(rdram, ctx, runtime, 0x1FD888u, {it, map, keyCopy});
        const uint32_t header = g.ld32(call(rdram, ctx, runtime, 0x1FCBC8u, {}));
        g.st32(end, header);
        const uint32_t node = g.ld32(it);
        return node == header ? 0u : g.ld32(node + 0x14u);
    };
    g.st32(frame.at(0x20), key);
    uint32_t value = lookup(frame.at(0x20));
    if (value == 0)
    {
        call(rdram, ctx, runtime, 0x1FCC98u, {key});
        g.st32(frame.at(0x24), key);
        value = lookup(frame.at(0x24));
    }
    ret(ctx, value);
}
