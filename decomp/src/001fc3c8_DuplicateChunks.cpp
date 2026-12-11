// 0x1FC3C8 DuplicateChunks(data): measures a chain of chunks {size, type, ..., header size at +0xC} ending in a 0
// word (a chunk of type 0x80000000 is stepped over by its header size, any other by its size), allocates that
// length + 4 with the RenderWare engine's malloc (word 0x730FC8 + 0x108, hint 0x40000) and copies the data there
// (0x1D7F70 = memcpy). Returns the copy.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FC3C8, DuplicateChunks, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t data = arg(ctx, 0);
    constexpr uint32_t kEngine = 0x730FC8u;
    uint32_t chunk = data;
    while (g.ld32(chunk) != 0)
        chunk += g.ld32(chunk + 4u) == 0x80000000u ? g.ld32(chunk + 0xCu) : g.ld32(chunk);
    const uint32_t length = chunk - data + 4u;
    const uint32_t copy = call(rdram, ctx, runtime, g.ld32(kEngine + 0x108u), {length, 0x40000u});
    call(rdram, ctx, runtime, 0x1D7F70u, {copy, data, length});
    ret(ctx, copy);
}
