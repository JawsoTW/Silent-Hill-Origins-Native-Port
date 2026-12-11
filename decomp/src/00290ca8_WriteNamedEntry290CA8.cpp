// 0x290CA8 WriteNamedEntry290CA8(obj, stream) (RenderWare stream write): after 0x2896E8(obj, stream) succeeds, writes
// the name length (+0xB0; counted in 2-byte units up to a 0 pair when 0x28FDE0(the +0xC0 record's +4) says it is
// wide, else the strlen hook), the float +0xBC, the name with its 0, then the length of the +0xC0 record's name (0
// without a record) and that name with its 0 (0x249E08 / 0x24D6A8), and lets 0x28EBF0(+0xB4, stream) finish.
// Returns obj, or NULL when a step fails.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x290CA8, WriteNamedEntry290CA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    // the game's own frame holds what its prologue saved (the callees are handed a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16); // s0 (sq)
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16); // s1 (sq)
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t obj = arg(ctx, 0), stream = arg(ctx, 1), length = frame.at(0), strlenHook = rw_engine::kGlobals + 0xF4u;
    if (call(rdram, ctx, runtime, 0x2896E8u, {obj, stream}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x28FDE0u, {g.ld32(g.ld32(obj + 0xC0u) + 4u)}) != 0)
    {
        uint32_t bytes = 0, p = g.ld32(obj + 0xB0u);
        while (g.ld8(p) != 0 || g.ld8(p + 1u) != 0)
        {
            bytes += 2;
            p += 2;
        }
        setReg(ctx, 3, p + 2u);
        setReg(ctx, 2, 0);
        setReg(ctx, 4, bytes);
        g.st32(length, bytes);
    }
    else
        g.st32(length, call(rdram, ctx, runtime, g.ld32(strlenHook), {g.ld32(obj + 0xB0u)}));
    if (call(rdram, ctx, runtime, 0x249E08u, {stream, length, 4}) == 0)
        return ret(ctx, 0);
    const float scale = g.ldf(obj + 0xBCu);
    ctx->f[0] = scale;
    g.stf(length + 4u, scale);
    const uint32_t okScale = call(rdram, ctx, runtime, 0x24D6A8u, {stream, length + 4u, 4});
    setReg(ctx, 6, g.ld32(length)); // the branch's delay slot
    if (okScale == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, g.ld32(obj + 0xB0u), g.ld32(length) + 1u}) == 0)
        return ret(ctx, 0);
    const uint32_t record = g.ld32(obj + 0xC0u);
    g.st32(length, record != 0 ? call(rdram, ctx, runtime, g.ld32(strlenHook), {g.ld32(record)}) : 0u);
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, length, 4}) == 0)
        return ret(ctx, 0);
    const uint32_t record2 = g.ld32(obj + 0xC0u);
    setReg(ctx, 5, record2);
    setReg(ctx, 6, g.ld32(length)); // the branch's delay slot
    if (record2 != 0 && call(rdram, ctx, runtime, 0x24D6A8u, {stream, g.ld32(record2), g.ld32(length) + 1u}) == 0)
        return ret(ctx, 0);
    const uint32_t ok = call(rdram, ctx, runtime, 0x28EBF0u, {g.ld32(obj + 0xB4u), stream});
    return ret(ctx, ok != 0 ? obj : 0u);
}
