// 0x257ED8 StreamReadCamera257ED8(stream): finds chunk 1 (0x249C28) and, for versions 0x35000 ... 0x37002, reads
// its 0x1C-byte body (zeroed first, 0x3124F4 / 0x24D518). 0x257C60() makes the object; it gets body+4 at +4, the
// 8 bytes at body+0x10 at +0xC (any alignment), body+0x18 at +0x14 and 0 at +0. When body+0xC is not 0 a chunk 6
// (frame) must follow with a good version: +0 = 0x2233D0(stream). Then the plugin data is read with the registry
// at 0x5C1240 (0x24DC20, the words at 0x6B3FD0 / 0x6B3FD4 zeroed first) and, when the word at gp-0x70A0 is set,
// 0x24DDB0(0x5C1240, that word, object, the word at gp-0x709C) runs. Returns the object, or 0 (the object freed
// with 0x257D20 when made); a bad version reports error 0x80000004.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x257ED8, StreamReadCamera257ED8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xA0);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 31));
    const uint32_t stream = arg(ctx, 0);
    const uint32_t body = frame.at(0), length = frame.at(0x40), version = frame.at(0x44);
    const uint32_t gp = reg(ctx, 28);

    auto badVersion = [&](uint32_t error)
    {
        g.st32(error, 2);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000004u}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    };

    if (call(rdram, ctx, runtime, 0x249C28u, {stream, 1u, length, version}) == 0)
        return ret(ctx, 0);
    if (g.ld32(version) - 0x35000u >= 0x2003u)
    {
        setReg64(ctx, 5, 0);
        return badVersion(frame.at(0x20));
    }
    call(rdram, ctx, runtime, 0x3124F4u, {body, 0u, 0x1Cu});
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, body, g.ld32(length)}) != g.ld32(length))
        return ret(ctx, 0);
    // the game bounces body+4 through body+0x20 and back
    g.stu32(body + 0x20u, g.ldu32(body + 4u));
    g.stu32(body + 4u, g.ldu32(body + 0x20u));
    setReg(ctx, 2, g.ldu32(body + 4u));
    setReg(ctx, 3, g.ld32(length));
    const uint32_t object = call(rdram, ctx, runtime, 0x257C60u);
    if (object == 0)
        return ret(ctx, 0);
    g.stu32(object + 4u, g.ldu32(body + 4u));
    const uint64_t eight = g.ldu64(body + 0x10u);
    const uint32_t last = g.ld32(body + 0x18u);
    g.stu64(object + 0xCu, eight);
    g.st32(object + 0x14u, last);
    g.st32(object, 0);
    setReg(ctx, 7, version);
    if (g.ld32(body + 0xCu) != 0)
    {
        if (call(rdram, ctx, runtime, 0x249C28u, {stream, 6u, 0u, version}) == 0)
        {
            call(rdram, ctx, runtime, 0x257D20u, {object});
            return ret(ctx, 0);
        }
        if (g.ld32(version) - 0x35000u >= 0x2003u)
        {
            call(rdram, ctx, runtime, 0x257D20u, {object});
            return badVersion(frame.at(0x30));
        }
        g.st32(object, call(rdram, ctx, runtime, 0x2233D0u, {stream}));
    }
    const uint32_t registry = 0x5C1240u;
    g.st32(0x6B3FD0u, 0);
    g.st32(0x6B3FD4u, 0);
    if (call(rdram, ctx, runtime, 0x24DC20u, {registry, stream, object}) == 0)
    {
        call(rdram, ctx, runtime, 0x257D20u, {object});
        return ret(ctx, 0);
    }
    const uint32_t extra = g.ld32(gp - 0x70A0u);
    const uint32_t extraArg = g.ld32(gp - 0x709Cu);
    setReg(ctx, 5, extra);
    setReg(ctx, 7, extraArg);
    if (extra != 0)
        call(rdram, ctx, runtime, 0x24DDB0u, {registry, extra, object, extraArg});
    return ret(ctx, object);
}
