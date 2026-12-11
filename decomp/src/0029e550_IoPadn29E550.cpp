// 0x29E550 IoPadn29E550(fp, pad, count) (C++ library, libio _IO_padn): writes count copies of pad through the
// stream's xsputn (vtable +0x50, slot +0x34) in pieces of 16, from the 16 blanks at 0x6ADEE0, the 16 zeros at
// 0x6ADEF0, or 16 copies of pad built on the stack. Stops early when a piece is cut short. Returns the bytes written
// (as an unsigned 32-bit value).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29E550, IoPadn29E550, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    // the game's own frame holds what its prologue saved (a callee may be handed the pad bytes at sp+0)
    for (const auto &[off, r] : {std::pair{0x10u, 16}, {0x20u, 17}, {0x30u, 18}, {0x40u, 19}, {0x50u, 20}, {0x60u, 31}})
        st<uint64_t>(rdram, frame.at(off), reg64(ctx, r));
    const uint32_t fp = arg(ctx, 0), pad = arg(ctx, 1);
    int32_t left = static_cast<int32_t>(arg(ctx, 2));
    uint32_t from;
    if (pad == 0x20u)
        from = 0x6ADEE0u;
    else if (pad == 0x30u)
        from = 0x6ADEF0u;
    else
    {
        for (int32_t i = 15; i >= 0; --i)
            g.st8(frame.at(static_cast<uint32_t>(i)), static_cast<uint8_t>(pad));
        from = frame.at(0);
    }
    uint32_t written = 0;
    const auto put = [&](uint32_t n) {
        const uint32_t vtable = g.ld32(fp + 0x50u);
        setReg(ctx, 3, vtable);
        const uint32_t got = call(rdram, ctx, runtime, g.ld32(vtable + 0x34u), {fp, from, n});
        written += got;
        return got;
    };
    bool shortPiece = false;
    while (left >= 16)
    {
        if (put(16) != 16u)
        {
            shortPiece = true;
            break;
        }
        left -= 16;
    }
    if (!shortPiece && left > 0)
        put(static_cast<uint32_t>(left));
    setReg64(ctx, 2, static_cast<uint64_t>(written));
    ctx->pc = reg(ctx, 31);
}
