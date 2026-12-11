// 0x1F5BF0 RebootIop: resets the IOP link and loads the IOP image again. Shuts the RPC side down (0x324390(0),
// BindRpc80000003, 0x2965D8(0), SoundRpcSendValue(2)), builds the image's path on the stack (sprintf(buf, 0x6A2A38,
// 0x6A2A20, 0x6A2AE0), then 0x3125AC(buf, 0x6A2A40) = strcat), upper-cases it from its first ':' (or its end) on
// (strupr), then keeps calling LoadModuleNamed(buf) until it answers nonzero and ResetIfFlag40000 until it answers
// nonzero. Then the same shutdown again, Reset72D1E8, and the IOP modules are set up again (0x1F5688, 0x1F58F0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F5BF0, RebootIop, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x410);
    st<uint64_t>(rdram, frame.at(0x400), reg64(ctx, 31));
    const uint32_t path = frame.at(0);
    const auto shutDown = [&] {
        call(rdram, ctx, runtime, 0x324390u, {0u});
        call(rdram, ctx, runtime, 0x326628u, {}); // BindRpc80000003
        call(rdram, ctx, runtime, 0x2965D8u, {0u});
        call(rdram, ctx, runtime, 0x296DB0u, {2u}); // SoundRpcSendValue
    };

    shutDown();
    call(rdram, ctx, runtime, 0x313F10u, {path, 0x6A2A38u, 0x6A2A20u, 0x6A2AE0u}); // sprintf
    call(rdram, ctx, runtime, 0x3125ACu, {path, 0x6A2A40u}); // strcat
    uint32_t from = path;
    while (g.ld8(from) != 0 && g.ld8(from) != ':')
        ++from;
    setReg(ctx, 3, ':');
    call(rdram, ctx, runtime, 0x3175B0u, {from}); // strupr
    while (call(rdram, ctx, runtime, 0x326D80u, {path}) == 0) // LoadModuleNamed
        ;
    while (call(rdram, ctx, runtime, 0x326D30u, {}) == 0) // ResetIfFlag40000
        ;
    shutDown();
    call(rdram, ctx, runtime, 0x3257A0u, {}); // Reset72D1E8
    call(rdram, ctx, runtime, 0x1F5688u, {});
    call(rdram, ctx, runtime, 0x1F58F0u, {});
    retVoid(ctx);
}
