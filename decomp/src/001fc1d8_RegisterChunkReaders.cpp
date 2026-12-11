// 0x1FC1D8 RegisterChunkReaders(): 0x200148(id, reader) for 0x704 -> 0x1FC118, 0x705 -> 0x1FC080,
// 0x70D -> 0x1FBFD0, 0x70E -> 0x1FC060, 0x71A -> 0x1FC190 and 0x71B -> 0x1FC118.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FC1D8, RegisterChunkReaders, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    static const uint32_t kReaders[][2] = {
        {0x704u, 0x1FC118u}, {0x705u, 0x1FC080u}, {0x70Du, 0x1FBFD0u},
        {0x70Eu, 0x1FC060u}, {0x71Au, 0x1FC190u}, {0x71Bu, 0x1FC118u},
    };
    for (const auto &reader : kReaders)
        call(rdram, ctx, runtime, 0x200148u, {reader[0], reader[1]});
    retVoid(ctx);
}
