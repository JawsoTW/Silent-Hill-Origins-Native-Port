// 0x1925E8 WaitPad_1925E8(port, slot): polls the pad state (PadGetState 0x293E90) until it is ready (6 or 2), going
// on while it is 5 or for up to 50 reads (returns 0 if it never gets ready). A ready pad whose mode (func_294030
// 0x294030 with 1, then 2, the later one kept when it is at least 1) is 4 and that has a second mode is put into
// main mode 1 / lock 3 (PadSetMainMode 0x294168, again while PortSlotStatus 0x293FC8 is 1) and 0x338B38 is cleared;
// one without remakes the handler (CreateHandler_1924C0 0x1924C0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1925E8, WaitPad_1925E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t port = reg64(ctx, 4), slot = reg64(ctx, 5);
    const Frame frame(ctx, 0x70);
    const auto pad = [&](uint32_t fn) {
        setReg64(ctx, 4, port);
        setReg64(ctx, 5, slot);
        call(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    const auto mode = [&](uint32_t which) {
        setReg(ctx, 6, which);
        setReg(ctx, 7, 0);
        return static_cast<int64_t>(pad(0x294030u));
    };
    uint32_t tries = 0;
    for (;;)
    {
        const uint64_t state = pad(0x293E90u);
        ++tries;
        const bool ready = state == 6 || state == 2;
        const bool again = state == 5 || tries < 50;
        setReg64(ctx, 4, port);
        if (ready)
            break;
        if (!again)
        {
            setReg(ctx, 2, 0);
            return retVoid(ctx);
        }
    }
    int64_t kind = mode(1);
    if (const int64_t second = mode(2); !(second < 1))
        kind = second;
    if (kind != 4)
        return retVoid(ctx);
    if (mode(2) == 0)
    {
        call(rdram, ctx, runtime, 0x1924C0u);
        return retVoid(ctx);
    }
    do
    {
        setReg(ctx, 6, 1);
        setReg(ctx, 7, 3);
        pad(0x294168u);
    } while (pad(0x293FC8u) == 1);
    setReg64(ctx, 4, port);
    g.st32(0x338B38u, 0);
    ret(ctx, 0x340000u);
}
