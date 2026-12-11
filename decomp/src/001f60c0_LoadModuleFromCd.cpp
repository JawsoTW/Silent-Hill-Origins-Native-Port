// 0x1F60C0 LoadModuleFromCd(name, argLength, args): builds "cdrom0:\Modules\<name>;1" in a 1 KB stack buffer
// (0x313F10 = sprintf with "%s%s", then 0x3125AC = strcat ";1"), passes the text from its first ':' (or its end)
// to 0x3175B0 (uppercase), and loads it with 0x326B90(path, argLength, args) (sceSifLoadModule), whose result
// is returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F60C0, LoadModuleFromCd, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t name = arg(ctx, 0), argLength = arg(ctx, 1), args = arg(ctx, 2);
    Frame frame(ctx, 0x430);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x420)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x410)), &ctx->r[17], 16); // s1
    st<uint64_t>(rdram, frame.at(0x400), reg64(ctx, 31));
    const uint32_t path = frame.at(0x0);
    call(rdram, ctx, runtime, 0x313F10u, {path, 0x6A2A38u /* "%s%s" */, 0x6A2A20u /* "cdrom0:\Modules\" */, name});
    call(rdram, ctx, runtime, 0x3125ACu, {path, 0x6A2A40u /* ";1" */});
    uint32_t p = path;
    while (g.ld8(p) != 0 && g.ld8(p) != ':')
        ++p;
    setReg(ctx, 3, ':');
    call(rdram, ctx, runtime, 0x3175B0u, {p});
    call(rdram, ctx, runtime, 0x326B90u, {path, argLength, args});
    retVoid(ctx);
}
