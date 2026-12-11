// 0x229650 SendKeyedMessage(first, second, key): builds the 3-byte string {'m', 0x229620(key & 0xFF), 0} on the
// stack. If the middle byte is not 0, sends first, then second when it is a non-empty string, through the hook at
// engine globals + 0xD4 (0x73109C) as hook(text, tag). Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x229650, SendKeyedMessage, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint32_t first = arg(ctx, 0), second = arg(ctx, 1);
    const uint32_t tag = stackFrame.at(0);
    g.st8(tag, 0x6D);
    const uint32_t c = call(rdram, ctx, runtime, 0x229620u, {arg(ctx, 2) & 0xFF});
    g.st8(tag + 2, 0);
    g.st8(tag + 1, static_cast<uint8_t>(c));
    setReg(ctx, 3, c << 24);
    if ((c & 0xFF) == 0)
        return ret(ctx, 1);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0xD4), {first, tag});
    if (second != 0 && g.ld8(second) != 0)
        call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0xD4), {second, tag});
    ret(ctx, 1);
}
