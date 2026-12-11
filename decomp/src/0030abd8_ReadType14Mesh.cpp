// 0x30ABD8 ReadType14Mesh (out, stream): a type 0x14 header word (0x249EF8(stream->file, buf, 4)) and three 16-bit counts a, b, c (0x249E58(file,
// to, 2)); the object 0x30FB28(a, b, c) (0 when that fails) then gets a * 12 bytes of reals at its +4 list, c * 12 at +0xC
// (0x249EA8), b * 12 bytes of 16-bit values at +0x14, b * 2 at +0x18, (b + 1) * 2 at +0x10 and +8 (0x249E58); 0 when a
// read fails; else 0x30FC68(object), *out = object, stream +4 grows by everything read plus 4, and 1
#include "decomp_d.h"

PS2X_DECOMP(0x30ABD8, ReadType14Mesh, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t outAt = arg(ctx, 0), streamAt = arg(ctx, 1);
    const uint64_t stream = reg64(ctx, 5);
    auto read = [&](uint32_t fn, uint32_t to, uint32_t bytes) {
        jal(rdram, ctx, runtime, fn, {g.ld32(streamAt), to, bytes});
        return reg64(ctx, 2) != 0;
    };
    if (!read(0x249EF8u, frame.at(8), 4))
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t tag = g.ld32(frame.at(8));
    if ((tag & 0xFFFF) != 0x14 || (tag >> 16) != 0 || !read(0x249E58u, frame.at(0), 2) || !read(0x249E58u, frame.at(2), 2) ||
        !read(0x249E58u, frame.at(4), 2))
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t obj = jal(rdram, ctx, runtime, 0x30FB28u, {g.ld16(frame.at(0)), g.ld16(frame.at(2)), g.ld16(frame.at(4))});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t a = g.ld16(frame.at(0)), b = g.ld16(frame.at(2)), c = g.ld16(frame.at(4));
    if (!read(0x249EA8u, g.ld32(obj + 4), a * 12) || !read(0x249EA8u, g.ld32(obj + 0xC), c * 12) ||
        !read(0x249E58u, g.ld32(obj + 0x14), b * 12) || !read(0x249E58u, g.ld32(obj + 0x18), b * 2) ||
        !read(0x249E58u, g.ld32(obj + 0x10), (b + 1) * 2) || !read(0x249E58u, g.ld32(obj + 8), (b + 1) * 2))
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x30FC68u, {obj});
    g.st32(outAt, obj);
    if (stream != 0)
        g.st32(streamAt + 4, g.ld32(streamAt + 4) + 4 + (a + c) * 12 + b * 12 + 6 + b * 6 + 4);
    ret(ctx, 1);
}
