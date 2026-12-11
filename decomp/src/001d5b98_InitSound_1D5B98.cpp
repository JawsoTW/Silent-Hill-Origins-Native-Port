// 0x1D5B98 InitSound_1D5B98(): 0x1F60C0(0x6A0F08, 0, 0x6A0EC0), 0x2F0AA8(0), the word at 0x6F8800 =
// 0x2F0D28(&{2, 2, 0}, 0x6F8700) (the record on the stack: 0x30-byte frame, return address at +0x20), then
// 0x2F0DC8(0x7F); returns 1. (Names are guesses.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D5B98, InitSound_1D5B98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x30);
    g.st64(f.at(0x20), reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x1F60C0u, {0x6A0F08u, 0u, 0x6A0EC0u});
    call(rdram, ctx, runtime, 0x2F0AA8u, {0u});
    g.st32(f.at(4), 2);
    g.st32(f.at(0), 2);
    g.st32(f.at(8), 0);
    call(rdram, ctx, runtime, 0x2F0D28u, {f.at(0), 0x6F8700u});
    g.st32(0x6F8800u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x2F0DC8u, {0x7Fu});
    ret(ctx, 1);
}
