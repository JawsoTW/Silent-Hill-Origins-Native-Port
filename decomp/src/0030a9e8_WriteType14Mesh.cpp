// 0x30A9E8 WriteType14Mesh (mesh, stream): the writer of ReadType14Mesh (0x30ABD8): with a file (stream +0) a type 0x14 header word
// (0x249E08(file, buf, 4); 0 when it fails), then the counts a = +0x1C, b = +0x20, c = +0x1E (16-bit, 0x249E30), a * 12
// bytes of reals from +4 and c * 12 from +0xC (0x249D70), b * 12, b * 2, (b + 1) * 2, (b + 1) * 2 bytes of 16-bit values from
// +0x14, +0x18, +0x10, +8; a write that fails gives 0, a missing file skips the rest; stream +4 then grows by the size
// and 1 is returned
#include "decomp_d.h"

PS2X_DECOMP(0x30A9E8, WriteType14Mesh, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t mesh = arg(ctx, 0), streamAt = arg(ctx, 1);
    const uint64_t stream = reg64(ctx, 5);
    auto file = [&]() { return g.ld32(streamAt); };
    auto half = [&](uint32_t at) { return static_cast<uint32_t>(g.ld16(frame.at(at))); };
    auto put = [&](uint32_t fn, uint32_t from, uint32_t bytes) {
        jal(rdram, ctx, runtime, fn, {file(), from, bytes});
        return reg64(ctx, 2) != 0;
    };
    g.st32(frame.at(8), 0x14);
    if (file() != 0 && !put(0x249E08u, frame.at(8), 4))
    {
        ret(ctx, 0);
        return;
    }
    const uint16_t a = g.ld16(mesh + 0x1C), b = g.ld16(mesh + 0x20), c = g.ld16(mesh + 0x1E);
    g.st16(frame.at(0), a);
    g.st16(frame.at(2), b);
    g.st16(frame.at(4), c);
    bool failed = false;
    do
    {
        if (file() == 0) break;
        if ((failed = !put(0x249E30u, frame.at(0), 2))) break;
        if (file() == 0) break;
        if ((failed = !put(0x249E30u, frame.at(2), 2))) break;
        if (file() == 0) break;
        if ((failed = !put(0x249E30u, frame.at(4), 2))) break;
        if (file() == 0) break;
        if ((failed = !put(0x249D70u, g.ld32(mesh + 4), half(0) * 12))) break;
        if (file() == 0) break;
        if ((failed = !put(0x249D70u, g.ld32(mesh + 0xC), half(4) * 12))) break;
        if (file() == 0) break;
        if ((failed = !put(0x249E30u, g.ld32(mesh + 0x14), half(2) * 12))) break;
        if (file() == 0) break;
        if ((failed = !put(0x249E30u, g.ld32(mesh + 0x18), half(2) * 2))) break;
        if (file() == 0) break;
        if ((failed = !put(0x249E30u, g.ld32(mesh + 0x10), (half(2) + 1) * 2))) break;
        if (file() == 0) break;
        failed = !put(0x249E30u, g.ld32(mesh + 8), (half(2) + 1) * 2);
    } while (false);
    if (failed)
    {
        ret(ctx, 0);
        return;
    }
    if (stream != 0)
        g.st32(streamAt + 4, g.ld32(streamAt + 4) + 4 + (half(0) + half(4)) * 12 + half(2) * 12 + 6 + half(2) * 6 + 4);
    ret(ctx, 1);
}
