// 0x212420 SkipInputData(cinfo, count): libjpeg's stdio source skip_input_data. The source manager (+0x18: {+0 next
// byte, +4 bytes left, +0x1C file, +0x20 buffer, +0x24 start of file}) drops count bytes, refilling its 0x1000-byte
// buffer (fill_input_buffer, inlined: 0x24D518(file, buffer, 0x1000)) while count is more than what is left. A read
// of nothing is error 0x2A (input empty) at the start of the file, then always warning 0x78 (premature end: emit
// message -1) and a fake EOI marker (FF D9, 2 bytes). Returns the new next byte; with count <= 0 nothing changes and
// v0 is left as it was.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x212420, SkipInputData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    int64_t count = static_cast<int64_t>(reg64(ctx, 5));
    const Frame frame(ctx, 0x90);
    const int saves[8][2] = {{17, 0x70}, {19, 0x50}, {16, 0x80}, {20, 0x40}, {21, 0x30}, {22, 0x20}, {23, 0x10}, {18, 0x60}};
    for (int k = 0; k < 8; ++k)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(saves[k][1]))), &ctx->r[saves[k][0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t src = g.ld32(cinfo + 0x18u);
    if (count <= 0) // a 64-bit test of the argument as passed
    {
        retVoid(ctx);
        return;
    }
    while (static_cast<int64_t>(static_cast<uint64_t>(g.ld32(src + 4u))) < count)
    {
        const uint32_t s = g.ld32(cinfo + 0x18u);
        count -= static_cast<int64_t>(static_cast<uint64_t>(g.ld32(src + 4u)));
        uint32_t got = call(rdram, ctx, runtime, 0x24D518u, {g.ld32(s + 0x1Cu), g.ld32(s + 0x20u), 0x1000u}); // fread
        if (got == 0)
        {
            if (g.ld32(s + 0x24u) != 0)
            {
                g.st32(g.ld32(cinfo) + 0x14u, 0x2Au); // JERR_INPUT_EMPTY
                const uint32_t err = g.ld32(cinfo);
                setReg(ctx, 3, err);
                call(rdram, ctx, runtime, g.ld32(err), {cinfo});
            }
            const uint32_t err = g.ld32(cinfo);
            g.st32(err + 0x14u, 0x78u); // JWRN_JPEG_EOF
            const uint32_t fn = g.ld32(g.ld32(cinfo) + 4u);
            setReg(ctx, 3, fn);
            call(rdram, ctx, runtime, fn, {cinfo, 0xFFFFFFFFu}); // emit_message(cinfo, -1)
            g.st8(g.ld32(s + 0x20u), 0xFFu);
            g.st8(g.ld32(s + 0x20u) + 1u, 0xD9u);
            got = 2;
        }
        g.st32(s + 4u, got);
        g.st32(s, g.ld32(s + 0x20u));
        g.st32(s + 0x24u, 0u);
    }
    const uint32_t next = g.ld32(src) + static_cast<uint32_t>(count);
    g.st32(src, next);
    g.st32(src + 4u, g.ld32(src + 4u) - static_cast<uint32_t>(count));
    ret(ctx, next);
}
