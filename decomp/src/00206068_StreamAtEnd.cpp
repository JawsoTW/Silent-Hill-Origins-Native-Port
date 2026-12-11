// 0x206068 StreamAtEnd(stream): by kind (+0): 1-2 = file, at end when 0x273460(file at +0xC) (feof) is non-zero;
// 3 = memory, at end when the position (+0x10) has reached the end (+0xC); 4 = callback, at end when the function
// at +0x10 returns 0 for (+0x1C, 0, 0). Returns 1 at the end, else 0 (also 0 for other kinds).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x206068, StreamAtEnd, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t stream = arg(ctx, 0);
    setReg(ctx, 6, stream); // the game keeps the stream in a2
    const int32_t kind = static_cast<int32_t>(g.ld32(stream + 0x0u));
    uint32_t atEnd = 0;
    if (kind == 3)
        atEnd = g.ld32(stream + 0x10u) == g.ld32(stream + 0xCu) ? 1u : 0u;
    else if (kind == 1 || kind == 2)
        atEnd = call(rdram, ctx, runtime, 0x273460u, {g.ld32(stream + 0xCu)}) != 0 ? 1u : 0u;
    else if (kind == 4)
        atEnd = call(rdram, ctx, runtime, g.ld32(stream + 0x10u), {g.ld32(stream + 0x1Cu), 0u, 0u}) == 0 ? 1u : 0u;
    ret(ctx, atEnd);
}
