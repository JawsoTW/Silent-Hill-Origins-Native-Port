// 0x2177B8 ReadSizedBlock_2177B8(source, stream, &header, &data): header = 0x2023C0(0xC, 2) (allocate) gets source's first
// 8 bytes (copied unaligned; size at +4) and 4 more bytes read from the stream into +8 with 0x205F68(stream,
// header + 8, 4, 1); then a block of the size at header+4 from 0x202490(size, 2) is read in full with 0x205F68.
// The header and the block go to the two out-pointers. Returns 1. (Same code as the other two ReadSizedBlock copies.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2177B8, ReadSizedBlock_2177B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t source = arg(ctx, 0), stream = arg(ctx, 1), headerOut = arg(ctx, 2), dataOut = arg(ctx, 3);
    const uint32_t header = call(rdram, ctx, runtime, 0x2023C0u, {0xCu, 2u});
    g.st32(headerOut, header);
    g.stu64(header, g.ldu64(source));
    call(rdram, ctx, runtime, 0x205F68u, {stream, header + 0x8u, 4u, 1u});
    const uint32_t data = call(rdram, ctx, runtime, 0x202490u, {g.ld32(g.ld32(headerOut) + 0x4u), 2u});
    g.st32(dataOut, data);
    call(rdram, ctx, runtime, 0x205F68u, {stream, data, g.ld32(g.ld32(headerOut) + 0x4u), 1u});
    ret(ctx, 1);
}
