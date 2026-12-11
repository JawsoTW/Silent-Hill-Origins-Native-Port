// 0x1FB858 CallVirtualWithGetters(getObject, getFirst, a2, a3, getSecond, t1): obj = getObject(); first = getFirst();
// second = getSecond(); then calls obj's virtual function (vtable at obj+4, entry +0x10 {int16 delta, function at
// +0x14}) as fn(obj + delta, first, a2, a3, second, t1) and returns its result. (The getters see whatever the
// argument registers hold, as in the game.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FB858, CallVirtualWithGetters, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t getObject = arg(ctx, 0), getFirst = arg(ctx, 1), a2 = arg(ctx, 2), a3 = arg(ctx, 3);
    const uint32_t getSecond = arg(ctx, 4), t1 = arg(ctx, 5);
    const uint32_t obj = call(rdram, ctx, runtime, getObject, {});
    const uint32_t entry = g.ld32(obj + 0x4u) + 0x10u;
    const int16_t delta = static_cast<int16_t>(g.ld16(entry));
    const uint32_t first = call(rdram, ctx, runtime, getFirst, {});
    const uint32_t second = call(rdram, ctx, runtime, getSecond, {});
    const uint32_t fn = g.ld32(entry + 0x4u);
    setReg(ctx, 3, fn);
    call(rdram, ctx, runtime, fn, {obj + static_cast<uint32_t>(static_cast<int32_t>(delta)), first, a2, a3, second, t1});
    retVoid(ctx);
}
