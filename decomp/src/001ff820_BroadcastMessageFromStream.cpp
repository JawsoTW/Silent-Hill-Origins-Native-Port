// 0x1FF820 BroadcastMessageFromStream(record, stream): reads the record's message name (size at +4) from the stream
// into a buffer from 0x2023C0(size, 2) (0x24D518 = read), makes a message ref on the stack (0x1FEF98 init,
// 0x1FE690(&ref, name, 0) look up); when the ref's handle is not the null one (word 0x701A70) and has listeners,
// 0x1FF460(&{handle, 0}) notifies them. Then 0x1FEB08(&ref), frees the buffer (0x2022E0) and destroys the ref
// (0x1FEFB0(&ref, 2)).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FF820, BroadcastMessageFromStream, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t record = arg(ctx, 0), stream = arg(ctx, 1);
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16); // s1
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16); // s2
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t ref = frame.at(0x0), notify = frame.at(0x10);
    const uint32_t name = call(rdram, ctx, runtime, 0x2023C0u, {g.ld32(record + 0x4u), 2u});
    call(rdram, ctx, runtime, 0x24D518u, {stream, name, g.ld32(record + 0x4u)});
    call(rdram, ctx, runtime, 0x1FEF98u, {ref});
    call(rdram, ctx, runtime, 0x1FE690u, {ref, name, 0u});
    const uint32_t handle = ld32(rdram, ref);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
    {
        st32(rdram, notify + 0x0u, handle);
        st32(rdram, notify + 0x4u, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {notify});
    }
    call(rdram, ctx, runtime, 0x1FEB08u, {ref});
    call(rdram, ctx, runtime, 0x2022E0u, {name});
    call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2u});
    retVoid(ctx);
}
