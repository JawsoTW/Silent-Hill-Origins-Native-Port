// 0x24F648 StringStreamFindAndRead24F648(string, stream) (RenderWare _rwStringStreamFindAndRead): reads chunk
// headers (0x249AA8 RwStreamReadChunkHeader(stream, &type, &length, &version, NULL); 0 = return NULL). A version
// outside 0x35000..0x37002 reports error 0x80000004 (0x24A120 / 0x24A068) and returns NULL. A string chunk (type 2)
// is read with 0x24F3E8(string, stream, length), a unicode one (0x13) with 0x24F4F8; other chunks are skipped
// (0x24D880 RwStreamSkip(stream, length); 0 = return NULL) and the search goes on.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24F648, StringStreamFindAndRead24F648, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x80); // the game's stack frame: callees see the same stack addresses
    const uint64_t string = reg64(ctx, 4), stream = reg64(ctx, 5);
    const uint32_t type = stackFrame.at(0x10), length = stackFrame.at(0x14), version = stackFrame.at(0x18);
    for (;;)
    {
        setReg(ctx, 8, 0);
        setReg64(ctx, 4, stream);
        if (call(rdram, ctx, runtime, 0x249AA8u, {static_cast<uint32_t>(stream), type, length, version}) == 0)
            return ret(ctx, 0);
        const uint32_t v = g.ld32(version);
        setReg(ctx, 3, g.ld32(type));
        if (v - 0x35000u >= 0x2003u)
        {
            const uint32_t error = stackFrame.at(0);
            g.st32(error, 1);
            setReg(ctx, 2, 1);
            call(rdram, ctx, runtime, 0x24A120u, {0x80000004u});
            g.st32(error + 4u, reg(ctx, 2));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            return ret(ctx, 0);
        }
        const uint32_t t = g.ld32(type);
        if (t == 2 || t == 0x13)
        {
            setReg(ctx, 2, t == 2 ? 2 : 0x13);
            setReg64(ctx, 4, string);
            setReg64(ctx, 5, stream);
            setReg(ctx, 6, g.ld32(length));
            call(rdram, ctx, runtime, t == 2 ? 0x24F3E8u : 0x24F4F8u, {});
            ctx->pc = reg(ctx, 31);
            return;
        }
        setReg(ctx, 2, 0x13);
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, g.ld32(length));
        if (call(rdram, ctx, runtime, 0x24D880u, {}) == 0)
            return ret(ctx, 0);
    }
}
