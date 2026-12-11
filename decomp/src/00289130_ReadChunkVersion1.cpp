// 0x289130 ReadChunkVersion1(obj, stream): reads a 16-byte header from stream into a stack buffer (0x24D518
// RwStreamRead); returns NULL when fewer than 16 bytes came, obj when the header's first word is not 1, else
// 0x288648(obj, &header, stream).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x289130, ReadChunkVersion1, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4), stream = reg64(ctx, 5);
    const uint32_t header = stackFrame.at(0);
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, header);
    setReg(ctx, 6, 0x10);
    call(rdram, ctx, runtime, 0x24D518u);
    setReg(ctx, 3, 0x10);
    if (reg64(ctx, 2) != 0x10)
        return ret(ctx, 0);
    const uint32_t version = g.ld32(header);
    setReg(ctx, 3, version);
    if (version != 1)
    {
        setReg64(ctx, 2, obj);
        return retVoid(ctx);
    }
    setReg64(ctx, 4, obj);
    setReg(ctx, 5, header);
    setReg64(ctx, 6, stream);
    call(rdram, ctx, runtime, 0x288648u);
    ctx->pc = reg(ctx, 31);
}
