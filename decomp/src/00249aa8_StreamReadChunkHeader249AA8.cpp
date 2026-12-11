// 0x249AA8 StreamReadChunkHeader249AA8(stream, &type, &length, &version, &build) (RenderWare
// _rwStreamReadChunkHeader; build in t0): reads the 12-byte header {type, length, libraryId} (0x24D518 RwStreamRead;
// short = error 0x8000001A (0x24A120 / 0x24A068), return 0). An old libraryId (high half 0) is a version << 8 with
// build 0; a new one packs version ((id >> 14) & 0x3FF00) + 0x30000 | (id >> 16) & 0x3F and build id & 0xFFFF.
// 0x249A60 then checks the decoded header {type, length, version, build} (its result kept next to it). Each
// non-NULL out pointer gets its value. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x249AA8, StreamReadChunkHeader249AA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31)); // the game's save of ra (inside what callees are shown)
    const uint32_t typeOut = arg(ctx, 1), lengthOut = arg(ctx, 2), versionOut = arg(ctx, 3), buildOut = arg(ctx, 4);
    const uint32_t raw = frame.at(0), info = frame.at(0x10);
    if (call(rdram, ctx, runtime, 0x24D518u, {arg(ctx, 0), raw, 12u}) != 12u)
    {
        const uint32_t error = frame.at(0x30);
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x24A120u, {0x8000001Au});
        g.st32(error + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    const uint32_t id = g.ld32(raw + 8u);
    g.st32(info, g.ld32(raw));
    g.st32(info + 4u, g.ld32(raw + 4u));
    setReg(ctx, 6, id);
    setReg(ctx, 3, id & 0xFFFF0000u);
    if ((id & 0xFFFF0000u) == 0)
    {
        g.st32(info + 0xCu, 0);
        g.st32(info + 8u, id << 8);
    }
    else
    {
        g.st32(info + 8u, (((id >> 14) & 0x3FF00u) + 0x30000u) | ((id >> 16) & 0x3Fu));
        g.st32(info + 0xCu, id & 0xFFFFu);
        setReg(ctx, 5, 0x30000);
        setReg(ctx, 3, (id >> 16) & 0x3Fu);
    }
    g.st32(info + 0x10u, call(rdram, ctx, runtime, 0x249A60u, {info}));
    if (typeOut != 0)
        g.st32(typeOut, g.ld32(info));
    if (lengthOut != 0)
        g.st32(lengthOut, g.ld32(info + 4u));
    if (buildOut != 0)
        g.st32(buildOut, g.ld32(info + 0xCu));
    if (versionOut != 0)
        g.st32(versionOut, g.ld32(info + 8u));
    return ret(ctx, 1);
}
