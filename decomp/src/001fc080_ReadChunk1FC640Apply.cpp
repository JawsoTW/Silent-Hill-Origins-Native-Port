// 0x1FC080 ReadChunk1FC640Apply(obj, stream): buf = 0x2023C0(word obj+4, 2) (allocate), 0x24D518(stream, buf,
// word obj+4) (read), 0x1FC260(buf), 0x1FC640(&ref, buf) (ref on the stack); item = 0x204D00(&ref); when item is
// not 0, its virtual function (vtable at item+0x30, entry +0x18: {delta (int16), function at +0x1C}) runs with
// (item + delta, buf). Then operator delete(buf) (0x2022E0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FC080, ReadChunk1FC640Apply, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t obj = arg(ctx, 0), stream = arg(ctx, 1);
    Frame frame(ctx, 0x50);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16); // s1
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16); // s2
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t ref = frame.at(0);
    const uint32_t buffer = call(rdram, ctx, runtime, 0x2023C0u, {g.ld32(obj + 4u), 2u});
    call(rdram, ctx, runtime, 0x24D518u, {stream, buffer, g.ld32(obj + 4u)});
    call(rdram, ctx, runtime, 0x1FC260u, {buffer});
    call(rdram, ctx, runtime, 0x1FC640u, {ref, buffer});
    const uint32_t item = call(rdram, ctx, runtime, 0x204D00u, {ref});
    setReg(ctx, 6, item);
    setReg(ctx, 5, buffer); // a1 = buffer even when there is no item (seen by the free below)
    if (item != 0)
    {
        const uint32_t vtable = g.ld32(item + 0x30u);
        const int16_t delta = static_cast<int16_t>(g.ld16(vtable + 0x18u));
        const uint32_t fn = g.ld32(vtable + 0x1Cu);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn, {item + static_cast<uint32_t>(static_cast<int32_t>(delta)), buffer});
    }
    call(rdram, ctx, runtime, 0x2022E0u, {buffer});
    retVoid(ctx);
}
