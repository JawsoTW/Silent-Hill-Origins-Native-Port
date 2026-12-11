// 0x249C28 StreamFindChunk249C28(stream, type, &length, &version) (RwStreamFindChunk): reads chunk headers
// (0x249AA8) and skips the bodies (0x24D880) of other types until one of the wanted type. Its length and version go
// out (either pointer may be NULL) when the version is one this engine reads (0x35000..0x37002); another version
// reports error 0x80000004 with the length and gives 0. 0 too when the stream runs out.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x249C28, StreamFindChunk249C28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xA0);
    // the game's own frame holds what its prologue saved (the header reader gets pointers into it)
    const int kSaved[][2] = {{18, 0x70}, {20, 0x50}, {21, 0x40}, {22, 0x30}, {16, 0x90}, {17, 0x80}, {19, 0x60}};
    for (const auto& save : kSaved)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(save[1]))), &ctx->r[save[0]], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t stream = arg(ctx, 0), wanted = arg(ctx, 1), lengthOut = arg(ctx, 2), versionOut = arg(ctx, 3);
    const uint32_t type = frame.at(0x10), length = frame.at(0x14), version = frame.at(0x18);
    for (;;)
    {
        if (call(rdram, ctx, runtime, 0x249AA8u, {stream, type, length, version, 0u}) == 0)
            return ret(ctx, 0);
        if (g.ld32(type) == wanted)
            break;
        if (call(rdram, ctx, runtime, 0x24D880u, {stream, g.ld32(length)}) == 0)
            return ret(ctx, 0);
    }
    const uint32_t v = g.ld32(version);
    if (v < 0x35000u || v > 0x37002u)
    {
        const uint32_t error = frame.at(0);
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000004u, g.ld32(length)}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    if (lengthOut != 0)
        g.st32(lengthOut, g.ld32(length));
    if (versionOut != 0)
        g.st32(versionOut, g.ld32(version));
    return ret(ctx, 1);
}
