// 0x2888C0 ReadObjectFromStream2888C0(stream) (RenderWare stream read): an object comes from the free list at
// 0x7068D4 (RwFreeListAlloc, hint 0x301A1); a new one has +0, +4, +8, +0x10, +0x14 cleared, +0xC = 1, +0x18 = itself,
// and is set up by 0x288B40. A 16-byte header is read (0x24D518); a short read gives NULL, a header kind other than 1
// returns the object as it is, and kind 1 returns 0x288648(object, header, stream). On NULL the object is undone:
// its data (+0) freed (0x24A4C8 when +4 is -1, else RwFree), the object put back on the free list (+0 cleared first)
// and its +0x14 released by 0x288A98.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x2888C0, ReadObjectFromStream2888C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x80);
    // the game's own frame holds what its prologue saved (the callees are handed a pointer into it)
    for (int i = 0; i < 6; ++i) // s5 at +0x20 up to s0 at +0x70, 128 bits each (sq)
        std::memcpy(mem(rdram, frame.at(0x20u + 0x10u * i)), &ctx->r[21 - i], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t stream = arg(ctx, 0), base = 0x7063B0u, gl = rw_engine::kGlobals, header = frame.at(0);
    const uint32_t object = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {g.ld32(base + 0x524u), 0x301A1u});
    if (object != 0)
    {
        g.st32(object + 0u, 0);
        g.st32(object + 4u, 0);
        g.st32(object + 8u, 0);
        g.st32(object + 0x14u, 0);
        g.st32(object + 0x18u, object);
        g.st32(object + 0x10u, 0);
        g.st32(object + 0xCu, 1);
        call(rdram, ctx, runtime, 0x288B40u, {object});
    }
    uint32_t result = 0;
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, header, 0x10}) == 0x10)
    {
        result = object;
        if (g.ld32(header) == 1)
            result = call(rdram, ctx, runtime, 0x288648u, {object, header, stream});
    }
    if (result != 0 || object == 0)
        return ret(ctx, result);
    const uint32_t data = g.ld32(object), owned = g.ld32(object + 0x14u);
    if (data != 0)
    {
        if (g.ld32(object + 4u) == 0xFFFFFFFFu)
            call(rdram, ctx, runtime, 0x24A4C8u, {data});
        else
            call(rdram, ctx, runtime, g.ld32(gl + 0x10Cu), {data});
    }
    g.st32(object, 0);
    call(rdram, ctx, runtime, g.ld32(gl + 0x11Cu), {g.ld32(base + 0x524u), object});
    call(rdram, ctx, runtime, 0x288A98u, {owned});
    return ret(ctx, 0);
}
