// 0x1F58F0 LoadMoreIopModules: builds an argument string on the stack (sprintf(args, 0x6A2A90, 0); its length + 1
// kept), then loads the IOP modules named at 0x6A2A98, 0x6A2AA8 and 0x6A2AB8, binds the memory card RPC
// (BindRpc701, McCallRpc(1, 0x8000, 0)), loads 0x6A2AC8 with that argument string and 0x6A2AD8. For each module the
// path is built in a second buffer (sprintf(buf, 0x6A2A38, 0x6A2A20, name), strcat(buf, 0x6A2A40)), upper-cased from
// its first ':' (or its end) on (strupr), and loaded (Call326968WithFrame(buf, argLength, args), else (buf, 0,
// 0x6A2A58)).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F58F0, LoadMoreIopModules, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x4D0);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    for (int s = 0; s < 8; ++s)
        std::memcpy(mem(rdram, frame.at(0x4C0 - 0x10 * s)), &ctx->r[16 + s], 16); // s0..s7, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x440)), &ctx->r[30], 16); // fp
    st<uint64_t>(rdram, frame.at(0x430), reg64(ctx, 31));
    const uint32_t args = frame.at(0), path = frame.at(0x20), argLength = frame.at(0x420);
    const auto load = [&](uint32_t name, bool withArgs) {
        call(rdram, ctx, runtime, 0x313F10u, {path, 0x6A2A38u, 0x6A2A20u, name}); // sprintf
        call(rdram, ctx, runtime, 0x3125ACu, {path, 0x6A2A40u}); // strcat
        uint32_t from = path;
        while (g.ld8(from) != 0 && g.ld8(from) != ':')
            ++from;
        setReg(ctx, 3, ':');
        call(rdram, ctx, runtime, 0x3175B0u, {from}); // strupr
        if (withArgs)
            call(rdram, ctx, runtime, 0x326B90u, {path, g.ld32(argLength), args}); // Call326968WithFrame
        else
            call(rdram, ctx, runtime, 0x326B90u, {path, 0u, 0x6A2A58u});
    };

    call(rdram, ctx, runtime, 0x313F10u, {args, 0x6A2A90u, 0u}); // sprintf
    g.st32(argLength, call(rdram, ctx, runtime, 0x312AE0u, {args}) + 1u); // strlen
    load(0x6A2A98u, false);
    load(0x6A2AA8u, false);
    load(0x6A2AB8u, false);
    call(rdram, ctx, runtime, 0x2F87F0u, {}); // BindRpc701
    call(rdram, ctx, runtime, 0x2F88B0u, {1u, 0x8000u, 0u}); // McCallRpc
    load(0x6A2AC8u, true);
    load(0x6A2AD8u, false);
    retVoid(ctx);
}
