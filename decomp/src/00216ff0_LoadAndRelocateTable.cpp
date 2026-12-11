// 0x216FF0 LoadAndRelocateTable(obj, a, b): result = 0x2179B0(a, b, &obj->header (+0x54), &obj->entries (+0x58));
// then each 16-byte entry's +8 offset gets the address just past the entries (entries + count * 16, count = u16
// at header+8) added, and 0x216678(obj) runs. Returns the load result.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x216FF0, LoadAndRelocateTable, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t obj = arg(ctx, 0);
    const uint32_t result = call(rdram, ctx, runtime, 0x2179B0u, {arg(ctx, 1), arg(ctx, 2), obj + 0x54u, obj + 0x58u});
    const uint32_t count = g.ld16(g.ld32(obj + 0x54u) + 0x8u);
    const uint32_t data = g.ld32(obj + 0x58u) + (count << 4);
    uint32_t i = 0;
    if (count != 0)
        do
        {
            const uint32_t entry = g.ld32(obj + 0x58u) + (i << 4);
            g.st32(entry + 0x8u, data + g.ld32(entry + 0x8u));
            ++i;
        } while (i < g.ld16(g.ld32(obj + 0x54u) + 0x8u)); // count re-read, as the game does
    call(rdram, ctx, runtime, 0x216678u, {obj, data, i}); // (a1, a2 still hold data and the index)
    ret(ctx, result);
}
