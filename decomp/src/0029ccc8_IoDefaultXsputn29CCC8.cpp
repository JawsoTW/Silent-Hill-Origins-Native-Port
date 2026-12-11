// 0x29CCC8 IoDefaultXsputn29CCC8(fp, data, n) (C++ library, libio _IO_default_xsputn): copies data into the put
// area (+0x14 up to +0x18): pieces over 20 bytes with 0x1D7F70 memcpy, shorter ones byte by byte; when the area is
// full the next byte goes through 0x29C808 __overflow (-1 = stop). Returns how many bytes went out.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29CCC8, IoDefaultXsputn29CCC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint32_t fp = arg(ctx, 0);
    uint32_t data = arg(ctx, 1);
    const uint64_t n = reg64(ctx, 6);
    if (n == 0)
        return ret(ctx, 0);
    uint64_t more = n, piece = 0;
    for (;;)
    {
        const uint32_t ptr = g.ld32(fp + 0x14u);
        const int32_t room = static_cast<int32_t>(g.ld32(fp + 0x18u) - ptr);
        if (room > 0)
        {
            uint32_t count = static_cast<uint32_t>(room);
            if (more < sx(count))
                count = static_cast<uint32_t>(more);
            piece = sx(count);
            if (static_cast<int32_t>(count) > 20)
            {
                call(rdram, ctx, runtime, 0x1D7F70u, {ptr, data, count});
                data += count;
                g.st32(fp + 0x14u, g.ld32(fp + 0x14u) + count);
            }
            else if (static_cast<int32_t>(count) > 0)
            {
                uint32_t to = ptr;
                for (uint32_t i = 0; i < count; ++i)
                    g.st8(to++, g.ld8(data++));
                g.st32(fp + 0x14u, to);
            }
            else
                piece = 0;
            more = sx(static_cast<uint32_t>(more - piece));
        }
        if (more == 0)
            break;
        const uint32_t c = g.ld8(data++);
        if (call(rdram, ctx, runtime, 0x29C808u, {fp, c}) == 0xFFFFFFFFu)
            break;
        more = sx(static_cast<uint32_t>(more) - 1u);
    }
    return ret(ctx, static_cast<uint32_t>(n) - static_cast<uint32_t>(more));
}
