// 0x249BD0 _rwStreamWriteVersionedChunkHeader(stream, type, size, version, buildNum) (RenderWare): writes the
// 12-byte chunk header {type, size, library ID} with 0x24D6A8 RwStreamWrite, the header in a 0x20-byte stack frame.
// The library ID packs the version as ((version - 0x30000) & 0x3FF00) << 14 | (version & 0x3F) << 16 and the build
// number in the low 16 bits. Returns what RwStreamWrite returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x249BD0, RwStreamWriteVersionedChunkHeader, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t type = arg(ctx, 1), size = arg(ctx, 2), version = arg(ctx, 3), buildNum = arg(ctx, 4);
    const uint32_t libraryId = (((version - 0x30000u) & 0x3FF00u) << 14) | ((version & 0x3F) << 16) | (buildNum & 0xFFFF);
    Frame stackFrame(ctx, 0x20);
    const uint32_t header = stackFrame.at(0);
    g.st32(header + 0, type);
    g.st32(header + 4, size);
    g.st32(header + 8, libraryId);
    setReg(ctx, 7, (version & 0x3F) << 16); // a3 and t0 as the game leaves them from building the ID
    setReg(ctx, 8, buildNum & 0xFFFF);
    call(rdram, ctx, runtime, 0x24D6A8u, {arg(ctx, 0), header, 12});
    ctx->pc = reg(ctx, 31);
}
