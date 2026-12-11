// 0x1F5688 LoadIopModules: loads the four IOP modules named at 0x6A2A48, 0x6A2A60, 0x6A2A70 and 0x6A2A80. For each
// the path is built on the stack (sprintf(buf, 0x6A2A38, 0x6A2A20, name), strcat(buf, 0x6A2A40)), upper-cased from
// its first ':' (or its end) on (strupr), and loaded (Call326968WithFrame(buf, 0, 0x6A2A58)). Then InitMcRpc is
// called until it answers 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F5688, LoadIopModules, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x4A0);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    for (int s = 0; s < 8; ++s)
        std::memcpy(mem(rdram, frame.at(0x490 - 0x10 * s)), &ctx->r[16 + s], 16); // s0..s7, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x410)), &ctx->r[30], 16); // fp
    st<uint64_t>(rdram, frame.at(0x400), reg64(ctx, 31));
    const uint32_t path = frame.at(0);

    for (const uint32_t name : {0x6A2A48u, 0x6A2A60u, 0x6A2A70u, 0x6A2A80u})
    {
        call(rdram, ctx, runtime, 0x313F10u, {path, 0x6A2A38u, 0x6A2A20u, name}); // sprintf
        call(rdram, ctx, runtime, 0x3125ACu, {path, 0x6A2A40u}); // strcat
        uint32_t from = path;
        while (g.ld8(from) != 0 && g.ld8(from) != ':')
            ++from;
        setReg(ctx, 3, ':');
        call(rdram, ctx, runtime, 0x3175B0u, {from}); // strupr
        call(rdram, ctx, runtime, 0x326B90u, {path, 0u, 0x6A2A58u}); // Call326968WithFrame
    }
    while (call(rdram, ctx, runtime, 0x2F8048u, {}) != 1) // InitMcRpc
        ;
    retVoid(ctx);
}
